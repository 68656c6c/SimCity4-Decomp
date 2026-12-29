//@@block 0079CFE0
struct G186G_0079CFE0 { char pad_0xad[0x69]; char f69; };
struct G186Svc_0079CFE0 {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void vfn_0x28(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void vfn_0x38(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual G186G_0079CFE0* Get();
};
struct G186Dlg_0079CFE0 {
  virtual void v0(); virtual void AddRef(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void vfn_0x28(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void vfn_0x38(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void Pos(int,int,int,int); virtual void Move(int,int);
  char pad_0x4[0x194-4]; char f194;
  G186Dlg_0079CFE0* Ctor_0080ffc0(int);
  void Set_008105a0(void*, int);
  void Link_0080eef0(void*, unsigned);
};
struct G186Ob_0079CFE0 {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void vfn_0x28(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void vfn_0x38(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual int X(); virtual int Y();
};
struct G186Win_0079CFE0 {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual G186Ob_0079CFE0* Mk(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void S38(void*); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual int W(); virtual int H(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void Pos(int,int,int,int);
  char pad_0x4[0xd8 - 4]; G186Dlg_0079CFE0* d8;
  bool Base_0099bc31();
  void Base_0099c2c3();
  bool Init();
};
extern G186Svc_0079CFE0* DAT_00b43c94;
extern char DAT_00b0db60[];
void* FUN_005e55e0(unsigned);
#pragma code_seg(".text$0079CFE0")
bool G186Win_0079CFE0::Init()
{
    if (!Base_0099bc31()) {
        Base_0099c2c3();
        G186Ob_0079CFE0* a = Mk();
        G186Ob_0079CFE0* b = Mk();
        Pos(0, 0, b->X(), a->Y());
        G186Dlg_0079CFE0* p = (G186Dlg_0079CFE0*)FUN_005e55e0(0x228);
        d8 = p ? p->Ctor_0080ffc0(1) : 0;
        d8->AddRef();
        d8->Pos(0, 0, 0x300, 0x180);
        d8->Move((W() - 0x300) / 2, (H() - 0x180) / 2);
        d8->Set_008105a0(DAT_00b0db60, 3);
        d8->Link_0080eef0(this, 0x8aaafd43);
        d8->f194 = DAT_00b43c94->Get()->f69 != 0;
        S38(d8);
    }
    return true;
}
#pragma code_seg()



