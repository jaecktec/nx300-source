#include "trans_res.h"
#include "mcfkeydefines.h"
extern char xmlfiles_improve[_POSIX_PATH_MAX];
// PLEASE CHECK BELOW CODES
// do not forget to release p
char* get_str(const char* str){
    if (str == NULL) return NULL;

    const int MAX = 50;
    char* p = new char[MAX];
    if (p == NULL) return NULL;
    memset(p, 0, MAX);

    int len = strlen(str);
    strncpy(p, str, len < (MAX -1)? len: (MAX -1));

    return p;
}
// FOR BOOL string
const char* get_bool_str(int val){
        int temp = 0;
        if (val == 1){
            temp = 1;
        }
        return str_bool[temp];
}

// do not forget release p
char* get_int_str(int val){
    char *p = new char[20];
    memset(p, 0, 20);
    sprintf(p,  "%d", val);
    return p;
}

// FIXME current, the get_int_dex_str only used for key_event
// FIXME if get_int_dex_str is used in other area, the codes may changed
// do not forget release p
char* get_int_dex_str(int val){
    // 0x + 32/4 + \0 = 11
    char *p = new char[20];
    memset(p, 0, 20);
    if (val >= '!' && val <= '~')
        sprintf(p, "%c", val);
    else if (val == MVK_space)
        sprintf(p, "%s", "Space");
    else if (val == MVK_BackSpace)
        sprintf(p, "%s", "BackSpace");
    else if (val == MVK_Shift_L)
        sprintf(p, "%s", "Shift");
    else if (val == MVK_Caps_Lock)
        sprintf(p, "%s", "CapsLock");
    else
        sprintf(p,  "0x%x", val);
    return p;
}

// do not forget release p
char* get_color_dex_str(unsigned int rgba){
    char* p = new char[20];
    memset(p, 0, 20);
    sprintf(p, "0x%08x", rgba);
    return p;
}

// do not forget release p
char* get_flt_str(float val){
    char *p = new char[20];
    memset(p, 0, 20);
    sprintf(p,  "%f", val);
    return p;
}

void
get_file_name(char* destPath, const char* file_type, const int no){
    printf("%s called.\n", __FUNCTION__);
    assert(file_type != NULL);
    assert(destPath != NULL);

    if(0 == strcmp(file_type, "input_mode_configure")){
        const char* input_file = "input_mode_configure.xml";
        strcpy(destPath, input_file);
    }
    else if(0 == strcmp(file_type, "layout")){
        const char* input_file = keyset_name_list[no];
        assert(input_file != NULL);
        strcat(destPath, input_file);
        strcat(destPath, ".xml");
    }
    else if(0 == strcmp(file_type, "label_property")){
        const char* input_file = "label_property.xml";
        strcpy(destPath, input_file);
    }
    else if(0 == strcmp(file_type, "modifier_decoration")){
        const char* input_file = "modifier_decoration.xml";
        strcpy(destPath, input_file);
    }else{
        printf("file_type : %s is not exist.\n", file_type);
        assert(0);
    }
}

void
get_file_full_path(char* destPath, const char* file_type, const int no){
    assert(file_type != NULL);
    assert(destPath != NULL);
    assert(no >=0);
    char file_name[128] = {0};
    get_file_name(file_name, file_type, no);

    sprintf(destPath, "%s/%s", xmlfiles_improve, file_name);

}

int
get_layout(int keyset){
    for (int i = 0; i < sizeof(mcf_layout_keyset)/sizeof(McfLayoutKeyset); ++i){
        if (keyset == mcf_layout_keyset[i].keysetID){
            return mcf_layout_keyset[i].layoutID;
        }
    }
    fprintf(log_fp, "Error: keyset %d 's layout not find.\n", keyset);
    return -1;
}

int
get_keyset(int layout){
    for (int i = 0; i < sizeof(mcf_layout_keyset)/sizeof(McfLayoutKeyset); ++i){
        if (layout == mcf_layout_keyset[i].layoutID){
            return mcf_layout_keyset[i].keysetID;
        }
    }
    fprintf(log_fp, "Error: layout %d 's keyset not find.\n", layout);
    return -1;
}

int AttributeNode::
set_attr_name(const char* str){
    if (attr_num > MAX_ATTR) return -1;

    attr_name[attr_num++] = get_str(str);

    return 0;
}
int AttributeNode::
set_attr_value(const char* str){
    if (cur_value_num > attr_num) return -1;

    attr_value[cur_value_num++] = get_str(str);

    return 0;
}

int AttributeNode::
set_node_name(const char* str){
    node_name = get_str(str);
    return 0;
}

int AttributeNode::
set_context_value(const char* str){
    context_value = get_str(str);
    return 0;
}

int
set_prop(xmlNodePtr node, const char* attr_name, const char* attr_value){
    if (attr_name == NULL || attr_value == NULL || node == NULL) return -1;

    xmlNewProp(node, BAD_CAST(attr_name), BAD_CAST(attr_value));

    return 0;
}

int
set_bool_prop(xmlNodePtr node, const char* attr_name, int attr_value){

    const char* p = get_bool_str(attr_value);
    int ret = set_prop(node, attr_name, p);

    return ret;
}

int
set_bool_prop(xmlNodePtr node, const char* attr_name, int attr_value, int def){
    if (attr_value == def) return 0;
    return set_bool_prop(node, attr_name, attr_value);
}

int
set_int_prop(xmlNodePtr node, const char* attr_name, int attr_value){

    char* p = get_int_str(attr_value);
    int ret = set_prop(node, attr_name, p);
    delete[] p;

    return ret;
}

int
set_int_prop(xmlNodePtr node, const char* attr_name, int attr_value, int def){
    if (attr_value == def) return 0;

    return set_int_prop(node, attr_name, attr_value);
}

int
set_int_dex_prop(xmlNodePtr node, const char* attr_name, int attr_value){
    char* p = get_int_dex_str(attr_value);
    int ret = set_prop(node, attr_name, p);
    delete[] p;

    return ret;
}

int
set_int_dex_prop(xmlNodePtr node, const char* attr_name, int attr_value, int def){
    if (attr_value == def) return 0;

    return set_int_dex_prop(node, attr_name, attr_value);
}
int
set_flt_prop(xmlNodePtr node, const char* attr_name, float attr_value){
    char* p = get_flt_str(attr_value);
    set_prop(node, attr_name, p);
    delete[] p;

    return 0;
}

int
set_flt_prop(xmlNodePtr node, const char* attr_name, float attr_value, float def){
    if (fabs(attr_value - def) < 0.001) return 0;

    return set_flt_prop(node, attr_name, attr_value);
}

int
set_str_prop(xmlNodePtr node, const char* attr_name, const char* attr_value){
    return set_prop(node, attr_name, attr_value);
}
int
set_str_prop(xmlNodePtr node, const char* attr_name, const char* attr_value, const char* def){
    if (attr_value == NULL && def == NULL) return 0;
    if (attr_value != NULL && def != NULL && 0 == strcmp(attr_value, def)) return 0;

    return set_str_prop(node, attr_name, attr_value);
}

int
set_str_prop(xmlNodePtr node, const char* attr_name, int str_id, const char* str_table[]){
    if (str_table == NULL) return -1;

    int ret = set_prop(node, attr_name, str_table[str_id]);

    return ret;
}
int
set_str_prop(xmlNodePtr node, const char* attr_name, int str_id, const char* str_table[], int def){
    if (str_table == NULL) return -1;

    if (def == str_id) return 0;

    return set_str_prop(node, attr_name, str_table[str_id]);
}

int AttributeNode::
make_attribute_node(xmlNodePtr p_node, bool allowed_context_null){
    if (node_name == NULL) return -1;

    if (allowed_context_null == false && context_value == NULL) return 0;
    if (allowed_context_null == false && context_value != NULL){
        if (0 == strcmp("", context_value)) return 0;
    }

    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST(node_name));
    if (!node) return -1;

    xmlAddChild(p_node, node);

    for (int i = 0; i < attr_num; ++i){
        if (attr_name[i] != NULL && attr_value[i] != NULL){
            xmlNewProp(node,
                        BAD_CAST(attr_name[i]),
                        BAD_CAST(attr_value[i]));
        }
    }

    xmlNodePtr content = NULL;
    if (context_value != NULL){
        content = xmlNewText(BAD_CAST(context_value));
    }

    if (content){
        xmlAddChild(node, content);
    }
}

