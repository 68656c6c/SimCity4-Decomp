//@@block 00619050
// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
template <class T> struct W_prmw_00619050 { T v; W_prmw_00619050() {} W_prmw_00619050(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00619050 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
struct G102AD_B_00619050 { virtual void v0_00619050(); virtual void v1_00619050(); virtual void v2_00619050(); virtual bool Chk_00619050(); };
struct G102AD_P_00619050 { virtual void v0_00619050(); virtual void v1_00619050(); virtual void v2_00619050(); virtual void v3(); virtual void v4(); virtual void v5_00619050(); virtual void v6_00619050(); virtual void v7_00619050(); virtual void v8_00619050(); virtual void v9_00619050(); virtual void v10_00619050(); virtual void v11_00619050(); virtual void v12_00619050(); virtual void v13_00619050(); virtual void v14_00619050(); virtual void v15_00619050(); virtual void v16_00619050(); virtual void v17_00619050(); virtual void v18_00619050(); virtual void v19_00619050(); virtual void v20_00619050(); virtual void v21_00619050(); virtual void v22_00619050(); virtual void v23_00619050(); virtual void v24_00619050(); virtual void v25_00619050(); virtual void v26_00619050(); virtual void v27_00619050(); virtual void v28_00619050(); virtual void v29_00619050(); virtual void v30_00619050(); virtual void v31_00619050(); virtual void v32_00619050(); virtual void v33_00619050(); virtual void v34_00619050(); virtual void v35_00619050(); virtual void v36_00619050(); virtual void v37_00619050(); virtual void v38_00619050(); virtual void v39_00619050(); virtual void v40_00619050(); virtual void v41_00619050(); virtual void v42_00619050(); virtual void v43_00619050(); virtual void v44_00619050(); virtual void v45_00619050(); virtual void v46_00619050(); virtual void v47_00619050(); virtual void v48_00619050(); virtual void v49_00619050(); virtual void v50_00619050(); virtual void v51_00619050(); virtual void v52_00619050(); virtual void v53_00619050(); virtual void v54_00619050(); virtual void v55_00619050(); virtual void v56_00619050(); virtual void v57_00619050(); virtual void v58_00619050(); virtual void v59_00619050(); virtual void v60_00619050(); virtual void v61_00619050(); virtual void v62_00619050(); virtual void v63_00619050(); virtual void v64_00619050(); virtual void v65_00619050(); virtual void v66_00619050(); virtual void v67_00619050(); virtual void v68_00619050(); virtual void v69_00619050(); virtual void v70_00619050(); virtual void v71_00619050(); virtual void v72_00619050(); virtual void v73_00619050(); virtual void v74_00619050(); virtual void v75_00619050(); virtual void v76_00619050(); virtual void v77_00619050(); virtual void v78_00619050(); virtual void v79_00619050();  virtual void Post_00619050(void* p, void* q); };
struct G102AD_Src_00619050 { int a,b,c,d,e,f,g,h,i,j,k,l; };
struct G102AD_00619050_00619050 : G102AD_P_00619050, G102AD_B_00619050 {
    char pad_0x8[0x9c - 8]; int f9c, fa0, fa4; char pad_0xa8[0xb4 - 0xa8]; int fb4, fb8, fbc;
    char pad_0xc0[0xcc - 0xc0]; int fcc, fd0, fd4; char pad_0xd8[0xe4 - 0xd8]; int fe4, fe8; W_prmw_00619050<int> fec;
    char pad_0xf0[0x124 - 0xf0]; char r124[12]; char r130[12];
    bool Init(G102AD_Src_00619050* s);
};
#pragma code_seg(".text$00619050")
bool G102AD_00619050_00619050::Init(G102AD_Src_00619050* s)
{
    if (Chk_00619050())
    {
        f9c = s->a;
        fa0 = s->b;
        fa4 = s->c;
        fb4 = s->d;
        fb8 = s->e;
        fbc = s->f;
        fcc = s->g;
        fd0 = s->h;
        fd4 = s->i;
        fe4 = s->j;
        fe8 = s->k;
        fec = s->l;
        Post_00619050(r124, r130);
        return true;
    }
    return false;
}
#pragma code_seg()
