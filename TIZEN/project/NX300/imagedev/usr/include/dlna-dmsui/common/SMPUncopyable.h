#ifndef __SMPUNCOPYABLE_H__
#define __SMPUNCOPYABLE_H__

class SMPUncopyable
{
protected :
	SMPUncopyable() {};
	virtual ~SMPUncopyable() {};

private :
	SMPUncopyable(const SMPUncopyable&);
	SMPUncopyable& operator=(const SMPUncopyable&);
};

#endif