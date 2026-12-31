struct Row45F_0045F250 { double *d; int a, b; };
struct G1729_45F250_0045F250 {
    char unknown_0x00[0x1c];
    int shift;
    char unknown_0x20[0x18];
    Row45F_0045F250 *rows;
    double Get(int x, int y);
};
#pragma code_seg(".text$0045F250")
double G1729_45F250_0045F250::Get(int x, int y)
{
    return rows[x >> shift].d[y >> shift];
}
#pragma code_seg()
