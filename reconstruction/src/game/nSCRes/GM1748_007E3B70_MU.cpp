extern void *G_b0dd4c, *G_b0dd50_007E3B70;
struct Q2_007E3B70 { void f(); void add(void *key, void *obj); };
struct T1_7E3B70_007E3B70 { unsigned vt; static void *operator new(unsigned n) { return ::operator new(n); } T1_7E3B70_007E3B70() { vt = 0xabbee8; } };
struct T2_7E3B70_007E3B70 { unsigned vt; static void *operator new(unsigned n) { return ::operator new(n); } T2_7E3B70_007E3B70() { vt = 0xabbed8; } };
#pragma code_seg(".text$007E3B70")
void Q2_007E3B70::f() {
    add(G_b0dd4c, new T1_7E3B70_007E3B70);
    add(G_b0dd50_007E3B70, new T2_7E3B70_007E3B70);
}
#pragma code_seg()
