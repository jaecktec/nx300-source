/**
 * Input_mode_configure parser
 */

#ifndef __INPUT_MODE_BIN_PARSER__H__
#define __INPUT_MODE_BIN_PARSER__H__
#include <libxml/parser.h>
#include "sclres_type.h"
#include "iparserinfo_provider.h"
#include <vector>
#include "file_storage_impl.h"
#include "string_collector.h"
#include "_auto_metadata.h"

class Input_Mode_Configure_Bin_Parser {
    public:
        ~Input_Mode_Configure_Bin_Parser();
        static Input_Mode_Configure_Bin_Parser *get_instance();
    void init(const FileStorage&, int, int, IParserInfo_Provider* parserInfoProvider);
    PSclInputModeConfigure get_input_mode_configure_table();
    const int get_inputmode_id(const char *name);
    const char* get_inputmode_name(const int id);
    const int get_inputmode_size();

    void decode_string(FileStorage &storage, char** p, int width);

    //These private methods for parsing
    private:
    Input_Mode_Configure_Bin_Parser();
    void parsing_input_mode_configure_table();
    void set_input_mode_configure_default_record(const PSclInputModeConfigure);

    StringCollector m_string_collector;
    private:
        static Input_Mode_Configure_Bin_Parser *m_instance;
        int m_inputmode_size;
        SclInputModeConfigure m_input_mode_configure_table[MAX_SCL_INPUT_MODE];


        FileStorage m_storage;
        IParserInfo_Provider* parserInfoProvider;
};


#endif
