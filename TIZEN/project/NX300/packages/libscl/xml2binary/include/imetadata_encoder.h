#ifndef __INTERFACE_METADATA_ENCODER_H__
#define __INTERFACE_METADATA_ENCODER_H__
class IMetaData_Encoder{
    public:
        virtual int encode(const char* file) const = 0;
        virtual int encode(const char* file, int& offset) const = 0;
        virtual ~IMetaData_Encoder() {}
};
#endif
