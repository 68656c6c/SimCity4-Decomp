#ifndef SC4_CIGZMESSAGEQUEUE_H
#define SC4_CIGZMESSAGEQUEUE_H

#include "gzcom.h"

struct cGZMessage;

class cIGZMessageQueue : public cIGZUnknown
{
public:
	virtual void PushBack(cGZMessage const &msg) = 0;
	virtual void PushFront(cGZMessage const &msg) = 0;
	virtual bool RemoveFirstFound(cGZMessage const &msg) = 0;
	virtual bool RemoveLastFound(cGZMessage const &msg) = 0;
	virtual int32_t RemoveAllFound(cGZMessage const &msg) = 0;
	virtual bool RemoveFirstFound(uint32_t msgType) = 0;
	virtual bool RemoveLastFound(uint32_t msgType) = 0;
	virtual int32_t RemoveAllFound(uint32_t msgType) = 0;
	virtual int32_t RemoveAll() = 0;
	virtual uint32_t PeekFrontType() = 0;
	virtual uint32_t PeekBackType() = 0;
	virtual bool PeekAnywhereType(uint32_t msgType) = 0;
	virtual cGZMessage const *PeekFrontMessage() = 0;
	virtual cGZMessage const *PeekBackMessage() = 0;
	virtual bool PeekAnywhereMessage(cGZMessage const &msg) = 0;
	virtual uint32_t GetFrontType() = 0;
	virtual uint32_t GetBackType() = 0;
	virtual bool GetAnywhereType(uint32_t msgType) = 0;
	virtual bool GetFrontMessage(cGZMessage &msgOut) = 0;
	virtual bool GetBackMessage(cGZMessage &msgOut) = 0;
	virtual bool GetAnywhereMessage(cGZMessage const &msg) = 0;
	virtual uint32_t GetFrontTypeBlock() = 0;
	virtual uint32_t GetBackTypeBlock() = 0;
	virtual bool GetFrontMessageBlock(cGZMessage &msgOut) = 0;
	virtual bool GetBackMessageBlock(cGZMessage &msgOut) = 0;
	virtual int32_t GetMessageCount() = 0;
};

#endif
