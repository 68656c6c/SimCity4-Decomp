#include <vector>
#include "cISC43DRender.h"
#include "cISC4OccupantManager.h"
#include "cSC4Automaton.h"

extern cISC4OccupantManager *g_sys7E_00507E60;   // 0xB43D0C
extern cISC43DRender *g_mgr7E_00507E60;   // 0xB43DD0

#pragma code_seg(".text$00507E60")
bool cSC4Automaton::PlaceInOccupantManager(bool place)
{
	bool result = false;
	bool placed = occupantFlags & 1;
	if (placed != place) {
		if (g_sys7E_00507E60) {
			if (placed) {
				if (occupantFlags & 2) {
					if (g_mgr7E_00507E60) {
						for (std::vector<cIS3DModelInstanceAnimated *>::iterator it = models.begin(); it != models.end(); ++it) {
							if (*it) {
								cISC43DRender *renderer = g_mgr7E_00507E60;
								renderer->RemoveModel((*it)->AsModelInstance());
							}
						}
					}
					ClearFlag(2);
				}
				g_sys7E_00507E60->RemoveOccupant(this, 0, 0);
				ClearFlag(1);
				result = true;
			} else {
				cIS3DModelInstanceAnimated *model;
				cIS3DModelInstance *instance;
				if (!models.empty() && (model = models.front()) != 0 && (instance = model) != 0)
					instance->GetWorldBounds(reinterpret_cast<cS3DBoundingBox &>(bounds));
				if (g_sys7E_00507E60->InsertOccupant(this, 0)) {
					SetFlag(1);
					result = true;
				}
			}
		}
	} else
		result = true;
	return result;
}
#pragma code_seg()
