typedef unsigned char byte;
typedef unsigned int undefined4;
int FUN_00813e10(...);
undefined4 __fastcall FUN_00816210(undefined4 arg1, int _edx, byte arg2);
char *  FUN_008177b0(undefined4 arg1);
void __fastcall FUN_008181e0(int *arg1);
int FUN_005e5620(...);
int FUN_0090cf63(...);

#pragma code_seg(".text$00816210")
undefined4 __fastcall FUN_00816210(undefined4 arg1, int _edx, byte arg2)
{
  FUN_00813e10();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}

#pragma code_seg(".text$008177B0")
char *  FUN_008177b0(undefined4 arg1)
{
  switch(arg1) {
  case 1:
    return "Cache-Control";
  case 2:
    return "Connection";
  case 3:
    return "Date";
  case 4:
    return "Pragma";
  case 5:
    return "Transfer-Encoding";
  case 6:
    return "Upgrade";
  case 7:
    return "Via";
  case 8:
    return "Accept";
  case 9:
    return "Accept-Charset";
  case 10:
    return "Accept-Encoding";
  case 0xb:
    return "Accept-Language";
  case 0xc:
    return "Authorization";
  case 0xd:
    return "From";
  case 0xe:
    return "Host";
  case 0xf:
    return "If-Modified-Since";
  case 0x10:
    return "If-Match";
  case 0x11:
    return "If-None-Match";
  case 0x12:
    return "If-Range";
  case 0x13:
    return "If-Unmodified-Since";
  case 0x14:
    return "Max-Forwards";
  case 0x15:
    return "Proxy-Authorization";
  case 0x16:
    return "Range";
  case 0x17:
    return "Referer";
  case 0x18:
    return "User-Agent";
  case 0x19:
    return "Age";
  case 0x1a:
    return "Location";
  case 0x1b:
    return "Proxy-Authenticate";
  case 0x1c:
    return "Public";
  case 0x1d:
    return "Retry-After";
  case 0x1e:
    return "Server";
  case 0x1f:
    return "Vary";
  case 0x20:
    return "Warning";
  case 0x21:
    return "WWW-Authenticate";
  case 0x22:
    return "Allow";
  case 0x23:
    return "Content-Base";
  case 0x24:
    return "Content-Encoding";
  case 0x25:
    return "Content-Language";
  case 0x26:
    return "Content-Length";
  case 0x27:
    return "Content-Location";
  case 0x28:
    return "Content-MD5";
  case 0x29:
    return "Content-Range";
  case 0x2a:
    return "Content-Type";
  case 0x2b:
    return "ETag";
  case 0x2c:
    return "Expires";
  case 0x2d:
    return "Last-Modified";
  case 0x2e:
    return "Alternates";
  case 0x2f:
    return "Content-Version";
  case 0x30:
    return "Derived-From";
  case 0x31:
    return "Link";
  case 0x32:
    return "URI";
  case 0x33:
    return "Keep-Alive";
  case 0x34:
    return "Set-Cookie";
  case 0x35:
    return "Set-Cookie2";
  case 0x36:
    return "Cookie";
  default:
    return (char *)0x0;
  }
}

#pragma code_seg(".text$008181E0")
void __fastcall FUN_008181e0(int *arg1)
{
  if (arg1[3] != 0) {
    FUN_0090cf63(arg1[3]);
  }
  if (*arg1 != 0) {
    FUN_0090cf63(*arg1);
  }
  return;
}
#pragma code_seg()
