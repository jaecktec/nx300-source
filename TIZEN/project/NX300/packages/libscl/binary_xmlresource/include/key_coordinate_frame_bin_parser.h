/**
 * Layout Bin parser
 */

#ifndef __KEY_COORDINATE_FRAME_BIN_PARSER__H__
#define __KEY_COORDINATE_FRAME_BIN_PARSER__H__
#include "sclres_type.h"
#include "iparserinfo_provider.h"
#include <vector>
#include "string_collector.h"
#include "file_storage_impl.h"
#include "_auto_metadata.h"
class Key_coordinate_frame_bin_Parser {
    public:
        static Key_coordinate_frame_bin_Parser *get_instance();
    void init(const FileStorage& storage, int, int, IParserInfo_Provider*);
    ~Key_coordinate_frame_bin_Parser();

    PSclLayoutKeyCoordinatePointerTable get_key_coordinate_pointer_frame();
    void load(int);
    bool loaded(int);
    void unload();
    private:
    Key_coordinate_frame_bin_Parser();
    void parsing_key_coordinate_frame();
    void decode_key_coordinate_record(FileStorage& storage, const PSclLayoutKeyCoordinate cur, const Key_coordinate_record_width&);

    private:
        static Key_coordinate_frame_bin_Parser *m_instance;
        SclLayoutKeyCoordinate* m_key_coordinate_pointer_frame[MAX_SCL_LAYOUT][MAX_KEY];

        IParserInfo_Provider *parserInfoProvider;
        StringCollector m_string_collector;
        FileStorage m_storage;
    private:
    class DestructHelper {
        public:
        ~DestructHelper() {
            if (Key_coordinate_frame_bin_Parser::m_instance != NULL)
                delete m_instance;
        }
    };
    static DestructHelper des;
};


#endif
