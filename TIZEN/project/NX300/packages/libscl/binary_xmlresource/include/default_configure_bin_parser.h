#ifndef __DEFAULT_CONFIGURE_BIN_PARSER__H__
#define __DEFAULT_CONFIGURE_BIN_PARSER__H__
#include "sclres_type.h"
#include "string_collector.h"
#include "iparserinfo_provider.h"
#include "file_storage_impl.h"
#include "_auto_metadata.h"
class Default_Configure_Bin_Parser {
public:
    ~Default_Configure_Bin_Parser();
    static Default_Configure_Bin_Parser *get_instance();
    void init(const FileStorage& storage, int, int, IParserInfo_Provider*);

    PSclDefaultConfigure get_default_configure();


    //These private methods for parsing
private:
    Default_Configure_Bin_Parser();
    void parsing_default_configure();
    void decode_color(SclColor&, int width);
private:
    static Default_Configure_Bin_Parser *m_instance;
    SclDefaultConfigure m_default_configure;
    StringCollector m_string_collector;
    IParserInfo_Provider* parserInfoProvider;
    FileStorage m_storage;
private:
    class DestructHelper {
    public:
        ~DestructHelper() {
            if (Default_Configure_Bin_Parser::m_instance != NULL)
                delete m_instance;
        }
    };
    static DestructHelper des;
};


#endif
