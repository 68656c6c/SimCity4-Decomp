//@@block 005D8900
struct N5D8900 { int c; N5D8900 *parent, *left, *right; };
extern char PTR_00aa2ad4, PTR_00aa2aa0, PTR_00aa2a88, PTR_00aa2a78;
void __cdecl RZFree_0090CF63(void *p);
struct M5D8900 { N5D8900 *head; int count; void Free_005d82e0(N5D8900 *n); };
struct B4_5D8900 { void *vt; void D_0091dd53(); };
struct B38_5D8900 { void D_005650a0(); };
struct O5D8900 { void *v0; B4_5D8900 b4; void *v8; char pad_0xad[0x14]; void *v20; char pad_0xad2[8]; M5D8900 m; char pad_0xad3[4]; B38_5D8900 b38; void F(); };
#pragma code_seg(".text$005D8900")
void O5D8900::F()
{
	v0 = &PTR_00aa2ad4;
	b4.vt = &PTR_00aa2aa0;
	v8 = &PTR_00aa2a88;
	v20 = &PTR_00aa2a78;
	b38.D_005650a0();
	M5D8900 *mp = &m;
	if (mp->count != 0) {
		mp->Free_005d82e0(mp->head->parent);
		mp->head->left = mp->head;
		mp->head->parent = 0;
		mp->head->right = mp->head;
		mp->count = 0;
	}
	if (mp->head != 0)
		RZFree_0090CF63(mp->head);
	b4.D_0091dd53();
}
#pragma code_seg()





