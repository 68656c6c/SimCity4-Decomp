#include "cISC4Advice.h"
#include "cISC4AdvisorSystem.h"
#include "cISCLua.h"
#include "cSC4Advisor.h"

class cISC4AdvisorSystemX_0040F3A0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0;
	virtual cISCLua *GetScriptingContext() = 0;             // +0x28
};
extern cISC4AdvisorSystemX_0040F3A0 *gAdvisorSystemX;   // 0x00B207C0
extern const char *gHeadTableName;             // 0x00B07C98

// Table reader (Mac-less; names inferred): +0 lua stack top, +4 stack index, +8 Lua wrapper,
// +0xC valid flag, +0x10 a cRZString holding the last string read.
struct sLuaStr_0040F3A0
{
	const void *vptr;
	std::string str;
	uint32_t refCount;
};

class cLuaTableReader_0040F3A0
{
public:
	cLuaTableReader_0040F3A0(cISCLua *lua, const char *globalName, int index);   // 0x004084E0
	__forceinline ~cLuaTableReader_0040F3A0() {}
	int GetInt(int index);                    // 0x0040D330
	int mTop;
	int mTable;
	cISCLua *mLua;
	bool mValid;
	sLuaStr_0040F3A0 mString;
};

#pragma code_seg(".text$0040F3A0")
int32_t cSC4Advisor::GetHeadAnimID(int32_t index)
{
	std::vector<long> &heads = mHeadMale ? mMaleHeads : mFemaleHeads;
	if (mHeadIndex >= 0 && (uint32_t)mHeadIndex < heads.size())
	{
		cISCLua *lua = gAdvisorSystemX->GetScriptingContext();
		cLuaTableReader_0040F3A0 reader(lua, gHeadTableName, heads[mHeadIndex]);
		if (reader.mValid)
		{
			int value = reader.GetInt(index);
			reader.mLua->SetTop(reader.mTop);
			return value;
		}
	}
	return 0;
}

#pragma code_seg()
