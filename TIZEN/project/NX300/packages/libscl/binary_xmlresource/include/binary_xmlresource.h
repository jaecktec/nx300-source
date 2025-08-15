#ifndef __BIN_XMLRESOURCE__
#define __BIN_XMLRESOURCE__

#include <libxml/parser.h>
#include "input_mode_configure_bin_parser.h"
#include "layout_bin_parser.h"
#include "key_coordinate_frame_bin_parser.h"
#include "modifier_decoration_bin_parser.h"
#include "label_properties_bin_parser.h"
#include "default_configure_bin_parser.h"
#include "autopopup_configure_bin_parser.h"
#include "magnifier_configure_bin_parser.h"
#include "nine_patch_file_list_bin_parser.h"
#include "sclres.h"
struct info_t{
    int offset;
    int size;
};


enum{
    ALLDATA = 0,
    METADATA,
    INPUT_MODE_CONFIGURE,
    LAYOUT,
    KEY_COORDINATE_FRAME,
    LABEL_PROPERTIES_FRAME,
    MODIFIER_DECORATION,
    DEFAULT_CONFIGURE,
    AUTOPOPUP_CONFIGURE,
    MAGNIFIER_CONFIGURE,
    NINE_PATCH,
    STRING,
    MAX_DATATYPE
};
namespace binary_xmlresource{
class BinXmlResource: public sclres::SclRes{
    public:
    ~BinXmlResource();
    static BinXmlResource* get_instance();
    void init(const char *entry_filepath);

    /* These functions are for dynamic (lazy) loading layouts */
    void load(int layout_id);
    void unload();
    bool loaded(int layout_id);

    public:
    PSclInputModeConfigure get_input_mode_configure_table();
    PSclLayout get_layout_table();
    PSclLayoutKeyCoordinatePointerTable get_key_coordinate_pointer_frame();
    PSclModifierDecoration get_modifier_decoration_table();
    PSclLabelPropertiesTable get_label_properties_frame();
    PSclDefaultConfigure get_default_configure();
    PSclAutoPopupConfigure get_autopopup_configure();
    PSclMagnifierWndConfigure get_magnifier_configure();

    const int get_inputmode_id(const char *name);
    const char* get_inputmode_name(const int id);
    const int get_inputmode_size();
    const int get_layout_id(const char* name);
    const int get_layout_size();
    const int get_labelproperty_size();
    const int get_modifier_decoration_id(const char *name);
    const bool get_nine_patch_info(const char *filename, SclNinePatchInfo *info);

    const char* name() {
        return "binary_xmlparser";
    }

    void destroy();
    struct info_t info[MAX_DATATYPE];
    private:
    BinXmlResource();

    //should be the check function
    //check if the xml definition is correct
    private:
    static BinXmlResource* m_instance;

    Input_Mode_Configure_Bin_Parser *m_input_mode_configure_parser;
    Layout_Bin_Parser *m_layout_parser;
    Key_coordinate_frame_bin_Parser *m_key_coordinate_frame_parser;
    Modifier_decoration_bin_Parser *m_modifier_decoration_parser;
    Label_properties_bin_Parser *m_label_properties_parser;
    Default_Configure_Bin_Parser *m_default_configure_parser;
    AutoPopup_Configure_Bin_Parser *m_autopopup_configure_parser;
    Magnifier_Configure_Bin_Parser *m_magnifier_configure_parser;
    Nine_patch_file_list_bin_Parser *m_nine_patch_file_list_parser;

    private:
    class DestructHelper {
        public:
        ~DestructHelper() {
            if (BinXmlResource::m_instance != NULL)
            {
                delete m_instance;
                m_instance = NULL;
            }
        }
    };
    static DestructHelper des;
};
}

#endif

