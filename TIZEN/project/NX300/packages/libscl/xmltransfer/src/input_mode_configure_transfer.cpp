#include "input_mode_configure_transfer.h"
#include<libxml/parser.h>
#include<libxml/tree.h>
#include "mcfresource.h"
#include "mcfresourcekeys.h"
#include "mcfresource.h"
#include "mcfresourcekeys.h"
#include <stdlib.h>
#include <assert.h>
#include "trans_res.h"
#include <string>
using namespace std;

static void make_input_mode_configure_record(xmlNodePtr p_node, const McfInputModeConfigure& cur);
static void make_input_mode_popup_configure_record(xmlNodePtr p_node, const McfInputModePopupConfigure& cur);

template <class T>
static void
make_layouts(xmlNodePtr p_node, const T& cur){
    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"layouts");
    xmlAddChild(p_node, node);

    //portrait
    {
        string str = "";
        {
            int keyset = get_keyset(cur.layoutId[0]);
            if (keyset == -1){
                fprintf(log_fp, "keyset is %d\n", keyset);
                fprintf(log_fp, "portrait layout for input mode configure not find.\n");
            }
            if (keyset != -1){
                str = keyset_name_list[keyset];
                str += ".xml";
            }
        }

        if (str != ""){
            AttributeNode an;
            an.set_node_name("portrait");
            an.set_context_value(str.c_str());
            an.make_attribute_node(node);
        }
    }
    {
        string str = "";
        {
            int keyset = get_keyset(cur.layoutId[1]);
            if (keyset == -1){
                fprintf(log_fp, "keyset is %d\n", keyset);
                fprintf(log_fp, "portrait layout for input mode configure not find.\n");
            }
            if (keyset != -1){
                str = keyset_name_list[keyset];
                str += ".xml";
            }
        }
        if (str != ""){
            AttributeNode an;
            an.set_node_name("landscape");
            an.set_context_value(str.c_str());
            an.make_attribute_node(node);
        }
    }
}
// RESOURCE_KEYS_TOXML
int Input_mode_configure_toXML(){
    char file_path[128] = {0};
    get_file_full_path(file_path, "input_mode_configure");
    printf("Create %s begin\n", file_path);

    xmlDocPtr doc = xmlNewDoc(BAD_CAST"1.0");
    xmlNodePtr root_node = xmlNewNode(NULL,BAD_CAST"input_mode_table");

    //
    xmlDocSetRootElement(doc,root_node);

    int max_input_mode = sizeof(inputmode_name_list)/sizeof(const char*);
    if (max_input_mode != MAX_INPUT_MODE){
        fprintf(log_fp, " Error, input mode array,Please edit the inputmode_name_list array in trans_res.h file according to the latest res.\n");
        exit(0);
    }

    // input mode configure
    for (int i = 0; i < max_input_mode; ++i){
        make_input_mode_configure_record(root_node, mcf_input_mode_configure[i]);
    }

    // input mode POPUP configure
    for (int i = 0; i < MAX_INPUT_MODE_POPUP; ++i){
        make_input_mode_popup_configure_record(root_node, mcf_input_mode_popup_configure[i]);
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

static void make_input_mode_configure_record(xmlNodePtr p_node, const McfInputModeConfigure& cur){
    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"mode");
    xmlAddChild(p_node, node);

    //name
    xmlNewProp(node, BAD_CAST"name", BAD_CAST(cur.name));

    // no use of style
    /*{
        string style = "base";
        if (cur.style == LAYOUT_STYLE_BASE){
            style = "base";
        }
        else if (cur.style == LAYOUT_STYLE_POPUP){
            style = "popup";
        }
        else if (cur.style == LAYOUT_STYLE_POPUP_GRAB){
            style = "popup_grab";
        }
        xmlNewProp(node, BAD_CAST"style", BAD_CAST(style));
    }*/
    /*{
        string str = "false";
        if (cur.fUseRotation){
            str = "true";
        }
        xmlNewProp(node, BAD_CAST"rotation", BAD_CAST(str));
    }*/


    // input mode configure --> below is for popup input mode configure
    // default value
    xmlNewProp(node, BAD_CAST"virtual_window", BAD_CAST("false"));
    xmlNewProp(node, BAD_CAST"dim_window", BAD_CAST("false"));
    xmlNewProp(node, BAD_CAST"timeout", BAD_CAST("0"));

    make_layouts(node, cur);
}
static void
make_input_mode_popup_configure_record(xmlNodePtr p_node,
                                        const McfInputModePopupConfigure& cur){
    xmlNodePtr node = xmlNewNode(NULL, BAD_CAST"mode");
    xmlAddChild(p_node, node);

    //name
    xmlNewProp(node, BAD_CAST"name", BAD_CAST(cur.name));

    // no use of style
    /*{
        string style = "base";
        if (cur.style == LAYOUT_STYLE_BASE){
            style = "base";
        }
        else if (cur.style == LAYOUT_STYLE_POPUP){
            style = "popup";
        }
        else if (cur.style == LAYOUT_STYLE_POPUP_GRAB){
            style = "popup_grab";
        }
        xmlNewProp(node, BAD_CAST"style", BAD_CAST(style));
    }*/
    /*{
        string str = "false";
        if (cur.fUseRotation){
            str = "true";
        }
        xmlNewProp(node, BAD_CAST"rotation", BAD_CAST(str));
    }*/

    {
        string str = "true";
        if (cur.fUseWindow){
            // fUseWindow is true, means virtual_window is false
            str = "false";
        }
        xmlNewProp(node, BAD_CAST"virtual_window", BAD_CAST(str.c_str()));
    }

    {
        string str = "false";
        if (cur.fUseDimWindow){
            str = "true";
        }
        xmlNewProp(node, BAD_CAST"dim_window", BAD_CAST(str.c_str()));
    }

    {
        char p[10] = {0};

        // the fTimeout is int value here
        sprintf(p, "%d", cur.fTimeout);
        xmlNewProp(node, BAD_CAST"timeout", BAD_CAST(p));
    }

    make_layouts(node, cur);
}


