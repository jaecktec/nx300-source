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

#include "korean/kac/kac.h"
#include "korean/kac/keyboard/kac-keyboard-mgr.h"

#define KAC_INIT_DB_MAX_STRING_LEN 255
#define KAC_INIT_DB_TXT_FILE "/opt/home/root/kac_db.txt"

extern CKACCore gKACCore;

void sleep(long msc)
{
    fd_set dummy;
    struct timeval toWait;
    FD_ZERO(&dummy);
    toWait.tv_sec = msc / 1000;
    toWait.tv_usec = (msc % 1000) * 1000;
    select(0, &dummy, NULL, NULL, &toWait);
}


void kac_init_db(void) {
    char *szErrMsg = NULL;
    int rc;
    int num = 0;

    FILE *fp = fopen(KAC_INIT_DB_TXT_FILE, "r");
    if(fp) {
        char szString[KAC_INIT_DB_MAX_STRING_LEN] = {0};
        int iFreqScore;
        while(!feof(fp)) {
            if(fscanf(fp, "%s%d", szString, &iFreqScore)) {
                printf("Inserting word %s\n", szString);
                gKACCore.AddWord(szString, iFreqScore);
            }
            if(++num > 1000) {
                sleep(1000);
                num = 0;
            }
        }
    }
    if(fp) {
        fclose(fp);
        fp = NULL;
    }
}
