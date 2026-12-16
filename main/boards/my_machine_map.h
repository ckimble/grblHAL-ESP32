/*
  my_machine_map.h - PiBot V5.88 Ultra, wired to match Craig's FluidNC config.yaml

  Goes in: main/boards/my_machine_map.h  (selected with -DBOARD_MY_MACHINE)

  Why a custom map instead of BOARD_PIBOT_5_88_ULTRA:
  grblHAL's stock PiBot map puts Z on DRV3 and uses different GPIOs for limits,
  probe and laser. This map keeps the wiring exactly as it is under FluidNC:

    DRV1 = X        limit GPIO42
    DRV2 = Y        limit GPIO41
    DRV3 = Y2       limit GPIO40   (ganged + auto-squared with Y)
    DRV4 = Z        limit GPIO39   (homes to +)
    Probe GPIO38, Toolsetter GPIO37, E-stop GPIO36
    Laser PWM GPIO4, RS485 (Huanyang) TX GPIO12 / RX GPIO11
*/

#ifndef CONFIG_IDF_TARGET_ESP32S3
#error "PiBot V5.88 Ultra has an ESP32-S3, select an ESP32-S3 build!"
#endif

#include "use_i2s_out.h"

#define BOARD_NAME "PiBot V5.88 Ultra (Flat5 wiring)"

// SPI
#define SPI_MISO_PIN            GPIO_NUM_2
#define SPI_MOSI_PIN            GPIO_NUM_1
#define SPI_SCK_PIN             GPIO_NUM_21

// I2S shift-register outputs (step/dir/enable)
#define I2S_OUT_BCK             GPIO_NUM_16
#define I2S_OUT_DATA            GPIO_NUM_17
#define I2S_OUT_WS              GPIO_NUM_18

// SD card
#if SDCARD_ENABLE
#define SD_CS_PIN               GPIO_NUM_9
#endif

// DRV1 - X
#define X_STEP_PIN              I2SO(2)
#define X_DIRECTION_PIN         I2SO(1)
#define X_ENABLE_PIN            I2SO(0)
#define X_LIMIT_PIN             GPIO_NUM_42

// DRV2 - Y
#define Y_STEP_PIN              I2SO(5)
#define Y_DIRECTION_PIN         I2SO(4)
#define Y_ENABLE_PIN            I2SO(7)
#define Y_LIMIT_PIN             GPIO_NUM_41

// DRV4 - Z
#define Z_STEP_PIN              I2SO(13)
#define Z_DIRECTION_PIN         I2SO(12)
#define Z_ENABLE_PIN            I2SO(15)
#define Z_LIMIT_PIN             GPIO_NUM_39

// DRV3 - second Y motor (ganged, auto-squared)
#if N_ABC_MOTORS >= 1
#define M3_AVAILABLE
#define M3_STEP_PIN             I2SO(10)
#define M3_DIRECTION_PIN        I2SO(9)
#define M3_ENABLE_PIN           I2SO(8)
#if M3_LIMIT_ENABLE
#define M3_LIMIT_PIN            GPIO_NUM_40
#endif
#endif

#if N_ABC_MOTORS > 1
#error "This map only has four drivers wired."
#endif

// Outputs
#define AUXOUTPUT0_PIN          GPIO_NUM_4   // Laser PWM (5V PWM header)

// Laser = driver PWM spindle. No real enable/dir pin, so use the dummy enable.
#if DRIVER_SPINDLE_ENABLE & SPINDLE_PWM
#define SPINDLE_PWM_PIN         AUXOUTPUT0_PIN
#endif
#if DRIVER_SPINDLE_ENABLE & SPINDLE_ENA
#define SPINDLE_ENABLE_PIN      SPINDLE_ENABLE_DUMMY_PIN
#endif

// Inputs
#define AUXINPUT0_PIN           GPIO_NUM_38  // Probe
#define AUXINPUT1_PIN           GPIO_NUM_37  // Toolsetter
#define AUXINPUT2_PIN           GPIO_NUM_36  // E-stop

#if PROBE_ENABLE
#define PROBE_PIN               AUXINPUT0_PIN
#endif

#if TOOLSETTER_ENABLE
#define TOOLSETTER_PIN          AUXINPUT1_PIN
#endif

// Only E-stop is wired - no feed hold / cycle start buttons
#undef CONTROL_ENABLE
#define CONTROL_ENABLE          CONTROL_HALT
#define RESET_PIN               AUXINPUT2_PIN

// UART1 - RS485 for the Huanyang VFD (auto-direction transceiver, no DE pin)
#define SERIAL1_PORT            1
#define UART1_RX_PIN            GPIO_NUM_11
#define UART1_TX_PIN            GPIO_NUM_12
#if MODBUS_ENABLE && (MODBUS_ENABLE & MODBUS_RTU_ENABLED)
#define MODBUS_RTU_STREAM 1
#endif