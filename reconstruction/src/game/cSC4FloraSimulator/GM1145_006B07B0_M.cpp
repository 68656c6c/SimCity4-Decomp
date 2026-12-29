//@@block 006B07B0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Flora990 {
  char pad_0xad0[0xc]; char bC; char pad_0xadd[0x43];
  unsigned char vals[17][16];
  char pad_0xad160[0xc]; unsigned char flags;
};
struct Node990 { int color; Node990* parent; Node990* left; Node990* right; int key; Flora990* val; };
struct Hm990 { V16 V1 V1 V1 virtual int f19(int, int); };
extern Node990* g_floraHdr990;
struct FloraSim990 {
  char pad_0xad[0x18]; Hm990* m18;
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







