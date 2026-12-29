//@@block 00794A20
#include <vector>
struct O79_00794A20 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void Release(); };
struct C79_00794A20 { char pad_0xad[0x1e4]; std::vector<O79_00794A20*> bm; bool F(); };
#pragma code_seg(".text$00794A20")
bool C79_00794A20::F()
{
    if (!bm.empty())
    {
        int n = bm.size();
        for (int i = 0; i < n; i++)
            bm[i]->Release();
        bm.clear();
    }
    return true;
}
#pragma code_seg()



