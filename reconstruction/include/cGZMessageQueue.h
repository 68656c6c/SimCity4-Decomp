#ifndef SC4_CGZMESSAGEQUEUE_H
#define SC4_CGZMESSAGEQUEUE_H

#include "gzcom.h"

struct cGZMessage;

// (only its size and the methods used here)
class cGZMessageQueue : public cIGZUnknown
{
public:
	cGZMessageQueue();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void PushBack(cGZMessage const &msg);
	virtual void PushFront(cGZMessage const &msg);
	virtual bool RemoveFirstFound(cGZMessage const &msg);
	virtual bool RemoveLastFound(cGZMessage const &msg);
	virtual int32_t RemoveAllFound(cGZMessage const &msg);
	virtual bool RemoveFirstFound(uint32_t msgType);
	virtual bool RemoveLastFound(uint32_t msgType);
	virtual int32_t RemoveAllFound(uint32_t msgType);
	virtual int32_t RemoveAll();
	virtual uint32_t PeekFrontType();
	virtual uint32_t PeekBackType();
	virtual bool PeekAnywhereType(uint32_t msgType);
	virtual cGZMessage const *PeekFrontMessage();
	virtual cGZMessage const *PeekBackMessage();
	virtual bool PeekAnywhereMessage(cGZMessage const &msg);
	virtual uint32_t GetFrontType();
	virtual uint32_t GetBackType();
	virtual bool GetAnywhereType(uint32_t msgType);
	virtual bool GetFrontMessage(cGZMessage &msgOut);
	virtual bool GetBackMessage(cGZMessage &msgOut);
	virtual bool GetAnywhereMessage(cGZMessage const &msg);
	virtual uint32_t GetFrontTypeBlock();
	virtual uint32_t GetBackTypeBlock();
	virtual bool GetFrontMessageBlock(cGZMessage &msgOut);
	virtual bool GetBackMessageBlock(cGZMessage &msgOut);
	virtual uint32_t GetMessageCount();
	virtual ~cGZMessageQueue();

private:
	uint8_t data[0x1C - 4];
};

#endif
