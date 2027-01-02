#include "cSC4EffectsManager.h"

inline float Interpolate_0058DC50(float first, float last, float part) { return first + (last - first) * part; }

#pragma code_seg(".text$0058DC50")
void cSC4EffectsManager::UpdateLODScale(const cSC4EffectDescription::cDescriptionRec &description, cSC4VisualEffect::cComponentRec *component)
{
	cS3DVector2 scales;
	float scale, secondScale;
	if (description.lodMin < description.lodMax - 1)
	{
		float part = (float)((lod - description.lodMin) / (description.lodMax - description.lodMin - 1));
		scale = Interpolate_0058DC50(description.emitScale[0], description.emitScale[1], part);
		secondScale = Interpolate_0058DC50(description.sizeScale[0], description.sizeScale[1], part);
	}
	else
	{
		scale = description.emitScale[0];
		secondScale = description.sizeScale[0];
	}
	scales.x = scale;
	scales.y = secondScale;
	component->effect->SetFloatParams(0x102, &scales.x, 2);
}
#pragma code_seg()
