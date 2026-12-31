#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct StrArg_0050DD30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char* c_str(); };
struct CmdLine_0050DD30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual StrArg_0050DD30* Arg(int i);
    char unknown_0x04[0x38];
    CmdLine_0050DD30(char* s);
    ~CmdLine_0050DD30();
    int argc();
};
struct Cmd_0050DD30 { int group; int id; StrArg_0050DD30* text; };
struct PathView_0050DD30 {
    virtual void vfn_0x00(); virtual void AddRef();
    virtual void Release();
    char unknown_0x04[0x14];
    int mode;
    PathView_0050DD30();
    static void* operator new(unsigned n) { return ::operator new(n); }
    char Init();
    void SetFlag(int v);
    void Shutdown();
};
struct Sched_0050DD30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void Add(PathView_0050DD30* v, int a, int b); virtual void Remove(PathView_0050DD30* v); };
struct Drive_0050DD30 { V16 V16 V1 virtual void Reset(); };
struct CityA_0050DD30 { V16 V16 V16 V1 virtual Drive_0050DD30* GetDrive(); };
struct DispView_0050DD30 { void ShowAll(int a, int b); };
struct CityB_0050DD30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual DispView_0050DD30* GetView(); };
char FUN_00418a40_0050DD30(char* a, const char* b);
void FUN_00506850_0050DD30(int a, int b);
extern "C" int atoi(const char* s);
static PathView_0050DD30* DAT_00b21ba0;
extern Sched_0050DD30* DAT_00b43dd0_0050DD30;
extern CityA_0050DD30* DAT_00b43cec_0050DD30;
extern CityB_0050DD30* DAT_00b43d04_0050DD30;
extern char DAT_00b09968_0050DD30;
__forceinline char* ArgStr_0050DD30(StrArg_0050DD30* s) { return s ? (char*)s + 4 : 0; }
struct AutoMgr_0050DD30 { char DoMessage(Cmd_0050DD30* m); };
#pragma code_seg(".text$0050DD30")
char AutoMgr_0050DD30::DoMessage(Cmd_0050DD30* m)
{
    if (m->group == 0x230e27ac) {
        if (m->id == 0xe97fcbc8) {
            CmdLine_0050DD30 cl(m->text->c_str());
            CmdLine_0050DD30& rc = cl;
            if (!DAT_00b21ba0) {
                Sched_0050DD30* s = DAT_00b43dd0_0050DD30;
                PathView_0050DD30* v = new PathView_0050DD30;
                DAT_00b21ba0 = v;
                v->AddRef();
                DAT_00b21ba0->Init();
                DAT_00b21ba0->SetFlag(1);
                s->Add(DAT_00b21ba0, 5, 1000);
            }
            if (DAT_00b21ba0 && rc.argc() >= 2) {
                DAT_00b21ba0->mode = atoi(rc.Arg(1)->c_str());
                return 1;
            }
            DAT_00b21ba0->mode = -1;
            return 1;
        }
        if (m->id == 0xe97fcbc9) {
            if (DAT_00b21ba0) {
                DAT_00b43dd0_0050DD30->Remove(DAT_00b21ba0);
                DAT_00b21ba0->Shutdown();
                DAT_00b21ba0->Release();
                DAT_00b21ba0 = 0;
            }
            return 1;
        }
        if (m->id == 0xb70c96d) {
            CmdLine_0050DD30 cl(m->text->c_str());
            CmdLine_0050DD30& rc = cl;
            if (rc.argc() >= 2 && FUN_00418a40_0050DD30(ArgStr_0050DD30(rc.Arg(1)), "reset")) {
                Drive_0050DD30* d = DAT_00b43cec_0050DD30->GetDrive();
                if (d)
                    d->Reset();
            }
            else
                FUN_00506850_0050DD30(0, 0);
            return 1;
        }
        if (m->id == 0xcc478b79) {
            CmdLine_0050DD30 cl(m->text->c_str());
            CmdLine_0050DD30& rc = cl;
            if (rc.argc() >= 2) {
                StrArg_0050DD30* s = rc.Arg(1);
                char r = FUN_00418a40_0050DD30(s ? (char*)s + 4 : 0, "off");
                DAT_00b09968_0050DD30 = 0;
                if (r)
                    return 1;
            }
            DAT_00b09968_0050DD30 = 1;
            return 1;
        }
        if (m->id == 0x6bb354c7) {
            if (DAT_00b43d04_0050DD30) {
                DispView_0050DD30* v = DAT_00b43d04_0050DD30->GetView();
                if (v)
                    v->ShowAll(4, 0);
            }
            return 1;
        }
    }
    return 0;
}
#pragma code_seg()
