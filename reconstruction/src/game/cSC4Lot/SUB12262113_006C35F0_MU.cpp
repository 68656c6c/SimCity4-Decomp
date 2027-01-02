#include "cSC4Lot.h"
#include "cIGZIStream.h"
#include "SC4LoadSave.h"

template <> void std::vector<std::map<unsigned long, uint16_t> >::resize(size_t count);   // 0x006C3560, called and not expanded

#pragma code_seg(".text$006C35F0")
bool cSC4Lot::Read(cIGZIStream &stream)
{
	uint16_t version;
	mInitialized = true;
	stream.GetUint16(version);
	if (version > 8)
		return false;
	stream.GetUint32(mConfigurationID);
	stream.GetUint8(mFlags);
	if (version < 6)
	{
		int32_t cells[4];
		stream.GetSint32(cells[0]);
		stream.GetSint32(cells[1]);
		stream.GetSint32(cells[2]);
		stream.GetSint32(cells[3]);
		mCells.left = (uint8_t)cells[0];
		mCells.right = (uint8_t)cells[2];
		mCells.top = (uint8_t)cells[1];
		mCells.bottom = (uint8_t)cells[3];
	}
	else
	{
		SC4Rect<uint8_t> &cells = mCells;   // kept in ebx over the four calls
		stream.GetUint8(cells.left);
		stream.GetUint8(cells.top);
		stream.GetUint8(cells.right);
		stream.GetUint8(cells.bottom);
	}
	if (version < 6)
	{
		{
			int32_t value;
			stream.GetSint32(value);
			mLocationX = (uint8_t)value;
		}
		{
			int32_t value;
			stream.GetSint32(value);
			mLocationZ = (uint8_t)value;
		}
	}
	else
	{
		stream.GetUint8(mLocationX);
		stream.GetUint8(mLocationZ);
	}
	stream.GetFloat32(mAltitude);
	stream.GetFloat32(mConstructionSlope);
	stream.GetFloat32(mSlope);
	if (version < 6)
	{
		{
			int32_t value;
			stream.GetSint32(value);
			mWidth = (uint8_t)value;
		}
		{
			int32_t value;
			stream.GetSint32(value);
			mDepth = (uint8_t)value;
		}
	}
	else
	{
		stream.GetUint8(mWidth);
		stream.GetUint8(mDepth);
	}
	stream.GetUint8(mFacing);
	stream.GetUint8(mState);
	stream.GetUint8(mCondition);
	stream.GetUint8(mZoneType);
	uint8_t occupantWealth;
	stream.GetUint8(occupantWealth);
	mOccupantWealth = occupantWealth;
	if (version < 6)
	{
		bool value;
		stream >> value;
		SetVerticesAreLocked(value);
	}
	stream.GetUint32(mStateChangeDay);
	stream.GetUint32(mBuildingType);
	if (version < 6)
	{
		bool value;
		stream >> value;
		SetNeedsPower(value);
		stream >> value;
		SetHasPower(value);
		stream >> value;
		SetHistorical(value);
	}
	stream.GetUint8(mVacateReason);
	SC4ReadGZSerializable(stream, 0x6a233069, reinterpret_cast<void **>(&mUnit), false);
	SC4ReadGZSerializable(stream, 0xe818fced, mTravelDesignate.AsPPVoid(), false);
	uint8_t mapCount;
	stream.GetUint8(mapCount);
	mPopulations.resize(mapCount);
	for (int32_t i = 0; i < mapCount; i++)
	{
		uint8_t entryCount;
		stream.GetUint8(entryCount);
		for (int32_t j = 0; j < entryCount; j++)
		{
			unsigned long developerType;
			uint16_t population;
			stream.GetUint32(reinterpret_cast<uint32_t &>(developerType));
			stream.GetUint16(population);
			mPopulations[i][developerType] = population;
		}
	}
	uint8_t travelCount;
	stream.GetUint8(travelCount);
	for (int32_t k = 0; k < travelCount; k++)
	{
		unsigned long developerType;
		uint16_t population;
		stream.GetUint32(reinterpret_cast<uint32_t &>(developerType));
		stream.GetUint16(population);
		mTravelPopulations[developerType] = population;
	}
	stream.GetFloat32(mTravelJobs[0]);
	stream.GetFloat32(mTravelJobs[1]);
	stream.GetFloat32(mTravelJobs[2]);
	cSCPropertyHolder::Read(stream);
	if (version > 6)
	{
		uint32_t tripCount;
		stream.GetUint32(tripCount);
		for (uint32_t i = 0; i < tripCount; i++)
		{
			cSC4TripData trip;
			if (!trip.Read(stream))
				return false;
			mTrips.push_back(trip);
		}
	}
	if (version > 7)
		stream.GetUint8(mTripStrategyRoll);
	return stream.GetError() ? false : true;
}
#pragma code_seg()
