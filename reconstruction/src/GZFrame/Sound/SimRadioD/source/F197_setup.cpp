// flags: o1
// 0x008D49F8 cRZRadio::SetupDiskStations (f197, from f175's near miss)
// cRZRadio (service id 0x1D07B39F, ctor 0x008D35AB, size 0x90): the radio service.
// Bases: cRZSystemService (+0, cRZUnknown at +4), cIGZRadio (+0x1C, vtable 0x00ACC310),
// the sound event handler cISndHandler (+0x20, vtable 0x00ACC2FC). Methods that override cIGZRadio
// virtuals only are compiled with the secondary this. Names from the Mac build / gzcom.
#include <string>
#include <vector>
#include <list>
#include <algorithm>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZUnknown.h"
#include "cRZTimer.h"
#include "cIGZRadioStation.h"
#include "cRZRadio.h"

struct sStr78;

struct sStr78   // a string temporary whose destructor is the plain one
{
	uint32_t vp;
	std::string s;
	uint32_t rc;
	sStr78(const std::string &src);   // 0x00408B90
};

typedef unsigned char u8;
typedef unsigned int u32;

// a radio station (cRZDiskRadioStation): slots 0-2 cIGZUnknown, then
class cIGZRadio;

// the radio sound object (+0x6C) and the interface 0x09D002D2 of it
template <class B, int N> struct IdxB {};
template <class B, int N> struct FillOn : FillOn<B, N - 1> { virtual void f(IdxB<B, N>) = 0; };
template <class B> struct FillOn<B, 0> : B { };

// the framework (0x008793EC): slots 9-12
class cIGZSystemService;

bool RZDirectoryExists(const cRZString &path);   // 0x0091B312 (cdecl)

// message data (slots 9, 14, 28, 29 used) and the message itself

class cIGZService0054B7D5;

// the radio as the station sees it (slots 6, 7, 15, 26, 34 used)
class cRadA { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0;
	virtual void *GetRadioSound() = 0;
	virtual bool PlaySong(const cIGZString &song) = 0;
};
class cRadB : public FillOn<cRadA, 7>
{
public:
	virtual int GetVolume() = 0;
};
class cRadC : public FillOn<cRadB, 10>
{
public:
	virtual bool GetOption(u32 option) = 0;
};
class cIGZRadioX : public FillOn<cRadC, 7>
{
public:
	virtual bool IsPlaying() = 0;
};

struct cAlloc { char c; cAlloc() {} };
struct cListBase { u32 node; cListBase(const cAlloc &a); ~cListBase(); };   // 0x0043AEF0, 0x0043AF20
struct cStrList { cListBase base; u32 it; cStrList(const cAlloc &a) : base(a) {} };

struct cPool
{
	std::vector<u32> v;
	u32 pad[3];
	cRZTimer timer;
	cPool();
	~cPool();
};

class __declspec(novtable) cIRadioStation : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool OnIdle() = 0;
	virtual bool SetRadio(cIGZRadioX *radio) = 0;
	virtual void SetStation() = 0;
	virtual void UnsetStation() = 0;
	virtual void GetStationCallSign(u8 *out) = 0;
	virtual void GetStationDescription(cIGZString *out) = 0;
	virtual bool IsOnTheAir() = 0;
	virtual void SetPlaylistMode(u32 v) = 0;
	virtual void SetShuffleStrategy(u32 v) = 0;
	virtual void Slot14(std::list<cRZString> *src) = 0;
};

class cRZDiskRadioStation : public cIRadioStation
{
public:
	cRZDiskRadioStation();
	virtual ~cRZDiskRadioStation();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return ++refCount; }
	virtual uint32_t Release()
	{
		if (refCount > 1)
			return --refCount;
		delete this;
		return 0;
	}
	virtual bool Init() { return true; }
	virtual bool Shutdown() { return true; }
	virtual bool OnIdle();
	virtual bool SetRadio(cIGZRadioX *r);
	virtual void SetStation();
	virtual void UnsetStation() {}
	virtual void GetStationCallSign(u8 *out);
	virtual void GetStationDescription(cIGZString *out);
	virtual bool IsOnTheAir() { return f8; }
	virtual void SetPlaylistMode(u32 v) { lf8 = v; }
	virtual void SetShuffleStrategy(u32 v);
	virtual void Slot14(std::list<cRZString> *src);
	virtual void LoadAllPlaylists();
	virtual void Slot17(u32 a);
	virtual void ShufflePlayList(void *dir, void *items, int strategy);
	virtual void ShuffleCycle();
	virtual bool IsCycleTypePresent(u32 kind);
	virtual void MoveToNextPlaylistItem(u32 kind);
	virtual bool Slot22();
	virtual bool StartPlayingNextSelectionOfGivenType(u32 kind);
	virtual void ReadCallSignFromDisk();
	virtual void Slot25();
	virtual void Slot26();

	bool DoesFileExist(const cIGZString &name);   // 0x008D3EE0

	u32 refCount;
	u8 f8, f9;
	u32 padc;
	cPool pool;
	cIGZRadioX *radio;   // +0x40
	void *sound;         // +0x44
	cRZString s48;
	cRZString t5c, t70, t84;
	cStrList l98;
	cRZString ta0;
	cStrList lb4;
	cRZString tbc;
	cStrList ld0;
	cRZString td8;
	cStrList lec;
	cListBase lf4;
	u32 lf8, lfc;
};

struct cDirIt
{
	cDirIt(const cRZString &path, int a, int b, int c);   // 0x0091BD31
	~cDirIt();                                             // 0x0091B2F7
	void Open(const cRZString &path, int flag);            // 0x0091BCAD
	void List(cListBase &out, int flag);                   // 0x0091B9D5
	char d[0x34];
};
struct sStrQ : public cRZString { sStrQ(); using cRZString::operator=; };   // 0x00578390
struct sStrAB : public cRZString { sStrAB(); sStrAB &operator=(const sStr78 &src); };   // 0x00578390, 0x00424380
class cLangMgrQ { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual int GetLanguage() = 0;
};
struct cSNode { cSNode *next; cSNode *prev; cRZString val; };
extern const char *gRS44;   // 0x00B16044
extern const char *gRS48;   // 0x00B16048
extern const char *gRS4C;   // 0x00B1604C
extern const char *gRS50;   // 0x00B16050
extern const char *gRS54;   // 0x00B16054
extern const char *gRS58;   // 0x00B16058

// B's destructor has no vptr store: a plain layout copy of cRZString
struct sStrB { void *vt; std::string s; u32 rc; sStrB(); sStrB &operator=(const sStr78 &src); };   // 0x00578390, 0x00424380
// list iterator: *it is an inline call, so &val+4 is not folded into the node offset
struct cSIt { cSNode *p; cSIt(cSNode *q) : p(q) {} cRZString &operator*() const { return p->val; } };

bool RZDirectoryExists(const cRZString &path);   // 0x0091B312 (cdecl) (already declared above)

#pragma code_seg(".text$008D49F8")
bool cRZRadio::SetupDiskStations()
{
	sStrAB A;
	sStrB B;
	sStrQ C, D;
	cListBase L((cAlloc()));
	cDirIt it(sStrQ(), 0, 0, 0);
	u32 count = 0;
	A = directory + gRS48;
	B = directory + gRS44;
	it.Open(A, 0);
	it.List(L, 0);
	if (((cSNode *)L.node)->next != (cSNode *)L.node)
	{
		RemoveAllStations(true);
		cSIt n(((cSNode *)L.node)->next);
		count = 0;
		while (n.p != (cSNode *)L.node)
		{
			C = A;
			C.append(*n);
			C.push_back((char)0x5c);
			C.append(gRS58);
			if (!RZDirectoryExists(C))
			{
				n.p = n.p->next;
				continue;
			}
			cRZDiskRadioStation *st = new cRZDiskRadioStation();
			st->AddRef();
			AddStation((cIGZRadioStation *)st);
			count++;
			if (f2c & 1) st->SetShuffleStrategy(1); else st->SetShuffleStrategy(0);
			(*n).push_back((char)0x5c);
			st->t70 = A + *n;
			st->t84 = st->t70 + gRS4C;
			st->ta0 = st->t70 + gRS50;
			GetLanguageDirectoryName(0, &D);
			C = st->ta0 + D;
			if (((cLangMgrQ *)languageManager)->GetLanguage() != 1 && !DoesAtLeastOneSoundEntryExistForTheGivenDirectory(C))
			{
				if (GetOption(3))
					GetLanguageDirectoryName(1, &D);
				else
					D.erase(0, (u32)-1);
			}
			st->ta0.append(D);
			st->tbc = directory + gRS44;
			GetLanguageDirectoryName(0, &D);
			C = st->tbc + D;
			if (((cLangMgrQ *)languageManager)->GetLanguage() != 1 && !DoesAtLeastOneSoundEntryExistForTheGivenDirectory(C))
			{
				if (GetOption(3))
					GetLanguageDirectoryName(1, &D);
				else
					D.erase(0, (u32)-1);
			}
			st->tbc.append(D);
			st->td8 = st->t70 + gRS54;
			GetLanguageDirectoryName(0, &D);
			C = st->td8 + D;
			if (((cLangMgrQ *)languageManager)->GetLanguage() != 1 && !DoesAtLeastOneSoundEntryExistForTheGivenDirectory(C))
			{
				if (GetOption(3))
					GetLanguageDirectoryName(1, &D);
				else
					D.erase(0, (u32)-1);
			}
			st->td8.append(D);
			st->Slot22();
			n.p = n.p->next;
		}
		if (current >= stations.size())
			current = 0;
	}
	return count != 0;
}
#pragma code_seg()
