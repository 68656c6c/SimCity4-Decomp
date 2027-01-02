#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$00648040")
unsigned int  FUN_00648040()
{
  return 0xea0a5acf;
}

#pragma code_seg(".text$00648460")
unsigned int __fastcall FUN_00648460(int arg1)
{
  return *(unsigned int *)(arg1 + 0x264);
}

#pragma code_seg(".text$006484C0")
unsigned int  GetModelInstanceOffset_006484C0()
{
  return 0x6000000;
}

#pragma code_seg(".text$00648F40")
unsigned int  FUN_00648f40()
{
  return 0x49c05b9f;
}

#pragma code_seg(".text$00649210")
void cSC4PowerPoleOccupant::GetCell(int32_t &x, int32_t &z) const
{
  x = cellX;
  z = cellZ;
}

#pragma code_seg(".text$00649230")
bool cSC4PowerPoleOccupant::GetDistressed()
{
  return distressed != 0;
}

#pragma code_seg(".text$00649240")
bool cSC4PowerPoleOccupant::IsPreview()
{
  return preview;
}

#pragma code_seg(".text$00649260")
uint32_t cSC4PowerLineOccupant::GetGZCLSID()
{
  return 0xc9c05c5d;
}

#pragma code_seg(".text$00649330")
void cSC4PowerLineOccupant::GetCell(uint32_t &x, uint32_t &z)
{
  x = cellX;
  z = cellZ;
}

#pragma code_seg(".text$00649390")
bool cSC4PowerLineOccupant::IsPreview()
{
  return preview;
}

#pragma code_seg(".text$006499B0")
cISC4PowerPoleOccupant *cSC4PowerPoleOccupant::GetConnectionOccupant(int32_t index)
{
  return connections[index].pole;
}

#pragma code_seg(".text$00649D80")
int32_t cSC4PowerPoleOccupant::GetNumberOfConnections()
{
  return connections.size();
}

#pragma code_seg(".text$00649DA0")
void cSC4PowerPoleOccupant::GetPosition(cS3DVector3 *target)
{
  *target = position;
}

#pragma code_seg(".text$00649E80")
void cSC4PowerPoleOccupant::GetTransform(cS3DTransform &target)
{
  target = transform;
}

#pragma code_seg(".text$00649F10")
void cSC4PowerPoleOccupant::SetTransform(const cS3DTransform &newTransform)
{
  transform = newTransform;
}
#pragma code_seg()
