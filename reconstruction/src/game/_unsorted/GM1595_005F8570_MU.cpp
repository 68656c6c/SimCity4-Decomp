//@@block 005F8570
typedef unsigned int undefined4;
 typedef unsigned short wchar_t;
#define true 1
#define false 0
struct IR_005F8570 { virtual int s0_005F8570(); virtual int s1(); virtual void Rel(); };
struct B5E_005F8570 { void M_005e8c40(); };
extern undefined4 PTR_FUN_00a80810_005F8570[];
void FUN_0090cf63_005F8570(int);
struct AR5_005F8570 { IR_005F8570 *p; ~AR5_005F8570() { if (p != 0) p->Rel(); } };
struct Bf5_005F8570 { int f70; ~Bf5_005F8570() { if (f70 != 0) FUN_0090cf63_005F8570(f70); } };
struct S5_005F8570 { int vt; Bf5_005F8570 b; ~S5_005F8570() { vt = (int)PTR_FUN_00a80810_005F8570; } };
struct X4_005F8570 { int a; };
struct Y8_005F8570 { int a, b; };
struct Mid5_005F8570 : Y8_005F8570, B5E_005F8570 { };
struct Bs5_005F8570 : X4_005F8570, Mid5_005F8570 { char pad_0xc[0x6c - 12]; ~Bs5_005F8570(); };
struct D5_005F8570 : Bs5_005F8570 { S5_005F8570 s; char pad_0xad2[0x3c]; AR5_005F8570 p0, p1, p2; ~D5_005F8570(); };
inline Bs5_005F8570::~Bs5_005F8570() { static_cast<B5E_005F8570 *>(static_cast<Mid5_005F8570 *>(this))->M_005e8c40(); }
#pragma code_seg(".text$005F8570")
D5_005F8570::~D5_005F8570()
{
}
#pragma code_seg()




