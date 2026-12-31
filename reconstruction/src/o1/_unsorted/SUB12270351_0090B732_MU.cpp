// flags: o1
// The image codec front end (name inferred from the class id A2FFB5D3): a
// cIGZUnknown-style interface of load/save entry points taking a file or a
// path, an image surface and a rectangle, plus a cGZPersistResourceFactory sub-object at
// +4 (shared base of the director-created classes). It drives the two small
// Gimex wrapper classes of w8_img.cpp (clsids 2A316C02 and CA316C55).
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZString.h"
#include "cGZPersistResourceFactory.h"
#include "cIGimexSurface.h"
#include "cClass2A316C02.h"
#include "cIGimexFile.h"
#include "cClassCA316C55.h"

struct GRect_0090B732 { int left, top, right, bottom; };

class cRZFile : public cIGimexFile
{
public:
	cRZFile(const cIGZString &pathStr);
protected:
	uint8_t data[0x80 - 4];
};

// a directory-like object that can open files by name (vtable slot 21)
class cIGimexDir_0090B732 : public cIGZUnknown
{
public:
	virtual void M03_0090B732(); virtual void M04_0090B732(); virtual void M05(); virtual void M06_0090B732();
	virtual void M07_0090B732(); virtual void M08_0090B732(); virtual void M09_0090B732(); virtual void M10_0090B732();
	virtual void M11_0090B732(); virtual void M12_0090B732(); virtual void M13_0090B732(); virtual void M14_0090B732();
	virtual void M15_0090B732(); virtual void M16_0090B732(); virtual void M17_0090B732(); virtual void M18_0090B732();
	virtual void M19_0090B732(); virtual void M20_0090B732();
	virtual bool OpenFile_0090B732(const cIGZString &name, cIGimexFile **outFile, int mode);
};

// service with a file-open entry at slot 37
class cIGimexFileService_0090B732 : public cIGZUnknown
{
public:
	virtual void M03_0090B732(); virtual void M04_0090B732(); virtual void M05(); virtual void M06_0090B732();
	virtual void M07_0090B732(); virtual void M08_0090B732(); virtual void M09_0090B732(); virtual void M10_0090B732();
	virtual void M11_0090B732(); virtual void M12_0090B732(); virtual void M13_0090B732(); virtual void M14_0090B732();
	virtual void M15_0090B732(); virtual void M16_0090B732(); virtual void M17_0090B732(); virtual void M18_0090B732();
	virtual void M19_0090B732(); virtual void M20_0090B732(); virtual void M21_0090B732(); virtual void M22_0090B732();
	virtual void M23_0090B732(); virtual void M24_0090B732(); virtual void M25_0090B732(); virtual void M26_0090B732();
	virtual void M27_0090B732(); virtual void M28_0090B732(); virtual void M29_0090B732(); virtual void M30_0090B732();
	virtual void M31_0090B732(); virtual void M32_0090B732(); virtual void M33_0090B732(); virtual void M34_0090B732();
	virtual void M35_0090B732(); virtual void M36_0090B732();
	virtual bool OpenFile_0090B732(const cIGZString &name, cIGimexFile **outFile, int mode);
};

// service that can create surfaces (slot 3)
class cIGimexSurfaceService_0090B732 : public cIGZUnknown
{
public:
	virtual bool CreateSurface(cIGimexSurface **out);
};

// the codec interface (primary base, vtable 0x00ACE4B0 while constructing)
class cIGimexCodec_0090B732 : public cIGZUnknown
{
public:
	virtual bool M03_0090B732(cIGimexFile *file, int kind, cIGimexSurface *surf, unsigned y) = 0;
	virtual bool M04_0090B732(const cIGZString &name, cIGimexSurface **outSurf, unsigned c) = 0;
	virtual bool M05(const cIGZString &name, cIGimexSurface *surf, unsigned c) = 0;
	virtual bool M06_0090B732(cIGimexFile *file, int kind, cIGimexSurface *surf, unsigned y) = 0;
	virtual bool M07_0090B732(cIGimexFile *file, int kind, cIGimexSurface *surf, const GRect_0090B732 *rect, unsigned e) = 0;
	virtual bool M08_0090B732(const cIGZString &name, cIGimexSurface *surf, unsigned c) = 0;
	virtual bool M09_0090B732(const cIGZString &name, cIGimexSurface *surf, const GRect_0090B732 *rect, unsigned d) = 0;
	virtual bool M10_0090B732(cIGimexFile *file, int kind, cIGimexSurface **outSurf, unsigned d) = 0;
	virtual bool M11_0090B732(const cIGZString &name, int kind, cIGimexSurface *surf, unsigned d) = 0;
	virtual bool M12_0090B732(const cIGZString &name, int kind, cIGimexSurface **outSurf, unsigned d) = 0;
	virtual bool M13_0090B732(cIGimexFile *file, int kind, cIGimexSurface *surf, unsigned y) = 0;
	virtual bool M14_0090B732(cIGimexFile *file, int kind, cIGimexSurface **outSurf, unsigned d) = 0;
	virtual bool M15_0090B732(const cIGZString &name, cIGimexDir_0090B732 *dir, int kind, cIGimexSurface *surf, unsigned e) = 0;
	virtual bool M16_0090B732(const cIGZString &name, cIGimexDir_0090B732 *dir, int kind, cIGimexSurface *surf, const GRect_0090B732 *rect, unsigned f) = 0;
	virtual bool M17_0090B732(cIGimexFile *file, int kind, cIGimexSurface *surf, unsigned d) = 0;
	virtual bool M18_0090B732(cIGimexFile *file, int kind, cIGimexSurface *surf, const GRect_0090B732 *rect, unsigned e) = 0;
};

class cClassA2FFB5D3_0090B732 : public cIGimexCodec_0090B732, public cGZPersistResourceFactory
{
public:
	cClassA2FFB5D3_0090B732();
	virtual ~cClassA2FFB5D3_0090B732() {}

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return ++refCount; }
	virtual uint32_t Release();
	virtual bool M03_0090B732(cIGimexFile *file, int kind, cIGimexSurface *surf, unsigned y);
	virtual bool M04_0090B732(const cIGZString &name, cIGimexSurface **outSurf, unsigned c);
	virtual bool M05(const cIGZString &name, cIGimexSurface *surf, unsigned c);
	virtual bool M06_0090B732(cIGimexFile *file, int kind, cIGimexSurface *surf, unsigned y);
	virtual bool M07_0090B732(cIGimexFile *file, int kind, cIGimexSurface *surf, const GRect_0090B732 *rect, unsigned e);
	virtual bool M08_0090B732(const cIGZString &name, cIGimexSurface *surf, unsigned c);
	virtual bool M09_0090B732(const cIGZString &name, cIGimexSurface *surf, const GRect_0090B732 *rect, unsigned d);
	virtual bool M10_0090B732(cIGimexFile *file, int kind, cIGimexSurface **outSurf, unsigned d);
	virtual bool M11_0090B732(const cIGZString &name, int kind, cIGimexSurface *surf, unsigned d);
	virtual bool M12_0090B732(const cIGZString &name, int kind, cIGimexSurface **outSurf, unsigned d);
	virtual bool M13_0090B732(cIGimexFile *file, int kind, cIGimexSurface *surf, unsigned y);
	virtual bool M14_0090B732(cIGimexFile *file, int kind, cIGimexSurface **outSurf, unsigned d);
	virtual bool M15_0090B732(const cIGZString &name, cIGimexDir_0090B732 *dir, int kind, cIGimexSurface *surf, unsigned e);
	virtual bool M16_0090B732(const cIGZString &name, cIGimexDir_0090B732 *dir, int kind, cIGimexSurface *surf, const GRect_0090B732 *rect, unsigned f);
	virtual bool M17_0090B732(cIGimexFile *file, int kind, cIGimexSurface *surf, unsigned d);
	virtual bool M18_0090B732(cIGimexFile *file, int kind, cIGimexSurface *surf, const GRect_0090B732 *rect, unsigned e);

	virtual void Unknown04();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();

	cIGimexFileService_0090B732 *GetFileService_0090B732();
	cIGimexSurfaceService_0090B732 *GetSurfaceService_0090B732();
	bool CreateSurface(cIGimexSurface **out);
	bool LoadWith_0090B732(cClass2A316C02 *p, int kind, cIGimexSurface *surf, unsigned y);
	bool SaveWith_0090B732(cClassCA316C55 *p, int kind, cIGimexSurface *surf, const GRect_0090B732 *rect, unsigned e);

protected:
	uint32_t refCount;     // +0x14
	uint32_t field18;      // +0x18
	bool field1C;          // +0x1C
	std::vector<char> bufA;   // +0x20
	std::vector<char> bufB;   // +0x2C
};

#pragma code_seg(".text$0090B732")
bool cClassA2FFB5D3_0090B732::M05(const cIGZString &name, cIGimexSurface *surf, unsigned c)
{
	cRZAutoRefCount<cIGimexFile> file(new cRZFile(name));
	if (!file->Open(1, 2, 1))
		return false;
	bool ok = M03_0090B732(file, 0x34, surf, c);
	if (file->IsOpen())
		file->Close();
	return ok;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
