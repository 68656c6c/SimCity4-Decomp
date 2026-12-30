// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include <list>
#include "gzcom.h"
#include "sc4_asm.h"
#include "cRZAutoRefCount.h"
#include <stdlib.h>
#include <string.h>
#include "cRZString.h"

class cRZINetSocketAddress_00812390;
class cRZINetSocket_00812390
{
public:
#define SLOT(n) virtual void vfn_##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
	SLOT(0x00)
	virtual bool IsOpen();                                          // +0x04
	SLOT(0x08)
	virtual void Close();                                           // +0x0c
	SLOT4(0x1) SLOT(0x20) SLOT(0x24) SLOT(0x28)
	virtual void GetLocalAddress(cRZINetSocketAddress_00812390 &address);    // +0x2c
	SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7) SLOT4(0x8) SLOT4(0x9) SLOT4(0xa) SLOT4(0xb)
	SLOT4(0xc) SLOT4(0xd) SLOT4(0xe) SLOT4(0xf)
	virtual bool Accept(cRZINetSocket_00812390 &connection, bool &accepted);   // +0x100
	SLOT(0x104) SLOT(0x108)
	cRZINetSocket_00812390();
	virtual bool Send(const char *data, uint32_t &count, int flags);  // +0x10c
#undef SLOT4
#undef SLOT
private:
	char pad_0x04[0x5c];
};

class cIGZMessageTarget_00812390;
class cRZINetSocketAddress_00812390
{
public:
	cRZINetSocketAddress_00812390(uint16_t port, uint32_t address);   // 0x0081E7D0
private:
	char mAddress[0x10];
};
class cFTPConnection_00812390
{
public:
	cFTPConnection_00812390();   // 0x00812390
	virtual void vfn_00();
	virtual void vfn_04();
	virtual void vfn_08();
	virtual void vfn_0c();
	virtual void vfn_10();
private:
	int field_0x04, field_0x08, field_0x0c;
	int mWantedMode;                // +0x10
	int field_0x14;
	bool field_0x18;
	int field_0x1c;
	int mTimeout;                   // +0x20
	int field_0x24;
	cIGZMessageTarget_00812390 *mListener;   // +0x28
	cRZString mUser;                // +0x2c
	cRZString mPassword;            // +0x40
	cRZString field_0x54;
	uint16_t mDefaultPort;          // +0x68
	cRZString mServerName;          // +0x6c
	cRZINetSocketAddress_00812390 mServerAddress;   // +0x80
	cRZINetSocket_00812390 mControlSocket;   // +0x90
	cRZINetSocket_00812390 mListenSocket;    // +0xf0
	cRZINetSocket_00812390 mDataSocket;      // +0x150
	bool mOpen;
	int field_0x1b4, mState, mOperation, field_0x1c0, field_0x1c4;
	std::string mCommand;           // +0x1c8
	std::string field_0x1d4, field_0x1e0;
	std::string mLineBuffer;        // +0x1ec
	std::string field_0x1f8;
	char mBuffer[0x800];           // +0x204
	int field_0xa04;
	std::string field_0xa08;
	bool mThreaded, mThreadRunning;
	cRZString field_0xa18, field_0xa2c;
	int field_0xa40, field_0xa44;
};
#pragma code_seg(".text$00812390")
cFTPConnection_00812390::cFTPConnection_00812390()
	: field_0x04(0), field_0x08(0), field_0x0c(0x136), mWantedMode(0xcb), field_0x14(0xc9), field_0x18(false), field_0x1c(0), mTimeout(15000), field_0x24(0), mListener(0),
	  mUser("anonymous"), mPassword("user"), mDefaultPort(RZSwap16(21)), mServerAddress(0, 0),
	  mOpen(false), field_0x1b4(0), mState(0), mOperation(100), field_0x1c0(400), field_0x1c4(500),
	  mLineBuffer(0x800, 0), field_0xa04(0), mThreaded(false), mThreadRunning(false), field_0xa40(0), field_0xa44(0)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
