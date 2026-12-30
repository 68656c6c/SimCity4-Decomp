// flags: o1
// cGZCheatCodeManager (Mac name; vtable 0x00ACFCD0, secondary vtables at +4/+8).
// Small methods. Slot order follows gzcom-dll's cIGZCheatCodeManager.
#include <string>
#include "gzcom.h"

#include <list>
#include <string.h>
#include <vector>
#include <set>
#include <algorithm>
#include "cRZString.h"

struct sKey2_00921621
{
	uint32_t a, b;
	bool operator==(const sKey2_00921621 &o) const;
};

struct sCheat_00921621
{
	cRZString name;
	uint32_t id;
	bool state;
	sCheat_00921621() {}
	sCheat_00921621(const sCheat_00921621 &o);   // 0x009217F2
};

struct sLessU_00921621 { bool operator()(uint32_t a, uint32_t b) const { return a < b; } };
inline const uint32_t &MinU_00921621(const uint32_t &a, const uint32_t &b) { return a < b ? a : b; }
struct sDate8_00921621 { sDate8_00921621(); uint32_t a, b; };   // cRZDate (0x0091307C)
struct sRec_00921621 { uint32_t id, b, c, d; };

class cCheatMgr_00921621
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);   // 0
	virtual uint32_t AddRef();                               // 1 (0x94BC3F)
	virtual uint32_t Release();                              // 2
	virtual bool RegisterCheatCode_00921621(uint32_t id, const cIGZString &name);
	virtual bool UnregisterCheatCode_00921621(uint32_t id);
	virtual bool AddNotification_00921621(cIGZUnknown *target, uint32_t id);
	virtual bool RemoveNotification_00921621(cIGZUnknown *target, uint32_t id);
	virtual bool AddNotification2_00921621(cIGZUnknown *target, uint32_t id);
	virtual bool RemoveNotification2_00921621(cIGZUnknown *target, uint32_t id);
	virtual void EnableCheatCodeHistory_00921621(bool b);
	virtual void ClearCheatCodeHistory_00921621();
	virtual bool GetCheatCodeSaveData_00921621(void *buf, uint32_t *size);
	virtual bool SetCheatCodeSaveData_00921621(const void *buf, uint32_t size);
	virtual uint32_t GetListOfAllCheatStrings_00921621(cIGZString **out, uint32_t *count);
	virtual uint32_t HasUserUsedCheat_00921621(uint32_t id);
	virtual bool GetCheatState_00921621(uint32_t id);
	virtual uint32_t GetCheatsWithEnabledStates_00921621(uint32_t *ids, uint32_t *count);
	virtual bool SetCheatState_00921621(uint32_t id, bool state);
	virtual bool SetStateShouldBeSaved_00921621(uint32_t id, bool save);
	virtual void ClearAllEnabledCheatStates_00921621();
	virtual bool SendCheatNotifications_00921621(const cIGZString &str, uint32_t id);
	virtual uint32_t DoesCheatCodeMatch_00921621(const cIGZString &str, uint32_t *id);
	virtual bool DoDefaultCheatCodeProcessing(const cIGZString &str, uint32_t *id);
	virtual bool EnableCheatCodes_00921621(bool enable, const cIGZString &key);
	virtual bool GetCheatCodesEnabled_00921621();
	virtual bool GetCheatCodePassword_00921621(uint8_t *buf, uint32_t *len);
	virtual bool SetCheatCodePassword_00921621(uint8_t *buf, uint32_t len);
	virtual bool SetEnableDisableStrings_00921621(const cIGZString &a, const cIGZString &b);

	uint8_t pad4[0x20 - 4];
	uint32_t refCount;      // +0x20
	bool historyEnabled;    // +0x24
	char pad_0xad25[3];
	std::list<sCheat_00921621> cheats;       // +0x28
	std::list<sKey2_00921621> targets;       // +0x2c
	std::list<sKey2_00921621> targets2;      // +0x30
	std::set<uint32_t, sLessU_00921621> states;      // +0x34
	std::vector<sRec_00921621> history;      // +0x40
	void AddHistory_00921621(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	cCheatMgr_00921621 *Ctor_00921621();           // 0x00921970
	void Dtor_00921621();                 // 0x00921A6B
	cCheatMgr_00921621 *SDel_00921621(unsigned flags);   // 0x00921B02
	uint8_t *password;              // +0x4c
	uint32_t passwordLen;           // +0x50
	bool enabled;                   // +0x54
	char pad_0xad55[3];
	cRZString enableStr;            // +0x58
	cRZString disableStr;           // +0x6c
};

#pragma code_seg(".text$00921621")
bool cCheatMgr_00921621::DoDefaultCheatCodeProcessing(const cIGZString &str, uint32_t *id)
{
	*id = 0;
	if (enabled && DoesCheatCodeMatch_00921621(str, id))
	{
		sDate8_00921621 date;
		SendCheatNotifications_00921621(str, *id);
		AddHistory_00921621(*id, date.b, 0, 0);
		return true;
	}
	if (enableStr.empty() && disableStr.empty())
		return false;
	cRZString cmd_00921621(str);
	cmd_00921621.Trim();
	cmd_00921621.MakeLower();
	if (cmd_00921621.find(enableStr) == 0)
	{
		cRZString rest(cmd_00921621.Mid(enableStr.size(), (uint32_t)-1), cmd_00921621.size() - enableStr.size(), (uint32_t)-1);
		rest.LTrim();
		EnableCheatCodes_00921621(true, rest);
	}
	else if (cmd_00921621.find(disableStr) == 0)
	{
		cRZString rest(cmd_00921621.Mid(disableStr.size(), (uint32_t)-1), cmd_00921621.size() - disableStr.size(), (uint32_t)-1);
		rest.LTrim();
		EnableCheatCodes_00921621(false, rest);
	}
	else
		return false;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora
