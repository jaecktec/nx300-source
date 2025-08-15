#include "input_mode_configure_bin_parser.h"
#include "simple_debug.h"
#include "put_record.h"
using namespace std;
Input_Mode_Configure_Bin_Parser* Input_Mode_Configure_Bin_Parser::m_instance = NULL;

Input_Mode_Configure_Bin_Parser::Input_Mode_Configure_Bin_Parser() {
    m_inputmode_size = 0;
    memset(m_input_mode_configure_table, 0x00, sizeof(SclInputModeConfigure) * MAX_SCL_INPUT_MODE);
}

Input_Mode_Configure_Bin_Parser::~Input_Mode_Configure_Bin_Parser() {
}

Input_Mode_Configure_Bin_Parser* Input_Mode_Configure_Bin_Parser::get_instance() {
    if (m_instance == NULL) {
        m_instance = new Input_Mode_Configure_Bin_Parser();
    }
    return m_instance;
}

void Input_Mode_Configure_Bin_Parser::init(const FileStorage& storage, int offset, int size, IParserInfo_Provider* parserInfoProvider) {
    m_storage.setStringProvider(parserInfoProvider);
    m_storage.getStorage(storage, offset, size);
    this->parserInfoProvider = parserInfoProvider;
    parsing_input_mode_configure_table();
}

const int Input_Mode_Configure_Bin_Parser::get_inputmode_id(const char *name) {
    if (name == NULL) return -1;

    for(int i = 0; i < MAX_SCL_INPUT_MODE; ++i) {
        if ( m_input_mode_configure_table[i].name) {
            if ( 0 == strcmp(m_input_mode_configure_table[i].name, name) ) {
                return i;
            }
        }
    }

    return -1;
}

const char* Input_Mode_Configure_Bin_Parser::get_inputmode_name(const int id) {
    if (id >= 0 && id < MAX_SCL_INPUT_MODE) {
        return m_input_mode_configure_table[id].name;
    }

    return NULL;
}

const int Input_Mode_Configure_Bin_Parser::get_inputmode_size() {
    return m_inputmode_size;
}

void Input_Mode_Configure_Bin_Parser::parsing_input_mode_configure_table() {

    // skip data_size
    m_storage.advance(8);

    //rec_num
    m_inputmode_size = m_storage.get<sint_t>(4);

    Input_mode_configure_width record_width;
    set_input_mode_configure_width(*parserInfoProvider, record_width);

    PSclInputModeConfigure cur = m_input_mode_configure_table;

    for (int i = 0; i < m_inputmode_size; ++i) {
        //name
        m_storage.getString(&(cur->name), record_width.name, m_string_collector);
        //layout_portrait
        m_storage.getString(&(cur->layouts[0]), record_width.layout_portrait, m_string_collector);
        //layout_landscape
        m_storage.getString(&(cur->layouts[1]), record_width.layout_landscape, m_string_collector);
        //use_virtual_window
        cur->use_virtual_window = m_storage.get<sint_t>(record_width.use_virtual_window);
        //use_dim_window
        cur->use_dim_window = m_storage.get<sint_t>(record_width.use_dim_window);

        cur->timeout = m_storage.get<sint_t>(record_width.timeout);

        cur++;
    }

#ifdef __SCL_TXT_DEBUG
    put_input_mode_configure_table(DECODE, m_input_mode_configure_table);
#endif
}

PSclInputModeConfigure Input_Mode_Configure_Bin_Parser::get_input_mode_configure_table() {
    return m_input_mode_configure_table;
}

