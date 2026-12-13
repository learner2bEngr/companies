/**************************************************************
 * Author  : 
 * Module  : Display Module
 * Date    : 13-12-2023
 * Suppoted plotform : ZEPHYR-RTOS
 **************************************************************/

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
#include "display.h"
//other module Algorithms
#include "../algorithms/soc/cc/coulombs_count.h"//cc
#include "../algorithms/soc/ekf/soc_lib.h"
#include "../algorithms/soh/ir_soh.h"  //soh
#include "../algorithms/sol/sol.h"     //sol
//touch
#include "touch.h"
#include "display_ui.h"

#if 1
struct k_mutex display_mutex;// Kernal varibales(mutex)
static uint32_t cur_scr_idx;
lv_obj_t *screen[NUM_SCREENS];       //screens 
lv_obj_t *scr_label[2][NUM_SCREENS];
char buffer[2*NUM_SCREENS][128];
char buffer_single_text[NUM_SCREENS][128];//single text screen
lv_obj_t *scr_lab[NUM_SCREENS];
u_int16_t pack_voltage;
int16_t voltage[16]={0};
//touch

//
#ifdef CONFIG_GPIO
static struct gpio_dt_spec button_gpio = GPIO_DT_SPEC_GET_OR(DT_ALIAS(sw0), gpios, {0});
static struct gpio_callback button_callback;

// button call back function 
static void button_isr_callback(const struct device *port,
				struct gpio_callback *cb,
				uint32_t pins)
{
	ARG_UNUSED(port);
	ARG_UNUSED(cb);
	ARG_UNUSED(pins);

    // Increment screen index
    cur_scr_idx = (cur_scr_idx+1)% NUM_SCREENS;
}
#endif /* CONFIG_GPIO */

void btn_call_back_enable(void)
{
	const struct device *display_dev;

	display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
	if (!device_is_ready(display_dev))
	{
		printk("Device not ready, aborting test");
		return ;
	}

#ifdef CONFIG_GPIO
	if (gpio_is_ready_dt(&button_gpio))
	{
		int err;

		err = gpio_pin_configure_dt(&button_gpio, GPIO_INPUT);
		if (err)
		{
			printk("failed to configure button gpio: %d", err);
			return ;
		}

		gpio_init_callback(&button_callback, button_isr_callback,
						   BIT(button_gpio.pin));

		err = gpio_add_callback(button_gpio.port, &button_callback);
		if (err)
		{
			printk("failed to add button callback: %d", err);
			return ;
		}

		err = gpio_pin_interrupt_configure_dt(&button_gpio,
											  GPIO_INT_EDGE_TO_ACTIVE);
		if (err)
		{
			printk("failed to enable button callback: %d", err);
			return ;
		}
	}
#endif /* CONFIG_GPIO */
}
void single_text_screens_create(void)
{
	for(int scr=0;scr<NUM_SCREENS;scr++)
	{
		screen[scr] = lv_obj_create(NULL);
		lv_obj_clear_flag(screen[0], LV_OBJ_FLAG_SCROLLABLE);      
		scr_lab[scr] = lv_textarea_create(screen[scr]);
		lv_obj_set_width(scr_lab[scr] , lv_pct(100));
		lv_obj_set_height(scr_lab[scr] , lv_pct(100));
		lv_obj_set_align(scr_lab[scr] , LV_ALIGN_CENTER);
		lv_textarea_set_placeholder_text(scr_lab[scr] , "Placeholder...");
		lv_obj_set_style_bg_color(scr_lab[scr] , lv_palette_main(LV_PALETTE_YELLOW), LV_PART_MAIN);
		lv_obj_set_style_text_letter_space(scr_lab[scr] , 0, LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_DEFAULT);
		lv_obj_set_style_text_line_space(scr_lab[scr] , 0, LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_DEFAULT);
		lv_obj_set_style_text_font(scr_lab[scr] , &lv_font_montserrat_14, LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_DEFAULT);
	}
}
void single_text_get_update_val(void)
{
		gbms_bq76952_getvoltage_pack(&pack_voltage);

        snprintf(buffer_single_text[0], sizeof(buffer_single_text[0]), "EKF SOC- %.1f\nCC SOC - %.1f\nPack voltage \n%.1f\nPack Current \n%.1f",\
		per(ekf_pack_soc),per(coulombs_pack_soc),(float)(pack_voltage),(float)(battery_current));
		snprintf(buffer_single_text[1], sizeof(buffer_single_text[1]), "\tCoulomb's SOC \ncell 1 - %.1f\ncell 2 - %.1f\ncell 3 - %.1f\ncell 4 - %.1f", \
		per(prevsoc[0]), per(prevsoc[1]), per(prevsoc[2]), per(prevsoc[15]));
		snprintf(buffer_single_text[2], sizeof(buffer_single_text[2]), "\tEKF SOC \ncell 1 - %.1f\ncell 2 - %.1f\ncell 3 - %.1f\ncell 4 - %.1f", \
		per(ekf_soc[0][0]), per(ekf_soc[0][1]), per(ekf_soc[0][2]), per(ekf_soc[0][15]));
		
		for(int i=0;i<16;i++){
				gbms_bq76952_getvoltage_cell(i,&voltage[i]);
		}
		
		snprintf(buffer_single_text[3], sizeof(buffer_single_text[3]), "\t VOLTAGES \ncell 1 - %.1f\ncell 2 - %.1f\ncell 3 - %.1f\ncell 4 - %.1f", \
		(float)(voltage[0]), (float)(voltage[1]), (float)(voltage[2]), (float)(voltage[15]));
}
void get_update_new_vals(void)
{
		gbms_bq76952_getvoltage_pack(&pack_voltage);
   		//screen1 buffer
        snprintf(buffer[0], sizeof(buffer[0]), "Bat SOC - %.1f\n\nBat voltage -%.1f\n\nBat Current - %.1f",\
		per(coulombs_pack_soc),(float)(pack_voltage),(float)(battery_current));
		//screen2 buffer
		snprintf(buffer[2], sizeof(buffer[2]), "1-%.1f\n2-%.1f\n3-%.1f\n4-%.1f\n5-%.1f\n6-%.1f\n7-%.1f\n8-%.1f", \
		per(prevsoc[0]), per(prevsoc[1]), per(prevsoc[2]), per(prevsoc[3]), per(prevsoc[4]), per(prevsoc[5]), per(prevsoc[6]), per(prevsoc[7]));
        snprintf(buffer[3], sizeof(buffer[3]), "9-%.1f\n10-%.1f \n11-%.1f \n12-%.1f \n13-%.1f \n14-%.1f \n15-%.1f \n16-%.1f",\
		 per(prevsoc[8]), per(prevsoc[9]),per(prevsoc[10]), per(prevsoc[11]),per(prevsoc[12]), per(prevsoc[13]),per(prevsoc[14]), per(prevsoc[15]));
		//screen3 buffer
		snprintf(buffer[4], sizeof(buffer[4]), "1-%.1f\n2-%.1f\n3-%.1f\n4-%.1f\n5-%.1f\n6-%.1f\n7-%.1f\n8-%.1f", \
		per(soh_m2[0]),per(soh_m2[1]),per(soh_m2[2]),per(soh_m2[3]),per(soh_m2[4]),per(soh_m2[5]),per(soh_m2[6]),per(soh_m2[7]));
    	snprintf(buffer[5], sizeof(buffer[5]), "9-%.1f\n10-%.1f \n11-%.1f \n12-%.1f \n13-%.1f \n14-%.1f \n15-%.1f \n16-%.1f", \
		per(soh_m2[8]),per(soh_m2[9]),per(soh_m2[10]),per(soh_m2[11]),per(soh_m2[12]),per(soh_m2[13]),per(soh_m2[14]),per(soh_m2[15]));
		//screen4 buffer
		snprintf(buffer[6], sizeof(buffer[6]), "1-%.1f\n2-%.1f\n3-%.1f\n4-%.1f\n5-%.1f\n6-%.1f\n7-%.1f\n8-%.1f", \
		per(sol[0]),per(sol[1]),per(sol[2]),per(sol[3]),per(sol[4]),per(sol[5]),per(sol[6]),per(sol[7]));
   		snprintf(buffer[7], sizeof(buffer[7]), "9-%.1f\n10-%.1f \n11-%.1f \n12-%.1f \n13-%.1f \n14-%.1f \n15-%.1f \n16-%.1f",\
		per(sol[8]),per(sol[9]),per(sol[10]),per(sol[11]),per(sol[12]),per(sol[13]),per(sol[14]),per(sol[15]));
		//screen5 buffer
		//get the cell voltages
		for(int i=0;i<16;i++){
				gbms_bq76952_getvoltage_cell(i,&voltage[i]);
		}
		snprintf(buffer[8], sizeof(buffer[8]), "1-%.1f\n2-%.1f\n3-%.1f\n4-%.1f\n5-%.1f\n6-%.1f\n7-%.1f\n8-%.1f",\
		(float)(voltage[0]),(float)(voltage[1]),(float)(voltage[2]),(float)(voltage[3]),(float)(voltage[4]),(float)(voltage[5]),(float)(voltage[6]),(float)(voltage[7]));
		snprintf(buffer[9], sizeof(buffer[9]), "9-%.1f\n10-%.1f\n11-%.1f\n12-%.1f\n13-%.1f\n14-%.1f\n15-%.1f\n16-%.1f",\
		(float)(voltage[8]),(float)(voltage[9]),(float)(voltage[10]),(float)(voltage[11]),(float)(voltage[12]),(float)(voltage[13]),(float)(voltage[14]),(float)(voltage[15]));
}

void update_scr(void)
{
	cur_scr_idx = (cur_scr_idx+1)% NUM_SCREENS;
}

void display_button(void)
{
	
	btn_call_back_enable();

	create_screens();

	while (1)
	{

		get_update_new_vals();

		for(int i=0; i<NUM_SCREENS;i++)
		{

			if(i==0)
			{
				lv_textarea_set_text(scr_label[0][i],buffer[i]);
			}
			else
			{
				lv_textarea_set_text(scr_label[0][i],buffer[(2*i)]);
				lv_textarea_set_text(scr_label[1][i],buffer[(2*i)+1]);
			}
			
		}
		
		lv_disp_load_scr(screen[cur_scr_idx]);
		lv_task_handler();
		// k_msleep(5000);
        // k_yield();
	
	}
}
void create_screens(void)
{
 	screen[0] = lv_obj_create(NULL);
    lv_obj_clear_flag(screen[0], LV_OBJ_FLAG_SCROLLABLE);      
    scr_label[0][0] = lv_textarea_create(screen[0]);
    lv_obj_set_width(scr_label[0][0], lv_pct(100));
    lv_obj_set_height(scr_label[0][0], lv_pct(100));
    lv_obj_set_align(scr_label[0][0], LV_ALIGN_CENTER);
    lv_textarea_set_placeholder_text(scr_label[0][0], "Placeholder...");
    lv_obj_set_style_bg_color(scr_label[0][0], lv_palette_main(LV_PALETTE_YELLOW), LV_PART_MAIN);
    lv_obj_set_style_text_letter_space(scr_label[0][0], 0, LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(scr_label[0][0], 0, LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(scr_label[0][0], &lv_font_montserrat_14, LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_DEFAULT);

	//remaining screen's
	for (int scr_idx = 1; scr_idx < NUM_SCREENS; scr_idx++)
	{	
		screen[scr_idx] = lv_obj_create(NULL);
		lv_obj_clear_flag(screen[scr_idx], LV_OBJ_FLAG_SCROLLABLE);     
		lv_obj_set_style_bg_color(screen[scr_idx], lv_palette_main(LV_PALETTE_YELLOW), LV_PART_MAIN);
		//left side screen buffer creation
		scr_label[0][scr_idx] = lv_textarea_create(screen[scr_idx]);
		lv_obj_set_width(scr_label[0][scr_idx], lv_pct(51));
		lv_obj_set_height(scr_label[0][scr_idx], LV_SIZE_CONTENT);   
		lv_obj_set_x(scr_label[0][scr_idx], lv_pct(-25));
		lv_obj_set_y(scr_label[0][scr_idx], lv_pct(0));
		lv_obj_set_align(scr_label[0][scr_idx], LV_ALIGN_CENTER);
		lv_textarea_set_placeholder_text(scr_label[0][scr_idx], "Placeholder...");
		lv_textarea_set_one_line(scr_label[0][scr_idx], true);
		lv_obj_set_style_text_color(scr_label[0][scr_idx], lv_color_hex(0xF4F1F1), LV_PART_CURSOR | LV_STATE_DEFAULT);
		lv_obj_set_style_text_opa(scr_label[0][scr_idx], 255, LV_PART_CURSOR | LV_STATE_DEFAULT);
		lv_obj_set_style_text_letter_space(scr_label[0][scr_idx], 0, LV_PART_CURSOR | LV_STATE_DEFAULT);
		lv_obj_set_style_text_line_space(scr_label[0][scr_idx], 1, LV_PART_CURSOR | LV_STATE_DEFAULT);
		lv_obj_set_style_text_align(scr_label[0][scr_idx], LV_TEXT_ALIGN_CENTER, LV_PART_CURSOR | LV_STATE_DEFAULT);
		lv_obj_set_style_text_font(scr_label[0][scr_idx], &lv_font_montserrat_14, LV_PART_CURSOR | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_color(scr_label[0][scr_idx], lv_palette_main(LV_PALETTE_YELLOW), LV_PART_MAIN);
		//right side screen buffer creation
		scr_label[1][scr_idx] = lv_textarea_create(screen[scr_idx]);
		lv_obj_set_width(scr_label[1][scr_idx], lv_pct(50));
		lv_obj_set_height(scr_label[1][scr_idx], LV_SIZE_CONTENT); 
		lv_obj_set_x(scr_label[1][scr_idx], lv_pct(25));
		lv_obj_set_y(scr_label[1][scr_idx], lv_pct(0));
		lv_obj_set_align(scr_label[1][scr_idx], LV_ALIGN_CENTER);
		lv_textarea_set_placeholder_text(scr_label[1][scr_idx], "Placeholder...");
		lv_textarea_set_one_line(scr_label[1][scr_idx], true);
		lv_obj_set_style_text_color(scr_label[1][scr_idx], lv_color_hex(0xF4F1F1), LV_PART_CURSOR | LV_STATE_DEFAULT);
		lv_obj_set_style_text_opa(scr_label[1][scr_idx], 255, LV_PART_CURSOR | LV_STATE_DEFAULT);
		lv_obj_set_style_text_letter_space(scr_label[1][scr_idx], 0, LV_PART_CURSOR | LV_STATE_DEFAULT);
		lv_obj_set_style_text_line_space(scr_label[1][scr_idx], 1, LV_PART_CURSOR | LV_STATE_DEFAULT);
		lv_obj_set_style_text_align(scr_label[1][scr_idx], LV_TEXT_ALIGN_CENTER, LV_PART_CURSOR | LV_STATE_DEFAULT);
		lv_obj_set_style_text_font(scr_label[1][scr_idx], &lv_font_montserrat_14, LV_PART_CURSOR | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_color(scr_label[1][scr_idx], lv_palette_main(LV_PALETTE_YELLOW), LV_PART_MAIN);
	}  
}
void display_slide(void)
{
	btn_call_back_enable();
	//screen 1 (full screen)
    create_screens();
       
	while (1)
	{
		get_update_new_vals();
		
		for(int i=0; i<NUM_SCREENS;i++)
		{

			if(i==0)
			{
				lv_textarea_set_text(scr_label[0][i],buffer[i]);
			}
			else
			{
				lv_textarea_set_text(scr_label[0][i],buffer[(2*i)]);
				lv_textarea_set_text(scr_label[1][i],buffer[(2*i)+1]);
			}
			
		}

		k_mutex_lock(&display_mutex, K_FOREVER);
		
		lv_disp_load_scr(screen[cur_scr_idx]);// load the current screen
		lv_task_handler();

		k_mutex_unlock(&display_mutex);

		update_scr();
		k_msleep(5000);
	}
}

void single_text_display_slide(void)
{
	btn_call_back_enable();
	//screen 1 (full screen)
    single_text_screen_create();
       
	while (1)
	{
		single_text_get_update_val();
		
		for(int i=0; i<NUM_SCREENS;i++)
		{

			lv_textarea_set_text(scr_lab[i],buffer_single_text[(i)]);
			
		}

		k_mutex_lock(&display_mutex, K_FOREVER);
		
		printf("display while loop\n");
		lv_disp_load_scr(screen[cur_scr_idx]);// load the current screen
		lv_task_handler();

		k_mutex_unlock(&display_mutex);

		update_scr();
		k_msleep(5000);
	}
}
#endif
void display_entry_point(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	//display_button();
	display_func();
}
