// flags: o1
// cGZMessageServer::RemoveNotification. The class (layout, method set, names)
// follows Scion (https://github.com/nsgomez/scion, LGPL-2.1+), like the
// integrated GZMessageServer.cpp, whose declarations are used here.
#include <list>
#include <deque>
#include <hash_map>
#include <algorithm>
#include "cRZUnknown.h"
#include "cRZCriticalSection.h"
#include "cIGZFramework.h"
#include "cIGZSystemService.h"
#include "cRZSystemService.h"
#include "cGZMessageQueue.h"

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

class cIGZMessageTarget : public cIGZUnknown
{
public:
	virtual bool DoMessage(cGZMessage const &msg) = 0;
};

class cIGZMessageServer : public cIGZUnknown
{
public:
	virtual bool MessageSend(cGZMessage const &msg) = 0;
	virtual bool MessagePost(cGZMessage const &msg, bool pushFront) = 0;
	virtual bool AddNotification(cIGZMessageTarget *target, uint32_t msgType) = 0;
	virtual bool RemoveNotification(cIGZMessageTarget *target, uint32_t msgType) = 0;
	virtual void GeneralMessagePostToTarget(cGZMessage const &msg, cIGZMessageTarget *target) = 0;
	virtual void CancelGeneralMessagePostsToTarget(cIGZMessageTarget *target) = 0;
	virtual bool OnTick(uint32_t tickCount) = 0;
	virtual int32_t GetMessageQueueSize() = 0;
	virtual void SetAlwaysClearQueueOnTick(bool clearOnTick) = 0;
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
	virtual void GeneralMessagePostToTarget(cGZMessage const &msg, cIGZMessageTarget *target);
	virtual void CancelGeneralMessagePostsToTarget(cIGZMessageTarget *target);
	virtual bool OnTick(uint32_t tickCount);
	virtual int32_t GetMessageQueueSize();
	virtual void SetAlwaysClearQueueOnTick(bool clearOnTick);

protected:
	struct Notification
	{
		cIGZMessageTarget *target;
		uint32_t msgType;
	};

	struct DelayedNotificationInfo
	{
		DelayedNotificationInfo(bool isAddition, Notification const &notification) :
			isAddition(isAddition), notification(notification) {}

		bool isAddition;
		Notification notification;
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

#pragma code_seg(".text$0092FC2E")
bool cGZMessageServer::RemoveNotification(cIGZMessageTarget *target, uint32_t msgType)
{
	cRZCriticalSectionHolder lock(notificationLock);
	if (pendingNotificationOps)
	{
		Notification notification = { target, msgType };
		delayedNotificationChanges.push_back(DelayedNotificationInfo(false, notification));
		return true;
	}
	pendingNotificationOps = 1;
	MessageTargetMap::iterator it = notificationTargets.find(msgType);
	if (it != notificationTargets.end())
	{
		MessageTargetList *targets = it->second;
		if (std::find(targets->begin(), targets->end(), target) != targets->end())
		{
			targets->remove(target);
			target->Release();
			if (targets->empty())
			{
				delete targets;
				notificationTargets.erase(msgType);
			}
		}
	}
	pendingNotificationOps--;
	DoDelayedNotificationAdditionsAndRemovals();
	return true;
}
#pragma code_seg()
