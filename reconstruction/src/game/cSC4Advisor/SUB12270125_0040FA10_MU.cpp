#include "cISC4Advice.h"
#include "cISC4AdvisorSystem.h"
#include "cISCLua.h"
#include "cSC4Advisor.h"
#include "cRZString.h"

// reads the fields of one Lua table
class cTablePropertyReader_0040FA10
{
public:
	// 0x4084E0 (integrated in cTablePropertyReader_0040FA10/GM1298_004084E0_M.cpp, same body)
	// the body is visible: cl then knows that the reader_0040FA10 does not escape and keeps mLua_0040FA10 in a register
	cTablePropertyReader_0040FA10(cISCLua *lua, const char *table, int row)
		: mTop_0040FA10(lua->GetTop()), mRow_0040FA10(row), mLua_0040FA10(lua), mValid_0040FA10(false)
	{
		lua->GetGlobal(table);
		int count = lua->GetN(-1);
		mValid_0040FA10 = mRow_0040FA10 <= count && mRow_0040FA10 >= 0;
		if (mValid_0040FA10 && row)
		{
			lua->PushNumber((double)row);
			lua->GetTable(-2);
			mValid_0040FA10 = lua->IsTable(-1);
		}
	}
	~cTablePropertyReader_0040FA10() { if (mValid_0040FA10) mLua_0040FA10->SetTop(mTop_0040FA10); }
	int GetInt(const char *key)                  // out-of-line copy: 0x4079A0
	{
		if (mValid_0040FA10)
		{
			mLua_0040FA10->PushString(key);
			mLua_0040FA10->GetTable(-2);
			int value = mLua_0040FA10->ToSint32(-1);
			mLua_0040FA10->Pop(1);
			return value;
		}
		return 0;
	}
	int mTop_0040FA10;
	int mRow_0040FA10;
	cISCLua *mLua_0040FA10;
	bool mValid_0040FA10;
	cRZString mString;
};
extern cISC4AdvisorSystem *gAdvisorSys;   // 0xB207C0
extern const char *gAdvisorTable_0040FA10;            // 0xB07C98

// true if the chosen head is one of the rows found
inline bool cSC4Advisor::IsHeadValid() const
{
	if (mHeadMale)
	{
		if ((unsigned int)mHeadIndex >= mMaleHeads.size())
			return false;
	}
	else if ((unsigned int)mHeadIndex >= mFemaleHeads.size())
		return false;
	return true;
}
#pragma code_seg(".text$0040FA10")
bool cSC4Advisor::load_heads()
{
	cISCLua *lua = gAdvisorSys->GetScriptingContext();
	lua->GetGlobal(gAdvisorTable_0040FA10);
	int count = lua->GetN(-1);
	lua->Pop(1);
	mMaleHeads.clear();
	mFemaleHeads.clear();
	for (long row = 1; row <= count; ++row)
	{
		cTablePropertyReader_0040FA10 reader_0040FA10(lua, gAdvisorTable_0040FA10, row);
		if (reader_0040FA10.GetInt("advisor_type") == GetID())
		{
			if (reader_0040FA10.GetInt("advisor_gender") == 1)
				mMaleHeads.push_back(row);
			else
				mFemaleHeads.push_back(row);
		}
	}
	if (mHeadIndex >= 0)
	{
		if (IsHeadValid())
			return true;
		mHeadIndex = -1;
	}
	if (mHeadIndex < 0)
	{
		if (mMaleHeads.size() != 0)
		{
			mHeadMale = true;
			mHeadIndex = 0;
			return false;
		}
		if (mFemaleHeads.size() != 0)
		{
			mHeadMale = false;
			mHeadIndex = 0;
		}
	}
	return false;
}
#pragma code_seg()
