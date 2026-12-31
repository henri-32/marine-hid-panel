idf_component_register(
	SRCS main.cpp
	INCLUDE_DIRS "." ".."
	PRIV_REQUIRES 
		comm_service
		msg_dispatcher
		configuration_service
)
