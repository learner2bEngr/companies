#-------------------------------------------------------------------------------
# Zephyr GBMS Application
#
# Copyright (c) 2021 Gyan Samhita PVT LTD
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.13.1)
set(CMAKE_C_STANDARD 17)
# Ensure that the C11 standard is strictly adhered to
set(CMAKE_C_STANDARD_REQUIRED ON)
set(DTC_OVERLAY_FILE bq76952_driver/bq76952.overlay;boards/g_bms.overlay)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(app LANGUAGES C)

add_subdirectory(algorithms/soc)
add_subdirectory(algorithms/soh)
add_subdirectory(algorithms/sol)
add_subdirectory(display)
add_subdirectory(data_logger)
add_subdirectory(bq76952_driver)
add_subdirectory(communication)
add_subdirectory(thingset)

target_sources(app PRIVATE main.c)


zephyr_include_directories(common)
zephyr_include_directories(algorithms/soc)
zephyr_include_directories(algorithms/soh)
zephyr_include_directories(algorithms/sol)
zephyr_include_directories(communication)
zephyr_include_directories(thingset)
zephyr_include_directories(display)
