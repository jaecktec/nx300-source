/*
 * Copyright 2012-2013 Samsung Electronics Co., Ltd.
 *
 * Licensed under the Flora License, Version 1.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://floralicense.org/license/
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef _MOAAUTOMATA_
#define _MOAAUTOMATA_

#ifdef __cplusplus
extern "C"{
#endif


#ifndef FALSE
#define FALSE   0
#endif

#ifndef TRUE
#define TRUE    1
#endif



#define NUMBER_OF_STATE	7		/* STATE의 수 Iegal state 5 + illegal state 2*/

    /**
     * STATE 정의
     * 1 : EMPTYial State - 한글 조합문자와 백스페이스 이외의 문자가 들어 온 상태
     * 2 : 초성 - 초성을 조합하고 있는 상태
     * 3 : 초성 + 중성 - 중성을 조합하고 있는 상태
     * 4 : 초성 + 중성 + 단일종성 - 종성을 조합하고 있는 상태
     * 5 : 초성 + 중성 + 조합종성 - 종성이 완료되었으나 제 2자음이 초성으로 쓰일지 종성으로 쓰일지 모르는 상태
     * 6 : 초성 없이 중성이 온 상태
     * 7 : 초성 + 중성 없이 이중자음형태의 종성이 온 상태
     */
#define EMPTY_STATE					1
#define	CHO_STATE					2
#define	CHO_JUNG_STATE				3
#define	CHO_JUNG_SINGLEJONG_STATE	4
#define	CHO_JUNG_DOUBLEJONG_STATE	5
#define NOCHO_JUNG_ERROR_STATE		6
#define	NOCHO_NOJUNG_DOUBLEJONG_ERROR_STATE	7

// dalton additional code
// {
// 초성 + 중성 이후 입력된 자음이 Rotation Key 로 인해 마지막 자음이 초성으로 쓰일지 종성으로 쓰일지 모르는 상태
#define CHO_JUNG_CHO_STATE			8
// 초성 + 중성 + 단일종성 이후 입력된 자음이 Rotation Key 로 인해 마지막 자음이 초성으로 쓰일지 종성으로 쓰일지 모르는 상태
#define CHO_JUNG_SINGLEJONG_CHO_STATE	9
// }


    /**
     *	사용용어정의
     *	1. 단자음 : 하나로 이루어진 자음 11개 - ㄱㄴㄷㄹㅁㅂㅅㅇㅈㅊㅋㅌㅍㅎ
     *	2. 복자음 : 같은 자음 두개 로 이루어진다 5개 - ㄲㄸㅃㅆㅉ
     *	3. 단일처리자음 : 단자음 + 복자음 으로 백스페이스로 지워지는 단위이다.
     *	4. 이중자음 : 다른 자음 두개로 이루진다. 앞에 자음을 제 1자음, 뒤에 자음을 제 2자음이라 한다. 11개 - ㄳㄵㄶㄺㄻㄼㄽㄾㄿㅀㅄ
     *	5. 단모음 : 키보드 상의 모음으로 하나의 처리단위로 백스페이스로 지워지는 단위이다. 14개 -ㅏ ㅑ ㅓ ㅕ ㅗ ㅛ ㅜ ㅠ ㅡ l ㅔ ㅐ ㅖ ㅒ
     *	6. 이중모음 : 단모음으로 조합이 가능한 이중 모음, 앞의 모음을 제 1모음, 뒤의 모음을 제 2모음이라 한다. 7개 - ㅘ ㅙ ㅚ ㅝ ㅞ ㅟ ㅢ
     */

    /**
     * SIPKEY LIST
     * 모아키에서 사용하는 SIP(Software Input Panel) key의 인덱스 값 정의
     * 자음과 모음은 isJaeum flag를 이용하여 구분한다.
     */

#define SIPKEY_IDX0 	0	/* ㄱ */ /* . (천) */
#define SIPKEY_IDX1 	1	/* ㄲ */ /* ㅡ (지) */
#define SIPKEY_IDX2 	2	/* ㄴ */ /* ㅣ (인) */
#define SIPKEY_IDX3 	3	/* ㄷ */ /* ㅏ */
#define SIPKEY_IDX4 	4	/* ㄸ */ /* ㅑ */
#define SIPKEY_IDX5 	5	/* ㄹ */ /* ㅓ */
#define SIPKEY_IDX6 	6	/* ㅁ */ /* ㅕ */
#define SIPKEY_IDX7 	7	/* ㅂ */ /* ㅗ */
#define SIPKEY_IDX8 	8	/* ㅃ */ /* ㅛ */
#define SIPKEY_IDX9 	9	/* ㅅ */ /* ㅜ */
#define SIPKEY_IDX10 	10	/* ㅆ */ /* ㅠ */
#define SIPKEY_IDX11 	11	/* ㅇ */ /* ㅡ */
#define SIPKEY_IDX12	12	/* ㅈ */ /* ㅣ */
#define SIPKEY_IDX13 	13	/* ㅉ */ /* ㅐ */
#define SIPKEY_IDX14 	14	/* ㅊ */ /* ㅔ */
#define SIPKEY_IDX15 	15	/* ㅋ */ /* ㅒ */
#define SIPKEY_IDX16 	16	/* ㅌ */ /* ㅖ */
#define SIPKEY_IDX17 	17	/* ㅍ */
#define SIPKEY_IDX18 	18	/* ㅎ */

	// dalton additional codes
	// {
/* 3x4 keys */
#define SIPKEY_IDX19 	19	/* 3x4 4 Key */
#define SIPKEY_IDX20 	20	/* 3x4 5 Key */
#define SIPKEY_IDX21 	21	/* 3x4 6 Key */
#define SIPKEY_IDX22 	22	/* 3x4 7 Key */
#define SIPKEY_IDX23 	23	/* 3x4 8 Key */
#define SIPKEY_IDX24 	24	/* 3x4 9 Key */
#define SIPKEY_IDX25 	25	/* 3x4 0 Key */


/* 3x4 key rotational table */
// dalton additional code
// {
#define SIPKEY_BACKSPACE	-2
// }
#define SIPKEY_ERROR	-1
#define SIPKEY_3X4_KEY_ROTATION_CANIDATE_NUM 3
#define SIPKEY_3X4_KEY_START SIPKEY_IDX19
#define SIPKEY_3X4_KEY_END SIPKEY_IDX25
#define SIPKEY_3X4_KEY_NUM (SIPKEY_3X4_KEY_END - SIPKEY_3X4_KEY_START + 1)

	const static int SIPKEY3X4RotationTable[SIPKEY_3X4_KEY_NUM][SIPKEY_3X4_KEY_ROTATION_CANIDATE_NUM] = {
		{SIPKEY_IDX0,	SIPKEY_IDX15,	SIPKEY_IDX1},	/* 3x4 4 Key */
		{SIPKEY_IDX2,	SIPKEY_IDX5,	SIPKEY_ERROR},	/* 3x4 5 Key */
		{SIPKEY_IDX3,	SIPKEY_IDX16,	SIPKEY_IDX4},	/* 3x4 6 Key */
		{SIPKEY_IDX7,	SIPKEY_IDX17,	SIPKEY_IDX8},	/* 3x4 7 Key */
		{SIPKEY_IDX9,	SIPKEY_IDX18,	SIPKEY_IDX10},	/* 3x4 8 Key */
		{SIPKEY_IDX12,	SIPKEY_IDX14,	SIPKEY_IDX13},	/* 3x4 9 Key */
		{SIPKEY_IDX11,	SIPKEY_IDX6,	SIPKEY_ERROR},	/* 3x4 0 Key */
	};
	// }

    /**
     * SIPKEY Unicode 값 정의
     */

#define SIPKEY_TABLE_SIZE 19 /* 단자음 (14) + 복자음 (5) */

    const static unsigned short SIPKEYUnicodeTable[SIPKEY_TABLE_SIZE] = {
        0x1100,		/* 0 ㄱ */
        0x1101,		/* 1 ㄲ */
        0x1102,		/* 2 ㄴ */
        0x1103,		/* 3 ㄷ */
        0x1104,		/* 4 ㄸ */
        0x1105,		/* 5 ㄹ */
        0x1106,		/* 6 ㅁ */
        0x1107,		/* 7 ㅂ */
        0x1108,		/* 8 ㅃ */
        0x1109,		/* 9 ㅅ */
        0x110A,		/* 10 ㅆ */
        0x110B,		/* 11 ㅇ */
        0x110C,		/* 12 ㅈ */
        0x110D,		/* 13 ㅉ */
        0x110E,		/* 14 ㅊ */
        0x110F,		/* 15 ㅋ */
        0x1110,		/* 16 ㅌ */
        0x1111,		/* 17 ㅍ */
        0x1112,		/* 18 ㅎ */
    };

    /**
     * 초성의 Unicode 값 정의
     * SIPKEY 와 alias 한다.
     */
#define CHO_TABLE_SIZE SIPKEY_TABLE_SIZE


    /**
     * 중성의 Unicode 값 정의
     */

#define JUNG_TABLE_SIZE 23 /* 천(1) + 천천(1) + 단모음 (14) + 이중모음(7) = 23 */

    const static unsigned short JUNGUnicodeTable[JUNG_TABLE_SIZE] = {
        0x00B7,	/* 0 .(천) */ //0x119E  0x00B7  '.'
        0x2025,	/* 1 ..(천천) */ //0x11A2 0x2025 '..'
        0x1161,	/* 2 ㅏ */
        0x1162,	/* 3 ㅐ */
        0x1163,	/* 4 ㅑ */
        0x1164,	/* 5 ㅒ */
        0x1165,	/* 6 ㅓ */
        0x1166,	/* 7 ㅔ */
        0x1167,	/* 8 ㅕ */
        0x1168,	/* 9 ㅖ */
        0x1169,	/* 10 ㅗ */
        0x116a,	/* 11 ㅘ */
        0x116b,	/* 12 ㅙ */
        0x116c,	/* 13 ㅚ */
        0x116d,	/* 14 ㅛ */
        0x116e,	/* 15 ㅜ */
        0x116f,	/* 16 ㅝ */
        0x1170,	/* 17 ㅞ */
        0x1171,	/* 18 ㅟ */
        0x1172,	/* 19 ㅠ */
        0x1173,	/* 20 ㅡ */
        0x1174,	/* 21 ㅢ */
        0x1175,	/* 22 ㅣ */

    };


    /**
     * 모음 오토마타
     * - 현재 모음과 입력된 모음(천지인)이 결합하여 생성되는 모음의 index를 표시
     * - COMBINATION_FAIL 은 결합 불가능을 표시
     */

#define MOEUMAUTOMATA_TABLE_SIZE JUNG_TABLE_SIZE+1	/* 중성 + Empty State */
#define COMBINATION_FAIL -1 /* 모음 결합 실패 */

#define CHUN_MOEUM_AUTOMATA_INDEX 0
#define CHUN_CHUN_MOEUM_AUTOMATA_INDEX 1
#define I_MOEUM_AUTOMATA_INDEX 4			//'ㅑ'의 인덱스 - '.'에 의한 토글을 처리하기 위해
#define B_MOEUM_AUTOMATA_INDEX 19			//'ㅠ'의 인덱스 - '.'에 의한 토글을 처리하기 위해

#define U_MOEUM_AUTOMATA_INDEX 6			//'ㅓ'의 인덱스 - 'ㅕ' 처리하기 위해
#define O_MOEUM_AUTOMATA_INDEX 10			//'ㅗ'의 인덱스 - 'ㅛ' 처리하기 위해
#define YEO_MOEUM_AUTOMATA_INDEX 8			//'ㅕ'의 인덱스
#define YO_MOEUM_AUTOMATA_INDEX 14			//'ㅛ'의 인덱스

#define MOEUM_EMPTY 23

// dalton changed code
// {
    const static int MOEUMAutomata[MOEUMAUTOMATA_TABLE_SIZE][17] = {
/*					.(천)				지(ㅡ)				인(ㅣ)				ㅏ					ㅑ					ㅓ					ㅕ					ㅗ					ㅛ					ㅜ					ㅠ					ㅡ					ㅣ					ㅐ					ㅔ					ㅒ					ㅖ */
/* 0 .(천) */		{1,					10,					6,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 1 ..(천천) */	{0,					14,					8,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 2 ㅏ */			{4,					COMBINATION_FAIL,	3,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 3 ㅐ */			{5,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 4 ㅑ */			{2,					COMBINATION_FAIL,	5,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 5 ㅒ */			{3,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 6 ㅓ */			{8,					COMBINATION_FAIL,	7,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 7 ㅔ */			{9				,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 8 ㅕ */			{6,					COMBINATION_FAIL,	9,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 9 ㅖ */			{7,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 10 ㅗ */			{COMBINATION_FAIL,	COMBINATION_FAIL,	13,					11,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	13,					12,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 11 ㅘ */			{COMBINATION_FAIL,	COMBINATION_FAIL,	12,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 12 ㅙ */			{COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 13 ㅚ */			{11,				COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 14 ㅛ */			{10,				COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 15 ㅜ */			{19,				COMBINATION_FAIL,	18,					COMBINATION_FAIL,	COMBINATION_FAIL,	16,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	18,					COMBINATION_FAIL,	17,					COMBINATION_FAIL,	COMBINATION_FAIL},
/* 16 ㅝ */			{COMBINATION_FAIL,	COMBINATION_FAIL,	17,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 17 ㅞ */			{COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 18 ㅟ */			{16,				COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 19 ㅠ */			{15,				COMBINATION_FAIL,	16,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 20 ㅡ */			{15,				COMBINATION_FAIL,	21,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	21,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 21 ㅢ */			{COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 22 ㅣ */			{2,					COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL,	COMBINATION_FAIL},
/* 23 EMPTY */		{0,					20,					22,					2,					4,					6,					8,					10,					14,					15,					19,					20,					22,					3,					7,					5,					9,},
    };
// }


    /**
     * 종성의 Unicode 값 정의
     */

#define JONG_TABLE_SIZE 27 /* 단자음 (14) + 복자음 (ㄲ, ㅆ) + 이중자음(11) = 27*/

    const static unsigned short JONGUnicodeTable[JONG_TABLE_SIZE] = {
        0x11A8,		/* 0 ㄱ */
        0x11A9,		/* 1 ㄲ */
        0x11AA,		/* 2 ㄳ */
        0x11AB,		/* 3 ㄴ */
        0x11AC,		/* 4 ㄵ */
        0x11AD,		/* 5 ㄶ */
        0x11AE,		/* 6 ㄷ */
        0x11AF,		/* 7 ㄹ */
        0x11B0,		/* 8 ㄺ */
        0x11B1,		/* 9 ㄻ */
        0x11B2,		/* 10 ㄼ */
        0x11B3,		/* 11 ㄽ */
        0x11B4,		/* 12 ㄾ */
        0x11B5,		/* 13 ㄿ */
        0x11B6,		/* 14 ㅀ */
        0x11B7,		/* 15 ㅁ */
        0x11B8,		/* 16 ㅂ */
        0x11B9,		/* 17 ㅄ */
        0x11BA,		/* 18 ㅅ */
        0x11BB,		/* 19 ㅆ */
        0x11BC,		/* 20 ㅇ */
        0x11BD,		/* 21 ㅈ */
        0x11BE,		/* 22 ㅊ */
        0x11BF,		/* 23 ㅋ */
        0x11C0,		/* 24 ㅌ */
        0x11C1,		/* 25 ㅍ */
        0x11C2,		/* 26 ㅎ */
    };

    /**
     * 이중자음이 어떤 단자음의 결합으로 이루어졌는지를 나타내는 테이블 : 이중자음이 분리되어 종성과 초성으로 사용될 때 쓰임
     * 이중자음의 종성인덱스를 이용하여 테이블을 서치하여 제1자음의 종성인덱스와 제 2 자음의 초성인덱스를 가져온다.
     */

#define INVALID -1  /* 단일처리자음인 경우 : 제 1자음과 제 2자음으로 나누어 사용할 수 없음*/

    const static int DJONGIndexTable[JONG_TABLE_SIZE][2] = {
        /*	제 1자음	제 2자음		*/
		{INVALID,	INVALID},				/* 0 ㄱ */
        {INVALID,	INVALID},				/* 1 ㄲ */
        {0,				9},					/* 2 ㄳ */
        {INVALID,	INVALID},				/* 3 ㄴ */
        {3,				12},				/* 4 ㄵ */
        {3,				18},				/* 5 ㄶ */
        {INVALID,	INVALID},				/* 6 ㄷ */
        {INVALID,	INVALID},				/* 7 ㄹ */
        {7,				0},					/* 8 ㄺ */
        {7,				6},					/* 9 ㄻ */
        {7,				7},					/* 10 ㄼ */
        {7,				9},					/* 11 ㄽ */
        {7,				16},				/* 12 ㄾ */
        {7,				17},				/* 13 ㄿ */
        {7,				18},				/* 14 ㅀ */
        {INVALID,	INVALID},				/* 15 ㅁ */
        {INVALID,	INVALID},				/* 16 ㅂ */
        {16,			9},					/* 17 ㅄ */
        {INVALID,	INVALID},				/* 18 ㅅ */
        {INVALID,	INVALID},				/* 19 ㅆ */
        {INVALID,	INVALID},				/* 20 ㅇ */
        {INVALID,	INVALID},				/* 21 ㅈ */
        {INVALID,	INVALID},				/* 22 ㅊ */
        {INVALID,	INVALID},				/* 23 ㅋ */
        {INVALID,	INVALID},				/* 24 ㅌ */
        {INVALID,	INVALID},				/* 25 ㅍ */
        {INVALID,	INVALID},				/* 26 ㅎ */

    };


    /**
     * HCJAMO(Hangul Compatibility Jamo) Unicode Table
     * - 초성이나 중성, 종성등이 조합되지 않고 단독으로 쓰일 때는 Unicode Hangul Compatibility Jamo 를 사용해야 한다.
     * - 중성의 경우는 중성 Unicode에 보정값을 더하여 Hangul Compatibility Jamo unicode를 변환이 가능하다.
     * - 따라서 자음부분만을 정의하여 사용하였다.
     */

#define HCJAMO_TABLE_SIZE 30 /* 단자음 (14) + 복자음 (5) + 이중자음 (11) = 30 */

    const static unsigned short HCJAMOUnicodeTable[HCJAMO_TABLE_SIZE] = {
        0x3131,		/* 0 ㄱ */
        0x3132,		/* 1 ㄲ */
        0x3133,		/* 2 ㄳ */
        0x3134,		/* 3 ㄴ */
        0x3135,		/* 4 ㄵ */
        0x3136,		/* 5 ㄶ */
        0x3137,		/* 6 ㄷ */
        0x3138,		/* 7 ㄸ */
        0x3139,		/* 8 ㄹ */
        0x313A,		/* 9 ㄺ */
        0x313B,		/* 10 ㄻ */
        0x313C,		/* 11 ㄼ */
        0x313D,		/* 12 ㄽ */
        0x313E,		/* 13 ㄾ */
        0x313F,		/* 14 ㄿ */
        0x3140,		/* 15 ㅀ */
        0x3141,		/* 16 ㅁ */
        0x3142,		/* 17 ㅂ */
        0x3143,		/* 18 ㅃ */
        0x3144,		/* 19 ㅄ */
        0x3145,		/* 20 ㅅ */
        0x3146,		/* 21 ㅆ */
        0x3147,		/* 22 ㅇ */
        0x3148,		/* 23 ㅈ */
        0x3149,		/* 24 ㅉ */
        0x314A,		/* 25 ㅊ */
        0x314B,		/* 26 ㅋ */
        0x314C,		/* 27 ㅌ */
        0x314D,		/* 28 ㅍ */
        0x314E,		/* 29 ㅎ */

    };

    /**
     * 중성 Unicode를 Hangul Compatibility Jamo unicode로 변환하기 위한 보정값
     * '.'과 '..'을 제외하고 JUNGUnicodeTable[idx] + 0x1FEE 로 컨버젼 가능
     */
#define COMPENSATE_VALUE_FOR_JUNGUCODE 0x1FEE


    /**
     * 종성불가 자음 정의 테이블
     * - 현재 입력으로 들어온 SIPKEY가 종성으로 사용될 수 있는 지를 표시
     * - 종성불가이면 조합중인 글자를 완료 시키고 항상 초성으로 사용될 수 있도록 한다.
     */
    const static int CANTJONGTable[] = {
        TRUE,		/* 0 ㄱ */
        TRUE,		/* 1 ㄲ */
        TRUE,		/* 2 ㄴ */
        TRUE,		/* 3 ㄷ */
        FALSE,		/* 4 ㄸ */
        TRUE,		/* 5 ㄹ */
        TRUE,		/* 6 ㅁ */
        TRUE,		/* 7 ㅂ */
        FALSE,		/* 8 ㅃ */
        TRUE,		/* 9 ㅅ */
        TRUE,		/* 10 ㅆ */
        TRUE,		/* 11 ㅇ */
        TRUE,		/* 12 ㅈ */
        FALSE,		/* 13 ㅉ */
        TRUE,		/* 14 ㅊ */
        TRUE,		/* 15 ㅋ */
        TRUE,		/* 16 ㅌ */
        TRUE,		/* 17 ㅍ */
        TRUE,		/* 18 ㅎ */
    };

    /**
     * 종성을 초성의 index로 바꾸는 테이블
     * - 조합중인 글자의 종성을 새로운 글자의 초성으로 사용할 때 쓰임
     * - '굴'에서 'ㅣ'가 들어 와서 '구''리'가 되는 경우
     */
    const static int JONG2CHOTable[JONG_TABLE_SIZE] = {
        0,				/* 0 ㄱ */
        1,				/* 1 ㄲ */
        INVALID,		/* 2 ㄳ */
        2,				/* 3 ㄴ */
        INVALID,		/* 4 ㄵ */
        INVALID,		/* 5 ㄶ */
        3,				/* 6 ㄷ */
        5,				/* 7 ㄹ */
        INVALID,		/* 8 ㄺ */
        INVALID,		/* 9 ㄻ */
        INVALID,		/* 10 ㄼ */
        INVALID,		/* 11 ㄽ */
        INVALID,		/* 12 ㄾ */
        INVALID,		/* 13 ㄿ */
        INVALID,		/* 14 ㅀ */
        6,				/* 15 ㅁ */
        7,				/* 16 ㅂ */
        INVALID,		/* 17 ㅄ */
        9,				/* 18 ㅅ */
        10,				/* 19 ㅆ */
        11,				/* 20 ㅇ */
        12,				/* 21 ㅈ */
        14,				/* 22 ㅊ */
        15,				/* 23 ㅋ */
        16,				/* 24 ㅌ */
        17,				/* 25 ㅍ */
        18,				/* 26 ㅎ */
    };


    /**
     * SIPKEY를 종성의 index로 바꾸는 테이블
     * - 입력된 SIPKEY가 조합중인 글자의 종성으로 사용될 때 쓰임
     * - '구'에서 'ㄹ'이 입력되어 '굴'이 생성된 경우 'ㄹ'의 SIPKEY 인덱스를 '굴'에서 사용될 수 있도록 종성 인덱스로 바꾸어 준다
     */
    const static unsigned short SIPKEY2JONGTable[SIPKEY_TABLE_SIZE] = {
        0,		/* 0 ㄱ */
        1,		/* 1 ㄲ */
        3,		/* 2 ㄴ */
        6,		/* 3 ㄷ */
        INVALID,/* 4 ㄸ */
        7,		/* 5 ㄹ */
        15,		/* 6 ㅁ */
        16,		/* 7 ㅂ */
        INVALID,/* 8 ㅃ */
        18,		/* 9 ㅅ */
        19,		/* 10 ㅆ */
        20,		/* 11 ㅇ */
        21,		/* 12 ㅈ */
        INVALID,/* 13 ㅉ */
        22,		/* 14 ㅊ */
        23,		/* 15 ㅋ */
        24,		/* 16 ㅌ */
        25,		/* 17 ㅍ */
        26,		/* 18 ㅎ */
    };

    /**
     * 초성을 HCJAMO Unicode의 index로 바꾸는 테이블
     * - CHO_STATE에서 조합중인 글자를 표시하기 위해 사용
     */
    const static unsigned short CHO2HCJAMOTable[CHO_TABLE_SIZE] = {
        0,		/* 0 ㄱ */
        1,		/* 1 ㄲ */
        3,		/* 2 ㄴ */
        6,		/* 3 ㄷ */
        7,		/* 4 ㄸ */
        8,		/* 5 ㄹ */
        16,		/* 6 ㅁ */
        17,		/* 7 ㅂ */
        18,		/* 8 ㅃ */
        20,		/* 9 ㅅ */
        21,		/* 10 ㅆ */
        22,		/* 11 ㅇ */
        23,		/* 12 ㅈ */
        24,		/* 13 ㅉ */
        25,		/* 14 ㅊ */
        26,		/* 15 ㅋ */
        27,		/* 16 ㅌ */
        28,		/* 17 ㅍ */
        29,		/* 18 ㅎ */
    };


    /**
     * 종성을 HCJAMO Unicode의 index로 바꾸는 테이블
     * - 초성과 초성이 결합하여 종성이중자음이 될때 이를 표시하기 위해 사용
     * - 'ㄱ'에서 'ㅅ'이 들어 와서 'ㄳ'이 되는 경우
     */
    const static int JONG2HCJAMOTable[JONG_TABLE_SIZE] = {
        0,				/* 0 ㄱ */
        1,				/* 1 ㄲ */
        2,				/* 2 ㄳ */
        3,				/* 3 ㄴ */
        4,				/* 4 ㄵ */
        5,				/* 5 ㄶ */
        6,				/* 6 ㄷ */
        8,				/* 7 ㄹ */
        9,				/* 8 ㄺ */
        10,				/* 9 ㄻ */
        11,				/* 10 ㄼ */
        12,				/* 11 ㄽ */
        13,				/* 12 ㄾ */
        14,				/* 13 ㄿ */
        15,				/* 14 ㅀ */
        16,				/* 15 ㅁ */
        17,				/* 16 ㅂ */
        19,				/* 17 ㅄ */
        20,				/* 18 ㅅ */
        21,				/* 19 ㅆ */
        22,				/* 20 ㅇ */
        23,				/* 21 ㅈ */
        25,				/* 22 ㅊ */
        26,				/* 23 ㅋ */
        27,				/* 24 ㅌ */
        28,				/* 25 ㅍ */
        29,				/* 26 ㅎ */
    };


    typedef struct makecodeinfo {
        unsigned int size; // 조합중인 코드의 크기 (자음 + 천(.) 이나 자음 + 천천(..) 은 2, 나머지는 1)
        unsigned short ucode[2]; // 조합중인 글자의 유니코드 값
        unsigned short cho_idx;
        unsigned short jung_idx;
        unsigned short jong_idx;
		// dalton additional code
		// {
        unsigned short next_cho_idx;
		// }
    } MAKECODE;


    extern MAKECODE g_makecode;


    typedef struct madecodeinfo {
        unsigned int size; // 조합 완료된 코드의 크기 (자음 + 천(.) 이나 자음 + 천천(..) 은 2, 나머지는 1, 조합완료된 코드가 없는 경우 0)
        unsigned short ucode[2]; // 조합중인 글자의 유니코드 값
    } MADECODE;


#define IN_COMPOSITION 0	/* 조합중이어서 조합완료된 코드가 없음을 표시 */


//---- Back space 처리를 위한 정의 부분 start -----------
    typedef struct automatahistoryinfo {
        int state;				//오토마타의 상태
        MAKECODE makecode;		//조합중인 글자
    } AUTOMATA_HISTORY_INFO;

#define MAX_AUTOMATA_HISTORY_LENGTH 10 // 자음(2) + 모음(5) + 자음(2) + 더미(1) = 10

#define EMPTY_CODE -1

    /**
     * Back Space 가 눌렸을 때 모음부분을 처리하기 위한 Automata History Stack POP 정보
     * - 자음은 입력단위로 지워지나 모음은 입력단위가 아닌 단모음 단위로 지워진다.
     */
    const static int BS_MOEUMInfo[JUNG_TABLE_SIZE] = {
        1,	/* 0 .(천) */
        2,	/* 1 ..(천천) */
        2, 	/* 2 ㅏ */
        3, 	/* 3 ㅐ */
        3, 	/* 4 ㅑ */
        4, 	/* 5 ㅒ */
        2, 	/* 6 ㅓ */
        3, 	/* 7 ㅔ */
        3, 	/* 8 ㅕ */
        4, 	/* 9 ㅖ */
        2, 	/* 10 ㅗ */
        2, 	/* 11 ㅘ */
        3, 	/* 12 ㅙ */
        1, 	/* 13 ㅚ */
        3, 	/* 14 ㅛ */
        2, 	/* 15 ㅜ */
        2, 	/* 16 ㅝ */
        3, 	/* 17 ㅞ */
        1, 	/* 18 ㅟ */
        3, 	/* 19 ㅠ */
        1,	/* 20 ㅡ */
        2,	/* 21 ㅢ */
        1, 	/* 22 ㅣ */
    };

	// dalton additional code
	// {
	/**
	* Back Space 가 눌렸을 때 모음부분을 처리하기 위한 모음 변환 Table
	* - 자음은 입력단위로 지워지나 모음은 입력단위가 아닌 단모음 단위로 지워진다.
	*/
	const static int BS_MOEUMInfo_Automata[JUNG_TABLE_SIZE] = {
		EMPTY_CODE, 	/* 0 .(천) */
		EMPTY_CODE, 	/* 1 ..(천천) */
		EMPTY_CODE, 	/* 2 ㅏ */
		EMPTY_CODE, 	/* 3 ㅐ */
		EMPTY_CODE, 	/* 4 ㅑ */
		EMPTY_CODE, 	/* 5 ㅒ */
		EMPTY_CODE, 	/* 6 ㅓ */
		EMPTY_CODE, 	/* 7 ㅔ */
		EMPTY_CODE, 	/* 8 ㅕ */
		EMPTY_CODE, 	/* 9 ㅖ */
		EMPTY_CODE, 	/* 10 ㅗ */
		10, 			/* 11 ㅘ */ /* -> ㅗ */
		10, 			/* 12 ㅙ */ /* -> ㅗ */
		10, 			/* 13 ㅚ */ /* -> ㅗ */
		EMPTY_CODE, 	/* 14 ㅛ */
		EMPTY_CODE, 	/* 15 ㅜ */
		15, 			/* 16 ㅝ */ /* -> ㅜ */
		15,				/* 17 ㅞ */ /* -> ㅜ */
		15, 			/* 18 ㅟ */ /* -> ㅜ */
		EMPTY_CODE, 	/* 19 ㅠ */
		EMPTY_CODE, 	/* 20 ㅡ */
		20,				/* 21 ㅢ */ /* -> ㅡ */
		EMPTY_CODE, 	/* 22 ㅣ */
	};
	// }


	// dalton additional code
	// {
	/**
	* 3X4 Rotation을 통해 종성이중자음이 될 수 있는 Key를 나타내는 테이블
	* - 입력된 자음 Key가 이전 조합글자와 Composition state를 유지해야 하는지를 판단
	* - '할'에서 'ㄷ'이 입력되어 '할ㄷ'이 생성된 경우 'ㄷ'이 'ㅌ'로 Rotation되어 '핥' 이 될 수 있으므로 
	* - Composition State를 유지해야 하는데, 이러한 판단을 하기 위한 Table
	*/
	const static bool RotationKey_CanBe_DOUBLEJONG[JONG_TABLE_SIZE][SIPKEY_3X4_KEY_NUM] = {
		// 3X4_4Key,	3X4_5Key,	3X4_6Key,	3X4_7Key,	3X4_8Key,	3X4_9Key,	3X4_0Key,
		{FALSE,			FALSE,		FALSE,		FALSE,		TRUE,		FALSE,		FALSE},		/* 0 ㄱ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 1 ㄲ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 2 ㄳ */
		{FALSE,			FALSE,		FALSE,		FALSE,		TRUE,		TRUE,		FALSE},		/* 3 ㄴ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 4 ㄵ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 5 ㄶ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 6 ㄷ */
		{TRUE,			FALSE,		TRUE,		TRUE,		TRUE,		FALSE,		TRUE},		/* 7 ㄹ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 8 ㄺ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 9 ㄻ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 10 ㄼ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 11 ㄽ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 12 ㄾ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 13 ㄿ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 14 ㅀ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 15 ㅁ */
		{FALSE,			FALSE,		FALSE,		FALSE,		TRUE,		FALSE,		FALSE},		/* 16 ㅂ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 17 ㅄ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 18 ㅅ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 19 ㅆ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 20 ㅇ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 21 ㅈ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 22 ㅊ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 23 ㅋ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 24 ㅌ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 25 ㅍ */
		{FALSE,			FALSE,		FALSE,		FALSE,		FALSE,		FALSE,		FALSE},		/* 26 ㅎ */
	};
	// }


//------ Back space 처리를 위한 정의 부분 end -----------


    /* 한글 조합을 처리하는 오토 마타의 메인 부분이다. */
    int MOA_Automata(int p_isJAEUM, unsigned short p_SIPKey, MADECODE *p_madecode);

    /* This saves/loads current state of automata */
    void Backup_Automata();
    void Restore_Automata();

    /* ---------------- state 간의 전이시 수행하는 action 부분이다. ----------------------- */

    /* ACTION_EMPTY_2_CHO : EMPTY_STATE에서 CHO_STATE로 갈때 처리 */
    void ACTION_EMPTY_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_CHO_2_CHO_JUNG : CHO_STATE에서 CHO_JUNG_STATE로 갈때 처리 */
    void ACTION_CHO_2_CHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_CHO_JUNG_2_CHO_JUNG : CHO_JUNG_STATE에서 CHO_JUNG_STATE로 갈때 처리 - 모음이 계속 조합될 때 */
    void ACTION_CHO_JUNG_2_CHO_JUNG(unsigned short p_SIPKey, unsigned short p_jung_idx, MADECODE *p_madecode);

    /* ACTION_CHO_JUNG_2_CHO : CHO_JUNG_STATE에서 CHO_STATE로 갈때 처리 - 종성불가자음 이 올 때 */
    void ACTION_CHO_JUNG_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode);

	// dalton additional code
	// {
	bool ACTION_ERROR_KEY(unsigned short p_SIPKey, MADECODE *p_madecode);
	bool ACTION_BACKSPACE_KEY(unsigned short p_SIPKey, MADECODE *p_madecode);

	/* ACTION_CHO_JUNG_2_CHO_JUNG_CHO : CHO_JUNG_STATE에서 CHO_JUNG_CHO_STATE로 갈때 처리 - 3X4 Rotation 종성불가자음 이 올 때 */
	void ACTION_CHO_JUNG_2_CHO_JUNG_CHO(unsigned short p_SIPKey, MADECODE *p_madecode);

	/* ACTION_CHO_JUNG_CHO_2_CHO : CHO_JUNG_CHO_STATE에서 CHO_STATE로 갈때 처리 - 다른 자음Key 입력시 */
	void ACTION_CHO_JUNG_CHO_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode);
	/* ACTION_CHO_JUNG_CHO_2_CHO_JUNG : CHO_JUNG_CHO_STATE에서 CHO_JUNG_STATE로 갈때 처리 - 모음 입력시 */
	void ACTION_CHO_JUNG_CHO_2_CHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode);

	/* ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG_SINGLEJONG_CHO : CHO_JUNG_SINGLEJONG_STATE에서 CHO_JUNG_SINGLEJONG_CHO_STATE로 갈때 처리 - 3X4 Rotation 종성조합불가자음 이 올 때 */
	void ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG_SINGLEJONG_CHO(unsigned short p_SIPKey, MADECODE *p_madecode);

	/* ACTION_CHO_JUNG_SINGLEJONG_CHO_2_CHO : CHO_JUNG_SINGLEJONG_CHO_STATE에서 CHO_STATE로 갈때 처리 - 다른 자음Key 입력시 */
	void ACTION_CHO_JUNG_SINGLEJONG_CHO_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode);
	/* ACTION_CHO_JUNG_SINGLEJONG_CHO_2_CHO_JUNG : CHO_JUNG_SINGLEJONG_CHO_STATE에서 CHO_JUNG_STATE로 갈때 처리 - 모음 입력시 */
	void ACTION_CHO_JUNG_SINGLEJONG_CHO_2_CHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode);
	// }

    /* ACTION_CHO_JUNG_2_CHO_JUNG_SINGLEJONG : CHO_JUNG_STATE에서 CHO_JUNG_SINGLEJONG_STATE로 갈때 처리 - 종성으로 단일자음 사용 */
    void ACTION_CHO_JUNG_2_CHO_JUNG_SINGLEJONG(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG : CHO_JUNG_SINGLEJONG_STATE에서 CHO_JUNG_STATE로 갈때 처리 - 종성이 나온 상태에서 모음이 나올 때 */
    void ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_CHO_JUNG_SINGLEJONG_2_CHO : CHO_JUNG_SINGLEJONG_STATE에서 CHO_STATE로 갈때 처리 - 종성조합불가자음이 나올때 */
    void ACTION_CHO_JUNG_SINGLEJONG_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG_DOUBLEJONG : CHO_JUNG_SINGLEJONG_STATE에서 CHO_JUNG_DOUBLEJONG_STATE로 갈때 처리 - 종성조합가능자음이 나올때 */
    void ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG_DOUBLEJONG(unsigned short p_johapjaeum_idx, MADECODE *p_madecode);

    /* ACTION_CHO_JUNG_DOUBLEJONG_2_CHO_JUNG : CHO_JUNG_DOUBLEJONG_STATE에서 CHO_JUNG_STATE로 갈때 처리 - 조합종성이 나온상태에서 모음이 나올때 */
    void ACTION_CHO_JUNG_DOUBLEJONG_2_CHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_CHO_JUNG_DOUBLEJONG_2_CHO : CHO_JUNG_DOUBLEJONG_STATE에서 CHO_STATE로 갈때 처리 - 조합종성이 나온상태에서 자음이 나올때 */
    void ACTION_CHO_JUNG_DOUBLEJONG_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* --------------- state 전이시 발생하는 ERROR를 처리하기 위한 action 부분이다. ------------------ */

    /* ACTION_ERROR_EMPTY_2_NOCHO_JUNG : EMPTY_STATE에서 NOCHO_JUNG_ERROR_STATE로 갈때 처리 - 초성없이 모음이 나올 떄 */
    void ACTION_ERROR_EMPTY_2_NOCHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_ERROR_CHO_2_CHO : CHO_STATE에서 CHO_STATE로 갈때 처리 - 초성 자음 뒤에 그것과 결합할 수 없는 초성 자음이 나옴 */
    void ACTION_ERROR_CHO_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_ERROR_CHO_2_NOCHO_NOJUNG_DOUBLEJONG : CHO_STATE 에서 NOCHO_NOJUNG_DOUBLEJONG_ERROR_STATE로 갈때 처리 - 초성과 중성 없이 조합종성이 만들어 지는 상태 */
    void ACTION_ERROR_CHO_2_NOCHO_NOJUNG_DOUBLEJONG(int johapjaeum_idx, MADECODE *p_madecode);

    /* ACTION_ERROR_CHO_JUNG_2_CHO : CHO_JUNG_STATE에서 CHO_STATE로 갈때 처리 - 초중에서 자음이 나왔으나 앞에 모음이 천('.') 또는 천천('..') 일때 */
    void ACTION_ERROR_CHO_JUNG_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_ERROR_CHO_JUNG_2_NOCHO_JUNG : CHO_JUNG_STATE에서 NOCHO_JUNG_STATE로 갈때 처리 - 초중상태에서 모음 조합중 결합하지 못하는 모음이 나올 떄 */
    void ACTION_ERROR_CHO_JUNG_2_NOCHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_ERROR_NOCHO_JUNG_2_CHO : NOCHO_JUNG_STATE에서 CHO_STATE로 갈때 처리 - 초성없이 모음 조합중 자음이 나올때 */
    void ACTION_ERROR_NOCHO_JUNG_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_ERROR_NOCHO_JUNG_2_NOCHO_JUNG_COMBINATION_NO : NOCHO_JUNG_STATE에서 NOCHO_JUNG_STATE로 갈때 처리 - 초성없이 모음 조합중 결합할 수 없는 모음이 나왔을 때 */
    void ACTION_ERROR_NOCHO_JUNG_2_NOCHO_JUNG_COMBINATION_NO(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_ERROR_NOCHO_JUNG_2_NOCHO_JUNG_COMBINATION_OK : NOCHO_JUNG_STATE에서 NOCHO_JUNG_STATE로 갈때 처리 - 초성없이 모음 조합중 결합 가능한 모음이 나올 때 */
    void ACTION_ERROR_NOCHO_JUNG_2_NOCHO_JUNG_COMBINATION_OK(unsigned short p_SIPKey, int p_jung_idx, MADECODE *p_madecode);

    /* ACTION_ERROR_NOCHO_NOJUNG_DOUBLEJONG_2_CHO : NOCHO_NOJUNG_DOUBLEJONG_STATE에서 CHO_STATE로 갈때 처리 - 초성과 중성없이 조합종성이 나온상태에서 자음이 나올때 */
    void ACTION_ERROR_NOCHO_NOJUNG_DOUBLEJONG_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode);

    /* ACTION_ERROR_NOCHO_NOJUNG_DOUBLEJONG_2_CHO_JUNG : NOCHO_NOJUNG_DOUBLEJONG_STATE에서 CHO_STATE로 갈때 처리 - 초성과 중성없이 조합종성이 나온상태에서 모음이 나올때 */
    void ACTION_ERROR_NOCHO_NOJUNG_DOUBLEJONG_2_CHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode);

//-------------------- 내부 인덱스로 Unicode 값을 얻어 온다. --------------
    /* 초성과 중성으로 이루어진 글자의 Unicode를 얻어온다. */
    unsigned short getUnicodeWithCHO_JUNG(unsigned short p_cho_idx, unsigned short p_jung_idx);

    /* 초성 + 중성 + 종성으로 이루어진 글자의 Unicode를 얻어온다. */
    unsigned short getUnicodeWithCHO_JUNG_JONG(unsigned short p_cho_idx, unsigned short p_jung_idx, unsigned short p_jong_idx);

    /* 종성과 입력된 키가 결합한 이중 자음의 인덱스를 가져온다. */
    int getJONGIndexofDJONG_withJONGandSIPKEY(int p_first_jong_idx, int p_second_SIPKEY_idx);

    /* 초성과 입력된 키가 결합한 이중 자음의 인덱스를 가져온다. */
    int getJONGIndexofDJONG_withCHOandSIPKEY(int p_first_cho_idx, int p_second_SIPKEY_idx);

	// dalton additional code
	// {
	/* 종성과 입력된 3X4키의 Rotation Key들이 이중 자음으로 결합할 수 있는지를 확인한다. */
	int getRotationKeyCanBeDOUBLEJONG(int p_first_jong_idx, int p_second_SIPKEY_idx);
	// }

//------------------ Back Space를 처리하기 위한 Automata History Stack 관련 함수 ---------------
    /* initializeAutomataHistoryStack : Automata History Stack 을 초기화 한다. */
    void initAutomataHistoryStack();

    /* pushCurrentEnvToAutomataHistoryStack : 오토마타와 관련된 환경을 Automata History Stack 에 push 한다.*/
    void pushEnvToAutomataHistoryStack(int p_state, MAKECODE p_tmp_makecode);

    /* popFromAutomataHistoryStack : Automata 관련 전역변수 BS이전으로 복원, Stack pop */
    void popFromAutomataHistoryStack();

    /* initAutomataEnv : Automata의 환경을 초기화 한다. */
    void initAutomataEnv();

#ifdef __cplusplus
}
#endif

#endif //remove duplicate

