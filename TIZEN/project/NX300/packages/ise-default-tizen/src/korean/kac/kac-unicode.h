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

#ifndef __KAC_UNICODE_H_INDLUDED__
#define __KAC_UNICODE_H_INDLUDED__

#define KAC_KOREAN_SYLLABLE_UNICODE_START 0XAC00
#define KAC_KOREAN_SYLLABLE_UNICODE_NUM 11172
#define KAC_KOREAN_SYLLABLE_UNICODE_END ((KAC_KOREAN_SYLLABLE_UNICODE_START) + (KAC_KOREAN_SYLLABLE_UNICODE_NUM))

#define KAC_KOREAN_JAMO_UNICODE_START 0x3130
#define KAC_KOREAN_JAMO_UNICODE_NUM 96
#define KAC_KOREAN_JAMO_UNICODE_END ((KAC_KOREAN_JAMO_UNICODE_START) + (KAC_KOREAN_JAMO_UNICODE_NUM))

#define KAC_KOREAN_UNICODE_CHO_COUNT 19
#define KAC_KOREAN_UNICODE_JUNG_COUNT 21
#define KAC_KOREAN_UNICODE_JONG_COUNT 28

#define KAC_CHECK_KOREAN_SYLLABLE_UNICODE( fullchar ) \
    (!((fullchar) < KAC_KOREAN_SYLLABLE_UNICODE_START || (fullchar) > KAC_KOREAN_SYLLABLE_UNICODE_END))

#define KAC_DECOMPOSE_KOREAN_SYLLABLE_UNICODE( fullchar , cho_idx, jung_idx, jong_idx ) \
    jong_idx = (fullchar - KAC_KOREAN_SYLLABLE_UNICODE_START) % KAC_KOREAN_UNICODE_JONG_COUNT; \
    jung_idx = (((fullchar - KAC_KOREAN_SYLLABLE_UNICODE_START) - jong_idx) / KAC_KOREAN_UNICODE_JONG_COUNT) \
    % KAC_KOREAN_UNICODE_JUNG_COUNT; \
    cho_idx = ((((fullchar - KAC_KOREAN_SYLLABLE_UNICODE_START) - jong_idx) / KAC_KOREAN_UNICODE_JONG_COUNT) - jung_idx) \
    / KAC_KOREAN_UNICODE_JUNG_COUNT;

/* This CHO index table comes from the unicode table U3130, in "Hangul Compatibility Jamo" document */
const int KAC_KOREAN_JAMO_UNICODE_CHO_INDEXES[KAC_KOREAN_UNICODE_CHO_COUNT] = {
    0x01, /* ぁ */
    0x02, /* あ */
    0x04, /* い */
    0x07, /* ぇ */
    0x08, /* え */
    0x09, /* ぉ */
    0x11, /* け */
    0x12, /* げ */
    0x13, /* こ */
    0x15, /* さ */
    0x16, /* ざ */
    0x17, /* し */
    0x18, /* じ */
    0x19, /* す */
    0x1A, /* ず */
    0x1B, /* せ */
    0x1C, /* ぜ */
    0x1D, /* そ */
    0x1E, /* ぞ */
};

#define KAC_CHECK_KOREAN_JAMO_UNICODE( fullchar ) \
    (!((fullchar) < KAC_KOREAN_JAMO_UNICODE_START || (fullchar) > KAC_KOREAN_JAMO_UNICODE_END))

#define KAC_DECOMPOSE_KOREAN_JAMO_UNICODE( fullchar, cho_idx) \
    { \
        cho_idx = KAC_KOREAN_KEY_INVALID; \
        for(int temploop = 0;temploop < KAC_KOREAN_UNICODE_CHO_COUNT;temploop++) { \
            if (KAC_KOREAN_JAMO_UNICODE_CHO_INDEXES[temploop] == (fullchar - KAC_KOREAN_JAMO_UNICODE_START)) { \
                cho_idx = temploop; \
            } \
        } \
    }

#define KAC_KOREAN_CHUN_UNICODE 183
#define KAC_KOREAN_CHUNCHUN_UNICODE 8229
#define KAC_CHECK_KOREAN_CHUN_TYPE_UNICODE( fullchar ) \
    (!((fullchar) == KAC_KOREAN_CHUN_UNICODE || (fullchar) == KAC_KOREAN_CHUNCHUN_UNICODE))

#define KAC_KOREAN_IS_CHUN(fullchar) (fullchar == KAC_KOREAN_CHUN_UNICODE)
#define KAC_KOREAN_IS_CHUNCHUN(fullchar) (fullchar == KAC_KOREAN_CHUNCHUN_UNICODE)

#endif
