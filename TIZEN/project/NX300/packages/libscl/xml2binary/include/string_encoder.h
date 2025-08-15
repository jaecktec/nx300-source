#ifndef __STRING_ENCODER_H__
#define __STRING_ENCODER_H__
#include "istring_encoder.h"
#include "resource_storage_impl.h"
#include <vector>
//#include <string.h>
class String_Encoder:public IString_Encoder{
    public:
        String_Encoder() {
        }

        void set_path(const char* file) {
            this->file = file;
        }
        const int add(const char* str) {
            if (str == NULL) return -1;
            for (int i = 0; i < vString.size(); ++i) {
                assert(vString.at(i));
                if ( 0 == strcmp(str, vString.at(i))) {
                    return i;
                }
            }
            vString.push_back(str);
            return vString.size() -1;
        }
        int encode() const{
            ResourceStorage storage;
            encode(storage);
            storage.toFile(file);
            return storage.size();
        }
        int encode(int& offset) const{
            ResourceStorage storage;
            encode(storage);
            storage.toFile(file, offset);

            return storage.size();
        }
        int encode(ResourceStorage& storage) const{
            int init_size = storage.size();

            storage.reserve(8);
            //first 4 byte: the num of all strings
            storage.put<sint_t>(vString.size(), 4);
            for (int i = 0; i < vString.size(); ++i) {
                int len = strlen(vString.at(i));
                storage.put(vString.at(i));
            }

            int size = storage.size() - init_size;
            storage.random_put<sint_t>(size, 8, init_size);

            return storage.size();
        }

    private:
        std::vector<const char*> vString;
        const char* file;
};
#endif
