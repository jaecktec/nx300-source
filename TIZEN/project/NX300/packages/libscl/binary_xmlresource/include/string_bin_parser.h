#ifndef __STRING_BIN_PARSER_H__
#define __STRING_BIN_PARSER_H__
#include <string>
#include <vector>
#include "file_storage_impl.h"
class String_Bin_Parser{
    public:
    String_Bin_Parser(const FileStorage& storage, int offset, int size);
    ~String_Bin_Parser();
    const std::vector<const char*>& get_string_depository()const{
        return m_vec_str_depository;
    }
    private:
    void parse();
    std::vector<const char*> m_vec_str_depository;
    FileStorage m_storage;
};
#endif
