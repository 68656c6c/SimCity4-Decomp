#include <windows.h>
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
#define int3() do{}while(0)
typedef int int3;
void  FUN_008201c0(SOCKET param_1);













#pragma code_seg(".text$008201C0")
void  FUN_008201c0(SOCKET param_1)
{
  int iVar1;
  
  iVar1 = closesocket(param_1);
  if (iVar1 != 0) {
    WSAGetLastError();
    return;
  }
  return;
}


