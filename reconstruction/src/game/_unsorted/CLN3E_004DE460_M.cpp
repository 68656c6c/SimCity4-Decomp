struct G119_R_00456A60_004DE460 { virtual void v0_004DE460(); virtual void v1_004DE460(); virtual void Release_004DE460(); };
struct G119_S_00456A60_004DE460 {
    G119_R_00456A60_004DE460 *p_004DE460;
    void F_004DE460();
};
#pragma code_seg(".text$004DE460")
void G119_S_00456A60_004DE460::F_004DE460()
{
    if (p_004DE460) {
        try { p_004DE460->Release_004DE460(); } catch (...) {}
    }
}
#pragma code_seg()
