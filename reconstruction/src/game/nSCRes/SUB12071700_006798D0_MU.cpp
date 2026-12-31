#ifndef VP_
#define VP_(a,b) a##b
#endif
struct A2Str_006798D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void __cdecl Sprintf(const char* fmt, ...); virtual void Dtor(int f); char* b; char* e; char* c; int x; };
struct A2Tmp_006798D0 { void* vt; char* b; char* e; char* c; int x; void init(const char* s); };
struct A2Vec_006798D0 { A2Str_006798D0* first; A2Str_006798D0* last; A2Str_006798D0* end; void push_back(const void* s); };
struct A2Parser_006798D0 { void ParseArgs(A2Vec_006798D0* v); };
void __cdecl A2_free_006798D0(void* p);
void __cdecl A2_PErr_006798D0(void* obj, const char* msg);
__declspec(noreturn) void __stdcall A2_Throw_006798D0(void* obj, void* ti);
unsigned __cdecl A2_ParseInt_006798D0(A2Str_006798D0* s);
extern char A2_ti_b024f4_006798D0[];
extern void* A2_vt_a80810_006798D0[];
extern const char* A2_g_b0d08c_006798D0;
#pragma code_seg(".text$006798D0")
void __stdcall A2_EvalParse_006798D0(A2Vec_006798D0* args, A2Parser_006798D0* parser)
{
    A2Str_006798D0* a = args->first;
    if (3 != args->last - args->first)
    {
        char err[0x1c];
        A2_PErr_006798D0(err, "Wrong number of arguments");
        A2_Throw_006798D0(err, A2_ti_b024f4_006798D0);
    }
    {
    A2Str_006798D0* a1 = &a[1];
    unsigned n = A2_ParseInt_006798D0(&a[2]);
    A2Vec_006798D0 v;
    v.first = 0;
    v.last = 0;
    v.end = 0;
    A2Tmp_006798D0 t;
    t.init(A2_g_b0d08c_006798D0);
    v.push_back(&t);
    t.vt = A2_vt_a80810_006798D0;
    if (t.b)
    {
        A2_free_006798D0(t.b);
    }
    v.push_back(a1);
    t.init("0 0");
    v.push_back(&t);
    t.vt = A2_vt_a80810_006798D0;
    if (t.b)
    {
        A2_free_006798D0(t.b);
    }
    for (unsigned i = 0; i < n; ++i)
    {
        v.first[2].Sprintf("%d %d", i, n);
        parser->ParseArgs(&v);
    }
    A2Str_006798D0* c_166 = v.last;
    for (A2Str_006798D0* p = v.first; p != c_166; ++p)
    {
        p->Dtor(0);
    }
    if (v.first)
    {
        A2_free_006798D0(v.first);
    }
    }
}
#pragma code_seg()
