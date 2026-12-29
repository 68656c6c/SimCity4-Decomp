//@@block 00748C90
#include <map>
#include <hash_set>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Rect74_00748C90 { int x0, z0, x1, z1; };
extern Rect74_00748C90 g74_rect_00748C90;
extern int g74_b0d67c_00748C90;
struct Vert74_00748C90 { char pad_u1[0x22]; unsigned short flags; };
struct cSTETerrain_00748C90 {
  V16 V16 V16 V1 V1 virtual void LockVertex_00748C90(int, int); V16 V1 virtual void RedisplayTerrain(bool, bool, Rect74_00748C90 *, bool);
  char pad_u2[0x24]; int maxX; int maxZ; char pad_0x30[8]; unsigned width; char pad_0x3c[0x30]; Vert74_00748C90 *verts;
  void SmoothenMarkedRegion_00748C90(Rect74_00748C90 *, int, bool);
  void UpdateRegion_00748C90(Rect74_00748C90 *, bool);
  void LockEdgeVerticesAndSmoothen(std::map<int, int> &locked, std::hash_set<unsigned long> &region);
};
__forceinline void RbIncr74_00748C90(std::map<int, int>::iterator &it)
{
  _STL::_Rb_tree_node_base *n = it._M_node;
  if (n->_M_right != 0) {
    n = n->_M_right;
    while (n->_M_left != 0)
      n = n->_M_left;
  } else {
    _STL::_Rb_tree_node_base *y = n->_M_parent;
    while (n == y->_M_right) {
      n = y;
      y = y->_M_parent;
    }
    if (n->_M_right != y)
      n = y;
  }
  it._M_node = n;
}
#pragma code_seg(".text$00748C90")
void cSTETerrain_00748C90::LockEdgeVerticesAndSmoothen(std::map<int, int> &locked, std::hash_set<unsigned long> &region)
{
  Rect74_00748C90 r = g74_rect_00748C90;
  std::map<int, int>::iterator end = locked.end();
  for (std::map<int, int>::iterator it = locked.begin(); it != end; RbIncr74_00748C90(it))
    LockVertex_00748C90(it->first, it->second);
  for (std::hash_set<unsigned long>::iterator h = region.begin(); h != region.end(); ++h) {
    unsigned long v = *h;
    int x = v % width;
    int z = v / width;
    if (x < r.x0) r.x0 = x;
    if (x > r.x1) r.x1 = x;
    if (z < r.z0) r.z0 = z;
    if (z > r.z1) r.z1 = z;
    if (locked.find(v) == locked.end() && x != 0 && x != maxX && z != 0 && z != maxZ)
      verts[v].flags |= 1;
  }
  SmoothenMarkedRegion_00748C90(&r, g74_b0d67c_00748C90, true);
  UpdateRegion_00748C90(&r, true);
  ((void (__stdcall *)(bool, bool, Rect74_00748C90 *, bool))(*(void ***)this)[0x110 / 4])(true, true, &r, true);
}
#pragma code_seg()




// submitted: wave26-a; model claude-opus-5-5
