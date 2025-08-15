#ifndef __DELAY_CHECK_H__
#define __DELAY_CHECK_H__

#define START_CHECK_POINT	0
#define END_CHECK_POINT		100
#define CR_CHECKED		100	
#define CR_INVALID_CHK_PNT	101
#define CR_END_VAL		101
#define MAX_CHK_CALL_DEPTH	3

extern unsigned int delay_time;
extern unsigned int check_point[MAX_CHK_CALL_DEPTH];
extern unsigned int cur_call_depth;

#define CHECK_INIT()	({	\
		int i;	\
		for (i=0; i<MAX_CHK_CALL_DEPTH; i++)	\
			check_point[i] = START_CHECK_POINT;	\
	})

#define CHECK_SET(msec)	({	\
			cur_call_depth = 0;	\
			delay_time = (msec);	\
			set_timer1(msec);	\
	})

#define CHECK_BRANCH	switch (check_point[cur_call_depth])

#define CHECK_START_CASE() case START_CHECK_POINT: \
		break

#define CHECK_CASE(i)	case (i): \
		check_point[cur_call_depth] = START_CHECK_POINT;	\
		restore_local_var();	\
		goto check_##i

#define CHECK_END_CASE() case END_CHECK_POINT:	\
		restore_local_var();	\
		goto check_end

#define CHECK_COMMON(i)		({	\
		if (delay_time && !__check_timer()) 	{	\
			save_local_var();	\
			check_point[cur_call_depth] = (i);	\
			return CR_CHECKED;	\
		}	\
	})

/*
 NOTE:
 check point number(used by CHECK() or CHECK_CALL()) 
 shoud be unique number.
*/

#define CHECK(i)	do {	\
		CHECK_COMMON(i);	\
check_##i:	;\
	} while (0)

#define CHECK_CALL(i)	do {	\
		CHECK_COMMON(i);	\
check_##i:	\
		cur_call_depth++;	\
	} while (0)

#define CHECK_RET(i,r)	({	\
		cur_call_depth--;	\
		if ((r) == CR_CHECKED)	{ 	\
			check_point[cur_call_depth] = i; \
			save_local_var();	\
			return r;	\
		}	\
		else if ((cur_call_depth == 0) && ((r) > CR_CHECKED) && ((r) <= CR_END_VAL)) {	\
			int j;	\
			printf("check_point[");	\
			for (j=0; j<MAX_CHK_CALL_DEPTH; j++)	\
				printf("%u ",check_point[j]);	\
			printf("]\n");	\
			save_local_var();	\
			return r;	\
		}	\
	})

#define CHECK_END()	do {	\
		check_point[cur_call_depth] = END_CHECK_POINT;	\
check_end:	;	\
		if (delay_time) {	\
				while (__check_timer()) \
					;	\
		}	\
	} while(0)

#define GET_CUR_CHK_PNT()	(check_point[cur_call_depth])

#endif /* __DELAY_CHECK_H__ */

