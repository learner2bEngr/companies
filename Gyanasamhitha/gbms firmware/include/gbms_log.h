/*
 * Copyright (c) 2012-2014 Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef GBMS_LOG_H
#define GBMS_LOG_H
#include <zephyr/logging/log.h>



#define GBMS_LOG_ERR(...)    LOG_ERR(__VA_ARGS__)
#define GBMS_LOG_WRN(...)    LOG_WRN(__VA_ARGS__)
#define GBMS_LOG_INF(...)    LOG_INF(__VA_ARGS__)
#define GBMS_LOG_DBG(...)    LOG_DBG(__VA_ARGS__)

#define GBMS_LOG_REGISTER(...)    LOG_MODULE_REGISTER(__VA_ARGS__)
#define GBMS_LOG_DECLARE(...)    LOG_MODULE_DECLARE(__VA_ARGS__)

#endif