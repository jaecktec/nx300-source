#ifndef __XML_PARSER_UTILS_H__
#define __XML_PARSER_UTILS_H__
#include <assert.h>
#include <libxml/parser.h>
#include "scltypes.h"
int get_content_int(const xmlNodePtr cur_node);
bool get_content_bool(const xmlNodePtr cur_node);


bool equal_prop(const xmlNodePtr cur_node, const char* prop, const char* str);

template <class T>
bool get_prop_number(const xmlNodePtr cur_node, const char* prop, T *ret) {
    assert(cur_node != NULL);

    bool succeeded = false;

    xmlChar* key = xmlGetProp(cur_node, (const xmlChar*)prop);

    if (ret && key != NULL) {
        succeeded = true;
        *ret = (T)atoi((const char*)key);
        xmlFree(key);
    }

    return succeeded;
}
bool get_prop_bool(const xmlNodePtr cur_node, const char* prop, sclboolean *ret);
int dex_string_to_int(const char* str);
int get_content_dex_string_int(const xmlNodePtr cur_node);
#endif
