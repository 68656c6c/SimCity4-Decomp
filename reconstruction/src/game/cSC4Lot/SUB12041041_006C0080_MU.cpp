#include "cSC4Lot.h"
#include "cIGZOStream.h"
#include "cSC4BusinessUnit.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$006C0080")
bool cSC4Lot::Write(cIGZOStream &stream)
{
	stream.SetUint16(8);   // version
	stream.SetUint32(mConfiguration ? mConfiguration->GetID() : 0);
	stream.SetUint8(mFlags);
	stream.SetUint8(mCells.left);
	stream.SetUint8(mCells.top);
	stream.SetUint8(mCells.right);
	stream.SetUint8(mCells.bottom);
	stream.SetUint8(mLocationX);
	stream.SetUint8(mLocationZ);
	stream.SetFloat32(mAltitude);
	stream.SetFloat32(mConstructionSlope);
	stream.SetFloat32(mSlope);
	stream.SetUint8(mWidth);
	stream.SetUint8(mDepth);
	stream.SetUint8(mFacing);
	stream.SetUint8(mState);
	stream.SetUint8(mCondition);
	stream.SetUint8(mZoneType);
	stream.SetUint8(mOccupantWealth);
	stream.SetUint32(mStateChangeDay);
	stream.SetUint32(mBuildingType);
	stream.SetUint8(mVacateReason);
	SC4WriteGZSerializable(stream, mUnit);
	SC4WriteGZSerializable(stream, mTravelDesignate);
	stream.SetUint8((uint8_t)mPopulations.size());
	for (PopulationVector::iterator byType = mPopulations.begin(); byType != mPopulations.end(); ++byType)
	{
		stream.SetUint8((uint8_t)byType->size());
		for (PopulationMap::iterator it = byType->begin(); it != byType->end(); ++it)
		{
			uint32_t developerType = it->first;
			uint16_t population = it->second;
			stream.SetUint32(developerType);
			stream.SetUint16(population);
		}
	}
	stream.SetUint8((uint8_t)mTravelPopulations.size());
	for (PopulationMap::iterator it = mTravelPopulations.begin(); it != mTravelPopulations.end(); ++it)
	{
		uint32_t developerType = it->first;
		uint16_t population = it->second;
		stream.SetUint32(developerType);
		stream.SetUint16(population);
	}
	stream.SetFloat32(mTravelJobs[0]);
	stream.SetFloat32(mTravelJobs[1]);
	stream.SetFloat32(mTravelJobs[2]);
	cSCPropertyHolder::Write(stream);
	stream.SetUint32(mTrips.size());
	for (std::list<cSC4TripData>::iterator trip = mTrips.begin(), end = mTrips.end(); trip != end; ++trip)
	{
		if (!trip->Write(stream))
			return false;
	}
	stream.SetUint8(mTripStrategyRoll);
	return stream.GetError() ? false : true;
}
#pragma code_seg()
