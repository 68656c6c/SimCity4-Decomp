#include "cGZMessage.h"
#include "cSC4View3DWin.h"

#pragma code_seg(".text$007EC740")
void cSC4View3DWin::DoZoningMenu(cIGZWin *win, cGZMessage &msg)
{
  switch (msg.data2) {
  case 0x29920899: DoZoneCatalogView(win, 0x29920899, 0x8a3f1505, 0x4a2b2466, &catalogStates[0]); return;
  case 0x30: InvokeZoningTool(0); return;
  case 0x991ee13: InvokeSecondaryMenu(0xe9949936, 0x69923479, win, 0x991ee13); return;
  case 0xa998af42: DoZoneCatalogView(win, 0xa998af42, 0x8a3f14dc, 0x4a2b2466, &catalogStates[1]); return;
  case 0xc998af00: DoZoneCatalogView(win, 0xc998af00, 0x8a3f1502, 0x4a2b2466, &catalogStates[2]); return;
  }
}
#pragma code_seg()
