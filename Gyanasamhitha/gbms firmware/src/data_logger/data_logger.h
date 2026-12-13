
#ifndef GBMS_DATA_LOGGER_H
#define GBMS_DATA_LOGGER_H

#if defined(CONFIG_FAT_FILESYSTEM_ELM)
/*
 *  Note the fatfs library is able to mount only strings inside _VOLUME_STRS
 *  in ffconf.h
 */
    #define DISK_DRIVE_NAME "SD"
    #define MOUNT_POINT "/" DISK_DRIVE_NAME ":"
#elif defined(CONFIG_FILE_SYSTEM_EXT2)
    #define DISK_DRIVE_NAME "SDMMC"
    #define MOUNT_POINT "/ext"
#endif

#define LOG_DIR_NAME "GBMS_SD_LOG_DIR"
#define LOG_FILE_NAME_SUFIX "gbms_sd_log.log"
#define LOG_FILE_SIZE 10485760 // 10M 10*1024*1024


/// Error Codes
typedef enum
{
    GBMS_SD_LOG_OK = 0,
    GBMS_LOG_DIR_OPEN_ERR,
    GBMS_LOG_DIR_CLOSE_ERR
} sd_log_err_code_t;

typedef struct gbms_log_sd_s
{
    uint8_t data_log_sd_en;
    sd_log_err_code_t log_sd_err_code;
    char log_dir_path[24];
    char disk_mount_pt[8];
    uint16_t init_file_idx;
    uint16_t cur_file_idx;
} gbms_sd_log_t;

void data_log_sd_init(void);
void print_log_sd(char *msg, size_t msg_size);

#endif