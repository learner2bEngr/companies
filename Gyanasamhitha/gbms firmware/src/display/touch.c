#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>
#include <zephyr/drivers/gpio.h>
#include <lvgl.h>
#include <stdio.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <lvgl_input_device.h>
#include <stdlib.h>
#include "touch.h"

#include "display_ui.h"

#define LOG_LEVEL CONFIG_LOG_DEFAULT_LEVEL
#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(app);



struct touchpad_data {
    bool pressed;
    int16_t last_x;
    int16_t last_y;
};

struct touchpad_data touchpad_data_last={0};

static const struct device *touch_dev=NULL;
static int32_t cur_scr_idx;
lv_obj_t *touch_screen[NUM_TOUCH_SCREENS];
// lv_obj_t *touch_scr_label[NUM_TOUCH_SCREENS] ;

lv_indev_t * indev_touchpad;
char buffer_t[11][128];
lv_obj_t *touch_scr_TextArea[11];
lv_obj_t *_touch_scr_TextArea[2][(NUM_TOUCH_SCREENS*2)+1];
uint32_t scr_bg_colour[NUM_TOUCH_SCREENS-1]={0x2DD0E2,0x473CBB,0xCA133A,0xB3B30D};
uint32_t label_bg_colour[NUM_TOUCH_SCREENS-1]={0x1B0E56,0x393E0D,0x870776,0x1B0E56};
lv_obj_t *touch_scr_label[NUM_TOUCH_SCREENS+3];
char label_buf[NUM_TOUCH_SCREENS-1][128]={"Each cell Voltage","Each cell SOC","Each cell SOH","Each cell SOL"};

static u_int16_t pack_voltage;
static int16_t voltage[16]={0};

struct xpt2046_data {
	const struct device *dev;
	struct gpio_callback int_gpio_cb;
	struct k_work work;
	struct k_work_delayable dwork;
	uint8_t rbuf[9];
	uint32_t last_x;
	uint32_t last_y;
	bool pressed;
};

void update_screen(uint32_t idx)
{
    if (idx < NUM_TOUCH_SCREENS)
    {
        lv_task_handler();
        lv_disp_load_scr(touch_screen[idx]);
        lv_task_handler();
    }
}

    
void load_next_screen(void)
{
    cur_scr_idx += 1 ;

    if(cur_scr_idx > NUM_TOUCH_SCREENS - 1)
    {
        cur_scr_idx = 0;
    }
    update_screen(cur_scr_idx);
}

void load_prev_screen(void)
{
    cur_scr_idx -= 1;

    if(cur_scr_idx < 0)
    {
        cur_scr_idx = NUM_TOUCH_SCREENS - 1;
    }
    update_screen(cur_scr_idx);
}

/*Return true is the touchpad is pressed*/
bool touchpad_is_pressed(void)
{
    struct xpt2046_data *xpt_data = (struct xpt2046_data *)touch_dev->data;
    

    return xpt_data->pressed;
}

/*Get the x and y coordinates if the touchpad is pressed*/
void touchpad_get_xy(lv_coord_t * x, lv_coord_t * y)
{
    struct xpt2046_data *xpt_data = (struct xpt2046_data *)touch_dev->data;

    *x= xpt_data->last_x;
    *y=xpt_data->last_y;
}

void touchpad_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data)
{
    static lv_coord_t start_x = 0;
    static lv_coord_t start_y = 0;
    static bool swipe_in_progress = false;
    lv_coord_t end_x = 0, end_y = 0;

    /* Save the pressed coordinates and the state */
    if (touchpad_is_pressed())
    {
        if (!swipe_in_progress)
        {
            /* Start of a swipe */
            touchpad_get_xy(&start_x, &start_y);
            swipe_in_progress = true;
        }
        data->state = LV_INDEV_STATE_PR;
    }
    else
    {
        if (swipe_in_progress)
        {
            /* End of a swipe */
            touchpad_get_xy(&end_x, &end_y);

            lv_coord_t delta_x = end_x - start_x;
            lv_coord_t delta_y = end_y - start_y;

            /* Check if it's a horizontal swipe */
            if (LV_ABS(delta_y) > LV_ABS(delta_x))
            {
                if (delta_y > 10) // Adjust this threshold based on your requirements
                {
                    /* Right swipe, load previous screen */
                    load_next_screen();
                }
                else if (delta_y < -10) // Adjust this threshold based on your requirements
                {
                    /* Left swipe, load next screen */
                    load_prev_screen();
                }
            }
            swipe_in_progress = false;
        }

        data->state = LV_INDEV_STATE_REL;
    }

    if (touchpad_data_last.pressed)
    {
        /* Set the last pressed coordinates only when touch is pressed */
        touchpad_data_last.last_x = end_x;
        touchpad_data_last.last_y = end_y;
    }
}

void get_update_vals_touch(void)
{
	gbms_bq76952_getvoltage_pack(&pack_voltage);
	// voltage scr 1
	snprintf(buffer_t[0], sizeof(buffer_t[0]), "%.1f %%", per(coulombs_pack_soc));
	snprintf(buffer_t[1], sizeof(buffer_t[1]), "%.1f A", (float)(battery_current));
	snprintf(buffer_t[2], sizeof(buffer_t[2]), "%.1f V", (float)(pack_voltage));
	// voltage scr 2
	for (int i = 0; i < 16; i++)
	{
		gbms_bq76952_getvoltage_cell(i, &voltage[i]);
	}
	snprintf(buffer_t[3], sizeof(buffer_t[3]), "1 %.1f\n2 %.1f\n3 %.1f\n4 %.1f\n5 %.1f\n6 %.1f\n7 %.1f\n8 %.1f",\
	(float)(voltage[0]),(float)(voltage[1]),(float)(voltage[2]),(float)(voltage[3]),(float)(voltage[4]),(float)(voltage[5]),(float)(voltage[6]),(float)(voltage[7]));
	snprintf(buffer_t[4], sizeof(buffer_t[4]), "9 %.1f\n10 %.1f\n11 %.1f\n12 %.1f\n13 %.1f\n14 %.1f\n15 %.1f\n16 %.1f",\
	(float)(voltage[8]),(float)(voltage[9]),(float)(voltage[10]),(float)(voltage[11]),(float)(voltage[12]),(float)(voltage[13]),(float)(voltage[14]),(float)(voltage[15]));
	//soc scr 3
	snprintf(buffer_t[5], sizeof(buffer_t[5]), "1 %.1f\n2 %.1f\n3 %.1f\n4 %.1f\n5 %.1f\n6 %.1f\n7 %.1f\n8 %.1f", \
	per(prevsoc[0]), per(prevsoc[1]), per(prevsoc[2]), per(prevsoc[3]), per(prevsoc[4]), per(prevsoc[5]), per(prevsoc[6]), per(prevsoc[7]));
    snprintf(buffer_t[6], sizeof(buffer_t[6]), "9  %.1f\n10 %.1f \n11 %.1f \n12 %.1f \n13 %.1f \n14 %.1f \n15 %.1f \n16 %.1f",\
	per(prevsoc[8]), per(prevsoc[9]),per(prevsoc[10]), per(prevsoc[11]),per(prevsoc[12]), per(prevsoc[13]),per(prevsoc[14]), per(prevsoc[15]));
	//soh scr 4
	snprintf(buffer_t[7], sizeof(buffer_t[7]), "1 %.1f\n2 %.1f\n3 %.1f\n4 %.1f\n5 %.1f\n6 %.1f\n7 %.1f\n8 %.1f", \
	per(soh_m2[0]),per(soh_m2[1]),per(soh_m2[2]),per(soh_m2[3]),per(soh_m2[4]),per(soh_m2[5]),per(soh_m2[6]),per(soh_m2[7]));
    snprintf(buffer_t[8], sizeof(buffer_t[8]), "9  %.1f\n10 %.1f \n11 %.1f \n12 %.1f \n13 %.1f \n14 %.1f \n15 %.1f \n16 %.1f", \
	per(soh_m2[8]),per(soh_m2[9]),per(soh_m2[10]),per(soh_m2[11]),per(soh_m2[12]),per(soh_m2[13]),per(soh_m2[14]),per(soh_m2[15]));
	//sol scr 5
	snprintf(buffer_t[9], sizeof(buffer_t[9]), "1 %.1f\n2 %.1f\n3 %.1f\n4 %.1f\n5 %.1f\n6 %.1f\n7 %.1f\n8 %.1f", \
	per(sol[0]),per(sol[1]),per(sol[2]),per(sol[3]),per(sol[4]),per(sol[5]),per(sol[6]),per(sol[7]));
   	snprintf(buffer_t[10], sizeof(buffer_t[10]), "9  %.1f\n10 %.1f \n11 %.1f \n12 %.1f \n13 %.1f \n14 %.1f \n15 %.1f \n16 %.1f",\
	per(sol[8]),per(sol[9]),per(sol[10]),per(sol[11]),per(sol[12]),per(sol[13]),per(sol[14]),per(sol[15]));
    //writting buffer into textarea
	for(int i=0;i<11;i++)
	{
		lv_textarea_set_text(touch_scr_TextArea[i],buffer_t[i]);
	}
}

void display_func(void)
{
    static lv_indev_drv_t indev_drv;
    const struct device *display_dev;
    display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
	if (!device_is_ready(display_dev)) {
		printk("Device not ready, aborting test");
		return ;
	}
    touch_dev =  DEVICE_DT_GET_OR_NULL(DT_NODELABEL(xpt2046));
    if (!device_is_ready(touch_dev)) {
	
        printk("Device touch not ready.\n");
    }
    ui_init();
    touch_screen[0]=ui_Screen1;
    touch_screen[1]=ui_Screen2;
    touch_screen[2]=ui_Screen3;
    touch_screen[3]=ui_Screen4;
    touch_screen[4]=ui_Screen5;
    
    /*Register a touchpad input device*/
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = touchpad_read;
    indev_touchpad = lv_indev_drv_register(&indev_drv);
    lv_task_handler();
    display_blanking_off(display_dev);
    //
	printk("display initialized\n");
	touch_scr_TextArea[0]=ui_TextArea1;
	touch_scr_TextArea[1]=ui_TextArea2;
	touch_scr_TextArea[2]=ui_TextArea3;
	touch_scr_TextArea[3]=ui_TextArea4;
	touch_scr_TextArea[4]=ui_TextArea5;
	touch_scr_TextArea[5]=ui_TextArea6;
	touch_scr_TextArea[6]=ui_TextArea7;
	touch_scr_TextArea[7]=ui_TextArea8;
	touch_scr_TextArea[8]=ui_TextArea9;
	touch_scr_TextArea[9]=ui_TextArea10;
	touch_scr_TextArea[10]=ui_TextArea11;
    while(1)
    {
        get_update_vals_touch();
		lv_task_handler();
        k_sleep(K_MSEC(10));
    }
}
