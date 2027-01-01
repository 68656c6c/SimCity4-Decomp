#include "cISC4EffectsManager.h"
#include "cSC4Airplane.h"

struct Ent876_004FF6E0 { const char *name; int pad[4]; };
extern Ent876_004FF6E0 DAT_00b21b0c_004FF6E0[6];   // the colours of the sky writing
extern cISC4EffectsManager *g_b43d1c_004FF6E0;

__forceinline void Reset876_004FF6E0(cISC4VisualEffect **pp) { cISC4VisualEffect *t = *pp; if (t) { *pp = 0; t->Release(); } }
__forceinline cISC4VisualEffect **Clear876_004FF6E0(cISC4VisualEffect **pp) { cISC4VisualEffect *t = *pp; if (t) { *pp = 0; t->Release(); } return pp; }

// Command 7 drops water or switches the sky writing on and off, command 9 takes the next colour of the sky writing.
#pragma code_seg(".text$004FF6E0")
bool cSC4Airplane::HandlePlayerDriveCommand(int32_t command, bool pressed)
{
	bool handled = cSC4Aircraft::HandlePlayerDriveCommand(command, pressed);
	if (pressed)
	{
		switch (command)
		{
		case 7:
		{
			bool result;
			if (IsOccupantGroup(0x4311))
			{
				isDropping = !isDropping;
				result = true;
			}
			else
			{
				result = handled;
			}
			if (IsOccupantGroup(0x4303))
			{
				if (!isDropping)
				{
					if (dropsLeft > 0)
					{
						dropsLeft--;
					}
					isDropping = true;
					dropTime = 2.0f;
				}
				return true;
			}
			return result;
		}
		case 9:
			if (IsOccupantGroup(0x4311))
			{
				if (dropEffect)
				{
					dropEffect->Stop(0);
					Reset876_004FF6E0(dropEffect.AsPPObj());
				}
				if (++skyWritingEffect > 5)
				{
					skyWritingEffect = 0;
				}
				cISC4EffectsManager *effects = g_b43d1c_004FF6E0;
				effects->CreateVisualEffect(DAT_00b21b0c_004FF6E0[skyWritingEffect].name, Clear876_004FF6E0(dropEffect.AsPPObj()));
				if (dropEffect && isDropping)
				{
					dropEffect->Start(0);
				}
				return true;
			}
			break;
		default:
			return handled;
		}
	}
	return handled;
}
#pragma code_seg()
