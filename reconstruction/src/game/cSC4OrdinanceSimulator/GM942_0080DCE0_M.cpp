//@@block 0080DCE0
struct G160O_0080DCE0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual unsigned GetID(); };
struct G160N_0080DCE0 { int color; G160N_0080DCE0 *parent; G160N_0080DCE0 *left; G160N_0080DCE0 *right; int key; G160O_0080DCE0 *val; };
struct G160_0080DCE0 {
	char pad_0xad[0x30];
	G160N_0080DCE0 *head;
	int GetOrdinanceIDArray(unsigned *out, unsigned *count);
};
#pragma code_seg(".text$0080DCE0")
int G160_0080DCE0::GetOrdinanceIDArray(unsigned *out, unsigned *count)
{
	int n = 0;
	unsigned i = 0;
	G160N_0080DCE0 *h = head;
	for (G160N_0080DCE0 *p = h->left; p != h; ) {
		n++;
		G160O_0080DCE0 *o = p->val;
		if (o && i < *count) {
			out[i] = o->GetID();
			i++;
		}
		G160N_0080DCE0 *y = p;
		G160N_0080DCE0 *x;
		if (y->right) {
			y = y->right;
			while (y->left) y = y->left;
		} else {
			x = p->parent;
			while (y == x->right) { y = x; x = x->parent; }
			if (y->right != x) y = x;
		}
		p = y;
	}
	*count = i;
	return n;
}
#pragma code_seg()




