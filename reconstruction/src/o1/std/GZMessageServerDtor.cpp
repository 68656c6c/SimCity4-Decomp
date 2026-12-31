// flags: o1
// ~cGZMessageServer (0x0092FE56): the destructor releases every registered target (exception handling function).
#include <list>
#include <deque>
#include <hash_map>
#include <algorithm>
#include "cRZUnknown.h"
#include "cRZCriticalSection.h"
#include "cIGZMessageTarget.h"
#include "cIGZSystemService.h"
#include "cRZSystemService.h"
#include "cGZMessageQueue.h"
#include "cIGZMessageServer.h"

struct cGZMessage
{
	cGZMessage(uint32_t msgType) : messageType(msgType), data1(NULL), data2(NULL), data3(NULL) {}
	// (out of line; the linker folded them with identical copies elsewhere)
	cGZMessage(cGZMessage const &other);
	cGZMessage &operator=(cGZMessage const &other);

	uint32_t messageType;
	void *data1;
	void *data2;
	void *data3;
};

class cGZMessageServer : public cRZSystemService, public cIGZMessageServer
{
public:
	cGZMessageServer();
	virtual ~cGZMessageServer();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Init();
	virtual bool Shutdown();

	virtual bool MessageSend(cGZMessage const &msg);
	virtual bool MessagePost(cGZMessage const &msg, bool pushFront);
	virtual bool AddNotification(cIGZMessageTarget *target, uint32_t msgType);
	virtual bool RemoveNotification(cIGZMessageTarget *target, uint32_t msgType);
	virtual bool GeneralMessagePostToTarget(cGZMessage const &msg, cIGZMessageTarget *target);
	virtual bool CancelGeneralMessagePostsToTarget(cIGZMessageTarget *target);
	virtual bool OnTick(uint32_t tickCount);
	virtual uint32_t GetMessageQueueSize();
	virtual cIGZMessageServer *SetAlwaysClearQueueOnTick(bool clearOnTick);

protected:
	struct DelayedNotificationInfo
	{
		DelayedNotificationInfo(bool isAddition, cIGZMessageTarget *target, uint32_t msgType) :
			isAddition(isAddition), target(target), msgType(msgType) {}

		bool isAddition;
		cIGZMessageTarget *target;
		uint32_t msgType;
	};

	struct GeneralMessageTargetInfo
	{
		GeneralMessageTargetInfo() : target(NULL), msg(0) {}
		GeneralMessageTargetInfo(cIGZMessageTarget *target, cGZMessage const &msg) : target(target), msg(msg) {}

		cIGZMessageTarget *target;
		cGZMessage msg;
	};

	void DoDelayedNotificationAdditionsAndRemovals();
	void DoDelayedNotificationAdditionsAndRemovalsImmediately();
	void SendGeneralMessages();

	typedef std::list<cIGZMessageTarget *> MessageTargetList;
	typedef std::list<DelayedNotificationInfo> DelayedNotificationList;
	// (a hash functor of its own: the original has two copies of this map's
	// _M_find, and these methods call the one at 0x0058EFE0, not the
	// library's, so the instantiation needs a name the library does not use)
	struct TargetHash
	{
		size_t operator()(uint32_t key) const { return key; }
	};
	typedef std::hash_map<uint32_t, MessageTargetList *, TargetHash> MessageTargetMap;
	typedef std::deque<GeneralMessageTargetInfo> GeneralMessageDeque;

	cRZCriticalSection notificationLock;              // +0x20
	cRZCriticalSection messageQueueLock;              // +0x28
	cRZCriticalSection generalMessagePostLock;        // +0x30
	cGZMessageQueue messageQueue;                     // +0x38
	uint64_t totalMessagesDequeued;                   // +0x58
	int32_t pendingNotificationOps;                   // +0x60
	bool alwaysClearQueueOnTick;                      // +0x64
	DelayedNotificationList delayedNotificationChanges;   // +0x68
	MessageTargetMap notificationTargets;             // +0x6C
	int32_t pendingGeneralMessageCount;               // +0x80
	GeneralMessageDeque generalMessages;              // +0x84

};

#pragma code_seg(".text$0092FE56")
cGZMessageServer::~cGZMessageServer()
{
	notificationLock.Lock();
	pendingNotificationOps = 0;
	while (!notificationTargets.empty())
	{
		MessageTargetMap::iterator it = notificationTargets.begin();
		MessageTargetList *targets = it->second;
		notificationTargets.erase(it);
		if (targets)
		{
			if (!targets->empty())
			{
				while (targets->begin() != targets->end())
				{
					cIGZMessageTarget *target = targets->front();
					targets->pop_front();
					try
					{
						target->Release();
					}
					catch (...)
					{
					}
				}
			}
		}
		delete targets;
	}
	notificationLock.Unlock();
}

#pragma code_seg()
