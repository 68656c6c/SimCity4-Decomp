#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#include "cISCResExemplarCohort.h"
#include "cGZPersistResourceKey.h"
struct I67_0067C380 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void S14(int);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void S2c(int);
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void S40(int);
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void S90(int); };
struct C67_0067C380 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool GetClassObject(unsigned, unsigned, I67_0067C380**); };
struct Q67_0067C380 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Post(I67_0067C380*, int); };
struct M67_0067C380 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool Get(unsigned, unsigned, Q67_0067C380**); };
struct SP67_0067C380 { Q67_0067C380* p; void Dtor(); };
C67_0067C380* FUN_0090ddf1_0067C380();
M67_0067C380* FUN_008793ec_0067C380();
#pragma code_seg(".text$0067C380")
static __declspec(noinline) void FUN_0067c380_0067C380(int a, cGZPersistResourceKey* s, int e)
{
    I67_0067C380* p;
    if (FUN_0090ddf1_0067C380()->GetClassObject(0x46df45e7, 0x65297976, &p)) {
        SP67_0067C380 sp;
        sp.p = 0;
        M67_0067C380* m = FUN_008793ec_0067C380();
        if (m) m->Get(0x4fa845b, 0x652294c7, &sp.p);
        p->S14(a);
        p->S2c(s->group);
        p->S40(s->instance);
        if (e) p->S90(e);
        sp.p->Post(p, 0);
        p->Release();
        sp.Dtor();
    }
}
#pragma code_seg()
struct O67_0067C380 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
struct W67_0067C380 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Fill(cGZPersistResourceKey*); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void Changed(int);
    char unknown_0x04[0x2c];
    O67_0067C380* m30;
    void SetParent(O67_0067C380* o, bool notify);
};
#pragma code_seg(".text$0067C430")
void W67_0067C380::SetParent(O67_0067C380* o, bool notify)
{
    if (o != m30) {
        if (o) o->AddRef();
        if (m30) m30->Release();
        m30 = o;
        Changed(0);
        if (notify) {
            cGZPersistResourceKey s;
            s.type = 0;
            s.group = 0;
            s.instance = 0;
            Fill(&s);
            FUN_0067c380_0067C380(0x853d11f1, &s, (int)this);
        }
    }
}
#pragma code_seg()

#pragma code_seg()
struct W67_0067C510 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Fill(cGZPersistResourceKey*); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void Changed(int);
    char unknown_0x04[0x2c];
    O67_0067C380* m30;
    void SetCohort(O67_0067C380* o, bool notify);
};
#pragma code_seg(".text$0067C510")
void W67_0067C510::SetCohort(O67_0067C380* o, bool notify)
{
    if (o != m30) {
        if (o) o->AddRef();
        if (m30) m30->Release();
        m30 = o;
        Changed(0);
        if (notify) {
            cGZPersistResourceKey s;
            s.type = 0;
            s.group = 0;
            s.instance = 0;
            Fill(&s);
            FUN_0067c380_0067C380(0xc53d10aa, &s, (int)this);
        }
    }
}
#pragma code_seg()

#include <vector>
#include <algorithm>
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
struct Prop5_0067DA00 { virtual void v0(); virtual void AddRef(); virtual void Release(); virtual unsigned GetID(); };
struct Ref5_0067DA00 {
    Prop5_0067DA00 *p;
    Ref5_0067DA00() : p(0) {}
    Ref5_0067DA00 &operator=(Prop5_0067DA00 *o);          // 0x5447B0
};
struct Pair5_0067DA00 { unsigned id; Ref5_0067DA00 ref; };
struct Less5_0067DA00 { Less5_0067DA00() {} bool operator()(const Pair5_0067DA00 &a, const Pair5_0067DA00 &b) const { return a.id < b.id; } };
struct Prim5_0067DA00 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Fill(cGZPersistResourceKey *); char pad[0x18]; };
struct Holder5_0067DA00 {
    virtual void AddProperty(Prop5_0067DA00 *p, bool notify);
    char pad[0x14];
    std::vector<Pair5_0067DA00> v;
    void Check(Prop5_0067DA00 *p, bool notify);  // 0x5FF6D0
};
struct Outer5_0067DA00 : Prim5_0067DA00, Holder5_0067DA00 {
    void AddProperty(Prop5_0067DA00 *p, bool notify);
};
#pragma code_seg(".text$0067DA00")
void Outer5_0067DA00::AddProperty(Prop5_0067DA00 *p, bool notify)
{
    if (p)
    {
        Check(p, notify);
        unsigned id = p->GetID();
        Pair5_0067DA00 pr;
        pr.id = id;
        std::vector<Pair5_0067DA00>::iterator end = v.end();
        std::vector<Pair5_0067DA00>::iterator it = std::lower_bound(v.begin(), end, pr, Less5_0067DA00());
        if (it == end || it->id != id)
        {
            p->AddRef();
            pr.ref.p = p;
            v.insert(it, pr);
        }
        else
            it->ref = p;
        if (notify)
        {
            cGZPersistResourceKey s;
            s.type = 0;
            s.group = 0;
            s.instance = 0;
            Fill(&s);
            FUN_0067c380_0067C380(0x853d11f1, &s, (int)this);
        }
        if (pr.ref.p)
            pr.ref.p->Release();
    }
}
#pragma code_seg()
struct Outer5b_0067DA00 : Prim5_0067DA00, Holder5_0067DA00 {
    void AddProperty(Prop5_0067DA00 *p, bool notify);
};
#pragma code_seg(".text$0067DCE0")
void Outer5b_0067DA00::AddProperty(Prop5_0067DA00 *p, bool notify)
{
    if (p)
    {
        Check(p, notify);
        unsigned id = p->GetID();
        Pair5_0067DA00 pr;
        pr.id = id;
        std::vector<Pair5_0067DA00>::iterator end = v.end();
        std::vector<Pair5_0067DA00>::iterator it = std::lower_bound(v.begin(), end, pr, Less5_0067DA00());
        if (it == end || it->id != id)
        {
            p->AddRef();
            pr.ref.p = p;
            v.insert(it, pr);
        }
        else
            it->ref = p;
        if (notify)
        {
            cGZPersistResourceKey s;
            s.type = 0;
            s.group = 0;
            s.instance = 0;
            Fill(&s);
            FUN_0067c380_0067C380(0xc53d10aa, &s, (int)this);
        }
        if (pr.ref.p)
            pr.ref.p->Release();
    }
}
#pragma code_seg()
#pragma code_seg()
#include "cRZAutoRefCount.h"
// smart pointer whose assignment is not inlined
class cPropertyRef_0067C6C0
{
public:
	cPropertyRef_0067C6C0 &operator=(cISCProperty *property);               // 0x005447B0

	cISCProperty *object;
};
struct tPropertyEntry_0067C6C0
{
	// codegen-only: assigning to the member directly swaps ebx and ebp in both callers (26 lines)
	void SetProperty(cISCProperty *newProperty) { property = newProperty; }

	uint32_t id;
	cPropertyRef_0067C6C0 property;
};
struct tPropertyKey_0067C6C0
{
	tPropertyKey_0067C6C0(uint32_t propertyId) : field_0x04(0) { id = propertyId; }
	uint32_t id;
	int field_0x04;
};
struct tPropertyLess_0067C6C0
{
	tPropertyLess_0067C6C0() {}
	bool operator()(const tPropertyEntry_0067C6C0 &entry, const tPropertyKey_0067C6C0 &key) const { return entry.id < key.id; }
};
class cSCPropertyHolder_0067C6C0
{
public:
	virtual bool RemoveProperty(uint32_t id, bool notify);         // 0x005FEBC0

	char pad_0x04[0x10];
	cISCResExemplarCohort *cohort;                                       // +0x14
	std::vector<tPropertyEntry_0067C6C0> properties;                        // +0x18
};
class cGZPersistResource_0067C6C0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void GetKey(cGZPersistResourceKey *key);                   // +0x2c
	char pad_0x04[0x18];
};
class cSCResExemplarCohort_0067C6C0 : public cGZPersistResource_0067C6C0, public cSCPropertyHolder_0067C6C0
{
public:
	virtual bool RemoveProperty(uint32_t id, bool notify);
};
class cSCResExemplar_0067C6C0 : public cGZPersistResource_0067C6C0, public cSCPropertyHolder_0067C6C0
{
public:
	virtual bool RemoveProperty(uint32_t id, bool notify);
};
#pragma code_seg(".text$0067C6C0")
// Removes a property. If the cohort has one with the same id, its property takes the place of the removed one.
bool cSCResExemplarCohort_0067C6C0::RemoveProperty(uint32_t id, bool notify)
{
	if (cSCPropertyHolder_0067C6C0::RemoveProperty(id, notify))
	{
		std::vector<tPropertyEntry_0067C6C0>::iterator last = properties.end();
		std::vector<tPropertyEntry_0067C6C0>::iterator entry = std::lower_bound(properties.begin(), last, tPropertyKey_0067C6C0(id), tPropertyLess_0067C6C0());
		if (entry != last && entry->id == id)
		{
			if (cohort && cohort->AsISCPropertyHolder()->HasProperty(id))
				entry->SetProperty(cohort->AsISCPropertyHolder()->GetProperty(id));
			else
				properties.erase(entry);
		}
		if (notify)
		{
			cGZPersistResourceKey key;     // type, group, instance
			key.type = 0;
			key.group = 0;
			key.instance = 0;
			GetKey(&key);
			FUN_0067c380_0067C380(0x853d11f1, &key, (int)this);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
#pragma code_seg(".text$0067C8C0")
bool cSCResExemplar_0067C6C0::RemoveProperty(uint32_t id, bool notify)
{
	if (cSCPropertyHolder_0067C6C0::RemoveProperty(id, notify))
	{
		std::vector<tPropertyEntry_0067C6C0>::iterator last = properties.end();
		std::vector<tPropertyEntry_0067C6C0>::iterator entry = std::lower_bound(properties.begin(), last, tPropertyKey_0067C6C0(id), tPropertyLess_0067C6C0());
		if (entry != last && entry->id == id)
		{
			if (cohort && cohort->AsISCPropertyHolder()->HasProperty(id))
				entry->SetProperty(cohort->AsISCPropertyHolder()->GetProperty(id));
			else
				properties.erase(entry);
		}
		if (notify)
		{
			cGZPersistResourceKey key;     // type, group, instance
			key.type = 0;
			key.group = 0;
			key.instance = 0;
			GetKey(&key);
			FUN_0067c380_0067C380(0xc53d10aa, &key, (int)this);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
#pragma code_seg()
// smart pointer with a copy constructor and an assignment that tests for itself
class cPropertyRef_0067C7B0
{
public:
	cPropertyRef_0067C7B0() : object(0) {}
	cPropertyRef_0067C7B0(const cPropertyRef_0067C7B0 &other) : object(other.object)
	{
		if (object)
			object->AddRef();
	}
	~cPropertyRef_0067C7B0()
	{
		if (object)
			object->Release();
	}
	cPropertyRef_0067C7B0 &operator=(cISCProperty *property)
	{
		cISCProperty *old = object;
		if (property != old)
		{
			if (property)
				property->AddRef();
			object = property;
			if (old)
				old->Release();
		}
		return *this;
	}
	cPropertyRef_0067C7B0 &operator=(const cPropertyRef_0067C7B0 &other)
	{
		if (&other != this)
			*this = other.object;
		return *this;
	}

	cISCProperty *object;
};
struct tPropertyEntry_0067C7B0
{
	uint32_t id;
	cPropertyRef_0067C7B0 property;
};
class cSCPropertyHolder_0067C7B0
{
public:
	virtual void RemoveAllProperties(bool notify);                 // 0x005FF3C0

	char pad_0x04[4];
	std::vector<tPropertyEntry_0067C7B0> ownProperties;                     // +0x08
	cISCResExemplarCohort *cohort;                                 // +0x14
	std::vector<tPropertyEntry_0067C7B0> properties;                        // +0x18
};
class cGZPersistResource_0067C7B0 { public: virtual void vfn_0x00(); char pad_0x04[0x14]; };   // vtable 0x00AD8BEC, not used here
class cSCResExemplarCohort_0067C7B0 : public cISCResExemplarCohort, public cGZPersistResource_0067C7B0, public cSCPropertyHolder_0067C7B0   // property holder at +0x1c
{
public:
	virtual void RemoveAllProperties(bool notify);
};
// A property that the cohort has too gets the cohort's value, every other one is removed.
// The loop goes on with a second iterator, "entry = next" in the for header as in the matched 0x006D2A20 (not exact without it) and
// "next = erase(entry)" as in the matched 0x0050F2C0. With ++entry in the first arm cl keeps entry + 8 as a second loop variable,
// which the original does not have.
#pragma code_seg(".text$0067C7B0")
void cSCResExemplarCohort_0067C7B0::RemoveAllProperties(bool notify)
{
	bool changed = !ownProperties.empty();
	cSCPropertyHolder_0067C7B0::RemoveAllProperties(notify);
	for (std::vector<tPropertyEntry_0067C7B0>::iterator entry = properties.begin(), next; entry != properties.end(); entry = next)
	{
		if (cohort && cohort->AsISCPropertyHolder()->HasProperty(entry->id))
		{
			entry->property = cohort->AsISCPropertyHolder()->GetProperty(entry->id);
			next = entry + 1;
		}
		else
			next = properties.erase(entry);
	}
	if (changed && notify)
	{
		cGZPersistResourceKey key;     // type, group, instance
		key.type = 0;
		key.group = 0;
		key.instance = 0;
		GetKey(key);
		FUN_0067c380_0067C380(0x853d11f1, &key, reinterpret_cast<int>(this));
	}
}
#pragma code_seg()
class cSCResExemplar_0067C7B0 : public cISCResExemplar, public cGZPersistResource_0067C7B0, public cSCPropertyHolder_0067C7B0   // property holder at +0x1c
{
public:
	virtual void RemoveAllProperties(bool notify);
};
#pragma code_seg(".text$0067C9B0")
void cSCResExemplar_0067C7B0::RemoveAllProperties(bool notify)
{
	bool changed = !ownProperties.empty();
	cSCPropertyHolder_0067C7B0::RemoveAllProperties(notify);
	for (std::vector<tPropertyEntry_0067C7B0>::iterator entry = properties.begin(), next; entry != properties.end(); entry = next)
	{
		if (cohort && cohort->AsISCPropertyHolder()->HasProperty(entry->id))
		{
			entry->property = cohort->AsISCPropertyHolder()->GetProperty(entry->id);
			next = entry + 1;
		}
		else
			next = properties.erase(entry);
	}
	if (changed && notify)
	{
		cGZPersistResourceKey key;     // type, group, instance
		key.type = 0;
		key.group = 0;
		key.instance = 0;
		GetKey(key);
		FUN_0067c380_0067C380(0xc53d10aa, &key, reinterpret_cast<int>(this));
	}
}
#pragma code_seg()
