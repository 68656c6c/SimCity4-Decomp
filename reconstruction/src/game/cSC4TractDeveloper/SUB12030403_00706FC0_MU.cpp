#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#include "cSC4TractDeveloper.h"
#include "cSCPropertyHelp.h"

extern cIGZPersistResourceManager *DAT_00b43ca8;

// Two numbers that stand in one property.
struct tTunablePair { float first, second; };
#define SC4_READ_PAIR(member, id) property = properties->GetProperty(id); \
	if (property) \
		reinterpret_cast<tTunablePair &>(member) = *reinterpret_cast<const tTunablePair *>(static_cast<const cISCProperty *>(property)->GetPropertyValue()->RefFloat32());

#pragma code_seg(".text$00706FC0")
void cSC4TractDeveloper::ReadSimulatorTunableValues()
{
	cISCResExemplar *exemplar;
	if (DAT_00b43ca8->GetResource(cGZPersistResourceKey(0x6534284a, 0xe7e2c2db, 0xe8da7677), 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0))
	{
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		cISCProperty *property;
		mMaxCapacityFactor = 1.5f;
		cSCPropertyHelp::GetPropertyValue(properties, 0x47e2c500, mMaxCapacityFactor);
		field_0x44[0] = 0.0f;
		field_0x44[1] = 1.2f;
		SC4_READ_PAIR(field_0x44[0], 0x47e2c501)
		field_0x4c = 1.5f;
		cSCPropertyHelp::GetPropertyValue(properties, 0x47e2c502, field_0x4c);
		mExistingCapacityWeight = 1.0f;
		mAbandonedCapacityWeight = 0.2f;
		SC4_READ_PAIR(mExistingCapacityWeight, 0x47e2c510)
		mAggregationWeight = 10.0f;
		mSubdivisionWeight = 5.0f;
		SC4_READ_PAIR(mAggregationWeight, 0x47e2c511)
		mPopulationVariation = 0.2f;
		cSCPropertyHelp::GetPropertyValue(properties, 0x47e2c530, mPopulationVariation);
		mMinVacancy = 0.01f;
		mMaxVacancy = 0.1f;
		SC4_READ_PAIR(mMinVacancy, 0x47e2c531)
		mbMayReplaceLowerWealth = true;
		cSCPropertyHelp::GetPropertyValue(properties, 0x47e2c540, mbMayReplaceLowerWealth);
		mDefaultStyles.clear();
		property = properties->GetProperty(0x47e2c550);
		if (property)
		{
			const cIGZVariant *value = static_cast<const cISCProperty *>(property)->GetPropertyValue();
			const uint32_t *styles = value->RefUint32();
			uint32_t count = value->GetCount();
			mDefaultStyles.insert(mDefaultStyles.end(), styles, styles + count);
		}
		if (mActiveStyles.empty())
		{
			mCurrentStyleIndex = 0;
			mActiveStyles = mDefaultStyles;
		}
		if (mCurrentStyleIndex >= mActiveStyles.size())
			mCurrentStyleIndex = 0;
		if (mYearsBetweenStyleChanges == 0)
		{
			mYearsBetweenStyleChanges = 40;
			cSCPropertyHelp::GetPropertyValue(properties, 0x47e2c551, mYearsBetweenStyleChanges);
		}
		exemplar->Release();
	}
}
#pragma code_seg()
