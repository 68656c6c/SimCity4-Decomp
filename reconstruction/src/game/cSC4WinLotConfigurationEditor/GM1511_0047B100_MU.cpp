#include <vector>
//@@block 0047B100
void __fastcall FUN_0047b100(int arg1, int _edx, int arg2);
struct LotCfg47_0047B100 { char d[0x34]; };
struct Data47_0047B100 {
    char pad_0xad[0x90];
    std::vector<LotCfg47_0047B100> v;
};
struct Ed47_0047B100 {
    char pad_0xad[0x190];
    Data47_0047B100 *data;
    char pad_0x194[0x1b0 - 0x194];
    LotCfg47_0047B100 *sel;
    int idx;
    bool capturing;
    bool FUN_0099be0a_0047B100();
    void FUN_0099be1e_0047B100();
    void FUN_0047b100(LotCfg47_0047B100 *obj);
};
#pragma code_seg(".text$0047B100")
void Ed47_0047B100::FUN_0047b100(LotCfg47_0047B100 *obj)
{
    if (sel != obj) {
        if (capturing) {
            capturing = false;
            if (FUN_0099be0a_0047B100())
                FUN_0099be1e_0047B100();
        }
        sel = obj;
        if (obj) {
            Data47_0047B100 *d = data;
            idx = -1;
            for (unsigned int i = 0; i < data->v.size(); i++) {
                if (obj == &d->v[i])
                    idx = i;
            }
            if (idx == -1)
                idx = 0;
        } else {
            idx = 0;
        }
    }
}
#pragma code_seg()


