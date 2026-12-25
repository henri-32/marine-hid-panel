idf_component_register(
	SRCS main.cpp
	INCLUDE_DIRS "." ".."
	PRIV_REQUIRES 
		configuration_interface
		msg_dispatcher
		configuration_service
)
