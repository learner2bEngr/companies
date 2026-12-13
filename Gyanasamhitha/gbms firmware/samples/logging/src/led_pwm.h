#define NUM_STEPS	25U
#define SLEEP_MSEC	25U

#define PWM_LED0	DT_ALIAS(pwm_led0)
#if !DT_NODE_HAS_STATUS( PWM_LED0 , okay)
#error "Unsupported board: PWM_LED0 devicetree alias is not defined"
#endif


int pwm_init(void);
int start_pwm(void);