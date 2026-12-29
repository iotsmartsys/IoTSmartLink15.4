#include "boards/board_model.hpp"
#include "sdkconfig.h"
#include "soc/adc_channel.h"

#ifndef CONFIG_IDF_TARGET_ESP32H2
#error "Board model 'Battery Digital Sensor H2' supports only IDF_TARGET=esp32h2."
#endif

namespace client154
{
    namespace
    {
        // GPIO 14 is inside the range the ESP32-H2 accepts as an external wakeup
        // source, which is what lets this board offer the digital_input_wakeup resource.
        constexpr DigitalInputResource kDigitalInput = {
            .pin = static_cast<gpio_num_t>(CONFIG_IOTSMARTLINK154_BOARD_DIGITAL_INPUT_GPIO),
            .activeHigh = true,
            .pull = InputPull::PullUp,
        };
#if CONFIG_IOTSMARTLINK154_ENABLE_GPIO_WAKEUP
        static_assert(kDigitalInput.pin >= GPIO_NUM_7 && kDigitalInput.pin <= GPIO_NUM_14,
                      "App Client composition rejected: digital input GPIO does not "
                      "support EXT1 wakeup on ESP32-H2");
#endif
        constexpr UserButtonResource kUserButton = {
            .pin = static_cast<gpio_num_t>(CONFIG_IOTSMARTLINK154_FACTORY_RESET_GPIO),
            .activeLow = true,
        };
        constexpr WakeLedResource kWakeLed = {
            .pin = GPIO_NUM_13,
            .activeHigh = true,
        };
        constexpr BatteryMeasurementResource kBatteryMeasurement = {
            .unit = ADC_UNIT_1,
            .channel = ADC_CHANNEL_0,
            .attenuation = ADC_ATTEN_DB_12,
            .rTopOhms = 470000U,
            .rBottomOhms = 220000U,
        };
        static_assert(kUserButton.pin != kDigitalInput.pin,
                      "App Client composition rejected: factory reset GPIO collides "
                      "with digital_input");
#if CONFIG_IOTSMARTLINK154_ENABLE_DEEP_SLEEP
        static_assert(kUserButton.pin != kWakeLed.pin,
                      "App Client composition rejected: factory reset GPIO collides "
                      "with wake_led");
#endif
#if CONFIG_IOTSMARTLINK154_ENABLE_BATTERY_LEVEL
        static_assert(kUserButton.pin !=
                          static_cast<gpio_num_t>(ADC1_CHANNEL_0_GPIO_NUM),
                      "App Client composition rejected: factory reset GPIO collides "
                      "with battery_measurement");
#endif
    }

    const DigitalInputResource &selectedDigitalInput()
    {
        return kDigitalInput;
    }

    const UserButtonResource &selectedUserButton()
    {
        return kUserButton;
    }

    const WakeLedResource &selectedWakeLed()
    {
        return kWakeLed;
    }

    const BatteryMeasurementResource &selectedBatteryMeasurement()
    {
        return kBatteryMeasurement;
    }

} // namespace client154
