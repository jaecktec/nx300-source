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

#include <dlog.h>
#ifndef LOG_TAG
#define LOG_TAG "ISE"
#endif

#include "korean/kac/keyboard/kac-keyboard-mgr.h"
#include "korean/kac/datastore/datastore-sqlite3/kac-datastore-sqlite3.h"

CKACDataStoreSQLite3::CKACDataStoreSQLite3()
{
    //m_dbconn = NULL;
}

CKACDataStoreSQLite3::~CKACDataStoreSQLite3()
{
    Destroy();
}

void CKACDataStoreSQLite3::Init()
{
    //int rc;
    //rc = sqlite3_open(KAC_DB_FILE_LOCATION, &m_dbconn);
    //if(rc) {
    //    LOGD("Can't open database : %s\n", sqlite3_errmsg(m_dbconn));
    //    sqlite3_close(m_dbconn);
    //    m_dbconn = NULL;
    //}
}

void CKACDataStoreSQLite3::Destroy()
{
    //if(m_dbconn) {
    //    sqlite3_close(m_dbconn);
    //    m_dbconn = NULL;
    //}
}

int g_tempcount = 0;
static int search_callback(void *pData, int argc, char **argv, char **azColName) {
    KAC_RESULTSET *pResultSet = (KAC_RESULTSET*)pData;
    if(g_tempcount < KAC_MAX_RESULTROW_NUM && pResultSet) {
        for(int loop = 0;loop < argc;loop++) {
            //LOGD("%s = %s\n", azColName[loop], argv[loop] ? argv[loop] : "NULL");
            if(strcmp(azColName[loop], "utf8str") == 0) {
                if(argv[loop]) {
                    memcpy((void*)(pResultSet->word[g_tempcount]), argv[loop], sizeof(pResultSet->word[g_tempcount]));
                } else {
                    pResultSet->word[g_tempcount][0] = 0;
                }
            }
        }
        g_tempcount++;
        pResultSet->resultcount = g_tempcount;
    }
    //LOGD("\n");
    return 0;
}

void CKACDataStoreSQLite3::SearchKeySeq(const char *szKeyboardName,
                                        KAC_KEYSEQ keyseq , KAC_KEYSEQ choseq, KAC_RESULTSET *pResultSet)
{
    //int rc;
    //char *szErrMsg = NULL;
    //char szQuery[KAC_DATASTORE_SQLITE3_QUERY_MAX_LEN] = {0};

    //if(m_dbconn && szKeyboardName && pResultSet && keyseq.idlen > 0 && keyseq.idstr[0]) {
    //    if(keyseq.idlen <= 1) {
    //        sprintf(szQuery, "select utf8str from KeySeq_%s_%c order by freqscore desc limit %d",
    //            szKeyboardName, keyseq.idstr[0], KAC_DATASTORE_SQLITE3_RESULTSET_MAX_NUM);
    //    } else {
    //        if(keyseq.idlen == choseq.idlen) {
    //            sprintf(szQuery, "select utf8str from KeySeq_%s_%c where choseq like '%s%%' order by freqscore desc limit %d",
    //                szKeyboardName, choseq.idstr[0],
    //                choseq.idstr + 1, KAC_DATASTORE_SQLITE3_RESULTSET_MAX_NUM);
    //        } else {
    //            sprintf(szQuery, "select utf8str from KeySeq_%s_%c where keyseq like '%s%%' order by freqscore desc limit %d",
    //                szKeyboardName, keyseq.idstr[0],
    //                keyseq.idstr + 1, KAC_DATASTORE_SQLITE3_RESULTSET_MAX_NUM);
    //        }
    //    }
    //    pResultSet->resultcount = g_tempcount = 0;
    //    LOGD("SearchKeySeq : %s\n", szQuery);
    //    rc = sqlite3_exec(m_dbconn, szQuery, search_callback, pResultSet, &szErrMsg);
    //    if(rc != SQLITE_OK) {
    //        LOGD("SQLERROR : %s\n", szErrMsg);
    //        sqlite3_free(szErrMsg);
    //        szErrMsg = NULL;
    //    }
    //}
}

void CKACDataStoreSQLite3::UpdateFreqScore(const char *szKeyboardName,
                                           KAC_KEYSEQ keyseq, const char *szUTF8, KAC_RESULTSET *pResultSet)
{
    //int rc;
    //char *szErrMsg = NULL;
    //char szQuery[KAC_DATASTORE_SQLITE3_QUERY_MAX_LEN] = {0};

    //if(m_dbconn && szKeyboardName && keyseq.idlen > 1 && keyseq.idstr[0] && szUTF8) {
    //    /* First let's set the freqscore to the max value, since this was selected by user */
    //    sprintf(szQuery, "update KeySeq_%s_%c set freqscore=%d where keyseq='%s'",
    //        szKeyboardName, keyseq.idstr[0], KAC_MAX_FREQUENCY_SCORE_VALUE, keyseq.idstr + 1);
    //    LOGD("UpdateFreqScore : %s\n", szQuery);
    //    rc = sqlite3_exec(m_dbconn, szQuery, NULL, 0, &szErrMsg);
    //    if(rc != SQLITE_OK) {
    //        LOGD("SQLERROR : %s\n", szErrMsg);
    //        sqlite3_free(szErrMsg);
    //        szErrMsg = NULL;
    //    }
    //    /* Now decrease the freqscore of other candidate words, as these were unselected */
    //    if(pResultSet) {
    //        if(pResultSet->resultcount > 0) {
    //            bool bQueryLenExceeded = false;
    //            bool bPutOr = false;
    //            char szWhere[KAC_DATASTORE_SQLITE3_QUERY_MAX_LEN] = {0};
    //            sprintf(szQuery, "update KeySeq_%s_%c set freqscore=freqscore*%f where ",
    //                szKeyboardName, keyseq.idstr[0], KAC_FREQUENCY_SCORE_DECREASE_RATIO);

    //            /* Iterate all resultset entries to get keyseqs of each items */
    //            for(int loop = 0;loop < pResultSet->resultcount && !bQueryLenExceeded;loop++) {
    //                /* We do not want to decrease the freqscore of the word we just updated */
    //                if(strncmp(pResultSet->word[loop], szUTF8, KAC_MAX_STRING_LEN) != 0) {
    //                    KAC_STRING unicodestr;
    //                    mbstowcs(unicodestr, pResultSet->word[loop], KAC_MAX_STRING_LEN);
    //                    unsigned short convertedstr[KAC_MAX_STRING_LEN] = { 0 };
    //                    for(int loop = 0;loop < KAC_MAX_STRING_LEN;loop++) {
    //                        convertedstr[loop] = (unsigned short)(unicodestr[loop]);
    //                    }
    //                    CKACKeyboardMgr *kbdmgr = CKACKeyboardMgr::get_instance();
    //                    if(kbdmgr) {
    //                        CKACKeyboard *keyboard = kbdmgr->GetCurrentKeyboard();
    //                        if(keyboard) {
    //                            KAC_KEYSEQ keyseq = keyboard->DecomposeString((unsigned short*)convertedstr);
    //                            /* Now contatenate all keyseqs of resultset entries, to decrease the freqscore of other words */
    //                            if(keyseq.idlen > 1) {
    //                                char szTemp[KAC_DATASTORE_SQLITE3_QUERY_MAX_LEN] = {0};
    //                                sprintf(szTemp, "%skeyseq='%s' ", (bPutOr ? "or " : ""), keyseq.idstr + 1);
    //                                if(strlen(szQuery) + strlen(szWhere) + strlen(szTemp) < KAC_DATASTORE_SQLITE3_QUERY_MAX_LEN) {
    //                                    strncat(szWhere, szTemp, KAC_DATASTORE_SQLITE3_QUERY_MAX_LEN - strlen(szWhere) - 1);
    //                                } else {
    //                                    bQueryLenExceeded = true;
    //                                }
    //                                bPutOr = true;
    //                            }
    //                        }
    //                    }
    //                }
    //            }
    //            strncat(szQuery, szWhere, KAC_DATASTORE_SQLITE3_QUERY_MAX_LEN - strlen(szQuery) - 1);
    //            if(!bQueryLenExceeded) {
    //                LOGD("UpdateFreqScore : %s\n", szQuery);
    //                rc = sqlite3_exec(m_dbconn, szQuery, NULL, 0, &szErrMsg);
    //                if(rc != SQLITE_OK) {
    //                    LOGD("SQLERROR : %s\n", szErrMsg);
    //                    sqlite3_free(szErrMsg);
    //                    szErrMsg = NULL;
    //                }
    //            }
    //        }
    //    }
    //}
}

void CKACDataStoreSQLite3::AddWord(const char *szKeyboardName,
                                   KAC_KEYSEQ keyseq, KAC_KEYSEQ choseq, const char *szUTF8, int iFreqScore, KAC_WORD_TYPE eType)
{
    //int rc;
    //char *szErrMsg = NULL;
    //char szQuery[KAC_DATASTORE_SQLITE3_QUERY_MAX_LEN] = {0};

    //if(m_dbconn && szKeyboardName && keyseq.idlen > 1 && keyseq.idstr[0] && choseq.idlen > 0 && choseq.idstr[0]) {
    //    sprintf(szQuery, "insert into KeySeq_%s_%c (keyseq, choseq, utf8str, freqscore, dbtype) values ('%s','%s','%s',%d,%d)",
    //        szKeyboardName, keyseq.idstr[0],
    //        keyseq.idstr + 1, ((choseq.idlen > 1) ? choseq.idstr + 1 : ""), szUTF8, iFreqScore, eType);
    //    //printf("AddWord : %s\n", szQuery);
    //    rc = sqlite3_exec(m_dbconn, szQuery, NULL, 0, &szErrMsg);
    //    if(rc != SQLITE_OK) {
    //        LOGD("SQLERROR : %s\n", szErrMsg);
    //        sqlite3_free(szErrMsg);
    //        szErrMsg = NULL;
    //        /* Update frequency score, since this failure could be cause by duplicated entry */
    //        sprintf(szQuery, "update KeySeq_%s_%c set freqscore=%d where keyseq='%s'",
    //            szKeyboardName, keyseq.idstr[0], iFreqScore, keyseq.idstr + 1);
    //        rc = sqlite3_exec(m_dbconn, szQuery, NULL, 0, &szErrMsg);
    //        if(rc != SQLITE_OK) {
    //            LOGD("SQLERROR : %s\n", szErrMsg);
    //            sqlite3_free(szErrMsg);
    //            szErrMsg = NULL;
    //        }
    //    }
    //}
}

void CKACDataStoreSQLite3::DeleteWord(const char *szKeyboardName, KAC_WORD_TYPE eType)
{

}

void CKACDataStoreSQLite3::DeleteWord(const char *szKeyboardName, const char *szUTF8)
{

}

int g_typeidx = -1;
static int wordtype_callback(void *pData, int argc, char **argv, char **azColName) {
    for(int loop = 0;loop < argc;loop++) {
        //LOGD("%s = %s\n", azColName[loop], argv[loop] ? argv[loop] : "NULL");
        if(strcmp(azColName[loop], "typeidx") == 0) {
            if(argv[loop]) {
                g_typeidx  = atoi(argv[loop]);
            }
        }
    }
    //LOGD("\n");
    return 0;
}

KAC_WORD_TYPE CKACDataStoreSQLite3::AddWordType(const char *szIdentifier)
{
    KAC_WORD_TYPE eRet = KAC_WORD_TYPE_PREDEFINED_MAX;

    //int rc;
    //char *szErrMsg = NULL;
    //char szQuery[KAC_DATASTORE_SQLITE3_QUERY_MAX_LEN] = {0};

    //if(m_dbconn && szIdentifier) {
    //    sprintf(szQuery, "insert into WordType (identifier) values ('%s')", szIdentifier);
    //    rc = sqlite3_exec(m_dbconn, szQuery, NULL, 0, &szErrMsg);
    //    if(rc != SQLITE_OK) {
    //        LOGD("SQLERROR : %s\n", szErrMsg);
    //        sqlite3_free(szErrMsg);
    //        szErrMsg = NULL;
    //    } else {
    //        g_typeidx  = -1;
    //        sprintf(szQuery, "select typeidx from WordType where identifier='%s'", szIdentifier);
    //        rc = sqlite3_exec(m_dbconn, szQuery, wordtype_callback, NULL, &szErrMsg);
    //        if(rc != SQLITE_OK) {
    //            LOGD("SQLERROR : %s\n", szErrMsg);
    //            sqlite3_free(szErrMsg);
    //            szErrMsg = NULL;
    //        } else if (g_typeidx  > 0) {
    //            eRet = static_cast<KAC_WORD_TYPE>(KAC_WORD_TYPE_PREDEFINED_MAX + g_typeidx );
    //        }
    //    }
    //}

	return eRet;
}

KAC_WORD_TYPE CKACDataStoreSQLite3::DeleteWordType( const char *szIdentifier )
{
    KAC_WORD_TYPE eRet = KAC_WORD_TYPE_PREDEFINED_MAX;

    //int rc;
    //char *szErrMsg = NULL;
    //char szQuery[KAC_DATASTORE_SQLITE3_QUERY_MAX_LEN] = {0};

    //if(m_dbconn && szIdentifier) {
    //    g_typeidx  = -1;
    //    sprintf(szQuery, "select typeidx from WordType where identifier='%s'", szIdentifier);
    //    rc = sqlite3_exec(m_dbconn, szQuery, wordtype_callback, NULL, &szErrMsg);
    //    if(rc != SQLITE_OK) {
    //        LOGD("SQLERROR : %s\n", szErrMsg);
    //        sqlite3_free(szErrMsg);
    //        szErrMsg = NULL;
    //    } else if (g_typeidx  > 0) {
    //        eRet = static_cast<KAC_WORD_TYPE>(KAC_WORD_TYPE_PREDEFINED_MAX + g_typeidx );
    //        sprintf(szQuery, "delete from WordType where identifier='%s'", szIdentifier);
    //        rc = sqlite3_exec(m_dbconn, szQuery, NULL, NULL, &szErrMsg);
    //    }
    //}

    return eRet;
}
