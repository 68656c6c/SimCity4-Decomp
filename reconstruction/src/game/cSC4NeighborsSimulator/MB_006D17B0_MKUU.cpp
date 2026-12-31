#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Alloc { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void* Get(int n); virtual void Free(void* p); };
struct Fw_006D17B0_006D17B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Find(unsigned a, unsigned b, Alloc** out); };
struct AR_006D17B0_006D17B0 { int FUN_00411870(); };
extern Alloc* DAT_00b207e4_006D17B0_006D17B0;
Fw_006D17B0_006D17B0* FUN_008793ec_006D17B0_006D17B0();
__forceinline Alloc* GetAlloc_006D17B0_006D17B0() {
    if (DAT_00b207e4_006D17B0_006D17B0 == 0) {
        Alloc* tmp = 0;
        Fw_006D17B0_006D17B0* f = FUN_008793ec_006D17B0_006D17B0();
        if (f != 0) f->Find(0x3ae4bea3, 0x3ae4beab, &tmp);
        DAT_00b207e4_006D17B0_006D17B0 = tmp;
        ((AR_006D17B0_006D17B0*)&tmp)->FUN_00411870();
    }
    return DAT_00b207e4_006D17B0_006D17B0;
}
struct Holder_006D17B0_006D17B0;
struct Item_006D17B0_006D17B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual Holder_006D17B0_006D17B0* GetHolder(); };
struct Node_006D17B0_006D17B0 { Node_006D17B0_006D17B0* next; Node_006D17B0_006D17B0* prev; Item_006D17B0_006D17B0* data; };
struct List_006D17B0_006D17B0 { Node_006D17B0_006D17B0* head; void FUN_00413e60(); };
struct Occ_006D17B0_006D17B0;
struct Parent_006D17B0_006D17B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void Remove(Occ_006D17B0_006D17B0* o, int n); };
struct Occ_006D17B0_006D17B0 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual int GetId(); virtual void GetCell(int* x, int* z);
    virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual Parent_006D17B0_006D17B0* GetParent(); };
struct Mgr_006D17B0_006D17B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void Query(List_006D17B0_006D17B0* l, int* r);
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void Del(Item_006D17B0_006D17B0* i); };
struct M14_006D17B0_006D17B0 { V64 V16 V4 V4 V4 V1 virtual int Size(); };
struct Sim_006D17B0_006D17B0 { V16 V16 V16 virtual void Note(List_006D17B0_006D17B0* l); };
struct Msg_006D17B0_006D17B0 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void SetType(unsigned t);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void SetData1(int d);
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void SetData2(int d);
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void SetData3(int d); Msg_006D17B0_006D17B0* FUN_009134d6(); };
struct Svc_006D17B0_006D17B0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Send(Msg_006D17B0_006D17B0* m, int n); };
struct RT_006D17B0_006D17B0 { void FUN_006cfd30(Occ_006D17B0_006D17B0** o); };
extern Mgr_006D17B0_006D17B0* DAT_00b43d10_006D17B0_006D17B0;
extern Sim_006D17B0_006D17B0* DAT_00b43d0c_006D17B0_006D17B0;
extern Svc_006D17B0_006D17B0* DAT_00b43ccc_006D17B0_006D17B0;
void* FUN_009133da_006D17B0_006D17B0(int n);
char FUN_005fd390_006D17B0_006D17B0(Holder_006D17B0_006D17B0* h, unsigned id, char* out);
struct Cmd_006D17B0_006D17B0 { char p[0x14]; M14_006D17B0_006D17B0* m14; char q[4]; RT_006D17B0_006D17B0 rt; void FUN_006d17b0(Occ_006D17B0_006D17B0* occ, char flag); };
#pragma code_seg(".text$006D17B0")
void Cmd_006D17B0_006D17B0::FUN_006d17b0(Occ_006D17B0_006D17B0* occ, char flag)
{
    Parent_006D17B0_006D17B0* par = occ->GetParent();
    if (par != 0) par->Remove(occ, 0);
    Mgr_006D17B0_006D17B0* mgr = DAT_00b43d10_006D17B0_006D17B0;
    int x, z;
    occ->GetCell(&x, &z);
    int nx = x;
    int nz = z;
    if (x < 0) {
        nx = x + 1;
    } else if (nz < 0) {
        nz++;
    } else if (x >= m14->Size()) {
        nx--;
    } else {
        nz--;
    }
    List_006D17B0_006D17B0 list;
    list.head = 0;
    Node_006D17B0_006D17B0* h = (Node_006D17B0_006D17B0*)GetAlloc_006D17B0_006D17B0()->Get(0xc);
    h->next = h;
    h->prev = h;
    list.head = h;
    int rect[4];
    rect[0] = nx;
    rect[1] = nz;
    rect[2] = nx;
    rect[3] = nz;
    mgr->Query(&list, rect);
    for (Node_006D17B0_006D17B0* n = list.head->next; n != list.head; n = n->next) {
        Item_006D17B0_006D17B0* it = n->data;
        char val = 0;
        FUN_005fd390_006D17B0_006D17B0(it->GetHolder(), 0xcaa46595, &val);
        if (val != 0) mgr->Del(it);
    }
    DAT_00b43d0c_006D17B0_006D17B0->Note(&list);
    Msg_006D17B0_006D17B0* m;
    void* mem = FUN_009133da_006D17B0_006D17B0(0x2c);
    if (mem != 0) m = ((Msg_006D17B0_006D17B0*)mem)->FUN_009134d6();
    else m = 0;
    m->AddRef();
    m->SetType(0xea0d163e);
    m->SetData1(occ->GetId());
    m->SetData2(x);
    m->SetData3(z);
    DAT_00b43ccc_006D17B0_006D17B0->Send(m, 0);
    m->Release();
    if (flag != 0) {
        Occ_006D17B0_006D17B0* t = occ;
        occ->AddRef();
        rt.FUN_006cfd30(&t);
        occ->Release();
    }
    list.FUN_00413e60();
    Node_006D17B0_006D17B0* hd = list.head;
    GetAlloc_006D17B0_006D17B0()->Free(hd);
}
#pragma code_seg()


