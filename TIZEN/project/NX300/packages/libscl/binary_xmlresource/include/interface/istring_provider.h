#ifndef __ISTRING_PROVIDER_H__
#define __ISTRING_PROVIDER_H__
#include <string>

class IString_Provider{
    public:
        virtual const char* get_string_by_id(const int id)const = 0;
        virtual ~IString_Provider() {}
};
#endif
