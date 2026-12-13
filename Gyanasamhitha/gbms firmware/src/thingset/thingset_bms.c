#include <zephyr/kernel.h>
#include <thingset.h>
#include <thingset/sdk.h>
#include <stdio.h>
#include "../../algorithms/soc/cc/coulombs_count.h"
#include "../../algorithms/soc/ekf/ekf.h"

#define APP_ID_BMS          0x05
#define APP_ID_BMS_DELTA_SOC      0x50
#define APP_ID_BMS_PACK_SOC 0x51
#define APP_ID_BMS_PREV_SOC 0x52
#define APP_ID_BMS_COULOMBS_SOC 0x53
#define APP_ID_BMS_COULOMBS_PACK_SOC 0x54
#define APP_ID_BMS_BATTERY_CURRENT 0x55


THINGSET_ADD_GROUP(TS_ID_ROOT, APP_ID_BMS, "BMS", THINGSET_NO_CALLBACK);


THINGSET_ADD_ITEM_FLOAT(APP_ID_BMS, APP_ID_BMS_DELTA_SOC, "rdeltasoc", &deltasoc, 1, THINGSET_ANY_R, TS_SUBSET_LIVE);

THINGSET_ADD_ITEM_FLOAT(APP_ID_BMS, APP_ID_BMS_COULOMBS_PACK_SOC, "rcoulombs_pack_soc", &coulombs_pack_soc, 1, THINGSET_ANY_R, TS_SUBSET_LIVE);

THINGSET_ADD_ITEM_INT16(APP_ID_BMS, APP_ID_BMS_BATTERY_CURRENT, "rbattery_current", &battery_current, THINGSET_ANY_R, TS_SUBSET_LIVE);

THINGSET_DEFINE_FLOAT_ARRAY(prevsoc_item,3,prevsoc,16);

THINGSET_ADD_ITEM_ARRAY(APP_ID_BMS, APP_ID_BMS_PREV_SOC, "rcells_soc", &prevsoc_item, THINGSET_ANY_RW, TS_SUBSET_LIVE);

THINGSET_DEFINE_FLOAT_ARRAY(coulombs_soc_item,3,coulombs_soc,16);

THINGSET_ADD_ITEM_ARRAY(APP_ID_BMS, APP_ID_BMS_COULOMBS_SOC, "rcoulombs_soc", &coulombs_soc_item, THINGSET_ANY_RW, TS_SUBSET_LIVE);
