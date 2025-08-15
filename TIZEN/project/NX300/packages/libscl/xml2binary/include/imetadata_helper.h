#ifndef __INTERFACE_METADATA_HELPER_H__
#define __INTERFACE_METADATA_HELPER_H__
class IMetaData_Helper{
    public:
        virtual void set_current_metadata_record(const char* record_name) = 0;
        virtual const unsigned short get_width(const char* field_name) const= 0;
        virtual ~IMetaData_Helper() {}
};
#endif
