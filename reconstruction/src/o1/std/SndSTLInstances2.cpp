// flags: o1
// cSndTrack (class name inferred; factory 0x00937855 / constructor 0x0093E8F4,
// object size 0x104): the sound script ("track") interpreter. Eight interfaces:
// the primary 0xBB1BE367 (vtable 0x00AD3E48), the property store 0xFD584467 (+4),
// 0x306077D2 (+8), 0x206077D2 (+0xC), 0xAA11A64F (+0x10), 0x5B34F0AF (+0x14),
// 0xDD583E2D (+0x18, an id set) and 0xE9D00A9A (+0x1C). It embeds a sound object
// (cClass206077D2, +0xC8). All interface and member names are inferred.
// Not done here: Slot07 0x0093EAA1 (clone/copy of the property maps), Update
// 0x0093DF4C (EH function), Interpret 0x0093C229 (the instruction interpreter, "TRACK ERROR"
// strings), the vector/list/set helpers of the other instantiations; near misses
// SyncPan 0x0093B508 and SpawnChild 0x0093C0EC are in dec/w4_near_track.cpp.
// Lessons: the original used out-of-line smart pointer copy/assign (cSndRef below);
// the interfaces other than the primary have vtables of their own (the primary is
// novtable); `bool ok = f(); if (!ok)` and early returns with smart pointers change the
// register allocation, so several functions are written in that shape on purpose.
#include <list>
#include <vector>
#include <set>
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include <new>
#include "gzcom.h"
class cI206077D2;

// (as in w3_sndvalue.cpp)
class cSndValue
{
public:
	virtual ~cSndValue() {}
	virtual bool CopyFrom(const cSndValue *other) = 0;
	virtual bool Assign(const cSndValue &other) = 0;
	virtual cSndValue *CloneInto(void *buffer) const = 0;
	virtual uint32_t GetType() const = 0;
	virtual uint32_t GetSize() const = 0;
	virtual uint32_t GetDataSize() const = 0;
	virtual int Compare(const cSndValue &other) const = 0;
	virtual int Compare2(const cSndValue &other) const = 0;
};

template <class T, uint32_t kType> class tSndValue : public cSndValue
{
public:
	tSndValue() : value(0) {}
	tSndValue(T v) : value(v) {}
	virtual bool CopyFrom(const cSndValue *other)
	{
		if (other && other->GetType() == GetType())
		{
			value = static_cast<const tSndValue *>(other)->value;
			return true;
		}
		return false;
	}
	virtual bool Assign(const cSndValue &other)
	{
		if (other.GetType() == GetType())
		{
			value = static_cast<const tSndValue &>(other).value;
			return true;
		}
		return false;
	}
	virtual cSndValue *CloneInto(void *buffer) const
	{
		if (buffer)
			new (buffer) tSndValue(*this);
		return (cSndValue *)buffer;
	}
	virtual uint32_t GetType() const { return kType; }
	virtual uint32_t GetSize() const { return sizeof(*this); }
	virtual uint32_t GetDataSize() const { return GetSize() - 4; }
	virtual int Compare(const cSndValue &other) const
	{
		const char *p = (const char *)&value;
		const char *end = p + 4;
		const char *q = (const char *)&static_cast<const tSndValue &>(other).value;
		for (; p < end; p++, q++)
		{
			if (*p < *q)
				return -1;
			if (*p > *q)
				return 1;
		}
		return 0;
	}
	virtual int Compare2(const cSndValue &other) const
	{
		const char *p = (const char *)&value;
		const char *end = p + 4;
		const char *q = (const char *)&static_cast<const tSndValue &>(other).value;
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

typedef tSndValue<uint32_t, 0xEB61E4F7> cSndUint32Value;

// A smart pointer with a real copy constructor (the property map slots are copied
// out of the vector with AddRef).
template <class T> class cSndRef
{
public:
	cSndRef() : p(0) {}
	cSndRef(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cSndRef(const cSndRef &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cSndRef()
	{
		if (p)
			p->Release();
	}
	cSndRef &operator=(T *q)
	{
		T *old = p;
		if (q != old)
		{
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	cSndRef &operator=(const cSndRef &o)
	{
		if (&o != this)
			*this = o.p;
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	T *p;
};

// a property map (as in w3_snd206077d2.cpp)
class cIPropMap : public cIGZUnknown
{
public:
	virtual bool Insert(const uint32_t &key, const cSndValue &value) = 0;     // +0x0C
	virtual bool Remove(const uint32_t &key) = 0;                             // +0x10
	virtual void Clear() = 0;                                                // +0x14
	virtual bool First(uint32_t *key, cSndUint32Value **entry) = 0;           // +0x18
	virtual bool Next(uint32_t *key, cSndUint32Value **entry) = 0;            // +0x1C
	virtual bool Find(const uint32_t &key, cSndValue &value) = 0;             // +0x20
	virtual bool Contains(const uint32_t &key) = 0;                           // +0x24
};

class cSndValue;
class cI206077D2;

// +0xC interface (same layout as the sound object's primary)
class cI206077D2 : public cIGZUnknown
{
public:
	virtual bool ResetRefCount() = 0;
	virtual bool ClearPlayer() = 0;
	virtual bool Play4(uint32_t, uint32_t, uint32_t, uint32_t) = 0;
	virtual bool Play3(uint32_t, uint32_t, uint32_t) = 0;
	virtual bool Forward43() = 0;
	virtual bool Forward41() = 0;
	virtual bool Forward42() = 0;
	virtual bool Unknown10() = 0;
	virtual uint32_t Unknown11() = 0;
	virtual uint32_t GetPlayerState() = 0;
	virtual void SetPlayerState(uint32_t state) = 0;
	virtual bool Unknown14() = 0;
	virtual bool PausePlayer() = 0;
	virtual bool IsPlayerPaused() = 0;
	virtual bool SetLooping(bool) = 0;
	virtual bool ClearLooping() = 0;
	virtual bool IsLooping() = 0;
	virtual uint32_t GetVolume() = 0;
	virtual bool SetVolume(uint32_t volume) = 0;
	virtual bool Unknown22(uint32_t, uint32_t, uint32_t) = 0;
	virtual bool Unknown23() = 0;
	virtual uint32_t GetPitch() = 0;
	virtual bool SetPitch(uint32_t pitch) = 0;
	virtual uint32_t GetPan() = 0;
	virtual bool SetPan(uint32_t pan) = 0;
	virtual uint32_t GetPlayerPosition() = 0;
	virtual bool Unknown29(uint32_t) = 0;
	virtual bool Unknown30(uint32_t) = 0;
	virtual uint32_t Unknown31() = 0;
	virtual void Unknown32(uint32_t) = 0;
	virtual bool Unknown33(cIGZString *) = 0;
	virtual bool Unknown34(uint32_t) = 0;
	virtual bool Unknown35(uint32_t, uint32_t, uint32_t) = 0;
	virtual bool Unknown36(uint32_t) = 0;
};

// The original's set<uint32_t> here is a different copy of the template from
// the one the game code uses; a distinct comparator gives it its own names.
struct cIdLess2 { bool operator()(uint32_t a, uint32_t b) const { return a < b; } };

struct cIdLessB { bool operator()(uint32_t a, uint32_t b) const { return a < b; } };
struct cIdLessC { bool operator()(uint32_t a, uint32_t b) const { return a < b; } };
struct cIdLessD { bool operator()(uint32_t a, uint32_t b) const { return a < b; } };
struct cMapLessA { bool operator()(uint32_t a, uint32_t b) const { return a < b; } };
struct cMapLessB { bool operator()(uint32_t a, uint32_t b) const { return a < b; } };
struct cMapLessC { bool operator()(uint32_t a, uint32_t b) const { return a < b; } };
#include <map>
template class std::vector<cSndRef<cIPropMap> >;
template class std::set<uint32_t, cIdLess2>;
template class std::set<uint32_t, cIdLessB>;
template class std::set<uint32_t, cIdLessC>;
template class std::set<uint32_t, cIdLessD>;
template class std::list<cRZAutoRefCount<cI206077D2> >;
template class std::map<uint32_t, cRZAutoRefCount<cIGZUnknown>, cMapLessA>;
template class std::map<uint32_t, cRZAutoRefCount<cIGZUnknown>, cMapLessB>;
template class std::map<uint32_t, cRZAutoRefCount<cIGZUnknown>, cMapLessC>;
template class std::map<int, int>;
template class std::list<uint32_t>;
template class std::vector<uint32_t>;
// @place 0093AAD2 ??$__uninitialized_fill_n@PAV?$cSndRef@VcIPropMap@@@@IV1@@_STL@@YAPAV?$cSndRef@VcIPropMap@@@@PAV1@IABV1@ABU__false_type@0@@Z
// @place 0093AFC7 ??$uninitialized_fill_n@PAV?$cSndRef@VcIPropMap@@@@IV1@@_STL@@YAPAV?$cSndRef@VcIPropMap@@@@PAV1@IABV1@@Z
// @place 0093477B ?insert@?$list@V?$cRZAutoRefCount@VcI206077D2@@@@V?$allocator@V?$cRZAutoRefCount@VcI206077D2@@@@@_STL@@@_STL@@QAE?AU?$_List_iterator@V?$cRZAutoRefCount@VcI206077D2@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcI206077D2@@@@@_STL@@@2@U32@ABV?$cRZAutoRefCount@VcI206077D2@@@@@Z
// @place 009348CE ?push_back@?$list@V?$cRZAutoRefCount@VcI206077D2@@@@V?$allocator@V?$cRZAutoRefCount@VcI206077D2@@@@@_STL@@@_STL@@QAEXABV?$cRZAutoRefCount@VcI206077D2@@@@@Z
// @place 0093AAB5 ??$fill@PAV?$cSndRef@VcIPropMap@@@@V1@@_STL@@YAXPAV?$cSndRef@VcIPropMap@@@@0ABV1@@Z
// @place 0093AAFA ??$__copy_backward@PAV?$cSndRef@VcIPropMap@@@@PAV1@H@_STL@@YAPAV?$cSndRef@VcIPropMap@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 00939DA1 ??4?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLess2@@V?$allocator@I@2@@_STL@@QAEAAV01@ABV01@@Z
// @place 0093AFAA ??$__copy_backward_ptrs@PAV?$cSndRef@VcIPropMap@@@@PAV1@@_STL@@YAPAV?$cSndRef@VcIPropMap@@@@PAV1@00ABU__false_type@0@@Z
// @place 00934BD4 ?insert@?$set@IUcIdLess2@@V?$allocator@I@_STL@@@_STL@@QAE?AU?$pair@U?$_Rb_tree_iterator@IU?$_Const_traits@I@_STL@@@_STL@@_N@2@ABI@Z
// @place 00937E7E ?erase@?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLessB@@V?$allocator@I@2@@_STL@@QAEXU?$_Rb_tree_iterator@IU?$_Nonconst_traits@I@_STL@@@2@0@Z
// @place 00938220 ?erase@?$set@IUcIdLess2@@V?$allocator@I@_STL@@@_STL@@QAEXU?$_Rb_tree_iterator@IU?$_Const_traits@I@_STL@@@2@0@Z
// @place 0093E34F ?_M_fill_insert@?$vector@V?$cSndRef@VcIPropMap@@@@V?$allocator@V?$cSndRef@VcIPropMap@@@@@_STL@@@_STL@@QAEXPAV?$cSndRef@VcIPropMap@@@@IABV3@@Z
// @place 00933EFF ??0?$_Rb_tree@IU?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@U?$_Select1st@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@UcMapLessA@@V?$allocator@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@_STL@@QAE@ABUcMapLessA@@ABV?$allocator@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@1@@Z
// @place 00937FAD ??0?$_Rb_tree@HU?$pair@$$CBHH@_STL@@U?$_Select1st@U?$pair@$$CBHH@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHH@_STL@@@2@@_STL@@QAE@ABU?$less@H@1@ABV?$allocator@U?$pair@$$CBHH@_STL@@@1@@Z
// @place 009348E8 ??0?$set@IUcIdLess2@@V?$allocator@I@_STL@@@_STL@@QAE@XZ
// @place 00939D41 ??0?$set@IUcIdLessB@@V?$allocator@I@_STL@@@_STL@@QAE@XZ
// @place 00937FD7 ?_M_insert@?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLess2@@V?$allocator@I@2@@_STL@@AAE?AU?$_Rb_tree_iterator@IU?$_Nonconst_traits@I@_STL@@@2@PAU_Rb_tree_node_base@2@0ABI0@Z
// @place 00939553 ?_M_insert@?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLessB@@V?$allocator@I@2@@_STL@@AAE?AU?$_Rb_tree_iterator@IU?$_Nonconst_traits@I@_STL@@@2@PAU_Rb_tree_node_base@2@0ABI0@Z
// @place 0093B6EE ?_M_insert@?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLessC@@V?$allocator@I@2@@_STL@@AAE?AU?$_Rb_tree_iterator@IU?$_Nonconst_traits@I@_STL@@@2@PAU_Rb_tree_node_base@2@0ABI0@Z
// @place 00937F08 ?_M_erase@?$_Rb_tree@IU?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@U?$_Select1st@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@UcMapLessA@@V?$allocator@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@Z
// @place 00937F3F ?_M_erase@?$_Rb_tree@IU?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@U?$_Select1st@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@UcMapLessB@@V?$allocator@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@Z
// @place 00937F76 ?_M_erase@?$_Rb_tree@IU?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@U?$_Select1st@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@UcMapLessC@@V?$allocator@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@Z
// @place 00937AF1 ?_M_erase@?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLessB@@V?$allocator@I@2@@_STL@@AAEXPAU?$_Rb_tree_node@I@2@@Z
// @place 00937B1E ?_M_erase@?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLessC@@V?$allocator@I@2@@_STL@@AAEXPAU?$_Rb_tree_node@I@2@@Z
// @place 00937B4B ?_M_erase@?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLessD@@V?$allocator@I@2@@_STL@@AAEXPAU?$_Rb_tree_node@I@2@@Z
// @place 009345B8 ?clear@?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLess2@@V?$allocator@I@2@@_STL@@QAEXXZ
// @place 00937C8E ?clear@?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLessB@@V?$allocator@I@2@@_STL@@QAEXXZ
// @place 00937CB7 ?clear@?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLessC@@V?$allocator@I@2@@_STL@@QAEXXZ
// @place 00937CE0 ?clear@?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLessD@@V?$allocator@I@2@@_STL@@QAEXXZ
// @place 0093823A ?clear@?$_Rb_tree@IU?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@U?$_Select1st@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@UcMapLessA@@V?$allocator@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@_STL@@QAEXXZ
// @place 00938263 ?clear@?$_Rb_tree@IU?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@U?$_Select1st@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@UcMapLessB@@V?$allocator@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@_STL@@QAEXXZ
// @place 0093828C ?clear@?$_Rb_tree@IU?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@U?$_Select1st@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@UcMapLessC@@V?$allocator@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@_STL@@QAEXXZ
// @place 00938C85 ??1?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLess2@@V?$allocator@I@2@@_STL@@QAE@XZ
// @place 00937E22 ??1?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLessB@@V?$allocator@I@2@@_STL@@QAE@XZ
// @place 00937E39 ??1?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLessC@@V?$allocator@I@2@@_STL@@QAE@XZ
// @place 00937E50 ??1?$_Rb_tree@IIU?$_Identity@I@_STL@@UcIdLessD@@V?$allocator@I@2@@_STL@@QAE@XZ
// @place 009345E1 ??1?$_List_base@V?$cRZAutoRefCount@VcI206077D2@@@@V?$allocator@V?$cRZAutoRefCount@VcI206077D2@@@@@_STL@@@_STL@@QAE@XZ
// @place 009345F8 ??1?$_Rb_tree@HU?$pair@$$CBHH@_STL@@U?$_Select1st@U?$pair@$$CBHH@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHH@_STL@@@2@@_STL@@QAE@XZ
// @place 00938591 ??1?$_Rb_tree@IU?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@U?$_Select1st@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@UcMapLessA@@V?$allocator@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@_STL@@QAE@XZ
// @place 009385A8 ??1?$_Rb_tree@IU?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@U?$_Select1st@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@UcMapLessB@@V?$allocator@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@_STL@@QAE@XZ
// @place 009385BF ??1?$_Rb_tree@IU?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@U?$_Select1st@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@UcMapLessC@@V?$allocator@U?$pair@$$CBIV?$cRZAutoRefCount@VcIGZUnknown@@@@@_STL@@@2@@_STL@@QAE@XZ
