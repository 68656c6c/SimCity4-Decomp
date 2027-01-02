

struct G1284A_007FB130 { virtual void v0_007FB130(); virtual void AddRef_007FB130(); };
struct G1284B_007FB130 { bool Base_007FB130(unsigned id_007FB130, void **out_007FB130); };
struct G1284Q_007FB130 { bool QueryInterface(unsigned id_007FB130, void **out_007FB130); };
#pragma code_seg(".text$007FB130")
bool G1284Q_007FB130::QueryInterface(unsigned id_007FB130, void **out_007FB130)
{
    if (id_007FB130 == 0xa818edd8) {
        *out_007FB130 = (char *)this - 0x170;
        char *vb_007FB130 = (char *)this - 0x16c;
        ((G1284A_007FB130 *)(vb_007FB130 + (*(int **)vb_007FB130)[1]))->AddRef_007FB130();
        return true;
    }
    return ((G1284B_007FB130 *)((char *)this - 0x138))->Base_007FB130(id_007FB130, out_007FB130);
}
#pragma code_seg()






