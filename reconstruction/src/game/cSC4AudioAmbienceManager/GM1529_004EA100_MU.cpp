inline void* operator new(unsigned int, void* p) { return p; }
void *RZSTLAlloc(unsigned size);
struct S4EA_004EA100 { int a, b, c; S4EA_004EA100(const S4EA_004EA100& o); };
struct V4EA_004EA100 { int a, b, c, d; S4EA_004EA100 s; char e, f; };
struct N4EA_004EA100 { N4EA_004EA100* next; N4EA_004EA100* prev; V4EA_004EA100 v; };
struct L4EA_004EA100 { N4EA_004EA100* Create(const V4EA_004EA100& x); };
#pragma code_seg(".text$004EA100")
N4EA_004EA100* L4EA_004EA100::Create(const V4EA_004EA100& x)
{
    N4EA_004EA100* n = (N4EA_004EA100*)RZSTLAlloc(sizeof(N4EA_004EA100));
    new (&n->v) V4EA_004EA100(x);
    return n;
}
#pragma code_seg()



