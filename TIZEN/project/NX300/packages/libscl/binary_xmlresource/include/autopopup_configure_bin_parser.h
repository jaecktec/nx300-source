#ifndef __AutoPopup_Configure_Bin_Parser__H__
#define __AutoPopup_Configure_Bin_Parser__H__
#include "sclres_type.h"
#include "string_collector.h"
#include "iparserinfo_provider.h"
#include "file_storage_impl.h"
#include "_auto_metadata.h"

class AutoPopup_Configure_Bin_Parser {
public:
    ~AutoPopup_Configure_Bin_Parser();
    static AutoPopup_Configure_Bin_Parser *get_instance();
    void init(const FileStorage& storage, int, int, IParserInfo_Provider*);

    PSclAutoPopupConfigure get_autopopup_configure();

private:
    AutoPopup_Configure_Bin_Parser();
    void parsing_autopopup_configure();
    void decode_color(SclColor&, int width);
private:
    static AutoPopup_Configure_Bin_Parser *m_instance;
    SclAutoPopupConfigure m_autopopup_configure;
    StringCollector m_string_collector;
    FileStorage m_storage;
    IParserInfo_Provider* parserInfoProvider;
private:
    class DestructHelper {
    public:
        ~DestructHelper() {
            if (AutoPopup_Configure_Bin_Parser::m_instance != NULL)
                delete m_instance;
        }
    };
    static DestructHelper des;
};


#endif
