#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern "C" void* __cdecl Alloc66(unsigned n);
extern "C" void __cdecl Free66(void* p);
extern char vt_00a80810;
struct Str66 {
    void* vt; char* b; char* e; char* c; int x;
    __forceinline Str66() { b = 0; e = 0; c = 0; char* p = (char*)Alloc66(8); c = p + 8; b = p; e = p; *p = 0; vt = &vt_00a80810; x = 0; }
    __forceinline ~Str66() { vt = &vt_00a80810; if (b) Free66(b); }
    void Sprintf(const char* fmt, ...);
};
struct IStr66 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void Append(Str66* s);
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54();
    virtual void Erase(int pos, int n); };
struct View66 { V4 virtual unsigned Count(); V64 V16 V16 V4 V4 V1 V1 virtual float* GetData(); };
struct Prop66 { bool GetPropertyValueString(unsigned id, View66* v, IStr66* s); };
#pragma code_seg(".text$0066BF90")
bool Prop66::GetPropertyValueString(unsigned id, View66* v, IStr66* s)
{
    s->Erase(0, -1);
    float* d = v->GetData();
    Str66 t;
    int n = (int)(v->Count() >> 1);
    for (int i = 0; i < n; i++) {
        t.Sprintf("(%.2f,%.2f) ", (double)d[i * 2], (double)d[i * 2 + 1]);
        s->Append(&t);
    }
    return true;
}
#pragma code_seg()







