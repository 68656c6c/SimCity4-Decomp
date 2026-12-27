// flags: o1
// cHitMan_009399CB::Init (vtable 0x00AD2A40 slot 8): once per object, sets up the
// sound property maps (three handler objects built from a GUID triple),
// registers them with the resource service and fills the first and third map
// with the default properties from two tables. Names inferred.
#include <list>
#include "gzcom.h"
#include "cRZAutoRefCount.h"


// typed property value temporary (vtables 0x00AD25FC / base 0x00AD251C, as in SndValue.cpp)
class cSndValue_009399CB
{
public:
	virtual ~cSndValue_009399CB() {}
	virtual bool CopyFrom_009399CB(const cSndValue_009399CB *other) = 0;
	virtual bool Assign(const cSndValue_009399CB &other) = 0;
	virtual cSndValue_009399CB *CloneInto_009399CB(void *buffer) const = 0;
	virtual uint32_t GetType() const = 0;
	virtual uint32_t GetSize_009399CB() const = 0;
	virtual uint32_t GetDataSize_009399CB() const = 0;
	virtual int Compare(const cSndValue_009399CB &other) const = 0;
	virtual int Compare2_009399CB(const cSndValue_009399CB &other) const = 0;
};

template <class T, uint32_t kType> class tSndValue_009399CB : public cSndValue_009399CB
{
public:
	tSndValue_009399CB(T v) : value(v) {}
	virtual bool CopyFrom_009399CB(const cSndValue_009399CB *other)
	{
		if (other && other->GetType() == GetType())
		{
			value = static_cast<const tSndValue_009399CB *>(other)->value;
			return true;
		}
		return false;
	}
	virtual bool Assign(const cSndValue_009399CB &other)
	{
		if (other.GetType() == GetType())
		{
			value = static_cast<const tSndValue_009399CB &>(other).value;
			return true;
		}
		return false;
	}
	virtual cSndValue_009399CB *CloneInto_009399CB(void *buffer) const;
	virtual uint32_t GetType() const { return kType; }
	virtual uint32_t GetSize_009399CB() const { return sizeof(*this); }
	virtual uint32_t GetDataSize_009399CB() const { return GetSize_009399CB() - 4; }
	virtual int Compare(const cSndValue_009399CB &other) const
	{
		const char *p = (const char *)&value;
		const char *end = p + 4;
		const char *q = (const char *)&static_cast<const tSndValue_009399CB &>(other).value;
		for (; p < end; p++, q++)
		{
			if (*p < *q)
				return -1;
			if (*p > *q)
				return 1;
		}
		return 0;
	}
	virtual int Compare2_009399CB(const cSndValue_009399CB &other) const
	{
		const char *p = (const char *)&value;
		const char *end = p + 4;
		const char *q = (const char *)&static_cast<const tSndValue_009399CB &>(other).value;
		for (; p < end; p++, q++)
		{
			if (*p < *q)
				return -1;
			if (*p > *q)
				return 1;
		}
		return 0;
	}

	T value;
};
typedef tSndValue_009399CB<uint32_t, 0xEB61E4F7> cSndUint32Value_009399CB;

struct Triple_009399CB { uint32_t a, b, c; };

// property map interface of the handler objects
class cISndPropMap_009399CB
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);                // +0x00
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void SetProperty(const uint32_t &key, const cSndValue_009399CB &value);   // +0x0C
};
struct cPropMapKeyed3A_009399CB : public cISndPropMap_009399CB { cPropMapKeyed3A_009399CB(const Triple_009399CB *t); char pad_0x4[0x24]; };   // 0x009396D8
struct cPropMapKeyed3B_009399CB : public cISndPropMap_009399CB { cPropMapKeyed3B_009399CB(const Triple_009399CB *t); char pad_0x4[0x24]; };   // 0x00939750

class cIResService_009399CB
{
public:
	virtual void vfn_0x00_009399CB(); virtual void vfn_0x04_009399CB(); virtual void vfn_0x08_009399CB(); virtual void vfn_0x0c_009399CB();
	virtual void vfn_0x10_009399CB(); virtual void vfn_0x14_009399CB(); virtual void vfn_0x18_009399CB(); virtual void vfn_0x1c_009399CB();
	virtual void Register(const Triple_009399CB *id, cISndPropMap_009399CB *map);   // +0x20
};
// the resource service holder
struct cResPtr_009399CB
{
	cResPtr_009399CB();    // 0x004496C0
	~cResPtr_009399CB();   // 0x004495C0
	cIResService_009399CB *p;
};
struct cSvcPtr_009399CB
{
	cSvcPtr_009399CB();    // 0x004302E0
	~cSvcPtr_009399CB();   // 0x00430310
	void *p;
};

typedef cRZAutoRefCount<cISndPropMap_009399CB> cPropMapRef_009399CB;   // AsPPVoid: 0x004F20A0
class cISndObject28_009399CB : public cIGZUnknown {};         // (as in SndObject206077D2b.cpp; only held here)
typedef cRZAutoRefCount<cISndObject28_009399CB> cObjRef_009399CB;      // AsPPVoid: 0x00874DA3

typedef std::list<cIGZUnknown *> sHitList_009399CB;   // base constructor 0x004F5A00; the element type is not known

struct sPropInit_009399CB { uint32_t key; uint32_t value; };
extern sPropInit_009399CB kHitPropsA_009399CB[54];   // 0x00B16B38
extern sPropInit_009399CB kHitPropsB_009399CB[29];   // 0x00B16CE8

class cIHitDirectory_009399CB
{
public:
	virtual void vfn_0x00_009399CB(); virtual void vfn_0x04_009399CB(); virtual void vfn_0x08_009399CB(); virtual void vfn_0x0c_009399CB();
	virtual void vfn_0x10_009399CB(); virtual void vfn_0x14_009399CB(); virtual void vfn_0x18_009399CB(); virtual void vfn_0x1c_009399CB();
	virtual void vfn_0x20_009399CB(); virtual void vfn_0x24_009399CB(); virtual void vfn_0x28_009399CB(); virtual void vfn_0x2c_009399CB();
	virtual void vfn_0x30_009399CB(); virtual void vfn_0x34_009399CB(); virtual void vfn_0x38_009399CB(); virtual void vfn_0x3c_009399CB();
	virtual void vfn_0x40_009399CB(); virtual void vfn_0x44_009399CB(); virtual void vfn_0x48_009399CB();
	virtual void Attach(void *item);   // +0x4C
};

// TODO(layout): only the members used here; vptrs at +0 and +4 are padding.
class cHitMan_009399CB
{
public:
	bool Init();

	void *vptr0;
	void *vptr4;
	char pad_0x8[0x14];
	cIHitDirectory_009399CB dir;          // +0x1C
	bool inited;                 // +0x20
	char pad_0x21[0x0b];
	void *svc;                   // +0x2C
	sHitList_009399CB *list;              // +0x30
	char pad_0x34[0x10];
	cPropMapRef_009399CB map1;            // +0x44
	cObjRef_009399CB obj1;                // +0x48
	cPropMapRef_009399CB map2;            // +0x4C
	cObjRef_009399CB obj2;                // +0x50
	cPropMapRef_009399CB map3;            // +0x54
	cObjRef_009399CB obj3;                // +0x58
	char pad_0x5c[0x80];
	char itemDC[0x20];           // +0xDC
	char itemFC[0x20];           // +0xFC
};

#pragma code_seg(".text$009399CB")
bool cHitMan_009399CB::Init()
{
	if (!inited)
	{
		dir.Attach(itemDC);
		dir.Attach(itemFC);
		cSvcPtr_009399CB service;
		svc = service.p;
		list = new sHitList_009399CB;

		{
			Triple_009399CB id = { 0xEBFEE345, 0xFC45CAF7, 0x0BFD8404 };
			cISndPropMap_009399CB *propMap = new cPropMapKeyed3A_009399CB(&id);
			propMap->QueryInterface(0x456B8F1D, map1.AsPPVoid());
			cResPtr_009399CB res;
			res.p->Register(&id, map1);
			map1->QueryInterface(0xEBB10CDD, obj1.AsPPVoid());
		}
		{
			Triple_009399CB id = { 0x0B8D821A, 0xFC45CAF7, 0xAB903A1B };
			cISndPropMap_009399CB *propMap = new cPropMapKeyed3B_009399CB(&id);
			propMap->QueryInterface(0x456B8F1D, map2.AsPPVoid());
			cResPtr_009399CB res;
			res.p->Register(&id, map2);
			map2->QueryInterface(0xEBB10CDD, obj2.AsPPVoid());
			for (int i = 0; i < 54; i++)
			{
				uint32_t key = kHitPropsA_009399CB[i].key;
				propMap->SetProperty(key, cSndUint32Value_009399CB(kHitPropsA_009399CB[i].value));
			}
		}
		{
			Triple_009399CB id = { 0xEBFEE345, 0xFC45CAF7, 0xCB954E2C };
			cISndPropMap_009399CB *propMap = new cPropMapKeyed3B_009399CB(&id);
			propMap->QueryInterface(0x456B8F1D, map3.AsPPVoid());
			cResPtr_009399CB res;
			res.p->Register(&id, map3);
			map3->QueryInterface(0xEBB10CDD, obj3.AsPPVoid());
			{
				uint32_t key = 0xFF4C97BE;
				propMap->SetProperty(key, cSndUint32Value_009399CB(0));
			}
			for (uint32_t i = 0; i < 29; i++)
			{
				uint32_t key = kHitPropsB_009399CB[i].key;
				propMap->SetProperty(key, cSndUint32Value_009399CB(kHitPropsB_009399CB[i].value));
			}
		}
		inited = true;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
