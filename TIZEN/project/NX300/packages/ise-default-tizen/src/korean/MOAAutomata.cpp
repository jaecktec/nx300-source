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

#include "korean/include/moaconfig.h"
#include "korean/include/moaautomata.h"

int g_current_State=EMPTY_STATE;
MAKECODE g_makecode;
AUTOMATA_HISTORY_INFO g_AH_Stack[MAX_AUTOMATA_HISTORY_LENGTH]; // Automata History Stack
int g_AH_Stack_ptr=0;

int g_current_State_backup=EMPTY_STATE;
MAKECODE g_makecode_backup;
AUTOMATA_HISTORY_INFO g_AH_Stack_backup[MAX_AUTOMATA_HISTORY_LENGTH]; // Automata History Stack
int g_AH_Stack_ptr_backup=0;

#define true 1
#define false 0

// dalton additional code
// {
int process3X4RotationKey(int p_SIPKey)
{
    static int p_LastSIPKey = SIPKEY_ERROR;

    int loop;
    int p_ResultSIPKey = SIPKEY_ERROR;

    if (p_SIPKey >= SIPKEY_3X4_KEY_START && p_SIPKey <= SIPKEY_3X4_KEY_END) {
        int i3X4Index = p_SIPKey - SIPKEY_3X4_KEY_START;
        for (loop = 0;loop < SIPKEY_3X4_KEY_ROTATION_CANIDATE_NUM &&
                p_ResultSIPKey == SIPKEY_ERROR;loop++) {
            if (SIPKEY3X4RotationTable[i3X4Index][loop] == p_LastSIPKey) {
                loop++;
                if (loop >= SIPKEY_3X4_KEY_ROTATION_CANIDATE_NUM) {
                    loop = 0;
                }
                if (SIPKEY3X4RotationTable[i3X4Index][loop] == SIPKEY_ERROR) {
                    loop = 0;
                }

                p_ResultSIPKey = SIPKEY3X4RotationTable[i3X4Index][loop];
            }
        }

        if (p_ResultSIPKey == SIPKEY_ERROR) {
            p_ResultSIPKey = SIPKEY3X4RotationTable[i3X4Index][0];
        }
    } else {
        p_ResultSIPKey = p_SIPKey;
    }

    p_LastSIPKey = p_ResultSIPKey;

    return p_ResultSIPKey;
}
// }

/**
* 한글 조합을 처리하는 오토 마타이다.
* - 입력
*		p_isJAEUM : true 자음, false 모음
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
*		g_current_State : CURRENT_STATE를 입력으로 받아 ACTION 수행후 NEXT_STATE를 Setting 한다.
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
* return value : true : 오토마타가 적절하게 수행됨 (legal case), false : 오토마타가 적절하게 수행되지 못함 - 예외상황처리 (illegal case)
*/
int MOA_Automata(int p_isJAEUM, unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(g_current_STATE >= EMPTY_STATE && g_current_STATE <= NOCHO_NOJUNG_DOUBLEJONG_ERROR_STATE);	//정의된 스테이트 값들을 가져야 한다.
    ASSERT((p_isJAEUM == true && (p_SIPKey >= 0 || p_SIPKey < SIPKEY_TABLE_SIZE) ||					//자음일 경우 자음 테이블 인덱스 안에 있어야 한다.
            (p_isJAEUM == false && (p_SIPKey >= 0 || p_SIPKey < 3));									//모음일 경우 천(0) 지(1) 인(2) 만을 사용한다.
#endif // DEBUG_MOAIM

    // dalton additional code
    // {
    static int p_LastSIPKey = SIPKEY_ERROR;
    bool b3X4KeyRotated = false;
    if (p_isJAEUM) {
    int p_RotatedSIPKey = process3X4RotationKey(p_SIPKey);
        if (p_RotatedSIPKey != p_SIPKey) {
            if (p_SIPKey == p_LastSIPKey) {
                b3X4KeyRotated = true;
                if (g_current_State != EMPTY_STATE) {
                    popFromAutomataHistoryStack();
                }
            }
            p_LastSIPKey = p_SIPKey;
            p_SIPKey = p_RotatedSIPKey;
        } else {
            p_LastSIPKey = p_SIPKey;
        }
    } else {
        process3X4RotationKey(SIPKEY_ERROR);
        p_LastSIPKey = SIPKEY_ERROR;
    }
    // }

    if(p_SIPKey == (unsigned short)SIPKEY_ERROR) {
        return ACTION_ERROR_KEY(p_SIPKey, p_madecode);
    }
    if(p_SIPKey == (unsigned short)SIPKEY_BACKSPACE) {
        return ACTION_BACKSPACE_KEY(p_SIPKey, p_madecode);
    }

    /* Automata History Stack */
    if (g_current_State != EMPTY_STATE)
    pushEnvToAutomataHistoryStack(g_current_State, g_makecode);	//현재 오토마타 환경을 Stack에 저장하고 Next State로 이동한다.

    switch (g_current_State) {

    case EMPTY_STATE :													//current_State 가 EMPTY_STATE 일 경우
        if (p_isJAEUM == true) {											//입력문자가 자음이면
                g_current_State = CHO_STATE;								//NEXT_STATE로 CHO_STATE를 Setting
                ACTION_EMPTY_2_CHO(p_SIPKey, p_madecode);					//EMPTY_STATE에서 CHO_STATE로 가는 ACTION 수행
                return true;
            } else {														//입력문자가 모음이면
                g_current_State = NOCHO_JUNG_ERROR_STATE;
                ACTION_ERROR_EMPTY_2_NOCHO_JUNG(p_SIPKey, p_madecode);		//ERROR 처리
                return true;
            }
            break;

        case CHO_STATE :													//current_State 가 CHO_STATE 일 경우
            if (p_isJAEUM == true) {											//입력문자가 자음이면
                int djong_idx = getJONGIndexofDJONG_withCHOandSIPKEY(g_makecode.cho_idx, p_SIPKey);	//조합된 종성의 인덱스를 가져온다.
                if (djong_idx == COMBINATION_FAIL) {													//종성조합불가자음이면
                    g_current_State = CHO_STATE;													//NEXT_STATE로 CHO_STATE Setting
                    ACTION_ERROR_CHO_2_CHO(p_SIPKey, p_madecode);									//ERROR 처리
                    return true;
                } else {																//종성조합가능자음
                    g_current_State = NOCHO_NOJUNG_DOUBLEJONG_ERROR_STATE;				//NEXT_STATE로 NOCHO_NOJUNG_DOUBLEJONG_ERROR_STATE Setting
                    ACTION_ERROR_CHO_2_NOCHO_NOJUNG_DOUBLEJONG(djong_idx, p_madecode);	//ERROR 처리
                    return true;
                }

            } else {																//입력문자가 모음이면
                g_current_State = CHO_JUNG_STATE;									//NEXT_STATE로 CHO_JUNG_STATE Setting
                ACTION_CHO_2_CHO_JUNG(p_SIPKey, p_madecode);						//CHO_STATE에서 CHO_JUNG_STATE로 가는 ACTION 수행
                return true;
            }
            break;

        case CHO_JUNG_STATE :														//current_State 가 CHO_JUNG_STATE 일 경우
            if (p_isJAEUM == true) {													//입력문자가 자음이면
                if (g_makecode.jung_idx < 2) {										//조합중인 모음이 '.', '..'이면
                    g_current_State = CHO_STATE;
                    ACTION_ERROR_CHO_JUNG_2_CHO(p_SIPKey, p_madecode);				//ERROR 처리
                    return true;
                } else if (CANTJONGTable[p_SIPKey] == false) {						//종성불가자음 자음이면
                    // dalton additional code
                    // {
                    if (b3X4KeyRotated) {
                        g_current_State = CHO_JUNG_CHO_STATE;									//NEXT_STATE로 CHO_STATE Setting
                        ACTION_CHO_JUNG_2_CHO_JUNG_CHO(p_SIPKey, p_madecode);					//CHO_JUNG_STATE에서 CHO_STATE로 가는 ACTION 수행
                    } else {
                    // }
                        g_current_State = CHO_STATE;									//NEXT_STATE로 CHO_STATE Setting
                        ACTION_CHO_JUNG_2_CHO(p_SIPKey, p_madecode);					//CHO_JUNG_STATE에서 CHO_STATE로 가는 ACTION 수행
                    // dalton additional code
                    // {
                    }
                    // }
                    return true;
                } else {															//종성불가 자음이 아니면
                    g_current_State = CHO_JUNG_SINGLEJONG_STATE;					//NEXT_STATE로 CHO_JUNG_SINGLEJONG Setting
                    ACTION_CHO_JUNG_2_CHO_JUNG_SINGLEJONG(p_SIPKey, p_madecode);	//CHO_JUNG_STATE에서 CHO_JUNG_SINGLEJONG로 가는 ACTION 수행
                    return true;
                }

            } else {														//입력문자가 모음이면
                int idx = MOEUMAutomata[g_makecode.jung_idx][p_SIPKey];		//모음 오토마타를 이용해 조합된 모음의 중성 Index를 얻는다.
                if (idx == COMBINATION_FAIL) { //중성조합불가모음
                    /* 모음 조합이 안되는 경우 입력을 받지 않도록 변경.*/
                    /* 단 'ㅓ','ㅗ'후에 '.'이 들어온 경우에는 예외처리를 해준다. */
                    // dalton changed code
                    if (g_makecode.jung_idx == U_MOEUM_AUTOMATA_INDEX && p_SIPKey == SIPKEY_IDX0) { /* ㅓ */
                        g_current_State = CHO_JUNG_STATE;								//NEXT_STATE로 CHO_JUNG_STATE Setting
                        ACTION_CHO_JUNG_2_CHO_JUNG(p_SIPKey, YEO_MOEUM_AUTOMATA_INDEX, p_madecode);			//CHO_JUNG_STATE에서 CHO_JUNG_STATE로 가는 ACTION 수행
                        return true;
                    // dalton changed code
                    } else if (g_makecode.jung_idx == O_MOEUM_AUTOMATA_INDEX && p_SIPKey == SIPKEY_IDX0) { /* ㅗ */
                        g_current_State = CHO_JUNG_STATE;								//NEXT_STATE로 CHO_JUNG_STATE Setting
                        ACTION_CHO_JUNG_2_CHO_JUNG(p_SIPKey, YO_MOEUM_AUTOMATA_INDEX, p_madecode);			//CHO_JUNG_STATE에서 CHO_JUNG_STATE로 가는 ACTION 수행
                        return true;
                    } else {
                        //popFromAutomataHistoryStack();
                        g_current_State = NOCHO_JUNG_ERROR_STATE;
                        ACTION_ERROR_CHO_JUNG_2_NOCHO_JUNG(p_SIPKey, p_madecode);		//ERROR 처리
                        return false;
                    }

                } else { //중성조합가능모음
                    g_current_State = CHO_JUNG_STATE;								//NEXT_STATE로 CHO_JUNG_STATE Setting
                    ACTION_CHO_JUNG_2_CHO_JUNG(p_SIPKey, idx, p_madecode);			//CHO_JUNG_STATE에서 CHO_JUNG_STATE로 가는 ACTION 수행
                    return true;
                }
            }
            break;

            // dalton additional code
            // {

        case CHO_JUNG_CHO_STATE :														//current_State 가 CHO_JUNG_CHO_STATE 일 경우
            if (p_isJAEUM == true) {											//입력문자가 자음이면
                g_current_State = CHO_STATE;									//NEXT_STATE로 CHO_STATE Setting
                ACTION_CHO_JUNG_CHO_2_CHO(p_SIPKey, p_madecode);
            } else {																//입력문자가 모음이면
                g_current_State = CHO_JUNG_STATE;									//NEXT_STATE로 CHO_JUNG_STATE Setting
                ACTION_CHO_JUNG_CHO_2_CHO_JUNG(p_SIPKey, p_madecode);						//CHO_STATE에서 CHO_JUNG_STATE로 가는 ACTION 수행
                return true;
            }
            break;
        case CHO_JUNG_SINGLEJONG_CHO_STATE :														//current_State 가 CHO_JUNG_CHO_STATE 일 경우
            if (p_isJAEUM == true) {											//입력문자가 자음이면
                g_current_State = CHO_STATE;									//NEXT_STATE로 CHO_STATE Setting
                ACTION_CHO_JUNG_SINGLEJONG_CHO_2_CHO(p_SIPKey, p_madecode);
            } else {																//입력문자가 모음이면
                g_current_State = CHO_JUNG_STATE;									//NEXT_STATE로 CHO_JUNG_STATE Setting
                ACTION_CHO_JUNG_SINGLEJONG_CHO_2_CHO_JUNG(p_SIPKey, p_madecode);						//CHO_STATE에서 CHO_JUNG_STATE로 가는 ACTION 수행
                return true;
            }
            break;
            // }


        case CHO_JUNG_SINGLEJONG_STATE :											//current_State 가 CHO_JUNG_SINGLEJONG_STATE 일 경우
            if (p_isJAEUM == true) {													//입력문자가 자음이면
                int djong_idx = getJONGIndexofDJONG_withJONGandSIPKEY(g_makecode.jong_idx, p_SIPKey);		//조합된 종성의 인덱스를 가져온다.
                if (djong_idx == COMBINATION_FAIL) {								//종성조합불가자음이면
                    // dalton additional code
                    // {
                    if (getRotationKeyCanBeDOUBLEJONG(g_makecode.jong_idx, p_LastSIPKey)) {
                        g_current_State = CHO_JUNG_SINGLEJONG_CHO_STATE;								//NEXT_STATE로 CHO_STATE Setting
                        ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG_SINGLEJONG_CHO(p_SIPKey, p_madecode);		//CHO_JUNG_SINGLEJONG_STATE 에서 CHO_STATE로 가는 ACTION 수행
                        return true;
                    }
                    // }
                    g_current_State = CHO_STATE;								//NEXT_STATE로 CHO_STATE Setting
                    ACTION_CHO_JUNG_SINGLEJONG_2_CHO(p_SIPKey, p_madecode);		//CHO_JUNG_SINGLEJONG_STATE 에서 CHO_STATE로 가는 ACTION 수행
                    return true;
                } else {																	//종성조합가능자음
                    g_current_State = CHO_JUNG_DOUBLEJONG_STATE;							//NEXT_STATE로 CHO_JUNG_DOUBLEJONG Setting
                    ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG_DOUBLEJONG(djong_idx, p_madecode); //CHO_JUNG_SINGLEJONG_STATE 에서 CHO_JUNG_DOUBLEJONG로 가는 ACTION 수행
                    return true;
                }
            } else {																//입력문자가 모음이면
                g_current_State = CHO_JUNG_STATE;								//NEXT_STATE로 CHO_JUNG_STATE Setting
                ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG(p_SIPKey, p_madecode);	//CHO_JUNG_SINGLEJONG에서 CHO_JUNG_STATE로 가는 ACTION 수행
                return true;
            }
            break;

        case CHO_JUNG_DOUBLEJONG_STATE :											//current_State 가 CHO_JUNG_SINGLEJONG_STATE 일 경우
            if (p_isJAEUM == true) {													//입력문자가 자음이면
                g_current_State = CHO_STATE;									//NEXT_STATE로 CHO_STATE Setting
                ACTION_CHO_JUNG_DOUBLEJONG_2_CHO(p_SIPKey, p_madecode);			//CHO_JUNG_DOUBLEJONG_STATE 에서 CHO_STATE로 가는 ACTION 수행
                return true;
            } else {																//입력문자가 모음이면
                g_current_State = CHO_JUNG_STATE;								//NEXT_STATE로 CHO_JUNG_STATE Setting
                ACTION_CHO_JUNG_DOUBLEJONG_2_CHO_JUNG(p_SIPKey, p_madecode);	//CHO_JUNG_DOUBLEJONG에서 CHO_JUNG_STATE로 가는 ACTION 수행
                return true;
            }
            break;


        case NOCHO_JUNG_ERROR_STATE :
            if (p_isJAEUM == true) {											//입력문자가 자음이면
                g_current_State = CHO_STATE;								//NEXT_STATE로 CHO_STATE Setting
                ACTION_ERROR_NOCHO_JUNG_2_CHO(p_SIPKey, p_madecode);		//ERROR 처리
                return true;
            } else {														//입력문자가 모음이면
                int idx = MOEUMAutomata[g_makecode.jung_idx][p_SIPKey];		//모음 오토마타를 이용해 조합된 모음의 중성 Index를 얻는다.
                if (idx == COMBINATION_FAIL) { //중성조합불가모음
                    g_current_State = NOCHO_JUNG_ERROR_STATE;
                    ACTION_ERROR_NOCHO_JUNG_2_NOCHO_JUNG_COMBINATION_NO(p_SIPKey, p_madecode);		//ERROR 처리
                    return true;
                } else { //중성조합가능모음
                    g_current_State = NOCHO_JUNG_ERROR_STATE;
                    ACTION_ERROR_NOCHO_JUNG_2_NOCHO_JUNG_COMBINATION_OK(p_SIPKey, idx, p_madecode);		//ERROR 처리
                    return true;
                }
            }
            break;


        case NOCHO_NOJUNG_DOUBLEJONG_ERROR_STATE :
            if (p_isJAEUM == true) {															//입력문자가 자음이면
                g_current_State = CHO_STATE;											//NEXT_STATE로 CHO_STATE Setting
                ACTION_ERROR_NOCHO_NOJUNG_DOUBLEJONG_2_CHO(p_SIPKey, p_madecode);		//ERROR 처리
                return true;
            } else {																		//입력문자가 모음이면
                g_current_State = CHO_JUNG_STATE;										//NEXT_STATE로 CHO_JUNG_STATE Setting
                ACTION_ERROR_NOCHO_NOJUNG_DOUBLEJONG_2_CHO_JUNG(p_SIPKey, p_madecode);  //ERROR 처리
                return true;
            }
            break;

        default :
            break;
        }


#ifdef DEBUG_MOAIM
    /* Post Condition */
#endif // DEBUG_MOAIM

    return false;
}

#include <memory.h>
void Backup_Automata()
{
    g_current_State_backup = g_current_State;
    g_makecode_backup = g_makecode;
    memcpy(g_AH_Stack_backup, g_AH_Stack, sizeof(g_AH_Stack_backup));
    g_AH_Stack_ptr_backup = g_AH_Stack_ptr;
}
void Restore_Automata()
{
    g_current_State = g_current_State_backup;
    g_makecode = g_makecode_backup;
    memcpy(g_AH_Stack, g_AH_Stack_backup, sizeof(g_AH_Stack));
    g_AH_Stack_ptr = g_AH_Stack_ptr_backup;
}

/**
* ACTION_EMPTY_2_CHO : EMPTY_STATE에서 CHO_STATE로 갈때 처리
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_EMPTY_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = IN_COMPOSITION;					//조합중이어서 조합완료된 코드가 없음을 표시

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = p_SIPKey;						//입력문자를 초성으로 사용
    g_makecode.jung_idx = EMPTY_CODE;					//중성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;								//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];	//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}


/**
* ACTION_CHO_2_CHO_JUNG : CHO_STATE에서 CHO_JUNG_STATE로 갈때 처리
* - 입력
*		p_SIPKey : 모음 - 천 0, 지 1, 인 2
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_2_CHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode)
{

#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < 3);     //천지인만 허용
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = IN_COMPOSITION;					//조합중이어서 조합완료된 코드가 없음을 표시

    /* 조합중인 문자만들기 */
    g_makecode.jung_idx = MOEUMAutomata[MOEUM_EMPTY][p_SIPKey];										//입력문자를 중성으로 사용
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    if (p_SIPKey == CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 인 경우 처리
        g_makecode.size = 2;																		//조합중인 코드 사이즈 2
        g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];								//조합중인 글자의 유니코드
        g_makecode.ucode[1] = JUNGUnicodeTable[p_SIPKey];											//조합중인 글자의 유니코드
    } else {
        g_makecode.size = 1;																		//조합중인 코드 사이즈 1
        g_makecode.ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);		//조합중인 글자의 유니코드
    }

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}


/**
* ACTION_CHO_JUNG_2_CHO_JUNG : CHO_JUNG_STATE에서 CHO_JUNG_STATE로 갈때 처리 - 모음이 계속 조합될 때
* - 입력
*		p_jung_idx : 중성테이블에서의 인덱스
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_2_CHO_JUNG(unsigned short p_SIPKey, unsigned short p_jung_idx, MADECODE *p_madecode)
{

#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_jung_idx >= 0 && p_jung_idx < JUNG_TABLE_SIZE);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM
    unsigned short prev_jung_idx;

    /* 조합완료 문자만들기 */
    p_madecode->size = IN_COMPOSITION;					//조합중이어서 조합완료된 코드가 없음을 표시

    /* 조합중인 문자만들기 */
    prev_jung_idx = g_makecode.jung_idx;				//이전키의 중성 인덱스를 저장
    g_makecode.jung_idx = p_jung_idx;																//중성인덱스
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    if (p_jung_idx == CHUN_MOEUM_AUTOMATA_INDEX || p_jung_idx == CHUN_CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 이거나 ".." 인 경우 처리
        g_makecode.size = 2;																		//조합중인 코드 사이즈 2
        g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];								//조합중인 글자의 유니코드
        g_makecode.ucode[1] = JUNGUnicodeTable[p_jung_idx];											//조합중인 글자의 유니코드
    } else {
        g_makecode.size = 1;																		//조합중인 코드 사이즈 1
        g_makecode.ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);		//조합중인 글자의 유니코드
    }

    /* Automata History Stack */
    /* ".." -> ".", "ㅑ"->"ㅏ', "ㅠ"->"ㅜ" 로 토글되는 경우에는 이전 상태를 Stack에서 제거 한다.
    * "..", "ㅑ", "ㅠ" 를 " ", "ㅣ", "ㅡ" 상태로 만들어 주며 Next SIP 입력으로 현재 Env 저장시 "."이 Stack에 push되어 ".", "ㅏ", "ㅜ"로 복원
    */
    if (	( prev_jung_idx == CHUN_CHUN_MOEUM_AUTOMATA_INDEX || prev_jung_idx == I_MOEUM_AUTOMATA_INDEX || prev_jung_idx == B_MOEUM_AUTOMATA_INDEX ) &&
    (p_SIPKey == SIPKEY_IDX0) ) {
        popFromAutomataHistoryStack();
        popFromAutomataHistoryStack();
    }


#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}

/**
* ACTION_CHO_JUNG_2_CHO : CHO_JUNG_STATE에서 CHO_STATE로 갈때 처리 - 종성불가자음 이 올 때
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode)
{

#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < CHO_TABLE_SIZE);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = 1;																			//조합 완료 글자의 코드 사이즈 1
    p_madecode->ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);			//조합 완료 글자의 유니코드
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = p_SIPKey;																	//입력문자를 초성으로 사용
    g_makecode.jung_idx = EMPTY_CODE;					//중성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																			//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];					//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}

/**
* ACTION_CHO_JUNG_2_CHO_JUNG_SINGLEJONG : CHO_JUNG_STATE에서 CHO_JUNG_SINGLEJONG_STATE로 갈때 처리 - 종성으로 단일자음 사용
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_2_CHO_JUNG_SINGLEJONG(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < CHO_TABLE_SIZE);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = IN_COMPOSITION;					//조합중이어서 조합완료된 코드가 없음을 표시

    /* 조합중인 문자만들기 */
    g_makecode.jong_idx = SIPKEY2JONGTable[p_SIPKey];												//입력문자를 종성으로 사용
    g_makecode.size = 1;																			//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = getUnicodeWithCHO_JUNG_JONG(g_makecode.cho_idx, g_makecode.jung_idx, g_makecode.jong_idx);		//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
    ASSERT(g_makecode.jong_idx >= 0 && g_makecode.jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}

// dalton additional code
// {

bool ACTION_ERROR_KEY(unsigned short p_SIPKey, MADECODE *p_madecode)
{
    bool ret = false;
    if(g_current_State != EMPTY_STATE) {
        ret = true;
    }
    p_madecode->size = g_makecode.size;
    p_madecode->ucode[0] = g_makecode.ucode[0];
    p_madecode->ucode[1] = g_makecode.ucode[1];

    initAutomataEnv();

    return ret;
}

bool ACTION_BACKSPACE_KEY(unsigned short p_SIPKey, MADECODE *p_madecode)
{
    switch(g_current_State) {
        case EMPTY_STATE:
            {
                return false;
            }
        break;
        case CHO_STATE:
        case CHO_JUNG_SINGLEJONG_STATE:
        case CHO_JUNG_DOUBLEJONG_STATE:
        case NOCHO_NOJUNG_DOUBLEJONG_ERROR_STATE:
        case CHO_JUNG_CHO_STATE:
        case CHO_JUNG_SINGLEJONG_CHO_STATE:
            {
                int oldState = g_current_State;
                do
                {
                    popFromAutomataHistoryStack();
                } while (g_current_State == oldState && g_current_State != EMPTY_STATE);
            }
            break;
        case CHO_JUNG_STATE:
        case NOCHO_JUNG_ERROR_STATE:
            {
                if(BS_MOEUMInfo_Automata[g_makecode.jung_idx] != EMPTY_CODE) {
                    g_makecode.jung_idx = BS_MOEUMInfo_Automata[g_makecode.jung_idx];
                    g_makecode.size = 1;																		//조합중인 코드 사이즈 1
                    if(g_current_State == CHO_JUNG_STATE) {
                        g_makecode.ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);		//조합중인 글자의 유니코드
                    } else { /* NOCHO_JUNG_ERROR_STATE */
                        g_makecode.ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx] + COMPENSATE_VALUE_FOR_JUNGUCODE;	//조합중인 글자의 유니코드
                    }
                } else {
                    int oldState = g_current_State;
                    do
                    {
                        popFromAutomataHistoryStack();
                    } while (g_current_State == oldState && g_current_State != EMPTY_STATE);
                }
            }
            break;
    }

    return true;
}

/**
* ACTION_CHO_JUNG_2_CHO_JUNG_CHO : CHO_JUNG_STATE에서 CHO_JUNG_CHO_STATE로 갈때 처리 - 초성 입력이지만 조합 완료시키지 않음
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_2_CHO_JUNG_CHO(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < CHO_TABLE_SIZE);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = IN_COMPOSITION;					//조합중이어서 조합완료된 코드가 없음을 표시

    /* 조합중인 문자만들기 */
    g_makecode.next_cho_idx = p_SIPKey;												//입력문자를 종성으로 사용
    g_makecode.size = 2;																			//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);		//조합중인 글자의 유니코드
    g_makecode.ucode[1] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.next_cho_idx]];		//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
    ASSERT(g_makecode.jong_idx >= 0 && g_makecode.jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}

/**
* ACTION_CHO_JUNG_CHO_2_CHO : CHO_JUNG_CHO_STATE에서 CHO_STATE로 갈때 처리 - 조합 완료후 새로운 조합 시작
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_CHO_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode)
{

#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < CHO_TABLE_SIZE);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = 2;																			//조합 완료 글자의 코드 사이즈 1
    p_madecode->ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);			//조합 완료 글자의 유니코드
    p_madecode->ucode[1] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.next_cho_idx]];					//조합중인 글자의 유니코드
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = p_SIPKey;																	//입력문자를 초성으로 사용
    g_makecode.jung_idx = EMPTY_CODE;					//중성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																			//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];					//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM

}

/**
* ACTION_CHO_JUNG_CHO_2_CHO_JUNG : CHO_JUNG_CHO_STATE에서 CHO_JUNG_STATE로 갈때 처리 - 조합 완료후 새로운 조합 시작
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_CHO_2_CHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode)
{

#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < CHO_TABLE_SIZE);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = 1;																			//조합 완료 글자의 코드 사이즈 1
    p_madecode->ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);			//조합 완료 글자의 유니코드
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = g_makecode.next_cho_idx;																	//입력문자를 초성으로 사용
    g_makecode.jung_idx = MOEUMAutomata[MOEUM_EMPTY][p_SIPKey];											//입력문자를 중성으로 사용					//중성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    if (g_makecode.jung_idx == CHUN_MOEUM_AUTOMATA_INDEX || g_makecode.jung_idx == CHUN_CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 이거나 ".." 인 경우 처리
        g_makecode.size = 2;																		//조합중인 코드 사이즈 2
        g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];								//조합중인 글자의 유니코드
        g_makecode.ucode[1] = JUNGUnicodeTable[p_SIPKey];											//조합중인 글자의 유니코드
    } else {
        g_makecode.size = 1;																		//조합중인 코드 사이즈 1
        g_makecode.ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);		//조합중인 글자의 유니코드
    }

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM

}


/**
* ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG_SINGLEJONG_CHO : CHO_JUNG_SINGLEJONG_STATE에서 CHO_JUNG_SINGLEJONG_CHO_STATE로 갈때 처리 - 초성 입력이지만 조합 완료시키지 않음
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG_SINGLEJONG_CHO(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < CHO_TABLE_SIZE);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = IN_COMPOSITION;					//조합중이어서 조합완료된 코드가 없음을 표시

    /* 조합중인 문자만들기 */
    g_makecode.next_cho_idx = p_SIPKey;												//입력문자를 종성으로 사용
    g_makecode.size = 2;																			//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = getUnicodeWithCHO_JUNG_JONG(g_makecode.cho_idx, g_makecode.jung_idx, g_makecode.jong_idx);		//조합중인 글자의 유니코드
    g_makecode.ucode[1] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.next_cho_idx]];		//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
    ASSERT(g_makecode.jong_idx >= 0 && g_makecode.jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}


/**
* ACTION_CHO_JUNG_SINGLEJONG_CHO_2_CHO : CHO_JUNG_SINGLEJONG_CHO_STATE에서 CHO_STATE로 갈때 처리 - 조합 완료후 새로운 조합 시작
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_SINGLEJONG_CHO_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode)
{

#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < CHO_TABLE_SIZE);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = 2;																			//조합 완료 글자의 코드 사이즈 1
    p_madecode->ucode[0] = getUnicodeWithCHO_JUNG_JONG(g_makecode.cho_idx, g_makecode.jung_idx, g_makecode.jong_idx);			//조합 완료 글자의 유니코드
    p_madecode->ucode[1] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.next_cho_idx]];					//조합중인 글자의 유니코드
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = p_SIPKey;																	//입력문자를 초성으로 사용
    g_makecode.jung_idx = EMPTY_CODE;					//중성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																			//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];					//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM

}

/**
* ACTION_CHO_JUNG_SINGLEJONG_CHO_2_CHO_JUNG : CHO_JUNG_SINGLEJONG_CHO_STATE에서 CHO_JUNG_STATE로 갈때 처리 - 조합 완료후 새로운 조합 시작
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_SINGLEJONG_CHO_2_CHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode)
{

#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < CHO_TABLE_SIZE);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = 1;																			//조합 완료 글자의 코드 사이즈 1
    p_madecode->ucode[0] = getUnicodeWithCHO_JUNG_JONG(g_makecode.cho_idx, g_makecode.jung_idx, g_makecode.jong_idx);			//조합 완료 글자의 유니코드
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = g_makecode.next_cho_idx;																	//입력문자를 초성으로 사용
    g_makecode.jung_idx = MOEUMAutomata[MOEUM_EMPTY][p_SIPKey];											//입력문자를 중성으로 사용					//중성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    if (g_makecode.jung_idx == CHUN_MOEUM_AUTOMATA_INDEX || g_makecode.jung_idx == CHUN_CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 이거나 ".." 인 경우 처리
        g_makecode.size = 2;																		//조합중인 코드 사이즈 2
        g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];								//조합중인 글자의 유니코드
        g_makecode.ucode[1] = JUNGUnicodeTable[p_SIPKey];											//조합중인 글자의 유니코드
    } else {
        g_makecode.size = 1;																		//조합중인 코드 사이즈 1
        g_makecode.ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);		//조합중인 글자의 유니코드
    }

    /* 완료글자의 종성문자를 조합중인 문자의 초성으로 Automata History Stack에 Push 한다. */
    int TMPstate = CHO_STATE;
    MAKECODE TMPcode;
    TMPcode.cho_idx = g_makecode.cho_idx;
    TMPcode.size = 1;
    TMPcode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];
    pushEnvToAutomataHistoryStack(TMPstate, TMPcode);	//초성의 오토마타 환경을 저장

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM
}

// }

/**
* ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG : CHO_JUNG_SINGLEJONG_STATE에서 CHO_JUNG_STATE로 갈때 처리 - 종성이 나온 상태에서 모음이 나올 때
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode)
{

#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < 3);   //천지인
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
    ASSERT(g_makecode.jong_idx >= 0 && g_makecode.jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = 1;																	//조합 완료 글자의 코드 사이즈 1
    p_madecode->ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);	//조합 완료 글자의 유니코드
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = JONG2CHOTable[g_makecode.jong_idx];											//조합중인 글자의 종성을 초성으로 사용
    g_makecode.jung_idx = MOEUMAutomata[MOEUM_EMPTY][p_SIPKey];											//입력문자를 중성으로 사용
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    if (p_SIPKey == CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 인 경우 처리
        g_makecode.size = 2;																			//조합중인 코드 사이즈 2
        g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];									//조합중인 글자의 유니코드
        g_makecode.ucode[1] = JUNGUnicodeTable[p_SIPKey];												//조합중인 글자의 유니코드
    } else {
        g_makecode.size = 1;																			//조합중인 코드 사이즈 1
        g_makecode.ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);			//조합중인 글자의 유니코드
    }


    /* Automata History Stack */
    /* 완료글자의 종성문자를 조합중인 문자의 초성으로 Automata History Stack에 Push 한다. */
    int TMPstate = CHO_STATE;
    MAKECODE TMPcode;
    TMPcode.cho_idx = g_makecode.cho_idx;
    TMPcode.size = 1;
    TMPcode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];
    pushEnvToAutomataHistoryStack(TMPstate, TMPcode);	//초성의 오토마타 환경을 저장

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}

/**
* ACTION_CHO_JUNG_SINGLEJONG_2_CHO : CHO_JUNG_SINGLEJONG_STATE에서 CHO_STATE로 갈때 처리 - 종성조합불가자음이 나올때
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_SINGLEJONG_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode)
{


#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < CHO_TABLE_SIZE);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
    ASSERT(g_makecode.jong_idx >= 0 && g_makecode.jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = 1;
    p_madecode->ucode[0] = getUnicodeWithCHO_JUNG_JONG(g_makecode.cho_idx, g_makecode.jung_idx, g_makecode.jong_idx);	//조합완료된 글자의 유니코드
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = p_SIPKey;																	//입력문자를 초성으로 사용
    g_makecode.jung_idx = EMPTY_CODE;					//중성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																			//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];					//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}

/**
* ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG_DOUBLEJONG : CHO_JUNG_SINGLEJONG_STATE에서 CHO_JUNG_DOUBLEJONG_STATE로 갈때 처리 - 종성조합가능자음이 나올때
* - 입력
*		p_djong_idx : 조합된 이중자음의 index
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/
void ACTION_CHO_JUNG_SINGLEJONG_2_CHO_JUNG_DOUBLEJONG(unsigned short p_djong_idx, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_johapjaeum_idx >= SINGLE_JONG_SIZE && p_johapjaeum_idx < JONG_TABLE_SIZE);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
    ASSERT(g_makecode.jong_idx >= 0 && g_makecode.jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = IN_COMPOSITION;					//조합중이어서 조합완료된 코드가 없음을 표시

    /* 조합중인 문자만들기 */
    g_makecode.jong_idx = p_djong_idx;																					//조합된 이중자음을 종성으로 사용
    g_makecode.size = 1;																								//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = getUnicodeWithCHO_JUNG_JONG(g_makecode.cho_idx, g_makecode.jung_idx, g_makecode.jong_idx);	//조합중인 글자의 유니코드


#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
    ASSERT(g_makecode.jong_idx >= SINGLE_JONG_SIZE && g_makecode.jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM
    return;
}

/**
* ACTION_CHO_JUNG_DOUBLEJONG_2_CHO_JUNG : CHO_JUNG_DOUBLEJONG_STATE에서 CHO_JUNG_STATE로 갈때 처리 - 조합종성이 나온상태에서 모음이 나올때
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_DOUBLEJONG_2_CHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < 3);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
    ASSERT(g_makecode.jong_idx >= SINGLE_JONG_SIZE && g_makecode.jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    int tmp_jong_idx = DJONGIndexTable[g_makecode.jong_idx][0];					//이중자음의 제1자음 종성 인덱스를 가져온다.
    p_madecode->ucode[0] = getUnicodeWithCHO_JUNG_JONG(g_makecode.cho_idx, g_makecode.jung_idx, tmp_jong_idx);	//조합완료된 글자의 유니코드
    p_madecode->size = 1;
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = DJONGIndexTable[g_makecode.jong_idx][1];										//조합중인 글자 종성 이중자음의 제2자음을 초성으로 사용
    g_makecode.jung_idx = MOEUMAutomata[MOEUM_EMPTY][p_SIPKey];											//입력문자를 중성으로 사용
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    if (p_SIPKey == CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 인 경우 처리
        g_makecode.size = 2;																			//조합중인 코드 사이즈 2
        g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];									//조합중인 글자의 유니코드
        g_makecode.ucode[1] = JUNGUnicodeTable[p_SIPKey];												//조합중인 글자의 유니코드
    } else {
        g_makecode.size = 1;																			//조합중인 코드 사이즈 1
        g_makecode.ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);			//조합중인 글자의 유니코드
    }


    /* Automata History Stack */

    /* 완료글자의 종성문자를 조합중인 문자의 초성으로 Automata History Stack에 Push 한다. */
    int TMPstate = CHO_STATE;
    MAKECODE TMPcode;
    TMPcode.cho_idx = g_makecode.cho_idx;
    TMPcode.size = 1;
    TMPcode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];
    pushEnvToAutomataHistoryStack(TMPstate, TMPcode);	//초성의 오토마타 환경을 저장

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}

/**
* ACTION_CHO_JUNG_DOUBLEJONG_2_CHO : CHO_JUNG_DOUBLEJONG_STATE에서 CHO_STATE로 갈때 처리 - 조합종성이 나온상태에서 자음이 나올때
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_CHO_JUNG_DOUBLEJONG_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < 3);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
    ASSERT(g_makecode.jong_idx >= SINGLE_JONG_SIZE && g_makecode.jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->ucode[0] = getUnicodeWithCHO_JUNG_JONG(g_makecode.cho_idx, g_makecode.jung_idx, g_makecode.jong_idx);	//조합완료된 글자의 유니코드
    p_madecode->size = 1;
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = p_SIPKey;																	//입력문자를 초성으로 사용
    g_makecode.jung_idx = EMPTY_CODE;					//중성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																			//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];					//조합중인 글자의 유니코드


#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM


    return;
}


/**
*  초성과 중성으로 이루어진 글자의 Unicode를 얻어온다.
*  !!!! 중성이 '.' 이 올수 있다. madecode 도 크기를 갖도록 수정해야 한다.
*/
unsigned short getUnicodeWithCHO_JUNG(unsigned short p_cho_idx, unsigned short p_jung_idx)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_cho_idx >= 0 && p_cho_idx < CHO_TABLE_SIZE);
    ASSERT(p_jung_idx >= 0 && p_jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return (((p_cho_idx * 21) + p_jung_idx - 2) * 28) + 0xAC00;

}

/**
*  초성 + 중성 + 종성으로 이루어진 글자의 Unicode를 얻어온다.
*/
unsigned short getUnicodeWithCHO_JUNG_JONG(unsigned short p_cho_idx, unsigned short p_jung_idx, unsigned short p_jong_idx)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_cho_idx >= 0 && p_cho_idx < CHO_TABLE_SIZE);
    ASSERT(p_jung_idx >= 0 && p_jung_idx < JUNG_TABLE_SIZE);
    ASSERT(p_jong_idx >= 0 && p_jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return (((p_cho_idx * 21) + p_jung_idx - 2) * 28) + (p_jong_idx + 1) + 0xAC00;

}


/**
* 종성과 입력된 키가 결합한 이중 자음의 인덱스를 가져온다.
* 종성과 입력된 SIPKey가 결합되어 이중자음을 생성할 때 사용 : Sparse Matrix 이나 프로그램으로 해결
* - 입력
*   p_first_jong_idx : 제1자음 - 종성 idx 사용
*   p_second_SIPKEY_idx : 제2자음 - SIPKEY idx 사용
* - return value : 이중자음의 인덱스 (종성 idx), COMBINATION_FAIL 결합불가
*/

int getJONGIndexofDJONG_withJONGandSIPKEY(int p_first_jong_idx, int p_second_SIPKEY_idx)
{
    switch (p_first_jong_idx) {
    case 0 : //ㄱ
        if (p_second_SIPKEY_idx == 9) { //ㅅ
            return 2;     //ㄳ
        }
        break;
    case 3 : //ㄴ
        switch (p_second_SIPKEY_idx) {
        case 12 : //ㅈ
            return 4;     //ㄵ
        case 18 : //ㅎ
            return 5;	  //ㄶ
        default :
            break;
        }
        break;
    case 7 : //ㄹ
        switch (p_second_SIPKEY_idx) {
        case 0 : //ㄱ
            return 8; //ㄺ
        case 6 : //ㅁ
            return 9; //ㄻ
        case 7 : //ㅂ
            return 10; //ㄼ
        case 9 : //ㅅ
            return 11; //ㄽ
        case 16 : //ㅌ
            return 12; //ㄾ
        case 17 : //ㅍ
            return 13; //ㄿ
        case 18 : //ㅎ
            return 14; //ㅀ
        default :
            break;
        }
    case 16 : //ㅂ
        if (p_second_SIPKEY_idx == 9) { //ㅅ
            return 17;
        }
        break;
    default :
        break;
    }

    return COMBINATION_FAIL;
}



/**
* 초성과 입력된 키가 결합한 이중 자음의 종성 인덱스를 가져온다.
* - 초성에 이중자음이 나올 경우에 처리하기 위해 사용 : Sparse Matrix 이나 프로그램으로 해결
* - 입력
*   p_first_cho_idx : 제1자음 - 초성 idx 사용
*   p_second_SIPKEY_idx : 제2자음 - SIPKEY idx 사용
* - return value : 이중자음의 인덱스 (종성 idx), COMBINATION_FAIL 결합불가
*/

int getJONGIndexofDJONG_withCHOandSIPKEY(int p_first_cho_idx, int p_second_SIPKEY_idx)
{
    //switch (p_first_cho_idx) {
    //case 0 : //ㄱ
    //    if (p_second_SIPKEY_idx == 9) { //ㅅ
    //        return 2;     //ㄳ
    //    }
    //    break;
    //case 2 : //ㄴ
    //    switch (p_second_SIPKEY_idx) {
    //    case 12 : //ㅈ
    //        return 4;     //ㄵ
    //    case 18 : //ㅎ
    //        return 5;	  //ㄶ
    //    default :
    //        break;
    //    }
    //    break;
    //case 5 : //ㄹ
    //    switch (p_second_SIPKEY_idx) {
    //    case 0 : //ㄱ
    //        return 8; //ㄺ
    //    case 6 : //ㅁ
    //        return 9; //ㄻ
    //    case 7 : //ㅂ
    //        return 10; //ㄼ
    //    case 9 : //ㅅ
    //        return 11; //ㄽ
    //    case 16 : //ㅌ
    //        return 12; //ㄾ
    //    case 17 : //ㅍ
    //        return 13; //ㄿ
    //    case 18 : //ㅎ
    //        return 14; //ㅀ
    //    default :
    //        break;
    //    }
    //case 7 : //ㅂ
    //    if (p_second_SIPKEY_idx == 9) { //ㅅ
    //        return 17;  //ㅄ
    //    }
    //    break;
    //default :
    //    break;
    //}

    return COMBINATION_FAIL;
}


// dalton additional code
// {
int getRotationKeyCanBeDOUBLEJONG(int p_first_jong_idx, int p_second_SIPKEY_idx)
{
    if (p_second_SIPKEY_idx >= SIPKEY_3X4_KEY_START && p_second_SIPKEY_idx <= SIPKEY_3X4_KEY_END) {
        if (p_first_jong_idx >= 0 && p_first_jong_idx < JONG_TABLE_SIZE) {
            return RotationKey_CanBe_DOUBLEJONG[p_first_jong_idx][p_second_SIPKEY_idx - SIPKEY_3X4_KEY_START];
        }
    }

    return FALSE;
}
// }

//--------------------------------- ERROR 처리 부분 --------------------------------------------------------

/**
*ACTION_ERROR_EMPTY_2_NOCHO_JUNG : EMPTY_STATE에서 NOCHO_JUNG_ERROR_STATE로 갈때 처리 - 초성없이 모음이 나올 떄
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_ERROR_EMPTY_2_NOCHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < 3);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = IN_COMPOSITION;					//조합중이어서 조합완료된 코드가 없음을 표시

    /* 조합중인 문자만들기 */
    g_makecode.jung_idx = MOEUMAutomata[MOEUM_EMPTY][p_SIPKey];											//입력문자를 중성으로 사용
    g_makecode.cho_idx = EMPTY_CODE;					//초성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																				//조합중인 코드 사이즈 1
    if (g_makecode.jung_idx == CHUN_MOEUM_AUTOMATA_INDEX || g_makecode.jung_idx == CHUN_CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 이거나 ".." 인 경우 처리
        g_makecode.size = 1;																			//조합중인 글자의 코드 사이즈 2
        g_makecode.ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx];									//조합중인 글자의 유니코드
    } else {
        g_makecode.size = 1;																			//조합중인 글자의 코드 사이즈 1
        g_makecode.ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx] + COMPENSATE_VALUE_FOR_JUNGUCODE;	//조합중인 글자의 유니코드
    }

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}

/**
* ACTION_ERROR_CHO_2_CHO : CHO_STATE에서 CHO_STATE로 갈때 처리 - 초성 자음 뒤에 그것과 결합할 수 없는 초성 자음이 나옴
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_ERROR_CHO_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];	//조합완료된 글자의 유니코드
    p_madecode->size = 1;
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = p_SIPKey;																	//입력문자를 초성으로 사용
    g_makecode.jung_idx = EMPTY_CODE;					//중성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																			//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];												//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM
    return;
}

/**
* ACTION_ERROR_CHO_2_NOCHO_NOJUNG_DOUBLEJONG : CHO_STATE 에서 NOCHO_NOJUNG_DOUBLEJONG_ERROR_STATE로 갈때 처리 - 초성과 중성 없이 조합종성이 만들어 지는 상태
* - 입력
*		p_djong_index : 조합된 이중자음의 index
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_ERROR_CHO_2_NOCHO_NOJUNG_DOUBLEJONG(int p_djong_idx, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = IN_COMPOSITION;					//조합중이어서 조합완료된 코드가 없음을 표시

    /* 조합중인 문자만들기 */
    g_makecode.jong_idx = p_djong_idx;															//이중자음을 종성으로 사용
    g_makecode.cho_idx = EMPTY_CODE;					//초성은 비어있음
    g_makecode.jung_idx = EMPTY_CODE;					//중성은 비어있음
    g_makecode.size = 1;																		//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = HCJAMOUnicodeTable[JONG2HCJAMOTable[p_djong_idx]];					//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.jong_idx >= 0 && g_makecode.jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}

/**
* ACTION_ERROR_CHO_JUNG_2_CHO : CHO_JUNG_STATE에서 CHO_STATE로 갈때 처리 - 초중에서 자음이 나왔으나 앞에 모음이 천('.') 또는 천천('..') 일때
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_ERROR_CHO_JUNG_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = 2;																		//조합 완료된 글자의 코드 사이즈 2
    p_madecode->ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];				//조합 완료된 글자의 유니코드
    p_madecode->ucode[1] = JUNGUnicodeTable[g_makecode.jung_idx];								//조합 완료된 글자의 유니코드
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = p_SIPKey;																//입력문자를 초성으로 사용
    g_makecode.jung_idx = EMPTY_CODE;					//중성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																		//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];											//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM
    return;
}

/**
* ACTION_ERROR_CHO_JUNG_2_NOCHO_JUNG : CHO_JUNG_STATE에서 NOCHO_JUNG_STATE로 갈때 처리 - 초중상태에서 모음 조합중 결합하지 못하는 모음이 나올 떄
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_ERROR_CHO_JUNG_2_NOCHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    // Pre Condition
    ASSERT(p_SIPKey >= 0 && p_SIPKey < 3);
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    // 조합완료 문자만들기
    if(g_makecode.jung_idx == CHUN_MOEUM_AUTOMATA_INDEX || g_makecode.jung_idx == CHUN_CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 이거나 ".." 인 경우 처리
        p_madecode->size = 2;																		//조합 완료된 글자의 코드 사이즈 2
        p_madecode->ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];								//조합 완료된 글자의 유니코드
        p_madecode->ucode[1] = JUNGUnicodeTable[g_makecode.jung_idx];								//조합 완료된 글자의 유니코드
    } else {
        p_madecode->size = 1;																		//조합 완료된 글자의 코드 사이즈 1
        p_madecode->ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);		//조합 완료된 글자의 유니코드
    }
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    // 조합중인 문자만들기
    g_makecode.jung_idx = MOEUMAutomata[MOEUM_EMPTY][p_SIPKey];											//입력문자를 중성으로 사용
    g_makecode.cho_idx = EMPTY_CODE;					//초성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																				//조합중인 코드 사이즈 1
    if(g_makecode.jung_idx == CHUN_MOEUM_AUTOMATA_INDEX || g_makecode.jung_idx == CHUN_CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 이거나 ".." 인 경우 처리
        g_makecode.size = 1;																			//조합중인 글자의 코드 사이즈 2
        g_makecode.ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx];									//조합중인 글자의 유니코드
    } else {
        g_makecode.size = 1;																			//조합중인 글자의 코드 사이즈 1
        g_makecode.ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx] + COMPENSATE_VALUE_FOR_JUNGUCODE;	//조합중인 글자의 유니코드
    }

#ifdef DEBUG_MOAIM
    // Post Condition
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM
    return;
}


/**
* ACTION_ERROR_NOCHO_JUNG_2_CHO : NOCHO_JUNG_STATE에서 CHO_STATE로 갈때 처리 - 초성없이 모음 조합중 자음이 나올때
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_ERROR_NOCHO_JUNG_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    if (g_makecode.jung_idx == CHUN_MOEUM_AUTOMATA_INDEX || g_makecode.jung_idx == CHUN_CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 이거나 ".." 인 경우 처리
        p_madecode->size = 1;																			//조합 완료된 글자의 코드 사이즈 2
        p_madecode->ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx];									//조합 완료된 글자의 유니코드
    } else {
        p_madecode->size = 1;																			//조합 완료된 글자의 코드 사이즈 1
        p_madecode->ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx] + COMPENSATE_VALUE_FOR_JUNGUCODE;	//조합 완료된 글자의 유니코드
    }
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = p_SIPKey;																		//입력문자를 초성으로 사용
    g_makecode.jung_idx = EMPTY_CODE;					//중성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																				//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];													//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM
    return;
}

/**
* ACTION_ERROR_NOCHO_JUNG_2_NOCHO_JUNG_COMBINATION_NO : NOCHO_JUNG_STATE에서 NOCHO_JUNG_STATE로 갈때 처리 - 초성없이 모음 조합중 결합할 수 없는 모음이 나왔을 때
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_ERROR_NOCHO_JUNG_2_NOCHO_JUNG_COMBINATION_NO(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    if (g_makecode.jung_idx == CHUN_MOEUM_AUTOMATA_INDEX || g_makecode.jung_idx == CHUN_CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 이거나 ".." 인 경우 처리
        p_madecode->size = 1;																			//조합 완료된 글자의 코드 사이즈 2
        p_madecode->ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx];									//조합 완료된 글자의 유니코드
    } else {
        p_madecode->size = 1;																			//조합 완료된 글자의 코드 사이즈 1
        p_madecode->ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx] + COMPENSATE_VALUE_FOR_JUNGUCODE;	//조합 완료된 글자의 유니코드
    }
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.jung_idx = MOEUMAutomata[MOEUM_EMPTY][p_SIPKey];											//입력문자를 중성으로 사용
    g_makecode.cho_idx = EMPTY_CODE;					//초성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																				//조합중인 코드 사이즈 1
    if (g_makecode.jung_idx == CHUN_MOEUM_AUTOMATA_INDEX || g_makecode.jung_idx == CHUN_CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 이거나 ".." 인 경우 처리
        g_makecode.size = 1;																			//조합중인 글자의 코드 사이즈 2
        g_makecode.ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx];									//조합중인 글자의 유니코드
    } else {
        g_makecode.size = 1;																			//조합중인 글자의 코드 사이즈 1
        g_makecode.ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx] + COMPENSATE_VALUE_FOR_JUNGUCODE;	//조합중인 글자의 유니코드
    }

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM
    return;
}

/**
* ACTION_ERROR_NOCHO_JUNG_2_NOCHO_JUNG_COMBINATION_OK : NOCHO_JUNG_STATE에서 NOCHO_JUNG_STATE로 갈때 처리 - 초성없이 모음 조합중 결합 가능한 모음이 나올 때
* - 입력
*		p_jung_idx : 중성 인덱스
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_ERROR_NOCHO_JUNG_2_NOCHO_JUNG_COMBINATION_OK(unsigned short p_SIPKey, int p_jung_idx, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM
    unsigned short prev_jung_idx;

    /* 조합완료 문자만들기 */
    p_madecode->size = IN_COMPOSITION;					//조합중이어서 조합완료된 코드가 없음을 표시

    /* 조합중인 문자만들기 */
    prev_jung_idx = g_makecode.jung_idx;				//이전상태의 중성을 backup
    g_makecode.jung_idx = p_jung_idx;																	//입력문자를 중성으로 사용
    g_makecode.cho_idx = EMPTY_CODE;					//초성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																				//조합중인 코드 사이즈 1
    if (g_makecode.jung_idx == CHUN_MOEUM_AUTOMATA_INDEX || g_makecode.jung_idx == CHUN_CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 이거나 ".." 인 경우 처리
        g_makecode.size = 1;																			//조합중인 글자의 코드 사이즈 2
        g_makecode.ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx];									//조합중인 글자의 유니코드
    } else {
        g_makecode.size = 1;																			//조합중인 글자의 코드 사이즈 1
        g_makecode.ucode[0] = JUNGUnicodeTable[g_makecode.jung_idx] + COMPENSATE_VALUE_FOR_JUNGUCODE;	//조합중인 글자의 유니코드
    }

    /* Automata History Stack */
    /* ".." -> ".", "ㅑ"->"ㅏ', "ㅠ"->"ㅜ" 로 토글되는 경우에는 이전 상태를 Stack에서 제거 한다.
    * "..", "ㅑ", "ㅠ" 를 " ", "ㅣ", "ㅡ" 상태로 만들어 주며 Next SIP 입력으로 현재 Env 저장시 "."이 Stack에 push되어 ".", "ㅏ", "ㅜ"로 복원
    */
    if (	( prev_jung_idx == CHUN_CHUN_MOEUM_AUTOMATA_INDEX || prev_jung_idx == I_MOEUM_AUTOMATA_INDEX || prev_jung_idx == B_MOEUM_AUTOMATA_INDEX ) &&
    (p_SIPKey == SIPKEY_IDX0) ) {
        popFromAutomataHistoryStack();
        popFromAutomataHistoryStack();
    }

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}

/**
* ACTION_ERROR_NOCHO_NOJUNG_DOUBLEJONG_2_CHO : NOCHO_NOJUNG_DOUBLEJONG_STATE에서 CHO_STATE로 갈때 처리 - 초성과 중성없이 조합종성이 나온상태에서 자음이 나올때
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_ERROR_NOCHO_NOJUNG_DOUBLEJONG_2_CHO(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(g_makecode.jong_idx >= 0 && g_makecode.jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    p_madecode->size = 1;																			//조합 완료된 글자의 코드 사이즈 1
    p_madecode->ucode[0] = HCJAMOUnicodeTable[JONG2HCJAMOTable[g_makecode.jong_idx]];				//조합 완료된 글자의 유니코드
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = p_SIPKey;																	//입력문자를 초성으로 사용
    g_makecode.jung_idx = EMPTY_CODE;					//중성은 비어있음
    g_makecode.jong_idx = EMPTY_CODE;					//종성은 비어있음
    g_makecode.size = 1;																			//조합중인 코드 사이즈 1
    g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];												//조합중인 글자의 유니코드

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
#endif // DEBUG_MOAIM

    return;
}

/**
*ACTION_ERROR_NOCHO_NOJUNG_DOUBLEJONG_2_CHO_JUNG : NOCHO_NOJUNG_DOUBLEJONG_STATE에서 CHO_STATE로 갈때 처리 - 초성과 중성없이 조합종성이 나온상태에서 모음이 나올때
* - 입력
*		p_SIPKey : SIP 에서 들어온 입력 값 (SIPKEY)
* - 출력
*		g_makecode : 조합중인 글자의 크기와 유니코드 값
*		p_madecode : 조합완료된 글자의 크기와 유니코드 값
*/

void ACTION_ERROR_NOCHO_NOJUNG_DOUBLEJONG_2_CHO_JUNG(unsigned short p_SIPKey, MADECODE *p_madecode)
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_SIPKey >= 0 && p_SIPKey < 3);
    ASSERT(g_makecode.jong_idx >= SINGLE_JONG_SIZE && g_makecode.jong_idx < JONG_TABLE_SIZE);
#endif // DEBUG_MOAIM

    /* 조합완료 문자만들기 */
    int tmp_jong_idx = DJONGIndexTable[g_makecode.jong_idx][0];					//이중자음의 제1자음 종성 인덱스를 가져온다.
    p_madecode->ucode[0] = HCJAMOUnicodeTable[JONG2HCJAMOTable[tmp_jong_idx]];	//조합완료된 글자의 유니코드
    p_madecode->size = 1;
    initAutomataHistoryStack();					//조합완료에 의한 History Stack clear

    /* 조합중인 문자만들기 */
    g_makecode.cho_idx = DJONGIndexTable[g_makecode.jong_idx][1];								//조합중인 글자 종성 이중자음의 제2자음을 초성으로 사용
    g_makecode.jung_idx = MOEUMAutomata[MOEUM_EMPTY][p_SIPKey];									//입력문자를 중성으로 사용
    g_makecode.jong_idx = EMPTY_CODE;
    if (p_SIPKey == CHUN_MOEUM_AUTOMATA_INDEX)	{	// "." 인 경우 처리
        g_makecode.size = 2;																	//조합중인 코드 사이즈 2
        g_makecode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];							//조합중인 글자의 유니코드
        g_makecode.ucode[1] = JUNGUnicodeTable[p_SIPKey];										//조합중인 글자의 유니코드
    } else {
        g_makecode.size = 1;																	//조합중인 코드 사이즈 1
        g_makecode.ucode[0] = getUnicodeWithCHO_JUNG(g_makecode.cho_idx, g_makecode.jung_idx);	//조합중인 글자의 유니코드
    }

    /* Automata History Stack */

    /* 완료글자의 종성문자를 조합중인 문자의 초성으로 Automata History Stack에 Push 한다. */
    int TMPstate = CHO_STATE;
    MAKECODE TMPcode;
    TMPcode.cho_idx = g_makecode.cho_idx;
    TMPcode.size = 1;
    TMPcode.ucode[0] = HCJAMOUnicodeTable[CHO2HCJAMOTable[g_makecode.cho_idx]];
    pushEnvToAutomataHistoryStack(TMPstate, TMPcode);	//초성의 오토마타 환경을 저장

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_makecode.cho_idx >= 0 && g_makecode.cho_idx < CHO_TABLE_SIZE);
    ASSERT(g_makecode.jung_idx >= 0 && g_makecode.jung_idx < JUNG_TABLE_SIZE);
#endif // DEBUG_MOAIM


    return;
}


//----------------------------- Back Space를 처리하기 위한 Automata History Stack 관련 함수 ------------------------------

/**
* initializeAutomataHistoryStack : Automata History Stack 을 초기화 한다.
* Stack의 Bottom 부분에 dummy 를 넣어 준다.
*/
void initAutomataHistoryStack()
{
    g_AH_Stack[0].state = EMPTY_STATE;
    g_AH_Stack[0].makecode.size = 0;
    g_AH_Stack[0].makecode.cho_idx = EMPTY_CODE;
    g_AH_Stack[0].makecode.jung_idx = EMPTY_CODE;
    g_AH_Stack[0].makecode.jong_idx = EMPTY_CODE;

    g_AH_Stack_ptr = 0;

    return;
}

/**
* pushCurrentEnvToAutomataHistoryStack : 오토마타와 관련된 환경을 Automata History Stack 에 push 한다.
* sunny 컴멘트는 optimize code로 나중에 확인하고 넣어 주자.
*/
void pushEnvToAutomataHistoryStack(int p_state, MAKECODE p_tmp_makecode)
{

#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(p_state > EMPTY_STATE);
#endif // DEBUG_MOAIM

    g_AH_Stack_ptr++;

    g_AH_Stack[g_AH_Stack_ptr].state = p_state;
    g_AH_Stack[g_AH_Stack_ptr].makecode.size = p_tmp_makecode.size;
    g_AH_Stack[g_AH_Stack_ptr].makecode.ucode[0] = p_tmp_makecode.ucode[0];
    g_AH_Stack[g_AH_Stack_ptr].makecode.ucode[1] = p_tmp_makecode.ucode[1];
    g_AH_Stack[g_AH_Stack_ptr].makecode.cho_idx = p_tmp_makecode.cho_idx;
    g_AH_Stack[g_AH_Stack_ptr].makecode.jung_idx = p_tmp_makecode.jung_idx;
    g_AH_Stack[g_AH_Stack_ptr].makecode.jong_idx = p_tmp_makecode.jong_idx;


#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_AH_Stack_ptr < MAX_AUTOMATA_HISTORY_LENGTH);
#endif // DEBUG_MOAIM

    return;
}

/**
* popFromAutomataHistoryStack
* - 오토마타의 이전 환경을 Automata History Stack에서 가져와서 오토마타의 상태와 조합중 코드(g_current_State, g_makecode)를 이전 환경로 복원한다.
* - Stack pop을 통해 오토마타를 이전 환경으로 되돌린다.
*/
void popFromAutomataHistoryStack()
{
#ifdef DEBUG_MOAIM
    /* Pre Condition */
    ASSERT(g_AH_Stack_ptr > 0);
#endif // DEBUG_MOAIM

    // dalton changed code
    //if (g_AH_Stack_ptr < 0) { //EMPTY STATE
    if (g_AH_Stack_ptr <= 0) { //EMPTY STATE
        g_current_State = EMPTY_STATE;
        g_makecode.size = 0;
    } else {
        /* 오토마타의 상태와 조합중 코드를 이전환경으로 되돌림 */
        g_current_State = g_AH_Stack[g_AH_Stack_ptr].state;
        g_makecode.size = g_AH_Stack[g_AH_Stack_ptr].makecode.size;
        g_makecode.ucode[0] = g_AH_Stack[g_AH_Stack_ptr].makecode.ucode[0];
        g_makecode.ucode[1] = g_AH_Stack[g_AH_Stack_ptr].makecode.ucode[1];
        g_makecode.cho_idx = g_AH_Stack[g_AH_Stack_ptr].makecode.cho_idx;
        g_makecode.jung_idx = g_AH_Stack[g_AH_Stack_ptr].makecode.jung_idx;
        g_makecode.jong_idx = g_AH_Stack[g_AH_Stack_ptr].makecode.jong_idx;

        /* Stack pop */
        g_AH_Stack_ptr--;
    }

#ifdef DEBUG_MOAIM
    /* Post Condition */
    ASSERT(g_AH_Stack[g_AH_Stack_ptr].state > 0);
#endif // DEBUG_MOAIM

    return;

}

/**
* initAutomataEnv : Automata의 환경을 초기화 한다.
* - Automata 관련 전역변수 초기화
* - Automata History Stack 초기화
*/
void initAutomataEnv()
{
    g_current_State = EMPTY_STATE;		//current state 초기화
    g_makecode.size = 0;
    g_makecode.cho_idx = EMPTY_CODE;
    g_makecode.jung_idx = EMPTY_CODE;
    g_makecode.jong_idx = EMPTY_CODE;
    g_makecode.ucode[0] = 0;
    g_makecode.ucode[1] = 0;
    initAutomataHistoryStack();
}
