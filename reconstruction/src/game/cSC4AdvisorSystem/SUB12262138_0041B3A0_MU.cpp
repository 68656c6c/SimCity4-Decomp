#include <string>
#include <string.h>
#include <hash_map>
#include "cIGZLua5.h"
#include "cIGZLua5Thread.h"
#include "cSC4AdvisorSystem.h"
void RZFillDwords_0041B3A0(void *dst, uint32_t value, uint32_t count);   // 0x00910003
typedef std::hash_map<std::string, int> NameValueMap_0041B3A0;
bool ReadNameValueTable_0041B3A0(cISCLua *lua, NameValueMap_0041B3A0 &values, int tableIndex);   // 0x005FCCE0
// puts the script stack back to the height it had
class cScriptStackGuard_0041B3A0
{
public:
    cScriptStackGuard_0041B3A0(cIGZLua5Thread *s) : stack(s)
    {
        if (stack)
        {
            stack->AddRef();
            top = stack->GetTop();
        }
        else
            top = 0;
    }
    ~cScriptStackGuard_0041B3A0()
    {
        if (stack)
        {
            stack->SetTop(top);
            stack->Release();
        }
    }
    int top;
    cIGZLua5Thread *stack;
};

// std::string == literal, operator== at 0x00418A40. The binary expands the first two comparisons of the loop and
// calls the operator for the third.
// codegen-only: forceinline helper; plain operator== and a plain inline helper tested, cl then calls all three.
__forceinline bool IsSameText_0041B3A0(const std::string &text, const char *literal)
{
    size_t length = strlen(literal);
    return text.size() == length && memcmp(text.data(), literal, length) == 0;
}
#pragma code_seg(".text$0041B3A0")
// reads the priority from which an advice pops up, per skill level, from the script's tuning constants
void cSC4AdvisorSystem::init_advice_popup_priority_thresholds()
{
    RZFillDwords_0041B3A0(mPopupThresholds, 100, 3);
    if (mScriptingContext != 0)
    {
        cScriptStackGuard_0041B3A0 guard(mScriptingContext->AsIGZLua5()->AsIGZLua5Thread());
        mScriptingContext->GetGlobal("tuning_constants");
        if (mScriptingContext->IsTable(-1))
        {
            mScriptingContext->PushString("ADVICE_POPUP_PRIORITIES_BY_SKILL_LEVEL");
            mScriptingContext->GetTable(-2);
            if (mScriptingContext->IsTable(-1))
            {
                NameValueMap_0041B3A0 values(100);
                if (ReadNameValueTable_0041B3A0(mScriptingContext, values, -1))
                {
                    for (NameValueMap_0041B3A0::iterator it = values.begin(); it != values.end(); ++it)
                    {
                        const std::string &name = (*it).first;
                        int value = (*it).second;
                        if (IsSameText_0041B3A0(name, "low"))
                            mPopupThresholds[0] = value;
                        else if (IsSameText_0041B3A0(name, "medium"))
                            mPopupThresholds[1] = value;
                        else if (name == "high")
                            mPopupThresholds[2] = value;
                    }
                }
            }
        }
    }
}
#pragma code_seg()
