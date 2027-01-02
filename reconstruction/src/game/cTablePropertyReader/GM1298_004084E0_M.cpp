#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"
#include "cSC4AdvisorSystem.h"

class cTablePropertyReader
{
public:
    cTablePropertyReader(cISCLua *lua, const char *tableName, int row);
    int mTop;
    int mRow;
    cISCLua *mLua;
    bool mValid;
    cRZString mName;
};
#pragma code_seg(".text$004084E0")
cTablePropertyReader::cTablePropertyReader(cISCLua *lua, const char *tableName, int row)
    : mTop(lua->GetTop()), mRow(row), mLua(lua), mValid(false)
{
    lua->GetGlobal(tableName);
    int n = lua->GetN(-1);
    mValid = mRow <= n && mRow >= 0;
    if (mValid && row)
    {
        lua->PushNumber((double)row);
        lua->GetTable(-2);
        mValid = lua->IsTable(-1);
    }
}
#pragma code_seg()

extern const char *DAT_00b07d08;   // name of the script table that lists the advisors
#pragma code_seg(".text$00419D60")
// reads the advisor table again: advisors that exist load their row, new ones are created
bool cSC4AdvisorSystem::update_advisors()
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
    {
        cTablePropertyReader reader(mScriptingContext, DAT_00b07d08, row);
        if (reader.mValid)
        {
            reader.mLua->PushString("id");
            reader.mLua->GetTable(-2);
            int id = reader.mLua->ToSint32(-1);
            reader.mLua->Pop(1);
            if (id)
            {
                cISC4Advisor *advisor = GetAdvisor(id);
                if (advisor)
                    advisor->Init(row);
                else
                    load_advisor(row);
            }
            reader.mLua->SetTop(reader.mTop);
        }
    }
    return true;
}
#pragma code_seg()

extern const char *DAT_00b07d38;              // name of the advice table

class cAdvice_004217C0
{
public:
    bool ReadBase(uint32_t id);               // 0x00408C70
    bool Init(uint32_t id);

    uint8_t pad_0x00[0x88];
    int mRow;                                 // +0x88
    uint8_t pad_0x8C[0xC0 - 0x8C];
    int mType;                                // +0xC0
};

#pragma code_seg(".text$004217C0")
bool cAdvice_004217C0::Init(uint32_t id)
{
    bool result = ReadBase(id);
    cISCLua *source = gAdvisorSystem->GetScriptingContext();
    cTablePropertyReader reader(source, DAT_00b07d38, mRow);
    if (!reader.mValid)
        return false;
    cISCLua *table = reader.mLua;
    table->PushString("nd_type");
    table->GetTable(-2);
    int type = table->ToSint32(-1);
    table->Pop(1);
    mType = type;
    table->SetTop(reader.mTop);
    return result;
}
#pragma code_seg()
