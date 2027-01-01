// flags: vc6pp
typedef unsigned int uint;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int  SFILTER_createLPFRC(unsigned int *param_1);
void  SFILTER_ft16init(unsigned int *param_1);
uint FUN_0086f350();
uint FUN_0086f7f0();

/* mac: _MIX_stop (mac 00595568, calls) */



/* mac: _MIX_audio (mac 005959c0, fp) */



/* mac: SNDVOICEI_alloc (mac 00589f56, fp) */












/* mac: SFILTER_dsrvinit (mac 00597f80, calls) */









/* mac: SFILTER_sarvinit (mac 005979a4, fp) */












/* mac: SFILTER_dynrvinit (mac 0058e7c4, fp) */









/* mac: iSNDmulu64 (mac 00599e5c, fp) */



/* mac: SNDPLATFORM_getcurframe (mac 00598290, fp) */



/* mac: _SNDBANK_play (mac 0059a080, fp) */



/* mac: SNDI_parsetimbre (mac 005995fc, calls) */



/* mac: _SNDSTRM_requeststatus (mac 00599cdc, fp) */



/* mac: _SNDPKTPLAY_stop (mac 00596782, fp) */






/* mac: SNDPKTPLAYI_flushcallbackdata (mac 00596700, calls) */












/* mac: SNDMIXI_initfx (mac 00590b44, calls) */



/* mac: SNDMIXI_initfx2 (mac 0059104c, fp) */



/* mac: _MIX_initreverb (mac 0059131c, fp) */



/* mac: _MIX_restorereverb (mac 005912b0, fp) */



/* mac: SFILTER_createLPFRC (mac 00592b00, fp) */
#pragma code_seg(".text$0086F3A0")
unsigned int  SFILTER_createLPFRC(unsigned int *param_1)
{
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  *(unsigned char *)((int)param_1 + 0x1b) = 0;
  param_1[1] = 0;
  *param_1 = FUN_0086f350;
  param_1[7] = 0;
  return 0;
}



/* mac: _SNDMIXI_fxinit (mac 00594460, fp) */



/* mac: SFILTER_ft16init (mac 0059406c, fp) */
#pragma code_seg(".text$0086F870")
void  SFILTER_ft16init(unsigned int *param_1)
{
  *param_1 = FUN_0086f7f0;
  param_1[1] = 0;
  return;
}





