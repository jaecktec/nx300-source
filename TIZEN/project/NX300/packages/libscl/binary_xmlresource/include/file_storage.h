#ifndef __FILE_STORAGE_H__
#define __FILE_STORAGE_H__

#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
/*if we store the string_id, we must get the string from string_provider*/
#include "istring_provider.h"
/*if we new a string inside the filestorage class scope, we must let the string collector to delete the new string later*/
#include "istring_collector.h"
//FIXME assume little endin
//
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned int uint32;
typedef unsigned long long uint64;
typedef char int8;
typedef short int16;
typedef int int32;
typedef long long int64;
typedef float float32;
typedef double float64;

typedef int64 sint_t;
typedef uint64 uint_t;
typedef float64 float_t;
using namespace std;
class FileStorage{
    public:
        FileStorage(const IString_Provider* string_provider = NULL);
    ~FileStorage();

    int offset() const;
    // in case the string stored is id,
    // it use the string provider to get the actual strings
    void setStringProvider(const IString_Provider*);
    template <typename T>
    T get(int width);

    // get the string stored
    // the width is the string_id width
    // this function will use string_provider to offer the actual string by the id
    // the return value is the string pointer to the storage
    const char* getString(int width);

    // get the string, the width is the string_id width
    // it will alloc the space inside the function
    // use IStringCollector to release the alloc space
    void getString(char** p, int width, IStringCollector& collector);

    // get the string stored
    const char* getString();

    // load the binary file with the file_name
    int loadFile(const char* file_name);
    int loadFile(const char* file_name, int offset, int size);

    // The whole file is a storage
    // When we what to get part of the storage of the whole file
    // We use this function
    // the first parameter is the whole file storage
    // the second parameter is the offset of the in the whole file storage
    // the third parameter is the total size of the block
    int getStorage(const FileStorage&, int offset, int block_size);

    // advance bytes
    void advance(int bytes);
    // return the current storage's size
    int size()const;

    private:

    /*****************get methods****************/

    //unify get_xx method name
    //the width is sizeof(T)
    template <typename T>
    T get_primitive_data();

    uint8 get_uint8();
    uint16 get_uint16();
    uint32 get_uint32();
    uint64 get_uint64();
    int8 get_int8();
    int16 get_int16();
    int32 get_int32();
    int64 get_int64();
    float32 get_float32();
    float64 get_float64();
    /*****************put methods end****************/
    char* m_storage;
    int m_offset;
    int m_size;
    const IString_Provider* m_string_provider;
};

#endif
