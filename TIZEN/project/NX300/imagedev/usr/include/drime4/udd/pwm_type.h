/**
 * @file d4_PWM_config.h
 * @brief DRIMe4 PWM Structure&Enumeration Define
 * @author kyuchun han <kyuchun.han@samsung.com>
 * 2012 Samsung Electronics
 */
#ifndef _PWM_TYPE_H
#define _PWM_TYPE_H


enum pwm_ch {
	PWM_CH0,
	PWM_CH1,
	PWM_CH2,
	PWM_CH3,
	PWM_CH4,
	PWM_CH5,
	PWM_CH6,
	PWM_CH7,
	PWM_CH8,
	PWM_CH9,
	PWM_CH10,
	PWM_CH11,
	PWM_CH12,
	PWM_CH13,
	PWM_CH14,
	PWM_CH15,
	PWM_CH16,
	PWM_CH17,
	PWM_CH_MAX
};

enum pwm_op_mode {
	OP_ONETYPE_PULSE,     /**< Just using one pulse type */
	OP_MIX_PULSE,         /**< Just using mix pulse type */
	OP_CONTINUE_PULSE     /**< Just using continuous pulse type */
};

enum pwm_trigger_type {
	TP_SW_TRIGGER,        /**< Start Type for PWM Trigger is Enable bit setting */
	TP_HW_TRIGGER						/**< Start Type for PWM Trigger is External or VD Input */
};

enum pwm_trigger_sor {
	SOR_VD_TRIGGER,       /**< HW_TRIGGER VD Sync Input source */
	SOR_EXT_TRIGGER       /**< HW_TRIGGER External Input source */
};

enum pwm_start_edge {
	S_RISING_EDGE,			/**< Rising edge Trigger */
	S_FALLING_EDGE    	/**< Falling edge Trigger */
};

enum pwm_end_type {
	E_LOW_END,			/**< Low 상태에서 종료 */
	E_HIGH_END			/**< High 상태에서 종료 */
};

enum pwm_invert_type {
	TP_INVERT_OFF,			/**< Output Signal Invert Off */
	TP_INVERT_ON				/**< Output Signal Invert On */
};

enum pwm_invert_time {
	TM_INVERT_CONFIG,			/**< Invert enable time is config set */
	TM_INVERT_START			/**< Invert enable time is pwm enable time */
};

enum pwm_int_enable_type {
	INT_ALL_PERIOD,							/**< all period interrupt enable */
	INT_MIX_FIRST_PERIOD,				/**< just first signal period interrupt enable */
	INT_MIX_SECOND_PERIOD,		  /**< just second signal period interrupt enable */
	INT_MIX_LAST_END,						/**< just only last time interrupt enable */
	INT_NOT_USED
};


enum pwm_extint {
	EXT_INPUT_0,        /**< EXTINPUT Resource 0  */
	EXT_INPUT_1,        /**< EXTINPUT Resource 1  */
	EXT_INPUT_2,        /**< EXTINPUT Resource 2  */
	EXT_INPUT_3,        /**< EXTINPUT Resource 3  */
	EXT_INPUT_4,        /**< EXTINPUT Resource 4  */
	EXT_INPUT_5,        /**< EXTINPUT Resource 5  */
	EXT_INPUT_6,        /**< EXTINPUT Resource 6  */
	EXT_INPUT_7,        /**< EXTINPUT Resource 7  */
	EXT_INPUT_8         /**< EXTINPUT Resource 8  */
};

enum pwm_output_set {
	TM_OUT_LOW,			/**< Invert enable time is config set */
	TM_OUT_HIGH			/**< Invert enable time is pwm enable time */
};

enum pwm_pad_set {
	PAD_DISABLE,
	PAD_ENABLE
};


struct pwm_cyc_info {
	unsigned long long	period;		/**<  PWM Period value set (nsec)*/
	unsigned long long	duty;			/**<  PWM Duty value set(nsec)*/
	unsigned char count;					/**<  PWM number of plus set*/
};


struct pwm_conf_info {
	enum pwm_op_mode		opmode;					/**<  PWM의 생성 파형의 형태를 선택*/
	enum pwm_trigger_type	trigtype;		/**<  PWM 동작의 시작의 type을 선택*/
	struct pwm_cyc_info		freq1;				/**<  PWM의 동작모드 중 Continue 동작을 실행시키기 위해 설정하거나 mix tpye의 처음 동작 파형을 구현하기 위해 설정 */
	struct pwm_cyc_info		freq2;				/**<  PWM의 동작모드 중 on plus를 생성하기 위해 설정하거나 mix tpye의 두 번째 동작 파형을 구현하기 위해 설정 */
	enum pwm_trigger_sor	resource;			/**<  PWM Hardware Trigger의 Type을 선택함*/
	enum pwm_start_edge		starttype;		/**<  PWM Hardware Trigger가 반응하는 입력 상태의 Edge Type 설정 */
	enum pwm_end_type		endtype;					/**<  끝나는  Signal을 high 또는 low로 설정*/
	enum pwm_invert_type	invert;				/**<  만들어진 파형 전체를 뒤집을 경우 설정*/
	enum pwm_invert_time	ivt_time;			/**<  INVERT를 설정하는 시기 설정*/
};

/*
struct pwm_mconf_info {
    struct pwm_conf_info mch_config;
    struct pwm_conf_info sch_config;
};
*/

struct pwm_ch_data {
	int fd;
	enum pwm_ch ch;
	enum pwm_ch sch;
	unsigned int vaddr;
	unsigned int ipsize;
	unsigned int base;
	unsigned int sbase;
	unsigned int ext_base;
	unsigned int ext_base1;
	unsigned int invert_type;
	unsigned int invert_time;
	enum pwm_op_mode op_mode;
	enum pwm_start_edge	 s_type;
	enum pwm_end_type e_type;
	enum pwm_int_enable_type int_type;
	int swap;
	unsigned int last_ch;
	void *irq_event;
};

#endif /* _PWM_TYPE_H */
