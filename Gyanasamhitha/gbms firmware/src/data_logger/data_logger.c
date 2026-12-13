

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/storage/disk_access.h>
#include <zephyr/logging/log.h>
#include <zephyr/fs/fs.h>

#include "data_logger.h"

#if defined(CONFIG_FAT_FILESYSTEM_ELM)

#include <ff.h>

static FATFS fat_fs;
static struct fs_mount_t mp = {
	.type = FS_FATFS,
	.fs_data = &fat_fs,
};
#elif defined(CONFIG_FILE_SYSTEM_EXT2)

#include <zephyr/fs/ext2.h>

static struct fs_mount_t mp = {
	.type = FS_EXT2,
	.flags = FS_MOUNT_FLAG_NO_FORMAT,
	.storage_dev = (void *)DISK_DRIVE_NAME,
	.mnt_point = MOUNT_POINT,
};

#endif

LOG_MODULE_REGISTER(DATA_LOGGER_SD_);

static gbms_sd_log_t gbms_sd_log_info;

/**
* @brief
	initial gbms sd log info
* @return : int
 * 0 for success
 *  <0 for fail
*/
static int gbms_sd_log_info_init(void)
{
	sprintf(gbms_sd_log_info.disk_mount_pt, "%s", MOUNT_POINT);
	sprintf(gbms_sd_log_info.log_dir_path, "%s/%s", MOUNT_POINT, LOG_DIR_NAME);
	gbms_sd_log_info.data_log_sd_en = 1;
	gbms_sd_log_info.log_sd_err_code = GBMS_SD_LOG_OK;
	gbms_sd_log_info.init_file_idx = 0xFFFF;
	gbms_sd_log_info.cur_file_idx = 0xFFFF;
	return 0;
}

/**
* @brief
	initial basic function for sd-card file_mounting
* @return : int
 * 0 for success
 *  <0 for fail
**/
static int mount_sd_card(gbms_sd_log_t *gbms_sd_info)
{
	/* raw disk i/o */
	static const char *disk_pdrv = "SD";
	if (disk_access_init(disk_pdrv) != 0)
	{
		printk("Storage init ERROR!");
		return -1;
	}
	mp.mnt_point = gbms_sd_info->disk_mount_pt;
	int res = fs_mount(&mp);
	if (res == FR_OK)
	{
		printk("Disk mounted.\n");
	}
	else
	{
		printk("Failed to mount disk - trying one more time\n");
		res = fs_mount(&mp);
		if (res != FR_OK)
		{
			printk("Error mounting disk.\n");
			return -1;
		}
	}
	return 0;
}


static int unmount_sd_card(gbms_sd_log_t *gbms_sd_info)
{
	/* raw disk i/o */
	static const char *disk_pdrv = "SD";
	if (disk_access_init(disk_pdrv) != 0)
	{
		printk("Storage init ERROR!");
		return -1;
	}
	mp.mnt_point = gbms_sd_info->disk_mount_pt;
	int res = fs_unmount(&mp);
	if (res == FR_OK)
	{
		printk("Disk unmounted.\n");
	}
	else
	{
		printk("Failed to unmount disk - trying one more time\n");
		res = fs_unmount(&mp);
		if (res != FR_OK)
		{
			printk("Error unmounting disk.\n");
			return -1;
		}
	}
	return 0;

	
}
/**
 * @brief
 * @return : int
 * 0 for success
 *  <0 for fail
 */
int find_dir(const char *src_dir_path, const char *dir_name)
{
	int is_found = 0;
	int ret = 0;
	struct fs_dir_t dir_p;
	struct fs_dirent dir_entry;

	fs_dir_t_init(&dir_p);
	ret = fs_opendir(&dir_p, src_dir_path);
	if (ret)
	{
		printk("Error opening dir %s [%d]\n", src_dir_path, ret);
		return -1;
	}

	// while(((ret = fs_readdir(&dir_p,&dir_entry)) == 0) && (dir_entry.name[0] != 0))

	ret = fs_readdir(&dir_p, &dir_entry);
	while ((ret == 0) && (dir_entry.name[0] != 0))
	{
		if (dir_entry.type == FS_DIR_ENTRY_DIR)
		{
			if (strcmp(dir_name, dir_entry.name) == 0)
			{
				is_found = 1;
				break;
			}
		}
		ret = fs_readdir(&dir_p, &dir_entry);
	}
	ret = fs_closedir(&dir_p);
	if (ret)
	{
		printk("Error closing dir %s [%d]\n", src_dir_path, ret);
	}

	return is_found;
}

/**
 * @brief
 *
 * @param paramName1 : gbms_data_log_info
 *
 * @return : void
 */
void delete_log_file(gbms_sd_log_t *gbms_data_log_info)
{
	int ret = 0;
	char log_file_path[64] = {0};
	sprintf(log_file_path, "%s/%d_%s", gbms_data_log_info->log_dir_path, gbms_data_log_info->init_file_idx, LOG_FILE_NAME_SUFIX);

	ret = fs_unlink(log_file_path);
	if (ret)
	{
		printk("Error deleting log file %s [%d]\n", log_file_path, ret);
		return;
	}

	gbms_data_log_info->init_file_idx++;

	return;
}

/**
 * @brief
 *
 * @param paramName1 : gbms_data_log_info
 *
 * @return : void
 */
void create_log_file(gbms_sd_log_t *gbms_data_log_info)
{
	int ret = 0;
	struct fs_file_t fp;
	char log_file_path[64] = {0};

	sprintf(log_file_path, "%s/%d_%s", gbms_data_log_info->log_dir_path, gbms_data_log_info->cur_file_idx, LOG_FILE_NAME_SUFIX);

	fs_file_t_init(&fp);
	ret = fs_open(&fp, log_file_path, FS_O_CREATE | FS_O_WRITE);
	if (ret)
	{
		printk("Error creating log file %s [%d]\n", log_file_path, ret);
	}
	else
	{
		fs_close(&fp);
		printk("creating log file %s [%d] done \n", log_file_path, ret);
		return;
	}

	fs_close(&fp);

	return;
}

/**
 * @brief
 *
 * @param paramName1 : gbms_data_log_info
 *
 * @return : void
 */
void check_delete_log_file(gbms_sd_log_t *gbms_data_log_info)
{
	uint64_t rem_disk_space = 0;
	int ret = 0;
	struct fs_statvfs disk_stat = {0};

	char log_file_path[64] = {0};
	sprintf(log_file_path, "%s/%d_%s", gbms_data_log_info->log_dir_path, gbms_data_log_info->init_file_idx, LOG_FILE_NAME_SUFIX);

	ret = fs_statvfs(log_file_path, &disk_stat);
	if (ret)
	{
		printk("Error creating log file %s [%d]\n", log_file_path, ret);
	}
	rem_disk_space = (disk_stat.f_bfree * disk_stat.f_frsize);
	if (rem_disk_space < (10 * LOG_FILE_SIZE))
	{
		delete_log_file(gbms_data_log_info);
	}

	return;
}

/**
 * @brief
 *
 * @param paramName1 : gbms_data_log_info
 *
 * @return : void
 */
void check_create_log_file(gbms_sd_log_t *gbms_data_log_info)
{
	int ret = 0;
	struct fs_dirent file_stat = {0};
	char log_file_path[64] = {0};

	sprintf(log_file_path, "%s/%d_%s", gbms_data_log_info->log_dir_path, gbms_data_log_info->cur_file_idx, LOG_FILE_NAME_SUFIX);

	ret = fs_stat(log_file_path, &file_stat);
	if (ret)
	{
		printk("Error getting stat info of log file %s [%d]\n", log_file_path, ret);
	}

	if (file_stat.size > LOG_FILE_SIZE)
	{
		gbms_data_log_info->cur_file_idx++;
		create_log_file(gbms_data_log_info);
	}

	return;
}

/**
 * @brief
 *
 * @param paramName1 : gbms_data_log_info
 *
 * @return : void
 */
void scan_log_files(gbms_sd_log_t *gbms_data_log_info)
{
	int ret = 0;
	int s_ret = 0;
	struct fs_dir_t dir_p;
	struct fs_dirent dir_entry;

	uint16_t min_idx = 0xFFFF;
	uint16_t max_idx = 0;
	int file_idx;
	uint16_t file_cnt = 0;

	if (!gbms_data_log_info->data_log_sd_en)
	{
		gbms_data_log_info->init_file_idx = 0;
		gbms_data_log_info->cur_file_idx = 0;
		return;
	}

	fs_dir_t_init(&dir_p);
	ret = fs_opendir(&dir_p, gbms_data_log_info->log_dir_path);
	if (ret)
	{
		printk("Error opening dir %s [%d]\n", gbms_data_log_info->log_dir_path, ret);
		return;
	}

	// while(((ret = fs_readdir(&dir_p,&dir_entry)) == 0) && (dir_entry.name[0] != 0))

	ret = fs_readdir(&dir_p, &dir_entry);
	while ((ret == 0) && (dir_entry.name[0] != 0))
	{
		if ((dir_entry.type == FS_DIR_ENTRY_FILE) && (strstr(dir_entry.name, LOG_FILE_NAME_SUFIX) != NULL))
		{
			file_cnt++;
			file_idx = 0xFFFF;
			/// gbms log file found , so now get the index of the file and set min and max file index
			s_ret = sscanf(dir_entry.name, "%d", &file_idx);
			if (s_ret == 1)
			{
				if (file_idx <= min_idx)
				{
					min_idx = file_idx;
				}
				if (file_idx > max_idx)
				{
					max_idx = file_idx;
				}
			}
		}
		ret = fs_readdir(&dir_p, &dir_entry);
	}
	ret = fs_closedir(&dir_p);
	if (ret)
	{
		printk("Error closing dir %s [%d]\n", gbms_data_log_info->log_dir_path, ret);
	}

	// gbms_sd_log_info.log_file_cnt = file_cnt;

	if (file_cnt)
	{
		gbms_data_log_info->init_file_idx = min_idx;
		gbms_data_log_info->cur_file_idx = max_idx;
	}
	else
	{
		gbms_data_log_info->init_file_idx = 0;
		gbms_data_log_info->cur_file_idx = 0;

		create_log_file(gbms_data_log_info);
	}
	return;
}

#if 0 /// for Debug remove later

static int remove_all_files(const char *path)
{
	int res;
	struct fs_dir_t dirp;
	static struct fs_dirent entry;
	int count = 0;
	char log_file_path[64] = {0};
	int ret;
	fs_dir_t_init(&dirp);

	/* Verify fs_opendir() */
	res = fs_opendir(&dirp, path);
	if (res)
	{
		printk("Error opening dir %s [%d]\n", path, res);
		return res;
	}

	printk("\nListing dir %s ...\n", path);
	for (;;)
	{
		/* Verify fs_readdir() */
		res = fs_readdir(&dirp, &entry);

		/* entry.name[0] == 0 means end-of-dir */
		if (res || entry.name[0] == 0)
		{
			break;
		}

		if (entry.type == FS_DIR_ENTRY_DIR)
		{
			printk("[DIR ] %s\n", entry.name);
			sprintf(log_file_path, "%s/%s", path, &entry.name[0]);
			remove_all_files(log_file_path);
		}
		else
		{
			printk("[FILE] %s (size = %zu)\n", entry.name, entry.size);

		}

		sprintf(log_file_path, "%s/%s", path, &entry.name[0]);

		ret = fs_unlink(log_file_path);
		if (ret)
		{
			printk("\n NNNN : Error deleting file %s [%d]\n", log_file_path, ret);
		}

		count++;
	}

	/* Verify fs_closedir() */
	fs_closedir(&dirp);
	if (res == 0)
	{
		res = count;
	}

	return res;
}

static int remove_all(const char *path)
{
	int res;
	struct fs_dir_t dirp;
	static struct fs_dirent entry;
	int count = 0;
	char log_file_path[64] = {0};
	int ret;
	fs_dir_t_init(&dirp);

	/* Verify fs_opendir() */
	res = fs_opendir(&dirp, path);
	if (res)
	{
		printk("Error opening dir %s [%d]\n", path, res);
		return res;
	}

	printk("\nListing dir %s ...\n", path);
	for (;;)
	{
		/* Verify fs_readdir() */
		res = fs_readdir(&dirp, &entry);

		/* entry.name[0] == 0 means end-of-dir */
		if (res || entry.name[0] == 0)
		{
			break;
		}

		if (entry.type == FS_DIR_ENTRY_DIR)
		{
			printk("[DIR ] %s\n", entry.name);
			if (strcmp(LOG_DIR_NAME, entry.name) == 0)
			{
				sprintf(log_file_path, "%s/%s", path, &entry.name[0]);
				remove_all_files(log_file_path);
			}
		}
		else
		{
			printk("[FILE] %s (size = %zu)\n", entry.name, entry.size);

			sprintf(log_file_path, "%s/%s", path, &entry.name[0]);

			ret = fs_unlink(log_file_path);
			if (ret)
			{
				printk("Error deleting file %s [%d]\n", log_file_path, ret);
			}
		}

		count++;
	}

	/* Verify fs_closedir() */
	fs_closedir(&dirp);
	if (res == 0)
	{
		res = count;
	}

	return res;
}

/* List dir entry by path
 *
 * @param path Absolute path to list
 *
 * @return Negative errno code on error, number of listed entries on
 *         success.
 */
static int lsdir(const char *path)
{
	int res;
	struct fs_dir_t dirp;
	static struct fs_dirent entry;
	int count = 0;

	fs_dir_t_init(&dirp);

	/* Verify fs_opendir() */
	res = fs_opendir(&dirp, path);
	if (res)
	{
		printk("Error opening dir %s [%d]\n", path, res);
		return res;
	}

	printk("\nListing dir %s ...\n", path);
	for (;;)
	{
		/* Verify fs_readdir() */
		res = fs_readdir(&dirp, &entry);

		/* entry.name[0] == 0 means end-of-dir */
		if (res || entry.name[0] == 0)
		{
			break;
		}

		if (entry.type == FS_DIR_ENTRY_DIR)
		{
			printk("[DIR ] %s\n", entry.name);
		}
		else
		{
			printk("[FILE] %s (size = %zu)\n",
				   entry.name, entry.size);
		}
		count++;
	}

	/* Verify fs_closedir() */
	fs_closedir(&dirp);
	if (res == 0)
	{
		res = count;
	}

	return res;
}

#endif

/**
* @brief
	initial basic function for sd-card_detection
* @return :
*/
void data_log_sd_init(void)
{
	int ret = 0;
	int is_found = 1;

	// initialise gbms_log_sd_info struct
	gbms_sd_log_info_init();

	/// SD card mount test
	ret = mount_sd_card(&gbms_sd_log_info);
	if (ret)
	{
		printk("Failed to mount SD card\n");
		gbms_sd_log_info.data_log_sd_en = 0;
		return;
	}
	else
	{
		printk("Successfully mounted SD card\n");
	}

#if 0 /// Debug remove later
	remove_all(gbms_sd_log_info.disk_mount_pt);
#endif
	// check for the Log file directory
	is_found = find_dir(gbms_sd_log_info.disk_mount_pt, LOG_DIR_NAME);

	//lsdir(gbms_sd_log_info.disk_mount_pt);  // for Debug remove later

	if (!is_found)
	{
		/// data log directory not found , so creating directory
		ret = fs_mkdir(gbms_sd_log_info.log_dir_path);
		if (ret)
		{
			printk("unable to create the directory: err code = %d.\n", ret);
			gbms_sd_log_info.data_log_sd_en = 0;
			gbms_sd_log_info.init_file_idx = 0;
			gbms_sd_log_info.cur_file_idx = 0;
		}
	}

	

	/// scan the log directory and find the latest and initial log files
	scan_log_files(&gbms_sd_log_info);

	check_create_log_file(&gbms_sd_log_info);
	check_delete_log_file(&gbms_sd_log_info);

/// SD card unmount test
	ret = unmount_sd_card(&gbms_sd_log_info);
	if (ret)
	{
		printk("Failed to unmount SD card\n");
		gbms_sd_log_info.data_log_sd_en = 0;
		return;
	}
	else
	{
		printk("Successfully unmounted SD card\n");
	}
}

void print_log_sd(char *msg, size_t msg_size)
{
	int ret,ret1,ret2 = 0;
	struct fs_file_t fp;
	char log_file_path[64];
  
	/// SD card mount test
	
	ret2 = mount_sd_card(&gbms_sd_log_info);
	if (ret2)
	{
		printk("Failed to mount SD card\n");
		gbms_sd_log_info.data_log_sd_en = 0;
		return;
	}  
	else
	{
		printk(" mounted  SD card\n");
	}

	if (!gbms_sd_log_info.data_log_sd_en)
	{
		printk("\n Unable to log message to sd card : %d \n", gbms_sd_log_info.log_sd_err_code);
		return;
	}

	sprintf(log_file_path, "%s/%d_%s", gbms_sd_log_info.log_dir_path, gbms_sd_log_info.cur_file_idx, LOG_FILE_NAME_SUFIX);

	fs_file_t_init(&fp);
	ret = fs_open(&fp, log_file_path, (FS_O_WRITE|FS_O_APPEND));
	if (ret)
	{
		printk("Error creating log file %s [%d]\n", log_file_path, ret);
		return;
	}
	ret = fs_write(&fp, msg, msg_size);
	if (ret != msg_size)
	{
		printk("unable write data to log file %s [%d]\n", log_file_path, ret);
	}
	fs_close(&fp);

	check_create_log_file(&gbms_sd_log_info);
	check_delete_log_file(&gbms_sd_log_info);
// SD card unmount test
	ret1 = unmount_sd_card(&gbms_sd_log_info);
	if (ret1)
	{
		printk("Failed to unmount SD card\n");
		return;
	}
	else
	{
		printk("Successfully unmounted SD card\n");
	}
}
