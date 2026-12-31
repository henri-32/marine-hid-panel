idf_component_register(SRCS "init_comm_service.cpp" "comm_service.cpp" "../../../third_party/cobs-c/cobs.c"

	REQUIRES 
		esp_event
		esp_wifi
		nvs_flash 
		lwip
		msg_dispatcher

	INCLUDE_DIRS 
		"." 
		"../../../shared"
		"../../../third_party"
)

if(DEBUG_LOG)
	target_compile_definitions(${COMPONENT_LIB} PRIVATE DEBUG_LOG)
endif()
