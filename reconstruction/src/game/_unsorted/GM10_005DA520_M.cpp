struct Pair { int a, b; };
struct G4 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void put(int a); };
G4& __cdecl op4(G4& s, const Pair& p);
#pragma code_seg(".text$005DA520")
G4& __cdecl op4(G4& s, const Pair& p) { s.put(p.a); s.put(p.b); return s; }
#pragma code_seg()
