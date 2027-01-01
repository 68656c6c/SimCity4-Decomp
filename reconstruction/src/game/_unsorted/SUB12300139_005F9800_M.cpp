// Builds a standard message with four values and an object and hands it to the message server,
// queued (post) or at once.
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZMessage2Standard.h"
#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"

extern cIGZMessageServer2 *gMessageServer_005F9800;    // 0x00B43CCC

#pragma code_seg(".text$005F9800")
bool SC4BroadcastMessage2Inl(bool post, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3, uint32_t data4, cIGZUnknown *object)
{
	cIGZMessageServer2 *server = gMessageServer_005F9800;
	if (server)
	{
		cRZAutoRefCount<cIGZMessage2Standard> message(new cRZMessage2Standard);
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
