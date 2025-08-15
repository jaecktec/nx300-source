#ifndef __ENCODE_LABEL_PROPERTIES_FRAME_H__
#define __ENCODE_LABEL_PROPERTIES_FRAME_H__

#include "metadata.h"
#include "imetadata_helper.h"
#include "resource_storage_impl.h"
int encode_label_properties_frame_file(ResourceStorage& storage, IMetaData_Helper& md_helper);
int encode_label_properties_frame_file(const char* file, int& offset, IMetaData_Helper& md_helper);
int encode_label_properties_frame_file(const char* file, IMetaData_Helper& md_helper);

#endif
