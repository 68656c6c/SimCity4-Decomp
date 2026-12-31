#ifndef SC4_CIGZGBUFFERREGIONEXTENSION_H
#define SC4_CIGZGBUFFERREGIONEXTENSION_H
// Two extension interfaces of the graphics driver (cIGZGDriver.h). 0x007C3810 asks the driver for both.
// Layout: the tables of the classes themselves, all pure, are 0x00AC34CC (11 slots) and 0x00AC34F8 (4 slots). The DirectX 7 driver implements them
// in 0x00AC47EC and 0x00AC47DC.
// Names: Mac class tables (work/gx/classtables/interfaces.tsv), which use the classes without a namespace. Parameter names: GLDriver.h.
// GLDriver.h and DX7Driver.h still have their own copies in the namespaces nSGLGL and nSGLDX7.
#include "gzcom.h"

class cIGZBuffer;

// IID 0x669565FE: copies of the color and depth buffer in video memory (GL_KTX_buffer_region in OpenGL)
class cIGZGBufferRegionExtension : public cIGZUnknown
{
public:
	virtual bool BufferRegionEnabled() = 0;   // slot 3
	virtual uint32_t NewBufferRegion(uint32_t gdRegionType) = 0;   // slot 4; the Mac name has the type eGDBufferRegionType
	virtual bool DeleteBufferRegion(uint32_t region) = 0;   // slot 5
	virtual bool ReadBufferRegion(uint32_t region, int32_t x, int32_t y, int32_t width, int32_t height, int32_t unknown6, int32_t unknown7) = 0;   // slot 6
	virtual bool DrawBufferRegion(uint32_t region, int32_t x, int32_t y, int32_t width, int32_t height, int32_t xDest, int32_t yDest) = 0;   // slot 7
	virtual bool IsBufferRegion(uint32_t region) = 0;   // slot 8; bool as in the class table and in OpenGL (0x004FC900), the DirectX 7 one (0x00885790) sets the whole register
	virtual bool CanDoPartialRegionWrites() = 0;   // slot 9
	virtual bool CanDoOffsetReads() = 0;   // slot 10
};

// IID 0xE69BFE2A
class cIGZGSnapshotExtension : public cIGZUnknown
{
public:
	virtual cIGZBuffer *CopyColorBuffer(int32_t x, int32_t y, int32_t width, int32_t height, cIGZBuffer *buffer) = 0;   // slot 3; returns the given or a new buffer (0x00883950)
};

#endif
