#ifndef SC4_CMSGLISTW_H
#define SC4_CMSGLISTW_H
// The name is ours.

struct cMsgNodeW;
struct cMsgTargetInfoW;

struct cMsgListW
{
	void PushBack(const cMsgTargetInfoW &info);   // 0x009DC0AB
	void PopFront();   // 0x009D6185
	cMsgNodeW *head;
};

#endif
