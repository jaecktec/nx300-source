#ifndef __SCLRES_MANAGER__
#define __SCLRES_MANAGER__
#include "sclres.h"
#include <vector>
#include <string>
typedef std::vector<sclres::SclRes> SclResTable;

//Proxy Pattern, m_cur is the proxy
class SclResParserManager{
    public:
        ~SclResParserManager();
        static SclResParserManager* get_instance();

    public:
    void init(const SCLParserType parser_type, const char *entry_filepath);

    /* These functions are for dynamic (lazy) loading layouts */
    void load(int layout_id);
    void unload();
    bool loaded(int layout_id);

    PSclInputModeConfigure get_input_mode_configure_table();
    PSclLayout get_layout_table();
    PSclLayoutKeyCoordinatePointerTable get_key_coordinate_pointer_frame();
    PSclModifierDecoration get_modifier_decoration_table();
    PSclLabelPropertiesTable get_label_properties_frame();
    PSclDefaultConfigure get_default_configure();
    PSclAutoPopupConfigure get_autopopup_configure();
    PSclMagnifierWndConfigure get_magnifier_configure();

    const char* get_resource_directory();
    const int get_inputmode_id(const char* name);
    const char* get_inputmode_name(const int id);
    const int get_inputmode_size();
    const int get_layout_size();
    const int get_layout_id(const char *name);
    const int get_labelproperty_size();
    const int get_modifier_decoration_id(const char *name);
    const bool get_nine_patch_info(const char *filename, SclNinePatchInfo *info);

    const char* name();
    void destroy();
    
    private:
        SclResParserManager();
        static SclResParserManager* m_instance;
        sclres::SclRes* m_cur;

    private:
    class DestructHelper {
        public:
        ~DestructHelper() {
            if (SclResParserManager::m_instance != NULL)
                delete m_instance;
        }
    };
    static DestructHelper des;
};

#endif
