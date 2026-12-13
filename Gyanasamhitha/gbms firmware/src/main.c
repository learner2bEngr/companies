/*
 * Copyright (c) 2012-2014 Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <app_version.h>
#include <gbms_log.h>
#include <soc_common.h>
#include "display/display.h"
#include "data_logger/data_logger.h"
#include <uart_comm.h>
#include "bq76952_driver/bq76952_drv_interface.h"

#define AQUISITION_THR_STACK_SIZE 1024
#define BQ76952_ENABLE_AUTO_CELLBAL 1
#define DOD_THR_STACK_SIZE 1024
#define DISPLAY_THR_STACK_SIZE 4096

GBMS_LOG_REGISTER(gbms_main, CONFIG_APP_LOG_LEVEL);
K_THREAD_STACK_DEFINE(depth_of_dscharge_thread_stack, DOD_THR_STACK_SIZE);
K_THREAD_STACK_DEFINE(aquisition_thread_stack, AQUISITION_THR_STACK_SIZE);
K_THREAD_STACK_DEFINE(display_thread_stack, DISPLAY_THR_STACK_SIZE);

st_bq76952_config_t bq_config;
st_BasicConfig_t alg_basicConfig;

#if BQ76952_ENABLE_AUTO_CELLBAL
st_bq76952_CellBalancing_t cellbal_config;
#endif

int main(void)
{
	uint32_t cycle_cnt = 1;
	struct k_thread aquisition_thread_data, depth_of_discharge,display_thread;
	k_tid_t aquisition_thread_id, depth_of_discharge_id,display_thread_id;
	uint16_t bq_dev_num = 0;
	en_bq76952_retStatus_t retval = DRV_SUCCESS;

	GBMS_LOG_INF("**********Gyan_Samhita_PVT_LTD**********%s", "");
	GBMS_LOG_INF("Hardware: %s", CONFIG_BOARD);
	GBMS_LOG_INF("Firmware: %s", APP_VERSION_STRING);

	printk("\n Hello World! printk %s\n", CONFIG_BOARD);
	

	uart_init();
	uart_transmit();

	data_log_sd_init();

	//alg_basicConfig.UserAmps = 1;
	//alg_basicConfig.num_CellsUsed = 16;
	alg_basicConfig.num_CellsUsed = 4;
	alg_basicConfig.CellEnabled.Cell_1 = 1;
	alg_basicConfig.CellEnabled.Cell_2 = 1;
	alg_basicConfig.CellEnabled.Cell_3 = 1;
	alg_basicConfig.CellEnabled.Cell_4 = 0;
	alg_basicConfig.CellEnabled.Cell_5 = 0;
	alg_basicConfig.CellEnabled.Cell_6 = 0;
	alg_basicConfig.CellEnabled.Cell_7 = 0;
	alg_basicConfig.CellEnabled.Cell_8 = 0;
	alg_basicConfig.CellEnabled.Cell_9 = 0;
	alg_basicConfig.CellEnabled.Cell_10 = 0;
	alg_basicConfig.CellEnabled.Cell_11 = 0;
	alg_basicConfig.CellEnabled.Cell_12 = 0;
	alg_basicConfig.CellEnabled.Cell_13 = 0;
	alg_basicConfig.CellEnabled.Cell_14 = 0;
	alg_basicConfig.CellEnabled.Cell_15 = 0;
	alg_basicConfig.CellEnabled.Cell_16 = 1;

#if BQ76952_ENABLE_AUTO_CELLBAL
	cellbal_config.CellBal_CB_CHG = 1;
	cellbal_config.CellBal_CB_RLX = 1;
	cellbal_config.CellBal_Host_Auto = 1;
	cellbal_config.CellBal_MaxCells = 2;
	cellbal_config.CellBal_MaxCellTemp = 60;
	cellbal_config.CellBal_MaxIntrTemp = 70;
	cellbal_config.CellBal_MinCellTemp = -20;
	cellbal_config.CellBal_SleepMode = 3;
	cellbal_config.CellBal_MinCell_V_Ch = 3350;
	cellbal_config.CellBal_MinDelta_Ch = 40;
	cellbal_config.CellBal_StopDelta_Ch = 20;
	cellbal_config.CellBal_MinCell_V_Rx = 3350;
	cellbal_config.CellBal_MinDelta_Rx = 40;
	cellbal_config.CellBal_StopDelta_Rx = 20;
	bq_config.p_cellbal_config = &cellbal_config;
	bq_config.p_current_threshold = NULL;
#else
	bq_config.p_cellbal_config = NULL;
	bq_config.p_current_threshold = NULL;
#endif

	retval = bq76952_Driver_Init(&bq_dev_num);
	if (retval)
	{
		printk("BQ76952 driver initialization failed ...\n");
	}
	else if (bq_dev_num != 0x7695)
	{
		printk("BQ76952 device not found ...\n");
	}
	else
	{
		aquisition_thread_id = k_thread_create(&aquisition_thread_data,
											   (k_thread_stack_t *)&aquisition_thread_stack,
											   AQUISITION_THR_STACK_SIZE,
											   bq76952_DataAquisition,
											   NULL, NULL, NULL,
											   7, 0, K_MSEC(500));

		if (aquisition_thread_id != NULL)
		{
			printk("bq76952 data aquisition thread created!\n");
				if(k_thread_name_set(aquisition_thread_id,"aquisition_thread_id") !=0)
				{
					printk("aquisition_thread_id name is not set\n");
				}
		}
		else
		{
			printk("bq76952 data aquisition thread creation failed!\n");
		}
	}
	depth_of_discharge_id = k_thread_create(&depth_of_discharge,
											depth_of_dscharge_thread_stack,
											DOD_THR_STACK_SIZE,
											calculate_depth_of_discharge,
											NULL, NULL, NULL,
											7, 0, K_MSEC(1000));
	if (depth_of_discharge_id != NULL)
	{
		printk(" depth of discharge  thread created!\n");
		if(k_thread_name_set(depth_of_discharge_id,"depth_of_discharge_id") !=0)
		{
			printk("depth_of_discharge_id name is not set\n");
		}
		// printf("aqu thr ID: %X\n", aquisition_thread_id);
	}
	else
	{
		printk("depth of discharge  thread creation failed!\n");
	}

	bq_config.p_basic_config = &alg_basicConfig;
	gbms_bq76952_setconfig(&bq_config);

	k_msleep(5000);
	gbms_coulombs_init();
	gbms_ekf_soc_init();
	display_thread_id = k_thread_create(&display_thread,
						(k_thread_stack_t *)&display_thread_stack,
						DISPLAY_THR_STACK_SIZE,
						display_entry_point,
						NULL, NULL, NULL,
						7, 0,K_MSEC(500));
	if (display_thread_id != NULL) {
			printk("display thread created!\n");
		if(k_thread_name_set(display_thread_id,"display_thread_id") !=0)
		{
			printk("display_thread_id name is not set\n");
		}
	} 
	else {
			printk("display thread creation failed!\n");
	}

	while (1)
	{
		printk("m_printk\n");
		GBMS_LOG_INF("m_log %s","");
		print_log_sd("gbms_main_sd_data",sizeof("gbms_main"));


		printk("\n**cyc_cnt = %u **\n", cycle_cnt++);
		
		gbms_get_coulombs_soc();
		
		gbms_get_ekf_soc();
		
		gbms_get_soh();
		
		gbms_get_sol();
		
		// uint16_t pack_voltage =0;
		// status = gbms_bq76952_getvoltage_pack(&pack_voltage);
		// printf("pack voltage is %d \n",pack_voltage);
#if BQ76952_ENABLE_AUTO_CELLBAL
		if (true == gbms_bq76952_is_cellbal_active())
		{
			printk("main: cell balancing is ACTIVE\n");
		}
		else
		{
			printk("main: cell balancing is INACTIVE\n");
		}
#endif
		k_msleep(5000);
	}
	return 0;
}
