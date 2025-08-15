#ifndef __IMETADATA_PROVIDER_H__
#define __IMETADATA_PROVIDER_H__
class IMetadata_Provider{
    public:
        virtual void set_current_metadata_record(const char* record_name) = 0;
        virtual const int get_width(const char* fieldName)const = 0;
        virtual ~IMetadata_Provider() {}
};
#endif
