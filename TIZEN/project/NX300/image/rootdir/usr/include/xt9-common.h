 /*
  * ise-engine-xt9
  *
  * Copyright (c) 2010 Samsung Electronics Co., Ltd All Rights Reserved
  *
  * PROPRIETARY/CONFIDENTIAL
  *
  * This software is the confidential and proprietary information of
  * SAMSUNG ELECTRONICS ("Confidential Information"). You agree and
  * acknowledge that this software is owned by Samsung and you shall
  * not disclose such Confidential Information and shall use it only
  * in accordance with the terms of the license agreement you entered
  * into with SAMSUNG ELECTRONICS.	SAMSUNG make no representations or
  * warranties about the suitability of the software, either express or
  * implied, including but not limited to the implied warranties of
  * merchantability, fitness for a particular purpose, or non-infringement.
  * SAMSUNG shall not be liable for any damages suffered by licensee
  * arising out of or related to this software.
  *
  */

#ifndef __XT9_COMMON_H__
#define __XT9_COMMON_H__

#include <stdio.h>
#include <glib.h>
#include <string.h>

using namespace scim;
#ifdef __cplusplus
extern "C"{
#endif


#define XT9_MAX_WORD_SIZE 		72*3 + 1	//EXT9MAXWORDSIZE

typedef struct s_IME IME;
typedef struct s_ASDB_INFO ASDB_INFO;

struct s_ASDB_INFO // asdb pair
{
	char	shortcut[XT9_MAX_WORD_SIZE];
	char substitution[XT9_MAX_WORD_SIZE];
};

typedef enum
{
	XT9_DB_UDB = 0, //udb
	XT9_DB_ASDB, //asdb
	XT9_DB_CNT
}XT9_DB_E;

/* UDB */
/**
* @brief Get max word size
*
* @return Max word size
*/
int xt9_get_max_word_size();

/* UDB */
/**
* @brief Add a new word to UDB
*
* @return 0 on success, otherwise return false.
* @param word [in] Desired word
*/
bool xt9_udb_add_word(char* word);

/**
* @brief Remove user defined word from UDB
*
* @return 0 on success, otherwise return false.
* @param word [in] Desired word 
*/
bool xt9_udb_delete_word(char* word);

/**
* @brief Get user defined word list from UDB.
*
* @return udb word list.
*/
GList* xt9_udb_get_word(void);


/* ASDB */
/**
* @brief Add shortcut and substitution pair to ASDB
*
* @return 0 on success, otherwise return error code.
* @param shortcut [in] Shortcut string word, e.g. "Beijing Samsung Telecom"
* @param substitution [in] new auto-substitution word, e.g. "BST"
*/
bool xt9_asdb_add_word(char* shortcut, char* substitution);

/**
* @brief Remove shortcut and substitution pair from ASDB
*
* @return 0 on success, otherwise return error code.
* @param word [in] Desired word 
*/
bool xt9_asdb_delete_word(char* word);

/**
* @brief Get ASDB word list
*
* @return shortcut and substitution pair list.
*/
GList* xt9_asdb_get_word(void);

/**
* @brief get xt9 engine version
*
* @return 0 on success, otherwise return error code.
* @param ver [in] string buffer
* @param size [in] string buffer length
*/
bool xt9_get_version(char *ver, size_t size);

#ifdef __cplusplus
}
#endif 

#endif /* __XT9_COMMON_H__ */

