#include "cSC4AutomataManager.h"

typedef unsigned short ushort;

#pragma code_seg(".text$004FBBF0")
void cSC4AutomataManager::Pause()
{
  isPaused = true;
}


#pragma code_seg(".text$004FBC00")
void cSC4AutomataManager::Resume()
{
  isPaused = false;
}


class cSC4Airplane_004FD2A0
{
public:
  void SetCallNumber(ushort newCallNumber);

  char unknown_0x000[0x330];
  ushort callNumber;
};

#pragma code_seg(".text$004FD2A0")
void cSC4Airplane_004FD2A0::SetCallNumber(ushort newCallNumber)
{
  callNumber = newCallNumber;
}
#pragma code_seg()
