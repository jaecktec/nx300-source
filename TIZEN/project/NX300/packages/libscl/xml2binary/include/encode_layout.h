#ifndef __ENCODE_LAYOUT_H__
#define __ENCODE_LAYOUT_H__
#include "metadata.h"
#include "imetadata_helper.h"
int encode_layout_file(const char* file, IMetaData_Helper& md_helper);

int encode_layout_file(const char* file, int& offset, IMetaData_Helper& md_helper);
int encode_layout_file(ResourceStorage& storage, IMetaData_Helper& md_helper);
#endif
