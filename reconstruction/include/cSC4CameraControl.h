#ifndef SC4_CSC4CAMERACONTROL_H
#define SC4_CSC4CAMERACONTROL_H
// cSC4CameraControl: one class table (0x00ABAD18), which the constructor (0x007CC990) stores. Names and arguments of the functions: the Mac build,
// unless the line says otherwise. Only members that sources of the game use are declared; the names of the data members are ours. 0x007CBA10 reads
// up to +0x15F, so the object has at least 0x160 bytes.
#include <stddef.h>
#include "cIGZSerializable.h"

struct cS3DVector3;

class cSC4CameraControl : public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x007CB940
	virtual uint32_t AddRef();   // 0x004BDF00
	virtual uint32_t Release();   // 0x007CB920
	virtual bool Write(cIGZOStream &stream);   // 0x007CBB10
	virtual bool Read(cIGZIStream &stream);   // 0x007CBBA0
	virtual uint32_t GetGZCLSID();   // 0x007CCBF0
	virtual ~cSC4CameraControl();   // 0x007CCC20

	void UpdateCameraPosition(uint32_t reason);   // 0x007CCF80, the name of the argument is ours
	void SetCustomMagnification(float magnification);   // 0x007CD6E0, sets +0xF0; named after GetCustomMagnification (0x007624E0), not certain
	bool SetViewTargetPosition(const cS3DVector3 &position);   // 0x007CD810
	void SetCameraPositionTweakAdd(float x, float y);   // 0x007CDA20, the name is not certain
	bool SetZoom(float zoom);   // 0x007CDC50
	int32_t GetVirtualZoom();   // 0x007CBC40, one more than zoom if the magnification is above a limit; the name is not certain

	char unknown_0x004[0xEC];
	float magnification;        // +0xF0
	char unknown_0x0F4[0x14];
	int32_t zoom;               // +0x108
	char unknown_0x10C[0x54];
};

struct cSC4CameraControlLayout
{
	typedef char AtMagnification[offsetof(cSC4CameraControl, magnification) == 0xF0 ? 1 : -1];
	typedef char AtZoom[offsetof(cSC4CameraControl, zoom) == 0x108 ? 1 : -1];
};

#endif
