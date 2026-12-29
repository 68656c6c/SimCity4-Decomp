//@@block 00418CE0
// d26 draft batch: tree/vector helpers 0x418B10-0x418FB0
#include <vector>

struct d26Rc_00418CE0 { virtual void f0_00418CE0(); virtual void AddRef(); virtual void Release(); };

struct d26Ptr_418CE0_00418CE0 { d26Rc_00418CE0 *p; ~d26Ptr_418CE0_00418CE0() { if (p) p->Release(); } };
struct d26Hld_418CE0_00418CE0 { char pad_0xad[0x74]; std::vector<d26Ptr_418CE0_00418CE0> v; d26Rc_00418CE0 *PopContextAdvice(); };
#pragma code_seg(".text$00418CE0")
d26Rc_00418CE0 *d26Hld_418CE0_00418CE0::PopContextAdvice()
{
    if (!v.empty())
    {
        d26Rc_00418CE0 *r = v.back().p;
        v.pop_back();
        return r;
    }
    return 0;
}
#pragma code_seg()








