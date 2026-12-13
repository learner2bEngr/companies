/*
 * Copyright (c) 2021 Nordic Semiconductor ASA
 * SPDX-License-Identifier: Apache-2.0
 */

#define DT_DRV_COMPAT asair_aht10

#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/drivers/sensor.h>

#include <zephyr/logging/log.h>
#define AHTX0_CMD_CALIBRATE 0xE1     ///< Calibration command
#define AHTX0_CMD_TRIGGER 0xAC       ///< Trigger reading command
#define AHTX0_CMD_SOFTRESET 0xBA     ///< Soft reset command
#define AHTX0_STATUS_BUSY 0x80       ///< Status bit for busy
#define AHTX0_STATUS_CALIBRATED 0x08 ///< Status bit for calibrated

LOG_MODULE_REGISTER(aht10, CONFIG_SENSOR_LOG_LEVEL);

struct aht10_data {
	int temp;
	int hum;
};

struct aht10_config {
	struct i2c_dt_spec bus;
};

static int aht10_getStatus(const struct device *dev) {
	uint8_t val = 0;
	const struct aht10_config *cfg = dev->config;
	int rc;

	rc = i2c_read_dt(&cfg->bus,(uint8_t *)&val, 1);
	if (rc < 0) {
		return rc;
	}
	return val;
}


static int aht10_calibrate(const struct device *dev)
{
	int rc;
	const struct aht10_config *cfg = dev->config;
	uint8_t cmd[3];
	cmd[0] = AHTX0_CMD_CALIBRATE;
	cmd[1] = 0x08;
	cmd[2] = 0x00;

	rc = i2c_write_dt(&cfg->bus, cmd, 3);
	if (rc < 0) {
		LOG_ERR("%s, Failed to WRITE!",dev->name);
		return rc;
	}
	while (aht10_getStatus(dev) & AHTX0_STATUS_BUSY) {
		LOG_INF("%s, BUSY COMING!",dev->name);
    	k_msleep(10);
  	}
	while (!(aht10_getStatus(dev) & AHTX0_STATUS_CALIBRATED)) {
		LOG_ERR("%s,HERE NOT CALIBRATED !",dev->name);
    	return -EAGAIN;
  	}
	LOG_INF("%s, SUCCESS FULL!",dev->name);
	return 0;
}


static int aht10_reset(const struct device *dev)
{
	int rc;
	const struct aht10_config *cfg = dev->config;

	k_msleep(20);
	uint8_t cmd = AHTX0_CMD_SOFTRESET;
	rc = i2c_write_dt(&cfg->bus, &cmd, 1);
	if (rc < 0) {
		LOG_ERR("%s, Failed to reset the aht10!",dev->name);
		return rc;
	}
	k_msleep(20);
	while (aht10_getStatus(dev) & AHTX0_STATUS_BUSY) {
    	k_msleep(10);
  	}
	return 0;
}


static int aht10_sample_fetch(const struct device *dev,
				      enum sensor_channel chan)
{
	const struct aht10_config *config = dev->config;
	struct aht10_data *data = dev->data;

	int rc;
	(void)chan;
	uint8_t cmd[3] = {AHTX0_CMD_TRIGGER, 0x33, 0};

	/* Start the measurement */
	rc = i2c_write_dt(&config->bus, cmd, 3);
	if (rc < 0) {
		LOG_ERR("%s, Failed to start measurement!",
			dev->name);
		return rc;
	}
	while (aht10_getStatus(dev) & AHTX0_STATUS_BUSY) {
    	k_msleep(10);
  	}
	uint8_t data_sample[6] = {0};
	rc = i2c_read_dt(&config->bus,(uint8_t *)data_sample, 6);

	uint32_t tdata = data_sample[3] & 0x0F;
	tdata <<= 8;
	tdata |= data_sample[4];
	tdata <<= 8;
	tdata |= data_sample[5];
	data->temp = ((float)tdata * 200 / 0x100000) - 50;

	uint32_t h = data_sample[1];
	h <<= 8;
	h |= data_sample[2];
	h <<= 4;
	h |= data_sample[3] >> 4;
	data->hum = ((float)h * 100) / 0x100000;

	return 0;
}

static int aht10_channel_get(const struct device *dev,
				     enum sensor_channel chan,
				     struct sensor_value *val)
{
	struct aht10_data *data = dev->data;

	if (chan != SENSOR_CHAN_AMBIENT_TEMP
		&&
		chan != SENSOR_CHAN_HUMIDITY) {
		return -ENOTSUP;
	}
	if(chan == SENSOR_CHAN_AMBIENT_TEMP){
		val->val1 = data->temp;
	}
	if(chan == SENSOR_CHAN_HUMIDITY){
		val->val1 = data->hum;
	}


	return 0;
}

static const struct sensor_driver_api aht10_api = {
	.sample_fetch = &aht10_sample_fetch,
	.channel_get = &aht10_channel_get,
};

static int aht10_init(const struct device *dev)
{
	const struct aht10_config *config = dev->config;
	if (!device_is_ready(config->bus.bus)) {
		LOG_ERR("I2C dev %s not ready", config->bus.bus->name);
		return -ENODEV;
	}

	if(aht10_reset(dev) !=0){
		LOG_ERR("I2C dev %s not properly resetted", config->bus.bus->name);
		return -EAGAIN;
	}
	if(aht10_calibrate(dev) !=0){
		LOG_ERR("I2C dev %s not properly CALIBRATED", config->bus.bus->name);
		return -EAGAIN;
	}

	return 0;
}

#define AHT10_INIT(i)						       \
	static struct aht10_data aht10_data_##i;	       \
									       \
	static const struct aht10_config aht10_config_##i = {  \
		.bus = I2C_DT_SPEC_INST_GET(i),		       \
	};								       \
									       \
	SENSOR_DEVICE_DT_INST_DEFINE(i, aht10_init, NULL,		       \
			      &aht10_data_##i,			       \
			      &aht10_config_##i, POST_KERNEL,	       \
			      CONFIG_SENSOR_INIT_PRIORITY, &aht10_api);

DT_INST_FOREACH_STATUS_OKAY(AHT10_INIT)
