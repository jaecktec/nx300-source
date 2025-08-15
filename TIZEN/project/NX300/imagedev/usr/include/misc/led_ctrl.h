#ifndef __LED_CTRL_H__
#define __LED_CTRL_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
	BLINKING_AF_LED,
	BLINKING_CARD_LED,
	BLINKING_LED_MAX,
} eBLINKING_LED;

typedef enum
{
	LED_OFF,
	LED_ON,
} eONOFF_LED;

/* 
	ulDuty : 1 ~ 99 ( ON : ulPeriod * (ulDuty / 100) , OFF : ulPeriod * (100 - ulDuty) )
	ulPeriod : interval time greater than 100ms (ms)
*/
int start_blinking_led(eBLINKING_LED eLed, unsigned long ulDuty, unsigned long ulPeriod);

/* 
	eOnoff : last led state
*/
int stop_blinking_led(eBLINKING_LED eLed, eONOFF_LED eOnoff);

#ifdef __cplusplus
}
#endif

#endif //__LED_CTRL_H__
