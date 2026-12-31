#ifndef SC4_CRZINIFILEENTRIES_H
#define SC4_CRZINIFILEENTRIES_H

class cRZString;

// +0x28: the entries, (key, value) string pairs (12 bytes)
class cRZIniFileEntries
{
public:
	cRZIniFileEntries();    // 0x0081D200
	~cRZIniFileEntries();   // 0x0081D1B0
	void *find(const cRZString &name);   // 0x00662840 (same code as the sections' find)
	void *header;
	void *data[2];
};

#endif
