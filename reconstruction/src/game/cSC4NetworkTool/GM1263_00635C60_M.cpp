//@@block 00635C60






























































































#pragma code_seg(".text$00635C60")
void __cdecl Free_00635C60(void *p);
struct M_00635C60 {
  int a; void *p;
  void Clear();
  ~M_00635C60() { Clear(); if (p) Free_00635C60(p); }
};
struct Val_00635C60 { int k0, k1; M_00635C60 m; };
struct Node_00635C60 { int color; Node_00635C60 *parent, *left, *right; Val_00635C60 v; };
struct Tree_00635C60 { void Erase(Node_00635C60 *x); };
void Tree_00635C60::Erase(Node_00635C60 *x)
{
  while (x != 0) {
    Erase(x->right);
    Node_00635C60 *y = x->left;
    x->v.~Val_00635C60();
    Free_00635C60(x);
    x = y;
  }
}































