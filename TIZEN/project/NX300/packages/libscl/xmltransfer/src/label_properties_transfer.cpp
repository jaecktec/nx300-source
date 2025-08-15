#include "label_properties_transfer.h"
#include "mcfresource.h"
#include <stdlib.h>
#include "trans_res.h"

static void make_label_properties_table(xmlNodePtr p_node, const McfLabelProperties*, int);
static void make_label_properties_record(xmlNodePtr p_node, const McfLabelProperties&);
static void make_font_color_record(xmlNodePtr p_node, const McfLabelProperties&);
static void make_shadow_color_record(xmlNodePtr p_node, const McfLabelProperties&);
// RESOURCE_KEYS_TOXML
int Key_label_properties_toXML(){
    char file_path[128] = {0};
    get_file_full_path(file_path, "label_property");
    printf("Create %s begin\n", file_path);

    xmlDocPtr doc = xmlNewDoc(BAD_CAST"1.0");
    xmlNodePtr root_node = xmlNewNode(NULL,BAD_CAST"label_properties_frame");

    xmlDocSetRootElement(doc,root_node);

    for (int i = 0; i < MAX_LABEL_PROPERTIES; ++i){
        make_label_properties_table(root_node, mcf_key_label_properties[i], i);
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

void make_label_properties_table(xmlNodePtr p_node, const McfLabelProperties* cur_table, int no){
    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"label_properties_table");
    xmlAddChild(p_node, node);

    {
        char temp[128] = {0};
        sprintf(temp, "%s%d", "label_name_", no);
        set_str_prop(node, "label_name", temp);
    }

    for(int size_of_label = 0; size_of_label < MAX_SIZE_OF_LABEL_FOR_ONE; ++size_of_label){
            const McfLabelProperties& cur_rec = cur_table[size_of_label];
            if(cur_rec.fValid == (mcfboolean)false) {
                break;
            }
            make_label_properties_record(node, cur_rec);
        }
}


void
make_label_properties_record(xmlNodePtr p_node, const McfLabelProperties& cur){
    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"label_properties");
    xmlAddChild(p_node, node);

    set_str_prop(node, "font_name", cur.fontName);
#ifndef __ISE_MULTI
    set_int_prop(node, "font_size", cur.fontSize);
#else
    // FIXME temp fix
    set_int_prop(node, "font_size", cur.fontSize[0]);
#endif
    set_str_prop(node, "label_alignment", cur.alignment, str_label_alignment);
    set_int_prop(node, "padding_X", cur.paddingX);
    set_int_prop(node, "padding_Y", cur.paddingY);
    set_int_prop(node, "shadow_distance", cur.shadowDistance);
    set_int_prop(node, "shadow_direction", cur.shadowDirection);

	make_font_color_record(node, cur);
}

static inline unsigned int
_make_rgba_value(McfColor c){
    // total 32 bit
    unsigned int r = (unsigned int)(c.r) << 24;
    unsigned int g = (unsigned int)(c.g) << 16;
    unsigned int b = (unsigned int)(c.b) << 8;
    unsigned int a = (unsigned int)(c.a);

    return (r | g | b | a);
}

static inline void
_set_content_color(AttributeNode& an, const McfColor& c){

    unsigned int rgba = _make_rgba_value(c);

    {
        char *c_rgba = get_color_dex_str(rgba);
        an.set_context_value(c_rgba);
        delete[] c_rgba;
    }

}

void make_font_color_record( xmlNodePtr p_node, const McfLabelProperties& cur){
    if (0 == is_empty_color_record(cur.fontColor, MCF_SHIFT_STATE_MAX, MCF_BUTTON_STATE_MAX)) return;
    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"font_color_record");
    xmlAddChild(p_node, node);

    int status = get_dump_flag(cur.fontColor, MCF_SHIFT_STATE_MAX, MCF_BUTTON_STATE_MAX);
    switch (status){
        case I_DUMP:
           for (int button = 0; button < MCF_BUTTON_STATE_MAX; ++button) {
                AttributeNode an;
                an.set_node_name("color");
                an.set_attr_name("button");
                an.set_attr_value(str_button_state[button]);

                const McfColor& c = cur.fontColor[0][button];
                _set_content_color(an, c);

                an.make_attribute_node(node);
            }
            break;
        case J_DUMP:
           for (int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift) {
                AttributeNode an;
                an.set_node_name("color");
                an.set_attr_name("shift");
                an.set_attr_value(str_shift_state[shift]);

                const McfColor& c = cur.fontColor[shift][0];
                _set_content_color(an, c);

                an.make_attribute_node(node);
            }
            break;
        case BOTH_DUMP:
            {
                AttributeNode an;
                an.set_node_name("color");

                const McfColor& c = cur.fontColor[0][0];
                _set_content_color(an, c);

                an.make_attribute_node(node);
            }
            break;
        case NO_DUMP:
            for(int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift){
                for(int button = 0; button < MCF_BUTTON_STATE_MAX; ++button){
                    AttributeNode an;
                    an.set_node_name("color");

                    an.set_attr_name("shift");
                    an.set_attr_name("button");

                    an.set_attr_value(str_shift_state[shift]);
                    an.set_attr_value(str_button_state[button]);

                    const McfColor& c = cur.fontColor[shift][button];
                    _set_content_color(an, c);

                    an.make_attribute_node(node);
                }
            }
            break;
        default:
            break;
    }
}


void
make_shadow_color_record( xmlNodePtr p_node, const McfLabelProperties& cur){
    if (0 == is_empty_color_record(cur.shadowColor, MCF_SHIFT_STATE_MAX, MCF_BUTTON_STATE_MAX)) return;

    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"shadow_color_record");
    xmlAddChild(p_node, node);

    int status = get_dump_flag(cur.shadowColor, MCF_SHIFT_STATE_MAX, MCF_BUTTON_STATE_MAX);
    switch (status){
        case I_DUMP:
           for (int button = 0; button < MCF_BUTTON_STATE_MAX; ++button) {
                AttributeNode an;
                an.set_node_name("color");
                an.set_attr_name("button");
                an.set_attr_value(str_button_state[button]);

                const McfColor& c = cur.shadowColor[0][button];
                _set_content_color(an, c);

                an.make_attribute_node(node);
            }
            break;
        case J_DUMP:
           for (int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift) {
                AttributeNode an;
                an.set_node_name("color");
                an.set_attr_name("shift");
                an.set_attr_value(str_shift_state[shift]);

                const McfColor& c = cur.shadowColor[shift][0];
                _set_content_color(an, c);

                an.make_attribute_node(node);
            }
            break;
        case BOTH_DUMP:
            {
                AttributeNode an;
                an.set_node_name("color");

                const McfColor& c = cur.shadowColor[0][0];
                _set_content_color(an, c);

                an.make_attribute_node(node);
            }
            break;
        case NO_DUMP:
            for(int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift){
                for(int button = 0; button < MCF_BUTTON_STATE_MAX; ++button){
                    AttributeNode an;
                    an.set_node_name("color");

                    an.set_attr_name("shift");
                    an.set_attr_name("button");

                    an.set_attr_value(str_shift_state[shift]);
                    an.set_attr_value(str_button_state[button]);

                    const McfColor& c = cur.shadowColor[shift][button];
                    _set_content_color(an, c);

                    an.make_attribute_node(node);
                }
            }
            break;
        default:
            break;
    }
}

