#ifndef SC4_CSLBUFFER_H
#define SC4_CSLBUFFER_H
// cSLBuffer (SC4Lib, SLBuffer.cpp): a picture taken from the resource files (as cSLString does it for texts) or from a file. 0x30 bytes.
// Class table 0x00A856CC: one slot, the deleting destructor 0x0042FBB0. Names and parameter types of the functions are those of the Mac build, but for
// the colour type: it is a cGZBufferColorType::eColorType there, which cIGZBuffer.h writes as int32_t. Names of fields and parameters are ours.
// Not certain are the names GetResKey() (likely) and SetPath() (only a candidate, but the code fits it).
#include "cGZPersistResourceKey.h"
#include "cIGZBuffer.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"

class cSLBuffer
{
public:
	cSLBuffer(bool isPrivate);   // 0x00602AA0
	// These load the picture at once. With a key, colorType 1 takes it as it is stored.
	cSLBuffer(const cGZPersistResourceKey &key, int32_t colorType, bool isPrivate);   // 0x00602B00
	cSLBuffer(uint32_t type, uint32_t group, uint32_t instance, int32_t colorType, bool isPrivate);   // 0x00602B70
	cSLBuffer(const cRZString &path, int32_t colorType, bool isPrivate);   // 0x00602C30
	virtual ~cSLBuffer();   // 0x00602BE0
	void Unload();   // 0x006026B0
	void GetResKey(cGZPersistResourceKey &key) const;   // 0x006026D0
	void SetResKey(const cGZPersistResourceKey &key);   // 0x006026F0
	void SetResKey(uint32_t type, uint32_t group, uint32_t instance);   // 0x00602710
	bool Load();   // 0x006027C0; a type of 0 counts as 0x856ddbac
	void SetPath(const cRZString &path);   // 0x00602C90

	cRZAutoRefCount<cIGZBuffer> mBuffer;   // +0x04, 0 if there is no picture
	cGZPersistResourceKey mKey;   // +0x08
	cRZString mPath;              // +0x14, used instead of the key unless it is empty
	int32_t mColorType;           // +0x28
	bool mIsPrivate;              // +0x2c: Load() loads again if there is a picture already, and with a key it asks for a copy of its own
};

#endif
