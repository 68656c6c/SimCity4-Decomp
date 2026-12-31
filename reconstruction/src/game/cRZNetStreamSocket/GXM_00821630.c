typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_008215d0(unsigned int *param_1);
unsigned int * __fastcall FUN_00821630(unsigned int *param_1);
unsigned int __fastcall FUN_00821660(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();
uint FUN_008201e0();
extern unsigned char PTR_FUN_00ac1068;










/* mac: cRZNetStreamSocket::~cRZNetStreamSocket (mac 007a624a, calls) */



/* mac: cRZNetStreamSocket::cRZNetStreamSocket (mac 00534782, fp) */
#pragma code_seg(".text$00821630")
unsigned int * __fastcall FUN_00821630(unsigned int *param_1)
{
  FUN_008201e0();
  param_1[0x17] = 0;
  param_1[0xf] = 0;
  *param_1 = &PTR_FUN_00ac1068;
  param_1[0xd] = 2;
  param_1[0xe] = 1;
  return param_1;
}



#pragma code_seg(".text$00821660")
unsigned int __fastcall FUN_00821660(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_008215d0)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cRZURL::cRZURL (mac 001a742e, fp) */






/* mac: cRZURL::cRZURL (mac 001a7544, calls) */






/* mac: cRZURL::ParseScheme (mac 001a79e8, fp) */



/* mac: cRZURL::ParseUsernameAndPassword (mac 001a78be, fp) */



/* mac: cRZURL::ParseServerAndPort (mac 001a867c, fp) */



/* mac: cRZURL::ParseURLHTTP (mac 001a838c, calls) */



/* mac: cRZURL::ParseURLFTP (mac 001a816a, fp) */



/* mac: cRZURL::ConvertPathFromEndodedForm (mac 001a7e52, fp) */



/* mac: cRZURL::ConvertPathFromURLToLocalForm (mac 001a7f44, fp) */



/* mac: cRZURL::MakeURLStringFromComponents (mac 001a8c36, fp) */



/* mac: cRZURL::IsURLRelative (mac 001a8da6, fp) */



/* mac: cRZURL::IsURLRelative (mac 001a8e12, fp) */



/* mac: cRZURL::GetURLType (mac 001a8e64, fp) */












/* mac: cRZURL::GetServer (mac 001a8ffc, fp) */



/* mac: cRZURL::GetAbsolutePath (mac 001a9062, fp) */



/* mac: cRZURL::GetParameters (mac 001a90c8, calls) */



/* mac: cRZURL::GetQuery (mac 001a912e, calls) */



/* mac: cRZURL::GetFragment (mac 001a9194, calls) */



/* mac: cRZURL::ChangeURL (mac 001a91fc, fp) */


