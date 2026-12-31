struct Flora990 {
  char unknown_0x00[0xc]; char bC; char unknown_0x0d[0x43];
  unsigned char vals[17][16];
  char unknown_0x160[0xc]; unsigned char flags;
};
struct Node990 { int color; Node990* parent; Node990* left; Node990* right; int key; Flora990* val; };
struct Hm990 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual int f19(int, int); };
extern Node990* g_floraHdr990;
struct FloraSim990 {
  char unknown_0x00[0x18]; Hm990* m18;
  int GetElevationIndex(int, int, int);
  int GetBestFloraTypeForLocation(int x, int z, float* out);
};
__forceinline Node990* Next990(Node990* x) {
  if (x->right) { x = x->right; while (x->left) x = x->left; }
  else {
    Node990* y = x->parent;
    while (x == y->right) { x = y; y = y->parent; }
    if (x->right != y) x = y;
  }
  return x;
}
#pragma code_seg(".text$006B07B0")
int FloraSim990::GetBestFloraTypeForLocation(int x, int z, float* out) {
  int bestType = 0;
  float best = 0.0f;
  int idx = m18->f19(x, z);
  int e0 = GetElevationIndex(x, z, 0);
  int e1 = GetElevationIndex(x, z, 1);
  Node990* hdr = g_floraHdr990;
  for (Node990* n = hdr->left; n != hdr; n = Next990(n)) {
    Flora990* f = n->val;
    int key = n->key;
    if (!(f->flags & 1)) {
      int e = f->bC ? e1 : e0;
      float v = (float)(int)f->vals[e][idx] * 0.003921569f;
      if (v > best) { best = v; bestType = key; }
    }
  }
  *out = best;
  return bestType;
}
#pragma code_seg()







