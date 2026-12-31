// variants
#include <string>
struct __declspec(novtable) ZIS_0052DB50_0052DB50 { virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); };
class ZRS_0052DB50_0052DB50 : public ZIS_0052DB50_0052DB50, public std::string {
public:
    ZRS_0052DB50_0052DB50() : refCount(0) {}
    ZRS_0052DB50_0052DB50 &operator=(const ZRS_0052DB50_0052DB50 &src) { std::string::operator=(src); return *this; }
    virtual ~ZRS_0052DB50_0052DB50() {}
    unsigned refCount;
};
struct S_Var_0052DB50 { int d[5]; S_Var_0052DB50(ZIS_0052DB50_0052DB50* s); ~S_Var_0052DB50(); };
struct S_Thing_0052DB50 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7();
    virtual void vfn_0x20(); virtual void a9(); virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual ZRS_0052DB50_0052DB50 GetName(); };
struct S_Src_0052DB50 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7();
    virtual int G8(int);
    virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12();
    virtual void a13(); virtual void a14(); virtual void a15(); virtual void vfn_0x40();
    virtual void vfn_0x44();
    virtual S_Thing_0052DB50* G18(int); };
struct S_Out_0052DB50 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void a5(); virtual void a6();
    virtual void Set(int, const S_Var_0052DB50&); };
#pragma code_seg(".text$0052DB50")
bool sGetTargetName_0052DB50(int a1, int a2, S_Out_0052DB50* out, S_Src_0052DB50* src)
{
    S_Thing_0052DB50* t = src->G18(src->G8(a1));
    ZRS_0052DB50_0052DB50 s;
    if (t)
    {
        s = t->GetName();
    }
    out->Set(1, S_Var_0052DB50(&s));
    return true;
}
#pragma code_seg()
