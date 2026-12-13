#pragma once



// Initialisierung der Netzwerkfunktionalität
void initialize_config_network();

/* Wrapper, welche die Netzwerkfunktionalität der Firmware steuern. An diese
 * sind verschwiedene Netzwerktasks geknüpft, sodass diese Wrapper die
 * semantische Gesamtabsicht verdeutlichen
 */
void start_config_network();
void stop_config_network();
