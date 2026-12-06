idf_component_register(SRCS "init.cpp" "tcp_server.cpp"
	REQUIRES 
		esp_event
		esp_wifi
		nvs_flash 

	INCLUDE_DIRS "." )
