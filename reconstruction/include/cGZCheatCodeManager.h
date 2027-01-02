#ifndef SC4_CGZCHEATCODEMANAGER_H
#define SC4_CGZCHEATCODEMANAGER_H

#include <list>
#include <set>
#include <vector>
#include "cRZString.h"
#include "sCheat.h"
#include "sKey2.h"

struct sLessU { bool operator()(uint32_t a, uint32_t b) const { return a < b; } };
struct sRec { uint32_t id, b, c, d; };

// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cGZCheatCodeManager.
class cGZCheatCodeManager
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);   // 0
	virtual uint32_t AddRef();                               // 1 (0x94BC3F)
	virtual uint32_t Release();                              // 2
	virtual bool RegisterCheatCode(uint32_t id, const cIGZString &name);
	virtual bool UnregisterCheatCode(uint32_t id);
	virtual bool AddNotification(cIGZUnknown *target, uint32_t id);
	virtual bool RemoveNotification(cIGZUnknown *target, uint32_t id);
	virtual bool AddNotification2(cIGZUnknown *target, uint32_t id);
	virtual bool RemoveNotification2(cIGZUnknown *target, uint32_t id);
	virtual void EnableCheatCodeHistory(bool b);
	virtual void ClearCheatCodeHistory();
	virtual bool GetCheatCodeSaveData(void *buf, uint32_t *size);
	virtual bool SetCheatCodeSaveData(const void *buf, uint32_t size);
	virtual uint32_t GetListOfAllCheatStrings(cIGZString **out, uint32_t *count);
	virtual uint32_t HasUserUsedCheat(uint32_t id);
	virtual bool GetCheatState(uint32_t id);
	virtual uint32_t GetCheatsWithEnabledStates(uint32_t *ids, uint32_t *count);
	virtual bool SetCheatState(uint32_t id, bool state);
	virtual bool SetStateShouldBeSaved(uint32_t id, bool save);
	virtual void ClearAllEnabledCheatStates();
	virtual bool SendCheatNotifications(const cIGZString &str, uint32_t id);
	virtual uint32_t DoesCheatCodeMatch(const cIGZString &str, uint32_t *id);
	virtual bool DoDefaultCheatCodeProcessing(const cIGZString &str, uint32_t *id);
	virtual bool EnableCheatCodes(bool enable, const cIGZString &key);
	virtual bool GetCheatCodesEnabled();
	virtual bool GetCheatCodePassword(uint8_t *buf, uint32_t *len);
	virtual bool SetCheatCodePassword(uint8_t *buf, uint32_t len);
	virtual bool SetEnableDisableStrings(const cIGZString &a, const cIGZString &b);

	uint8_t pad4[0x20 - 4];
	uint32_t refCount;      // +0x20
	bool historyEnabled;    // +0x24
	char pad25[3];
	std::list<sCheat> cheats;       // +0x28
	std::list<sKey2> targets;       // +0x2c
	std::list<sKey2> targets2;      // +0x30
	std::set<uint32_t, sLessU> states;      // +0x34
	std::vector<sRec> history;      // +0x40
	void AddCheatCodeHistoryRecord(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	cGZCheatCodeManager *Ctor();           // 0x00921970
	void Dtor();                 // 0x00921A6B
	cGZCheatCodeManager *SDel(unsigned flags);   // 0x00921B02
	uint8_t *password;              // +0x4c
	uint32_t passwordLen;           // +0x50
	bool enabled;                   // +0x54
	char pad55[3];
	cRZString enableStr;            // +0x58
	cRZString disableStr;           // +0x6c
};

#endif
