struct G255N_0059BD10 { int color; G255N_0059BD10 *parent; G255N_0059BD10 *left; G255N_0059BD10 *right; int pad[5]; };
void RZSTLFree(void *block);
struct G255_0059BD10 {
	void Erase(G255N_0059BD10 *x);
};
#pragma code_seg(".text$0059BD10")
void G255_0059BD10::Erase(G255N_0059BD10 *x)
{
	while (x) {
		Erase(x->right);
		G255N_0059BD10 *y = x->left;
		if (*(void**)((char*)x + 32)) RZSTLFree(*(void**)((char*)x + 32));
		if (*(void**)((char*)x + 16)) RZSTLFree(*(void**)((char*)x + 16));
		RZSTLFree(x);
		x = y;
	}
}
#pragma code_seg()
