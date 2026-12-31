typedef unsigned int uint;
extern char DAT_00b21a39_004F3410;
extern char DAT_00b21a38_004F3410;
extern void* PTR_FUN_00a80810_004F3410;
extern char* DAT_00b43cd8_004F3410;
void StaticInitE_004F3410();
void __cdecl ReadPlE_004F3410(int);
void __cdecl RzDeleteE_004F3410(void*);
void* __cdecl RzNewE_004F3410(uint);
struct StrE_004F3410 { char* b; char* e; char* c; void Init(char*, int, int, int*); };
struct RzE_004F3410 { void* vp; StrE_004F3410 s; int rc; };
struct SlE_004F3410 { void* vp; StrE_004F3410 s; char pad[16];char* Init(uint, int, int); };
struct NodeE_004F3410;
struct ItE_004F3410 { NodeE_004F3410* p; __forceinline ItE_004F3410(NodeE_004F3410* n) : p(n) {} __forceinline ItE_004F3410(const ItE_004F3410& o) : p(o.p) {} };
struct LstE_004F3410 { NodeE_004F3410* head; int n; void Clear(); ItE_004F3410 Insert(ItE_004F3410 pos, RzE_004F3410 const& v); };
struct EntE_004F3410 { int a; int id; int c, d; };
struct PlE_004F3410 { char p0[8]; EntE_004F3410* b; EntE_004F3410* e; char p10[8]; LstE_004F3410 l; char p20[0x30 - 0x20]; };
extern PlE_004F3410 DAT_00b21a88_004F3410[];
struct MsgE_004F3410 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void SetType(uint);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void SetB(int);
        virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
        virtual void vfn_0x40();
        virtual void SetList(LstE_004F3410*);
        virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
        virtual void SetC(int);
    MsgE_004F3410* Ctor(); };
struct SinkE_004F3410 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Send(MsgE_004F3410*, int); };
extern SinkE_004F3410* DAT_00b43ccc_004F3410;
#pragma code_seg(".text$004F3410")
void FUN_004f3410_004F3410(int a)
{
    int i = 0;
    if (!DAT_00b21a39_004F3410)
    {
        DAT_00b21a39_004F3410 = 1;
        DAT_00b21a38_004F3410 = 0;
        StaticInitE_004F3410();
        ReadPlE_004F3410(0);
        ReadPlE_004F3410(1);
    }
    PlE_004F3410* p = 0;
    if (a >= 0 && a < 2)
    {
        p = &DAT_00b21a88_004F3410[a];
    }
    char* arr = 0;
    char* g = DAT_00b43cd8_004F3410;
    switch (a)
    {
        case 1:
        arr = g + 0x2c;
        break;
        case 0:
        arr = g + 0x4a;
        break;
    }
    char cur = g[0x68];
    if (p)
    {
        if (arr)
        {
            int n = p->e - p->b;
            LstE_004F3410* l = &p->l;
            l->Clear();
            for (i = 0; i < n; i++)
            {
                if (cur != *(char*)((int)arr + i))
                {
                    SlE_004F3410 sl;
                    long a_27 = p->b[i].id;
                    char* r = sl.Init(0x8a635d24, a_27, 1);
                    RzE_004F3410 t;
                    t.s.Init(r ? r + 4 : 0, 0, -1, &a);
                    t.vp = &PTR_FUN_00a80810_004F3410;
                    sl.vp = &PTR_FUN_00a80810_004F3410;
                    t.rc = 0;
                    if (sl.s.b)
                    {
                        RzDeleteE_004F3410(sl.s.b);
                    }
                    l->Insert(ItE_004F3410(l->head), t);
                    t.vp = &PTR_FUN_00a80810_004F3410;
                    if (t.s.b)
                    {
                        RzDeleteE_004F3410(t.s.b);
                    }
                }
            }
            MsgE_004F3410* m;
            void* mem = RzNewE_004F3410(0x2c);
            m = mem ? ((MsgE_004F3410*)mem)->Ctor() : 0;
            m->AddRef();
            m->SetType(0xa611b34);
            switch (a)
            {
                case 1:
                m->SetB(0);
                break;
                case 0:
                m->SetB(1);
                break;
            }
            m->SetList(l);
            m->SetC((unsigned char)cur);
            DAT_00b43ccc_004F3410->Send(m, 0);
            m->Release();
        }
    }
}
#pragma code_seg()
