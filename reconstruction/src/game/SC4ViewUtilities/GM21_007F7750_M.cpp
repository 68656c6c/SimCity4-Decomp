struct G21Vu { char unknown_0x00[0x10]; int rot; void Edges(int *a, int *b); };
#pragma code_seg(".text$007F7750")
void G21Vu::Edges(int *a, int *b)
{
    *a = (rot + 1) % 4;
    *b = (*a + 1) % 4;
}
#pragma code_seg()
