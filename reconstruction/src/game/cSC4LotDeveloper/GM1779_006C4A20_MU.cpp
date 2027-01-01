#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#include "cSC4LotDeveloper.h"

extern cIGZPersistResourceManager *DAT_00b43ca8;

namespace cSCPropertyHelp
{
	bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t id, bool &value);       // 0x005FD390
	bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t id, uint16_t &value);   // 0x005FD420
	bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t id, uint32_t &value);   // 0x005FD480
	bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t id, float &value);      // 0x005FD4F0
}

#pragma code_seg(".text$006C4A20")
void cSC4LotDeveloper::ReadSimulatorTunableValues()
{
	cISCResExemplar *exemplar;
	cGZPersistResourceKey key(0x6534284a, 0xe7e2c2db, 0xe8da7677);
	if (DAT_00b43ca8->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0))
	{
		cISCPropertyHolder *tuning = exemplar->AsISCPropertyHolder();
		cSCPropertyHelp::GetPropertyValue(tuning, 0x47e2c400, field_0xC0);
		field_0xCC = 0.2f;
		field_0xC8 = 0.4f;
		field_0xC4 = 0.6f;
		const cISCProperty *property = tuning->GetProperty(0x47e2c401);
		if (property)
		{
			float *values = const_cast<cIGZVariant *>(property->GetPropertyValue())->RefFloat32();
			field_0xCC = values[0];
			field_0xC8 = values[1];
			field_0xC4 = values[2];
		}
		cSCPropertyHelp::GetPropertyValue(tuning, 0xe900ea24, mFlatnessLimits.altitude);
		cSCPropertyHelp::GetPropertyValue(tuning, 0xe900ea25, mFlatnessLimits.slope);
		cSCPropertyHelp::GetPropertyValue(tuning, 0xe900ea26, mDefaultFoundation.lot);
		cSCPropertyHelp::GetPropertyValue(tuning, 0x6916516b, mDefaultFoundation.building);
		cSCPropertyHelp::GetPropertyValue(tuning, 0xe900ea27, field_0xE0);
		cSCPropertyHelp::GetPropertyValue(tuning, 0xe900ea28, field_0xE1);
		cSCPropertyHelp::GetPropertyValue(tuning, 0xe900ea29, mLevellingTolerance);
		cSCPropertyHelp::GetPropertyValue(tuning, 0xe900ea2a, mMaxLevellingSlope);
		cSCPropertyHelp::GetPropertyValue(tuning, 0xe900ea2b, field_0xA4);
		cSCPropertyHelp::GetPropertyValue(tuning, 0xe900ea2c, field_0xA0);
		const cISCProperty *curve = tuning->GetProperty(0x2a2d7824);
		if (curve)
			mResponseCurve.SetResponseCurveData(curve);
		exemplar->Release();
	}
}
#pragma code_seg()
