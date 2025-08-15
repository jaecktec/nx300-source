#include "encode_nine_patch.h"
#include <string>
#include "xmlresource.h"
#include "imetadata_helper.h"
#include "resource_storage_impl.h"
using namespace std;
using namespace xmlresource;
#include "istring_encoder.h"
#include "put_record.h"
#include "_auto_metadata.h"
extern IString_Encoder& string_encoder;
static void _encode_string(ResourceStorage& storage, const char* str, int width) {
    if (width <= 0) return;
    int id = string_encoder.add(str);
    storage.put<sint_t>(id, width);
}
static void
encode_nine_patch_info(ResourceStorage& storage, const SclNinePatchInfo* cur, const Nine_patch_width& record_width) {
    assert(cur != NULL);
    _encode_string(storage, cur->image_path, record_width.image_path);
    //left
    storage.put<sint_t>(cur->left, record_width.left);
    //right
    storage.put<sint_t>(cur->right, record_width.right);
    //top
    storage.put<sint_t>(cur->top, record_width.top);
    //bottom
    storage.put<sint_t>(cur->bottom, record_width.bottom);
}

int
encode_nine_patch_file(ResourceStorage& storage, IMetaData_Helper& md_helper) {

    int init_size = storage.size();

    XMLResource *xmlresource = XMLResource::get_instance();
    if (xmlresource == NULL) {
        printf("Error: failed to get xmlresource instance.\n");
        return 0;
    }
    SclNinePatchInfo* ninePatchInfoTable = xmlresource->get_nine_patch_list();
    if (ninePatchInfoTable == NULL) {
        printf("Warning: nine patch list is null\n");
        return 0;
    }
#ifdef __SCL_TXT_DEBUG
    put_nine_patch_info(ENCODE, ninePatchInfoTable);

#endif
    storage.reserve(8);
    storage.put<sint_t>(MAX_NINE_PATCH_FILE_LIST, 4);

    Nine_patch_width record_width;
    set_nine_patch_width(md_helper, record_width);
    SclNinePatchInfo* cur = ninePatchInfoTable;
    for (int i = 0; i < MAX_NINE_PATCH_FILE_LIST; ++i ) {
        encode_nine_patch_info(storage, cur, record_width);
        cur++;
    }

    int size = storage.size() - init_size;
    storage.random_put<sint_t>(size, 8, init_size);

    return storage.size();
}

int
encode_nine_patch_file(const char* file, IMetaData_Helper& md_helper) {
    if (!file) return 0;

    ResourceStorage storage;
    encode_nine_patch_file(storage, md_helper);
    storage.toFile(file);

    return storage.size();
}

int
encode_nine_patch_file(const char* file, int& offset,  IMetaData_Helper& md_helper) {
    if (!file) return 0;

    ResourceStorage storage;
    encode_nine_patch_file(storage, md_helper);
    storage.toFile(file, offset);

    return storage.size();
}
