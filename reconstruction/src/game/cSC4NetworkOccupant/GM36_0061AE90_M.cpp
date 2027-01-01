struct G36E { int a; unsigned b; };
struct G36Z { char unknown_0x00[0x108]; unsigned char n; char unknown_0x109[7]; unsigned init; G36E *arr; unsigned GetGroupedEdges(); unsigned GetActiveEdges(); };
#pragma code_seg(".text$0061AF40")
unsigned G36Z::GetGroupedEdges()
{
    unsigned r = init;
    for (unsigned char i = 0; i < n; i++) r |= arr[i].b;
    return ((r & 0x4040404) * 0x1020408) >> 26;
}
#pragma code_seg(".text$0061AE90")
unsigned G36Z::GetActiveEdges()
{
    unsigned r = init;
    for (unsigned char i = 0; i < n; i++) r |= arr[i].b;
    return ((((r & 0x7070707) + 0x7070707) & 0x8080808) * 0x1020408) >> 27;
}
#pragma code_seg()
