/*
 * Copyright (c) 2021 Nordic Semiconductor ASA
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/drivers/sensor.h>
#include <app_version.h>

#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(main, CONFIG_APP_LOG_LEVEL);

int main(void)
{
	int ret;
	const struct device * sensor_i2c;
	printk("Zephyr Example Application %s\n", APP_VERSION_STRING);

	printk("Zephyr test 12345 Example Application %s\n", APP_VERSION_STRING);
	sensor_i2c = DEVICE_DT_GET(DT_NODELABEL(aht10));
	
	if (!device_is_ready(sensor_i2c)) {
		LOG_ERR("Sensor not ready");
		printk("Zephyr sensor failed Example Application %s\n", APP_VERSION_STRING);
		return 0;
	}
	printk("Zephyr test 123 Example Application %s\n", APP_VERSION_STRING);
	while (1) {
		struct sensor_value val;
		printk("Zephyr test Example Application %s\n", APP_VERSION_STRING);
		
		ret = sensor_sample_fetch(sensor_i2c);
		if (ret < 0) {
			LOG_ERR("Could not fetch sample (%d)", ret);
			return 0;
		}
		ret = sensor_channel_get(sensor_i2c, SENSOR_CHAN_AMBIENT_TEMP, &val);
		if (ret < 0) {
			LOG_ERR("Could not get temperature sample (%d)", ret);
			return 0;
		}

		printk("Sensor temperature value: %d\n", val.val1);

		ret = sensor_channel_get(sensor_i2c, SENSOR_CHAN_HUMIDITY, &val);
		if (ret < 0) {
			LOG_ERR("Could not get humidity sample (%d)", ret);
			return 0;
		}

		printk("Sensor humidity value: %d\n", val.val1);

		k_sleep(K_MSEC(1000));
	}

	return 0;
}

