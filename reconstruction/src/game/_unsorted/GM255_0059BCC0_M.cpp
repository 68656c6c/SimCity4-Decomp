struct G255N_0059BCC0 { int color; G255N_0059BCC0 *parent; G255N_0059BCC0 *left; G255N_0059BCC0 *right; void *p10; };
void RZSTLFree(void *block);
struct G255_0059BCC0 {
	void Erase(G255N_0059BCC0 *x);
};
#pragma code_seg(".text$0059BCC0")
void G255_0059BCC0::Erase(G255N_0059BCC0 *x)
{
	while (x) {
		Erase(x->right);
		G255N_0059BCC0 *y = x->left;
		if (x->p10) RZSTLFree(x->p10);
		RZSTLFree(x);
		x = y;
	}
}
#pragma code_seg()
