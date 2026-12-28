/* Diese Headerdatei bietet ein Nachrichtenprotokoll für die Kommunikation
 * zwischen GUI Anwendung und Firmware.
 *
 * Zusätzlich werden Sende und Empfangs APIs zur Verfügung gestellt.
 * Damit für dieses Protokoll keine Library auf beiden Plattformen gebaut werden
 * muss, werden die jeweiligen send und recv Implementierungen der Plattformen
 * als Funktionspointer übergeben.
 *
 * Außerdem müssen aktuell beide Programme (GUI und Firmware) cobs-c/cobs.c als
 * SRC mitbauen, damit dieser Header nutzbar ist.
 * Da dies bisher mit der getrennten Implementierung von
 * Deserialisierung/Codierung auf beiden Plattformen sowieso nötig war,
 * ist es für mich noch akzeptabel sollte aber im besten Fall noch anders gelöst
 * werden.
 */
#pragma once
#include "../third_party/cobs-c/cobs.h"
#include "../third_party/zpp_bits/zpp_bits.h"
#include <cstdint>
#include <iostream>
#include <span>
#include <string_view>
#include <variant>

namespace protocol {

/*========================================================================
 *                          Typen
 *========================================================================*/

// Identifizierungstag von GUI und Firmwareprogramm in der gegenseitigen
// Kommunikation
struct ID_t {
  uint16_t value;
  bool operator==(const ID_t &) const = default;
};

// Typ für die Panel Konfiguration
struct configuration_t {
  std::array<char, 26> test = std::to_array("Test Configuration Struct");
};

// Nachrichtentypen des Protokolls
enum class msgType : uint8_t {
  HANDSHAKE,
  REQUEST_CURRENT_CONFIG,
  REQUEST_STORED_CONFIG,

  SHARE_STORED_CONFIG,
};

// Nachricht
struct msg_t {
  msgType type{};
  ID_t id;
  std::variant<ID_t, configuration_t, bool> payload;
};

enum class recv_status {
  OK,
  RECV_LEN_ZERO,
  RECV_FAILED_WITH_ERRNO_SET,
  COBS_FAILED,
  ZPP_FAILED,
};

struct recv_result_t {
  recv_status status;
  int errno_;
  std::optional<msg_t> msg;
};

/* ================================================================
 *                          Konstanten
 * ================================================================ */

// Größe der Serialisierung ist unbekannt, sollte aber gleich der ursprünglichen
// Größe sein, bei meinen Datentypen. *2 Als Sicherheitsmarge
constexpr const size_t SERIALIZATION_BUF_SIZE = sizeof(msg_t) * 2;

// Zusätzlich Platz für den Cobs Delimiter
constexpr const size_t ENCODE_BUF_SIZE =
    COBS_ENCODE_DST_BUF_LEN_MAX(SERIALIZATION_BUF_SIZE + 1);

// Das gleiche zum Decodieren
constexpr const size_t DECODE_BUF_SIZE =
    COBS_DECODE_DST_BUF_LEN_MAX(SERIALIZATION_BUF_SIZE + 1);

// Nachrichtengrenze des Cobs Protokolls
constexpr const uint8_t COBS_DELIMITER = 0x00;

constexpr uint16_t CONFIG_GUI_IDENTIFICATION_TAG = 0x0F0F;
constexpr uint16_t CONFIG_FIRMWARE_IDENTIFICATION_TAG = 0xF0F0;
constexpr uint16_t CONFIG_COMM_PORT = static_cast<uint16_t>(10110);
constexpr uint8_t MAXIMUM_ALLOWED_MSG_SEND = 5;

// ANSI Escape Sequenzen fürs Logging
constexpr const char *RED = "\033[31m";
constexpr const char *GREEN = "\033[32m";
constexpr const char *COLOR_RESET = "\033[30m";

/*=================================================================
 *                          Forward Declarations
 *=================================================================
 */
const constexpr char *msgType_to_char(msgType type);

/* Serialisieren, Codieren und Versenden einer Protokollnachricht über die
 * gegebene send Implementierung
 *
 * msg:                 A reference to the message
 * that should be sent
 *
 * fd:                  The filedescriptor by which the message should be sent
 *
 * send_implementation: A function pointer to the implementation of the send()
 *                      function
 */
static inline int send_msg_out(const msg_t &msg, int fd,
                               ssize_t (*send_implementation)(int, const void *,
                                                              size_t, int)) {

  // Buffer für die Serialisierung
  uint8_t serialization_buf[SERIALIZATION_BUF_SIZE];

  // Serialisierung der übergebenen msg_t
  zpp::bits::out out{serialization_buf, zpp::bits::endian::big{}};
  if (failure(out(msg))) {
    std::cout << RED
              << " PROTOCOL_LOG(from send_msg_out): Failed to serialize data"
              << COLOR_RESET << '\n';
    return 1;
  }

  // Buffer für die Cobs Codierung
  uint8_t encode_buf[ENCODE_BUF_SIZE];

  cobs_encode_result r = cobs_encode(encode_buf, sizeof(encode_buf),
                                     serialization_buf, out.position());

  if (r.status != COBS_ENCODE_OK || r.out_len <= 0) {
    std::cerr << RED << "PROTOCOL_LOG(from send_msg_out):Failed to cobs encode"
              << COLOR_RESET << '\n';
    return 1;
  }

  // Anhängen des Cobs Delimiters als Nachrichtengrenze
  encode_buf[r.out_len] = COBS_DELIMITER;

  // Senden der serialisierten und codierten Nachricht mittels des callbacks,
  // welcher die übergebene send Implementierung ist
  if (send_implementation(fd, encode_buf, r.out_len + 1, 0) <= 0) {
    std::cerr
        << RED
        << "PROTOCOL_LOG(from send_msg_out):Failed to send protocol::msg_t"
        << COLOR_RESET << '\n';
    return 1;
  }

  std::cout << GREEN << "PROTOCOL_LOG(from send_msg_out): Message of type "
            << msgType_to_char(msg.type) << " sent" << COLOR_RESET << '\n';
  return 0;
}

/* TODO Bisher kann nur eine Nachricht gleichzeitig empfangen werden,
 * Bufferoverflows fragmentieren Nachrichten unwiderruflich und der Parser state
 * ist global und kann damit neue TCP Verbindungen beeinflussen.
 * Fehlerbehandlung des TCP Streams ist zu generisch */
static inline recv_result_t recv_msg_from_ready_to_read_fd(
    int fd, ssize_t (*recv_implementation)(int, void *, size_t, int)) {

  /* Buffer für die zurückgegebene protocol::msg
   * Wird implizit bei der Rückgabe zu optional<msg_t> konvertiert.
   * Bewusst kein optional, damit die Serialisierung unabhängig davon bleibt.*/
  msg_t return_msg{};

  /*====================================================================
   * Lambda um innerhalb der Schleife vollständige Nachrichten
   * weiterverarbeiten zu können
   * ===================================================================*/
  auto handle_complete_msg_buf = [&](void *buf, int len) -> int {
    uint8_t decode_buf[DECODE_BUF_SIZE];

    cobs_decode_result r =
        cobs_decode(decode_buf, sizeof(decode_buf), buf, len - 1);

    if (r.status != COBS_DECODE_OK) {
      std::cerr << "Failed to Cobs decode\n";
      return 1;
    }

    std::span<uint8_t> data(decode_buf, r.out_len);

    zpp::bits::in in{data, zpp::bits::endian::big{}};

    if (failure(in(return_msg))) {
      std::cerr << "Failed to deserialize\n";
      return 2;
    };
    return 0;
  };

  // Variable um das Ergebnis des Lambdas zu speichern
  int handle_result = -1;

  // Buffer, in welchen die Bytes der recv_implementierung geschrieben werden
  uint8_t buf[sizeof(protocol::msg_t) * 2];

  // Buffer, welcher die Nachricht anhand des Cobs Delimiters zusammensetzt
  static uint8_t
      msg_buf[COBS_ENCODE_DST_BUF_LEN_MAX(sizeof(protocol::msg_t) + 1)];

  // Länge der in den msg_buf geschriebenen Bytes
  static size_t msg_len = 0;

  // Lesen aus dem Stream mit Speicherung der tatsächlich empfangenen Länge
  int recv_len = recv_implementation(fd, &buf, sizeof(buf), 0);

  if (recv_len == 0) {
    return {.status = recv_status::RECV_LEN_ZERO, .errno_ = 0, .msg = msg_t{}};
  }

  if (recv_len < 0 && errno != EAGAIN && errno != EWOULDBLOCK &&
      errno != EINTR) {
    return {
        .status = recv_status::RECV_FAILED_WITH_ERRNO_SET,
        .errno_ = errno,
        .msg = msg_t{},
    };
  };

  // Schleife um aus dem Streambuffer anhand des Cobs Delimiters die Nachricht
  // zu ermitteln
  for (int i = 0; i < recv_len; ++i) {
    // Check der Länge
    if (msg_len >= sizeof(msg_buf)) {
      std::cerr << "Received protocol message is too large\n";
      msg_len = 0;
    }

    msg_buf[msg_len++] = buf[i];

    // Erkennen der Nachrichtengrenze
    if (buf[i] == 0x00) {
      // Ausführung des Lambdas zur Decodierung und Deserialisierung
      handle_result = handle_complete_msg_buf(msg_buf, msg_len);
      msg_len = 0;
    }
  }

  // Wenn Decodierung und Deserialisierung nicht erfolgreich war, wird nullopt
  // zurückgegeben
  if (handle_result == 1) {
    return {
        .status = recv_status::COBS_FAILED, .errno_ = 0, .msg = std::nullopt};
  }

  else if (handle_result == 2) {
    return {
        .status = recv_status::ZPP_FAILED, .errno_ = 0, .msg = std::nullopt};
  }

  std::cout << GREEN
            << "PROTOCOL_LOG(from recv_msg_from_ready_to_read_fd): "
               "Received message of Type "
            << msgType_to_char(return_msg.type) << COLOR_RESET << '\n';

  return {.status = recv_status::OK, .errno_ = 0, .msg = return_msg};
}

// Utility Funktion fürs Logging, um Nachrichtentypen in die passenden Strings
// zu übersetzen
const constexpr char *msgType_to_char(msgType type) {
  switch (type) {
  case protocol::msgType::HANDSHAKE:
    return "HANDSHAKE";
    break;

  case msgType::REQUEST_CURRENT_CONFIG:
    return "REQUEST_CURRENT_CONFIG";
    break;

  case msgType::REQUEST_STORED_CONFIG:
    return "REQUEST_STORED_CONFIG";
    break;

  case msgType::SHARE_STORED_CONFIG:
    return "SHARE_STORED_CONFIG";
    break;

  default:
    return "Unknown msgType";
    break;
  }
}

const constexpr char *payload_to_char(bool payload) {
  if (payload == true) {
    return "true";
  } else {
    return "false";
  };
}

// Utility Funktion fürs Logging, um ID_tS in die passenden Strings
// zu übersetzen
const constexpr char *ID_t_to_char(ID_t tag) {
  if (tag == ID_t{CONFIG_GUI_IDENTIFICATION_TAG}) {
    return "CONFIG_GUI_IDENTIFICATION_TAG";
  } else if (tag == ID_t{CONFIG_FIRMWARE_IDENTIFICATION_TAG}) {
    return "CONFIG_FIRMWARE_IDENTIFICATION_TAG";
  }
  return "Unknown ID TAG";
}

} // namespace protocol
