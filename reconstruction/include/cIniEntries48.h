#ifndef SC4_CINIENTRIES48_H
#define SC4_CINIENTRIES48_H

class cRZString;

struct cIniEntries48
{
	cIniEntries48();
	~cIniEntries48();
	cRZString &Index(const cRZString &key);   // 0x0081D700
	char d[0xC];
};

#endif
