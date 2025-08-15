#include "layout_transfer.h"
#include "mcfresource.h"
#include "mcfresourcekeys.h"
#include <stdlib.h>
#include <assert.h>
#include<libxml/parser.h>
#include<libxml/tree.h>
#include "trans_res.h"

typedef struct row_default{
    int x;
    int y;
    int key_width;
    int key_height;
    const char* sub_layout;
}row_default_t;

static int Layout_toXML(const char*, int);
static void make_layout(xmlNodePtr, const McfLayout*,
                            const McfLayoutKeyConfigure*,
                            const McfLayoutKeyProperties*,
                            const McfLayoutKeyCoordination*);

static void make_row_record(xmlNodePtr p_node,
        const McfLayoutKeyConfigure* cfg_tbl,
        const McfLayoutKeyProperties* prop_tbl,
        const McfLayoutKeyCoordination* coor_tbl);

static void make_key_record(xmlNodePtr,
                            const McfLayoutKeyConfigure&,
                            const McfLayoutKeyProperties&,
                            const McfLayoutKeyCoordination&,
                            const row_default_t&);

//////////////////////////////////////////
static void make_imgpath_record(xmlNodePtr p_node,
                            const McfLayout& cur);
static void make_grab_area(xmlNodePtr p_node, const McfLayout layout_rec);

///////////////////////////////////////////
static void make_popup_input_mode_record(xmlNodePtr curNode,
                                            const McfLayoutKeyConfigure&);

///////////////////////////////////////////
static void make_key_property_record(xmlNodePtr,
                                        const McfLayoutKeyProperties&);
static void make_label_record(xmlNodePtr,
                                const McfLayoutKeyProperties& cur);
static void make_label_image_path(xmlNodePtr,
                                    const McfLayoutKeyProperties& cur);
static void make_background_image_path(xmlNodePtr,
                                        const McfLayoutKeyProperties& cur);
static int make_key_value(xmlNodePtr,
                            const McfLayoutKeyProperties& cur);
static void make_key_event(xmlNodePtr,
                            const McfLayoutKeyProperties& cur);
static void make_autopopup_keys_record(xmlNodePtr,
                                        const McfLayoutKeyProperties& cur);
static void make_autopopup_key_values_record(xmlNodePtr,
                                                const McfLayoutKeyProperties& cur);
static void make_autopopup_key_events_record(xmlNodePtr,
                                                const McfLayoutKeyProperties& cur);
static void make_autopopup_key_labels_record(xmlNodePtr,
                                                const McfLayoutKeyProperties& cur);
static void get_file_path(char* destPath,
                            const char* base_path,
                            const char* keyset_name);

///////////////////////////////////////////
static void make_key_coordinate_record(xmlNodePtr p_node,
                                        const McfLayoutKeyCoordination&);

//////////////////////////////////////////
static int
Layout_toXML(const char* file_path, int keyset){

    xmlDocPtr doc = xmlNewDoc(BAD_CAST"1.0");
    xmlNodePtr root_node = xmlNewNode(NULL, BAD_CAST"layout");

    xmlDocSetRootElement(doc, root_node);
    const McfLayoutKeyConfigure *cfg_tbl = mcf_layout_key_configure[keyset];
    const McfLayoutKeyProperties *prop_tbl = mcf_layout_key_properties[keyset];

    int layout = get_layout(keyset);

    const McfLayoutKeyCoordination* coor_tbl = NULL;
    const McfLayout* playout_rec = NULL;

    if (layout == -1){
        fprintf(log_fp, "Warning: layout not find for keyset %d\n", keyset);
        xmlFreeDoc(doc);
        return -1;
    }
    if (layout != -1){
        coor_tbl = mcf_layout_key_coordinate[layout];
        playout_rec = &(mcf_layout[layout]);
        make_layout(root_node, playout_rec, cfg_tbl, prop_tbl, coor_tbl);
    }

    int nRel = xmlSaveFile(file_path, doc);
    if (nRel != -1)
    {
        printf("xml created, total %d bytes\n", nRel);
    }else{
        printf("failed.\n");
    }
    xmlFreeDoc(doc);
    return 1;

}


int
Layouts_toXML(){
    for(int keyset = 0; keyset < MAX_KEYSET; ++keyset){
        if(keyset_name_list[keyset] == NULL) break;
        char filePath[128] = {0};
        get_file_full_path(filePath, "layout", keyset);
        Layout_toXML(filePath, keyset);
    }
}

static void
make_layout(xmlNodePtr p_node,
        const McfLayout* p_layout,
        const McfLayoutKeyConfigure* cfg_tbl,
        const McfLayoutKeyProperties* prop_tbl,
        const McfLayoutKeyCoordination* coor_tbl){
    if (p_layout == NULL){
        printf("p_layout is NULL\n");
        fprintf(log_fp, "Error: %s\n",  "p_layout is NULL\n");
        exit(1);
    }
    McfLayout layout_rec = *p_layout;

    // direction
    set_str_prop(p_node, "direction", layout_rec.displayType, str_display_type);

    // layout geometry
    // TODO check if we need attribute x, y
    // set_int_prop(p_node, "row_spacing", layout_rec.x);
    //set_int_prop(p_node, "y_coordinate", layout_rec.y);
    set_int_prop(p_node, "width", layout_rec.width);
    set_int_prop(p_node, "height", layout_rec.height);

    // name
    // TODO check if the layout file name is the same with this value
    set_str_prop(p_node, "name", layout_rec.name);

    // style
    set_str_prop(p_node, "style", layout_rec.style, str_layout_style, 0);

    // magnifier
    set_bool_prop(p_node, "magnifier", layout_rec.fUseMagnifierWnd, false);

    // part_background
    set_bool_prop(p_node, "part_background", layout_rec.fExtractBG, false);

    // sw_button
    set_bool_prop(p_node, "sw_button", layout_rec.fUseSWBtn, false);

    // use_SW_background
    set_bool_prop(p_node, "sw_background", layout_rec.fUseSWbg, false);

    // background node
    make_imgpath_record(p_node, layout_rec);

    // TODO
    // add default
    // 1) vibe_style 2) sound_style 3) label_name 4) key_width 5) key_height
    // 6) key_spacing 7) row_spacing 8) modifier_decoration_id
    // 9) key_background

    // BELOW are need?

    // use_zoom_window
    // set_bool_prop(p_node, "use_zoom_window", layout_rec.fUseZoomWnd);

    // linked_layout_id
    // set_int_prop(p_node, "linked_layout_id", layout_rec.linkedLayoutId);

    // TODO
    // row node
    make_row_record(p_node, cfg_tbl, prop_tbl, coor_tbl);

    make_grab_area(p_node, layout_rec);
}

static void
make_grab_area(xmlNodePtr p_node, const McfLayout layout_rec){
    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"grab_area");
    xmlAddChild(p_node, node);

    int left = layout_rec.addGrabLeft;
    int right = layout_rec.addGrabRight;
    int top = layout_rec.addGrabTop;
    int bottom = layout_rec.addGrabBottom;

    {
        AttributeNode an;
        an.set_node_name("left");
        an.set_int_context(left);
        an.make_attribute_node(node);
    }
    {
        AttributeNode an;
        an.set_node_name("right");
        an.set_int_context(right);
        an.make_attribute_node(node);
    }
    {
        AttributeNode an;
        an.set_node_name("top");
        an.set_int_context(top);
        an.make_attribute_node(node);
    }
    {
        AttributeNode an;
        an.set_node_name("bottom");
        an.set_int_context(bottom);
        an.make_attribute_node(node);
    }
}

static void
make_row_record(xmlNodePtr p_node,
        const McfLayoutKeyConfigure* cfg_tbl,
        const McfLayoutKeyProperties* prop_tbl,
        const McfLayoutKeyCoordination* coor_tbl){
    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"row");
    xmlAddChild(p_node, node);

    // SET ROW DEFAULT VALUE
    const McfLayoutKeyCoordination& first_coor_rec = coor_tbl[0];
    // Regrads the first record as the default
    // TODO row attribute
    // 1) "x" 2) "y" 3) key_width 4) key_height, 5) sub_layout
    row_default_t row_def;
    {
        row_def.x = first_coor_rec.x;
        row_def.y = first_coor_rec.y;
        row_def.key_width = first_coor_rec.width;
        row_def.key_height = first_coor_rec.height;

        set_int_prop(node, "x", row_def.x);
        set_int_prop(node, "y", row_def.y);
        set_int_prop(node, "key_width", row_def.key_width);
        set_int_prop(node, "key_height", row_def.key_height);
    }
    // TODO there must sub_layout
    // HERE, Regards the first coor rec's subLayoutID as the default row sublayout id
    {
        int sub_layout = first_coor_rec.subLayoutID;
        int keyset = get_keyset(sub_layout);
        if (keyset >= 0)
        row_def.sub_layout = keyset_name_list[keyset];
        set_str_prop(node, "sub_layout", keyset, keyset_name_list, -1);
    }

    /////////////////////////////////////////////////////////////

    for(int key = 0; key < MAX_KEY; ++key){
        const McfLayoutKeyConfigure& cfg_rec = cfg_tbl[key];
        const McfLayoutKeyProperties& prop_rec = prop_tbl[key];
        const McfLayoutKeyCoordination& coor_rec = coor_tbl[key];
        if(cfg_rec.fValid == (mcfboolean)NOT_USED)
        {
            break;
        }
        make_key_record(node, cfg_rec, prop_rec, coor_rec, row_def);
    }

}

static void
make_key_record(xmlNodePtr  p_node,
        const McfLayoutKeyConfigure& cfg_rec,
        const McfLayoutKeyProperties& prop_rec,
        const McfLayoutKeyCoordination& coor_rec,
        const row_default_t& row_def){
    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"key");
    xmlAddChild(p_node, node);

    // fvalid

    // customid FIXME
    set_str_prop(node, "customid", cfg_rec.customID, str_key, NOT_USED);

    // button_type
    set_str_prop(node, "button_type", cfg_rec.buttonType, str_button_type);

    // key type
    set_str_prop(node, "key_type", cfg_rec.keyType, str_key_type);

    // popup type
    set_str_prop(node, "popup_type", cfg_rec.popupType, str_popup_type);

    // magnifier, FIXME it is named "magnifier" in layout attribute
    set_bool_prop(node, "use_magnifier", cfg_rec.fUseMagnifier);

    // longkey_magnifier
    set_bool_prop(node, "longkey_magnifier", cfg_rec.fUseLongKeyMagnifier);

    // FIXME check vibestyle and soundstyle is correct
    // vibe style
    set_int_prop(node, "vibe_style", cfg_rec.vibeStyle);

    // sound style
    set_int_prop(node, "sound_style", cfg_rec.vibeStyle);

    // is_side_button
    set_bool_prop(node, "is_side_button", cfg_rec.fIsSideButton, false);

    set_int_prop(node, "x", coor_rec.x);
    set_int_prop(node, "y", coor_rec.y);
    set_int_prop(node, "width", coor_rec.width, row_def.key_width);
    set_int_prop(node, "height", coor_rec.height, row_def.key_height);

    set_int_prop(node, "add_hit_left", coor_rec.addHitLeft, 0);
    set_int_prop(node, "add_hit_right", coor_rec.addHitRight, 0);
    set_int_prop(node, "add_hit_top", coor_rec.addHitTop, 0);
    set_int_prop(node, "add_hit_bottom", coor_rec.addHitBottom, 0);

    set_int_prop(node, "popup_offset_x", coor_rec.popXOffset, 0);
    set_int_prop(node, "popup_offset_y", coor_rec.popYOffset, 0);

    set_int_prop(node, "popup_image_x", coor_rec.popImageX, 0);
    set_int_prop(node, "popup_image_y", coor_rec.popImageY, 0);

    set_str_prop(node, "long_key_value", prop_rec.longKeyValue);

    set_int_dex_prop(node, "long_key_event", prop_rec.longKeyEvent);

    set_bool_prop(node, "use_repeat_key", prop_rec.useRepeatKey, false);

    // FIXME the name should be changed
    set_bool_prop(node, "donot_close_popup", prop_rec.dontClosePopup, false);
    set_str_prop(node, "extra_option", prop_rec.extraOption, str_extra_option);
    set_str_prop(node, "multitouch_type", prop_rec.multitouchType, str_multitouch_type);

    // FIXME regards the id as the label_name
    // label_name
    {
        char temp[128] = {0};
        sprintf(temp, "%s%d", "label_name_", prop_rec.labelPropId);
        set_str_prop(node, "label_name", temp);
    }

    // modifier_decoration_id
    {
        char temp[128] = {0};
        sprintf(temp, "%s%d", "modifier_decoration_name_", prop_rec.modifierDecorationId);
        set_str_prop(node, "modifier_decoration_id", temp);
    }
    //////////////////////////////
    make_label_record(node, prop_rec);
    make_popup_input_mode_record(node, cfg_rec);

    make_label_image_path(node, prop_rec);
    make_background_image_path(node, prop_rec);

    int key_value_ret = make_key_value(node, prop_rec);
    if (key_value_ret == 5){
        // key_event for control already made
    }
    else if (cfg_rec.keyType == KEY_TYPE_CHAR && prop_rec.keyEvent[0][0] <= 127) {
        //
    }else {
        make_key_event(node, prop_rec);
    }

    make_autopopup_keys_record(node, prop_rec);

    ////////////////
    // FIXME skip below attribute??
    // set_int_prop(node, "sub_layout_id", coor_rec.subLayoutID);
    // set_int_prop(node, "label_count", prop_rec.labelCnt);
    // set_bool_prop(node, "enable", cfg_rec.fEnable);
    // set_int_prop(node, "key_value_count", prop_rec.keyValueCnt);

    ///////////////////////////////////////////////

}

// This is for layout imgpath
void
make_imgpath_record(xmlNodePtr p_node, const McfLayout& cur){
    if ( 0 == is_empty_string_record(cur.imgPath, MCF_BUTTON_STATE_MAX))
        return;

    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"image_path");
    xmlAddChild(p_node, node);

    {
        AttributeNode an;
        an.set_node_name("button_normal");
        an.set_context_value(cur.imgPath[BUTTON_STATE_NORMAL]);
        an.make_attribute_node(node);
    }

    {
        AttributeNode an;
        an.set_node_name("button_pressed");
        an.set_context_value(cur.imgPath[BUTTON_STATE_PRESSED]);
        an.make_attribute_node(node);
    }

    {
        AttributeNode an;
        an.set_node_name("button_disabled");
        an.set_context_value(cur.imgPath[BUTTON_STATE_DISABLED]);
        an.make_attribute_node(node);
    }
}

void
make_popup_input_mode_record(xmlNodePtr p_node, const McfLayoutKeyConfigure& cur){
    if ( 0 == is_empty_value_record(cur.popupInputMode, MCF_DRAG_STATE_MAX, NOT_USED)) return;
    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"popup_input_mode_record");
    xmlAddChild(p_node, node);

    for(int drag_state = 0; drag_state < MCF_DRAG_STATE_MAX; ++drag_state){
        AttributeNode an;
        an.set_node_name("popup_input_mode");

        an.set_attr_name("drag_state");
        an.set_attr_value(str_drag_state[drag_state]);
        an.set_int_attr_value(cur.popupInputMode[drag_state]);

        an.make_attribute_node(node, false);
    }
}

static inline bool is_one_char(char* p){
    if (p && 1 == strlen(p)){
        if ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z'))
        return true;
    }

    return false;
}

static void
make_label_record(xmlNodePtr p_node, const McfLayoutKeyProperties& cur){
    if ( 0 == is_empty_string_record(cur.label, MCF_SHIFT_STATE_MAX, cur.labelCnt)) return;

    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"label");
    xmlAddChild(p_node, node);

    int status = get_dump_flag(cur.label, MCF_SHIFT_STATE_MAX, cur.labelCnt);
    switch (status){
        case I_DUMP:
           for (int multi = 0; multi < cur.labelCnt; ++multi) {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_attr_name("multi");
                an.set_int_attr_value(multi);
                an.set_context_value(cur.label[0][multi]);
                an.make_attribute_node(node);
            }
            break;
        case J_DUMP:
            {
                // FIXME: assume that a char must have a upper char and loc upper char
                // FIXME: assume that shift_state of a char label only have 3 states
                bool b_one_char = is_one_char(cur.label[0][0]);
                if (b_one_char){
                    AttributeNode an;
                    an.set_node_name("rec");
                    an.set_attr_name("shift");
                    an.set_attr_value(str_shift_state[0]);
                    an.set_attr_name("auto_upper");
                    an.set_attr_value("true");
                    an.set_context_value(cur.label[0][0]);
                    an.make_attribute_node(node);
                }else{
                    for (int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift) {
                        AttributeNode an;
                        an.set_node_name("rec");
                        an.set_attr_name("shift");
                        an.set_attr_value(str_shift_state[shift]);
                        an.set_context_value(cur.label[shift][0]);
                        an.make_attribute_node(node);
                    }
                }
            }
                    break;
        case BOTH_DUMP:
            {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_context_value(cur.label[0][0]);
                an.make_attribute_node(node);
            }
            break;
        case NO_DUMP:
            for(int multi = 0; multi < cur.labelCnt; ++multi){
                // FIXME: assume that a char must have a upper char and loc upper char
                // FIXME: assume that shift_state of a char label only have 3 states
                bool b_one_char = is_one_char(cur.label[0][multi]);
                if (b_one_char){
                    AttributeNode an;
                    an.set_node_name("rec");
                    an.set_attr_name("shift");
                    an.set_attr_value(str_shift_state[0]);
                    an.set_attr_name("auto_upper");
                    an.set_attr_value("true");
                    an.set_context_value(cur.label[0][multi]);
                    an.make_attribute_node(node);
                }else{
                    for(int shift_state = 0; shift_state < MCF_SHIFT_STATE_MAX; ++shift_state){
                        AttributeNode an;
                        an.set_node_name("rec");

                        an.set_attr_name("shift");
                        an.set_attr_name("multi");

                        an.set_attr_value(str_shift_state[shift_state]);
                        an.set_int_attr_value(multi);

                        an.set_context_value(cur.label[shift_state][multi]);

                        an.make_attribute_node(node);
                    }
                }
            }
            break;
        default:
            break;
    }
}

static void
make_label_image_path(xmlNodePtr p_node, const McfLayoutKeyProperties& cur){
    if ( 0 == is_empty_string_record(cur.labelImgPath, MCF_SHIFT_STATE_MAX, MCF_BUTTON_STATE_MAX))
        return;

    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"label_img");
    xmlAddChild(p_node, node);

    int status = get_dump_flag(cur.labelImgPath, MCF_SHIFT_STATE_MAX, MCF_BUTTON_STATE_MAX);
    switch (status){
        case I_DUMP:
           for (int button = 0; button < MCF_BUTTON_STATE_MAX; ++button) {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_attr_name("button");
                an.set_attr_value(str_button_state[button]);
                an.set_context_value(cur.labelImgPath[0][button]);
                an.make_attribute_node(node);
            }
            break;
        case J_DUMP:
           for (int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift) {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_attr_name("shift");
                an.set_attr_value(str_shift_state[shift]);
                an.set_context_value(cur.labelImgPath[shift][0]);
                an.make_attribute_node(node);
            }
            break;
        case BOTH_DUMP:
            {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_context_value(cur.labelImgPath[0][0]);
                an.make_attribute_node(node);
            }
            break;
        case NO_DUMP:
            for(int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift){
                for(int button = 0; button < cur.labelCnt; ++button){
                    AttributeNode an;
                    an.set_node_name("rec");

                    an.set_attr_name("shift");
                    an.set_attr_name("button");

                    an.set_attr_value(str_shift_state[shift]);
                    an.set_attr_value(str_button_state[button]);

                    an.set_context_value(cur.labelImgPath[shift][button]);

                    an.make_attribute_node(node);
                }
            }
            break;
        default:
            break;
    }
}

static void
make_background_image_path(xmlNodePtr p_node, const McfLayoutKeyProperties& cur){
    if ( 0 == is_empty_string_record(cur.bgImgPath, MCF_SHIFT_STATE_MAX, MCF_BUTTON_STATE_MAX))
        return;

    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"background_image");
    xmlAddChild(p_node, node);

    int status = get_dump_flag(cur.bgImgPath, MCF_SHIFT_STATE_MAX, MCF_BUTTON_STATE_MAX);
    switch (status){
        case I_DUMP:
           for (int button = 0; button < MCF_BUTTON_STATE_MAX; ++button) {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_attr_name("button");
                an.set_attr_value(str_button_state[button]);
                an.set_context_value(cur.bgImgPath[0][button]);
                an.make_attribute_node(node);
            }
            break;
        case J_DUMP:
           for (int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift) {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_attr_name("shift");
                an.set_attr_value(str_shift_state[shift]);
                an.set_context_value(cur.bgImgPath[shift][0]);
                an.make_attribute_node(node);
            }
            break;
        case BOTH_DUMP:
            {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_context_value(cur.bgImgPath[0][0]);
                an.make_attribute_node(node);
            }
            break;
        case NO_DUMP:
            for(int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift){
                for(int button = 0; button < cur.labelCnt; ++button){
                    AttributeNode an;
                    an.set_node_name("rec");

                    an.set_attr_name("shift");
                    an.set_attr_name("button");

                    an.set_attr_value(str_shift_state[shift]);
                    an.set_attr_value(str_button_state[button]);

                    an.set_context_value(cur.bgImgPath[shift][button]);

                    an.make_attribute_node(node);
                }
            }
            break;
        default:
            break;
    }
}
static int
make_key_value(xmlNodePtr p_node, const McfLayoutKeyProperties& cur){
    if ( 0 == is_empty_string_record(cur.keyValue, MCF_SHIFT_STATE_MAX, cur.keyValueCnt)){
        if ( cur.keyEvent[0][0] == MVK_space || cur.keyEvent[0][0] == MVK_BackSpace ||
             cur.keyEvent[0][0] == MVK_Shift_L || cur.keyEvent[0][0] == MVK_Caps_Lock || cur.keyEvent[0][0] == 0x9005 ){
            xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"key_value");
            xmlAddChild(p_node, node);
            AttributeNode an;
            an.set_node_name("rec");
            an.set_int_dex_context(cur.keyEvent[0][0]);
            an.make_attribute_node(node);
            // 5 is temp use
            return 5;
        }
        return 0;
    }

    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"key_value");
    xmlAddChild(p_node, node);

    int status = get_dump_flag(cur.keyValue, MCF_SHIFT_STATE_MAX, cur.keyValueCnt);
    switch (status){
        case I_DUMP:
           for (int multichar_state = 0; multichar_state < cur.keyValueCnt; ++multichar_state) {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_attr_name("multichar_state");
                an.set_int_attr_value(multichar_state);
                an.set_context_value(cur.keyValue[0][multichar_state]);
                an.make_attribute_node(node);
            }
            break;
        case J_DUMP:
            {
                // FIXME: assume that a char must have a upper char and loc upper char
                // FIXME: assume that shift_state of a char label only have 3 states
                bool b_one_char = is_one_char(cur.keyValue[0][0]);
                if (b_one_char){
                    AttributeNode an;
                    an.set_node_name("rec");
                    an.set_attr_name("shift");
                    an.set_attr_value(str_shift_state[0]);
                    an.set_attr_name("auto_upper");
                    an.set_attr_value("true");
                    an.set_context_value(cur.keyValue[0][0]);
                    an.make_attribute_node(node);
                }else{
                    for (int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift) {
                        AttributeNode an;
                        an.set_node_name("rec");
                        an.set_attr_name("shift");
                        an.set_attr_value(str_shift_state[shift]);
                        an.set_context_value(cur.keyValue[shift][0]);
                        an.make_attribute_node(node);
                    }
                }
            }
            break;
        case BOTH_DUMP:
            {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_context_value(cur.keyValue[0][0]);
                an.make_attribute_node(node);
            }
            break;
        case NO_DUMP:
            for(int multichar_state = 0; multichar_state < cur.keyValueCnt; ++multichar_state){
                // FIXME: assume that a char must have a upper char and loc upper char
                // FIXME: assume that shift_state of a char label only have 3 states
                bool b_one_char = is_one_char(cur.keyValue[0][multichar_state]);
                if (b_one_char){
                    AttributeNode an;
                    an.set_node_name("rec");
                    an.set_attr_name("shift");
                    an.set_attr_value(str_shift_state[0]);
                    an.set_attr_name("auto_upper");
                    an.set_attr_value("true");
                    an.set_context_value(cur.keyValue[0][multichar_state]);
                    an.make_attribute_node(node);
                }else{
                    for(int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift){
                        AttributeNode an;
                        an.set_node_name("rec");

                        an.set_attr_name("shift");
                        an.set_attr_name("multichar_state");

                        an.set_attr_value(str_shift_state[shift]);
                        an.set_int_attr_value(multichar_state);

                        an.set_context_value(cur.keyValue[shift][multichar_state]);

                        an.make_attribute_node(node);
                    }
                }
            }
            break;
        default:
            break;
    }
}
static void
make_key_event(xmlNodePtr p_node, const McfLayoutKeyProperties& cur){
    if ( 0 == is_empty_value_record(cur.keyEvent, MCF_SHIFT_STATE_MAX, cur.keyValueCnt, 0) ) return;

    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"key_event");
    xmlAddChild(p_node, node);

    int status = get_dump_flag(cur.keyEvent, MCF_SHIFT_STATE_MAX, cur.keyValueCnt);
    switch (status){
        case I_DUMP:
           for (int multichar_state = 0; multichar_state < cur.keyValueCnt; ++multichar_state) {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_attr_name("multichar_state");
                an.set_int_attr_value(multichar_state);
                an.set_int_dex_context(cur.keyEvent[0][multichar_state]);
                an.make_attribute_node(node);
            }
            break;
        case J_DUMP:
           for (int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift) {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_attr_name("shift");
                an.set_attr_value(str_shift_state[shift]);
                an.set_int_dex_context(cur.keyEvent[shift][0]);
                an.make_attribute_node(node);
            }
            break;
        case BOTH_DUMP:
            {
                AttributeNode an;
                an.set_node_name("rec");
                an.set_int_dex_context(cur.keyEvent[0][0]);
                an.make_attribute_node(node);
            }
            break;
        case NO_DUMP:
            for(int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift){
                for(int multichar_state = 0; multichar_state < cur.keyValueCnt; ++multichar_state){
                    AttributeNode an;
                    an.set_node_name("rec");

                    an.set_attr_name("shift");
                    an.set_attr_name("multichar_state");

                    an.set_attr_value(str_shift_state[shift]);
                    an.set_int_attr_value(multichar_state);

                    an.set_int_dex_context(cur.keyEvent[shift][multichar_state]);

                    an.make_attribute_node(node);
                }
            }
            break;
        default:
            break;
    }
}
static void
make_autopopup_keys_record(xmlNodePtr p_node, const McfLayoutKeyProperties& cur){
    // assume is autopopupKeyEvents is empty, labels and values are also empty
    if (cur.autopopupKeyEvents[0][0] == 0 && cur.autopopupKeyLabels[0][0] == NULL && cur.autopopupKeyValues[0][0] == NULL) return;
    if ( 0 == is_empty_value_record(cur.autopopupKeyEvents, MCF_SHIFT_STATE_MAX, MAX_SIZE_OF_AUTOPOPUP_STRING, 0) ) return;

    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"auto_popup_keys");
    xmlAddChild(p_node, node);

    make_autopopup_key_labels_record(node, cur);
    make_autopopup_key_events_record(node, cur);
    make_autopopup_key_values_record(node, cur);
}
static void
make_autopopup_key_labels_record(xmlNodePtr node, const McfLayoutKeyProperties& cur){

    if ( 0 == is_empty_string_record(cur.autopopupKeyLabels, MCF_SHIFT_STATE_MAX, MAX_SIZE_OF_AUTOPOPUP_STRING) ) return;
    int status = get_dump_flag(cur.autopopupKeyLabels, MCF_SHIFT_STATE_MAX, MAX_SIZE_OF_AUTOPOPUP_STRING);
    switch (status){
        case I_DUMP:
           for (int autopopup = 0; autopopup < MAX_SIZE_OF_AUTOPOPUP_STRING; ++autopopup) {
                AttributeNode an;
                an.set_node_name("label");
                an.set_attr_name("autopopup");
                an.set_int_attr_value(autopopup);
                an.set_context_value(cur.autopopupKeyLabels[0][autopopup]);
                an.make_attribute_node(node);
            }
            break;
        case J_DUMP:
           for (int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift) {
                AttributeNode an;
                an.set_node_name("label");
                an.set_attr_name("shift");
                an.set_attr_value(str_shift_state[shift]);
                an.set_context_value(cur.autopopupKeyLabels[shift][0]);
                an.make_attribute_node(node);
            }
            break;
        case BOTH_DUMP:
            {
                AttributeNode an;
                an.set_node_name("label");
                an.set_context_value(cur.autopopupKeyLabels[0][0]);
                an.make_attribute_node(node);
            }
            break;
        case NO_DUMP:
            for(int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift){
                for(int autopopup = 0; autopopup < MAX_SIZE_OF_AUTOPOPUP_STRING; ++autopopup){
                    AttributeNode an;
                    an.set_node_name("label");

                    an.set_attr_name("shift");
                    an.set_attr_name("autopopup");

                    an.set_attr_value(str_shift_state[shift]);
                    an.set_int_attr_value(autopopup);

                    an.set_context_value(cur.autopopupKeyLabels[shift][autopopup]);

                    an.make_attribute_node(node);
                }
            }
            break;
        default:
            break;
    }
}
static void
make_autopopup_key_events_record(xmlNodePtr node, const McfLayoutKeyProperties& cur){

    int status = get_dump_flag(cur.autopopupKeyEvents, MCF_SHIFT_STATE_MAX, MAX_SIZE_OF_AUTOPOPUP_STRING);
    switch (status){
        case I_DUMP:
           for (int autopopup = 0; autopopup < MAX_SIZE_OF_AUTOPOPUP_STRING; ++autopopup) {
                AttributeNode an;
                an.set_node_name("event");
                an.set_attr_name("autopopup");
                an.set_int_attr_value(autopopup);
                an.set_int_dex_context(cur.autopopupKeyEvents[0][autopopup]);
                an.make_attribute_node(node);
            }
            break;
        case J_DUMP:
           for (int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift) {
                AttributeNode an;
                an.set_node_name("event");
                an.set_attr_name("shift");
                an.set_attr_value(str_shift_state[shift]);
                an.set_int_dex_context(cur.autopopupKeyEvents[shift][0]);
                an.make_attribute_node(node);
            }
            break;
        case BOTH_DUMP:
            {
                AttributeNode an;
                an.set_node_name("event");
                an.set_int_dex_context(cur.autopopupKeyEvents[0][0]);
                an.make_attribute_node(node);
            }
            break;
        case NO_DUMP:
            for(int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift){
                for(int autopopup = 0; autopopup < MAX_SIZE_OF_AUTOPOPUP_STRING; ++autopopup){
                    AttributeNode an;
                    an.set_node_name("event");

                    an.set_attr_name("shift");
                    an.set_attr_name("autopopup");

                    an.set_attr_value(str_shift_state[shift]);
                    an.set_int_attr_value(autopopup);

                    // skip
                    if (cur.autopopupKeyEvents[shift][autopopup] == 0x0) continue;
                    an.set_int_dex_context(cur.autopopupKeyEvents[shift][autopopup]);

                    an.make_attribute_node(node);
                }
            }
            break;
        default:
            break;
    }
}
static void
make_autopopup_key_values_record(xmlNodePtr node, const McfLayoutKeyProperties& cur){

    int status = get_dump_flag(cur.autopopupKeyValues, MCF_SHIFT_STATE_MAX, MAX_SIZE_OF_AUTOPOPUP_STRING);
    switch (status){
        case I_DUMP:
           for (int autopopup = 0; autopopup < MAX_SIZE_OF_AUTOPOPUP_STRING; ++autopopup) {
                AttributeNode an;
                an.set_node_name("value");
                an.set_attr_name("autopopup");
                an.set_int_attr_value(autopopup);
                an.set_context_value(cur.autopopupKeyValues[0][autopopup]);
                an.make_attribute_node(node);
            }
            break;
        case J_DUMP:
           for (int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift) {
                AttributeNode an;
                an.set_node_name("value");
                an.set_attr_name("shift");
                an.set_attr_value(str_shift_state[shift]);
                an.set_context_value(cur.autopopupKeyValues[shift][0]);
                an.make_attribute_node(node);
            }
            break;
        case BOTH_DUMP:
            {
                AttributeNode an;
                an.set_node_name("value");
                an.set_context_value(cur.autopopupKeyValues[0][0]);
                an.make_attribute_node(node);
            }
            break;
        case NO_DUMP:
            for(int shift = 0; shift < MCF_SHIFT_STATE_MAX; ++shift){
                for(int autopopup = 0; autopopup < MAX_SIZE_OF_AUTOPOPUP_STRING; ++autopopup){
                    AttributeNode an;
                    an.set_node_name("value");

                    an.set_attr_name("shift");
                    an.set_attr_name("autopopup");

                    an.set_attr_value(str_shift_state[shift]);
                    an.set_int_attr_value(autopopup);

                    an.set_context_value(cur.autopopupKeyValues[shift][autopopup]);

                    an.make_attribute_node(node);
                }
            }
            break;
        default:
            break;
    }
}
