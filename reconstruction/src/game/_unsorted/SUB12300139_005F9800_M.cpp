// Builds a standard message with four values and an object and hands it to the message server,
// queued (post) or at once.
#include <stddef.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

class cIGZMessage2Standard_005F9800 : public cIGZUnknown   // vtable of cRZMessage2Standard
{
public:
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void SetType(uint32_t type);         // +0x14
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void SetData1(uint32_t value);       // +0x2c
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void SetData2(uint32_t value);       // +0x40
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void SetData3(uint32_t value);       // +0x54
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void SetData4(uint32_t value);       // +0x68
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void SetIGZUnknown(cIGZUnknown *object);   // +0x84
};

class cRZMessage2Standard_005F9800 : public cIGZMessage2Standard_005F9800
{
public:
	cRZMessage2Standard_005F9800();              // 0x009134D6
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	static void *operator new(size_t size);      // 0x009133DA

private:
	char pad_0x04[0x28];
};

class cIGZMessageServer2_005F9800 : public cIGZUnknown
{
public:
	virtual bool MessageSend(cIGZMessage2Standard_005F9800 *message);                   // +0x0c
	virtual bool MessagePost(cIGZMessage2Standard_005F9800 *message, uint32_t flags);   // +0x10
};
extern cIGZMessageServer2_005F9800 *gMessageServer_005F9800;    // 0x00B43CCC

#pragma code_seg(".text$005F9800")
bool SC4BroadcastMessage2Inl(bool post, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3, uint32_t data4, cIGZUnknown *object)
{
	cIGZMessageServer2_005F9800 *server = gMessageServer_005F9800;
	if (server)
	{
		cRZAutoRefCount<cIGZMessage2Standard_005F9800> message(new cRZMessage2Standard_005F9800);
		message->SetType(type);
		message->SetData1(data1);
		message->SetData2(data2);
		message->SetData3(data3);
		message->SetData4(data4);
		message->SetIGZUnknown(object);
		if (post)
			server->MessagePost(message, 0);
		else
			server->MessageSend(message);
		message = 0;   // the same early release as in 0x00791D70
		return true;
	}
	return false;
}
#pragma code_seg()
