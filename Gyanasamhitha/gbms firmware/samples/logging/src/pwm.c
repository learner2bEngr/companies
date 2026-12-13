#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/pwm.h>
#include <inttypes.h>
#include  <gbms_log.h>
#include "led_pwm.h"

GBMS_LOG_DECLARE(app, LOG_LEVEL_INF);

static const struct pwm_dt_spec pwm_led0 = PWM_DT_SPEC_GET(PWM_LED0);
static uint32_t pulse_width = 0U;
static uint32_t step = pwm_led0.period / NUM_STEPS;
static uint8_t dir = 1U;
static int ret;

int pwm_init(void)
{

	printk("PWM-based LED fade\n");

	if (!pwm_is_ready_dt(&pwm_led0)) {
		printk("Error: PWM device %s is not ready\n",
		       pwm_led0.dev->name);
		return 0;
	}
    return 0;
}

int start_pwm(void)
{
    // step = pwm_led0.period / NUM_STEPS;
    ret = pwm_set_pulse_dt(&pwm_led0, pulse_width);
    if (ret) {
        printk("Error %d: failed to set pulse width\n", ret);
        return 0;
    }

    if (dir) {
        pulse_width += step;
        if (pulse_width >= pwm_led0.period) {
            pulse_width = pwm_led0.period - step;
            dir = 0U;
        }
    } else {
        if (pulse_width >= step) {
            pulse_width -= step;
        } else {
            pulse_width = step;
            dir = 1U;
        }
    }
    GBMS_LOG_INF("%s\n,pwm_cycle completed", CONFIG_BOARD);
    k_sleep(K_MSEC(SLEEP_MSEC));
    return 0;
}