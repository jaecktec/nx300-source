#include "modifier_decoration_transfer.h"
#include "mcfresource.h"
#include <stdlib.h>
#include <assert.h>

#include<libxml/parser.h>
#include<libxml/tree.h>
#include "trans_res.h"

static void make_modifier_decoration_record(xmlNodePtr p_node, const McfModifierDecoration& cur, int no);
static void make_background_image_path(xmlNodePtr p_node, const McfModifierDecoration& cur);


// RESOURCE_KEYS_TOXML
int Modifier_decoration_toXML(){
    char file_path[128] = {0};
    get_file_full_path(file_path, "modifier_decoration");
    printf("Create %s begin\n", file_path);

    xmlDocPtr doc = xmlNewDoc(BAD_CAST"1.0");
    xmlNodePtr root_node = xmlNewNode(NULL,BAD_CAST"modifier_decoration_table");

    xmlDocSetRootElement(doc,root_node);

    for (int i = 0; i < MODIFIER_DECORATION_NUM; ++i){
        make_modifier_decoration_record(root_node, mcf_modifier_decoration[i], i);
    }
    int nRel = xmlSaveFile(file_path, doc);
    if (nRel != -1)
    {
       printf("xml created, total %d bytes\n", nRel);
    }
    xmlFreeDoc(doc);
    printf("Create %s end\n", file_path);
    return 1;

}

static void
make_modifier_decoration_record(xmlNodePtr p_node, const McfModifierDecoration& cur, int no){
    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"modifier_decoration_record");
    xmlAddChild(p_node, node);

    {
        AttributeNode an;
        an.set_node_name("name");
        char temp[128] = {0};
        sprintf(temp, "%s%d", "modifier_decoration_name_", no);
        an.set_context_value(temp);
        an.make_attribute_node(node);
    }

    {
        AttributeNode an;
        an.set_node_name("display_part_background");
        const char* display_part_background = get_bool_str(cur.fExtractBG);
        an.set_context_value(display_part_background);
        an.make_attribute_node(node);
    }
    make_background_image_path(node, cur);
}

static void
make_background_image_path(xmlNodePtr p_node, const McfModifierDecoration& cur){
    if (0 == is_empty_string_record(cur.bgImgPath, MCFDISPLAY_MAX, KEY_MODIFIER_MAX)) return;
    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"background_image_path");
    xmlAddChild(p_node, node);

    int status = get_dump_flag(cur.bgImgPath, MCFDISPLAY_MAX, KEY_MODIFIER_MAX);
    switch (status){
        case I_DUMP:
           for (int key_modifier_state = 0; key_modifier_state < KEY_MODIFIER_MAX; ++key_modifier_state) {
                AttributeNode an;
                an.set_node_name("image");
                an.set_attr_name("key_modifier_state");
                an.set_attr_value(str_key_modifier[key_modifier_state]);
                an.set_context_value(cur.bgImgPath[0][key_modifier_state]);
                an.make_attribute_node(node);
            }
            break;
        case J_DUMP:
           for (int display_state = 0; display_state < MCFDISPLAY_MAX; ++display_state) {
                AttributeNode an;
                an.set_node_name("image");
                an.set_attr_name("display_state");
                an.set_attr_value(str_display_type[display_state]);
                an.set_context_value(cur.bgImgPath[display_state][0]);
                an.make_attribute_node(node);
            }
            break;
        case BOTH_DUMP:
            {
                AttributeNode an;
                an.set_node_name("image");
                an.set_context_value(cur.bgImgPath[0][0]);
                an.make_attribute_node(node);
            }
            break;
        case NO_DUMP:
            for(int display_state = 0; display_state < MCFDISPLAY_MAX; ++display_state){
                for(int key_modifier_state = 0; key_modifier_state < KEY_MODIFIER_MAX; ++key_modifier_state){
                    AttributeNode an;
                    an.set_node_name("image");

                    an.set_attr_name("display_state");
                    an.set_attr_name("key_modifier_state");

                    an.set_attr_value(str_display_type[display_state]);
                    an.set_attr_value(str_key_modifier[key_modifier_state]);

                    an.set_context_value(cur.bgImgPath[display_state][key_modifier_state]);

                    an.make_attribute_node(node);
                }
            }
            break;
        default:
            break;
    }
}

