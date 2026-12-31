#include <list>
#include "cRZAutoRefCount.h"
#include "cIGZCOM.h"
struct cGZPersistResourceKey
{
	unsigned type, group, instance;
	cGZPersistResourceKey() {}
	cGZPersistResourceKey(const cGZPersistResourceKey &other) : type(other.type), group(other.group), instance(other.instance) {}
	bool operator==(const cGZPersistResourceKey &other) const { return type == other.type && group == other.group && instance == other.instance; }
};
struct cIGZFreshnessScore_004E6E00 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
struct cIGZSoundSettings_004E6E00
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void SetType(unsigned type);              // +0x2c
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void SetGroup(unsigned group);            // +0x40
	virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
	virtual void SetInstance(unsigned instance);      // +0x54
	virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
	virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
	virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
	virtual void SetTarget(cIGZFreshnessScore_004E6E00 *score);   // +0x84
};
struct cIGZSoundRequest_004E6E00
{
	virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual cIGZSoundSettings_004E6E00 *GetSettings();         // +0x18
};
struct cIGZSoundSystem_004E6E00
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void Submit(cIGZSoundRequest_004E6E00 *request);   // +0x30
	virtual bool CreateRequest(unsigned classID, unsigned iid, void **request, int, int, int, int);   // +0x34
};
cIGZCOM *GetCOM_004E6E00();                                    // 0x0090DDF1
extern cIGZSoundSystem_004E6E00 *gSoundSystem_004E6E00;                 // 0x00B21954
struct cFreshnessEntry_004E6E00
{
	bool field_0x0_004E6E00;
	bool field_0x1_004E6E00;
	int field_0x4_004E6E00;
	int field_0x8_004E6E00;
	cGZPersistResourceKey key;                        // +0x0c
	cRZAutoRefCount<cIGZFreshnessScore_004E6E00> score;        // +0x18
	cFreshnessEntry_004E6E00() : field_0x0_004E6E00(false), field_0x1_004E6E00(true), field_0x4_004E6E00(0), field_0x8_004E6E00(0) {}
};
typedef std::list<cFreshnessEntry_004E6E00> FreshnessList_004E6E00;
struct cSC4AudioAmbienceLayer_004E6E00
{
	char pad_0x0[0x180];
	FreshnessList_004E6E00 freshnessScores;                    // +0x180
	bool AddFreshnessScore(const cGZPersistResourceKey &key);
};
#pragma code_seg(".text$004E6E00")
bool cSC4AudioAmbienceLayer_004E6E00::AddFreshnessScore(const cGZPersistResourceKey &key)
{
	for (FreshnessList_004E6E00::iterator it = freshnessScores.begin(); it != freshnessScores.end(); ++it)
	{
		if ((*it).key == key)
			return false;
	}
	cRZAutoRefCount<cIGZFreshnessScore_004E6E00> score;
	if (!GetCOM_004E6E00()->GetClassObject(0x3c1cf59e, 0xdc1cf595, score.AsPPVoid()))
		return false;
	cRZAutoRefCount<cIGZSoundRequest_004E6E00> request;
	if (!gSoundSystem_004E6E00->CreateRequest(0x2a2c0384, 0x5b523ba4, request.AsPPVoid(), 0, 0, 0, 0))
		return false;
	request->GetSettings()->SetTarget(score);
	request->GetSettings()->SetType(key.type);
	request->GetSettings()->SetGroup(key.group);
	request->GetSettings()->SetInstance(key.instance);
	gSoundSystem_004E6E00->Submit(request);
	cFreshnessEntry_004E6E00 entry;
	entry.score = score;
	entry.key = key;
	freshnessScores.push_back(entry);
	return true;
}
#pragma code_seg()
