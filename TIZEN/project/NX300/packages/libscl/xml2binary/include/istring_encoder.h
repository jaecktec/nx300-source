#ifndef __INTERFACE_STRING_ENCODER_H__
#define __INTERFACE_STRING_ENCODER_H__
class ResourceStorage;
class IString_Encoder{
    public:
        virtual const int add(const char*) = 0;
        virtual int encode() const = 0;
        virtual int encode(int& offset) const = 0;
        virtual int encode(ResourceStorage&) const = 0;
        virtual ~IString_Encoder() {}
};
#endif
