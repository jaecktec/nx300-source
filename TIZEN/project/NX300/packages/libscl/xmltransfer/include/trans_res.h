#ifndef _TRANS_RES_H__
#define _TRANS_RES_H__
#include <stdio.h>
#include<libxml/parser.h>
#include<libxml/tree.h>
#include <string.h>
#include <assert.h>
#include "mcfresource.h"
#include <math.h>
#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#ifdef __ISE_MOAKEY_KOREAN
#include "ise_moakey_korean.h"
#elif __ISE_MULTI
#include "ise_multilingual.h"
#endif

extern FILE *log_fp;

// we must transfer int value to 0 or 1
static const char* str_bool[] = {"false", "true"};

const char* get_bool_str(int);

// DONOT forget to release return str
char* get_str(const char* str);
// DONOT forget to release return str
char* get_int_str(int);
// DONOT forget to release return str
char* get_int_dex_str(int);
char* get_color_dex_str(unsigned int rgba);
// DONOT forget to release return str
char* get_flt_str(float val);
void get_file_full_path(char*, const char*, int no = 0);
void get_file_name(char*, const char*, int no = 0);

int get_keyset(int layout);
int get_layout(int keyset);

// set_prop functions
int set_prop(xmlNodePtr, const char* attr_name, const char* attr_value);
int set_str_prop(xmlNodePtr, const char* attr_name, const char* attr_value);
int set_str_prop(xmlNodePtr, const char* attr_name, int, const char* table[]);
int set_bool_prop(xmlNodePtr, const char* attr_name, int);
int set_int_prop(xmlNodePtr, const char* attr_name, int);
int set_int_dex_prop(xmlNodePtr, const char* attr_name, int);
int set_flt_prop(xmlNodePtr, const char* attr_name, float);
// default value set
int set_str_prop(xmlNodePtr, const char* attr_name, const char* attr_value, const char* def);
int set_str_prop(xmlNodePtr, const char* attr_name, int, const char* table[], int def);
int set_bool_prop(xmlNodePtr, const char* attr_name, int, int def);
int set_int_prop(xmlNodePtr, const char* attr_name, int, int def);
int set_int_dex_prop(xmlNodePtr, const char* attr_name, int, int def);
int set_flt_prop(xmlNodePtr, const char* attr_name, float, float);
#define MAX_ATTR 100
class AttributeNode{
public:
    AttributeNode(){
        node_name = NULL;
        for (int i = 0; i < MAX_ATTR; ++i){
            attr_name[i] = NULL;
            attr_value[i] = NULL;
        }

        context_value = NULL;

        attr_num = 0;
        cur_value_num = 0;
    }
    int set_attr_name(const char* p);
    ~AttributeNode(){
        attr_num = 0;
        cur_value_num = 0;
        if (node_name) delete[] node_name;
        for (int i = 0; i < attr_num; ++i){
            if (attr_name[i]) delete[] attr_name[i];
            if (attr_value[i]) delete[] attr_value[i];
        }
        if (context_value) delete[] context_value;
    }

    void set_int_attr_value(int value){
        char *p = get_int_str(value);
        set_attr_value(p);
        delete[] p;
    }
    void set_int_dex_attr_value(int value){
        char *p = get_int_dex_str(value);
        set_attr_value(p);
        delete[] p;
    }
    void set_flt_attr_value(float value){
        char *p = get_flt_str(value);
        set_attr_value(p);
        delete[] p;
    }

    void set_int_context(int value){
        char *p = get_int_str(value);

        set_context_value(p);
        delete[] p;
    }
    void set_int_dex_context(int value){
        if (value == 0) {
            // FIXME assume not write 0 in context
            set_context_value(NULL);
            return;
        }

        char *p = get_int_dex_str(value);

        set_context_value(p);
        delete[] p;
    }
    int set_attr_value(const char* p);
    int set_node_name(const char* p);
    int set_context_value(const char*p);
    int make_attribute_node(xmlNodePtr p_node, bool allowed_context_null = false);
private:
    int attr_num;
    int cur_value_num;
    char* node_name;
    char* attr_name[MAX_ATTR];
    char* attr_value[MAX_ATTR];
    char* context_value;
};
// Below for remove dumplicate records
#define I_DUMP 1
#define J_DUMP 2
#define BOTH_DUMP 3
#define NO_DUMP 0
/*
    Below codes are for removing dumplicated records
*/


static inline int t_cmp(const char* p, const char* q){
    if (p == NULL && q == NULL) return 0;

    if (p && q && 0 == strcmp(p, q)) return 0;

    return -1;
}

static inline int t_cmp(const McfColor& c1, const McfColor& c2){
    if (c1.r != c2.r) return -1;
    if (c1.g != c2.g) return -1;
    if (c1.b != c2.b) return -1;
    if (c1.a != c2.a) return -1;

    return 0;
}

template <class T>
static inline int t_cmp(T p, T q){
    if (p == q) return 0;
    else return -1;
}

template <class T>
int get_dump_flag(const T& p, int maxi, int maxj){
    int dump_flag = NO_DUMP;

    int j_same = 0;
    for (int i = 0; i < maxi; ++i){
        for (int j = 1; j < maxj; ++j){
            if (0 != t_cmp(p[i][0], p[i][j])){
                j_same = -1;
                break;
            }
        }
        if (j_same == -1) break;
    }
    int i_same = 0;
    for (int j = 0; j < maxj; ++j){
        for (int i = 1; i < maxi; ++i){
            if (0 != t_cmp(p[0][j], p[i][j])){
                i_same = -1;
                break;
            }
        }
        if (i_same == -1) break;
    }

    if (i_same  == 0&& j_same ==0){
        dump_flag = BOTH_DUMP;
    }else if(i_same == 0){
        dump_flag = I_DUMP;
    }else if(j_same == 0){
        dump_flag = J_DUMP;
    }else{
        dump_flag = NO_DUMP;
    }

    return dump_flag;
}

//////////////////////////////////
static inline int is_empty(const char* p){
    if (NULL == p) return 0;
    if (0 == strcmp("", p)) return 0;
    return -1;
}


template <class T>
int is_empty_string_record(const T& p, int maxi, int maxj) {
    for (int i = 0; i < maxi; ++i){
        for (int j = 0; j < maxj; ++j){
            if (0 != is_empty(p[i][j])) return -1;
        }
    }

    return 0;
}

template <class T>
int is_empty_string_record(const T& p, int maxi) {
    for (int i = 0; i < maxi; ++i){
        if (0 != is_empty(p[i])) return -1;
    }

    return 0;
}
////////////////////////////////////
static inline int is_empty(int p, int def){
    if ( p == def) return 0;
    return -1;
}

template <class T>
int is_empty_value_record(const T& p, int maxi, int maxj, int def) {
    for (int i = 0; i < maxi; ++i){
        for (int j = 0; j < maxj; ++j){
            if (0 != is_empty(p[i][j], def)) return -1;
        }
    }

    return 0;
}
template <class T>
int is_empty_value_record(const T& p, int maxi, int def) {
    for (int i = 0; i < maxi; ++i){
        if (0 != is_empty(p[i], def)) return -1;
    }

    return 0;
}
///////////////////////////////////////////
static inline int is_empty(const McfColor& p){
    if ( p.r != 0) return -1;
    if ( p.g != 0) return -1;
    if ( p.b != 0) return -1;
    if ( p.a != 0) return -1;
    return 0;
}
template <class T>
int is_empty_color_record(const T& p, int maxi, int maxj) {
    for (int i = 0; i < maxi; ++i){
        for (int j = 0; j < maxj; ++j){
            if (0 != is_empty(p[i][j])) return -1;
        }
    }

    return 0;
}
#endif
