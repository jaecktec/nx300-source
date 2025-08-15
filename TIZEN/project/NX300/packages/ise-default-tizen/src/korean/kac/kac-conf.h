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

#ifndef __KAC_CONF_H_INDLUDED__
#define __KAC_CONF_H_INDLUDED__

#include <stdio.h>
#include <stdlib.h>
#include <memory.h>

/* Macros */
#define KAC_MAX_KEYSEQ_LEN 32
#define KAC_MAX_STRING_LEN 32

#define KAC_MAX_RESULTROW_NUM 16

#define KAC_MAX_FREQUENCY_SCORE_VALUE 1000000
#define KAC_FREQUENCY_SCORE_DECREASE_RATIO 0.9

#define CHECK_ARRAY_IDX( idx, array_size) ((idx >= 0) && (idx < array_size))
#define CHECK_ENUM_VAL(enum_val, max_val) (((int)enum_val >= 0) && (enum_val < max_val))

/* Enumerations */
enum KAC_WORD_TYPE {
    KAC_WORD_TYPE_DEFAULT,
    KAC_WORD_TYPE_USER,

    KAC_WORD_TYPE_PREDEFINED_MAX
};

enum KAC_KEYBOARD_TYPE {
    KAC_KEYBOARD_TYPE_MOA,
    KAC_KEYBOARD_TYPE_QTY,
    KAC_KEYBOARD_TYPE_CJI,

    KAC_KEYBOARD_TYPE_MAX
};

enum KAC_DATASTORE_TYPE {
    KAC_DATASTORE_TYPE_SQLITE3,
    KAC_DATASTORE_TYPE_FILE,

    KAC_DATASTORE_TYPE_MAX
};

/* Typedefs */
typedef wchar_t KAC_CHAR;
typedef KAC_CHAR KAC_STRING[KAC_MAX_STRING_LEN];
typedef const KAC_CHAR * KAC_PSTRING;
typedef struct {
    char idstr[KAC_MAX_KEYSEQ_LEN];
    unsigned char idlen;
} KAC_KEYSEQ;

typedef struct {
    int resultcount;
    char word[KAC_MAX_RESULTROW_NUM][KAC_MAX_STRING_LEN];
} KAC_RESULTSET;

/* Global Default Values */
const KAC_DATASTORE_TYPE _kac_default_datastore_type = KAC_DATASTORE_TYPE_SQLITE3;

#endif
