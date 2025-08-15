#ifndef __Magnifier_Configure_Bin_Parser__H__
#define __Magnifier_Configure_Bin_Parser__H__
#include "sclres_type.h"
#include "string_collector.h"
#include "iparserinfo_provider.h"
#include "file_storage_impl.h"
#include "_auto_metadata.h"

class Magnifier_Configure_Bin_Parser {
public:
    ~Magnifier_Configure_Bin_Parser();
    static Magnifier_Configure_Bin_Parser *get_instance();
    void init(const FileStorage& storage, int, int, IParserInfo_Provider*);

    PSclMagnifierWndConfigure get_magnifier_configure();


    //These private methods for parsing
private:
    Magnifier_Configure_Bin_Parser();
    void parsing_magnifier_configure();

private:
    static Magnifier_Configure_Bin_Parser *m_instance;
    SclMagnifierWndConfigure m_magnifier_configure;
    StringCollector m_string_collector;
    FileStorage m_storage;
    IParserInfo_Provider* parserInfoProvider;

private:
    class DestructHelper {
    public:
        ~DestructHelper() {
            if (Magnifier_Configure_Bin_Parser::m_instance != NULL)
                delete m_instance;
        }
    };
    static DestructHelper des;
};


#endif
