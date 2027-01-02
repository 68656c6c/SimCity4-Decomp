#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
#include "cSC4PowerPoleOccupant.h"
#include "cSCPropertyHelp.h"

// The shape of the wires. Names in the Mac builds, in this order: sfMaxHorizontalControlPointDistance, sfHorizontalControlPointPercent,
// sfMaxVerticalControlPointDistance, sfVerticalControlPointPercent, sfCurveDistanceBetweenPoints, sMinNumBezierPoints.
extern cIGZPersistResourceManager *DAT_00b43ca8;
extern float DAT_00b46754, DAT_00b46750, DAT_00b4674c, DAT_00b46748, DAT_00b46744;
extern uint32_t DAT_00b46740;

#pragma code_seg(".text$0064A170")
void cSC4PowerPoleOccupant::InitPowerLineControlVariables()
{
	cISCResExemplar *resExemplar;
	DAT_00b46754 = 16.0f;
	DAT_00b46750 = 10.0f;
	DAT_00b4674c = 10.0f;
	DAT_00b46748 = 0.15f;
	DAT_00b46744 = 8.0f;
	DAT_00b46740 = 5;
	cGZPersistResourceKey key(0x6534284a, 0xe7e2c2db, 0xc911e35b);
	if (DAT_00b43ca8->GetResource(key, 0xa52160f5, (void **)&resExemplar, 0, 0))
	{
		cISCPropertyHolder *properties = resExemplar->AsISCPropertyHolder();
		cSCPropertyHelp::GetPropertyValue(properties, 0xe9a18d3f, DAT_00b46754);
		cSCPropertyHelp::GetPropertyValue(properties, 0x49a1e8c4, DAT_00b46750);
		cSCPropertyHelp::GetPropertyValue(properties, 0x89a18fc4, DAT_00b4674c);
		cSCPropertyHelp::GetPropertyValue(properties, 0xe9a1e8d4, DAT_00b46748);
		cSCPropertyHelp::GetPropertyValue(properties, 0x49a195c0, DAT_00b46744);
		cSCPropertyHelp::GetPropertyValue(properties, 0x89a1e8fb, DAT_00b46740);
		resExemplar->Release();
	}
}
#pragma code_seg()
