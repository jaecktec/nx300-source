#include "nine_patch_file_list_bin_parser.h"
#include <memory.h>
#include <assert.h>
#include "put_record.h"
Nine_patch_file_list_bin_Parser* Nine_patch_file_list_bin_Parser::m_instance = NULL;

Nine_patch_file_list_bin_Parser::Nine_patch_file_list_bin_Parser() {
    m_size = 0;
    memset(m_nine_patch_file_list, 0x00, sizeof(SclNinePatchInfo) * MAX_NINE_PATCH_FILE_LIST);
}

Nine_patch_file_list_bin_Parser::~Nine_patch_file_list_bin_Parser() {
    m_size = 0;
}
Nine_patch_file_list_bin_Parser* Nine_patch_file_list_bin_Parser::get_instance() {
    if (m_instance == NULL) {
        m_instance = new Nine_patch_file_list_bin_Parser();
    }
    return m_instance;
}
void Nine_patch_file_list_bin_Parser::init(const FileStorage& storage, int offset, int size, IParserInfo_Provider* parserInfoProvider) {
    m_storage.setStringProvider(parserInfoProvider);
    m_storage.getStorage(storage, offset, size);
    this->parserInfoProvider = parserInfoProvider;

    parsing_nine_patch_file_list();
}

void Nine_patch_file_list_bin_Parser::parsing_nine_patch_file_list() {

    Nine_patch_width record_width;
    set_nine_patch_width(*parserInfoProvider, record_width);

    // skip data_size
    m_storage.advance(8);

    SclNinePatchInfo* cur = m_nine_patch_file_list;
    m_size = m_storage.get<sint_t>(4);
    for (int i = 0; i < m_size; ++i) {
        char* temp = NULL;
        m_storage.getString(&(temp), record_width.image_path, m_string_collector);
        cur->image_path = (const char*)temp;

        cur->left = m_storage.get<sint_t>(record_width.left);
        cur->right = m_storage.get<sint_t>(record_width.right);
        cur->top = m_storage.get<sint_t>(record_width.top);
        cur->bottom = m_storage.get<sint_t>(record_width.bottom);
        cur++;
    }
#ifdef __SCL_TXT_DEBUG
    put_nine_patch_info(DECODE, m_nine_patch_file_list);
#endif
}

SclNinePatchInfo*
Nine_patch_file_list_bin_Parser::get_nine_patch_list() {
    return m_nine_patch_file_list;
}
bool
Nine_patch_file_list_bin_Parser::get_nine_patch_info(const char* filename, SclNinePatchInfo *info) {
    if (filename == NULL) return false;

    for(int i = 0; i < MAX_NINE_PATCH_FILE_LIST && i < m_size; ++i) {
        if ( m_nine_patch_file_list[i].image_path != NULL &&
            0 == strcmp(m_nine_patch_file_list[i].image_path, filename) ) {
                if (info) {
                    *info = m_nine_patch_file_list[i];
                }
            return true;
        }
    }

    return false;

}
