// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice_00415960 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice_00415960 interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice_00415960, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable_00415960 (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
class __declspec(novtable) cIGZUnknownNV
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

class __declspec(novtable) cIGZString : public cIGZUnknownNV
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual cIGZString &Sprintf(const char *format, ...) = 0;
};


// --- cRZString (work/w2_rzstring_v5.h)
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	void MakeLower();
	cIGZString &CopyAssign_00415960(const cIGZString &other);   // 0x0090E230 (non-virtual alias of operator=)

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual cIGZString &Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};


class cIGZIStream_00415960;
class cIGZOStream_00415960;

class cIGZOStream_00415960 : public cIGZUnknown
{
public:
	virtual void Flush() = 0;
	virtual bool SetSint8_00415960(int8_t value) = 0;
	virtual bool SetUint8_00415960(uint8_t value) = 0;
	virtual bool SetSint16_00415960(int16_t value) = 0;
	virtual bool SetUint16_00415960(uint16_t value) = 0;
	virtual bool SetSint32_00415960(int32_t value) = 0;
	virtual bool SetUint32_00415960(uint32_t value) = 0;
	virtual bool SetSint64_00415960(int64_t value) = 0;
	virtual bool SetUint64_00415960(uint64_t value) = 0;
	virtual bool SetFloat32_00415960(float value) = 0;
	virtual bool SetFloat64_00415960(double value) = 0;
	virtual bool SetRZCharStr_00415960(const char *str) = 0;
	virtual bool SetGZStr_00415960(const cIGZString &str) = 0;
	virtual bool SetGZSerializable_00415960(const cIGZUnknown &data) = 0;
	virtual bool SetVoid_00415960(const void *buffer, uint32_t size) = 0;
	virtual bool GetError() = 0;
};

class cIGZIStream_00415960 : public cIGZUnknown
{
public:
	virtual bool Skip(uint32_t n) = 0;
	virtual bool GetSint8_00415960(int8_t &v) = 0;
	virtual bool GetUint8_00415960(uint8_t &v) = 0;
	virtual bool GetSint16_00415960(int16_t &v) = 0;
	virtual bool GetUint16_00415960(uint16_t &v) = 0;
	virtual bool GetSint32_00415960(int32_t &v) = 0;
	virtual bool GetUint32_00415960(uint32_t &v) = 0;
	virtual bool GetSint64_00415960(int64_t &v) = 0;
	virtual bool GetUint64_00415960(uint64_t &v) = 0;
	virtual bool GetFloat32_00415960(float &v) = 0;
	virtual bool GetFloat64_00415960(double &v) = 0;
	virtual bool GetRZCharStr_00415960(char *p, uint32_t max) = 0;
	virtual bool GetGZStr_00415960(cIGZString &s) = 0;
	virtual bool GetGZSerializable_00415960(cIGZUnknown &s) = 0;
	virtual bool GetVoid_00415960(void *p, uint32_t size) = 0;
	virtual bool GetError() = 0;
};

class cIGZSerializable_00415960 : public cIGZUnknown
{
public:
	virtual bool Write(cIGZOStream_00415960 &out) = 0;
	virtual bool Read(cIGZIStream_00415960 &in) = 0;
	virtual uint32_t GetGZCLSID() = 0;
};

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_00415960
{
	int32_t a, b, c;
	sTextKey_00415960() : a(0), b(0), c(0) {}
};

class cTextRefBase_00415960 : public cRZString
{
public:
	cTextRefBase_00415960();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_00415960(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey_00415960(sTextKey_00415960 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};
// (vtable 0xA812F8; the constructor at 0x00417A30 takes a char*)
class cTextRef_00415960 : public cTextRefBase_00415960
{
public:
	cTextRef_00415960() {}
	cTextRef_00415960(const char *s);     // 0x00417A30
	virtual cIGZString &operator=(const cIGZString &other) { return CopyAssign_00415960(other); }
};

class cISC4AdviceSubject_00415960;
// interface cISC4Advice_00415960 (0x8A09F5F5), method order as in the vtable at 0x00A808B8
class cISC4Advice_00415960 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual bool Clone_00415960(cISC4Advice_00415960 **out) = 0;
	virtual int32_t GetMood_00415960() = 0;
	virtual int32_t GetPriority_00415960() = 0;
	virtual bool GetTrigger_00415960() = 0;
	virtual cIGZString *GetTriggerString_00415960() = 0;
	virtual int32_t GetGUID_00415960() = 0;
	virtual int32_t GetAdvisorID_00415960() = 0;
	virtual int32_t SetAdvisorID_00415960(int32_t id) = 0;
	virtual int32_t GetSessionID_00415960() = 0;
	virtual bool SetFlags_00415960(int32_t flags, bool on) = 0;
	virtual bool CheckFlags_00415960(int32_t flags) = 0;
	virtual int32_t GetFrequencyInDays_00415960() = 0;
	virtual int32_t GetTimeOutInDays_00415960() = 0;
	virtual cIGZString *GetTextTitle_00415960() = 0;
	virtual int32_t GetTextTitleGUID_00415960() = 0;
	virtual cIGZString *GetTextMessage_00415960() = 0;
	virtual int32_t GetTextMessageGUID_00415960() = 0;
	virtual bool DoLink_00415960(const cIGZString &name) = 0;
	virtual void NotifyGlobalEffectTriggerChanged_00415960() = 0;
	virtual bool SetEventSubject_00415960(cISC4AdviceSubject_00415960 *subject) = 0;
	virtual cISC4AdviceSubject_00415960 *GetEventSubject_00415960() = 0;
	virtual int32_t GetEventID_00415960() = 0;
	virtual int32_t GetCommandID_00415960() = 0;
	virtual bool UpdateText_00415960() = 0;
};


// ---- cSC4Advisor_00415960 (Mac: cSC4Advisor_00415960, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase_00415960 (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor_00415960 (0xA811B0), +0xC cIGZSerializable_00415960
// (0xA81194), +0x10 cIGZMessageTarget_00415960 (0xA81184), members from +0x14.
#include <map>
#include <list>


// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T> class cAdvRef_00415960
{
public:
	cAdvRef_00415960() : p(0) {}
	cAdvRef_00415960(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_00415960(const cAdvRef_00415960 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_00415960()
	{
		if (p)
			p->Release();
	}
	cAdvRef_00415960 &operator=(const cAdvRef_00415960 &o)
	{
		if (&o != this)
		{
			T *q = o.p;
			T *old = p;
			if (q != old)
			{
				if (q)
					q->AddRef();
				p = q;
				if (old)
					old->Release();
			}
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	void **AsPPVoid()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}
	T *p;
};

class cIGZMessage2_00415960;
class cIGZMessageTarget_00415960 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_00415960 *msg) = 0;
};

class cRZMessage2Standard_00415960 : public cIGZUnknown
{
public:
	cRZMessage2Standard_00415960();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType_00415960(uint32_t type);                 // +0x14
	virtual bool OpEq_00415960(const cRZMessage2Standard_00415960 &other) const;
	virtual bool OpLess_00415960(const cRZMessage2Standard_00415960 &other) const;
	virtual bool GetHasData1_00415960() const;
	virtual uint32_t GetData1_00415960() const;
	virtual void *GetVoid1() const;
	virtual void SetData1_00415960(uint32_t data);                // +0x2C
	virtual void SetVoid1_00415960(void *data);
	virtual bool GetHasData2_00415960() const;
	virtual uint32_t GetData2_00415960() const;
	virtual void *GetVoid2_00415960() const;
	virtual void SetData2_00415960(uint32_t data);                // +0x40
	virtual void SetVoid2_00415960(void *data);
	virtual bool GetHasData3_00415960() const;
	virtual uint32_t GetData3_00415960() const;
	virtual void *GetVoid3_00415960() const;
	virtual void SetData3_00415960(uint32_t data);
	virtual void SetVoid3_00415960(void *data);
	virtual bool GetHasData4_00415960() const;
	virtual uint32_t GetData4_00415960() const;
	virtual void *GetVoid4_00415960() const;
	virtual void SetData4_00415960(uint32_t data);
	virtual void SetVoid4_00415960(void *data);
	virtual bool GetHasString_00415960() const;
	virtual bool GetString_00415960(uint32_t iid, void **outPtr);
	virtual void SetString_00415960(cIGZString *str);
	virtual bool GetHasIGZUnknown_00415960() const;
	virtual cIGZUnknown *GetIGZUnknown_00415960();
	virtual void SetIGZUnknown_00415960(cIGZUnknown *unknown);    // +0x84
};

class cISC4Advisor_00415960 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual int32_t GetID() const = 0;
	virtual cTextRef_00415960 *GetName_00415960() const = 0;
	virtual void SetName_00415960(const cIGZString &name) = 0;
	virtual cTextRef_00415960 *GetPersonalName_00415960() const = 0;
	virtual void SetPersonalName_00415960(const cIGZString &name) = 0;
	virtual void *GetCurrentAdvices_00415960() const = 0;
	virtual void *GetCurrentAdvices_00415960() = 0;
	virtual cISC4Advice_00415960 *GetAdviceByGUID_00415960(int32_t guid) = 0;
	virtual cISC4Advice_00415960 *GetAdviceBySessionID_00415960(int32_t sessionID) const = 0;
	virtual bool Simulate_00415960(int32_t mode) = 0;
	virtual int32_t GetHeadAnimCount_00415960(bool gender) = 0;
	virtual bool SetHeadAnim_00415960(bool gender, int32_t anim) = 0;
	virtual int32_t GetHeadAnimID_00415960(int32_t index) = 0;
	virtual bool PushEvent_00415960(int32_t guid, cIGZUnknown *subject) = 0;
	virtual bool CommandWouldTrigger_00415960(uint32_t commandID) = 0;
	virtual bool RetireAdvice_00415960(cISC4Advice_00415960 *advice) = 0;

	bool InitBase_00415960(int32_t id);               // 0x00410100 (non-virtual alias of cSC4Advisor_00415960::Init, for calls)
	bool ShutdownBase_00415960();                     // 0x0040ED30 (non-virtual alias of cSC4Advisor_00415960::Shutdown, for calls)
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_00415960
{
	cAdvRef_00415960<cISC4Advice_00415960> advice;
	int32_t f4, f8, fc;
};

struct cAdviceLess_00415960
{
	bool operator()(const cAdvRef_00415960<cISC4Advice_00415960> &a, const cAdvRef_00415960<cISC4Advice_00415960> &b) const;   // 0x0040D990
};

class cSC4Advisor_00415960 : public cRZUnknown, public cISC4Advisor_00415960, public cIGZSerializable_00415960, public cIGZMessageTarget_00415960
{
public:
	cSC4Advisor_00415960();                           // 0x0040FEA0
	virtual ~cSC4Advisor_00415960();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cTextRef_00415960 *GetName_00415960() const;
	virtual void SetName_00415960(const cIGZString &name);
	virtual cTextRef_00415960 *GetPersonalName_00415960() const;
	virtual void SetPersonalName_00415960(const cIGZString &name);
	virtual void *GetCurrentAdvices_00415960() const;
	virtual void *GetCurrentAdvices_00415960();
	virtual cISC4Advice_00415960 *GetAdviceByGUID_00415960(int32_t guid);
	virtual cISC4Advice_00415960 *GetAdviceBySessionID_00415960(int32_t sessionID) const;
	virtual bool Simulate_00415960(int32_t mode);
	virtual int32_t GetHeadAnimCount_00415960(bool gender);
	virtual bool SetHeadAnim_00415960(bool gender, int32_t anim);
	virtual int32_t GetHeadAnimID_00415960(int32_t index);
	virtual bool PushEvent_00415960(int32_t guid, cIGZUnknown *subject);
	virtual bool CommandWouldTrigger_00415960(uint32_t commandID);
	virtual bool RetireAdvice_00415960(cISC4Advice_00415960 *advice);

	virtual bool Write(cIGZOStream_00415960 &out);
	virtual bool Read(cIGZIStream_00415960 &in);
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cIGZMessage2_00415960 *msg);

	virtual void simulate_day_00415960();             // Mac names
	virtual void simulate_day_events_00415960();
	virtual void simulate_month_00415960();

	void PostAdvisorMessage_00415960(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation_00415960(sAdviceEntry_00415960 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation_00415960(sAdviceEntry_00415960 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase_00415960();                  // 0x0040F460 (non-virtual alias of simulate_day_00415960, for calls)

protected:
	int32_t m14;                              // +0x14
	cTextRef_00415960 mName;                           // +0x18
	cTextRef_00415960 mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::map<uint32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef_00415960<cISC4Advice_00415960>, int32_t, cAdviceLess_00415960> mPending;   // +0x78
	std::vector<sAdviceEntry_00415960> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_00415960<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};



// the derived advisor class (Mac name: cSC4AdvisorBase_00415960; vtable 0xA812CC)
class cSC4AdvisorBase_00415960 : public cSC4Advisor_00415960
{
public:
	cSC4AdvisorBase_00415960();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase_00415960();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cIGZMessage2_00415960 *msg);
	virtual void simulate_day_00415960();
	virtual void simulate_month_00415960();
	virtual void update_variables_00415960();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

// ---- stand-in service interfaces (only the used slots)
class cISC4SimpleOccupant_00415960 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_00415960() = 0; virtual void *AsPropertyHolder_00415960() = 0;
	virtual int32_t GetType() = 0;                      // +0x1C
	virtual void S08() = 0; virtual void S09_00415960() = 0; virtual void S10_00415960() = 0; virtual void S11_00415960() = 0;
	virtual void S12() = 0; virtual void S13_00415960() = 0; virtual void S14_00415960() = 0; virtual void S15_00415960() = 0;
	virtual void S16() = 0; virtual void S17_00415960() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsOccupantGroup_00415960(uint32_t group) = 0;   // +0x58
};

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode_00415960
{
	char color;
	sRbNode_00415960 *parent, *left, *right;
	int32_t key, value;
};
inline sRbNode_00415960 *RbInc_00415960(sRbNode_00415960 *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode_00415960 *y = x->parent;
		while (x == y->right)
		{
			x = y;
			y = y->parent;
		}
		if (x->right != y)
			x = y;
	}
	return x;
}
// temporary key reference whose pointer the compiler knows is unchanged (const member)
template <class T> class cAdvKeyRef_00415960
{
public:
	cAdvKeyRef_00415960(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef_00415960()
	{
		if (p)
			p->Release();
	}
	T *const p;
};
inline const cAdvRef_00415960<cISC4Advice_00415960> &AdvKey_00415960(const cAdvKeyRef_00415960<cISC4Advice_00415960> &k)
{
	return *(const cAdvRef_00415960<cISC4Advice_00415960> *)&k;
}

// ---- cSC4AdvisorHQ_00415960 (vtable 0xA81FDC); member +0xC0 (bool)
class cSC4AdvisorHQ_00415960 : public cSC4AdvisorBase_00415960
{
public:
	cSC4AdvisorHQ_00415960() : mC0_00415960(false) {}            // inline in the factory (0x00413D40)
	virtual ~cSC4AdvisorHQ_00415960() {}                // scalar deleting destructor at 0x00413D90

	virtual bool Init(int32_t id);             // 0x00415A00
	virtual bool Shutdown();                   // 0x00413EE0
	virtual uint32_t GetGZCLSID();             // 0x00413D30
	virtual bool DoMessage(cIGZMessage2_00415960 *msg); // 0x00415960
	virtual void update_variables_00415960();           // 0x00415480
	void update_occupant_variables_00415960();          // 0x00414290
protected:
	bool mC0_00415960;                                  // +0xC0
};

#pragma code_seg(".text$00415960")
bool cSC4AdvisorHQ_00415960::DoMessage(cIGZMessage2_00415960 *pmsg)
{
	cRZMessage2Standard_00415960 *msg = (cRZMessage2Standard_00415960 *)pmsg;
	switch (msg->GetType())
	{
	case 0xCA8F3DB6:
		if (mBC & 1)
			update_occupant_variables_00415960();
		mBC = 0;
		cSC4AdvisorBase_00415960::DoMessage(pmsg); break;
	case 0x99EF1142:
	case 0x99EF1143:
	{
		cISC4SimpleOccupant_00415960 *occ = (cISC4SimpleOccupant_00415960 *)msg->GetVoid1();
		if (occ->GetType() == 0x278128A0)
		{
			if (mBC == 0)
				PostAdvisorMessage_00415960(0, 0);
			mBC |= 1;
		}
		cSC4AdvisorBase_00415960::DoMessage(pmsg); break;
	}
	default: return cSC4AdvisorBase_00415960::DoMessage(pmsg);
	}
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
