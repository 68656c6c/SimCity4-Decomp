// flags: o1
// GZWin script-property readers (names inferred): one per window class, each applies a property bag (id -> value) to the window; they share file-static helpers that take the bag in edi and the output string in ebx (register arguments).
#include <string.h>
#include <string>
#include <list>
#include <map>
#include <utility>
#include "gzcom.h"
#include "cIGZString.h"
class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)   // inline; its out-of-line copy is 0x00408BE0
		: std::string(src, position, count), refCount(0) {}
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);
	cRZString SplitToken(const char *delimiter);                          // 0x0090E98C
	cRZString &operator=(const cRZString &src);                           // 0x00424380
	virtual ~cRZString() {}

	void MakeLower();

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
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

struct cBrowserString
{
	uint8_t data[0x14];
	void Construct();   // 0x00578390
	void Destroy() { reinterpret_cast<cRZString *>(this)->cRZString::~cRZString(); }
	std::string &Str() { return *reinterpret_cast<std::string *>(data + 4); }
};

#include <stdio.h>
#include "cRZAutoRefCount.h"
struct cResKey3 { uint32_t type; uint32_t group; uint32_t instance; };
class cPropVal;
class cWinObj;
class cIGZBtnSvc;
class cIGZGfxSys;
class cImgObj;
class cImgHolder;
class cIGZImgCache;
class cIGZImgSvc;
class cIGZResMan3;
class cTgtA;
class cTgtB;
class cTgtD;
class cTgtE;
class cTgtF;
class cTgtG;
class cTgtH;
class cTgtI;
class cTgtJ;
class cTgtC;
class cPropVal
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual void Release() = 0;   // 2
	virtual uint32_t GetType() = 0;   // 3
	virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0;
	virtual void s9() = 0; virtual void s10() = 0; virtual void s11() = 0; virtual void s12() = 0; virtual void s13() = 0;
	virtual void s14() = 0; virtual void s15() = 0; virtual void s16() = 0; virtual void s17() = 0; virtual void s18() = 0;
	virtual void s19() = 0; virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0; virtual void s23() = 0;
	virtual void s24() = 0; virtual void s25() = 0; virtual void s26() = 0; virtual void s27() = 0; virtual void s28() = 0;
	virtual void s29() = 0; virtual void s30() = 0; virtual void s31() = 0; virtual void s32() = 0; virtual void s33() = 0;
	virtual void s34() = 0; virtual void s35() = 0; virtual void s36() = 0; virtual void s37() = 0; virtual void s38() = 0;
	virtual void s39() = 0; virtual void s40() = 0; virtual void s41() = 0; virtual void s42() = 0; virtual void s43() = 0;
	virtual void s44() = 0; virtual void s45() = 0; virtual void s46() = 0; virtual void s47() = 0; virtual void s48() = 0;
	virtual void s49() = 0; virtual void s50() = 0; virtual void s51() = 0; virtual void s52() = 0; virtual void s53() = 0;
	virtual void s54() = 0;
	virtual bool GetString(cRZString *out) = 0;   // 55
	virtual void s56() = 0; virtual void s57() = 0; virtual void s58() = 0; virtual void s59() = 0; virtual void s60() = 0;
	virtual void s61() = 0; virtual void s62() = 0; virtual void s63() = 0; virtual void s64() = 0; virtual void s65() = 0;
	virtual void s66() = 0; virtual void s67() = 0; virtual void s68() = 0; virtual void s69() = 0; virtual void s70() = 0;
	virtual void s71() = 0; virtual void s72() = 0;
	virtual uint32_t *GetUIntPtr() = 0;   // 73
	virtual void s74() = 0;
	virtual int *GetSIntPtr() = 0;   // 75
};

class cWinObj
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;   // 0
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0; virtual void s7() = 0;
	virtual void s8() = 0; virtual void s9() = 0; virtual void s10() = 0; virtual void s11() = 0; virtual void s12() = 0;
	virtual void s13() = 0; virtual void s14() = 0; virtual void s15() = 0; virtual void s16() = 0; virtual void s17() = 0;
	virtual void s18() = 0; virtual void s19() = 0; virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0;
	virtual void s23() = 0; virtual void s24() = 0; virtual void s25() = 0; virtual void s26() = 0; virtual void s27() = 0;
	virtual void s28() = 0; virtual void s29() = 0; virtual void s30() = 0; virtual void s31() = 0; virtual void s32() = 0;
	virtual void s33() = 0; virtual void s34() = 0; virtual void s35() = 0; virtual void s36() = 0; virtual void s37() = 0;
	virtual void s38() = 0; virtual void s39() = 0; virtual void s40() = 0; virtual void s41() = 0; virtual void s42() = 0;
	virtual void s43() = 0; virtual void s44() = 0; virtual void s45() = 0; virtual void s46() = 0; virtual void s47() = 0;
	virtual void s48() = 0; virtual void s49() = 0; virtual void s50() = 0; virtual void s51() = 0; virtual void s52() = 0;
	virtual void SetSize(uint32_t w, uint32_t h) = 0;   // 53
	virtual void SetRect(int *r) = 0; virtual void s55() = 0; virtual void SetPos(int a, int b) = 0; virtual void s57() = 0; virtual void s58() = 0;
	virtual void s59() = 0; virtual void s60() = 0; virtual void s61() = 0; virtual void s62() = 0; virtual void s63() = 0;
	virtual void SetXX(uint32_t v) = 0; virtual void s65() = 0; virtual void s66() = 0; virtual void s67() = 0;
	virtual void SetFlagBit(uint32_t mask, bool v) = 0;   // 68
	virtual void s69() = 0; virtual void s70() = 0; virtual void s71() = 0; virtual void s72() = 0; virtual void s73() = 0;
	virtual void SetName(cRZString *s) = 0; virtual void s75() = 0; virtual void s76() = 0; virtual void s77() = 0; virtual void s78() = 0;
	virtual void s79() = 0; virtual void s80() = 0; virtual void s81() = 0; virtual void s82() = 0; virtual void s83() = 0;
	virtual void s84() = 0; virtual void s85() = 0; virtual void s86() = 0; virtual void s87() = 0; virtual void s88() = 0;
	virtual void s89() = 0; virtual void s90() = 0; virtual void s91() = 0; virtual void s92() = 0; virtual void s93() = 0;
	virtual void s94() = 0; virtual void s95() = 0; virtual void s96() = 0; virtual void s97() = 0; virtual void s98() = 0;
	virtual void s99() = 0; virtual void s100() = 0; virtual void s101() = 0; virtual void s102() = 0; virtual void s103() = 0;
	virtual void s104() = 0; virtual void s105() = 0; virtual void s106() = 0; virtual void SetRGB(uint32_t r, uint32_t g, uint32_t b) = 0; virtual void s108() = 0;
	virtual void s109() = 0; virtual void s110() = 0; virtual void s111() = 0; virtual void s112() = 0;
	virtual bool GetParam(uint32_t key, void **variant) = 0;   // 113
	virtual bool SetParam(uint32_t key, void *variant) = 0;   // 114
};

class cIGZBtnSvc
{
public:
	virtual void s0() = 0; virtual void s1() = 0; virtual void s2() = 0; virtual void s3() = 0; virtual void s4() = 0;
	virtual void *GetText(uint32_t id) = 0;   // 5
	virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0; virtual void s9() = 0; virtual void s10() = 0;
	virtual void s11() = 0; virtual void s12() = 0; virtual void s13() = 0; virtual void s14() = 0; virtual void s15() = 0;
	virtual void s16() = 0; virtual void s17() = 0; virtual void s18() = 0; virtual void s19() = 0; virtual void s20() = 0;
	virtual void s21() = 0; virtual void s22() = 0; virtual void s23() = 0; virtual void s24() = 0; virtual void s25() = 0;
	virtual void s26() = 0; virtual void s27() = 0; virtual void s28() = 0; virtual void s29() = 0; virtual void s30() = 0;
	virtual void s31() = 0; virtual void s32() = 0; virtual void s33() = 0; virtual void s34() = 0; virtual void s35() = 0;
	virtual void s36() = 0;
	virtual void *GetItem(uint32_t id) = 0;   // 37
	virtual uint32_t FindId(const cRZString &name) = 0;   // 38
};

class cIGZGfxSys
{
public:
	virtual void s0() = 0; virtual void s1() = 0; virtual void s2() = 0; virtual void s3() = 0; virtual void s4() = 0;
	virtual void s5() = 0; virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0; virtual void s9() = 0;
	virtual void s10() = 0; virtual void s11() = 0; virtual void s12() = 0; virtual void s13() = 0; virtual void s14() = 0;
	virtual void s15() = 0; virtual void s16() = 0; virtual void s17() = 0; virtual void s18() = 0; virtual void s19() = 0;
	virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0; virtual void s23() = 0; virtual void s24() = 0;
	virtual void s25() = 0; virtual void s26() = 0; virtual void s27() = 0; virtual void s28() = 0; virtual void s29() = 0;
	virtual void s30() = 0; virtual void s31() = 0; virtual void s32() = 0; virtual void s33() = 0;
	virtual uint32_t MakeColor(uint32_t r, uint32_t g, uint32_t b) = 0;   // 34
};

class cImgObj
{
public:
	virtual void s0() = 0; virtual void s1() = 0;
	virtual void Release() = 0;   // 2
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0; virtual void s7() = 0;
	virtual void s8() = 0;
	virtual uint32_t GetW() = 0;   // 9
	virtual uint32_t GetH() = 0;   // 10
	virtual void s11() = 0;
	virtual int *GetDefaultRect() = 0;   // 12
};

class cImgHolder
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual cImgObj *Get() = 0;   // 3
};

class cIGZImgCache
{
public:
	virtual void s0() = 0; virtual void s1() = 0; virtual void s2() = 0;
	virtual cImgObj *Find(const cResKey3 *key) = 0;   // 3
};

class cIGZImgSvc
{
public:
	virtual void s0() = 0; virtual void s1() = 0; virtual void s2() = 0; virtual void s3() = 0; virtual void s4() = 0;
	virtual void s5() = 0; virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0;
	virtual cIGZImgCache *GetCache() = 0;   // 9
};

class cIGZResMan3
{
public:
	virtual void s0() = 0; virtual void s1() = 0; virtual void s2() = 0;
	virtual bool GetResource(const cResKey3 *key, uint32_t iid, void **out, uint32_t a, uint32_t b) = 0;   // 3
};

class cTgtA
{
public:
	virtual void s0() = 0; virtual void s1() = 0;
	virtual void Release() = 0;   // 2
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0;
	virtual void SetCaption(void *text) = 0;   // 7
	virtual void SetX(uint32_t v) = 0;   // 8
	virtual void SetY(uint32_t v) = 0;   // 9
	virtual void SetText(void *t) = 0;   // 10
};

class cTgtB
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void SetBitmap(cRZString *path, uint32_t b, uint32_t a, uint32_t c, uint32_t d) = 0;   // 3
	virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0;
	virtual void SetCaption(void *text) = 0;   // 7
	virtual void SetX(uint32_t v) = 0;   // 8
	virtual void SetY(uint32_t v) = 0;   // 9
};

class cTgtD
{
public:
	virtual void s0() = 0; virtual void s1() = 0;
	virtual void Release() = 0;   // 2
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0; virtual void s7() = 0;
	virtual void s8() = 0; virtual void s9() = 0;
	virtual void SetColor(uint32_t which, uint32_t r, uint32_t g, uint32_t b) = 0;   // 10
	virtual void s11() = 0;
	virtual void SetMask(uint32_t mask) = 0;   // 12
};

class cTgtE
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0; virtual void s4() = 0;
	virtual void Reset(uint32_t a, uint32_t b) = 0;   // 5
	virtual void s6() = 0;
	virtual void SetFlag(uint32_t which, bool v) = 0;   // 7
	virtual void s8() = 0;
	virtual void SetColor(uint32_t which, uint32_t color) = 0;   // 9
	virtual void s10() = 0; virtual void s11() = 0; virtual void s12() = 0; virtual void s13() = 0; virtual void s14() = 0;
	virtual void s15() = 0; virtual void s16() = 0; virtual void s17() = 0; virtual void s18() = 0;
	virtual void SetTextId(uint32_t id) = 0;   // 19
	virtual void s20() = 0;
	virtual void SetMode(uint32_t m) = 0;   // 21
	virtual void s22() = 0;
	virtual void SetRange(int a, int b) = 0;   // 23
	virtual void s24() = 0;
	virtual void SetRange2(int a, int b) = 0;   // 25
};

class cTgtF
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void SetMask(uint32_t m) = 0;   // 3
	virtual void s4() = 0;
	virtual void SetColor(uint32_t which, uint32_t r, uint32_t g, uint32_t b) = 0;   // 5
	virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0; virtual void s9() = 0; virtual void s10() = 0;
	virtual void s11() = 0; virtual void s12() = 0;
	virtual void SetPairs(uint32_t n, int *p, uint32_t a, uint32_t b) = 0;   // 13
};

class cTgtG
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0;
	virtual void SetImage(cImgObj *img) = 0;   // 4
	virtual void s5() = 0;
	virtual void SetAlpha(uint32_t which, float a) = 0;   // 6
	virtual void s7() = 0;
	virtual void SetRect(int *r) = 0;   // 8
	virtual void s9() = 0; virtual void s10() = 0;
	virtual void SetFlag(uint32_t which, bool v) = 0;   // 11
};

class cTgtH
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0; virtual void s4() = 0;
	virtual void SetPage(int v) = 0;   // 5
	virtual void SetMin(int v) = 0;   // 6
	virtual void s7() = 0;
	virtual void SetMax(int v) = 0;   // 8
	virtual void s9() = 0;
	virtual void SetOrientation(uint32_t v) = 0;   // 10
	virtual void s11() = 0;
	virtual void SetImage(cImgObj *img, int *rect) = 0;   // 12
};

class cTgtI
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0; virtual void s4() = 0;
	virtual void SetMode(int v) = 0;   // 5
	virtual void s6() = 0;
	virtual void SetRange(int lo, int hi) = 0;   // 7
	virtual void s8() = 0;
	virtual void SetOrientation(uint32_t v) = 0;   // 9
	virtual void s10() = 0;
	virtual void SetLine(uint32_t v) = 0;   // 11
	virtual void s12() = 0;
	virtual void SetPage(uint32_t v) = 0;   // 13
	virtual void s14() = 0;
	virtual void SetThumb(int a, int b) = 0;   // 15
	virtual void s16() = 0;
	virtual void SetImage(int *rect, cImgObj *img, uint32_t flags) = 0;   // 17
};

class cTgtJ
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0;
	virtual void SetText(void *text) = 0;   // 4
	virtual void SetColorA(uint32_t which, uint32_t color) = 0;   // 5
	virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0;
	virtual void SetFlagA(bool v) = 0;   // 9
	virtual void s10() = 0;
	virtual void SetStyle(uint32_t v) = 0;   // 11
	virtual void s12() = 0; virtual void s13() = 0;
	virtual void SetColorB(uint32_t which, uint32_t color) = 0;   // 14
	virtual void s15() = 0; virtual void s16() = 0;
	virtual void SetColorC(uint32_t color) = 0;   // 17
	virtual void s18() = 0;
	virtual void SetAlpha(float a) = 0;   // 19
	virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0; virtual void s23() = 0; virtual void s24() = 0;
	virtual void SetX(uint32_t v) = 0;   // 25
	virtual void s26() = 0; virtual void s27() = 0;
	virtual void SetFlagB(bool v) = 0;   // 28
	virtual void SetY(uint32_t v) = 0;   // 29
	virtual void s30() = 0;
	virtual void SetSpan(int a, int b) = 0;   // 31
	virtual void s32() = 0;
	virtual void SetInsets(int a, int b, int c, int d) = 0;   // 33
};

class cTgtC
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0;
	virtual void AddText(cRZString *text, uint32_t flags) = 0;   // 4
	virtual void s5() = 0; virtual void s6() = 0;
	virtual void Clear() = 0;   // 7
	virtual void s8() = 0; virtual void s9() = 0;
	virtual void SetText(void *t) = 0;   // 10
	virtual void SetImage(cImgObj *img) = 0;   // 11
};

struct PropEntry { uint32_t id; cPropVal *value; };
struct PropBag { PropEntry *begin; PropEntry *end; };
// (variant objects of 0x14 bytes, by what they hold; constructors only called)
struct cVarUInt { uint8_t data[0x14]; cVarUInt(uint32_t value); };                                  // 0x00915D6D
struct cVarBool { uint8_t data[0x14]; cVarBool(bool value); };   // 0x00915E8E
struct cVarString { uint8_t data[0x14]; cVarString(const cRZString *text); };                        // 0x00915CDE
struct cVarData { uint8_t data[0x14]; cVarData(const void *data, uint32_t size, uint32_t flags); };  // 0x00915E53
cIGZBtnSvc *RZGetBtnSvc();   // 0x00913C72
cIGZGfxSys *RZGetGfxSys();   // 0x00913C1A
class cImgSvcPtr { public: cImgSvcPtr(); ~cImgSvcPtr(); operator cIGZImgSvc *() const { return p; } private: cIGZImgSvc *p; };   // 0x00449750
class cResMan3Ptr { public: cResMan3Ptr(); ~cResMan3Ptr(); cIGZResMan3 *operator->() const { return p; } private: cIGZResMan3 *p; };   // 0x004496C0
struct cBrowserStringN { uint8_t data[0x14]; cBrowserStringN(); };   // 0x00578390

#pragma code_seg(".text$0094C222")
static __declspec(noinline) bool SetCaptionId(cWinObj *win, uint32_t id, uint32_t index)
{
	win->SetParam(index + 0xFAA3BE85, new cVarUInt(id));
	return true;
}
#pragma code_seg(".text$0094C255")
static __declspec(noinline) bool SetCaptionString(cWinObj *win, const cRZString *text, uint32_t index)
{
	win->SetParam(index + 0xFAA3BE85, new cVarString(text));
	return true;
}
#pragma code_seg(".text$0094C4E0")
static __declspec(noinline) cImgObj *LoadImg(uint32_t group, uint32_t instance)
{
	cResKey3 key;
	key.type = 0x856DDBAC;
	key.group = group;
	key.instance = instance;
	cImgSvcPtr svcPtr;
	cIGZImgSvc *svc = svcPtr;
	cIGZImgCache *cache = svc ? svc->GetCache() : 0;
	if (cache)
		return cache->Find(&key);
	cRZAutoRefCount<cImgHolder> holder;
	cResMan3Ptr resMan;
	cImgObj *result = 0;
	if (resMan->GetResource(&key, 0x06F1568E, holder.AsPPVoid(), 0, 0))
		result = holder->Get();
	return result;
}
#pragma code_seg()

#pragma code_seg(".text$0094C675")
static __declspec(noinline) bool GetPropUInt(PropBag *bag, uint32_t id, uint32_t *out)
{
	for (uint32_t i = 0, count = bag->end - bag->begin; i < count; i++)
	{
		if (bag->begin[i].id == id)
		{
			cPropVal *value = bag->begin[i].value;
			if (value && value->GetType() == 6)
			{
				*out = *bag->begin[i].value->GetUIntPtr();
				return true;
			}
		}
	}
	return false;
}

#pragma code_seg(".text$0094CCD9")
static __declspec(noinline) bool GetPropString(PropBag *bag, cRZString *out, uint32_t id)
{
	out->clear();
	for (uint32_t i = 0, count = bag->end - bag->begin; i < count; i++)
	{
		if (bag->begin[i].id == id)
		{
			cPropVal *value = bag->begin[i].value;
			if (value && value->GetType() == 0x800E)
				return bag->begin[i].value->GetString(out);
		}
	}
	return false;
}

#pragma code_seg(".text$0094D4CD")
static __declspec(noinline) bool GetPropColor(PropBag *bag, uint32_t id, uint8_t *a, uint8_t *b, uint8_t *c)
{
	cBrowserString text;
	text.Construct();
	if (GetPropString(bag, (cRZString *)&text, id))
	{
		int x, y, z;
		if (sscanf(text.Str().c_str(), "(%d,%d,%d)", &x, &y, &z) == 3)
		{
			*a = (uint8_t)x;
			*b = (uint8_t)y;
			*c = (uint8_t)z;
			text.Destroy();
			return true;
		}
	}
	text.Destroy();
	return false;
}
struct cGZRect
{
	int left, top, right, bottom;
	bool IsZero() const;   // 0x0094C49A
};

// interface 0x3AE8BAD2 of the tree list window (names inferred from what the reader passes)
class cIGZWinTreeView
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);   // +0x00
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual void SetFlag(uint32_t mask, bool value);   // +0x0C
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void SetValue_0x1C(uint32_t value);   // +0x1C
	virtual void vfn_0x20();
	virtual void SetColor_0x24(uint32_t color, uint32_t which);   // +0x24
	virtual void vfn_0x28();
	virtual void SetValue_0x2C(uint32_t value);   // +0x2C
	virtual void vfn_0x30();
	virtual void SetValue_0x34(uint32_t value);   // +0x34
	virtual void vfn_0x38();
	virtual void SetColor_0x3C(uint32_t color);   // +0x3C
	virtual void vfn_0x40();
	virtual void SetColor_0x44(uint32_t color);   // +0x44
	virtual void vfn_0x48(); virtual void vfn_0x4C();
	virtual int AddImage(cImgObj *image, const cGZRect *area);   // +0x50
	virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5C();
	virtual int AddItem(int parentId, int position, cRZString *text, uint32_t flags);   // +0x60
	virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6C(); virtual void vfn_0x70();
	virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7C();
	virtual void SetItemText(int itemId, cRZString *text);   // +0x80
	virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8C();
	virtual void SetItemImage(int itemId, int state, int imageId);   // +0x90
	virtual void vfn_0x94(); virtual void vfn_0x98();
	virtual void SetItemFont(int itemId, void *font);   // +0x9C
	virtual void vfn_0xA0(); virtual void vfn_0xA4(); virtual void vfn_0xA8();
	virtual void SetItemColor(int itemId, int state, uint32_t color);   // +0xAC
	virtual void vfn_0xB0();
	virtual void SetItemFlag(int itemId, bool value);   // +0xB4
	virtual void vfn_0xB8(); virtual void vfn_0xBC(); virtual void vfn_0xC0(); virtual void vfn_0xC4();
	virtual void vfn_0xC8(); virtual void vfn_0xCC(); virtual void vfn_0xD0(); virtual void vfn_0xD4();
	virtual void vfn_0xD8(); virtual void vfn_0xDC();
	virtual void SetItemValue_0xE0(int itemId, uint32_t value);   // +0xE0
};

typedef std::map<cRZString, int> cNameToIdMap;
typedef std::map<int, cRZString> cIdToNameMap;
typedef std::map<cRZString, void *> cNameToFontMap;
typedef std::pair<uint32_t, uint32_t> cImageKey;   // group, instance
typedef std::map<cRZString, cImageKey> cNameToImageKeyMap;
typedef std::pair<const cRZString, int> cPendingItem;   // name and id of an item whose children are still to be added

// one item of the tree, from "name:text:parent:position:4 images:4 colors:font:flag:flag"
struct cTreeItem
{
	cRZString name;
	cRZString text;
	cRZString parentName;
	int position;   // -2 first, -3 last, -4 sorted
	int images[4];
	uint32_t colors[4];
	void *font;
	bool flag_0x64;
	bool flag_0x65;
};

#pragma code_seg(".text$009586B0")
// (reads a tree list's properties; without `apply` it reads the images, the root texts and the items)
void ApplyListTreeProps(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cIGZWinTreeView> list;
	if (win->QueryInterface(0x3AE8BAD2, list.AsPPVoid()))
	{
		if (apply)
		{
			uint32_t value;
			if (GetPropUInt(bag, 0x1401, &value))
				list->SetFlag(2, value != 0);
			if (GetPropUInt(bag, 0x1402, &value))
				list->SetFlag(4, value != 0);
			if (GetPropUInt(bag, 0x1403, &value))
				list->SetFlag(8, value != 0);
			if (GetPropUInt(bag, 0x1404, &value))
				list->SetFlag(0x10, value != 0);
			if (GetPropUInt(bag, 0x1405, &value))
				list->SetValue_0x1C(value);
			if (GetPropUInt(bag, 0x1336, &value))
				list->SetValue_0x2C(value);
			if (GetPropUInt(bag, 0x1406, &value))
				list->SetValue_0x34(value);
			uint32_t red, green, blue;
			if (GetPropColor(bag, 0x133F, (uint8_t *)&red, (uint8_t *)&green, (uint8_t *)&blue))
				list->SetColor_0x3C(RZGetGfxSys()->MakeColor(red, green, blue));
			if (GetPropColor(bag, 0x408, (uint8_t *)&red, (uint8_t *)&green, (uint8_t *)&blue))
				list->SetColor_0x44(RZGetGfxSys()->MakeColor(red, green, blue));
		}
		else
		{
			cRZString line;
			uint32_t i, count;
			cNameToIdMap *imageIds = new cNameToIdMap;
			cIdToNameMap *imageNames = new cIdToNameMap;
			cNameToImageKeyMap *imageKeys = new cNameToImageKeyMap;
			for (i = 0, count = bag->end - bag->begin; i < count; i++)
			{
				if (bag->begin[i].id == 0xF016 && bag->begin[i].value->GetType() == 0x800E)
				{
					// "name:{group,instance}:(left,top,right,bottom)"
					bag->begin[i].value->GetString(&line);
					cRZString name(line.SplitToken(":"));
					cRZString keyText(line.SplitToken(":"));
					cRZString areaText(line);
					uint32_t group = 0;
					uint32_t instance = 0;
					cImgObj *image = 0;
					if (sscanf(keyText.c_str(), "{%x,%x}", &group, &instance) == 2)
						image = LoadImg(group, instance);
					imageKeys->insert(cNameToImageKeyMap::value_type(name, cImageKey(group, instance)));
					cGZRect area = { 0, 0, 0, 0 };
					sscanf(areaText.c_str(), "(%d,%d,%d,%d)", &area.left, &area.top, &area.right, &area.bottom);
					if (image)
					{
						int imageId;
						if (area.IsZero())
							imageId = list->AddImage(image, (const cGZRect *)image->GetDefaultRect());
						else
							imageId = list->AddImage(image, &area);
						imageIds->insert(cNameToIdMap::value_type(name, imageId));
						imageNames->insert(cIdToNameMap::value_type(imageId, name));
						image->Release();
					}
				}
			}
			win->SetParam(0x46C207A5, new cVarUInt((uint32_t)imageIds));
			win->SetParam(0xC6C207C8, new cVarUInt((uint32_t)imageNames));
			win->SetParam(0x66C20802, new cVarUInt((uint32_t)imageKeys));

			// item 0 is the root
			if (GetPropString(bag, &line, 0x1407))
				list->SetItemText(0, &line);
			if (GetPropString(bag, &line, 0x1408))
			{
				cNameToIdMap::iterator found = imageIds->find(line);
				list->SetItemImage(0, 0, found != imageIds->end() ? found->second : 0);
			}
			if (GetPropString(bag, &line, 0x1409))
			{
				cNameToIdMap::iterator found = imageIds->find(line);
				list->SetItemImage(0, 1, found != imageIds->end() ? found->second : 1);
			}
			if (GetPropString(bag, &line, 0x140A))
			{
				cNameToIdMap::iterator found = imageIds->find(line);
				list->SetItemImage(0, 2, found != imageIds->end() ? found->second : 2);
			}
			if (GetPropString(bag, &line, 0x140B))
			{
				cNameToIdMap::iterator found = imageIds->find(line);
				list->SetItemImage(0, 3, found != imageIds->end() ? found->second : 3);
			}
			uint32_t red, green, blue;
			if (GetPropColor(bag, 0x140C, (uint8_t *)&red, (uint8_t *)&green, (uint8_t *)&blue))
				list->SetItemColor(0, 0, RZGetGfxSys()->MakeColor(red, green, blue));
			if (GetPropColor(bag, 0x140D, (uint8_t *)&red, (uint8_t *)&green, (uint8_t *)&blue))
				list->SetItemColor(0, 1, RZGetGfxSys()->MakeColor(red, green, blue));
			if (GetPropColor(bag, 0x140E, (uint8_t *)&red, (uint8_t *)&green, (uint8_t *)&blue))
				list->SetItemColor(0, 2, RZGetGfxSys()->MakeColor(red, green, blue));
			if (GetPropColor(bag, 0x140F, (uint8_t *)&red, (uint8_t *)&green, (uint8_t *)&blue))
				list->SetItemColor(0, 3, RZGetGfxSys()->MakeColor(red, green, blue));
			cRZString caption;
			uint32_t value;
			if (GetPropUInt(bag, 0x1410, &value))
			{
				list->SetItemFont(0, RZGetBtnSvc()->GetText(value));
				SetCaptionId(win, value, 0);
			}
			else if (GetPropString(bag, &caption, 0x1410))
				SetCaptionString(win, &caption, 0);
			if (GetPropUInt(bag, 0x1411, &value))
				list->SetItemFlag(0, value == 1);
			if (GetPropUInt(bag, 0x1412, &value) && value == 1)
				list->SetItemValue_0xE0(0, 0);
			list->SetColor_0x24(RZGetGfxSys()->MakeColor(0, 0, 0), 1);

			cNameToFontMap *itemFonts = new cNameToFontMap;
			std::list<cTreeItem> items;
			for (i = 0, count = bag->end - bag->begin; i < count; i++)
			{
				if (bag->begin[i].id == 0x1102 && bag->begin[i].value->GetType() == 0x800E)
				{
					bag->begin[i].value->GetString(&line);
					cTreeItem item;
					item.name = line.SplitToken(":");
					item.text = line.SplitToken(":");
					item.parentName = line.SplitToken(":");
					cRZString positionText(line.SplitToken(":"));
					if (positionText == cRZString("first"))
						item.position = -2;
					if (positionText == cRZString("last"))
						item.position = -3;
					if (positionText == cRZString("sorted"))
						item.position = -4;
					cNameToIdMap::iterator found = imageIds->find(line.SplitToken(":"));
					item.images[0] = found != imageIds->end() ? found->second : 0;
					found = imageIds->find(line.SplitToken(":"));
					item.images[1] = found != imageIds->end() ? found->second : 1;
					found = imageIds->find(line.SplitToken(":"));
					item.images[2] = found != imageIds->end() ? found->second : 2;
					found = imageIds->find(line.SplitToken(":"));
					item.images[3] = found != imageIds->end() ? found->second : 3;
					cRZString colorText;
					int red, green, blue;
					red = green = blue = 0;
					colorText = line.SplitToken(":");
					sscanf(colorText.c_str(), "(%d,%d,%d)", &red, &green, &blue);
					item.colors[0] = RZGetGfxSys()->MakeColor(red, green, blue);
					red = green = blue = 0;
					colorText = line.SplitToken(":");
					sscanf(colorText.c_str(), "(%d,%d,%d)", &red, &green, &blue);
					item.colors[1] = RZGetGfxSys()->MakeColor(red, green, blue);
					red = green = blue = 0;
					colorText = line.SplitToken(":");
					sscanf(colorText.c_str(), "(%d,%d,%d)", &red, &green, &blue);
					item.colors[2] = RZGetGfxSys()->MakeColor(red, green, blue);
					red = green = blue = 0;
					colorText = line.SplitToken(":");
					sscanf(colorText.c_str(), "(%d,%d,%d)", &red, &green, &blue);
					item.colors[3] = RZGetGfxSys()->MakeColor(red, green, blue);
					cRZString fontName(line.SplitToken(":"));
					uint32_t fontId = RZGetBtnSvc()->FindId(fontName);
					item.font = RZGetBtnSvc()->GetText(fontId);
					itemFonts->insert(cNameToFontMap::value_type(item.name, (void *)fontId));
					item.flag_0x64 = line.SplitToken(":") == cRZString("yes");
					item.flag_0x65 = line == cRZString("yes");
					items.push_back(item);
				}
			}
			win->SetParam(0x86C21DA0, new cVarUInt((uint32_t)itemFonts));

			// add the items, starting with the children of "Root"
			cNameToIdMap *itemIds = new cNameToIdMap;
			cIdToNameMap *itemNames = new cIdToNameMap;
			std::list<cPendingItem> pending;
			pending.push_back(cPendingItem(cRZString("Root"), 0));
			while (!pending.empty())
			{
				cPendingItem parent(pending.back());
				// (the binary keeps the end of the list in a register across the comparisons)
				std::list<cTreeItem>::iterator it = items.begin(), last = items.end();
				for (; it != last; ++it)
				{
					if (it->parentName == parent.first)
						break;
				}
				if (it != last)
				{
					cTreeItem item(*it);
					int itemId = list->AddItem(parent.second, item.position, &item.text, 0);
					list->SetItemImage(itemId, 0, item.images[0]);
					list->SetItemImage(itemId, 1, item.images[1]);
					list->SetItemImage(itemId, 2, item.images[2]);
					list->SetItemImage(itemId, 3, item.images[3]);
					list->SetItemFont(itemId, item.font);
					list->SetItemColor(itemId, 0, item.colors[0]);
					list->SetItemColor(itemId, 1, item.colors[1]);
					list->SetItemColor(itemId, 2, item.colors[2]);
					list->SetItemColor(itemId, 3, item.colors[3]);
					list->SetItemFlag(itemId, item.flag_0x64);
					if (item.flag_0x65)
						list->SetItemValue_0xE0(itemId, 0);
					itemIds->insert(cNameToIdMap::value_type(item.name, itemId));
					itemNames->insert(cIdToNameMap::value_type(itemId, item.name));
					pending.push_back(cPendingItem(item.name, itemId));
					items.erase(it);
				}
				else
					pending.pop_back();
			}
			win->SetParam(0xE6C21D83, new cVarUInt((uint32_t)itemIds));
			win->SetParam(0x26C21E35, new cVarUInt((uint32_t)itemNames));
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/o1/cGZLegacyControl/GZWinPropReaders.cpp
// merge-vas: 009586B0

static __declspec(noinline) bool SetCaptionId(cWinObj *win, uint32_t id, uint32_t index);
static __declspec(noinline) bool SetCaptionString(cWinObj *win, const cRZString *text, uint32_t index);
static __declspec(noinline) cImgObj *LoadImg(uint32_t group, uint32_t instance);
#pragma code_seg()
static __declspec(noinline) bool GetPropUInt(PropBag *bag, uint32_t id, uint32_t *out);
static __declspec(noinline) bool GetPropString(PropBag *bag, cRZString *out, uint32_t id);
static __declspec(noinline) bool GetPropColor(PropBag *bag, uint32_t id, uint8_t *a, uint8_t *b, uint8_t *c);
#pragma code_seg(".text$0094D55A")
static __declspec(noinline) bool GetPropInt2(PropBag *bag, uint32_t id, int *a, int *b)
{
	cBrowserString text;
	text.Construct();
	if (GetPropString(bag, (cRZString *)&text, id))
	{
		bool ok = sscanf(text.Str().c_str(), "(%d,%d)", a, b) == 2;
		text.Destroy();
		return ok;
	}
	text.Destroy();
	return false;
}
#pragma code_seg(".text$0094D5CA")
static __declspec(noinline) bool GetPropInt4(PropBag *bag, uint32_t id, int *out)
{
	cBrowserString text;
	text.Construct();
	if (GetPropString(bag, (cRZString *)&text, id))
	{
		bool ok = sscanf(text.Str().c_str(), "(%d,%d,%d,%d)", out, out + 1, out + 2, out + 3) == 4;
		text.Destroy();
		return ok;
	}
	text.Destroy();
	return false;
}
#pragma code_seg()
#pragma code_seg(".text$0094E33B")
void ApplyColorProps_0094C1A4(cWinObj *obj, PropBag *bag, bool apply)
{
	cTgtD *target = 0;
	if (obj->QueryInterface(0xC2AFA76F, (void **)&target) && apply)
	{
		uint8_t mask = 0;
		for (uint32_t i = 0, count = bag->end - bag->begin; i < count; i++)
		{
			if (bag->begin[i].id != 0xF005)
				continue;
			cPropVal *value = bag->begin[i].value;
			if (value && value->GetType() == 6)
			{
				switch (*bag->begin[i].value->GetUIntPtr())
				{
				case 0xF006: mask |= 1; break;
				case 0x204: mask |= 2; break;
				case 0x205: mask |= 8; break;
				case 0x206: mask |= 0xF; break;
				case 0x207: mask |= 0xD; break;
				case 0x208: mask |= 0xE; break;
				case 0xF007: mask |= 4; break;
				case 0xF00B: mask |= 0x20; break;
				case 0xF00C: mask |= 0x10; break;
				case 0xF00E: mask |= 0x40; break;
				}
			}
		}
		target->SetMask(mask);
		uint32_t r, g, b;
		if (GetPropColor(bag, 0x200, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
			target->SetColor(0, r, g, b);
		if (GetPropColor(bag, 0x201, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
			target->SetColor(1, r, g, b);
		if (GetPropColor(bag, 0x202, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
			target->SetColor(2, r, g, b);
		if (GetPropColor(bag, 0x203, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
			target->SetColor(3, r, g, b);
	}
	if (target)
		target->Release();
}
#pragma code_seg()
#pragma code_seg(".text$0094D17E")
void ApplyButtonProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtC> t;
	if (win->QueryInterface(0xA13351B8, t.AsPPVoid()))
	{
		if (apply)
		{
			cBrowserString caption;
			caption.Construct();
			uint32_t id;
			if (GetPropUInt(bag, 0xF000, &id))
			{
				t->SetText(RZGetBtnSvc()->GetText(id));
				SetCaptionId(win, id, 0);
			}
			else if (GetPropString(bag, (cRZString *)&caption, 0xF000))
				SetCaptionString(win, (cRZString *)&caption, 0);
			cBrowserString imageText;
			imageText.Construct();
			if (GetPropString(bag, (cRZString *)&imageText, 0xF016))
			{
				uint32_t instance;
				sscanf(imageText.Str().c_str(), "{%x,%x}", &id, &instance);
				cImgObj *img = LoadImg(id, instance);
				if (img)
					t->SetImage(img);
				uint32_t pair[2];
				pair[0] = id;
				pair[1] = instance;
				win->SetParam(0xDAA3B860, new cVarData(pair, 8, 0x8000));
				if (img)
					img->Release();
			}
			imageText.Destroy();
			caption.Destroy();
		}
		else
		{
			t->Clear();
			cBrowserString text;
			text.Construct();
			for (uint32_t i = 0, count = bag->end - bag->begin; i < count; i++)
			{
				if (bag->begin[i].id == 0x502 && bag->begin[i].value->GetType() == 0x800E)
				{
					bag->begin[i].value->GetString((cRZString *)&text);
					t->AddText((cRZString *)&text, 0);
				}
			}
			text.Destroy();
		}
	}
}
#pragma code_seg()
#pragma code_seg(".text$0094C64E")
static __declspec(noinline) bool HasProp(PropBag *bag, uint32_t id)
{
	PropEntry *p = bag->begin;
	uint32_t i = 0;
	uint32_t count = bag->end - p;
	for (; i < count; i++, p++)
	{
		if (p->id == id)
			return true;
	}
	return false;
}
#pragma code_seg()
#pragma code_seg(".text$0094E516")
void ApplyTextProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtE> t;
	if (win->QueryInterface(0x212CDC1F, t.AsPPVoid()))
	{
		if (apply)
		{
			uint32_t c = 0;
			if (GetPropUInt(bag, 0xF003, &c))
				t->SetFlag(1, c != 0);
			if (GetPropUInt(bag, 0x300, &c))
				t->SetFlag(2, c != 0);
			if (GetPropUInt(bag, 0x301, &c))
			{
				t->SetFlag(4, c != 0);
				if (c == 0)
					win->SetFlagBit(0x20000, true);
			}
			cBrowserString text;
			text.Construct();
			{
				uint32_t w;
				if (GetPropUInt(bag, 0xF000, &w))
				{
					t->SetTextId(w);
					SetCaptionId(win, w, 0);
				}
				else if (GetPropString(bag, (cRZString *)&text, 0xF000))
					SetCaptionString(win, (cRZString *)&text, 0);
			}
			uint32_t a;
			uint32_t b;
			if (GetPropColor(bag, 0xF002, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(0, RZGetGfxSys()->MakeColor(a, b, c));
			if (GetPropColor(bag, 0xF001, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(1, RZGetGfxSys()->MakeColor(a, b, c));
			int i1;
			int i2;
			if (GetPropInt2(bag, 0xF004, &i1, &i2))
				t->SetRange(i1, i2);
			else
				t->SetRange(0, 0);
			if (GetPropInt2(bag, 0x305, &i1, &i2))
				t->SetRange2(i1, i2);
			text.Destroy();
		}
		else
		{
			uint32_t mode;
			if (GetPropUInt(bag, 0xF015, &mode))
			{
				if (mode == 0xF008)
					t->SetMode(4);
				else
					t->SetMode(mode);
			}
		}
		if (HasProp(bag, 0x304))
		{
			win->SetParam(0xDACF8F9C, new cVarBool(true));
			t->Reset(0, 0);
		}
		else
			win->SetParam(0xDACF8F9C, new cVarBool(false));
	}
}
#pragma code_seg()
#pragma code_seg(".text$00951084")
void ApplyBarProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtF> t;
	if (win->QueryInterface(0xE303E5AE, t.AsPPVoid()) && apply)
	{
		uint32_t mask = 0;
		for (uint32_t i = 0, count = bag->end - bag->begin; i < count; i++)
		{
			if (bag->begin[i].id != 0xF005)
				continue;
			cPropVal *value = bag->begin[i].value;
			if (value && value->GetType() == 6)
			{
				switch (*bag->begin[i].value->GetUIntPtr())
				{
				case 0xF009: mask |= 1; break;
				case 0xF00B: mask |= 2; break;
				case 0xF00C: mask |= 4; break;
				case 0xF00D: mask |= 0x20; break;
				}
			}
		}
		if (mask)
			t->SetMask(mask);
		uint32_t r, g, c;
		if (GetPropColor(bag, 0x1100, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&c))
			t->SetColor(1, r, g, c);
		if (GetPropColor(bag, 0x1101, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&c))
			t->SetColor(2, r, g, c);
		int pairs[32][2];
		uint32_t n = 0;
		for (uint32_t i = 0, count = bag->end - bag->begin; i < count; i++)
		{
			if (n >= 32)
				break;
			if (bag->begin[i].id == 0x1102)
			{
				cPropVal *value = bag->begin[i].value;
				if (value && value->GetType() == 0x800E)
				{
					cBrowserString text;
					text.Construct();
					bag->begin[i].value->GetString((cRZString *)&text);
					int a, b;
					sscanf(text.Str().c_str(), "(%d,%d)", &a, &b);
					pairs[n][0] = a;
					pairs[n][1] = b;
					n++;
					text.Destroy();
				}
			}
		}
		if (n)
			t->SetPairs(n, &pairs[0][0], 1, 1);
	}
}
#pragma code_seg()
__forceinline uint32_t ClampU32_0094C1A4(uint32_t a, uint32_t b) { return a <= b ? a : b; }
#pragma code_seg(".text$0094C1A4")
static __declspec(noinline) void SetParamKey(cWinObj *win, uint32_t key, const cResKey3 *data)
{
	if (win)
		win->SetParam(key, new cVarData(data, 12, 0x8000));
}
static __declspec(noinline) bool SetParamPair(cWinObj *win, uint32_t a, uint32_t b, uint32_t index);
#pragma code_seg(".text$0095002C")
void ApplyImageProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtG> t;
	if (win->QueryInterface(0xC12CEA13, t.AsPPVoid()))
	{
		if (apply)
		{
			uint32_t a;
			{
				uint32_t v;
				if (GetPropUInt(bag, 0xB00, &v))
				{
					uint32_t m = v;
					if (m > 0xFF)
						m = 0xFF;
					v = m;
					t->SetAlpha(1, (float)v * (1.0f / 255.0f));
				}
			}
			{
				uint32_t v;
				if (GetPropUInt(bag, 0xF003, &v))
					t->SetFlag(1, v != 0);
			}
			{
				uint32_t v = 0;
				if (GetPropUInt(bag, 0xB01, &v))
					t->SetFlag(2, v != 0);
			}
			{
				uint32_t v = 0;
				if (GetPropUInt(bag, 0xB02, &v))
					t->SetFlag(8, v != 0);
			}
			cBrowserString text;
			text.Construct();
			if (GetPropString(bag, (cRZString *)&text, 0xF016))
			{
				uint32_t v;
				sscanf(text.Str().c_str(), "{%x,%x}", &a, &v);
				cImgObj *img = LoadImg(a, v);
				if (img)
				{
					t->SetImage(img);
					win->SetSize(img->GetW(), img->GetH());
				}
				cResKey3 key;
				key.type = 0x856DDBAC;
				key.group = a;
				key.instance = v;
				SetParamKey(win, 0xAB428C5D, &key);
				SetParamPair(win, a, v, 0);
				if (img)
					img->Release();
			}
			text.Destroy();
		}
		else
		{
			int rect[4];
			if (GetPropInt4(bag, 0xF018, rect))
			{
				t->SetRect(rect);
				t->SetFlag(0x10, true);
			}
			else
				t->SetFlag(0x10, false);
		}
	}
}
#pragma code_seg()
#pragma code_seg(".text$0094C6C7")
static __declspec(noinline) bool GetPropSInt(PropBag *bag, uint32_t id, int *out)
{
	for (uint32_t i = 0, count = bag->end - bag->begin; i < count; i++)
	{
		if (bag->begin[i].id == id)
		{
			cPropVal *value = bag->begin[i].value;
			if (value && value->GetType() == 6)
			{
				*out = *bag->begin[i].value->GetSIntPtr();
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg(".text$00950218")
void ApplySliderProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtH> t;
	if (win->QueryInterface(0x21325207, t.AsPPVoid()))
	{
		if (apply)
		{
			int lo;
			int hi;
			if (GetPropInt2(bag, 0xC00, &lo, &hi))
			{
				if (lo > hi)
				{
					int swap = hi;
					hi = lo;
					lo = swap;
				}
				t->SetMax(hi);
				t->SetMin(lo);
			}
			uint32_t kind;
			if (GetPropUInt(bag, 0xC01, &kind))
			{
				if (kind == 0xC03)
					t->SetOrientation(2);
				else
					t->SetOrientation(1);
			}
			cBrowserString text;
			text.Construct();
			if (GetPropString(bag, (cRZString *)&text, 0xF016))
			{
				uint32_t a;
				uint32_t b;
				if (sscanf(text.Str().c_str(), "{%x,%x}", &a, &b) == 2)
				{
					cResKey3 key;
					int rect[4];
					cImgObj *img = LoadImg(a, b);
					if (img)
					{
						if (GetPropInt4(bag, 0xF018, rect))
							t->SetImage(img, rect);
						else
							t->SetImage(img, 0);
					}
					key.type = 0x856DDBAC;
					key.group = a;
					key.instance = b;
					SetParamKey(win, 0x6B4BCBD4, &key);
					SetParamPair(win, a, b, 0);
					if (img)
						img->Release();
				}
			}
			text.Destroy();
		}
		else
		{
			int mode;
			if (GetPropSInt(bag, 0x40A, &mode))
				t->SetPage(mode);
		}
	}
}
#pragma code_seg()
#pragma code_seg(".text$009503AB")
void ApplyScrollProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtI> t;
	if (win->QueryInterface(0x61325A2D, t.AsPPVoid()))
	{
		if (apply)
		{
			uint32_t v;
			int lo;
			int hi;
			if (GetPropInt2(bag, 0xC00, &lo, &hi))
			{
				if (lo > hi)
				{
					int swap = hi;
					hi = lo;
					lo = swap;
				}
				t->SetRange(lo, hi);
			}
			if (GetPropUInt(bag, 0xC01, &v))
			{
				if (v == 0xC03)
					t->SetOrientation(2);
				else
					t->SetOrientation(1);
			}
			if (GetPropUInt(bag, 0xD00, &v))
				t->SetLine(v);
			if (GetPropUInt(bag, 0xD01, &v))
				t->SetPage(v);
			int c;
			int d;
			if (GetPropInt2(bag, 0xD02, &c, &d))
				t->SetThumb(c, d);
			cBrowserString text;
			text.Construct();
			if (GetPropString(bag, (cRZString *)&text, 0xF016))
			{
				uint32_t a;
				if (sscanf(text.Str().c_str(), "{%x,%x}", &a, &v) == 2)
				{
					cResKey3 key;
					int rect[4];
					cImgObj *img = LoadImg(a, v);
					if (img)
					{
						if (GetPropInt4(bag, 0xF018, rect))
							t->SetImage(rect, img, 0);
						else
							t->SetImage(img->GetDefaultRect(), img, 0);
					}
					key.type = 0x856DDBAC;
					key.group = a;
					key.instance = v;
					SetParamKey(win, 0x6B4BCBD4, &key);
					SetParamPair(win, a, v, 0);
					if (img)
						img->Release();
				}
			}
			text.Destroy();
		}
		else
		{
			int mode;
			if (GetPropSInt(bag, 0x40A, &mode))
				t->SetMode(mode);
		}
	}
}
#pragma code_seg()
class cTgtK_0094C1A4
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0; virtual void s7() = 0;
	virtual void s8() = 0; virtual void s9() = 0;
	virtual void SetTextId(uint32_t id) = 0;   // 10
	virtual void s11() = 0;
	virtual void SetColor(uint32_t which, uint32_t color) = 0;   // 12
	virtual void s13() = 0; virtual void s14() = 0; virtual void s15() = 0; virtual void s16() = 0; virtual void s17() = 0;
	virtual void SetA(uint32_t v) = 0;   // 18
	virtual void s19() = 0; virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0;
	virtual void SetB(uint32_t v) = 0;   // 23
	virtual void s24() = 0; virtual void s25() = 0; virtual void s26() = 0; virtual void s27() = 0; virtual void s28() = 0;
	virtual void s29() = 0; virtual void s30() = 0; virtual void s31() = 0; virtual void s32() = 0;
	virtual void SetC(uint32_t v) = 0;   // 33
	virtual void s34() = 0; virtual void s35() = 0; virtual void s36() = 0;
	virtual void SetD(bool f, uint32_t color) = 0;   // 37
	virtual void s38() = 0; virtual void s39() = 0;
	virtual void SetE(int v) = 0;   // 40
	virtual void s41() = 0;
	virtual void SetF(int v) = 0;   // 42
	virtual void Reset() = 0;   // 43
	virtual void s44() = 0; virtual void s45() = 0; virtual void s46() = 0; virtual void s47() = 0; virtual void s48() = 0;
	virtual void s49() = 0; virtual void s50() = 0; virtual void s51() = 0; virtual void s52() = 0; virtual void s53() = 0;
	virtual void s54() = 0; virtual void s55() = 0; virtual void s56() = 0; virtual void s57() = 0; virtual void s58() = 0;
	virtual void s59() = 0; virtual void s60() = 0; virtual void s61() = 0; virtual void s62() = 0; virtual void s63() = 0;
	virtual void SetG(bool v) = 0;   // 64
	virtual void s65() = 0;
	virtual void SetH(uint32_t v) = 0;   // 66
	virtual void s67() = 0;
	virtual void SetI(int a, int b) = 0;   // 68
	virtual void s69() = 0; virtual void s70() = 0; virtual void s71() = 0;
	virtual void SetJ(uint32_t v) = 0;   // 72
	virtual void s73() = 0; virtual void s74() = 0; virtual void s75() = 0; virtual void s76() = 0;
	virtual void SetFlags(uint32_t v) = 0;   // 77
	virtual void s78() = 0; virtual void s79() = 0;
	virtual uint32_t GetFlags() = 0;   // 80
	virtual void SetK(uint32_t v) = 0;   // 81
	virtual void s82() = 0; virtual void s83() = 0; virtual void s84() = 0; virtual void s85() = 0; virtual void s86() = 0;
	virtual void SetImage2(cImgObj *img, const int *rect) = 0;   // 87
	virtual void SetImage1(cImgObj *img, const int *rect) = 0;   // 88
};
class cTgtL_0094C1A4
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0;
	virtual void AddText(cRZString *text, int a, int b) = 0;   // 7
	virtual void s8() = 0;
	virtual void Fn9() = 0;   // 9
	virtual void SetA(uint32_t v, bool f) = 0;   // 10
	virtual void s11() = 0; virtual void s12() = 0; virtual void s13() = 0;
	virtual void Fn14() = 0;   // 14
	virtual void s15() = 0;
	virtual void Fn16() = 0;   // 16
	virtual void SetB(bool v) = 0;   // 17
	virtual void s18() = 0; virtual void s19() = 0; virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0;
	virtual void s23() = 0; virtual void s24() = 0; virtual void s25() = 0; virtual void s26() = 0;
	virtual void SetC(uint32_t v) = 0;   // 27
	virtual void s28() = 0;
	virtual void SetD(uint32_t v) = 0;   // 29
	virtual void s30() = 0; virtual void s31() = 0; virtual void s32() = 0; virtual void s33() = 0; virtual void s34() = 0;
	virtual void SetE(bool a, bool b) = 0;   // 35
	virtual void s36() = 0; virtual void s37() = 0;
	virtual void SetCaption(void *text) = 0;   // 38
	virtual void SetColor(uint32_t which, uint32_t color) = 0;   // 39
	virtual void s40() = 0; virtual void s41() = 0;
	virtual void SetF(uint32_t color) = 0;   // 42
	virtual void s43() = 0; virtual void s44() = 0; virtual void s45() = 0; virtual void s46() = 0;
	virtual void Fn47() = 0;   // 47
	virtual void Fn48() = 0;   // 48
	virtual void s49() = 0; virtual void s50() = 0;
	virtual void SetG(bool v) = 0;   // 51
	virtual void s52() = 0;
	virtual void SetH(bool v) = 0;   // 53
	virtual void s54() = 0;
	virtual void SetColors(uint32_t c1, uint32_t c2) = 0;   // 55
	virtual void s56() = 0;
	virtual void SetI(int a, int b) = 0;   // 57
	virtual void s58() = 0;
	virtual void SetJ(int a, int b) = 0;   // 59
};
class cTgtM_0094C1A4
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0; virtual void s7() = 0;
	virtual void s8() = 0; virtual void s9() = 0; virtual void s10() = 0;
	virtual void SetCaption(void *text) = 0;   // 11
	virtual void SetColor(uint32_t which, uint32_t color) = 0;   // 12
	virtual void s13() = 0; virtual void s14() = 0; virtual void s15() = 0;
	virtual void SetA(uint32_t color) = 0;   // 16
	virtual void s17() = 0; virtual void s18() = 0; virtual void s19() = 0; virtual void s20() = 0;
	virtual void SetB(bool v) = 0;   // 21
	virtual void SetC(uint32_t color) = 0;   // 22
	virtual void s23() = 0; virtual void s24() = 0; virtual void s25() = 0; virtual void s26() = 0;
	virtual void AddText(cRZString *text, int a) = 0;   // 27
	virtual void SetD(uint32_t v, int a) = 0;   // 28
	virtual void s29() = 0; virtual void s30() = 0; virtual void s31() = 0; virtual void s32() = 0;
	virtual void SetImage(cImgObj *img, const int *rect) = 0;   // 33
	virtual void s34() = 0;
	virtual void SetE(uint32_t color) = 0;   // 35
	virtual void s36() = 0;
	virtual void SetF(uint32_t v) = 0;   // 37
	virtual void s38() = 0;
	virtual void SetG(int a, int b) = 0;   // 39
};
#pragma code_seg(".text$0094F36D")
void ApplyMProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtM_0094C1A4> t;
	if (win->QueryInterface(0x412CE496, t.AsPPVoid()))
	{
		if (apply)
		{
			cBrowserString text;
			text.Construct();
			uint32_t id;
			uint32_t group;
			if (GetPropUInt(bag, 0xF000, &id))
			{
				t->SetCaption(RZGetBtnSvc()->GetText(id));
				SetCaptionId(win, id, 0);
			}
			else if (GetPropString(bag, (cRZString *)&text, 0xF000))
				SetCaptionString(win, (cRZString *)&text, 0);
			cBrowserString imageText;
			imageText.Construct();
			if (GetPropString(bag, (cRZString *)&imageText, 0x800) && sscanf(imageText.Str().c_str(), "{%x,%x}", &group, &id) == 2)
			{
				cImgObj *img = LoadImg(group, id);
				if (img)
				{
					int rect[4];
					if (GetPropInt4(bag, 0x801, rect))
						t->SetImage(img, rect);
					else
						t->SetImage(img, 0);
				}
				SetParamPair(win, group, id, 0);
				if (img)
					img->Release();
			}
			uint32_t v;
			if (GetPropUInt(bag, 0x803, &v))
				t->SetF(v);
			int i1;
			int i2;
			if (GetPropInt2(bag, 0xF004, &i1, &i2))
				t->SetG(i1, i2);
			imageText.Destroy();
			text.Destroy();
		}
		else
		{
			uint32_t b, g, r;
			if (GetPropColor(bag, 0xF00F, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
				t->SetColor(0, RZGetGfxSys()->MakeColor(r, g, b));
			if (GetPropColor(bag, 0xF010, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
				t->SetColor(1, RZGetGfxSys()->MakeColor(r, g, b));
			if (GetPropColor(bag, 0xF011, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
				t->SetColor(2, RZGetGfxSys()->MakeColor(r, g, b));
			if (GetPropColor(bag, 0x408, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
				t->SetA(RZGetGfxSys()->MakeColor(r, g, b));
			if (GetPropColor(bag, 0x40B, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
				t->SetC(RZGetGfxSys()->MakeColor(r, g, b));
			if (GetPropColor(bag, 0x802, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
				t->SetE(RZGetGfxSys()->MakeColor(r, g, b));
			uint32_t v;
			if (GetPropUInt(bag, 0x400, &v))
				t->SetB(v == 1);
			cBrowserString text;
			text.Construct();
			for (uint32_t i = 0, count = bag->end - bag->begin; i < count; i++)
			{
				if (bag->begin[i].id == 0x502 && bag->begin[i].value->GetType() == 0x800E)
				{
					bag->begin[i].value->GetString((cRZString *)&text);
					t->AddText((cRZString *)&text, -2);
				}
			}
			if (GetPropUInt(bag, 0x501, &v))
				t->SetD(v, 1);
			text.Destroy();
		}
	}
}
struct FlagEnt_0094C1A4 { uint32_t id; uint32_t mask; };
extern const FlagEnt_0094C1A4 gFlagTblK_0094C1A4[];   // 0x00AD56C8
#pragma code_seg(".text$0094C719")
static __declspec(noinline) uint32_t ApplyFlagTable(const FlagEnt_0094C1A4 *tbl, PropBag *bag, uint32_t flags)
{
	for (; tbl->id; tbl++)
	{
		uint32_t v = 0;
		if (GetPropUInt(bag, tbl->id, &v))
		{
			flags &= ~tbl->mask;
			if (v == 1)
				flags |= tbl->mask;
		}
	}
	return flags;
}
#pragma code_seg()
// cClassFA450242 slot 3 (inferred: create a window object from a property bag), from dec/f133_create.cpp
template <int N> struct Idx_0094C1A4 {};
template <class B, int N> struct FillB_0094C1A4 : FillB_0094C1A4<B, N - 1> { virtual void f(Idx_0094C1A4<N>) = 0; };
template <class B> struct FillB_0094C1A4<B, 0> : B {};
#define SLOTU_0094C1A4(name, off, ret, args) struct name : FillB_0094C1A4<cIGZUnknown, (off) / 4 - 3> { virtual ret m args = 0; };
struct cICOMLib_0094C1A4 : public cIGZUnknown
{
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **out);
};
cICOMLib_0094C1A4 *GZCOM();   // 0x0090DDF1
SLOTU_0094C1A4(cWSetParam, 0x1c8, bool, (uint32_t key, void *var))
SLOTU_0094C1A4(cWSlot4, 0x10, void, ())
SLOTU_0094C1A4(cWSlot23, 0x5c, void, ())
SLOTU_0094C1A4(cAttachTo, 0x38, void, (cIGZUnknown *w))
class cBtnMgr_0094C1A4 : public cIGZUnknown
{
public:
	virtual cIGZUnknown *GetSub() = 0;   // 3
};
cBtnMgr_0094C1A4 *RZGetBtnWinMgr_0094C1A4();   // 0x00913C46
struct MapNode_0094C1A4 { uint32_t color; MapNode_0094C1A4 *parent; MapNode_0094C1A4 *left; MapNode_0094C1A4 *right; uint32_t key; uint32_t value; };
struct IdMap_0094C1A4
{
	MapNode_0094C1A4 *header;
	uint32_t size;
	MapNode_0094C1A4 *Find(const uint32_t *key);   // game-code find
};
MapNode_0094C1A4 *MapNext_0094C1A4(MapNode_0094C1A4 *n);   // 0x0040D4C0 (cdecl)
struct FactoryMap_0094C1A4
{
	MapNode_0094C1A4 *header;
	uint32_t size;
	MapNode_0094C1A4 *Find(const uint32_t *key);   // 0x0098129C
};
extern FactoryMap_0094C1A4 gFactoryMap_0094C1A4;   // 0x00B6358C
extern IdMap_0094C1A4 gIdMap_0094C1A4;        // 0x00B63598
typedef void (__cdecl *tApplyFn)(cIGZUnknown *w, PropBag *bag, bool apply);
struct cHostF72_0094C1A4
{
	void *vp0; void *vp4; void *vp8;
	uint32_t refs;
	cIGZUnknown *p10;
	cIGZUnknown *p14;
	cIGZUnknown *p18;
	bool flag1c;
	bool Create(PropBag *bag);   // 0x00957A9B
	void ReleaseRequest(cIGZUnknown *obj, bool request);   // 0x0094C77D
};
class cIGZImgCacheB_0094C1A4 { public: virtual void s0() = 0; virtual void s1() = 0; virtual void s2() = 0; virtual void s3() = 0;
	virtual bool GetName(const cResKey3 *key, cRZString *out) = 0; };   // 4
class cIGZImgSvcB_0094C1A4 { public: virtual void s0() = 0; virtual void s1() = 0; virtual void s2() = 0; virtual void s3() = 0; virtual void s4() = 0;
	virtual void s5() = 0; virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0;
	virtual cIGZImgCacheB_0094C1A4 *GetCache() = 0; };   // 9
class cIGZResManB_0094C1A4 { public: virtual void s0() = 0; virtual void s1() = 0; virtual void s2() = 0; virtual void s3() = 0;
	virtual bool GetResource(const cResKey3 *key, uint32_t iid, void **out, uint32_t a, uint32_t b) = 0; };   // 4
class cStrHolder_0094C1A4 { public: virtual void s0() = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };
class cImgSvcPtrB_0094C1A4 { public: cImgSvcPtrB_0094C1A4(); ~cImgSvcPtrB_0094C1A4(); operator cIGZImgSvcB_0094C1A4 *() const { return p; } private: cIGZImgSvcB_0094C1A4 *p; };   // 0x00449750
class cResManPtrB_0094C1A4 { public: cResManPtrB_0094C1A4(); ~cResManPtrB_0094C1A4(); cIGZResManB_0094C1A4 *operator->() const { return p; } private: cIGZResManB_0094C1A4 *p; };   // 0x004496C0
// reference-counted vector of strings held by a variant (vtable 0x00AD5420; QI/AddRef shared, Release at 0x0095407A)
struct VecStr133_0094C1A4
{
	void *a, *b, *c;
	void push_back(const cRZString &s);   // 0x004522F0
};
class VecHolder93_0094C1A4 : public cIGZUnknown
{
public:
	VecHolder93_0094C1A4() { vec.a = 0; vec.b = 0; vec.c = 0; refCount = 0; }
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	VecStr133_0094C1A4 vec;
	uint32_t refCount;
};
template<int N> struct Idx133_0094C1A4 {};
template<int N, class B> struct Pad133_0094C1A4 : Pad133_0094C1A4<N - 1, B> { virtual void f(Idx133_0094C1A4<N>, B *) = 0; };
template<class B> struct Pad133_0094C1A4<0, B> : B {};
struct cVarBase133_0094C1A4 { virtual void s0() = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };
struct cVarObj133_0094C1A4 : Pad133_0094C1A4<58, cVarBase133_0094C1A4> { virtual void SetUnknown(cIGZUnknown *u) = 0; };   // 61 (0xf4)
struct cVarEmpty_0094C1A4 { uint8_t data[0x14]; cVarEmpty_0094C1A4(); };   // 0x009166D4
#pragma code_seg(".text$0094C58D")
static __declspec(noinline) bool NameOfImage(uint32_t group, uint32_t instance, cRZString *out)
{
	cResKey3 key;
	key.type = 0x2026960B;
	key.group = group;
	key.instance = instance;
	cImgSvcPtrB_0094C1A4 svcPtr;
	cIGZImgSvcB_0094C1A4 *svc = svcPtr;
	cIGZImgCacheB_0094C1A4 *cache = svc ? svc->GetCache() : 0;
	if (cache)
		return cache->GetName(&key, out);
	cRZAutoRefCount<cIGZString> holder;
	cResManPtrB_0094C1A4 resMan;
	if (resMan->GetResource(&key, 0x089B7DC8, holder.AsPPVoid(), 0, 0))
	{
		*out = *holder.p;
		return true;
	}
	return false;
}
#pragma code_seg()
#pragma code_seg(".text$0095660D")
void __cdecl ApplyProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	if (apply)
	{
		uint32_t gx, gy;
		uint32_t pair[2];
		cBrowserString text;
		{
		uint32_t v;
		win->SetFlagBit(1, true);
		win->SetFlagBit(0x10000, true);
		win->SetFlagBit(0x800, false);
		win->SetFlagBit(0x20000, true);
		win->SetFlagBit(0x40000, true);
		win->SetFlagBit(4, false);
		win->SetFlagBit(0x8000, true);
		if (GetPropUInt(bag, 0xF01A, &v))
			win->SetFlagBit(1, v != 0);
		if (GetPropUInt(bag, 0xF01C, &v))
			win->SetFlagBit(0x100, v != 0);
		if (GetPropUInt(bag, 0xF01D, &v))
			win->SetFlagBit(0x200, v != 0);
		if (GetPropUInt(bag, 0xF01E, &v))
			win->SetFlagBit(0x800, v != 0);
		if (GetPropUInt(bag, 0xF025, &v))
			win->SetFlagBit(0x8000, v != 0);
		if (GetPropUInt(bag, 0xF026, &v))
			win->SetFlagBit(4, v != 0);
		if (GetPropUInt(bag, 0xF023, &v))
			win->SetFlagBit(0x80000, v != 0);
		if (GetPropUInt(bag, 0xF024, &v))
			win->SetFlagBit(0x200000, v != 0);
		if (GetPropUInt(bag, 0x100, &v))
			win->SetXX(v);
		text.Construct();
		if (GetPropString(bag, (cRZString *)&text, 0x101))
		{
			int rect[4];
			sscanf(text.Str().c_str(), "( %d, %d, %d, %d)", &rect[0], &rect[1], &rect[2], &rect[3]);
			win->SetRect(rect);
		}
		else
		{
			uint32_t g;
			if (GetPropInt2(bag, 0x102, (int *)&g, (int *)&v))
				win->SetPos(g, v);
			if (GetPropInt2(bag, 0x103, (int *)&g, (int *)&v))
				win->SetSize(g, v);
		}
			uint32_t r, g;
			if (GetPropColor(bag, 0x104, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&v))
				win->SetRGB(r, g, v);
		}
		if (GetPropString(bag, (cRZString *)&text, 0x105))
			win->SetName((cRZString *)&text);
		{
		gx = 0;
		gy = 0;
		if (GetPropString(bag, (cRZString *)&text, 0x106))
		{
			sscanf(text.Str().c_str(), "{%x,%x}", &gx, &gy);
			cBrowserString name;
			name.Construct();
			if (NameOfImage(gx, gy, (cRZString *)&name))
				win->SetName((cRZString *)&name);
			cResKey3 key;
			key.group = gx;
			key.instance = gy;
			key.type = 0x2026960B;
			SetParamKey(win, 0x0B31771A, &key);
			name.Destroy();
		}
		pair[0] = gx;
		pair[1] = gy;
		win->SetParam(0x3ACA6906, new cVarData(pair, 8, 0x8000));
		if (HasProp(bag, 0x107))
			win->SetFlagBit(0x20000, true);
		cBrowserString item;
		item.Construct();
		{
		VecHolder93_0094C1A4 *list = new VecHolder93_0094C1A4;
		list->AddRef();
		VecStr133_0094C1A4 *vp = &list->vec;
		GetPropString(bag, (cRZString *)&item, 0x108);
		vp->push_back(*(cRZString *)&item);
		GetPropString(bag, (cRZString *)&item, 0x109);
		vp->push_back(*(cRZString *)&item);
		GetPropString(bag, (cRZString *)&item, 0x10A);
		vp->push_back(*(cRZString *)&item);
		GetPropString(bag, (cRZString *)&item, 0x10B);
		vp->push_back(*(cRZString *)&item);
		GetPropString(bag, (cRZString *)&item, 0x10C);
		vp->push_back(*(cRZString *)&item);
		GetPropString(bag, (cRZString *)&item, 0x10D);
		vp->push_back(*(cRZString *)&item);
		GetPropString(bag, (cRZString *)&item, 0x10E);
		vp->push_back(*(cRZString *)&item);
		GetPropString(bag, (cRZString *)&item, 0x10F);
		vp->push_back(*(cRZString *)&item);
		cVarObj133_0094C1A4 *var = (cVarObj133_0094C1A4 *)new cVarEmpty_0094C1A4;
		var->AddRef();
		var->SetUnknown(list);
		win->SetParam(0xBACA6879, var);
		var->Release();
		list->Release();
		}
		item.Destroy();
		}
		text.Destroy();
	}
	else
	{
		uint32_t v;
		if (GetPropUInt(bag, 0xF01B, &v))
			win->SetFlagBit(2, v != 0);
		if (GetPropUInt(bag, 0xF01F, &v))
			win->SetFlagBit(0x10000, v != 0);
		if (GetPropUInt(bag, 0xF020, &v))
			win->SetFlagBit(0x20000, v != 0);
		if (GetPropUInt(bag, 0xF021, &v))
			win->SetFlagBit(0x40000, v != 0);
		if (GetPropUInt(bag, 0xF022, &v))
			win->SetFlagBit(0x100000, v != 0);
	}
}
#pragma code_seg()
#pragma code_seg(".text$00957A9B")
bool cHostF72_0094C1A4::Create(PropBag *bag)
{
	uint32_t clsid = 0;
	tApplyFn fn;
	if (GetPropUInt(bag, 0xFFFFFFFF, &clsid) && clsid != 0)
	{
		uint32_t iid = 0;
		if (!GetPropUInt(bag, 0xFFFFFFFE, &iid))
		{
			MapNode_0094C1A4 *n = gIdMap_0094C1A4.Find(&clsid);
			if (n != gIdMap_0094C1A4.header)
				iid = n->value;
		}
		cIGZUnknown **pw = &p10;
		p10 = 0;
		if (!GZCOM()->GetClassObject(clsid, 0x22ba0121, (void **)pw))
		{
			MapNode_0094C1A4 *it;
			for (it = gIdMap_0094C1A4.header->left; it != gIdMap_0094C1A4.header; it = MapNext_0094C1A4(it))
			{
				if (it->value == *(volatile uint32_t *)&iid)
					goto found;
			}
			goto fallback;
found:
			if (GZCOM()->GetClassObject(it->key, 0x22ba0121, (void **)pw))
				goto created;
fallback:
			if (!GZCOM()->GetClassObject(0x478d1e6f, 0x22ba0121, (void **)pw))
				return false;
		}
created:
		((cWSetParam *)*pw)->m(0xE85EEBDE, new cVarUInt(clsid));
		if (iid)
			((cWSetParam *)*pw)->m(0x08D6E462, new cVarUInt(iid));
		flag1c = true;
		fn = 0;
		MapNode_0094C1A4 *f = gFactoryMap_0094C1A4.Find(&iid);
		if (f != gFactoryMap_0094C1A4.header)
		{
			fn = (tApplyFn)f->value;
			if (fn)
				fn(*pw, bag, true);
		}
		ApplyProps_0094C1A4((cWinObj *)*pw, bag, true);
		ReleaseRequest(*pw, true);
		((cWSlot4 *)*pw)->m();
		if (p14)
		{
			((cAttachTo *)p14)->m(*pw);
			p14->Release();
			p14 = 0;
		}
		else
			((cAttachTo *)RZGetBtnWinMgr_0094C1A4()->GetSub())->m(*pw);
		((cWSlot23 *)*pw)->m();
		if (fn)
			fn(*pw, bag, false);
		ApplyProps_0094C1A4((cWinObj *)*pw, bag, false);
	}
	return false;
}
#pragma code_seg(".text$009505B6")
void ApplyControlProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtJ> t;
	if (win->QueryInterface(0x21335C59, t.AsPPVoid()))
	{
		if (apply)
		{
			cBrowserString caption;
			caption.Construct();
			uint32_t w;
			if (GetPropUInt(bag, 0xF000, &w))
			{
				t->SetText(RZGetBtnSvc()->GetText(w));
				SetCaptionId(win, w, 0);
			}
			else if (GetPropString(bag, (cRZString *)&caption, 0xF000))
				SetCaptionString(win, (cRZString *)&caption, 0);
			else
			{
				cRZString key("main9");
				uint32_t id = RZGetBtnSvc()->FindId(key);
				t->SetText(RZGetBtnSvc()->GetText(id));
			}
			uint32_t a;
			uint32_t b;
			if (GetPropColor(bag, 0xF00F, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&w))
				t->SetColorA(0, RZGetGfxSys()->MakeColor(a, b, w));
			if (GetPropColor(bag, 0xF010, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&w))
				t->SetColorA(1, RZGetGfxSys()->MakeColor(a, b, w));
			if (GetPropColor(bag, 0xF011, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&w))
				t->SetColorA(2, RZGetGfxSys()->MakeColor(a, b, w));
			if (GetPropColor(bag, 0xE03, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&w))
				t->SetColorB(0, RZGetGfxSys()->MakeColor(a, b, w));
			if (GetPropColor(bag, 0xE04, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&w))
				t->SetColorB(1, RZGetGfxSys()->MakeColor(a, b, w));
			if (GetPropColor(bag, 0xE05, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&w))
				t->SetColorB(2, RZGetGfxSys()->MakeColor(a, b, w));
			if (GetPropColor(bag, 0xE06, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&w))
				t->SetColorB(3, RZGetGfxSys()->MakeColor(a, b, w));
			if (GetPropColor(bag, 0xE07, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&w))
				t->SetColorC(RZGetGfxSys()->MakeColor(a, b, w));
			if (GetPropUInt(bag, 0xE08, &w))
			{
				uint32_t m = w;
				if (m > 0xFF)
					m = 0xFF;
				w = m;
				t->SetAlpha((float)w * (1.0f / 255.0f));
			}
			w = 0;
			if (GetPropUInt(bag, 0xE00, &w))
				t->SetFlagA(w != 0);
			w = 0;
			if (GetPropUInt(bag, 0xF005, &w))
			{
				switch (w)
				{
				case 0xE01: t->SetStyle(2); break;
				case 0xE02: t->SetStyle(3); break;
				case 0xF00A: t->SetStyle(1); break;
				}
			}
			cBrowserString margins;
			margins.Construct();
			if (GetPropString(bag, (cRZString *)&margins, 0xF004))
			{
				uint32_t commas = 0;
				uint32_t i = 0;
				uint32_t length = ((cRZString *)&margins)->cRZString::Strlen();
				const char *s = margins.Str().c_str();
				for (; i < length; i++)
				{
					if (s[i] == ',')
						commas++;
				}
				if (commas == 1)
				{
					int x;
					int y;
					sscanf(s, "(%d,%d)", &x, &y);
					t->SetInsets(x, y, x, y);
				}
				else if (commas == 3)
				{
					int p;
					int q;
					int r;
					int u;
					sscanf(s, "(%d,%d,%d,%d)", &p, &q, &r, &u);
					t->SetInsets(p, q, r, u);
				}
			}
			margins.Destroy();
			caption.Destroy();
		}
		else
		{
			int lo;
			int hi;
			{
				uint32_t x;
				if (GetPropUInt(bag, 0xE09, &x))
					t->SetX(x);
			}
			{
				uint32_t x;
				if (GetPropUInt(bag, 0x400, &x))
					t->SetFlagB(x != 0);
			}
			{
				uint32_t x;
				if (GetPropUInt(bag, 0xE0A, &x))
					t->SetY(x);
			}
			if (GetPropInt2(bag, 0xE0B, &lo, &hi))
				t->SetSpan(lo, hi - lo);
		}
	}
}
#pragma code_seg()
#pragma code_seg()
// ---- f168 additions ----
class cSndHookF62_0094C1A4
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0094C813
	virtual uint32_t AddRef();   // 0x0094C7CE
	virtual uint32_t Release();   // 0x0094C7E5
	virtual bool Slot3(uint32_t a, uint32_t b);   // 0x0062C980
	virtual bool Slot4(uint32_t a, uint32_t message, uint32_t c, uint32_t d, uint32_t e);   // 0x0094C835
	virtual bool Slot5(uint32_t a);   // 0x0094C851
	cSndHookF62_0094C1A4() : refCount(0) {}
	uint32_t refCount;
};
struct cRect4F62_0094C1A4 { int a, b, c, d; cRect4F62_0094C1A4(int a_, int b_, int c_, int d_) : a(a_), b(b_), c(c_), d(d_) {} };
class cTgtN_0094C1A4
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0;
	virtual void SetFlag(uint32_t mask, bool value) = 0;   // 6
	virtual void SetHook(cSndHookF62_0094C1A4 *hook) = 0;   // 7
	virtual void s8() = 0; virtual void s9() = 0; virtual void s10() = 0; virtual void s11() = 0; virtual void s12() = 0;
	virtual void SetImage(uint32_t mode, cImgObj *img) = 0;   // 13
	virtual void s14() = 0; virtual void s15() = 0; virtual void s16() = 0; virtual void s17() = 0; virtual void s18() = 0;
	virtual void SetValue(uint32_t v) = 0;   // 19
	virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0; virtual void s23() = 0; virtual void s24() = 0;
	virtual void s25() = 0;
	virtual void SetPair(int a, int b) = 0;   // 26
	virtual void s27() = 0; virtual void s28() = 0;
	virtual void SetRect(uint32_t a, uint32_t b, uint32_t c, const cRect4F62_0094C1A4 *rect) = 0;   // 29
	virtual void SetPair2(int a, int b) = 0;   // 30
};
#pragma code_seg(".text$009513BC")
void ApplyFlagProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	cTgtN_0094C1A4 *target = 0;
	uint32_t v;
	if (win->QueryInterface(0x5386D516, (void **)&target))
	{
		if (apply)
		{
			int x,y;
			if (GetPropUInt(bag, 0x10004, &v))
				target->SetFlag(1, v != 0);
			if (GetPropUInt(bag, 0x10005, &v))
				target->SetFlag(2, v != 0);
			if (GetPropUInt(bag, 0x10006, &v))
				target->SetFlag(4, v != 0);
			if (GetPropUInt(bag, 0x10007, &v))
				target->SetFlag(0x10, v != 0);
			if (GetPropUInt(bag, 0x10008, &v))
				target->SetFlag(0x20, v != 0);
			if (GetPropUInt(bag, 0x10009, &v))
				target->SetFlag(0x40, v != 0);
			if (GetPropUInt(bag, 0x1000A, &v))
				target->SetFlag(0x100, v != 0);
			if (GetPropUInt(bag, 0x1000B, &v))
				target->SetFlag(0x200, v != 0);
			if (GetPropUInt(bag, 0x1000C, &v))
				target->SetFlag(0x400, v != 0);
			if (GetPropUInt(bag, 0x1000D, &v))
				target->SetFlag(0x1000, v == 0);
			if (GetPropUInt(bag, 0xF00D, &v))
				target->SetFlag(0x2000, v == 0);
			if (GetPropUInt(bag, 0xF019, &v))
				target->SetFlag(0x4000, v == 0);
			if (GetPropUInt(bag, 0x1000E, &v))
				target->SetFlag(0x8000, v == 0);
			if (GetPropUInt(bag, 0x1000F, &v))
				target->SetFlag(0x10000, v != 0);
			{uint32_t w; if (GetPropUInt(bag,0x10000,&w)) target->SetValue(w);}
			cBrowserString text; text.Construct();
			{uint32_t A,B;
			if (GetPropString(bag, (cRZString *)&text, 0xF016) && sscanf(text.Str().c_str(), "{%x,%x}", &A, &B) == 2)
			{
				cImgObj *img = LoadImg(A, B);
				v = 0;
				GetPropUInt(bag, 0x10001, &v);
				if (img)
				{
					uint32_t mode = 1;
					switch (v)
					{
					case 0:
					case 2:
						mode = v;
					}
					target->SetImage(mode, img);
				}
				cResKey3 key;
				key.group = A;
				key.instance = B;
				key.type = 0x856DDBAC;
				SetParamKey(win, 0xAB428C5D, &key);
				SetParamPair(win, A, B, 0);
				if (img)
					img->Release();
			}
}
			if (GetPropInt2(bag, 0xF004, &x, &y))
				target->SetPair(x, y);
			target->SetHook(new cSndHookF62_0094C1A4);
			text.Destroy();
		}
		else
		{
			for (uint32_t i = 0, count = bag->end - bag->begin; i < count; i++)
			{
				switch (bag->begin[i].id)
				{
				case 0x10002:
					{
						cPropVal *value = bag->begin[i].value;
						if (value && value->GetType() == 0x800E)
						{
							cBrowserString text;
							text.Construct();
							bag->begin[i].value->GetString((cRZString *)&text);
							int p, q;
							if (sscanf(text.Str().c_str(), "(%u,%d)", &p, &q) == 2)
								target->SetPair2(p, q);
							text.Destroy();
						}
					}
					break;
				case 0x10003:
					{
						cPropVal *value = bag->begin[i].value;
						if (value && value->GetType() == 0x800E)
						{
							cBrowserString text;
							text.Construct();
							bag->begin[i].value->GetString((cRZString *)&text);
							int r0, r1, r2, r3;
							if (sscanf(text.Str().c_str(), "(%u,%d,%d,%d,%d)", &v, &r0, &r1, &r2, &r3) == 5)
							{
								cRect4F62_0094C1A4 rc(r0, r1, r2, r3);
								target->SetRect(v, 0, 0, &rc);
							}
							text.Destroy();
						}
					}
					break;
				}
			}
		}
	}
	if (target)
		target->Release();
}
#pragma code_seg()
class cTgtO_0094C1A4
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0;
	virtual void SetKind(uint32_t v) = 0;   // 4
	virtual void s5() = 0;
	virtual void SetFlag(uint32_t which, bool v) = 0;   // 6
	virtual void s7() = 0; virtual void s8() = 0;
	virtual void SetS9(int v) = 0;   // 9
	virtual void SetPair10(int a, int b) = 0;   // 10
	virtual void s11() = 0;
	virtual void SetS12(int v) = 0;   // 12
	virtual void s13() = 0;
	virtual void SetImage(cImgObj *img, uint32_t flags) = 0;   // 14
	virtual void s15() = 0; virtual void s16() = 0; virtual void s17() = 0; virtual void s18() = 0;
	virtual void SetText(void *text) = 0;   // 19
	virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0;
	virtual void SetColor(uint32_t which, uint32_t color) = 0;   // 23
	virtual void s24() = 0; virtual void s25() = 0; virtual void s26() = 0;
	virtual void SetMode(uint32_t v) = 0;   // 27
	virtual void s28() = 0;
	virtual void SetPair(int a, int b) = 0;   // 29
	virtual void s30() = 0;
	virtual void SetColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 31
};
#pragma code_seg(".text$00950AF6")
void ApplyOProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtO_0094C1A4> t;
	if (win->QueryInterface(0x612CE0C3, t.AsPPVoid()))
	{
		if (apply)
		{
			uint32_t a;
			uint32_t b;
			uint32_t c;
			{
				uint32_t u;
				if (GetPropUInt(bag, 0x1000, &u))
				{
					switch (u)
					{
					case 0: t->SetKind(0); break;
					case 0xF006: t->SetKind(1); break;
					case 0xF007: t->SetKind(2); break;
					}
				}
			}
			{
				uint32_t f;
				if (GetPropUInt(bag, 0xF019, &f))
					t->SetFlag(1, f != 0);
				if (GetPropUInt(bag, 0xF00D, &f))
					t->SetFlag(2, f != 0);
				if (GetPropUInt(bag, 0x1001, &f))
					t->SetFlag(0x1000, f != 0);
				if (GetPropUInt(bag, 0x1002, &f))
					t->SetFlag(0x2000, f != 0);
				if (GetPropUInt(bag, 0x1003, &f))
					t->SetFlag(0x4000, f != 0);
			}
			cBrowserString caption;
			caption.Construct();
			{
				uint32_t u;
				if (GetPropUInt(bag, 0xF000, &u))
				{
					t->SetText(RZGetBtnSvc()->GetText(u));
					SetCaptionId(win, u, 0);
				}
				else if (GetPropString(bag, (cRZString *)&caption, 0xF000))
					SetCaptionString(win, (cRZString *)&caption, 0);
				else
				{
					cRZString key("main9");
					uint32_t id = RZGetBtnSvc()->FindId(key);
					t->SetText(RZGetBtnSvc()->GetText(id));
				}
			}
			if (GetPropColor(bag, 0xF00F, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(0, RZGetGfxSys()->MakeColor(a, b, c));
			if (GetPropColor(bag, 0xF010, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(2, RZGetGfxSys()->MakeColor(a, b, c));
			if (GetPropColor(bag, 0xF011, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(1, RZGetGfxSys()->MakeColor(a, b, c));
			cBrowserString imageText;
			imageText.Construct();
			if (GetPropString(bag, (cRZString *)&imageText, 0xF016))
			{
				uint32_t u;
				uint32_t g;
				sscanf(imageText.Str().c_str(), "{%x,%x}", &u, &g);
				cImgObj *img = LoadImg(u, g);
				if (img)
					t->SetImage(img, 0);
				cResKey3 key;
				key.group = u;
				key.instance = g;
				key.type = 0x856DDBAC;
				SetParamKey(win, 0x8BD1333A, &key);
				SetParamPair(win, u, g, 0);
				if (img)
					img->Release();
			}
			uint32_t m;
			if (GetPropUInt(bag, 0xF015, &m))
			{
				switch (m)
				{
				case 0xF006: t->SetMode(0); break;
				case 0xF007: t->SetMode(2); break;
				case 0xF008: t->SetMode(1); break;
				}
			}
			int p, q;
			if (GetPropInt2(bag, 0xF004, &p, &q))
				t->SetPair(p, q);
			bool any = false;
			uint32_t c0 = 0, c1 = 0, c2 = 0, c3 = 0;
			if (GetPropColor(bag, 0x1006, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
			{
				c0 = c1 = c2 = c3 = RZGetGfxSys()->MakeColor(a, b, c);
				any = true;
			}
			if (GetPropColor(bag, 0x1007, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
			{
				c0 = RZGetGfxSys()->MakeColor(a, b, c);
				any = true;
			}
			if (GetPropColor(bag, 0x1008, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
			{
				c1 = RZGetGfxSys()->MakeColor(a, b, c);
				any = true;
			}
			if (GetPropColor(bag, 0x1009, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
			{
				c2 = RZGetGfxSys()->MakeColor(a, b, c);
				any = true;
			}
			if (GetPropColor(bag, 0x100A, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
			{
				c3 = RZGetGfxSys()->MakeColor(a, b, c);
				any = true;
			}
			if (any)
				t->SetColors(c0, c1, c2, c3);
			imageText.Destroy();
			caption.Destroy();
		}
		else
		{
			int lo, hi;
			if (GetPropInt2(bag, 0x1004, &lo, &hi))
				t->SetPair10(lo, hi);
			int v1;
			if (GetPropSInt(bag, 0x1005, &v1))
				t->SetS12(v1);
			int v2;
			if (GetPropSInt(bag, 0x40A, &v2))
				t->SetS9(v2);
		}
	}
}
#pragma code_seg()
#pragma code_seg(".text$0094EE39")
void ApplyLProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtL_0094C1A4> t;
	if (win->QueryInterface(0x4132242B, t.AsPPVoid()))
	{
		if (apply)
		{
			uint32_t x = 0;
			bool b1 = true;
			bool b0 = false;
			if (GetPropUInt(bag, 0x402, &x))
				b1 = x == 1;
			if (GetPropUInt(bag, 0x401, &x))
				b0 = x == 1;
			t->SetE(b1, b0);
			cBrowserString caption;
			caption.Construct();
			{
				uint32_t u;
				if (GetPropUInt(bag, 0xF000, &u))
				{
					t->SetCaption(RZGetBtnSvc()->GetText(u));
					SetCaptionId(win, u, 0);
				}
				else if (GetPropString(bag, (cRZString *)&caption, 0xF000))
					SetCaptionString(win, (cRZString *)&caption, 0);
			}
			uint32_t a;
			uint32_t b;
			uint32_t c;
			if (GetPropColor(bag, 0xF00F, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(0, RZGetGfxSys()->MakeColor(a, b, c));
			if (GetPropColor(bag, 0xF010, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(1, RZGetGfxSys()->MakeColor(a, b, c));
			if (GetPropColor(bag, 0xF011, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(2, RZGetGfxSys()->MakeColor(a, b, c));
			if (GetPropColor(bag, 0x408, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetF(RZGetGfxSys()->MakeColor(a, b, c));
			if (GetPropUInt(bag, 0xF019, &x))
				t->SetG(x == 1);
			cBrowserString pairText;
			pairText.Construct();
			if (GetPropString(bag, (cRZString *)&pairText, 0x40B))
			{
				int r1, g1, b1_, r2, g2, b2;
				if (sscanf(pairText.Str().c_str(), "(%d,%d,%d)(%d,%d,%d)", &r1, &g1, &b1_, &r2, &g2, &b2) == 6)
					t->SetColors(RZGetGfxSys()->MakeColor(r1, g1, b1_), RZGetGfxSys()->MakeColor(r2, g2, b2));
			}
			if (GetPropUInt(bag, 0xF00B, &x))
				t->SetH(x == 1);
			int lo, hi;
			if (GetPropInt2(bag, 0x500, &lo, &hi))
				t->SetI(lo, hi);
			if (GetPropInt2(bag, 0xF004, &lo, &hi))
				t->SetJ(lo, hi);
			if (GetPropUInt(bag, 0x504, &x))
				t->SetB(x == 1);
			pairText.Destroy();
			caption.Destroy();
		}
		else
		{
			uint32_t i = 0;
			for (uint32_t count = bag->end - bag->begin; i < count; i++)
			{
				if (bag->begin[i].id == 0x502 && bag->begin[i].value->GetType() == 0x800E)
				{
					cBrowserString text;
					text.Construct();
					bag->begin[i].value->GetString((cRZString *)&text);
					t->AddText((cRZString *)&text, -2, 0);
					text.Destroy();
				}
			}
			uint32_t x;
			if (GetPropUInt(bag, 0x503, &x) && x == 1)
			{
				t->Fn14();
				t->Fn16();
			}
			if (GetPropUInt(bag, 0x501, &x))
				t->SetA(x, true);
			if (GetPropUInt(bag, 0x505, &x))
				t->SetC(x);
			if (GetPropUInt(bag, 0x506, &x))
				t->SetD(x);
			if (HasProp(bag, 0x304))
			{
				win->SetParam(0xDACF8F9C, new cVarBool(true));
				t->Fn9();
				t->Fn47();
				t->Fn48();
			}
			else
				win->SetParam(0xDACF8F9C, new cVarBool(false));
		}
	}
}
#pragma code_seg()
class cTgtQ_0094C1A4
{
public:
	virtual void s0() = 0;
	virtual uint32_t AddRef() = 0;   // 1
	virtual uint32_t Release() = 0;   // 2
	virtual void s3() = 0; virtual void s4() = 0;
	virtual void SetFlag(uint32_t mask, bool v) = 0;   // 5
	virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0; virtual void s9() = 0; virtual void s10() = 0;
	virtual void s11() = 0;
	virtual void SetImage(uint32_t mode, cImgObj *img, const int *rect) = 0;   // 12
	virtual void s13() = 0; virtual void s14() = 0; virtual void s15() = 0; virtual void s16() = 0; virtual void s17() = 0;
	virtual void s18() = 0;
	virtual void SetText(void *text) = 0;   // 19
	virtual void SetTextId(uint32_t id) = 0;   // 20
	virtual void s21() = 0; virtual void s22() = 0;
	virtual void SetColor(uint32_t which, uint32_t color) = 0;   // 23
	virtual void s24() = 0; virtual void s25() = 0; virtual void s26() = 0;
	virtual void SetMode(uint32_t v) = 0;   // 27
	virtual void s28() = 0;
	virtual void SetInsets(int a, int b, int c, int d) = 0;   // 29
	virtual void SetSpan(int a, int b) = 0;   // 30
	virtual void s31() = 0; virtual void s32() = 0; virtual void s33() = 0; virtual void s34() = 0;
	virtual void SetName(cRZString *name) = 0;   // 35
	virtual void s36() = 0; virtual void s37() = 0;
	virtual void SetColorX(uint32_t color) = 0;   // 38
	virtual void s39() = 0;
	virtual void SetPairC(int a, int b) = 0;   // 40
	virtual void s41() = 0; virtual void s42() = 0; virtual void s43() = 0; virtual void s44() = 0;
	virtual void SetInstance(uint32_t a, uint32_t b) = 0;   // 45
};
struct cRect16_0094C1A4 { int v[4]; };
#pragma code_seg(".text$0094F757")
void ApplyQProps_0094C1A4(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtQ_0094C1A4> t;
	if (win->QueryInterface(0x8810, t.AsPPVoid()))
	{
		if (apply)
		{
			uint32_t v;
			if (GetPropUInt(bag, 0xA00, &v))
				t->SetFlag(1, v != 0);
			if (GetPropUInt(bag, 0xA01, &v))
				t->SetFlag(2, v != 0);
			if (GetPropUInt(bag, 0xA02, &v))
				t->SetFlag(4, v != 0);
			if (GetPropUInt(bag, 0xF00D, &v))
				t->SetFlag(0x10, v == 0);
			if (GetPropUInt(bag, 0xA03, &v))
				t->SetFlag(0x20, v != 0);
			if (GetPropUInt(bag, 0xA04, &v))
				t->SetFlag(0x40, v != 0);
			if (GetPropUInt(bag, 0xA05, &v))
				t->SetFlag(0x80, v != 0);
			if (GetPropUInt(bag, 0xA06, &v))
				t->SetFlag(0x100, v != 0);
			if (GetPropUInt(bag, 0xA07, &v))
				t->SetFlag(0x200, v == 0);
			if (GetPropUInt(bag, 0xA08, &v))
				t->SetFlag(0x400, v == 0);
			uint32_t w;
			v = 0;
			if (GetPropUInt(bag, 0xF005, &w))
			{
				switch (w)
				{
				case 0xA00: v = 3; break;
				case 0xA09: v = 1; break;
				case 0xA0A: v = 2; break;
				case 0xA0B: v = 2; break;
				case 0xA0C: v = 3; break;
				case 0xA0D: v = 3; break;
				case 0xA0E: v = 4; break;
				case 0xA0F: v = 4; break;
				case 0xA1B: v = 4; break;
				}
			}
			cBrowserString caption;
			caption.Construct();
			{
				uint32_t u;
				if (GetPropUInt(bag, 0xF000, &u))
				{
					t->SetTextId(u);
					SetCaptionId(win, u, 0);
				}
				else if (GetPropString(bag, (cRZString *)&caption, 0xF000))
					SetCaptionString(win, (cRZString *)&caption, 0);
				else
				{
					cRZString key("main9");
					uint32_t id = RZGetBtnSvc()->FindId(key);
					t->SetText(RZGetBtnSvc()->GetText(id));
				}
			}
			uint32_t a;
			uint32_t b;
			uint32_t c;
			if (GetPropColor(bag, 0xF00F, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(0, RZGetGfxSys()->MakeColor(a, b, c));
			if (GetPropColor(bag, 0xF010, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(4, RZGetGfxSys()->MakeColor(a, b, c));
			if (GetPropColor(bag, 0xF011, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(2, RZGetGfxSys()->MakeColor(a, b, c));
			if (GetPropColor(bag, 0xF012, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(1, RZGetGfxSys()->MakeColor(a, b, c));
			if (GetPropColor(bag, 0xF013, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(5, RZGetGfxSys()->MakeColor(a, b, c));
			if (GetPropColor(bag, 0xF014, (uint8_t *)&a, (uint8_t *)&b, (uint8_t *)&c))
				t->SetColor(3, RZGetGfxSys()->MakeColor(a, b, c));
			cBrowserString text;
			text.Construct();
			if (GetPropString(bag, (cRZString *)&text, 0xF004))
			{
				uint32_t commas = 0;
				uint32_t i = 0;
				uint32_t length = ((cRZString *)&text)->cRZString::Strlen();
				const char *s = text.Str().c_str();
				for (; i < length; i++)
				{
					if (s[i] == ',')
						commas++;
				}
				if (commas == 1)
				{
					int x;
					int y;
					sscanf(s, "(%d,%d)", &x, &y);
					t->SetSpan(x, y);
				}
				else if (commas == 3)
				{
					int p;
					int q;
					int r;
					int u;
					sscanf(s, "(%d,%d,%d,%d)", &p, &q, &r, &u);
					t->SetInsets(p, q, r, u);
				}
			}
			if (GetPropString(bag, (cRZString *)&text, 0xF016))
			{
				uint32_t g;
				uint32_t h;
				sscanf(text.Str().c_str(), "{%x,%x}", &g, &h);
				cImgObj *img = LoadImg(g, h);
				if (img)
				{
					cRect16_0094C1A4 rc = *(const cRect16_0094C1A4 *)img->GetDefaultRect();
					t->SetImage(v, img, rc.v);
				}
				else
					t->SetImage(v, 0, 0);
				{
					cResKey3 key;
					key.group = g;
					key.instance = h;
					key.type = 0x856DDBAC;
					SetParamKey(win, 0x2B343BEC, &key);
				}
				SetParamPair(win, g, h, 0);
				if (img)
					img->Release();
			}
			else
				t->SetImage(v, 0, 0);
			uint32_t md;
			if (GetPropUInt(bag, 0xF015, &md))
			{
				switch (md)
				{
				case 0xF006: t->SetMode(1); break;
				case 0xF007: t->SetMode(2); break;
				case 0xF008: t->SetMode(0); break;
				}
			}
			cBrowserString name1;
			name1.Construct();
			if (GetPropString(bag, (cRZString *)&name1, 0xA10))
				t->SetName((cRZString *)&name1);
			cBrowserString name2;
			name2.Construct();
			if (GetPropString(bag, (cRZString *)&name2, 0xA12))
			{
				uint32_t g2;
				uint32_t h2;
				sscanf(name2.Str().c_str(), "{%x,%x}", &g2, &h2);
				cBrowserString nm;
				nm.Construct();
				if (NameOfImage(g2, h2, (cRZString *)&nm))
					t->SetName((cRZString *)&nm);
				cResKey3 key;
				key.group = g2;
				key.instance = h2;
				key.type = 0x2026960B;
				SetParamKey(win, 0x2B340FFE, &key);
				nm.Destroy();
			}
			int lo, hi;
			if (GetPropInt2(bag, 0xA11, &lo, &hi))
				t->SetPairC(lo, hi);
			uint32_t cx;
			if (GetPropUInt(bag, 0xA18, &cx))
				t->SetColorX(cx);
			else
				t->SetColorX(0x1000000);
			cBrowserString name3;
			name3.Construct();
			if (GetPropString(bag, (cRZString *)&name3, 0xA19))
			{
				uint32_t g3;
				uint32_t h3;
				sscanf(name3.Str().c_str(), "{%x,%x}", &g3, &h3);
				uint32_t pair[2];
				pair[0] = g3;
				pair[1] = h3;
				win->SetParam(0xA5BE39D, new cVarData(pair, 8, 0x8000));
				t->SetInstance(0, h3);
			}
			else
				t->SetInstance(0, 0);
			if (GetPropString(bag, (cRZString *)&name3, 0xA1A))
			{
				uint32_t g4;
				uint32_t h4;
				sscanf(name3.Str().c_str(), "{%x,%x}", &g4, &h4);
				uint32_t pair[2];
				pair[0] = g4;
				pair[1] = h4;
				win->SetParam(0x4A5BE2F8, new cVarData(pair, 8, 0x8000));
				t->SetInstance(1, h4);
			}
			else
				t->SetInstance(1, 0);
			name3.Destroy();
			name2.Destroy();
			name1.Destroy();
			text.Destroy();
			caption.Destroy();
		}
		else
		{
			uint32_t v;
			if (GetPropUInt(bag, 0xA02, &v))
				t->SetFlag(4, v != 0);
		}
	}
}
#pragma code_seg()
// ---- comma separated spec splitter (register argument: the source string in edi) ----
struct cSpecElem_0094C1A4
{
	uint8_t data[0x14];
	cSpecElem_0094C1A4();   // 0x00578390
	~cSpecElem_0094C1A4();   // 0x00414250
	const char *CStr();   // 0x009D7E63
	std::string &Str() { return *reinterpret_cast<std::string *>(data + 4); }
};
struct cSpecDst_0094C1A4 { void Assign(const cSpecElem_0094C1A4 &src); };   // 0x00424380 (the destination string, assigned from an element)
int __cdecl SpecAtoi_0094C1A4(const char *s);   // 0x0090FE93
uint32_t __cdecl SpecParseFlags_0094C1A4(const char *s);   // 0x0090FCEF
void __cdecl SpecSplit_0094C1A4(const char *text, uint32_t length, char separator, cSpecElem_0094C1A4 *out, uint32_t *count);   // 0x00910BD3
#pragma code_seg(".text$00956464")
static __declspec(noinline) bool SplitSpec(cRZString *src, int *o1, int *o2, uint32_t *flags, cRZString *name, uint32_t *o4, int *o5, int *o6, int *o7, int *o8, int *o9)
{
	cSpecElem_0094C1A4 parts[11];
	uint32_t count = 11;
	SpecSplit_0094C1A4(src->data(), src->size(), ',', parts, &count);
	bool ok;
	if (count >= 4)
	{
		*o1 = SpecAtoi_0094C1A4(parts[0].CStr());
		*o2 = SpecAtoi_0094C1A4(parts[1].CStr());
		*flags = SpecParseFlags_0094C1A4(parts[2].CStr());
		uint32_t i = 4;
		if (*flags & 0x40000)
			((cSpecDst_0094C1A4 *)name)->Assign(parts[3]);
		else
		{
			name->Sprintf("%s,%s", parts[3].Str().c_str(), parts[4].Str().c_str());
			i = 5;
		}
		if (*flags & 0x1000)
		{
			*o4 = RZGetBtnSvc()->FindId(*(cRZString *)&parts[i++]);
			*o5 = SpecAtoi_0094C1A4(parts[i++].CStr());
			*o6 = SpecAtoi_0094C1A4(parts[i++].CStr());
			*o7 = SpecAtoi_0094C1A4(parts[i++].CStr());
			*o8 = SpecAtoi_0094C1A4(parts[i].CStr());
			*o9 = SpecAtoi_0094C1A4(parts[i + 1].CStr());
		}
		ok = true;
	}
	else
		ok = false;
	return ok;
}
#pragma code_seg()
/// Anchor for the splitter above (its real callers are not matched yet).
template<int N> struct cF168Anchor_0094C1A4
{
	static __declspec(noinline) bool Run(cRZString *src, int *a, int *b, uint32_t *f, cRZString *n, uint32_t *c, int *d, int *e, int *g, int *h, int *i)
	{
		return SplitSpec(src, a, b, f, n, c, d, e, g, h, i);
	}
};
template struct cF168Anchor_0094C1A4<0>;
/// Anchor: keeps the register-convention statics referenced (their real callers ApplyProps_0094C1A4 and the 0x94E7C8 reader are not matched yet).
template<int N> struct cF162Anchor_0094C1A4
{
	static __declspec(noinline) bool Run(PropBag *bag, cRZString *s)
	{
		NameOfImage(0, 0, s);
		ApplyFlagTable((const FlagEnt_0094C1A4 *)0, bag, 0);
		return true;
	}
};
template struct cF162Anchor_0094C1A4<0>;
#pragma code_seg(".text$0094CE28")
// (reads a label's properties: position 0x1200 / 0x1201, caption 0xF000, two "(r,g,b)" colours and an image name)
void ApplyLabelProps_0094CE28(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtB> label;
	if (win->QueryInterface(0x032F0B3C, label.AsPPVoid()) && apply)
	{
		uint32_t x, y;
		if (GetPropUInt(bag, 0x1200, &x))
			label->SetX(x);
		if (GetPropUInt(bag, 0x1201, &y))
			label->SetY(y);
		uint32_t captionId;
		cRZString caption;
		if (GetPropUInt(bag, 0xF000, &captionId))
		{
			label->SetCaption(RZGetBtnSvc()->GetText(captionId));
			SetCaptionId(win, captionId, 0);
		}
		else if (GetPropString(bag, &caption, 0xF000))
			SetCaptionString(win, &caption, 0);
		else
		{
			cRZString key("main9");
			uint32_t defaultId = RZGetBtnSvc()->FindId(key);
			label->SetCaption(RZGetBtnSvc()->GetText(defaultId));
		}
		uint32_t backColor = 0;
		uint32_t textColor = (uint32_t)-1;
		for (uint32_t i = 0, count = bag->end - bag->begin; i < count; i++)
		{
			switch (bag->begin[i].id)
			{
			case 0x1202:
				{
					cPropVal *property = bag->begin[i].value;
					if (!property || property->GetType() != 0x800E)
						break;
					cRZString *imageText = new cRZString;
					imageText->AddRef();
					bag->begin[i].value->GetString(imageText);
					label->SetBitmap(imageText, textColor, backColor, 0, 0);
					imageText->Release();
				}
				break;
			case 0xF001:
				{
					cPropVal *property = bag->begin[i].value;
					if (!property || property->GetType() != 0x800E)
						break;
					cRZString colorText;
					bag->begin[i].value->GetString(&colorText);
					uint32_t red, green, blue;
					sscanf(colorText.c_str(), "(%d,%d,%d)", &red, &green, &blue);
					backColor = RZGetGfxSys()->MakeColor(red, green, blue);
				}
				break;
			case 0xF002:
				{
					cPropVal *property = bag->begin[i].value;
					if (!property || property->GetType() != 0x800E)
						break;
					cRZString colorText;
					bag->begin[i].value->GetString(&colorText);
					uint32_t red, green, blue;
					sscanf(colorText.c_str(), "(%d,%d,%d)", &red, &green, &blue);
					textColor = RZGetGfxSys()->MakeColor(red, green, blue);
				}
				break;
			}
		}
	}
}
#pragma code_seg()
// merge-vas: 0094CE28
static __declspec(noinline) bool SetCaptionId(cWinObj *win, uint32_t id, uint32_t index);
static __declspec(noinline) bool SetCaptionString(cWinObj *win, const cRZString *text, uint32_t index);
static __declspec(noinline) cImgObj *LoadImg(uint32_t group, uint32_t instance);
#pragma code_seg()
static __declspec(noinline) bool GetPropUInt(PropBag *bag, uint32_t id, uint32_t *out);
static __declspec(noinline) bool GetPropString(PropBag *bag, cRZString *out, uint32_t id);
static __declspec(noinline) bool GetPropColor(PropBag *bag, uint32_t id, uint8_t *a, uint8_t *b, uint8_t *c);
#pragma code_seg(".text$0094C1DA")
static __declspec(noinline) bool SetParamPair(cWinObj *win, uint32_t a, uint32_t b, uint32_t index)
{
	uint32_t pair[2];
	pair[0] = a;
	pair[1] = b;
	win->SetParam(index + 0xDAA3B860, new cVarData(pair, 8, 0x8000));
	return true;
}
#define CATX(a, b) CATX2(a, b)
#define CATX2(a, b) a##b
#define PAD virtual void CATX(pad, __COUNTER__)() = 0;
#define PAD4 PAD PAD PAD PAD
// interface 0x3AA52E64 of the file browser window (setter names inferred, slots by offset)
class cIGZWinFileBrowser_0094C1DA
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	PAD4 PAD4 PAD4
	virtual void SetPath(cRZString *path) = 0;                                      // +0x3c
	PAD4 PAD
	virtual void SetTypeImage(cRZString *name, cImgObj *image, int slot, int flags) = 0;   // +0x54
	PAD4 PAD PAD
	virtual void SetLabels(int mode, cRZString *first, cRZString *second) = 0;      // +0x70
	PAD4 PAD
	virtual void GetColumnModes(int *first, int *second) = 0;                       // +0x88
	virtual void SetColumnModes(int first, int second) = 0;                         // +0x8c
	PAD
	virtual void SetSortMode(int mode) = 0;                                         // +0x94
	virtual void GetScrollModes(int *first, int *second, int *third) = 0;           // +0x98
	PAD
	virtual void SetScrollModes(int first, int second, int third) = 0;              // +0xa0
	PAD4
	virtual void SetTextA(void *text) = 0;                                          // +0xb4
	virtual void SetColorA(int index, uint32_t color) = 0;                          // +0xb8
	virtual void SetStyleA(int style) = 0;                                          // +0xbc
	PAD PAD PAD
	virtual void SetTextB(void *text) = 0;                                          // +0xcc
	virtual void SetColorB(int index, uint32_t color) = 0;                          // +0xd0
	virtual void SetStyleB(int style) = 0;                                          // +0xd4
	PAD PAD PAD
	virtual void SetTextC(void *text) = 0;                                          // +0xe4
	virtual void SetColorC(int index, uint32_t color) = 0;                          // +0xe8
	virtual void SetStyleC(int style) = 0;                                          // +0xec
	PAD
	virtual void SetValue_0xf4(uint32_t value) = 0;
	PAD
	virtual void SetValue_0xfc(uint32_t value) = 0;
	PAD
	virtual void SetValue_0x104(uint32_t value) = 0;
	virtual void GetFlagColor_0x108(bool *flag, uint32_t *color) = 0;
	virtual void SetFlagColor_0x10c(bool flag, uint32_t color) = 0;
	virtual void GetFlagColor_0x110(bool *flag, uint32_t *color) = 0;
	virtual void SetFlagColor_0x114(bool flag, uint32_t color) = 0;
	virtual void GetColors(uint32_t *first, uint32_t *second) = 0;                  // +0x118
	virtual void SetColors(uint32_t first, uint32_t second) = 0;                    // +0x11c
	PAD4 PAD
	virtual void SetText_0x134(cRZString *text) = 0;
	PAD
	virtual void SetFlag_0x13c(bool flag) = 0;
	PAD
	virtual void SetValue_0x144(uint32_t value) = 0;
	PAD
	virtual void SetColor_0x14c(uint32_t color) = 0;
	PAD
	virtual void SetImage(cImgObj *image) = 0;                                      // +0x154
	PAD
	virtual void SetFlag_0x15c(bool flag) = 0;
};
#define APPLY_UINT(id, statement) \
	{ \
		if (GetPropUInt(bag, id, &value)) \
			statement; \
	}
#define PROPERTY_COLOR RZGetGfxSys()->MakeColor(red, green, blue)
#define APPLY_COLOR(id, statement) \
	{ \
		if (GetPropColor(bag, id, (uint8_t *)&red, (uint8_t *)&green, (uint8_t *)&blue)) \
			statement; \
	}
#define APPLY_MODE4(firstId, target, id, last) \
	{ \
		if (GetPropUInt(bag, id, &value)) \
		{ \
			switch (value) \
			{ \
			case firstId: target = 0; break; \
			case firstId + 1: target = 1; break; \
			case firstId + 2: target = 2; break; \
			case firstId + 3: target = last; break; \
			} \
		} \
	}
// one text of the browser: caption (by id or as a string), six colours, style
#define APPLY_TEXT(firstId, index, SetText, SetColor, SetStyle) \
	{ \
		if (GetPropUInt(bag, firstId, &value)) \
		{ \
			browser->SetText(RZGetBtnSvc()->GetText(value)); \
			SetCaptionId(win, value, index); \
		} \
		else if (GetPropString(bag, &caption, firstId)) \
			SetCaptionString(win, &caption, index); \
	} \
	APPLY_COLOR(firstId + 1, browser->SetColor(0, PROPERTY_COLOR)) \
	APPLY_COLOR(firstId + 2, browser->SetColor(1, PROPERTY_COLOR)) \
	APPLY_COLOR(firstId + 3, browser->SetColor(2, PROPERTY_COLOR)) \
	APPLY_COLOR(firstId + 4, browser->SetColor(3, PROPERTY_COLOR)) \
	APPLY_COLOR(firstId + 5, browser->SetColor(4, PROPERTY_COLOR)) \
	APPLY_COLOR(firstId + 6, browser->SetColor(5, PROPERTY_COLOR)) \
	{ \
		if (GetPropUInt(bag, firstId + 7, &value)) \
		{ \
			switch (value) \
			{ \
			case 0x1317: browser->SetStyle(0); break; \
			case 0x1318: browser->SetStyle(1); break; \
			case 0xF006: browser->SetStyle(2); break; \
			case 0xF007: browser->SetStyle(4); break; \
			case 0xF008: browser->SetStyle(3); break; \
			} \
		} \
	}
#pragma code_seg(".text$00954212")
void InterpretPropertiesGZWinFileBrowser_0094C1DA(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cIGZWinFileBrowser_0094C1DA> browser;
	if (win->QueryInterface(0x3AA52E64, browser.AsPPVoid()) && apply)
	{
		cRZString text;
		if (GetPropString(bag, &text, 0x1301))
			browser->SetPath(&text);
		cRZString firstLabel;
		cRZString secondLabel;
		GetPropString(bag, &firstLabel, 0x1306);
		GetPropString(bag, &secondLabel, 0x1307);
		uint32_t value;
		{
			if (GetPropUInt(bag, 0x1305, &value))
			{
				switch (value)
				{
				case 0x1302: browser->SetLabels(0, &firstLabel, &secondLabel); break;
				case 0x1303: browser->SetLabels(1, &firstLabel, &secondLabel); break;
				case 0x1304: browser->SetLabels(2, &firstLabel, &secondLabel); break;
				}
			}
		}
		int firstColumn, secondColumn;
		browser->GetColumnModes(&firstColumn, &secondColumn);
		APPLY_MODE4(0x1308, firstColumn, 0x130C, 3)
		APPLY_MODE4(0x1308, secondColumn, 0x130D, 3)
		browser->SetColumnModes(firstColumn, secondColumn);
		{
			if (GetPropUInt(bag, 0x1312, &value))
			{
				switch (value)
				{
				case 0x130E: browser->SetSortMode(0); break;
				case 0x130F: browser->SetSortMode(1); break;
				case 0x1310: browser->SetSortMode(2); break;
				case 0x1311: browser->SetSortMode(3); break;
				}
			}
		}
		int firstScroll, secondScroll, thirdScroll;
		browser->GetScrollModes(&firstScroll, &secondScroll, &thirdScroll);
		APPLY_MODE4(0x1313, firstScroll, 0x1319, 5)
		APPLY_MODE4(0x1313, secondScroll, 0x131A, 5)
		APPLY_MODE4(0x1313, thirdScroll, 0x131B, 5)
		browser->SetScrollModes(firstScroll, secondScroll, thirdScroll);
		cRZString caption;
		uint32_t red, green, blue;
		APPLY_TEXT(0x131C, 0, SetTextA, SetColorA, SetStyleA)
		APPLY_TEXT(0x1324, 1, SetTextB, SetColorB, SetStyleB)
		APPLY_TEXT(0x132C, 2, SetTextC, SetColorC, SetStyleC)
		APPLY_UINT(0x1334, browser->SetValue_0xf4(value))
		APPLY_UINT(0x1335, browser->SetValue_0xfc(value))
		APPLY_UINT(0x1336, browser->SetValue_0x104(value))
		bool flag;
		uint32_t color;
		browser->GetFlagColor_0x108(&flag, &color);
		APPLY_UINT(0x1337, flag = value != 0)
		APPLY_COLOR(0x1338, color = PROPERTY_COLOR)
		browser->SetFlagColor_0x10c(flag, color);
		browser->GetFlagColor_0x110(&flag, &color);
		APPLY_UINT(0x1339, flag = value != 0)
		APPLY_COLOR(0x133A, color = PROPERTY_COLOR)
		browser->SetFlagColor_0x114(flag, color);
		uint32_t firstColor, secondColor;
		browser->GetColors(&firstColor, &secondColor);
		APPLY_COLOR(0x133B, firstColor = PROPERTY_COLOR)
		APPLY_COLOR(0x133C, secondColor = PROPERTY_COLOR)
		browser->SetColors(firstColor, secondColor);
		if (GetPropString(bag, &text, 0x133D))
			browser->SetText_0x134(&text);
		APPLY_UINT(0x133E, browser->SetValue_0x144(value))
		APPLY_COLOR(0x133F, browser->SetColor_0x14c(PROPERTY_COLOR))
		APPLY_UINT(0x1341, browser->SetFlag_0x15c(value != 0))
		APPLY_UINT(0xF019, browser->SetFlag_0x13c(value != 0))
		if (GetPropString(bag, &text, 0x1340))
		{
			uint32_t group, instance;
			if (sscanf(text.c_str(), "{%x,%x}", &group, &instance) == 2)
			{
				cImgObj *image = LoadImg(group, instance);
				if (image)
					browser->SetImage(image);
				SetParamPair(win, group, instance, 0);
				if (image)
					image->Release();
			}
			for (uint32_t i = 0, count = bag->end - bag->begin; i < count; i++)
			{
				if (bag->begin[i].id == 0x1342 && bag->begin[i].value->GetType() == 0x800E)
				{
					bag->begin[i].value->GetString(&text);
					cRZString name(text.SplitToken(":"));
					cRZString slotText(text.SplitToken(":"));
					int slot = 0;
					sscanf(slotText.c_str(), "%d", &slot);
					cImgObj *image = 0;
					uint32_t group, instance;
					if (sscanf(text.c_str(), "{%x,%x}", &group, &instance) == 2)
					{
						image = LoadImg(group, instance);
						SetParamPair(win, group, instance, i + 1);
					}
					browser->SetTypeImage(&name, image, slot, 0);
					if (image)
						image->Release();
				}
			}
		}
	}
}
#pragma code_seg()

// codegen-only: cRZString with visible bodies where this reader expands them (the other readers call them)
class cGridString : public cIGZString, public std::string
{
public:
	// (the body is visible: the unused string of the grid reader is destroyed without a vtable store; a declared-only constructor adds it)
	cGridString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cGridString(const cGridString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cGridString(const char *src) : std::string(src), refCount(0) {}
	cGridString(const char *src, uint32_t length);
	cGridString(const cIGZString &src);
	cGridString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cGridString(const std::string &src);
	cGridString &operator=(const cGridString &src) { std::string::operator=(src); return *this; }
	virtual ~cGridString() {}

	void MakeLower();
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
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};
#pragma code_seg()
class cIGZImgCacheB { public: virtual void s0() = 0; virtual void s1() = 0; virtual void s2() = 0; virtual void s3() = 0;
	virtual bool GetName(const cResKey3 *key, cGridString *out) = 0; };   // 4
class cIGZImgSvcB { public: virtual void s0() = 0; virtual void s1() = 0; virtual void s2() = 0; virtual void s3() = 0; virtual void s4() = 0;
	virtual void s5() = 0; virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0;
	virtual cIGZImgCacheB *GetCache() = 0; };   // 9
class cIGZResManB { public: virtual void s0() = 0; virtual void s1() = 0; virtual void s2() = 0; virtual void s3() = 0;
	virtual bool GetResource(const cResKey3 *key, uint32_t iid, void **out, uint32_t a, uint32_t b) = 0; };   // 4
class cImgSvcPtrB { public: cImgSvcPtrB(); ~cImgSvcPtrB(); operator cIGZImgSvcB *() const { return p; } private: cIGZImgSvcB *p; };   // 0x00449750
class cResManPtrB { public: cResManPtrB(); ~cResManPtrB(); cIGZResManB *operator->() const { return p; } private: cIGZResManB *p; };   // 0x004496C0
#pragma code_seg()
struct cSpecElem
{
	uint8_t data[0x14];
	cSpecElem();   // 0x00578390
	~cSpecElem();   // 0x00414250
	const char *CStr();   // 0x009D7E63
	std::string &Str() { return *reinterpret_cast<std::string *>(data + 4); }
};
struct cSpecDst { void Assign(const cSpecElem &src); };   // 0x00424380 (the destination string, assigned from an element)
int __cdecl SpecAtoi(const char *s);   // 0x0090FE93
uint32_t __cdecl SpecParseFlags(const char *s);   // 0x0090FCEF
void __cdecl SpecSplit(const char *text, uint32_t length, char separator, cSpecElem *out, uint32_t *count);   // 0x00910BD3
#pragma code_seg()
#define PAD virtual void CATX(pad, __COUNTER__)();
// the grid's window (only the slots used here)
class cGridWindow
{
public:
	PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD4
	PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD4
	PAD4 PAD4 PAD4
	virtual void InvalidateSelfAndParents();                                                // +0x170
	PAD4 PAD4 PAD4 PAD PAD PAD
	virtual uint32_t MakeColor(uint8_t red, uint8_t green, uint8_t blue);     // +0x1b0
};
// how one cell is drawn (0x24 bytes)
struct cGridCellFormat
{
	cGridCellFormat();   // 0x009A5BF2
	void *font;           // +0x00
	int fontStyle;        // +0x04
	uint32_t colors[5];   // +0x08
	int8_t mode;          // +0x1C (1 or -1)
	uint8_t alignX;       // +0x1D
	uint8_t alignY;       // +0x1E
	uint8_t wrap;         // +0x1F
	int color;            // +0x20
};
// interface 0xDAA6B9BE of the grid window (slot names as in the integrated cIGZWinGrid)
class cIGZWinGrid
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	PAD PAD
	virtual cGridWindow *AsIGZWin();                                          // +0x14
	PAD4
	virtual void SetFlag(uint32_t flag);                                  // +0x28
	PAD
	virtual void ClearFlag(uint32_t flag);                                // +0x30
	PAD PAD
	virtual void SetDefaultFont(void *font);                                  // +0x3c
	PAD
	virtual bool SetDefaultFontColor(uint32_t color, uint32_t index);         // +0x44
	PAD PAD PAD
	virtual bool SetDefaultTextWrapping(bool wrap);                           // +0x54
	PAD PAD
	virtual bool SetGutters(int left, int top, int right, int bottom);        // +0x60
	PAD PAD
	virtual void SetOutlineUse(bool use, uint32_t color);                     // +0x6c
	PAD4 PAD4 PAD PAD PAD
	virtual bool SetSelectionRules(int columns, int rule);                    // +0x9c
	PAD4 PAD4 PAD4 PAD4 PAD PAD
	virtual bool SetGridColors(uint32_t first, uint32_t second);              // +0xe8
	PAD
	virtual bool SetDefaultTextAlignment(int alignment);                      // +0xf0
	PAD PAD PAD
	virtual void SetDefaultColumnWidth(int width);                            // +0x100
	virtual bool SetColumnWidth(int first, int count, int width);             // +0x104
	virtual void SetDefaultRowHeight(int height);                             // +0x108
	virtual bool SetRowHeight(int first, int count, int height);              // +0x10c
	PAD4 PAD PAD
	virtual bool EnableHeaders(bool columns, bool rows);                      // +0x128
	PAD
	virtual bool SetHeaderSizes(int columns, int rows);                       // +0x130
	PAD4 PAD4
	virtual bool SetCellFormat(int column, int row, const cGridCellFormat *format);   // +0x154
	PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD PAD
	virtual bool SetCellTextValue(int column, int row, const char *text, uint32_t length, int copy, bool flag);   // +0x1c0
	PAD
	virtual bool SetCellBitmap(int column, int row, cImgObj *image, int count);   // +0x1c8
};
// a variant that holds an interface
class cObjectVariant
{
public:
	cObjectVariant();   // 0x009166D4
	PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD4 PAD4
	PAD4 PAD4 PAD4 PAD4 PAD4 PAD
	virtual void SetUnknown(cIGZUnknown *object);   // +0xf4
	uint8_t data[0x10];
};
// one cell of the property 0x1625: "column,row,flags,image or text,..."
struct cGridCellSpec
{
	cGridCellSpec();     // 0x0094D490
	uint32_t group;      // +0x00
	uint32_t instance;   // +0x04
	uint32_t flags;      // +0x08
	cGridString text;      // +0x0C
	uint32_t font;       // +0x20
	int fontStyle;       // +0x24
	int alignX;          // +0x28
	int alignY;          // +0x2C
	int wrap;            // +0x30
	int color;           // +0x34
};
// one column width or row height: "first,last,size"
struct cGridSizeSpec
{
	int first;
	int last;
	int size;
};
// the sparse matrices that keep the specs (0x24 bytes, the same constructor for all of them); the
// two size matrices are separate types in the binary
template <class T, int K> struct cGridMatrix
{
	cGridMatrix();   // 0x009ABB63
	bool Set(int column, int row, const T *value, T *old);
	uint8_t rows[0x0C];   // +0x00 (a map)
	int count;            // +0x0C
	int rowMin, rowMax;   // +0x10
	int columnMin, columnMax;
	bool inUse;           // +0x20
};
typedef cGridMatrix<cGridSizeSpec, 1> cGridColumnMatrix;   // Set at 0x009583C5
typedef cGridMatrix<cGridSizeSpec, 2> cGridRowMatrix;      // Set at 0x009584E0
typedef cGridMatrix<cGridCellSpec, 3> cGridCellMatrix;     // Set at 0x0095A0F3
// reference-counted owner of a matrix (vtables 0x00AD538C, 0x00AD5398, 0x00AD53A4)
template <class T> class cGridMatrixHolder : public cIGZUnknown
{
public:
	cGridMatrixHolder(T *object) : ptr(object), refCount(0), owned(object != 0) {}
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	T *ptr;              // +0x04
	uint32_t refCount;   // +0x08
	bool owned;          // +0x0C
};
// sets or clears one grid flag from a yes/no property (`value` stays in scope: the cell loop reads it again)
#define APPLY_FLAG(id, flag) \
	{ \
		if (GetPropSInt(bag, id, &value)) \
		{ \
			if (value) \
				grid->SetFlag(flag); \
			else \
				grid->ClearFlag(flag); \
		} \
	}
#pragma code_seg(".text$0095A250")
void InterpretPropertiesGZWinGrid(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cIGZWinGrid> grid;
	if (!(win->QueryInterface(0xDAA6B9BE, grid.AsPPVoid())))
		return;
	if (apply)
	{
		{
			uint8_t red, green, blue;
			if (GetPropColor(bag, 0x1601, &red, &green, &blue))
				grid->SetDefaultFontColor(grid->AsIGZWin()->MakeColor(red, green, blue), 0);
		}
		cGridString fontName;
		uint32_t fontId;
		if (GetPropUInt(bag, 0xF000, &fontId))
		{
			grid->SetDefaultFont(RZGetBtnSvc()->GetText(fontId));
			SetCaptionId(win, fontId, 0);
		}
		else if (GetPropString(bag, reinterpret_cast<cRZString *>(&fontName), 0xF000))
			SetCaptionString(win, reinterpret_cast<cRZString *>(&fontName), 0);
		else
			grid->SetDefaultFont(RZGetBtnSvc()->GetText(0x68963C4C));
		int alignment;
		if (GetPropSInt(bag, 0x1602, &alignment))
			grid->SetDefaultTextAlignment(alignment);
		uint32_t wrap = 0;
		if (GetPropUInt(bag, 0x1603, &wrap))
		{
			if (wrap)
				grid->SetDefaultTextWrapping(true);
			else
				grid->SetDefaultTextWrapping(false);
		}
		else
			grid->SetDefaultTextWrapping(false);
		int gutters[4];
		if (GetPropInt4(bag, 0xF004, gutters))
			grid->SetGutters(gutters[0], gutters[1], gutters[2], gutters[3]);
		else
			grid->SetGutters(0, 0, 0, 0);
		int selectionColumns = 2;
		GetPropSInt(bag, 0x1605, &selectionColumns);
		int selectionRule = 1;
		GetPropSInt(bag, 0x1606, &selectionRule);
		grid->SetSelectionRules(selectionColumns, selectionRule);
		uint32_t outline = 0;
		GetPropUInt(bag, 0x1616, &outline);
		uint8_t red = 0, green = 0, blue = 0;
		GetPropColor(bag, 0x1604, &red, &green, &blue);
		grid->SetOutlineUse(outline == 1, grid->AsIGZWin()->MakeColor(red, green, blue));
		int columnWidth = 100;
		int rowHeight = 20;
		GetPropSInt(bag, 0x1607, &columnWidth);
		grid->SetDefaultColumnWidth(columnWidth);
		GetPropSInt(bag, 0x1608, &rowHeight);
		grid->SetDefaultRowHeight(rowHeight);
		uint32_t headers;
		GetPropUInt(bag, 0x1609, &headers);
		switch (headers)
		{
		case 0: grid->EnableHeaders(true, true); break;
		case 1: grid->EnableHeaders(true, false); break;
		case 2: grid->EnableHeaders(false, true); break;
		default: grid->EnableHeaders(false, false); break;
		}
		int columnHeader = 0;
		int rowHeader = 0;
		GetPropSInt(bag, 0x160A, &columnHeader);
		GetPropSInt(bag, 0x160B, &rowHeader);
		grid->SetHeaderSizes(columnHeader, rowHeader);
		int value;
		APPLY_FLAG(0x160C, 0)
		APPLY_FLAG(0x160D, 1)
		APPLY_FLAG(0x160E, 2)
		if (GetPropSInt(bag, 0x160F, &value))
		{
			if (value)
				grid->SetFlag(4);
			else
			{
				grid->ClearFlag(4);
				grid->AsIGZWin()->InvalidateSelfAndParents();
			}
		}
		APPLY_FLAG(0x1610, 8)
		APPLY_FLAG(0x1611, 0x10)
		APPLY_FLAG(0x1612, 0x20)
		APPLY_FLAG(0x1613, 0x40)
		APPLY_FLAG(0x1614, 0x80)
		APPLY_FLAG(0x1615, 0x100)
		APPLY_FLAG(0x1616, 0x200)
		APPLY_FLAG(0x1617, 0x400)
		APPLY_FLAG(0x1618, 0x800)
		APPLY_FLAG(0x1619, 0x1000)
		APPLY_FLAG(0x161A, 0x2000)
		APPLY_FLAG(0x161B, 0x4000)
		APPLY_FLAG(0x161C, 0x8000)
		APPLY_FLAG(0x161D, 0x10000)
		APPLY_FLAG(0x161E, 0x20000)
		APPLY_FLAG(0x161F, 0x40000)
		APPLY_FLAG(0x1620, 0x80000)
		APPLY_FLAG(0x1621, 0x19BFF)
		APPLY_FLAG(0x1622, 0xFFFFFFFF)

		cGridString text;
		cGridString name;
		cGridString unusedText;   // (constructed and destroyed, never used)
		uint32_t i, count;
		cGridCellMatrix *cells = 0;
		for (i = 0, count = bag->end - bag->begin; i < count; i++)
		{
			if (bag->begin[i].id == 0x1625 && bag->begin[i].value->GetType() == 0x800E)
			{
				bag->begin[i].value->GetString(reinterpret_cast<cRZString *>(&text));
				cGridCellSpec cell;
				int column, row;
				uint32_t flags;
				if (SplitSpec(reinterpret_cast<cRZString *>(&text), &column, &row, &flags, reinterpret_cast<cRZString *>(&name), &cell.font, &cell.fontStyle, &cell.alignX, &cell.alignY, &cell.wrap, &cell.color))
				{
					uint32_t group, instance;
					// (the binary tests the last grid flag property here, not the cell's own flags)
					if (!(value & 0x40000))
						sscanf(name.ToChar(), "%08x,%08x", &group, &instance);
					if (!cells)
					{
						cells = new cGridCellMatrix;
						cGridMatrixHolder<cGridCellMatrix> *holder = new cGridMatrixHolder<cGridCellMatrix>(cells);
						holder->AddRef();
						cObjectVariant *variant = new cObjectVariant;
						variant->SetUnknown(holder);
						win->SetParam(0x287A7136, variant);
						holder->Release();
					}
					cell.flags = flags;
					if (flags & 0x40000)
					{
						cell.text.Sprintf("%s", name.c_str());
						if (flags & 0x80000)
							grid->SetCellTextValue(column, row, cell.text.ToChar(), cell.text.size(), 1, true);
						else
							grid->SetCellTextValue(column, row, cell.text.ToChar(), cell.text.size(), 1, false);
					}
					else
					{
						cell.group = group;
						cell.instance = instance;
						if (flags & 0x2000)
						{
							cImgObj *image = LoadImg(cell.group, cell.instance);
							if (image)
							{
								grid->SetCellBitmap(column, row, image, 1);
								image->Release();
							}
						}
						else if (flags & 0x10000)
						{
							cGridString imageName;
							if (NameOfImage(cell.group, cell.instance, reinterpret_cast<cRZString *>(&imageName)))
							{
								if (flags & 0x80000)
									grid->SetCellTextValue(column, row, imageName.ToChar(), imageName.Strlen(), 1, true);
								else
									grid->SetCellTextValue(column, row, imageName.ToChar(), imageName.Strlen(), 1, false);
							}
						}
					}
					if (cell.flags & 0x1000)
					{
						cGridCellFormat format;
						if (cell.font)
							format.font = RZGetBtnSvc()->GetText(cell.font);
						format.fontStyle = cell.fontStyle;
						format.alignX = cell.alignX;
						format.alignY = cell.alignY;
						format.mode = (cell.flags & 0x100000) ? 1 : -1;
						format.wrap = cell.wrap;
						format.color = cell.color;
						grid->SetCellFormat(column, row, &format);
					}
					cells->Set(column, row, &cell, 0);
				}
			}
		}
		cGridColumnMatrix *columns = 0;
		for (i = 0, count = bag->end - bag->begin; i < count; i++)
		{
			if (bag->begin[i].id == 0x1626 && bag->begin[i].value->GetType() == 0x800E)
			{
				bag->begin[i].value->GetString(reinterpret_cast<cRZString *>(&text));
				cGridSizeSpec spec;
				spec.first = 0xDEADBEEF;
				spec.last = 0xDEADBEEF;
				spec.size = 0;
				if (sscanf(text.c_str(), "%d,%d,%d", &spec.first, &spec.last, &spec.size) == 3)
				{
					if (!columns)
					{
						columns = new cGridColumnMatrix;
						cGridMatrixHolder<cGridColumnMatrix> *holder = new cGridMatrixHolder<cGridColumnMatrix>(columns);
						holder->AddRef();
						cObjectVariant *variant = new cObjectVariant;
						variant->SetUnknown(holder);
						win->SetParam(0xC88CCB6D, variant);
						holder->Release();
					}
					columns->Set(spec.first, 0, &spec, 0);
					grid->SetColumnWidth(spec.first, 1, spec.size);
				}
			}
		}
		cGridRowMatrix *rows = 0;
		for (i = 0, count = bag->end - bag->begin; i < count; i++)
		{
			if (bag->begin[i].id == 0x1627 && bag->begin[i].value->GetType() == 0x800E)
			{
				bag->begin[i].value->GetString(reinterpret_cast<cRZString *>(&text));
				cGridSizeSpec spec;
				spec.first = 0xDEADBEEF;
				spec.last = 0xDEADBEEF;
				spec.size = 0;
				if (sscanf(text.c_str(), "%d,%d,%d", &spec.first, &spec.last, &spec.size) == 3)
				{
					if (!rows)
					{
						rows = new cGridRowMatrix;
						cGridMatrixHolder<cGridRowMatrix> *holder = new cGridMatrixHolder<cGridRowMatrix>(rows);
						holder->AddRef();
						cObjectVariant *variant = new cObjectVariant;
						variant->SetUnknown(holder);
						win->SetParam(0xC88CCB6E, variant);
						holder->Release();
					}
					rows->Set(0, spec.first, &spec, 0);
					grid->SetRowHeight(spec.first, spec.last - spec.first + 1, spec.size);
				}
			}
		}
	}
	else
	{
		uint8_t red, green, blue;
		red = green = blue = 0;
		GetPropColor(bag, 0x1623, &red, &green, &blue);
		uint32_t firstColor = grid->AsIGZWin()->MakeColor(red, green, blue);
		red = green = blue = 0;
		GetPropColor(bag, 0x1624, &red, &green, &blue);
		// (made before the grid pointer is read again for the last call)
		uint32_t secondColor = grid->AsIGZWin()->MakeColor(red, green, blue);
		grid->SetGridColors(firstColor, secondColor);
	}
}
#pragma code_seg()

// codegen-only: cRZString with visible bodies where this reader expands them (the older readers call them)
class cOptString : public cIGZString, public std::string
{
public:
	cOptString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cOptString(const cOptString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}
	cOptString(const char *src) : std::string(src), refCount(0) {}
	cOptString(const char *src, uint32_t length);
	cOptString(const cIGZString &src);
	cOptString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cOptString(const std::string &src);
	cOptString SplitToken(const char *delimiter);   // 0x0090E98C
	cOptString &operator=(const cOptString &src) { std::string::operator=(src); return *this; }
	virtual ~cOptString() {}

	void MakeLower();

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
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
// one entry of an option group
class cGroupOption
{
public:
	virtual void vfn_0x00() = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual cWinObj *GetWindow() = 0;   // 0x0C
};
// the option group interface 0xA1336CC0 (names inferred from what the reader passes)
class cIGZWinOptGrp
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual cWinObj *AsIGZWin() = 0;                            // 0x0C
	virtual void vfn_0x10() = 0;
	virtual void SetOptGrpFlag(uint32_t mask, bool value) = 0;         // 0x14
	virtual void SetGutters(int x, int y) = 0;                   // 0x18
	virtual void vfn_0x1C() = 0;
	virtual void SetLabelFont(void *text) = 0;                     // 0x20
	virtual void SetBtnFont(void *text) = 0;                     // 0x24
	virtual void SetFontColor(uint32_t which, uint32_t color) = 0;   // 0x28
	virtual void vfn_0x2C() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void SetValue(uint32_t index) = 0;               // 0x38
	virtual void OptBtnAdd(uint32_t id, cOptString *name, uint32_t value, cImgObj *image, const int *rect) = 0;   // 0x3C
	virtual void vfn_0x40() = 0;
	virtual void OptBtnMoveTo(uint32_t id, int x, int y) = 0;    // 0x44
	virtual void OptBtnSize(uint32_t id, int x, int y) = 0;  // 0x48
	virtual bool GetOptBtn(uint32_t id, cGroupOption **out) = 0;      // 0x4C
	virtual void SetBackBMP(cImgObj *image) = 0;                   // 0x50
	virtual void SetOutlineColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 0x54
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5C() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6C() = 0;
	virtual void SetAutoFillType(uint32_t mode, uint32_t value) = 0;     // 0x70
};
#pragma code_seg(".text$00956C46")
// (reads an option group's properties; without `apply` it reads only the list of options)
void ApplyOptGroupProps(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cIGZWinOptGrp> group;
	if (win->QueryInterface(0xA1336CC0, group.AsPPVoid()))
	{
		if (apply)
		{
			{
				uint32_t value;
				if (GetPropUInt(bag, 0xF00, &value))
					group->SetOptGrpFlag(1, value == 1);
				if (GetPropUInt(bag, 0xF01, &value))
					group->SetOptGrpFlag(2, value == 1);
				if (GetPropUInt(bag, 0xF02, &value))
					group->SetOptGrpFlag(4, value == 1);
				if (GetPropUInt(bag, 0xF019, &value))
					group->SetOptGrpFlag(8, value == 1);
			}
			int spacingX, spacingY;
			if (GetPropInt2(bag, 0xF004, &spacingX, &spacingY))
				group->SetGutters(spacingX, spacingY);
			cOptString caption;
			{
				uint32_t value;
				if (GetPropUInt(bag, 0xF03, &value))
				{
					group->SetLabelFont(RZGetBtnSvc()->GetText(value));
					SetCaptionId(win, value, 0);
				}
				else if (GetPropString(bag, reinterpret_cast<cRZString *>(&caption), 0xF03))
					SetCaptionString(win, reinterpret_cast<cRZString *>(&caption), 0);
				if (GetPropUInt(bag, 0xF04, &value))
				{
					group->SetBtnFont(RZGetBtnSvc()->GetText(value));
					SetCaptionId(win, value, 1);
				}
				else if (GetPropString(bag, reinterpret_cast<cRZString *>(&caption), 0xF04))
					SetCaptionString(win, reinterpret_cast<cRZString *>(&caption), 1);
			}
			uint32_t red, green, blue;
			if (GetPropColor(bag, 0xF05, (uint8_t *)&red, (uint8_t *)&green, (uint8_t *)&blue))
				group->SetFontColor(0, RZGetGfxSys()->MakeColor(red, green, blue));
			if (GetPropColor(bag, 0xF06, (uint8_t *)&red, (uint8_t *)&green, (uint8_t *)&blue))
				group->SetFontColor(1, RZGetGfxSys()->MakeColor(red, green, blue));
			if (GetPropColor(bag, 0xF07, (uint8_t *)&red, (uint8_t *)&green, (uint8_t *)&blue))
				group->SetFontColor(2, RZGetGfxSys()->MakeColor(red, green, blue));
			if (GetPropColor(bag, 0xF08, (uint8_t *)&red, (uint8_t *)&green, (uint8_t *)&blue))
				group->SetFontColor(3, RZGetGfxSys()->MakeColor(red, green, blue));
			if (GetPropColor(bag, 0xF09, (uint8_t *)&red, (uint8_t *)&green, (uint8_t *)&blue))
				group->SetFontColor(4, RZGetGfxSys()->MakeColor(red, green, blue));
			cOptString fontKey;
			if (GetPropString(bag, reinterpret_cast<cRZString *>(&fontKey), 0xF0A))
			{
				uint32_t keyGroup, keyInstance;
				sscanf(fontKey.c_str(), "{%x,%x}", &keyGroup, &keyInstance);
				cOptString fontName;
				if (NameOfImage(keyGroup, keyInstance, reinterpret_cast<cRZString *>(&fontName)))
					group->AsIGZWin()->SetName(reinterpret_cast<cRZString *>(&fontName));
				uint32_t key[2];
				key[0] = keyGroup;
				key[1] = keyInstance;
				win->SetParam(0x4A4AF4AC, new cVarData(key, 8, 0x8000));
			}
			cOptString text;
			if (GetPropString(bag, reinterpret_cast<cRZString *>(&text), 0xF0B))
			{
				uint32_t imageGroup, imageInstance;
				if (sscanf(text.c_str(), "{%x,%x}", &imageGroup, &imageInstance) == 2)
				{
					cImgObj *image = LoadImg(imageGroup, imageInstance);
					if (image)
						group->SetBackBMP(image);
					SetParamPair(win, imageGroup, imageInstance, 0);
					if (image)
						image->Release();
				}
			}
			int red1, green1, blue1, red2, green2, blue2, red3, green3, blue3, red4, green4, blue4;
			if (GetPropString(bag, reinterpret_cast<cRZString *>(&text), 0x40B))
			{
				if (sscanf(text.c_str(), "(%d,%d,%d)(%d,%d,%d)(%d,%d,%d)(%d,%d,%d)", &red1, &green1, &blue1,
				                      &red2, &green2, &blue2, &red3, &green3, &blue3, &red4, &green4, &blue4) == 12)
				{
					group->SetOutlineColors(RZGetGfxSys()->MakeColor(red1, green1, blue1),
					                      RZGetGfxSys()->MakeColor(red2, green2, blue2),
					                      RZGetGfxSys()->MakeColor(red3, green3, blue3),
					                      RZGetGfxSys()->MakeColor(red4, green4, blue4));
				}
			}
			uint32_t fill;
			if (GetPropUInt(bag, 0xF0C, &fill))
			{
				if (fill == 0xF0E)
				{
					if (GetPropUInt(bag, 0xF10, &fill))
						group->SetAutoFillType(0, fill);
				}
				else
					group->SetAutoFillType(1, 0);
			}
		}
		else
		{
			cOptString token;
			cOptString name;
			cOptString line;
			uint32_t i, count;
			uint32_t id, value;
			int left, top, right, bottom;
			int x, y;
			uint32_t imageGroup = 0, imageInstance = 0;
			for (i = 0, count = bag->end - bag->begin; i < count; i++)
			{
				if (bag->begin[i].id == 0xF0D && bag->begin[i].value->GetType() == 0x800E)
				{
					bag->begin[i].value->GetString(reinterpret_cast<cRZString *>(&line));
					token = line.SplitToken(":");
					sscanf(token.c_str(), "%d", &id);
					name = line.SplitToken(":");
					token = line.SplitToken(":");
					sscanf(token.c_str(), "%d", &value);
					cImgObj *image = 0;
					token = line.SplitToken(":");
					if (sscanf(token.c_str(), "{%x,%x}", &imageGroup, &imageInstance) == 2)
						image = LoadImg(imageGroup, imageInstance);
					int rect[4] = { 0, 0, 1, 1 };
					token = line;
					if (sscanf(token.c_str(), "(%d,%d,%d,%d)", &left, &top, &right, &bottom) == 4)
					{
						rect[0] = left;
						rect[1] = top;
						rect[2] = right;
						rect[3] = bottom;
					}
					group->OptBtnAdd(id, &name, value, image, rect);
					cGroupOption *option = 0;
					if (group->GetOptBtn(id, &option))
					{
						SetParamPair(option->GetWindow(), imageGroup, imageInstance, 0);
						option->Release();
						option = 0;
					}
					if (image)
						image->Release();
				}
			}
			for (i = 0, count = bag->end - bag->begin; i < count; i++)
			{
				if (bag->begin[i].id == 0xF11 && bag->begin[i].value->GetType() == 0x800E)
				{
					bag->begin[i].value->GetString(reinterpret_cast<cRZString *>(&line));
					token = line.SplitToken(":");
					sscanf(token.c_str(), "%d", &id);
					if (sscanf(line.c_str(), "(%d,%d)", &x, &y) == 2)
						group->OptBtnMoveTo(id, x, y);
				}
				if (bag->begin[i].id == 0xF12 && bag->begin[i].value->GetType() == 0x800E)
				{
					bag->begin[i].value->GetString(reinterpret_cast<cRZString *>(&line));
					token = line.SplitToken(":");
					sscanf(token.c_str(), "%d", &id);
					if (sscanf(line.c_str(), "(%d,%d)", &x, &y) == 2)
						group->OptBtnSize(id, x, y);
				}
			}
			uint32_t selected;
			if (GetPropUInt(bag, 0x501, &selected))
				group->SetValue(selected);
			if (HasProp(bag, 0x304))
			{
				win->SetParam(0xDACF8F9C, new cVarBool(true));
				group->vfn_0x60();
			}
			else
				win->SetParam(0xDACF8F9C, new cVarBool(false));
		}
	}
}
#pragma code_seg()
// needs-merge-with: src/o1/cGZLegacyControl/GZWinPropReaders.cpp
// fixes-bug: draft skipped sort mode 3 (0x1311 fell into 0x1310), swapped style codes 0xF007/0xF008 (4 and 3) and tested a null property value that the binary does not test
// merge-vas: 00954212

// text edit window (interface 0x231A1C57)
struct cRZRect
{
	cRZRect() {}
	cRZRect(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
	int left, top, right, bottom;
};
#pragma code_seg(".text$0094E7C8")
void ApplyKProps(cWinObj *win, PropBag *bag, bool apply)
{
	cRZAutoRefCount<cTgtK_0094C1A4> t;
	if (win->QueryInterface(0x231A1C57, t.AsPPVoid()))
	{
		if (apply)
		{
			t->SetFlags(ApplyFlagTable(gFlagTblK_0094C1A4, bag, t->GetFlags()));
			int p, q;
			cBrowserString text;
			text.Construct();
			{
				uint32_t u;
				if (GetPropUInt(bag, 0xF000, &u))
				{
					t->SetTextId(u);
					SetCaptionId(win, u, 0);
				}
				else if (GetPropString(bag, (cRZString *)&text, 0xF000))
					SetCaptionString(win, (cRZString *)&text, 0);
			}
			{
				uint32_t r, g, b;
				if (GetPropColor(bag, 0xF00F, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
					t->SetColor(0, RZGetGfxSys()->MakeColor(r, g, b));
				if (GetPropColor(bag, 0xF010, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
					t->SetColor(2, RZGetGfxSys()->MakeColor(r, g, b));
				if (GetPropColor(bag, 0xF011, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
					t->SetColor(4, RZGetGfxSys()->MakeColor(r, g, b));
				if (GetPropColor(bag, 0xF012, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
					t->SetColor(1, RZGetGfxSys()->MakeColor(r, g, b));
				if (GetPropColor(bag, 0xF013, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
					t->SetColor(3, RZGetGfxSys()->MakeColor(r, g, b));
				if (GetPropColor(bag, 0xF014, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
					t->SetColor(5, RZGetGfxSys()->MakeColor(r, g, b));
				if (GetPropColor(bag, 0x407, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
					t->SetA(RZGetGfxSys()->MakeColor(r, g, b));
				if (GetPropColor(bag, 0x408, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
					t->SetB(RZGetGfxSys()->MakeColor(r, g, b));
				if (GetPropColor(bag, 0x40B, (uint8_t *)&r, (uint8_t *)&g, (uint8_t *)&b))
				{
					uint32_t w;
					GetPropUInt(bag, 0xF019, &w);
					bool enabled = w != 0;
					t->SetD(enabled, RZGetGfxSys()->MakeColor(r, g, b));
				}
			}
			{
			uint32_t r, g;
			{
				uint32_t w;
				if (GetPropUInt(bag, 0x409, &w))
					t->SetC(w);
			}
			if (GetPropInt2(bag, 0xF004, &p, &q))
			{
				t->SetE(p);
				t->SetF(q);
			}
			r = 0;
			if (GetPropUInt(bag, 0x40C, &r))
				t->SetG(r == 0);
			{
				uint32_t w;
				if (GetPropUInt(bag, 0x40D, &w))
					t->SetH(w);
			}
			if (GetPropInt2(bag, 0x40E, &p, &q))
				t->SetI(p, q);
			if (GetPropUInt(bag, 0x40F, &r))
				t->SetJ(r);
			if (GetPropUInt(bag, 0x410, &r))
				t->SetK(r);
			cBrowserString imageText;
			imageText.Construct();
			if (GetPropString(bag, (cRZString *)&imageText, 0x413) && sscanf(imageText.Str().c_str(), "{%x,%x}", &g, &r) == 2)
			{
				cImgObj *img = LoadImg(g, r);
				if (img)
				{
					cRZRect rect;
					if (GetPropInt4(bag, 0x414, (int *)&rect))
						t->SetImage1(img, reinterpret_cast<const int *>(&rect));
					else
						t->SetImage1(img, reinterpret_cast<const int *>(&cRZRect(0, 0, 0, 0)));
				}
				{
					cResKey3 key;
					key.group = g;
					key.instance = r;
					key.type = 0x856DDBAC;
					SetParamKey(win, 0x8B4BFEFC, &key);
				}
				SetParamPair(win, g, r, 0);
				if (img)
					img->Release();
			}
			if (GetPropString(bag, (cRZString *)&imageText, 0x411) && sscanf(imageText.Str().c_str(), "{%x,%x}", &g, &r) == 2)
			{
				cImgObj *img = LoadImg(g, r);
				if (img)
				{
					cRZRect rect;
					if (GetPropInt4(bag, 0x412, (int *)&rect))
						t->SetImage2(img, reinterpret_cast<const int *>(&rect));
					else
						t->SetImage2(img, reinterpret_cast<const int *>(&cRZRect(0, 0, 0, 0)));
				}
				{
					cResKey3 key;
					key.group = g;
					key.instance = r;
					key.type = 0x856DDBAC;
					SetParamKey(win, 0x8B4BFEFD, &key);
				}
				SetParamPair(win, g, r, 1);
				if (img)
					img->Release();
			}

			imageText.Destroy();
			}
			text.Destroy();
		}
		else
		{
			if (HasProp(bag, 0x304))
			{
				win->SetParam(0xDACF8F9C, new cVarBool(true));
				t->Reset();
			}
			else
				win->SetParam(0xDACF8F9C, new cVarBool(false));
		}
	}
}
#pragma code_seg()
