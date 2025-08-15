#ifndef __NEW_STRING_COLLECTOR_H__
#define __NEW_STRING_COLLECTOR_H__
#include <vector>
#include "istring_collector.h"
class StringCollector: public IStringCollector{
    public:
        StringCollector() {
        }
        void add(char* str) {
            if (str != NULL) {
                m_vec_string_collection.push_back(str);
            }
        }
        ~StringCollector() {
            std::vector<char*>::iterator it;
            for (it = m_vec_string_collection.begin();
                    it != m_vec_string_collection.end(); ++it) {
                char* p = *it;
                if (p) {
                    delete[] p;
                }

                p = NULL;
            }

            m_vec_string_collection.clear();

        }
    private:
        std::vector<char*> m_vec_string_collection;
};
#endif
