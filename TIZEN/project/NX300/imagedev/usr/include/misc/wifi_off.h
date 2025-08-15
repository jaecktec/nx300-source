#ifndef __WIFI_OFF_H__
#define __WIFI_OFF_H__

#ifdef __cplusplus
extern "C" {
#endif

#if 0
int is_wifi_module_exist(void);
#endif

int force_power_reboot(void);
int set_poweroff_enter(void);

#ifdef __cplusplus
}
#endif

#endif //__WIFI_OFF_H__