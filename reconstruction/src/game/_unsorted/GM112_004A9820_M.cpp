struct G112_Map_004A9820 { int *Find_00497a00(int *k); };
struct G112_004A9820 {
    char unknown_0x00[0x48];
    G112_Map_004A9820 m48;
    char unknown_0x49[0x54 - 0x48 - 1];
    G112_Map_004A9820 m54;
    int GetAllowableExtrapolation(int k);
};
#pragma code_seg(".text$004A9820")
int G112_004A9820::GetAllowableExtrapolation(int k)
{
    int *a = m54.Find_00497a00(&k);
    int d = *a - *m48.Find_00497a00(&k);
    return d > 0 ? d : 0;
}
#pragma code_seg()
