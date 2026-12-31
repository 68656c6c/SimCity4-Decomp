#ifndef SC4_CIGZEXCEPTIONBASE_H
#define SC4_CIGZEXCEPTIONBASE_H

class cIGZExceptionBase
{
public:
	cIGZExceptionBase() {}
	cIGZExceptionBase(const cIGZExceptionBase &other); // 0x596740
	virtual const char *What() const = 0;
};

#endif
