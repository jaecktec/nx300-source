#ifndef __META_FIELD_H__
#define __META_FIELD_H__
//each field:
//1. the name
//2. the width of the field

#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <vector>
const int FIELD_SIZE_WIDTH = 2;
class MetaData_Field{
    public:
        MetaData_Field():m_name(NULL), m_type(NULL), m_width(0) {
        }
        public:
        const char* m_name;
        const char* m_type;
        int m_width;
};

const int RECORD_SIZE_WIDTH = 2;
class MetaData_Record{
    public:
        MetaData_Record():m_name(NULL) {}
        const char* m_name;
        std::vector<MetaData_Field> vField;
};

class MetaData{
    public:
        MetaData():m_version(NULL) {}
        const char* m_version;
        std::vector<MetaData_Record> m_vec_metadata_record;
};

#endif
