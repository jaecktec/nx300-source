#ifndef __METADATA_BIN_PARSER_H__
#define __METADATA_BIN_PARSER_H__
#include "metadata.h"
#include "file_storage_impl.h"
#include "string_collector.h"
class Metadata_Bin_Parser{
    public:
        static const int FIELD_NUM_WIDTH = 2;
        Metadata_Bin_Parser(const FileStorage& storage, int, int);
        ~Metadata_Bin_Parser();
        const MetaData* get_metadata()const{
            return &metadata;
        }
    private:
        void parse();
        void decode_record(MetaData_Record& metadata_record);
        MetaData metadata;
        FileStorage m_storage;
};
#endif
