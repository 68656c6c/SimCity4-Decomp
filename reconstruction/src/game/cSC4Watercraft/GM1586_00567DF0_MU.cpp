struct GA_00567DF0 {
    virtual void zaxaa(); virtual void zaxab(); virtual void zaxac(); virtual void zaxad();
    virtual void zaxba(); virtual void zaxbb(); virtual void zaxbc(); virtual void zaxbd();
    virtual void zaxca(); virtual void zaxcb(); virtual void zaxcc(); virtual void zaxcd();
    virtual void zaxda(); virtual void zaxdb(); virtual void zaxdc(); virtual void zaxdd();
    virtual void zayaa(); virtual void zayab(); virtual void zayac(); virtual void zayad();
    virtual void zayba(); virtual void zaybb(); virtual void zaybc(); virtual void zaybd();
    virtual void zayca(); virtual void zaycb(); virtual void zaycc(); virtual void zaycd();
    virtual void zayda(); virtual void zaydb(); virtual void zaydc(); virtual void zaydd();
    virtual void zbxaa(); virtual void zbxab(); virtual void zbxac(); virtual void zbxad();
    virtual void zbxba(); virtual void zbxbb(); virtual void zbxbc(); virtual void zbxbd();
    virtual void zbxca(); virtual void zbxcb(); virtual void zbxcc(); virtual void zbxcd();
    virtual void zbxda(); virtual void zbxdb(); virtual void zbxdc(); virtual void zbxdd();
    virtual void zbyaa(); virtual void zbyab(); virtual void zbyac(); virtual void zbyad();
    virtual void zbyba(); virtual void zbybb(); virtual void zbybc(); virtual void zbybd();
    virtual void zbyca(); virtual void zbycb(); virtual void zbycc(); virtual void zbycd();
    virtual void zbyda(); virtual void zbydb(); virtual void zbydc(); virtual void zbydd();
    virtual void vfn_0x100(); virtual void vfn_0x104(); virtual void vfn_0x108(); virtual void vfn_0x10c();
    virtual void vfn_0x110(); virtual void vfn_0x114(); virtual void vfn_0x118(); virtual void vfn_0x11c();
    virtual void vfn_0x120(); virtual void vfn_0x124(); virtual void vfn_0x128(); virtual void vfn_0x12c();
    virtual void vfn_0x130(); virtual void vfn_0x134(); virtual void vfn_0x138(); virtual void vfn_0x13c();
    virtual void zea(); virtual void zeb(); virtual void zec(); virtual void zed();
    virtual void vfn_0x150(); virtual void vfn_0x154(); virtual void vfn_0x158(); virtual void vfn_0x15c();
    virtual void vfn_0x160(); virtual void vfn_0x164(); virtual void vfn_0x168(); virtual void vfn_0x16c();
    virtual void vfn_0x170(); virtual void vfn_0x174(); virtual void vfn_0x178();
    virtual void slot95(int, int, int *, int *);
    virtual void vfn_0x180(); virtual void vfn_0x184(); virtual void vfn_0x188();
    virtual char slot99(int, int);
};
struct GB_00567DF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual float slot18(int, int);
    virtual void zea(); virtual void zeb(); virtual void zec(); virtual void zed(); virtual void vkeepn0_5_0_00567DF0(); virtual void vkeepn0_5_1_00567DF0(); virtual void vkeepn0_5_2_00567DF0();         
             virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual float slot29();
};
extern GA_00567DF0 *g_b43cec_00567DF0;
extern GB_00567DF0 *g_b43cf4_00567DF0;
struct WC_00567DF0 {
    char unknown_0x00[0x2f4];
    int x;
    int pad2;
    int y;
    unsigned char OnLand();
};
#pragma code_seg(".text$00567DF0")
unsigned char WC_00567DF0::OnLand()
{
    int a, b;
    g_b43cec_00567DF0->slot95(x, y, &a, &b);
    if (g_b43cec_00567DF0->slot99(a, b))
    {
        GB_00567DF0 * c_990 = g_b43cf4_00567DF0;
        float h = g_b43cf4_00567DF0->slot18(a, b);
        return c_990->slot29() < h;
    }
    return false;
}
#pragma code_seg()


