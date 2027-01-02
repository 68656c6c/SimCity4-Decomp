extern const float DAT_00a81054;
struct G128T_0074C610 { char unknown_0x00[0x50]; float maxx, maxz; bool LocationIsInBounds(float x, float z); };
#pragma code_seg(".text$0074C610")
bool G128T_0074C610::LocationIsInBounds(float x, float z)
{
    return x >= DAT_00a81054 && x <= maxx && z >= DAT_00a81054 && z <= maxz;
}
#pragma code_seg()
