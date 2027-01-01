#ifndef SC4_CGZSNDMGR_H
#define SC4_CGZSNDMGR_H
// cGZSndMgr, from src/o1/cGZSndMgr/SndMessageService.cpp
// The class name is the original one (Mac build; vtables 0x00AD7398 and 0x00AD7300). The names of the virtual functions are original too, except Tick and those with a slot number (S4).
// The data members have names of ours. The class ID is 0x7AF85B98.

#include <list>
#include <map>
#include "gzcom.h"
#include "HashIterA.h"
#include "cI5B34F0AF.h"
#include "cISndService.h"
#include "cRZCriticalSection.h"
#include "cRZSystemService.h"
#include "cSndRef.h"

struct HashNode;
struct TNode;
struct cRefD;

// the forwarding target (slot 3 takes five arguments)
class cISndTarget : public cIGZUnknown
{
public:
	virtual bool Forward(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
};

// a reference that is released with its owner
template <class T> struct cRefHand
{
	cRefHand() : p(0) {}
	~cRefHand()
	{
		if (p)
			p->Release();
	}
	cRefHand &Assign(T *q);   // 0x005447B0
	T *p;
};

class cIDisp
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool GetResource(uint32_t a, uint32_t b, uint32_t c) = 0;
	virtual bool S4(int32_t volume) = 0;   // 0x00893D87 pops 4 (original name SetSystemSndVol)
	virtual uint32_t S5() = 0;
	virtual void *SystemSndID(uint32_t key) = 0;
	virtual void SetSystemSndID(uint32_t key, void *value) = 0;
	virtual bool SetDefaultSndDataSourcePlayer2DClassId(uint32_t v) = 0;
	virtual bool GetDefaultSndDataSourcePlayer2DClassId(uint32_t *v) = 0;
	virtual bool SetDefaultSndDataSourcePlayer3DClassId(uint32_t v) = 0;
	virtual bool GetDefaultSndDataSourcePlayer3DClassId(uint32_t *v) = 0;
	virtual void RegisterSnd(cIGZUnknown *obj, uint32_t key) = 0;
	virtual void S13(uint32_t key) = 0;
	virtual void S14(cIGZUnknown *obj) = 0;
	virtual bool RegisterSndCreator(cIGZUnknown *obj) = 0;
	virtual bool RemoveSndCreator(cIGZUnknown *obj) = 0;
	virtual bool GetSound(cIGZUnknown *a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
	virtual bool S18(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
	virtual bool SndAutoPlay(uint32_t a, uint32_t b) = 0;
	virtual bool SndAutoPlay(uint32_t a) = 0;
	virtual bool S21(uint32_t a) = 0;
	virtual bool SystemSndAutoPlay(int a, uint32_t b) = 0;
	virtual bool AddSndToAutoPlayList(cIGZUnknown *obj) = 0;
	virtual bool GetSndDataSource(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
	virtual bool RegisterSndDataSourceCreator(cIGZUnknown *obj, uint32_t key) = 0;
	virtual bool S26(uint32_t a) = 0;
	virtual bool S27(uint32_t x) = 0;
	virtual bool GetSndDataSourceCreator(uint32_t a, uint32_t b, uint32_t c) = 0;
	virtual void RegisterSndDataSource(cIGZUnknown *obj, uint32_t key) = 0;
	virtual void S30(uint32_t a) = 0;
	virtual void S31(uint32_t a) = 0;
};

// the table of registered objects (key to a reference)
struct HashTblA
{
	HashTblA();                                        // 0x00969AD5
	~HashTblA();                                       // 0x00969620
	void Clear();                        // 0x00879ECC
	HashNode *Find(const uint32_t &key);               // 0x00968CD9
	void Erase(HashIterA it);                          // 0x0087A651
	void Insert(void *ret, const void *pair);          // 0x0087A66F
	void Begin(HashIterA *out);                        // 0x0097C081
	uint8_t data[0x14];
};

// the targets per message id
struct HashTblB
{
	HashTblB();                                        // 0x00969AD5
	~HashTblB();                                       // 0x0099784E
	void Clear();                        // 0x0097C1A2
	HashNode *Find(const uint32_t &key);               // 0x00968CD9
	void Erase(HashIterA it);                          // 0x0092DC3A
	void Insert(void *ret, const void *pair);          // 0x0092FDD8
	uint8_t data[0x14];
};

struct TIter
{
	TIter(TNode *x) : n(x) {}
	TIter(const TIter &o) : n(o.n) {}
	TNode *n;
};

struct Tree
{
	Tree();                             // 0x0092E6C9
	~Tree();                            // 0x00969638
	TNode *header;
	uint32_t count;
	uint32_t pad;
	TNode *Find(const uint32_t &key);   // 0x0098129C
	void Erase(TIter it);               // 0x00968D88
	void Insert(void *ret, const void *pair);   // 0x0096A233
};

struct TreeD
{
	TreeD();                            // 0x0092E6C9
	~TreeD();                           // 0x00969110
	void Clear();                        // 0x00968D5F
	TNode *header;
	uint32_t count;
	uint32_t pad;
	cRefD &Index(const uint32_t &key);   // 0x0096982E
};

// a std::map whose element types are not known
struct MapZ : public std::map<uint32_t, int32_t>
{
	MapZ();    // 0x0065E8C0
	~MapZ();   // 0x0046F9D0
};

class cGZSndMgr : public cRZSystemService, public cIDisp, public cI5B34F0AF
{
public:
	cGZSndMgr();   // 0x00969AF1
	virtual ~cGZSndMgr();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Init();
	virtual bool Shutdown();

	virtual bool GetResource(uint32_t a, uint32_t b, uint32_t c);
	virtual bool S4(int32_t volume);
	virtual uint32_t S5();
	virtual void *SystemSndID(uint32_t key);
	virtual void SetSystemSndID(uint32_t key, void *value);
	virtual bool SetDefaultSndDataSourcePlayer2DClassId(uint32_t v);
	virtual bool GetDefaultSndDataSourcePlayer2DClassId(uint32_t *v);
	virtual bool SetDefaultSndDataSourcePlayer3DClassId(uint32_t v);
	virtual bool GetDefaultSndDataSourcePlayer3DClassId(uint32_t *v);
	virtual void RegisterSnd(cIGZUnknown *obj, uint32_t key);
	virtual void S13(uint32_t key);
	virtual void S14(cIGZUnknown *obj);
	virtual bool RegisterSndCreator(cIGZUnknown *obj);
	virtual bool RemoveSndCreator(cIGZUnknown *obj);
	virtual bool GetSound(cIGZUnknown *a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool S18(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool SndAutoPlay(uint32_t a);
	virtual bool SndAutoPlay(uint32_t a, uint32_t b);
	virtual bool S21(uint32_t a);
	virtual bool SystemSndAutoPlay(int a, uint32_t b);
	virtual bool AddSndToAutoPlayList(cIGZUnknown *obj);
	virtual bool GetSndDataSource(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool RegisterSndDataSourceCreator(cIGZUnknown *obj, uint32_t key);
	virtual bool S26(uint32_t a);
	virtual bool S27(uint32_t x);
	virtual bool GetSndDataSourceCreator(uint32_t a, uint32_t b, uint32_t c);
	virtual void RegisterSndDataSource(cIGZUnknown *obj, uint32_t key);
	virtual void S30(uint32_t a);
	virtual void S31(uint32_t a);

	virtual void Tick(uint32_t unused);

	typedef std::list<cRefA<cIGZUnknown> > tListA;
	typedef std::list<cRefB<cIGZUnknown> > tListB;

	bool inited;                       // +0x24
	cRefHand<cISndService> svc;            // +0x28, the sound service 0x23CECBA0
	cRefHand<cISndTarget> res;         // +0x2C, the target that messages are forwarded to
	uint32_t limit;                    // +0x30
	HashTblA hashA;                    // +0x34
	int cntA;                          // +0x48
	HashTblB hashB;                    // +0x4C
	cRZCriticalSection *lock;          // +0x60
	tListA list1;                      // +0x64
	int cnt1;                          // +0x68
	tListB list2;                      // +0x6C
	int cnt2;                          // +0x70
	TreeD map3;                        // +0x74
	int cnt3;                          // +0x80
	Tree map4;                         // +0x84, another tree
	int cnt4;                          // +0x90
	MapZ map5;                         // +0x94
	uint32_t valA;                     // +0xA0
	uint32_t valB;                     // +0xA4
};

#endif
