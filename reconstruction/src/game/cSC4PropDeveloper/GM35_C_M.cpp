struct G35W { void D(int); };
struct G35Z { void D(int); char unknown_0x00[0xc]; };
void F6F2270(G35W* first, G35W* last, int a);
void F72C860(G35Z* first, G35Z* last, int a);
#pragma code_seg(".text$006F2270")
void F6F2270(G35W* first, G35W* last, int a) { for (; first != last; first = (G35W*)((char*)first + 4)) first->D(a); }
#pragma code_seg(".text$0072C860")
void F72C860(G35Z* first, G35Z* last, int a) { for (; first != last; ++first) first->D(a); }
#pragma code_seg()
