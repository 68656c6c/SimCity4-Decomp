// cSC4ConstructionOccupant: puts construction props at random places of the free areas (names inferred).
#include <algorithm>
#include <list>
#include <stdlib.h>
#include <vector>
#include "cRZRandom.h"
#include "cS3DBox3.h"
#include "cS3DVector3.h"
#include "LinearRandomIterator.h"

struct tConstructionProp
{
	uint32_t id;
	float width;
	float depth;
};
class cISC4PropOccupant;
struct cGameOptions
{
	char pad_0x000[0x134];
	int automataDetail;                          // +0x134
};
struct cGameApp
{
	char pad_0x00[0x18];
	cGameOptions *options;                       // +0x18
};
extern cGameApp *gApp;                           // 0x00B43CC4
extern const unsigned int gSmallAutomata[3];     // 0x00AA1E68
extern const unsigned int gLargeAutomata[2];     // 0x00AA1E74
extern std::vector<tConstructionProp> gProps;    // 0x00B22FA0
extern int gPropCount;                           // 0x00B22F5C
extern int gRoofPropCount;                       // 0x00B22F58
extern tConstructionProp *gRoofProps;            // 0x00B22FA0, the elements of gProps
extern cRZRandom gRandom;                        // 0x00B22FB0

// The program's vector takes the new value of resize by reference (the installed one by value). The function is defined here and not only
// declared, as in GameVector.h: 0x005CF790, 0x005CFA60 and 0x005CFC40 keep the iterator in registers only when cl has seen its body.
template <class T> class cGameVector : public std::vector<T>
{
public:
	void resize(size_type n, const T &fill)
	{
		if (n < size())
			erase(begin() + n, end());
		else
			insert(end(), n - size(), fill);
	}
	void resize(size_type n) { resize(n, T()); }
};

extern const int16_t gPrimes[];                  // 0x00AA1EA8, ten for each of the seven ranges of the count

#pragma code_seg(".text$005CF610")
void LinearRandomIterator::Reset(bool shuffle)
{
	mState = 1;
	mIndex = 0;
	if (mCount == 0)
	{
		mStep = 0;
		mCurrent = 0;
		mbCountChanged = true;
		mState = 2;
		return;
	}
	if (!mbUseStep)
	{
		if (mNumbers.size() != mCount)
		{
			static_cast<cGameVector<int32_t> &>(mNumbers).resize(mCount);
			mbCountChanged = true;
		}
		if (mbCountChanged)
		{
			for (int32_t i = 0; i < mCount; i++)
				mNumbers[i] = i;
		}
		if (shuffle)
			std::random_shuffle(mNumbers.begin(), mNumbers.end());
		return;
	}
	uint32_t i;
	if (mCount < 29)
		i = 0;
	else if (mCount < 71)
		i = 10;
	else if (mCount < 113)
		i = 20;
	else if (mCount < 857)
		i = 30;
	else if (mCount < 3259)
		i = 40;
	else if (mCount < 12227)
		i = 50;
	else
	{
		if (mCount >= 130444)
			mCount = 130444;
		i = 60;
	}
	while (gPrimes[i] < mCount / 4)
		i++;
	while (mCount % gPrimes[i] == 0 && i < 70)
		i++;
	mStep = gPrimes[i];
	if (shuffle)
		mCurrent = rand() % mCount;
}
#pragma code_seg()
class cSC4ConstructionOccupant
{
public:
	void PlaceProps(cS3DBox3 *areas);
	void CreateConstructionCrew(cS3DBox3 *areas, cS3DBox3 *mainArea);
	void AddRoofProps(const cS3DBox3 &box);
	bool PlaceRoofProp(const cS3DBox3 &box, int type, int *propId, int flags);   // 0x005CCF20 again, here with an id as its result
	bool PlaceProp(cS3DBox3 *area, int type, cISC4PropOccupant **prop, bool visible);   // 0x005CCF20
	void CreateAutomata(cS3DBox3 *area, unsigned char kind, unsigned int instance);   // 0x005CE580

private:
	uint8_t pad_0x000[0x128];
	std::list<cISC4PropOccupant *> *mProps;      // +0x128
	std::list<int> *roofProps;                   // +0x12c
};

#pragma code_seg(".text$005CF790")
void cSC4ConstructionOccupant::PlaceProps(cS3DBox3 *areas)
{
	if (gProps.size() != 0)
	{
		int remaining = gRandom.RandomSint32RangeUniform(1, 4);
		bool placed = true;
		bool used[8];
		cISC4PropOccupant *prop;
		while (remaining != 0 && placed)
		{
			placed = false;
			LinearRandomIterator areaOrder;
			areaOrder.SetUseStep(false);
			areaOrder.SetCount(8);
			areaOrder.Reset(true);
			int area;
			while (areaOrder.GetNext(area) && !placed)
			{
				cS3DBox3 *box = &areas[area];
				float width = box->max.x - box->min.x;
				float depth = box->max.z - box->min.z;
				if (width > 0.0f && depth > 0.0f)
				{
					LinearRandomIterator propOrder;
					propOrder.SetUseStep(false);
					propOrder.SetCount(gPropCount);
					propOrder.Reset(true);
					int type;
					while (propOrder.GetNext(type) && !placed)
					{
						if (width > gProps[type].width && depth > gProps[type].depth)
						{
							used[area] = true;
							placed = true;
							--remaining;
							if (PlaceProp(box, type, &prop, true))
								mProps->push_back(prop);
						}
					}
				}
			}
		}
	}
}
#pragma code_seg()
#pragma code_seg(".text$005CFA60")
void cSC4ConstructionOccupant::CreateConstructionCrew(cS3DBox3 *areas, cS3DBox3 *mainArea)
{
	if (gApp->options->automataDetail < 3)
		return;
	unsigned int count = gRandom.RandomSint32RangeUniform(2, 4);
	bool placed = true;
	for (unsigned int i = 0; i < count && placed; i++)
	{
		LinearRandomIterator areaOrder;
		areaOrder.SetUseStep(false);
		areaOrder.SetCount(8);
		areaOrder.Reset(true);
		placed = false;
		int area;
		while (areaOrder.GetNext(area))
		{
			cS3DBox3 *box = &areas[area];
			if (box->max.x - box->min.x > 2.0f && box->max.z - box->min.z > 2.0f)
			{
				placed = true;
				CreateAutomata(&areas[area], 0, gSmallAutomata[gRandom.RandomUint32Uniform(3)]);
				break;
			}
		}
	}
	unsigned int largeCount = gRandom.RandomUint32Uniform(2) + 1;
	for (unsigned int j = 0; j < largeCount; j++)
	{
		if (!(mainArea->max.x - mainArea->min.x > 2.0f && mainArea->max.z - mainArea->min.z > 2.0f))
			break;
		CreateAutomata(mainArea, 1, gLargeAutomata[gRandom.RandomUint32Uniform(2)]);
	}
}
#pragma code_seg()
#pragma code_seg(".text$005CFC40")
// Puts up to three random roof props on the box, more on a larger roof.
void cSC4ConstructionOccupant::AddRoofProps(const cS3DBox3 &box)
{
	int count = gRandom.RandomSint32RangeUniform(0, 1);
	float area = (box.max.z - box.min.z) * (box.max.x - box.min.x);
	if (area > 256.0)
	{
		count++;
		if (area > 1024.0f)
			count++;
	}
	if (count == 0)
		return;
	bool placed;
	do
	{
		placed = false;
		LinearRandomIterator props;
		props.SetUseStep(false);
		props.SetCount(gRoofPropCount);
		props.Reset(true);
		float width = box.max.x - box.min.x;
		float depth = box.max.z - box.min.z;
		int prop;
		while (props.GetNext(prop) && !placed)
		{
			if (width > gRoofProps[prop].width && depth > gRoofProps[prop].depth)
			{
				placed = true;
				count--;
				int propId;
				if (PlaceRoofProp(box, prop, &propId, 0))
					roofProps->push_back(propId);
			}
		}
	} while (count != 0 && placed);
}
#pragma code_seg()
