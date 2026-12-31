#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include <stddef.h>
#include <map>
#include "models/RZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZLua5Thread.h"

struct sLuaScript_008B32B0;

struct sLuaThread_008B32B0;

// one running script (created by the script manager)
class cIGZLuaScript_008B32B0 : public cIGZUnknown
{
public:
	virtual void vfn_0xc_008B32B0();
	virtual sLuaThread_008B32B0 *GetThread();   // +0x10
	virtual void vfn_0x14_008B32B0();
	virtual void SetOwner(sLuaScript_008B32B0 *script);   // +0x18
};

class cIGZLuaScriptManager_008B32B0 : public cIGZUnknown
{
public:
	virtual cIGZLua5Thread *GetInterpreter();   // +0xc
	virtual void vfn_0x10_008B32B0();
	virtual void vfn_0x14_008B32B0();
	virtual int CreateScript(void **out, int one, uint32_t iid);   // +0x18
};

// record of a script started by the server (0x54 bytes)
struct sLuaScript_008B32B0
{
	sLuaScript_008B32B0();    // 0x008B3200
	~sLuaScript_008B32B0();   // 0x008B2250

	cRZAutoRefCount<cIGZLuaScript_008B32B0> script;
	cRZString text;     // +0x04
	cRZString name;     // +0x18
	cRZString title;    // +0x2C
	int unknown_0x40;
	int unknown_0x44;
	bool running;       // +0x48
	bool unknown_0x49;
	int unknown_0x4c;
	void *callStack;    // +0x50 (std::list)
};

typedef void (*tLuaHook)(sLuaThread_008B32B0 *thread, void *record);
void LuaHook_008B32B0(sLuaThread_008B32B0 *thread, void *record);                               // 0x008AE850
int InstallThreadHook_008B32B0(sLuaThread_008B32B0 *thread, tLuaHook hook, int mask, int count);       // 0x008B9770
bool RZFileExists_008B32B0(const cIGZString &path);                                    // 0x00919E96
bool RZPathStem_008B32B0(const cIGZString &path, cIGZString &out, bool withExtension); // 0x0091A93D

class cGZLuaScriptServer_008B32B0
{
public:
	int RunScriptString(const cIGZString &text, const cIGZString &name, const cIGZString &title);
	void PostMessage(uint32_t data1, uint32_t type, uint32_t data2);   // 0x008AEBC0
	void InitScript_008B32B0(sLuaScript_008B32B0 *script);                              // 0x008B2540

	uint8_t pad_0x0[0x2c];
	int scriptCount;                                 // +0x2C
	int currentScript;                               // +0x30
	cRZAutoRefCount<cIGZLuaScriptManager_008B32B0> manager;   // +0x34
	uint8_t pad_0x38[4];
	std::map<int, sLuaScript_008B32B0 *> scripts;             // +0x3C
};

#pragma code_seg(".text$008B32B0")
int cGZLuaScriptServer_008B32B0::RunScriptString(const cIGZString &text, const cIGZString &name, const cIGZString &title)
{
	int id = -1;
	sLuaScript_008B32B0 *record = new sLuaScript_008B32B0;
	scriptCount++;
	if (!record->script)
	{
		record->text = text;
		record->name = name;
		record->running = false;
		record->unknown_0x4c = -1;
		cIGZLua5Thread *interpreter = manager->GetInterpreter();
		if (interpreter->LoadBuffer(record->text.c_str(), record->text.size(), record->name.c_str()) == 0)
		{
			cRZString label;
			cRZString fileName;
			if (RZFileExists_008B32B0(record->name))
				RZPathStem_008B32B0(record->name, fileName, false);
			else
				fileName = record->name;
			label.Sprintf("Main - \"%s\" - %d", fileName.c_str(), scriptCount);
			interpreter->PushString(label.c_str());
			interpreter->PushValue(-2);
			interpreter->RawSet(-10001);
			id = manager->CreateScript(record->script.AsPPVoid(), 1, 0x2b2810f7);
			if (id != -1)
			{
				record->script->SetOwner(record);
				currentScript = id;
				record->title = title;
				InitScript_008B32B0(record);
				record->running = true;
				if (scripts.find(id) == scripts.end())
					scripts.insert(std::map<int, sLuaScript_008B32B0 *>::value_type(id, record));
				else
					record->script = 0;
				sLuaThread_008B32B0 *thread = record->script->GetThread();
				InstallThreadHook_008B32B0(thread, LuaHook_008B32B0, 4, 0);
			}
		}
		else
			interpreter->Pop(1);
		if (id == -1)
			record->script = 0;
		else
		{
			PostMessage(id, 0x6ba990d8, 0);
			record = 0;   // now owned by the script map
		}
	}
	delete record;
	return id;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
