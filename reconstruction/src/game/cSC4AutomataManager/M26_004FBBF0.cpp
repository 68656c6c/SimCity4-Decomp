#include "cSC4AutomataManager.h"
#include "cSC4Airplane.h"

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

#pragma code_seg(".text$004FD2A0")
void cSC4Airplane::SetCallNumber(ushort newCallNumber)
{
  callNumber = newCallNumber;
}
#pragma code_seg()
