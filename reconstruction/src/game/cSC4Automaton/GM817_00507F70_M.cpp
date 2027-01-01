#include "cISC43DRender.h"
#include "cSC4Automaton.h"

extern cISC43DRender *DAT_00b43dd0;
#pragma code_seg(".text$00507F70")
bool cSC4Automaton::PlaceInRenderer(bool place)
{
  bool result = false;
  uint8_t flags = occupantFlags;
  bool placed = (flags >> 1) & 1;
  if (placed != place) {
    if (DAT_00b43dd0 != 0) {
      if (placed) {
        std::vector<cIS3DModelInstanceAnimated *>::iterator it;
        for (it = models.begin(); it != models.end(); it++) {
          if (*it != 0) {
            cISC43DRender *renderer = DAT_00b43dd0;
            renderer->RemoveModel((*it)->AsModelInstance());
          }
        }
        ClearFlag(2);
        result = true;
      } else {
        if ((flags & 1) == 0)
          PlaceInOccupantManager(true);
        if ((occupantFlags & 1) != 0) {
          float currentOpacity = opacity.GetCurrent();
          bool ok = true;
          std::vector<cIS3DModelInstanceAnimated *>::iterator it;
          for (it = models.begin(); it != models.end(); it++) {
            if (!ok)
              break;
            cIS3DModelInstanceAnimated *model = *it;
            if (model != 0) {
              if (currentOpacity < 1.0f)
                model->SetOpacity(true, currentOpacity);
              else
                model->SetOpacity(false, 1.0f);
              cISC43DRender *renderer = DAT_00b43dd0;
              ok = ok && renderer->InsertModel(model->AsModelInstance());   // the program makes the result a bool once more here
            }
          }
          if (ok)
            SetFlag(2);
        }
      }
    }
  } else {
    result = true;
  }
  return result;
}
#pragma code_seg()
