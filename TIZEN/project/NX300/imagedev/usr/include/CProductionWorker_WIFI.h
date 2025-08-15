#ifndef __CPRODUCTIONW_WORKER_WIFI__
#define __CPRODUCTIONW_WORKER_WIFI__
#include <vconf.h>
#include "pmode/plugin/IPModeWorker.h"

typedef enum {
	PROFILE_FULL_INFO = 0x01,
	PROFILE_PARTIAL_INFO,
	PROFILE_BASIC_INFO
} profile_print_type_t;


typedef struct {
	char *file_name;      /**< Max Size: 30 Byte */
	unsigned char file_name_size;

	char *file_header;    /**< Max Size: 400 Byte */
	unsigned short file_header_size;

	char *file_content;   /**< Max Size: 30 KByte */
	unsigned short file_content_size;
} tPTP_Prod_CSV_Info;


class CProductionWorker_WIFI: public IPModeWorker      //<==== 1번 관련 내용
{
	public:
		CProductionWorker_WIFI();
		~CProductionWorker_WIFI();
		int ExecuteCommand(PM_COMMAND& tCommand);
	private:
		int command_adj_wifi(const PM_COMMAND *ac);
		int command_adj_wifi_boot(const PM_COMMAND *ac);
		int command_adj_wifi_rx_start(const PM_COMMAND *ac);
		int command_adj_wifi_rx_start_11n(const PM_COMMAND *ac);
		int command_adj_wifi_rx_stop(const PM_COMMAND *ac);		//int command_adj_wifi_rx_stop_11n(const PM_COMMAND *ac);
		int command_adj_wifi_tx_start_11bg(const PM_COMMAND *ac);
		//int command_adj_wifi_tx_start_11g(const PM_COMMAND *ac);
		int command_adj_wifi_tx_start_11n(const PM_COMMAND *ac);
		int command_adj_wifi_tx_stop(const PM_COMMAND *ac);
		int command_adj_wifi_tx_start_11n_ht40(const PM_COMMAND *ac);
		int command_adj_wifi_rx_start_11n_ht40(const PM_COMMAND *ac);
		int command_adj_wifi_shutdown(const PM_COMMAND *ac);
		int command_adj_wifi_addr_set(const PM_COMMAND *ac);
		int command_adj_wifi_set_country_channel(const PM_COMMAND *ac);
		int command_set_country(const PM_COMMAND *ac);
		int command_set_sns_gateway(const PM_COMMAND *ac);
		int command_sys_serial(const PM_COMMAND *ac);
		int command_model_name(const PM_COMMAND *ac);
		int command_sys_serial_set(const PM_COMMAND *ac);
		int command_wifi_scan(const PM_COMMAND *ac);
		int PMMakeCSVFile(char* pFilename, char* pTitle, char* pData);

		bool check_usb_jack(void);

		unsigned int prev_rxdfrmucastmbss, prev_pktengrxducast, prev_pktengrxdmcast;
		unsigned int diff_rx_packet;
};

#endif
