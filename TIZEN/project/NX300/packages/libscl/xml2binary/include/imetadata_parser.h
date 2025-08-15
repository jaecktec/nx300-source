#ifndef __INTERFACE_METADATA_PARSER_H__
#define __INTERFACE_METADATA_PARSER_H__
#include "metadata.h"
class IMetaData_Parser{
    public:
        virtual const MetaData* get_metadata() const= 0;
        virtual ~IMetaData_Parser() {}
};
#endif
