idf_component_register(SRCS "init.cpp" "tcp_server.cpp"
	REQUIRES 
		esp_event
		esp_wifi
		nvs_flash 
		lwip

	INCLUDE_DIRS 
		"." 
		"../../../shared_types"
)
