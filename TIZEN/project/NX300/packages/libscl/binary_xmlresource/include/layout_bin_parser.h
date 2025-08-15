/**
 * Layout Bin parser
 */

#ifndef __LAYOUT_BIN_PARSER__H__
#define __LAYOUT_BIN_PARSER__H__
#include "sclres_type.h"
#include "iparserinfo_provider.h"
#include <vector>
#include "string_collector.h"
#include "file_storage_impl.h"
#include "_auto_metadata.h"
class Layout_Bin_Parser {
    public:
        static Layout_Bin_Parser *get_instance();
    void init(const FileStorage& storage, int, int, IParserInfo_Provider*);

    void load(int layout_id);
    void unload();
    bool loaded(int layout_id);

    int get_layout_index(const char *name);
    int get_layout_size();
    PSclLayout get_layout_table();
    PSclLayoutKeyCoordinatePointerTable get_key_coordinate_pointer_frame();

    ~Layout_Bin_Parser();
    private:
    Layout_Bin_Parser();
    void parsing_layout_table();
    void decode_layout_record(SclLayout& cur, const Layout_width&);
    void decode_color(SclColor&, int width);

    private:
        static Layout_Bin_Parser *m_instance;
        int m_layout_size;
        SclLayout m_layout_table[MAX_SCL_LAYOUT];

        FileStorage m_storage;
        IParserInfo_Provider *parserInfoProvider;
        StringCollector m_string_collector;
    private:
    class DestructHelper {
        public:
        ~DestructHelper() {
            if (Layout_Bin_Parser::m_instance != NULL)
                delete m_instance;
        }
    };
    static DestructHelper des;
};


#endif
