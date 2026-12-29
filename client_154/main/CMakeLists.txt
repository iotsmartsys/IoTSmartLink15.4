# The "App Client" menu (Kconfig.projbuild) chooses exactly one product
# firmware and one board model; this file is the only place that translates
# that choice into sources. Nothing else in the project reads these symbols,
# and no variant is compiled to be selected at runtime.
set(srcs "app_main.cpp")

# The menu itself is declared by this component, so its CONFIG_ symbols only
# exist after the early requirements-expansion pass. Sources are irrelevant in
# that pass, which is why the selection runs afterwards.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    if(CONFIG_IOTSMARTLINK154_PRODUCT_SINGLE_SMART_PLUG)
        list(APPEND srcs "firmwares/single_smart_plug.cpp")
        set(selected_product "Single smart plug")
        set(required_resources digital_output user_button)
    elseif(CONFIG_IOTSMARTLINK154_PRODUCT_DOOR_SENSOR_BATTERY_H2)
        list(APPEND srcs "firmwares/door_sensor_battery_h2.cpp")
        set(selected_product "Door sensor battery H2")
        set(required_resources digital_input user_button)
        if(CONFIG_IOTSMARTLINK154_ENABLE_DEEP_SLEEP)
            list(APPEND required_resources wake_led)
        endif()
        if(CONFIG_IOTSMARTLINK154_ENABLE_BATTERY_LEVEL)
            list(APPEND required_resources battery_measurement)
        endif()
    elseif(CONFIG_IOTSMARTLINK154_PRODUCT_PRESENCE_SENSOR_BATTERY_H2)
        list(APPEND srcs "firmwares/presence_sensor_battery_h2.cpp")
        set(selected_product "Presence sensor battery H2")
        set(required_resources digital_input user_button)
        if(CONFIG_IOTSMARTLINK154_ENABLE_DEEP_SLEEP)
            list(APPEND required_resources wake_led)
        endif()
        if(CONFIG_IOTSMARTLINK154_ENABLE_BATTERY_LEVEL)
            list(APPEND required_resources battery_measurement)
        endif()
    elseif(CONFIG_IOTSMARTLINK154_PRODUCT_LIGHT_SENSOR_BATTERY_H2)
        list(APPEND srcs "firmwares/light_sensor_battery_h2.cpp")
        set(selected_product "Light sensor battery H2")
        set(required_resources light_measurement)
        if(CONFIG_IOTSMARTLINK154_ENABLE_BATTERY_LEVEL)
            list(APPEND required_resources battery_measurement)
        endif()
    else()
        message(FATAL_ERROR
            "No product firmware selected in the App Client menu. "
            "Choose one under 'App Client > Product firmware'.")
    endif()

    if(CONFIG_IOTSMARTLINK154_BOARD_CURRENT_CLIENT_ESP32H2_WIRING)
        list(APPEND srcs "boards/current_client_esp32h2_wiring.cpp")
        set(selected_board "Current client ESP32-H2 wiring")
        set(offered_resources digital_output user_button)
    elseif(CONFIG_IOTSMARTLINK154_BOARD_BATTERY_DIGITAL_SENSOR_H2)
        list(APPEND srcs "boards/battery_digital_sensor_h2.cpp")
        set(selected_board "Battery Digital Sensor H2")
        # digital_input_wakeup is offered only because this board wires its digital
        # input to a GPIO the target accepts as an external wakeup source.
        set(offered_resources digital_input user_button wake_led
                              digital_input_wakeup battery_measurement)
    elseif(CONFIG_IOTSMARTLINK154_BOARD_LIGHT_SENSOR_H2)
        list(APPEND srcs "boards/light_sensor_h2.cpp")
        set(selected_board "Light Sensor H2")
        set(offered_resources light_measurement battery_measurement)
    else()
        message(FATAL_ERROR
            "No board model selected in the App Client menu for "
            "IDF_TARGET=${IDF_TARGET}. 'Current client ESP32-H2 wiring' and "
            "'Battery Digital Sensor H2' and 'Light Sensor H2' are compatible with "
            "esp32h2 only; run 'idf.py set-target esp32h2' or add a board "
            "model for this target.")
    endif()

    if(CONFIG_IOTSMARTLINK154_ENABLE_DEEP_SLEEP OR
       CONFIG_IOTSMARTLINK154_PRODUCT_LIGHT_SENSOR_BATTERY_H2)
        if(NOT CONFIG_IOTSMARTLINK154_ENABLE_PERIODIC_WAKEUP AND
           NOT CONFIG_IOTSMARTLINK154_ENABLE_GPIO_WAKEUP)
            message(FATAL_ERROR
                "Incompatible App Client composition: product '${selected_product}' "
                "requires at least one deep-sleep wakeup source (timer or GPIO).")
        endif()
        if(CONFIG_IOTSMARTLINK154_ENABLE_GPIO_WAKEUP)
            if(CONFIG_IOTSMARTLINK154_PRODUCT_LIGHT_SENSOR_BATTERY_H2)
                message(FATAL_ERROR
                    "Incompatible App Client composition: product '${selected_product}' "
                    "does not support GPIO wakeup.")
            endif()
            list(APPEND required_resources digital_input_wakeup)
        endif()
    endif()

    foreach(required_resource IN LISTS required_resources)
        if(NOT required_resource IN_LIST offered_resources)
            message(FATAL_ERROR
                "Incompatible App Client composition: product "
                "'${selected_product}' with board '${selected_board}' is "
                "missing physical resource '${required_resource}'.")
        endif()
    endforeach()
endif()

idf_component_register(SRCS ${srcs}
                       INCLUDE_DIRS "."
                       REQUIRES issp_app_154)
