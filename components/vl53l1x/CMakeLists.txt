idf_component_register(
    SRCS "vl53l1_platform.c" "VL53l1X_api.c"
    INCLUDE_DIRS "."
    REQUIRES driver freertos
    )