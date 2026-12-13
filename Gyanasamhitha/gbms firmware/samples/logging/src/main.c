/*
 * Copyright (c) 2016 Intel Corporation
 * Copyright (c) 2020 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file Sample app to demonstrate PWM-based LED fade
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/sys/util.h>
#include <inttypes.h>
#include  <gbms_log.h>

GBMS_LOG_REGISTER(app, LOG_LEVEL_INF);



extern int pwm_init(void);
extern int start_pwm(void);
extern int button_init(void);



void init(void)
{
	pwm_init();
	button_init();
	
}

int main(void)
{
	init();
	GBMS_LOG_ERR("Hello World! %s\n", CONFIG_BOARD);
	GBMS_LOG_WRN("Hello World! %s\n", CONFIG_BOARD);
	GBMS_LOG_INF("Hello World! %s\n", CONFIG_BOARD);
	GBMS_LOG_DBG("Hello World! %s\n", CONFIG_BOARD);
	while (1) {
		start_pwm();
		
		k_msleep(2);
	}
	return 0;
}
