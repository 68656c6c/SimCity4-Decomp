struct Tag79_0079DB60 {};
struct Str79_0079DB60 {
    char* b; char* e; char* c;
    void Assign(char* f, char* l, Tag79_0079DB60* t);
    __forceinline Str79_0079DB60& operator=(const Str79_0079DB60& s) { if (&s != this) { Tag79_0079DB60 t; Assign(s.b, s.e, &t); } return *this; }
};
struct B079_0079DB60 { int x; };
struct D79_0079DB60 : B079_0079DB60, Str79_0079DB60 {};
struct I79_0079DB60 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void Get(D79_0079DB60* d); };
struct X79_0079DB60 {
    char unknown_0x00[0xd8]; I79_0079DB60* v; D79_0079DB60 d;
    void F(D79_0079DB60& o);
};
#pragma code_seg(".text$0079DB60")
void X79_0079DB60::F(D79_0079DB60& o)
{
    if (v) v->Get(&d);
    D79_0079DB60* p = &d;
    Str79_0079DB60* s = p ? (Str79_0079DB60*)((char*)p + 4) : 0;
    *(Str79_0079DB60*)((char*)&o + 4) = *s;
}
#pragma code_seg()








