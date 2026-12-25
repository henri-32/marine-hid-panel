idf_component_register(SRCS "msg_dispatcher.cpp"
	REQUIRES
		configuration_service

	INCLUDE_DIRS 
		"." 
		"../../../shared"
		"../../../third_party"
)
