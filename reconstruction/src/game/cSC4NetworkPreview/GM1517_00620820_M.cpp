typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;

/* mac: cSC4NetworkPreview::SetVertexPositions (mac 004cae48, fp) */

#include <map>
struct CellPos_0820 { int x; int z; };
struct Verts_0820 { int d[26]; };
struct Preview_0820 {
    int pad[4];
    std::multimap<unsigned long, Verts_0820> sel;
    Verts_0820 SetVertexPositions(const CellPos_0820 &p, int a, int b, int c, int d, int e, int f);
    void AddUntexturedSelection(const CellPos_0820 &p, int a, int b, int e, int f);
};
#pragma code_seg(".text$00620820")
void Preview_0820::AddUntexturedSelection(const CellPos_0820 &p, int a, int b, int e, int f)
{
    Verts_0820 v = SetVertexPositions(p, a, b, 0, 0, e, f);
    sel.insert(std::pair<const unsigned long, Verts_0820>(p.z * 0x10000 + p.x, v));
}
#pragma code_seg()




