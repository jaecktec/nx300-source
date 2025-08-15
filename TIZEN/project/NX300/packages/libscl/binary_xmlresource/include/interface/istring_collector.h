#ifndef __INTERFACE_STRING_COLLECTOR_H__
#define __INTERFACE_STRING_COLLECTOR_H__

/*Use this interface to collect all the new strings*/
class IStringCollector{
    public:
        virtual void add(char* str) = 0;
        virtual ~IStringCollector() {}
};
#endif
