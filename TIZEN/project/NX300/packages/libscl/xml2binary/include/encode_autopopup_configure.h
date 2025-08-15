#ifndef __ENCODE_AUTOPOPUP__CONFIGURE_H__
#define __ENCODE_AUTOPOPUP_CONFIGURE_H__
#include "imetadata_helper.h"
#include "resource_storage_impl.h"
// return value: the block size of this file
int encode_autopopup_configure_file(ResourceStorage& storage, IMetaData_Helper& metadata);

// return value: the size of this file
// para "offset" will added to the new offset by adding size
int encode_autopopup_configure_file(const char* file, int& offset, IMetaData_Helper& metadata);
int encode_autopopup_configure_file(const char* file, IMetaData_Helper& metadata);
#endif
