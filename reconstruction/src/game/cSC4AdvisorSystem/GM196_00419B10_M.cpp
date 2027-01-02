#include "cRZString.h"
#include "cSC4AdvisorSystem.h"

// Reads one row of a script table; row 0 stands for the table itself.
class cTablePropertyReader
{
public:
	// The constructor is 0x004084E0. Its body stands here, not expanded, because the program leaves out the vtable store of the string's
	// destructor: cl does that only when it has seen the constructor.
	cTablePropertyReader(cISCLua *lua, const char *tableName, int row)
		: mTop(lua->GetTop()), mRow(row), mLua(lua), mValid(false)
	{
		lua->GetGlobal(tableName);
		int count = lua->GetN(-1);
		mValid = mRow <= count && mRow >= 0;
		if (mValid && row) {
			lua->PushNumber((double)row);
			lua->GetTable(-2);
			mValid = lua->IsTable(-1);
		}
	}
	int mTop;
	int mRow;
	cISCLua *mLua;
	bool mValid;
	cRZString mName;
};

extern const char *DAT_00b07d08;   // name of the script table that lists the advisors

// Loads the advisors of all rows.
#pragma code_seg(".text$00419B10")
bool cSC4AdvisorSystem::load_advisors()
{
	{
		cTablePropertyReader table(mScriptingContext, DAT_00b07d08, 0);
		if (!table.mValid)
			return false;
		table.mLua->SetTop(table.mTop);
	}
	mScriptingContext->GetGlobal(DAT_00b07d08);
	int count = mScriptingContext->GetN(-1);
	mScriptingContext->Pop(1);
	for (int row = 1; row <= count; row++)
		load_advisor(row);
	return true;
}
#pragma code_seg()
