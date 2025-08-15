#include <string>
#include <string.h>
#include <stdio.h>
#include "string_bin_parser.h"
using namespace std;

String_Bin_Parser::String_Bin_Parser(const FileStorage& storage, int offset, int size) {
    m_storage.getStorage(storage, offset, size);
    parse();
}

/*delete all strings*/
String_Bin_Parser::~String_Bin_Parser() {
    m_vec_str_depository.clear();
}
void
String_Bin_Parser::parse() {
    // skip data_size
    m_storage.advance(8);

    int size = m_storage.get<sint_t>(4);
    for (int i = 0; i < size; ++i) {
        const char* temp = m_storage.getString();
        m_vec_str_depository.push_back(temp);
    }

}

