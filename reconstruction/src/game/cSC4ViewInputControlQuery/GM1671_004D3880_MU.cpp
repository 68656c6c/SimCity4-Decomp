//@@block 004D3880
void __cdecl RZSTLFree_004D3880(void *);
extern void *VT_a80810_004D3880[];
struct SLStr_4D3_004D3880 {
    void *vt; char *buf; int a, b, c, d, e, f;
    SLStr_4D3_004D3880();
    __forceinline ~SLStr_4D3_004D3880() { vt = VT_a80810_004D3880; if (buf) RZSTLFree_004D3880(buf); }
};
struct Occ_4D3_004D3880;
struct Bld_4D3_004D3880 {
    virtual void a00_004D3880(); virtual void a01_004D3880(); virtual void a02_004D3880(); virtual void a03_004D3880();
    virtual void a04_004D3880(); virtual void a05_004D3880(); virtual void a06_004D3880(); virtual void a07_004D3880();
    virtual void a08_004D3880(); virtual void a09_004D3880(); virtual void a10_004D3880(); virtual void a11_004D3880();
    virtual void a12_004D3880(); virtual void a13_004D3880(); virtual void a14_004D3880(); virtual void a15_004D3880();
    virtual void a16_004D3880(); virtual void a17_004D3880(); virtual void a18_004D3880(); virtual void a19_004D3880();
    virtual void a20_004D3880(); virtual void a21_004D3880(); virtual void a22_004D3880(); virtual void a23_004D3880();
    virtual void a24_004D3880(); virtual void a25_004D3880(); virtual void a26_004D3880(); virtual void a27_004D3880();
    virtual void a28_004D3880(); virtual void a29_004D3880(); virtual void a30_004D3880(); virtual void a31_004D3880();
    virtual void a32_004D3880(); virtual int GetPurpose(); virtual void a34_004D3880(); virtual void a35_004D3880();
    virtual void a36_004D3880(); virtual void a37_004D3880(); virtual void a38_004D3880(); virtual void a39_004D3880();
    virtual void a40_004D3880(); virtual void a41_004D3880(); virtual void a42_004D3880(); virtual void a43_004D3880();
    virtual void a44_004D3880(); virtual int GetWealth();
};
struct BMgr_4D3_004D3880 {
    virtual void a00_004D3880(); virtual void a01_004D3880(); virtual void a02_004D3880(); virtual void a03_004D3880();
    virtual void a04_004D3880(); virtual void a05_004D3880(); virtual void a06_004D3880(); virtual void a07_004D3880();
    virtual void a08_004D3880(); virtual void a09_004D3880(); virtual void a10_004D3880(); virtual void a11_004D3880();
    virtual void a12_004D3880(); virtual void a13_004D3880(); virtual Bld_4D3_004D3880 *GetBuilding(Occ_4D3_004D3880 *o);
};
extern BMgr_4D3_004D3880 *g_bmgr_B43D08_004D3880;
extern int g_rating_A9096C_004D3880;
int __cdecl RatingFn_4C4A30_004D3880(void *, int, int, int *);
bool __cdecl SC4LoadString_004D3880(SLStr_4D3_004D3880 *s, unsigned int group, unsigned int inst, int a);
void __cdecl GetSubjectiveOccupantRatingString_004D3880(Occ_4D3_004D3880 *o, int (__cdecl *fn)(void *, int, int, int *), int *data, SLStr_4D3_004D3880 *out);
bool __cdecl SetStaticControlText_004D3880(int win, unsigned int id, SLStr_4D3_004D3880 *s);
#pragma code_seg(".text$004D3880")
bool SetOrGetResidentialBuildingCommute_004D3880(int win, unsigned int id, bool set, Occ_4D3_004D3880 *occ)
{
    if (!set)
    {
        return true;
    }
    if (!occ)
    {
        return true;
    }
    SLStr_4D3_004D3880 str;
    Bld_4D3_004D3880 *b = g_bmgr_B43D08_004D3880->GetBuilding(occ);
    Bld_4D3_004D3880 * c_25 = b;
    if (!c_25 || c_25->GetPurpose() != 4 || c_25->GetWealth() != 4)
    {
        GetSubjectiveOccupantRatingString_004D3880(occ, RatingFn_4C4A30_004D3880, &g_rating_A9096C_004D3880, &str);
    }
    else
    {
        SC4LoadString_004D3880(&str, 0xea5524eb, 0x0a71fad3, 0);
    }
    SetStaticControlText_004D3880(win, id, &str);
    return true;
}
#pragma code_seg()


