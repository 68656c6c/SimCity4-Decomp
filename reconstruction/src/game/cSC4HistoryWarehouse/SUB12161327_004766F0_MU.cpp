struct cSC4HistoryWarehouse_00a8ccb4_VT_004766F0 {        // vtable 00a8ccb4, 14 slots (OpenSC4 ABI tables)
    virtual int QueryInterface(int, int);   // +0x0
    virtual int AddRef();   // +0x4
    virtual int Release();   // +0x8
    virtual char Init();   // +0xc
    virtual int Shutdown();   // +0x10
    virtual int GetCount(int, int, int, int);   // +0x14
    virtual int GetTrend_004766F0(int, int, int, int, int);   // +0x18
    virtual int GetMinMaxAverage_004766F0(int, int, int, int, int, int);   // +0x1c
    virtual int GetPoint_004766F0(int, int, int);   // +0x20
    virtual int Coalesce_004766F0(int, int, int, int);   // +0x24
    virtual int Dispose_004766F0(int);   // +0x28
    virtual int Dispose_11_004766F0(int, int, int);   // +0x2c
    virtual int RecordHistoryData_004766F0(int, int);   // +0x30
    virtual int SetHistoryDataQueueLength_004766F0(int, int);   // +0x34
};
struct Sv373c_004766F0 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4_004766F0(); virtual void Reg(void *l, unsigned id); };
struct Sv373d_004766F0 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void e0_004766F0(); virtual void e1_004766F0(); virtual void e2_004766F0(); virtual void Set(void *o, int k, void *r, int m); };
struct Sub373_004766F0 { char *p; int a, b; void Ctor(const char *first, const char *last, char *flag); };
struct Rs373b_004766F0 { void *vt; Sub373_004766F0 s; int x; };
extern Sv373c_004766F0 *DAT_00b43ccc_004766F0;
extern Sv373d_004766F0 *DAT_00b43d5c_004766F0;
extern char VT_00a80810_004766F0;
void __cdecl RZFree373_004766F0(void *p);
class cSC4HistoryWarehouse_004766F0 : public cSC4HistoryWarehouse_00a8ccb4_VT_004766F0
{
public:
  char Init();

  int unknown_0x04;
  char unknown_0x08[0x10];
  char unknown_0x18;
  char unknown_0x19[0x7];
  int unknown_0x20;
};

#pragma code_seg(".text$004766F0")
char cSC4HistoryWarehouse_004766F0::Init()
{
    Sv373c_004766F0 *s = DAT_00b43ccc_004766F0;
    s->Reg(this ? &unknown_0x04 : 0, 0x89efa536);
    s->Reg(this ? &unknown_0x04 : 0, 0x89efa537);
    Sv373d_004766F0 *u = DAT_00b43d5c_004766F0;
    char flag;
    Rs373b_004766F0 r;
    r.s.p = 0; r.s.a = 0; r.s.b = 0;
    // range ctor [name, name + strlen(name)): the end pointer is 0x00A8A6B8, inside the literal
    const char *name = "cSC4HistoryWarehouse";
    r.s.Ctor(name, name + 20, &flag);
    r.vt = &VT_00a80810_004766F0;
    r.x = 0;
    u->Set(this ? &unknown_0x04 : 0, 4, &r, 3);
    u->Set(this ? &unknown_0x04 : 0, 7, &r, 3);
    unknown_0x20 = 0;
    unknown_0x18 = 1;
    r.vt = &VT_00a80810_004766F0;
    if (r.s.p) RZFree373_004766F0(r.s.p);
    return 1;
}
#pragma code_seg()
