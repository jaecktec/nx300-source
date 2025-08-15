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

#ifndef __KAC_KEYDEFS_H_INDLUDED__
#define __KAC_KEYDEFS_H_INDLUDED__

#define KAC_KOREAN_KEY_INVALID -1	/* No such key defined in Korean */
#define KAC_KOREAN_KEY_NONE		0	/* Termination Key */

/* Jaeum Keys */
#define KAC_KOREAN_KEY_JAEUM_KIYEOG			1	/* ぁ */
#define KAC_KOREAN_KEY_JAEUM_SSANGKIYEOG	2	/* あ */
#define KAC_KOREAN_KEY_JAEUM_NIEUN			3	/* い */
#define KAC_KOREAN_KEY_JAEUM_DIKEUD			4	/* ぇ */
#define KAC_KOREAN_KEY_JAEUM_SSANGDIKEUD	5	/* え */
#define KAC_KOREAN_KEY_JAEUM_RIEUL			6	/* ぉ */
#define KAC_KOREAN_KEY_JAEUM_MIEUM			7	/* け */
#define KAC_KOREAN_KEY_JAEUM_PIEUB			8	/* げ */
#define KAC_KOREAN_KEY_JAEUM_SSANGPIEUB		9	/* こ */
#define KAC_KOREAN_KEY_JAEUM_SIOS			10	/* さ */
#define KAC_KOREAN_KEY_JAEUM_SSANGSIOS 		11	/* ざ */
#define KAC_KOREAN_KEY_JAEUM_IEUNG			12	/* し */
#define KAC_KOREAN_KEY_JAEUM_JIEUJ			13	/* じ */
#define KAC_KOREAN_KEY_JAEUM_SSANGJIEUJ 	14	/* す */
#define KAC_KOREAN_KEY_JAEUM_CIEUC			15	/* ず */
#define KAC_KOREAN_KEY_JAEUM_KHIEUQ 		16	/* せ */
#define KAC_KOREAN_KEY_JAEUM_TIEUT 			17	/* ぜ */
#define KAC_KOREAN_KEY_JAEUM_PHIEUF 		18	/* そ */
#define KAC_KOREAN_KEY_JAEUM_HIEUH			19	/* ぞ */

/* Moeum Keys */
#define KAC_KOREAN_KEY_MOEUM_ARAEA		 	20	/* . (探) */
#define KAC_KOREAN_KEY_MOEUM_EU				21	/* ぱ (走) */
#define KAC_KOREAN_KEY_MOEUM_YI				22	/* び (昔) */
#define KAC_KOREAN_KEY_MOEUM_A				23	/* た */
#define KAC_KOREAN_KEY_MOEUM_YA				24	/* ち */
#define KAC_KOREAN_KEY_MOEUM_EO				25	/* っ */
#define KAC_KOREAN_KEY_MOEUM_YEO			26	/* づ */
#define KAC_KOREAN_KEY_MOEUM_O				27	/* で */
#define KAC_KOREAN_KEY_MOEUM_YO				28	/* に */
#define KAC_KOREAN_KEY_MOEUM_U				29	/* ぬ */
#define KAC_KOREAN_KEY_MOEUM_YU				30	/* ば */
#define KAC_KOREAN_KEY_MOEUM_AE				31	/* だ */
#define KAC_KOREAN_KEY_MOEUM_E				32	/* つ */
#define KAC_KOREAN_KEY_MOEUM_YAE		 	33	/* ぢ */
#define KAC_KOREAN_KEY_MOEUM_YE				34	/* て */

/* 3x4 keys */
#define KAC_KOREAN_KEY_3X4_4 				35	/* ぁせ*/
#define KAC_KOREAN_KEY_3X4_5				36	/* いぉ*/
#define KAC_KOREAN_KEY_3X4_6			 	37	/* ぇぜ*/
#define KAC_KOREAN_KEY_3X4_7 				38	/* げそ*/
#define KAC_KOREAN_KEY_3X4_8 				39	/* さぞ*/
#define KAC_KOREAN_KEY_3X4_9 				40	/* じず*/
#define KAC_KOREAN_KEY_3X4_0				41	/* しけ*/

#define KAC_KOREAN_KEY_MAX 42


const char KAC_KOREAN_TO_KEYSEQ_SYMBOL_TABLE[KAC_KOREAN_KEY_MAX] = {
	' ', //KAC_KOREAN_KEY_NONE
	'1', //KAC_KOREAN_KEY_JAEUM_KIYEOG
	'2', //KAC_KOREAN_KEY_JAEUM_SSANGKIYEOG
	'3', //KAC_KOREAN_KEY_JAEUM_NIEUN
	'4', //KAC_KOREAN_KEY_JAEUM_DIKEUD
	'5', //KAC_KOREAN_KEY_JAEUM_SSANGDIKEUD
	'6', //KAC_KOREAN_KEY_JAEUM_RIEUL
	'7', //KAC_KOREAN_KEY_JAEUM_MIEUM
	'8', //KAC_KOREAN_KEY_JAEUM_PIEUB
	'9', //KAC_KOREAN_KEY_JAEUM_SSANGPIEUB
	'0', //KAC_KOREAN_KEY_JAEUM_SIOS
	'A', //KAC_KOREAN_KEY_JAEUM_SSANGSIOS
	'B', //KAC_KOREAN_KEY_JAEUM_IEUNG
	'C', //KAC_KOREAN_KEY_JAEUM_JIEUJ
	'D', //KAC_KOREAN_KEY_JAEUM_SSANGJIEUJ
	'E', //KAC_KOREAN_KEY_JAEUM_CIEUC
	'F', //KAC_KOREAN_KEY_JAEUM_KHIEUQ
	'G', //KAC_KOREAN_KEY_JAEUM_TIEUT
	'H', //KAC_KOREAN_KEY_JAEUM_PHIEUF
	'I', //KAC_KOREAN_KEY_JAEUM_HIEUH

	'J', //KAC_KOREAN_KEY_MOEUM_ARAEA
	'K', //KAC_KOREAN_KEY_MOEUM_EU
	'L', //KAC_KOREAN_KEY_MOEUM_YI
	'M', //KAC_KOREAN_KEY_MOEUM_A
	'N', //KAC_KOREAN_KEY_MOEUM_YA
	'O', //KAC_KOREAN_KEY_MOEUM_EO
	'P', //KAC_KOREAN_KEY_MOEUM_YEO
	'Q', //KAC_KOREAN_KEY_MOEUM_O
	'R', //KAC_KOREAN_KEY_MOEUM_YO
	'S', //KAC_KOREAN_KEY_MOEUM_U
	'T', //KAC_KOREAN_KEY_MOEUM_YU
	'U', //KAC_KOREAN_KEY_MOEUM_AE
	'V', //KAC_KOREAN_KEY_MOEUM_E
	'W', //KAC_KOREAN_KEY_MOEUM_YAE
	'X', //KAC_KOREAN_KEY_MOEUM_YE

	'Y', //KAC_KOREAN_KEY_3X4_4
	'Z', //KAC_KOREAN_KEY_3X4_5
	'a', //KAC_KOREAN_KEY_3X4_6
	'b', //KAC_KOREAN_KEY_3X4_7
	'c', //KAC_KOREAN_KEY_3X4_8
	'd', //KAC_KOREAN_KEY_3X4_9
	'e', //KAC_KOREAN_KEY_3X4_0
};

#endif
