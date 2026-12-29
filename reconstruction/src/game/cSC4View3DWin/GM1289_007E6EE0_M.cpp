//@@block 007E6EE0
typedef unsigned int uint;






















struct cIGZWin_gm1289i;
struct cISC4DayNight_gm1289i { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual int GetDayNightMode(); };
extern cISC4DayNight_gm1289i *g_b43dbc_gm1289i;
bool SetButtonToggleState_gm1289i(cIGZWin_gm1289i *w, uint id, bool on);
struct cSC4View3DWin_gm1289i { char pad_0xad[0x1f8]; cIGZWin_gm1289i *m1f8; void UpdateDayNightButtons(); };
#pragma code_seg(".text$007E6EE0")
void cSC4View3DWin_gm1289i::UpdateDayNightButtons()
{
  int mode = g_b43dbc_gm1289i->GetDayNightMode();
  if (m1f8) {
    uint ids[3] = { 0xca35cb74, 0xca35cb76, 0xca35cb78 };
    int modes[3] = { 0, 1, 2 };
    for (int i = 0; i < 3; i++)
      SetButtonToggleState_gm1289i(m1f8, ids[i], mode == modes[i]);
  }
}










































































































