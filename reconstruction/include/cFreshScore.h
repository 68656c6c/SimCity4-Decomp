#ifndef SC4_CFRESHSCORE_H
#define SC4_CFRESHSCORE_H

#include "cRZString.h"
#include "gzcom.h"

struct cBDDA72DDCellData;
class cIGZFile;

// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cFreshScore.
class cFreshScore : public cIGZUnknown
{
public:
	cFreshScore();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cBDDA72DDCellData *GetCellData(int32_t x, int32_t y, uint32_t);
	virtual ~cFreshScore();
	bool LoadScore(cIGZFile &file);   // 0x00946A79
	bool Load(cRZString path);   // 0x00946B30
	uint32_t pad04;
	uint32_t volume;        // +0x08
	int32_t snap;           // +0x0C
	int32_t value10;        // +0x10
	int32_t value14;        // +0x14
	int32_t value18;        // +0x18
	int32_t value1C;        // +0x1C
	uint32_t radiusX;       // +0x20
	uint32_t radiusY;       // +0x24
	int32_t width;          // +0x28
	int32_t height;         // +0x2C
	uint32_t value30;       // +0x30
	int32_t value34;        // +0x34
	uint32_t pad38[2];
	uint32_t x;             // +0x40
	uint32_t y;             // +0x44
	cBDDA72DDCellData *cells[64][64];   // +0x48
};

#endif
