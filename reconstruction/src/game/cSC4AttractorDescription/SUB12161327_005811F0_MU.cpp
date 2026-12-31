void *RZSTLAlloc(unsigned size);
extern int g_a80810_005811F0;
struct SS58_005811F0 { void* vt; char* b; char* e; char* c; int x;
    SS58_005811F0() { b = 0; e = 0; c = 0; b = (char*)RZSTLAlloc(8); e = b; c = b + 8; *b = 0; vt = &g_a80810_005811F0; x = 0; }
    ~SS58_005811F0(); };
struct St58_005811F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void Read(SS58_005811F0*); };
struct Str58_005811F0 { char* b; char* e; bool Assign(char*, char*, char*); };
#ifndef SC4_PLACEMENT_NEW
#define SC4_PLACEMENT_NEW
inline void *operator new(unsigned, void *p) { return p; }
#endif
// o is a function-local static in the original; its atexit destructor
// (0x00A7B690) is a separate function, so guard, object and destructor are named here.
extern SS58_005811F0 DAT_00b22bc4_005811F0_005811F0;
extern unsigned DAT_00b22bd8_005811F0_005811F0;
void __cdecl Dtor_00A7B690_005811F0_005811F0();
extern "C" int __cdecl atexit(void (__cdecl *)());
#pragma code_seg(".text$005811F0")
St58_005811F0* F5811F0_005811F0(St58_005811F0* s, Str58_005811F0* out)
{
    if (!(DAT_00b22bd8_005811F0_005811F0 & 1)) {
        DAT_00b22bd8_005811F0_005811F0 |= 1;
        new (&DAT_00b22bc4_005811F0_005811F0) SS58_005811F0;
        atexit(Dtor_00A7B690_005811F0_005811F0);
    }
    s->Read(&DAT_00b22bc4_005811F0_005811F0);
    if (out != (Str58_005811F0*)&DAT_00b22bc4_005811F0_005811F0.b)
    {
        char tag;
        out->Assign(DAT_00b22bc4_005811F0_005811F0.b, DAT_00b22bc4_005811F0_005811F0.e, &tag);
    }
    return s;
}
#pragma code_seg()
