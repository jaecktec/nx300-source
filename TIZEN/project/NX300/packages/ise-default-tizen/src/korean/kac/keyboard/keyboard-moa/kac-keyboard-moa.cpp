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

#include "korean/kac/datastore/kac-datastore-mgr.h"
#include "korean/kac/keyboard/keyboard-moa/kac-keyboard-moa.h"

const char *KAC_KEYBOARD_NAME_MOA_STR = KAC_KEYBOARD_NAME_MOA;

CKACKeyboardMOA::CKACKeyboardMOA()
{

}

CKACKeyboardMOA::~CKACKeyboardMOA()
{

}

bool CKACKeyboardMOA::IsAvailable()
{
    return true;
}

const char* CKACKeyboardMOA::GetKeyboardName()
{
    return KAC_KEYBOARD_NAME_MOA_STR;
}

KAC_KEYSEQ CKACKeyboardMOA::DecomposeString(unsigned short * szString)
{
    int loop;
    KAC_KEYSEQ ret;

    bool isKorean = true;

    ret.idlen = 0;
    memset(ret.idstr, KAC_KOREAN_KEY_NONE, sizeof(ret.idstr));

    if(szString) {
        for(loop = 0;loop < KAC_MAX_STRING_LEN && szString[loop] && isKorean;loop++) {
            if(!KAC_CHECK_KOREAN_SYLLABLE_UNICODE( szString[loop] )) {
                if(!KAC_CHECK_KOREAN_JAMO_UNICODE( szString[loop] )) {
                    if(!KAC_CHECK_KOREAN_CHUN_TYPE_UNICODE( szString[loop] )) {
                        /* If this string is CHUN type, add at least one ARAEA key seq */
                        int numAddChun = 1;
                        if(KAC_KOREAN_IS_CHUNCHUN(szString[loop])) {
                            /* Add one more in case of CHUNCHUN character */
                            numAddChun = 2;
                        }
                        for(int innerLoop = 0;innerLoop < numAddChun;innerLoop++) {
                            if(ret.idlen < KAC_MAX_KEYSEQ_LEN) {
                                unsigned short keyidx = KAC_KOREAN_KEY_MOEUM_ARAEA;
                                ret.idstr[ret.idlen++] = KAC_KOREAN_TO_KEYSEQ_SYMBOL_TABLE[keyidx];
                            } else {
                                /* Mark the idlen exceeds the KEYSEQ_LEN limit */
                                ret.idlen++;
                            }
                        }
                    } else {
                        isKorean = false;
                    }
                } else {
                    bool finished = false;
                    int innerLoop;
                    unsigned short cho_idx;
                    KAC_DECOMPOSE_KOREAN_JAMO_UNICODE( szString[loop], cho_idx );

                    /* Now process cho_idx */
                    if(CHECK_ARRAY_IDX(cho_idx, KAC_KOREAN_UNICODE_CHO_COUNT)) {
                        /* For the given cho_idx, save keyseqs that generates the cho_idx character */
                        for(innerLoop = 0;innerLoop < MAX_KEYSEQ_MOA && !finished;innerLoop++) {
                            if(KEYSEQ_MOA_CHO[cho_idx][innerLoop] != KAC_KOREAN_KEY_NONE) {
                                if(ret.idlen < KAC_MAX_KEYSEQ_LEN) {
                                    unsigned short keyidx = KEYSEQ_MOA_CHO[cho_idx][innerLoop];
                                    if(CHECK_ARRAY_IDX(keyidx, KAC_KOREAN_KEY_MAX)) {
                                        ret.idstr[ret.idlen++] = KAC_KOREAN_TO_KEYSEQ_SYMBOL_TABLE[keyidx];
                                    } else {
                                        // This case should not happen, meaning internal table has some error.
                                        printf("-=-=-=-=-=-= KAC_UNEXPECTED ERROR\n");;
                                    }
                                } else {
                                    /* Mark the idlen exceeds the KEYSEQ_LEN limit */
                                    ret.idlen++;
                                }
                            } else {
                                finished = true;
                            }
                        }
                    } else {
                        isKorean = false;
                    }
                }
            } else {
                bool finished;
                int innerLoop;
                unsigned short cho_idx, jung_idx, jong_idx;
                KAC_DECOMPOSE_KOREAN_SYLLABLE_UNICODE( szString[loop], cho_idx, jung_idx, jong_idx);

                /* Now process cho_idx */
                finished = false;
                if(CHECK_ARRAY_IDX(cho_idx, KAC_KOREAN_UNICODE_CHO_COUNT)) {
                    /* For the given cho_idx, save keyseqs that generates the cho_idx character */
                    for(innerLoop = 0;innerLoop < MAX_KEYSEQ_MOA && !finished;innerLoop++) {
                        if(KEYSEQ_MOA_CHO[cho_idx][innerLoop] != KAC_KOREAN_KEY_NONE) {
                            if(ret.idlen < KAC_MAX_KEYSEQ_LEN) {
                                unsigned short keyidx = KEYSEQ_MOA_CHO[cho_idx][innerLoop];
                                if(CHECK_ARRAY_IDX(keyidx, KAC_KOREAN_KEY_MAX)) {
                                    ret.idstr[ret.idlen++] = KAC_KOREAN_TO_KEYSEQ_SYMBOL_TABLE[keyidx];
                                } else {
                                    // This case should not happen, meaning internal table has some error.
                                    printf("-=-=-=-=-=-= KAC_UNEXPECTED ERROR\n");;
                                }
                            } else {
                                /* Mark the idlen exceeds the KEYSEQ_LEN limit */
                                ret.idlen++;
                            }
                        } else {
                            finished = true;
                        }
                    }
                } else {
                    isKorean = false;
                }

                /* Now process jung_idx */
                finished = false;
                if(CHECK_ARRAY_IDX(jung_idx, KAC_KOREAN_UNICODE_JUNG_COUNT)) {
                    /* For the given jung_idx, save keyseqs that generates the jung_idx character */
                    for(innerLoop = 0;innerLoop < MAX_KEYSEQ_MOA && !finished;innerLoop++) {
                        if(KEYSEQ_MOA_JUNG[jung_idx][innerLoop] != KAC_KOREAN_KEY_NONE) {
                            if(ret.idlen < KAC_MAX_KEYSEQ_LEN) {
                                unsigned short keyidx = KEYSEQ_MOA_JUNG[jung_idx][innerLoop];
                                if(CHECK_ARRAY_IDX(keyidx, KAC_KOREAN_KEY_MAX)) {
                                    ret.idstr[ret.idlen++] = KAC_KOREAN_TO_KEYSEQ_SYMBOL_TABLE[keyidx];
                                } else {
                                    // This case should not happen, meaning internal table has some error.
                                    printf("-=-=-=-=-=-= KAC_UNEXPECTED ERROR\n");;
                                }
                            } else {
                                /* Mark the idlen exceeds the KEYSEQ_LEN limit */
                                ret.idlen++;
                            }
                        } else {
                            finished = true;
                        }
                    }
                } else {
                    isKorean = false;
                }

                /* Now process jong_idx */
                finished = false;
                if(CHECK_ARRAY_IDX(jong_idx, KAC_KOREAN_UNICODE_JONG_COUNT)) {
                    /* For the given jong_idx, save keyseqs that generates the jong_idx character */
                    for(innerLoop = 0;innerLoop < MAX_KEYSEQ_MOA && !finished;innerLoop++) {
                        if(KEYSEQ_MOA_JONG[jong_idx][innerLoop] != KAC_KOREAN_KEY_NONE) {
                            if(ret.idlen < KAC_MAX_KEYSEQ_LEN) {
                                unsigned short keyidx = KEYSEQ_MOA_JONG[jong_idx][innerLoop];
                                if(CHECK_ARRAY_IDX(keyidx, KAC_KOREAN_KEY_MAX)) {
                                    ret.idstr[ret.idlen++] = KAC_KOREAN_TO_KEYSEQ_SYMBOL_TABLE[keyidx];
                                } else {
                                    // This case should not happen, meaning internal table has some error.
                                    printf("-=-=-=-=-=-= KAC_UNEXPECTED ERROR\n");;
                                }
                            } else {
                                /* Mark the idlen exceeds the KEYSEQ_LEN limit */
                                ret.idlen++;
                            }
                        } else {
                            finished = true;
                        }
                    }
                } else {
                    isKorean = false;
                }
            }
        }
    }

    return ret;
}

KAC_KEYSEQ CKACKeyboardMOA::DecomposeChoString(unsigned short * szString)
{
    int loop;
    KAC_KEYSEQ ret;

    bool isKorean = true;

    ret.idlen = 0;
    memset(ret.idstr, KAC_KOREAN_KEY_NONE, sizeof(ret.idstr));

    if(szString) {
        for(loop = 0;loop < KAC_MAX_STRING_LEN && szString[loop] && isKorean;loop++) {
            if(!KAC_CHECK_KOREAN_SYLLABLE_UNICODE( szString[loop] )) {
                if(!KAC_CHECK_KOREAN_JAMO_UNICODE( szString[loop] )) {
                    isKorean = false;
                } else {
                    bool finished = false;
                    int innerLoop;
                    unsigned short cho_idx;
                    KAC_DECOMPOSE_KOREAN_JAMO_UNICODE( szString[loop], cho_idx );

                    /* Now process cho_idx */
                    if(CHECK_ARRAY_IDX(cho_idx, KAC_KOREAN_UNICODE_CHO_COUNT)) {
                        /* For the given cho_idx, save keyseqs that generates the cho_idx character */
                        for(innerLoop = 0;innerLoop < MAX_KEYSEQ_MOA && !finished;innerLoop++) {
                            if(KEYSEQ_MOA_CHO[cho_idx][innerLoop] != KAC_KOREAN_KEY_NONE) {
                                if(ret.idlen < KAC_MAX_KEYSEQ_LEN) {
                                    unsigned short keyidx = KEYSEQ_MOA_CHO[cho_idx][innerLoop];
                                    if(CHECK_ARRAY_IDX(keyidx, KAC_KOREAN_KEY_MAX)) {
                                        ret.idstr[ret.idlen++] = KAC_KOREAN_TO_KEYSEQ_SYMBOL_TABLE[keyidx];
                                    } else {
                                        // This case should not happen, meaning internal table has some error.
                                        printf("-=-=-=-=-=-= KAC_UNEXPECTED ERROR\n");;
                                    }
                                } else {
                                    /* Mark the idlen exceeds the KEYSEQ_LEN limit */
                                    ret.idlen++;
                                }
                            } else {
                                finished = true;
                            }
                        }
                    } else {
                        isKorean = false;
                    }
                }
            } else {
                bool finished;
                int innerLoop;
                unsigned short cho_idx, jung_idx, jong_idx;
                KAC_DECOMPOSE_KOREAN_SYLLABLE_UNICODE( szString[loop], cho_idx, jung_idx, jong_idx);

                /* Now process cho_idx */
                finished = false;
                if(CHECK_ARRAY_IDX(cho_idx, KAC_KOREAN_UNICODE_CHO_COUNT)) {
                    /* For the given cho_idx, save keyseqs that generates the cho_idx character */
                    for(innerLoop = 0;innerLoop < MAX_KEYSEQ_MOA && !finished;innerLoop++) {
                        if(KEYSEQ_MOA_CHO[cho_idx][innerLoop] != KAC_KOREAN_KEY_NONE) {
                            if(ret.idlen < KAC_MAX_KEYSEQ_LEN) {
                                unsigned short keyidx = KEYSEQ_MOA_CHO[cho_idx][innerLoop];
                                if(CHECK_ARRAY_IDX(keyidx, KAC_KOREAN_KEY_MAX)) {
                                    ret.idstr[ret.idlen++] = KAC_KOREAN_TO_KEYSEQ_SYMBOL_TABLE[keyidx];
                                } else {
                                    // This case should not happen, meaning internal table has some error.
                                    printf("-=-=-=-=-=-= KAC_UNEXPECTED ERROR\n");;
                                }
                            } else {
                                /* Mark the idlen exceeds the KEYSEQ_LEN limit */
                                ret.idlen++;
                            }
                        } else {
                            finished = true;
                        }
                    }
                } else {
                    isKorean = false;
                }
            }
        }
    }

    return ret;
}

void CKACKeyboardMOA::SearchString( unsigned short * szString , KAC_RESULTSET *pResultSet)
{
    CKACDataStoreMgr *dbmgr = CKACDataStoreMgr::get_instance();
    KAC_KEYSEQ keyseq = DecomposeString(szString);
    KAC_KEYSEQ choseq = DecomposeChoString(szString);

    if(dbmgr) {
        IKACDataStore *datastore = dbmgr->GetDataStore();
        if(datastore) {
            datastore->SearchKeySeq(GetKeyboardName(), keyseq, choseq, pResultSet);
            /* Alternate key sequence for yeo and yo, since in MoAKey automata there are 2 ways of inputting that character */
            if(keyseq.idlen > 2) {
                /* Check if the string ends with eo or o */
                if(keyseq.idstr[keyseq.idlen - 2] == KAC_KOREAN_TO_KEYSEQ_SYMBOL_TABLE[KAC_KOREAN_KEY_MOEUM_ARAEA] &&
                    (keyseq.idstr[keyseq.idlen - 1] == KAC_KOREAN_TO_KEYSEQ_SYMBOL_TABLE[KAC_KOREAN_KEY_MOEUM_EU] ||
                    keyseq.idstr[keyseq.idlen - 1] == KAC_KOREAN_TO_KEYSEQ_SYMBOL_TABLE[KAC_KOREAN_KEY_MOEUM_YI])
                    )
                {
                    /* Only if there are not enough search result */
                    if(pResultSet->resultcount < KAC_MAX_RESULTROW_NUM) {
                        if(keyseq.idlen < KAC_MAX_KEYSEQ_LEN - 1) {
                            /* Make the keyseq to have either yeo or yo instead of eo or o */
                            keyseq.idlen++;
                            keyseq.idstr[keyseq.idlen - 1] = keyseq.idstr[keyseq.idlen - 2];
                            keyseq.idstr[keyseq.idlen - 2] = KAC_KOREAN_TO_KEYSEQ_SYMBOL_TABLE[KAC_KOREAN_KEY_MOEUM_ARAEA];
                            KAC_RESULTSET alternate_resultset;
                            datastore->SearchKeySeq(GetKeyboardName(), keyseq, choseq, &alternate_resultset);

                            /* Append the alternate search resultset at the end of the original resultset */
                            int alternate_index = 0;
                            for(int loop = pResultSet->resultcount;loop < KAC_MAX_RESULTROW_NUM;loop++) {
                                if(alternate_resultset.resultcount > alternate_index) {
                                    strncpy(pResultSet->word[loop], alternate_resultset.word[alternate_index], KAC_MAX_STRING_LEN);
                                    pResultSet->resultcount++;
                                    alternate_index++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
