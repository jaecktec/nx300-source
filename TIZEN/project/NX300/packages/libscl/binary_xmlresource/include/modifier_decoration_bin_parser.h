#ifndef __Modifier_decoration_bin_Parser__H__
#define __Modifier_decoration_bin_Parser__H__
#include <libxml/parser.h>
#include "sclres_type.h"
#include "iparserinfo_provider.h"
#include <vector>
#include "string_collector.h"
#include "file_storage_impl.h"
#include "_auto_metadata.h"

class Modifier_decoration_bin_Parser {
    public:
        ~Modifier_decoration_bin_Parser();
        static Modifier_decoration_bin_Parser *get_instance();
    void init(const FileStorage& storage, int, int, IParserInfo_Provider*);
    PSclModifierDecoration get_modifier_decoration_table();
    const int get_modifier_decoration_id(const char *name);
    private:
    Modifier_decoration_bin_Parser();
    void parsing_modifier_decoration_table();

    private:
        static Modifier_decoration_bin_Parser *m_instance;
        SclModifierDecoration m_modifier_decoration_table[MAX_SCL_MODIFIER_DECORATION_NUM];
        IParserInfo_Provider *parserInfoProvider;

        StringCollector m_string_collector;
        FileStorage m_storage;
    private:
    class DestructHelper {
        public:
        ~DestructHelper() {
            if (Modifier_decoration_bin_Parser::m_instance != NULL)
                delete m_instance;
        }
    };
    static DestructHelper des;
};


#endif
