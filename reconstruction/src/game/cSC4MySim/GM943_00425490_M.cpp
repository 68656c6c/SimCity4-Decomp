#include "SC4LoadSave.h"
#include "cIGZIStream.h"
#include "cSC4MySim.h"

#pragma code_seg(".text$00425490")
// Later versions of the saved game have more. 0x0B: five numbers that are read and dropped; 0x0C: the dispatch, the pylon and its timer;
// 0x0D: the dispatch as an object of its own; 0x0E: mPylonLocked; 0x0F: the models in place of the five numbers; 0x10: mDispatchDay; 0x11: the buttons of the models.
bool cSC4MySim::Read(cIGZIStream &in)
{
	uint16_t version;
	in.GetUint16(version);
	uint8_t byte;
	in.GetUint8(byte);
	if ((mState = byte) != 0)
	{
		in.GetUint8(mSlot);
		SC4ReadGZSerializable(in, 0x87dda3a9, mResidence.AsPPVoid(), false);
		in.GetUint32((uint32_t &)mResidenceCellX);
		in.GetUint32((uint32_t &)mResidenceCellZ);
		SC4ReadGZSerializable(in, 0x87dda3a9, mJob.AsPPVoid(), false);
		in.GetSint32(mJobCityX);
		in.GetSint32(mJobCityZ);
		in.GetSint32(mJobCellX);
		in.GetSint32(mJobCellZ);
		in.GetUint32((uint32_t &)mDaysWithoutJob);
		in >> mVehicleKey;
		in.GetUint8(byte);
		mWealth = byte;
		in.GetUint16(mGeneration);
		in.GetUint8(mSign);
		in >> mIsMale;
		in.GetGZStr(mBio);
		in.GetUint8(mAge);
		in.GetUint8(mBirthMonth);
		in.GetUint32(mBitmapID);
		in.GetGZStr(mBitmapFile);
		in.GetUint32((uint32_t &)mCommuteCost);
		in >> mRetired;
		in.GetUint32(mLastLocalDisaster);
		int32_t i;
		for (i = 0; i < 3; i++)
			in.GetFloat32((&mResidencePosition.x)[i]);
		in.GetUint8(mEQHistoryIndex);
		in.GetFloat32(mEQChange);
		for (i = 0; i < 6; i++)
			in.GetFloat32(mEQHistory[i]);
		in.GetUint8(mHQHistoryIndex);
		in.GetFloat32(mHQChange);
		for (i = 0; i < 6; i++)
			in.GetFloat32(mHQHistory[i]);
		if (version >= 0xb)
		{
			if (version < 0xf)
			{
				int32_t unused;
				in.GetSint32(unused);
				in.GetSint32(unused);
				in.GetSint32(unused);
				in.GetSint32(unused);
				in.GetSint32(unused);
			}
			else
			{
				in >> mCarKey;
				in >> mPedestrianKey;
			}
		}
		if (version >= 0x11)
		{
			in.GetSint32((int32_t &)mPedestrianButtonID);
			in.GetSint32((int32_t &)mCarButtonID);
		}
		if (version >= 0xc)
		{
			if (version >= 0xd)
			{
				if (mDispatch)
				{
					mDispatch->Shutdown();
					mDispatch = 0;
				}
				SC4ReadGZSerializable(in, 0xeb8b6f9a, mDispatch.AsPPVoid(), false);
			}
			else
				mDispatch->Read(in);
			in >> mPylonTimer;
			bool hasPylon;
			in >> hasPylon;
			if (hasPylon)
				SC4ReadGZSerializable(in, 0xc9b6d7d6, mPylon.AsPPVoid(), false);
		}
		else
			mDispatch = 0;
		if (version >= 0xe)
			in >> mPylonLocked;
		if (version >= 0x10)
			in.GetSint32(mDispatchDay);
	}
	return cSC4Advisor::Read(in);
}
#pragma code_seg()
