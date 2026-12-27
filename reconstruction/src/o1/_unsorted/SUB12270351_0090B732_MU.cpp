// flags: o1
// The image codec front end (name inferred from the class id A2FFB5D3): a
// cIGZUnknown-style interface of load/save entry points taking a file or a
// path, an image surface and a rectangle, plus a cBase97564D_0090B732 sub-object at
// +4 (shared base of the director-created classes). It drives the two small
// Gimex wrapper classes of w8_img.cpp (clsids 2A316C02 and CA316C55).
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZString.h"

class cIGZCOM : public cIGZUnknown
{
public:
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **outPtr) = 0;
};
cIGZCOM *GZCOM();   // 0x0090DDF1

struct GRect_0090B732 { int left, top, right, bottom; };

// a pixel surface
struct GSurfInfo_0090B732 { int format; int a; };

class cIGimexSurface_0090B732 : public cIGZUnknown
{
public:
	virtual void M03_0090B732(); virtual void M04_0090B732(); virtual void M05(); virtual void M06_0090B732();
	virtual void M07_0090B732(); virtual void M08_0090B732(); virtual void M09_0090B732(); virtual void M10_0090B732();
	virtual void M11_0090B732();
	virtual const GRect_0090B732 *GetRect_0090B732();
	virtual void M13_0090B732(); virtual void M14_0090B732();
	virtual void GetInfo_0090B732(GSurfInfo_0090B732 *info);
	virtual void M16_0090B732();
	virtual void M17_0090B732();
	virtual void M18_0090B732();
	virtual void M19_0090B732();
	virtual void M20_0090B732();
	virtual void M21_0090B732();
	virtual void M22_0090B732();
	virtual void M23_0090B732();
	virtual void M24_0090B732();
	virtual void M25_0090B732();
	virtual void M26_0090B732();
	virtual void M27_0090B732();
	virtual void M28_0090B732();
	virtual void M29_0090B732();
	virtual void M30_0090B732();
	virtual void M31_0090B732();
	virtual void M32_0090B732();
	virtual void M33_0090B732();
	virtual char *GetBits_0090B732();
	virtual unsigned GetStride_0090B732();
};

// a file (the original passes a cRZFile)
class cIGimexFile_0090B732
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Open(uint32_t access, uint32_t create, uint32_t share);
	virtual bool IsOpen();
	virtual bool Close();
};

class cRZFile : public cIGimexFile_0090B732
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
	virtual bool OpenFile_0090B732(const cIGZString &name, cIGimexFile_0090B732 **outFile, int mode);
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
	virtual bool OpenFile_0090B732(const cIGZString &name, cIGimexFile_0090B732 **outFile, int mode);
};

// service that can create surfaces (slot 3)
class cIGimexSurfaceService_0090B732 : public cIGZUnknown
{
public:
	virtual bool CreateSurface(cIGimexSurface_0090B732 **out);
};

template <class T, uint32_t iid, uint32_t srvid>
class cRZSysServPtrGame
{
public:
	cRZSysServPtrGame();
	~cRZSysServPtrGame();
	operator T*() const { return srv; }
protected:
	T *srv;
};

extern cIGimexFileService_0090B732 *gGimexFileService_0090B732;         // 0x00B62594
extern cIGimexSurfaceService_0090B732 *gGimexSurfaceService_0090B732;   // 0x00B62598

// the two Gimex wrapper classes (see w8_img.cpp)
class cClass2A316C02_0090B732 : public cIGZUnknown
{
public:
	virtual bool InitFromCodec_0090B732(cIGimexFile_0090B732 *x);
	virtual bool SetImage_0090B732(cIGimexFile_0090B732 *img);
};
class cClassCA316C55_0090B732 : public cIGZUnknown
{
public:
	virtual bool InitFromCodec_0090B732(cIGimexFile_0090B732 *x);
	virtual bool SetImage_0090B732(cIGimexFile_0090B732 *img);
};

// the shared base at +4
class cBase97564D_0090B732 : public cIGZUnknown
{
public:
	cBase97564D_0090B732();   // 0x0097564D
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Unknown03_0090B732();
	virtual void Unknown04_0090B732();
	virtual void Unknown05_0090B732();
	virtual void Unknown06_0090B732();
	virtual ~cBase97564D_0090B732();   // 0x00975428
	virtual void Unknown08();
	virtual void Unknown09_0090B732() = 0;
	virtual void Unknown10() = 0;
	virtual void Unknown11() = 0;
protected:
	uint8_t data[0x10 - 4];
};

// the codec interface (primary base, vtable 0x00ACE4B0 while constructing)
class cIGimexCodec_0090B732 : public cIGZUnknown
{
public:
	virtual bool M03_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 *surf, unsigned y) = 0;
	virtual bool M04_0090B732(const cIGZString &name, cIGimexSurface_0090B732 **outSurf, unsigned c) = 0;
	virtual bool M05(const cIGZString &name, cIGimexSurface_0090B732 *surf, unsigned c) = 0;
	virtual bool M06_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 *surf, unsigned y) = 0;
	virtual bool M07_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 *surf, const GRect_0090B732 *rect, unsigned e) = 0;
	virtual bool M08_0090B732(const cIGZString &name, cIGimexSurface_0090B732 *surf, unsigned c) = 0;
	virtual bool M09_0090B732(const cIGZString &name, cIGimexSurface_0090B732 *surf, const GRect_0090B732 *rect, unsigned d) = 0;
	virtual bool M10_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 **outSurf, unsigned d) = 0;
	virtual bool M11_0090B732(const cIGZString &name, int kind, cIGimexSurface_0090B732 *surf, unsigned d) = 0;
	virtual bool M12_0090B732(const cIGZString &name, int kind, cIGimexSurface_0090B732 **outSurf, unsigned d) = 0;
	virtual bool M13_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 *surf, unsigned y) = 0;
	virtual bool M14_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 **outSurf, unsigned d) = 0;
	virtual bool M15_0090B732(const cIGZString &name, cIGimexDir_0090B732 *dir, int kind, cIGimexSurface_0090B732 *surf, unsigned e) = 0;
	virtual bool M16_0090B732(const cIGZString &name, cIGimexDir_0090B732 *dir, int kind, cIGimexSurface_0090B732 *surf, const GRect_0090B732 *rect, unsigned f) = 0;
	virtual bool M17_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 *surf, unsigned d) = 0;
	virtual bool M18_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 *surf, const GRect_0090B732 *rect, unsigned e) = 0;
};

class cClassA2FFB5D3_0090B732 : public cIGimexCodec_0090B732, public cBase97564D_0090B732
{
public:
	cClassA2FFB5D3_0090B732();
	virtual ~cClassA2FFB5D3_0090B732() {}

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return ++refCount; }
	virtual uint32_t Release();
	virtual bool M03_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 *surf, unsigned y);
	virtual bool M04_0090B732(const cIGZString &name, cIGimexSurface_0090B732 **outSurf, unsigned c);
	virtual bool M05(const cIGZString &name, cIGimexSurface_0090B732 *surf, unsigned c);
	virtual bool M06_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 *surf, unsigned y);
	virtual bool M07_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 *surf, const GRect_0090B732 *rect, unsigned e);
	virtual bool M08_0090B732(const cIGZString &name, cIGimexSurface_0090B732 *surf, unsigned c);
	virtual bool M09_0090B732(const cIGZString &name, cIGimexSurface_0090B732 *surf, const GRect_0090B732 *rect, unsigned d);
	virtual bool M10_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 **outSurf, unsigned d);
	virtual bool M11_0090B732(const cIGZString &name, int kind, cIGimexSurface_0090B732 *surf, unsigned d);
	virtual bool M12_0090B732(const cIGZString &name, int kind, cIGimexSurface_0090B732 **outSurf, unsigned d);
	virtual bool M13_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 *surf, unsigned y);
	virtual bool M14_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 **outSurf, unsigned d);
	virtual bool M15_0090B732(const cIGZString &name, cIGimexDir_0090B732 *dir, int kind, cIGimexSurface_0090B732 *surf, unsigned e);
	virtual bool M16_0090B732(const cIGZString &name, cIGimexDir_0090B732 *dir, int kind, cIGimexSurface_0090B732 *surf, const GRect_0090B732 *rect, unsigned f);
	virtual bool M17_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 *surf, unsigned d);
	virtual bool M18_0090B732(cIGimexFile_0090B732 *file, int kind, cIGimexSurface_0090B732 *surf, const GRect_0090B732 *rect, unsigned e);

	virtual void Unknown04_0090B732();
	virtual void Unknown09_0090B732();
	virtual void Unknown10();
	virtual void Unknown11();

	cIGimexFileService_0090B732 *GetFileService_0090B732();
	cIGimexSurfaceService_0090B732 *GetSurfaceService_0090B732();
	bool CreateSurface(cIGimexSurface_0090B732 **out);
	bool LoadWith_0090B732(cClass2A316C02_0090B732 *p, int kind, cIGimexSurface_0090B732 *surf, unsigned y);
	bool SaveWith_0090B732(cClassCA316C55_0090B732 *p, int kind, cIGimexSurface_0090B732 *surf, const GRect_0090B732 *rect, unsigned e);

protected:
	uint32_t refCount;     // +0x14
	uint32_t field18;      // +0x18
	bool field1C;          // +0x1C
	std::vector<char> bufA;   // +0x20
	std::vector<char> bufB;   // +0x2C
};

// source image as the codec reads it: rows of bytes, a palette at +0x28
struct GImage_0090B732
{
	int pad[4];
	int rowBytes;      // +0x10
	int rows;          // +0x14
	int bitCount;      // +0x18
	int pad2[3];
	unsigned char palette[256][4];   // +0x28
};

#pragma code_seg(".text$0090B732")
bool cClassA2FFB5D3_0090B732::M05(const cIGZString &name, cIGimexSurface_0090B732 *surf, unsigned c)
{
	cRZAutoRefCount<cIGimexFile_0090B732> file(new cRZFile(name));
	if (!file->Open(1, 2, 1))
		return false;
	bool ok = M03_0090B732(file, 0x34, surf, c);
	if (file->IsOpen())
		file->Close();
	return ok;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
