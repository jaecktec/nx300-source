#include "modifier_decoration_bin_parser.h"
#include <memory.h>
#include "put_record.h"

Modifier_decoration_bin_Parser* Modifier_decoration_bin_Parser::m_instance = NULL;

Modifier_decoration_bin_Parser::Modifier_decoration_bin_Parser() {
    memset(m_modifier_decoration_table, 0x00, sizeof(SclModifierDecoration) * MAX_SCL_MODIFIER_DECORATION_NUM);
}

Modifier_decoration_bin_Parser::~Modifier_decoration_bin_Parser() {
}

Modifier_decoration_bin_Parser* Modifier_decoration_bin_Parser::get_instance() {
    if (m_instance == NULL) {
        m_instance = new Modifier_decoration_bin_Parser();
    }
    return m_instance;
}
void Modifier_decoration_bin_Parser::init(const FileStorage& storage, int offset, int size, IParserInfo_Provider* parserInfoProvider) {
    m_storage.setStringProvider(parserInfoProvider);
    m_storage.getStorage(storage, offset, size);
    this->parserInfoProvider = parserInfoProvider;

    parsing_modifier_decoration_table();
}

//recompute_layout will change the table
PSclModifierDecoration Modifier_decoration_bin_Parser::get_modifier_decoration_table() {
    return m_modifier_decoration_table;
}

void Modifier_decoration_bin_Parser::parsing_modifier_decoration_table() {
    PSclModifierDecoration cur = m_modifier_decoration_table;

    Modifier_decoration_width record_width;
    set_modifier_decoration_width(*parserInfoProvider, record_width);

    // skip data_size
    m_storage.advance(8);

    int size = m_storage.get<sint_t>(4);
    for (int i = 0; i < size; ++i) {
        cur->valid = (sclboolean)true;
        m_storage.get<sint_t>(record_width.extract_background);
        m_storage.getString(&(cur->name), record_width.name, m_string_collector);
        for (int m = 0; m < DISPLAYMODE_MAX; ++m) {
            for (int n = 0; n < KEY_MODIFIER_MAX; ++n) {
                m_storage.getString(&(cur->bg_image_path[m][n]), record_width.bg_image_path, m_string_collector);
            }
        }

        cur++;
    }
#ifdef __SCL_TXT_DEBUG
    put_modifier_decoration(DECODE, m_modifier_decoration_table);
#endif
}

const int
Modifier_decoration_bin_Parser::get_modifier_decoration_id( const char *name )
{
    if (name == NULL) return -1;

    for(int i = 0; i < MAX_SCL_MODIFIER_DECORATION_NUM; ++i) {
        if ( m_modifier_decoration_table[i].name) {
            if ( 0 == strcmp(m_modifier_decoration_table[i].name, name) ) {
                return i;
            }
        }
    }

    return -1;
}

