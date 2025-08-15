#ifndef __ENCODE_MODIFIER_DECORATION_H__
#define __ENCODE_MODIFIER_DECORATION_H__
#include "imetadata_helper.h"
#include "resource_storage_impl.h"
int encode_modifier_decoration_file(ResourceStorage& storage, IMetaData_Helper& metadata);
int encode_modifier_decoration_file(const char* file, int& offset,  IMetaData_Helper& metadata);
int encode_modifier_decoration_file(const char* file, IMetaData_Helper& metadata);

#endif
