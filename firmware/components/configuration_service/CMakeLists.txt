idf_component_register(SRCS "configuration_service.cpp"

	REQUIRES
		nvs_flash
		msg_dispatcher

	INCLUDE_DIRS
		"."
		"../../../shared"
		"../../../third_party"
)
