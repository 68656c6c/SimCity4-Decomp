#include <vector>
struct cSC4TileNeighborhoodCompact_00659240 { unsigned v; bool HasConnectionOnEdge(int); };
struct Occ65_00659240 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual int GetType(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual bool GetFlag(); };
struct Cell65_00659240 { int x, z; int p8; Occ65_00659240 *occ; int p10[2]; cSC4TileNeighborhoodCompact_00659240 edges[40]; int pb8_pad[6]; };
struct Visit65_00659240 { int type; bool flag; int key; };
extern int g65_dx_00659240[4];
extern int g65_dz_00659240[4];
__forceinline bool IsDiag65_00659240(unsigned e)
{
  return e == 0x20002 || e == 0x2000200 || e == 0x301 || e == 0x30100 || e == 0x3010000 || e == 0x1000003;
}
struct cSC4UndergroundNetworkTool_00659240 {
  char pad_u1[0x98]; std::vector<Visit65_00659240> visited; char pad_0xa4[0x35c - 0xa4]; int net;
  Cell65_00659240 *GetCellInfo_00659240(int);
  void PropagateFromCell(Cell65_00659240 *cell, int depth);
};
#pragma code_seg(".text$00659240")
void cSC4UndergroundNetworkTool_00659240::PropagateFromCell(Cell65_00659240 *cell, int depth)
{
  bool diag = IsDiag65_00659240(cell->edges[net].v);
  for (int dir = 0; dir < 4; dir++) {
    if (!cell->edges[net].HasConnectionOnEdge(dir))
      continue;
    int key = ((cell->z + g65_dz_00659240[dir]) << 16) + g65_dx_00659240[dir] + cell->x;
    bool found = false;
    std::vector<Visit65_00659240>::iterator end = visited.end();
    std::vector<Visit65_00659240>::iterator it = visited.begin();
    while (!found && it != end) {
      found = key == it->key;
      ++it;
    }
    if (found)
      continue;
    Cell65_00659240 *c = GetCellInfo_00659240(key);
    if (c == 0)
      continue;
    Occ65_00659240 *o = c->occ;
    if (o == 0)
      continue;
    Visit65_00659240 v;
    v.type = o->GetType();
    v.flag = o->GetFlag();
    *(int *)((char *)c + 0xb8) = visited.size();
    v.key = key;
    visited.push_back(v);
    if (depth > 3 && diag && IsDiag65_00659240(c->edges[net].v))
      continue;
    PropagateFromCell(c, depth + 1);
  }
}
#pragma code_seg()


