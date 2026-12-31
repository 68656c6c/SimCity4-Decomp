#ifndef SC4_CIGIMEXCODEC_H
#define SC4_CIGIMEXCODEC_H

#include "gzcom.h"

class cIGZString;
class cIGimexDir;
class cIGimexFile;
class cIGimexSurface;

struct GRect { int left, top, right, bottom; };

// the codec interface (primary base, vtable 0x00ACE4B0 while constructing)
class cIGimexCodec : public cIGZUnknown
{
public:
	virtual bool M03(cIGimexFile *file, int kind, cIGimexSurface *surf, unsigned y) = 0;
	virtual bool M04(const cIGZString &name, cIGimexSurface **outSurf, unsigned c) = 0;
	virtual bool M05(const cIGZString &name, cIGimexSurface *surf, unsigned c) = 0;
	virtual bool M06(cIGimexFile *file, int kind, cIGimexSurface *surf, unsigned y) = 0;
	virtual bool M07(cIGimexFile *file, int kind, cIGimexSurface *surf, const GRect *rect, unsigned e) = 0;
	virtual bool M08(const cIGZString &name, cIGimexSurface *surf, unsigned c) = 0;
	virtual bool M09(const cIGZString &name, cIGimexSurface *surf, const GRect *rect, unsigned d) = 0;
	virtual bool M10(cIGimexFile *file, int kind, cIGimexSurface **outSurf, unsigned d) = 0;
	virtual bool M11(const cIGZString &name, int kind, cIGimexSurface *surf, unsigned d) = 0;
	virtual bool M12(const cIGZString &name, int kind, cIGimexSurface **outSurf, unsigned d) = 0;
	virtual bool M13(cIGimexFile *file, int kind, cIGimexSurface *surf, unsigned y) = 0;
	virtual bool M14(cIGimexFile *file, int kind, cIGimexSurface **outSurf, unsigned d) = 0;
	virtual bool M15(const cIGZString &name, cIGimexDir *dir, int kind, cIGimexSurface *surf, unsigned e) = 0;
	virtual bool M16(const cIGZString &name, cIGimexDir *dir, int kind, cIGimexSurface *surf, const GRect *rect, unsigned f) = 0;
	virtual bool M17(cIGimexFile *file, int kind, cIGimexSurface *surf, unsigned d) = 0;
	virtual bool M18(cIGimexFile *file, int kind, cIGimexSurface *surf, const GRect *rect, unsigned e) = 0;
};

#endif
