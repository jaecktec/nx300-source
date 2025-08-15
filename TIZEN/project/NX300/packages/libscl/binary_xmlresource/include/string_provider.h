#ifndef __STRING_PROVIDER_H__
#define __STRING_PROVIDER_H__
#include <string>
#include <vector>
#include "string_bin_parser.h"
#include "istring_provider.h"
class String_Provider: public IString_Provider{
    public:
        String_Provider(const String_Bin_Parser* stringParser): m_stringParser(stringParser) {}
        /*FIXME Later, it is better to use STL algrithom*/
        const char* get_string_by_id(const int id)const{
            const std::vector<const char*>& string_depository = m_stringParser->get_string_depository();
                if (id >= 0 && id < string_depository.size())
                    return string_depository.at(id);

                return NULL;
            }
    private:
        const String_Bin_Parser *m_stringParser;
};
#endif
