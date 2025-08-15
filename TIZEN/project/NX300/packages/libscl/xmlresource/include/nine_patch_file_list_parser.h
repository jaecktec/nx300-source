#ifndef __Nine_patch_file_list_Parser__H__
#define __Nine_patch_file_list_Parser__H__
#include <libxml/parser.h>
#include "sclres_type.h"

const int MAX_NINE_PATCH_FILE_LIST = 128;

class Nine_patch_file_list_Parser {
    public:
        ~Nine_patch_file_list_Parser();
        static Nine_patch_file_list_Parser *get_instance();
    void init();
    SclNinePatchInfo* get_nine_patch_list();
    bool get_nine_patch_info(const char *filename, SclNinePatchInfo *info);
    private:
    Nine_patch_file_list_Parser();
    void parsing_nine_patch_file_list();
    private:
        static Nine_patch_file_list_Parser *m_instance;
        SclNinePatchInfo m_nine_patch_file_list[MAX_NINE_PATCH_FILE_LIST];
        int m_size;
    private:
    class DestructHelper {
        public:
        ~DestructHelper() {
            if (Nine_patch_file_list_Parser::m_instance != NULL)
                delete m_instance;
        }
    };
    static DestructHelper des;
};


#endif
