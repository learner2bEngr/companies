```markdown
.
|___gbms_firmware_m0
|   |---[F] .gitignore
|   |---[F] CMakeLists.txt
|   |---[F] Kconfig
|   |---[F] LICENSE
|   |---[F] README.md
|   |---[F] STM32H753.svd
|   +---[D] debug
|   +---[D] boards
|   |   +---[D] arm
|   |       +---[D] g_bms
|   |           |---[F] Kconfig.board
|   |           |---[F] Kconfig.defconfig
|   |           |---[F] arduino_r3_connector.dtsi
|   |           |---[F] board.cmake
|   |           +---[D] doc
|   |           |   +---[D] img
|   |           |   |   |---[F] nucleo_h753zi.jpg
|   |           |   |---[F] index.rst
|   |           |---[F] g_bms.dts
|   |           |---[F] g_bms.yaml
|   |           |---[F] g_bms_defconfig
|   |           +---[D] support
|   |               |---[F] openocd.cfg
|   +---[D] docs
|   |   |---[F] External_toolchain.md
|   |   +---[D] project_structure
|   |   |   |---[F] project_structure.py
|   |   |   |---[F] projectstructure.md
|   |   |---[F] projectstructure.md
|   +---[D] drivers
|   |   |---[F] CMakeLists.txt
|   |   |---[F] Kconfig
|   |   +---[D] sensor
|   |       |---[F] CMakeLists.txt
|   |       |---[F] Kconfig
|   |       +---[D] aht10
|   |       |   |---[F] CMakeLists.txt
|   |       |   |---[F] Kconfig
|   |       |   |---[F] aht10.c
|   |       +---[D] examplesensor
|   |           |---[F] CMakeLists.txt
|   |           |---[F] Kconfig
|   |           |---[F] examplesensor.c
|   +---[D] dts
|   |   +---[D] bindings
|   |   |   +---[D] sensor
|   |   |       |---[F] asair,aht10.yaml
|   |   |       |---[F] zephyr,examplesensor.yaml
|   |   |---[F] vendor-prefixes.txt
|   +---[D] include
|   |   |---[F] bq76952_drv_api.h
|   |   |---[F] gbms_log.h
|   |---[F] initial_setup.py
|   |---[F] openocd_attach.cfg
|   |---[F] openocd_launch.cfg
|   +---[D] samples
|   |   +---[D] aht10_custom_driver
|   |   |   |---[F] CMakeLists.txt
|   |   |   |---[F] Kconfig
|   |   |   |---[F] VERSION
|   |   |   +---[D] boards
|   |   |   |   |---[F] g_bms.overlay
|   |   |   |---[F] debug.conf
|   |   |   |---[F] prj.conf
|   |   |   |---[F] sample.yaml
|   |   |   +---[D] src
|   |   |       |---[F] main.c
|   |   +---[D] logging
|   |       |---[F] CMakeLists.txt
|   |       |---[F] Kconfig
|   |       |---[F] README.md
|   |       |---[F] VERSION
|   |       |---[F] debug.conf
|   |       |---[F] prj.conf
|   |       |---[F] sample.yaml
|   |       +---[D] src
|   |           |---[F] button.c
|   |           |---[F] button.h
|   |           |---[F] led_pwm.h
|   |           |---[F] main.c
|   |           |---[F] pwm.c
|   +---[D] scripts
|   |   |---[F] example_west_command.py
|   |   |---[F] west-commands.yml
|   +---[D] src
|   |   |---[F] CMakeLists.txt
|   |   |---[F] Kconfig
|   |   |---[F] VERSION
|   |   +---[D] algorithms
|   |   |   +---[D] soc
|   |   |   |   |---[F] CMakeLists.txt
|   |   |   |   +---[D] cc
|   |   |   |   |   |---[F] CMakeLists.txt
|   |   |   |   |   |---[F] columb_count.c
|   |   |   |   |   |---[F] columb_count.h
|   |   |   |   +---[D] ekf
|   |   |   |       |---[F] CMakeLists.txt
|   |   |   |       |---[F] ekf.c
|   |   |   |       |---[F] ekf.h
|   |   |   |       |---[F] ekf_init.c
|   |   |   |       |---[F] ekf_init.h
|   |   |   |       |---[F] matrix_operators.c
|   |   |   |       |---[F] matrix_operators.h
|   |   |   |       |---[F] ocv.c
|   |   |   |       |---[F] ocv.h
|   |   |   |       |---[F] soc_lib.c
|   |   |   |       |---[F] soc_lib.h
|   |   |   +---[D] soh
|   |   |   |   |---[F] CMakeLists.txt
|   |   |   |   |---[F] IR_SoH.c
|   |   |   |   |---[F] IR_SoH.h
|   |   |   +---[D] sol
|   |   |       |---[F] CMakeLists.txt
|   |   |       |---[F] SoL.c
|   |   |       |---[F] SoL.h
|   |   +---[D] boards
|   |   |   |---[F] g_bms.overlay
|   |   +---[D] bq76952_driver
|   |   |   |---[F] CMakeLists.txt
|   |   |   |---[F] bq76952.overlay
|   |   |   |---[F] bq76952_drv_api.c
|   |   |   |---[F] bq76952_drv_interface.c
|   |   |   |---[F] bq76952_drv_interface.h
|   |   |   |---[F] bq76952_drv_utility.c
|   |   |   |---[F] bq76952_drv_utility.h
|   |   |   |---[F] bq76952_register.h
|   |   +---[D] common
|   |   |   |---[F] soc_common.h
|   |   +---[D] communication
|   |   |   |---[F] CMakeLists.txt
|   |   |   |---[F] protocol.h
|   |   |   |---[F] protocol_update.c
|   |   |   |---[F] uart_comm.c
|   |   |   |---[F] uart_comm.h
|   |   +---[D] data_logger
|   |   |   |---[F] CMakeLists.txt
|   |   |   |---[F] data_logger.c
|   |   |   |---[F] data_logger.h
|   |   |---[F] debug.conf
|   |   +---[D] display
|   |   |   |---[F] CMakeLists.txt
|   |   |   |---[F] display.c
|   |   |   |---[F] display.h
|   |   |---[F] main.c
|   |   |---[F] prj.conf
|   |   |---[F] sample.yaml
|   |---[F] west.yml
|   +---[D] zephyr
|       |---[F] module.yml
```
