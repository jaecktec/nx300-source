#include "metadata_bin_parser.h"
Metadata_Bin_Parser::Metadata_Bin_Parser(const FileStorage& storage, int offset, int size) {
    m_storage.getStorage(storage, offset, size);
    parse();
}
Metadata_Bin_Parser::~Metadata_Bin_Parser() {
}

void
Metadata_Bin_Parser::parse() {
    // skip block_size
    m_storage.advance(8);

    metadata.m_version = m_storage.getString();

    unsigned short num = m_storage.get<sint_t>(RECORD_SIZE_WIDTH);
    assert(num >= 0);
    for (int i = 0; i < num; ++i) {
        MetaData_Record temp;
        decode_record(temp);
        metadata.m_vec_metadata_record.push_back(temp);
    }
}
void Metadata_Bin_Parser::decode_record(MetaData_Record& metadata_record) {
    metadata_record.m_name = m_storage.getString();
    unsigned short field_num = 0;
    field_num = m_storage.get<sint_t>(FIELD_NUM_WIDTH);
    for (int i = 0; i < field_num; ++i) {
        MetaData_Field temp;
        temp.m_name = m_storage.getString();
        temp.m_type = m_storage.getString();
        temp.m_width = m_storage.get<sint_t>(FIELD_SIZE_WIDTH);
        metadata_record.vField.push_back(temp);
    }
}

