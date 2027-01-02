#include "SC4LoadSave.h"
#include "cIGZOStream.h"
#include "cSC4MySim.h"

#pragma code_seg(".text$004251A0")
bool cSC4MySim::Write(cIGZOStream &out)
{
	out.SetUint16(0x11);
	int32_t state = mState;
	out.SetUint8(state);
	if (state)
	{
		out.SetUint8(mSlot);
		SC4WriteGZSerializable(out, mResidence);
		out.SetUint32(mResidenceCellX);
		out.SetUint32(mResidenceCellZ);
		SC4WriteGZSerializable(out, mJob);
		out.SetSint32(mJobCityX);
		out.SetSint32(mJobCityZ);
		out.SetSint32(mJobCellX);
		out.SetSint32(mJobCellZ);
		out.SetUint32(mDaysWithoutJob);
		out << mVehicleKey;
		out.SetUint8(mWealth);
		out.SetUint16(mGeneration);
		out.SetUint8(mSign);
		out << mIsMale;
		out.SetGZStr(mBio);
		out.SetUint8(mAge);
		out.SetUint8(mBirthMonth);
		out.SetUint32(mBitmapID);
		out.SetGZStr(mBitmapFile);
		out.SetUint32(mCommuteCost);
		out << mRetired;
		out.SetUint32(mLastLocalDisaster);
		int32_t i;
		for (i = 0; i < 3; i++)
			out.SetFloat32((&mResidencePosition.x)[i]);
		out.SetUint8(mEQHistoryIndex);
		out.SetFloat32(mEQChange);
		for (i = 0; i < 6; i++)
			out.SetFloat32(mEQHistory[i]);
		out.SetUint8(mHQHistoryIndex);
		out.SetFloat32(mHQChange);
		for (i = 0; i < 6; i++)
			out.SetFloat32(mHQHistory[i]);
		out << mCarKey;
		out << mPedestrianKey;
		out.SetSint32(mPedestrianButtonID);
		out.SetSint32(mCarButtonID);
		SC4WriteGZSerializable(out, static_cast<cRZUnknown *>(mDispatch.p));
		out << mPylonTimer;
		cISC4PylonOccupant *pylon = mPylon;
		bool hasPylon = pylon && !pylon->GetDragState();
		out << hasPylon;
		if (hasPylon)
			SC4WriteGZSerializable(out, mPylon);
		out << mPylonLocked;
		out.SetSint32(mDispatchDay);
	}
	return cSC4Advisor::Write(out);
}
