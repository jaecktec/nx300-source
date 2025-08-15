#ifndef __ENCODE_NINE_PATCH_H__
#define __ENCODE_NINE_PATCH_H__
#include "imetadata_helper.h"
#include "resource_storage_impl.h"
int encode_nine_patch_file(ResourceStorage& storage, IMetaData_Helper& metadata);

int encode_nine_patch_file(const char* file, int& offset, IMetaData_Helper& metadata);
int encode_nine_patch_file(const char* file, IMetaData_Helper& metadata);
#endif
