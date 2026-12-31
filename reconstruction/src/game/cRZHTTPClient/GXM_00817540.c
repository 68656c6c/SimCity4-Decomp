typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_00816db0(unsigned int *param_1);
unsigned int __fastcall FUN_00817540(unsigned int self, int _edx, byte param_2);
int  FUN_00817e70(char *param_1);
unsigned int  FUN_00818680(int param_1, unsigned int *param_2, int *param_3, int *param_4, uint *param_5, int *param_6, long *param_7, long *param_8, long *param_9);
unsigned int  FUN_00818bd0(unsigned int param_1);
uint FUN_005e5620();
uint FUN_00817d80();
extern unsigned char PTR_FUN_00abf874;

















































#pragma code_seg(".text$00817540")
unsigned int __fastcall FUN_00817540(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_00816db0)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}









/* mac: cRZHTTPClient::CloseSocket (mac 00440414, calls) */



/* mac: cRZHTTPClient::StringToMethod (mac 004408bc, calls) */






/* mac: cRZHTTPClient::WeekdayStringToInteger (mac 004407f0, calls) */



/* mac: _strcasecmp (mac 00c73c3d, calls) */
#pragma code_seg(".text$00817E70")
int  FUN_00817e70(char *param_1)
{
  int iVar1;
  uint uVar2;
  unsigned char **_Str2;
  
  uVar2 = 0;
  _Str2 = &PTR_FUN_00abf874;
  do {
    iVar1 = __stricmp(param_1,(char *)_Str2);
    if (iVar1 == 0) {
      return uVar2 + 1;
    }
    uVar2 = uVar2 + 1;
    _Str2 = _Str2 + 1;
  } while (uVar2 < 0xc);
  return 0;
}



/* mac: HTTPMessage::GetMessageStatusCode (mac 00440ca4, fp) */



/* mac: cRZHTTPClient::DoJobUpdate (mac 00440c04, fp) */












/* mac: cRZHTTPClient::GetDateTypeFromString (mac 004408da, string) */



/* mac: cRZHTTPClient::ParseDateTimeString (mac 0044418a, string) */



/* mac: cRZHTTPClient::TimeStringToSeconds (mac 00444762, fp) */
#pragma code_seg(".text$00818BD0")
unsigned int  FUN_00818bd0(unsigned int param_1)
{
  char cVar1;
  unsigned int uVar2;
  unsigned int local_20;
  unsigned int local_1c;
  unsigned int local_18;
  unsigned int local_14;
  unsigned int local_10;
  unsigned int local_c;
  unsigned int local_8;
  unsigned int local_4;
  
  cVar1 = ((uint (*)())FUN_00818680)(param_1,&local_4,&local_8,&local_c,&local_10,&local_14,&local_18,&local_1c,
                       &local_20);
  if (cVar1 != '\0') {
    uVar2 = FUN_00817d80(local_4,local_8,local_c,local_10,local_14,local_18,local_1c,local_20);
    return uVar2;
  }
  return 0;
}






/* mac: CharStringSprintf (mac 004403c0, fp) */






/* mac: GetNewTempFilePath (mac 00441146, calls) */



/* mac: HTTPMessage::GetMessageHeaderEntryCopy (mac 00441954, fp) */



/* mac: HTTPMessage::GetMessageHeaderEntryCopy (mac 00441a0c, calls) */


