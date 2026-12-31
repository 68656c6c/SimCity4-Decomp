typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
uint  FUN_0081e6d0(char *param_1);
void __fastcall FUN_0081e7b0(int self, int _edx, unsigned int param_2);
void __fastcall FUN_0081f6f0(unsigned int *param_1);
unsigned int __fastcall FUN_0081f750(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();
uint LPCSTR;
uint HINSTANCE;
uint HMENU;
uint u_int;

/* mac: std::_Rb_tree<cRZString,std::pair<cRZString_const,cRZNameLookup::CacheEntry>,std::_Select1st<std::pair<cRZString_const,cRZNameLookup::CacheEntry>>,std::less<cRZString>,std::allocator<std::pair<cRZString_const,cRZNameLookup::CacheEntry>>>::insert_unique (mac 007aa5f6, calls) */



/* mac: cRZNameLookup::AddNameToCache (mac 0045b45c, fp) */



/* mac: cRZNameLookup::WakeWorkerThread (mac 0045b11c, fp) */






/* mac: cRZINetSocketAddress::ConvertAddressToNumber (mac 0045b9fe, fp) */



/* mac: cRZINetSocketAddress::IsAddressNumeric (mac 0045b9c2, fp) */






/* mac: cRZINetSocketAddress::SetNetworkAddress (mac 0045ba3c, calls) */
#pragma code_seg(".text$0081E7B0")
void __fastcall FUN_0081e7b0(int self, int _edx, unsigned int param_2)
{
  unsigned int uVar1;
  
  uVar1 = ((uint (*)())FUN_0081e6d0)(param_2);
  *(unsigned int *)(self + 4) = uVar1;
  return;
}



/* mac: cRZNetCommandGenerator::QueryInterface (mac 0045a578, const) */



/* mac: __ZThn4_N22cRZNetCommandGenerator14QueryInterfaceEmPPv (mac 007a9fa6, fp) */






/* mac: cRZNetCommandGenerator::PostIdleMessageToSelf (mac 0045a626, calls) */



/* mac: cRZNetCommandGenerator::cRZNetCommandGenerator (mac 0045a904, fp) */






/* mac: cRZNetCommandGenerator::Init (mac 0045a6c2, fp) */



/* mac: cRZNetCommandGenerator::ExecuteCommand (mac 0045a7ba, calls) */



/* mac: cRZNetCommandGenerator::DecodeHTTPCommandLine (mac 0045ab7c, fp) */



/* mac: cRZNetCommandGenerator::ReadLine (mac 0045a9e8, calls) */



/* mac: cRZNetCommandGenerator::ReadCommandInput (mac 0045ac34, string) */



/* mac: cRZNetCommandGenerator::WriteCommandOutput (mac 0045ae0e, string) */



/* mac: cRZNetCommandGenerator::CheckForCommands (mac 0045af66, fp) */





















#pragma code_seg(".text$0081F750")
unsigned int __fastcall FUN_0081f750(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_0081f6f0)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cRZNetSocket::cRZNetSocket (mac 00533828, fp) */


