//@@block 004F0440


























































struct G1329U_004F0440_004F0440 { virtual void u0_004F0440(); virtual void u1_004F0440(); virtual void Release(); };
struct G1329M_004F0440_004F0440 { virtual bool QI(unsigned iid, void *out); };
struct G1329X_004F0440_004F0440 { bool IsOccupantIncluded(G1329M_004F0440_004F0440 *m); };
#pragma code_seg(".text$004F0440")
bool G1329X_004F0440_004F0440::IsOccupantIncluded(G1329M_004F0440_004F0440 *m)
{
    G1329U_004F0440_004F0440 *r = 0;
    bool res;
    if (m && m->QI(0x69d25c60, &r))
        res = true;
    else
        res = false;
    if (r) r->Release();
    return res;
}
#pragma code_seg()















