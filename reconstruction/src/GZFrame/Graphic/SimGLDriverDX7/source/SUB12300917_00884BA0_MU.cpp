#include "DX7Driver.h"
#include "cIGZFramework.h"

namespace nSGLDX7
{
// the GZCOM pieces used to post a notification
cIGZFramework *RZGetFramework();   // 0x008793EC
class cRZMessage2Standard : public cIGZUnknown   // a 0x2C-byte message, constructor at 0x009134D6
{
public:
	static void *operator new(unsigned int size);   // 0x009133DA
	cRZMessage2Standard();
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void SetType(uint32_t type);   // +0x14
	char body[0x28];
};
class cIGZMessageServerDX : public cIGZUnknown
{
public:
	virtual void vfn_0x0c();
	virtual bool PostMessage(cRZMessage2Standard *msg, int flags);   // +0x10
};
struct cMsgServerHolder { cIGZMessageServerDX *p; ~cMsgServerHolder(); };   // destructor 0x004495C0
IDirect3DDevice7 *CreateNullDevice();   // 0x0088B440 (returns the null device object)

// Shows the frame and watches for a lost device: restores the driver's objects
// once the device is back (and tells the message server), finishes and flips
// the frame while it is there, and lets everything go when it gets lost.
#pragma code_seg(".text$00884BA0")
void cGDriver::Flush()
{
	long deviceState = dd->TestCooperativeLevel();
	bool presented = false;
	if (deviceState >= 0 && notReady)
	{
		if (thisPtr->CreateSurfaces() >= 0)
		{
			notReady = false;
			dev = thisPtr->GetDevice();
			surfB = thisPtr->GetDepthSurface();
			frontSurface = thisPtr->GetFrontSurface();
			dev->GetRenderTarget((void **)surfA.Out());
			InitRenderStates();
			if (!devState->HasDirect3D())
				devState->SetDevices(this, d3d, dev);
			texMgr->SetDevice(dev);
			cMsgServerHolder server;
			server.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x04FA845B, 0x652294C7, (void **)&server.p);
			if (server.p)
			{
				cRZAutoRefCount<cRZMessage2Standard> message(new cRZMessage2Standard);
				message->SetType(0x8ACAA95F);
				server.p->PostMessage(message, 0);
				message = new cRZMessage2Standard;
				message->SetType(0x6ACB92A9);
				server.p->PostMessage(message, 0);
			}
		}
		else
		{
			EndScene();
			thisPtr->ShutdownDevice();
		}
	}
	else if (deviceState >= 0)
	{
		long hr = devState->Prepare();
		if (hr < 0)
			lastError = MapHR(hr);
		EndScene();
		thisPtr->UpdateFrame(0);
		presented = true;
	}
	else if (!notReady)
	{
		notReady = true;
		cMsgServerHolder server;
		server.p = 0;
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0x04FA845B, 0x652294C7, (void **)&server.p);
		if (server.p)
		{
			cRZAutoRefCount<cRZMessage2Standard> message(new cRZMessage2Standard);
			message->SetType(0xAACB92A3);
			server.p->PostMessage(message, 0);
		}
		texMgr->ReleaseAll();
		devState->Release2();
		dev = CreateNullDevice();
		surfB.Clear();
		frontSurface.Clear();
		surfA.Clear();
		thisPtr->ShutdownDevice();
	}

	// the frame is out: get ready for the next one
	if (presented)
	{
		if (!devState->HasDirect3D())
			devState->SetDevices(this, d3d, dev);
		BeginScene();
	}
}

}
#pragma code_seg()
