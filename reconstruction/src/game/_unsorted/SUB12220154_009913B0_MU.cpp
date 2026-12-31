#include <vector>
#include "cIGZGDriver.h"
// codegen-only: unsigned long -> a one-word struct of its own, because the vector copy constructor this function calls
// (0x462F00) is a separate copy from those of vector<unsigned long>, <unsigned>, <int>, <float> and <void *>.
struct cBufferName_009913B0 { unsigned long value; };
class cIGZGraphicSystem
{
public:
	virtual bool QueryInterface(unsigned long iid, void **object);   // +0x0
	virtual unsigned long AddRef();   // +0x4
	virtual unsigned long Release();   // +0x8
	virtual cIGZGDriver *GetDriver();   // +0xC
};
class cIGZService_009913B0
{
public:
	virtual bool QueryInterface(unsigned long iid, void **object);   // +0x0
};
struct cGraphicSystemPtr
{
	cIGZGraphicSystem *object;
	cGraphicSystemPtr() : object(0) {}
	~cGraphicSystemPtr() { if (object) object->Release(); }
	void **AsPPVoid() { return reinterpret_cast<void **>(&object); }
	cIGZGraphicSystem *operator->() const { return object; }
};
cIGZService_009913B0 *GetGraphicSystemService_009913B0();   // 0x913C1A
class cGZBufferSimGLCache_009913B0
{
public:
	void ShutdownCache();
	char pad_0x0[0x14];
	std::vector<cBufferName_009913B0> bufferNames;   // +0x14
};
#pragma code_seg(".text$009913B0")
void cGZBufferSimGLCache_009913B0::ShutdownCache()
{
	if (!bufferNames.empty())
	{
		cIGZService_009913B0 *service = GetGraphicSystemService_009913B0();
		cGraphicSystemPtr system;
		if (service->QueryInterface(0xc47b747c, system.AsPPVoid()))
		{
			cIGZGDriver *driver = system->GetDriver();
			if (driver)
			{
				std::vector<cBufferName_009913B0> names(bufferNames);
				bufferNames.clear();
				driver->DeleteTextures(names.size(), reinterpret_cast<const uint32_t *>(&names[0]));
			}
		}
	}
}
#pragma code_seg()
