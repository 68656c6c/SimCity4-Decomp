#include <vector>
#include "cRZTimer.h"
#include "cS3DVector3.h"
#include "SC4Rect.h"
#include "gzcom.h"

// Visits every cell of a rectangle once: from a list that can be shuffled, or with a fixed stride.
// Private copy of the shared RandomIterator: GetNext is inline there, and a copy of an inline method does not get the address 0x0049CB10.
class RandomIterator_0049CB10
{
public:
    bool GetNext(int *x, int *y);
private:
    char mState;
    bool mUseSequence;
    bool mListDirty;                          // +0x02, the list must be rebuilt
    char pad_0x03;
    SC4Rect<int32_t> mRect;
    int mCount;
    std::vector<unsigned short> mCells;
    int mIndex, mCurrent, mStep;
};
#include <list>
#define V4(n) virtual void vfn_0x##n##0(); virtual void vfn_0x##n##4(); virtual void vfn_0x##n##8(); virtual void vfn_0x##n##c();

struct CellPoint_0049CB10 { int x, z; };

class cISC4Occupant_0049CB10;
typedef bool (*OccupantCallback_0049CB10)(void *context, cISC4Occupant_0049CB10 *occupant);

class cISC4OccupantFilter_0049CB10;
class cISC4OccupantManager_0049CB10
{
public:
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(a)
    virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8();
    virtual void IterateOccupants(OccupantCallback_0049CB10 callback, void *context, const CellPoint_0049CB10 *first, const CellPoint_0049CB10 *last, cISC4OccupantFilter_0049CB10 *filter);
};

class cSC4AudioAmbienceLayer_0049CB10
{
public:
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual bool HandleCell(int x, int z);
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void Update(uint32_t elapsed, const cS3DVector3 &position, const cS3DVector3 &direction);
};
typedef std::list<cSC4AudioAmbienceLayer_0049CB10 *> LayerList_0049CB10;

bool IterateOccupantsOnTickCallback_0049CB10(void *context, cISC4Occupant_0049CB10 *occupant);   // 0x004E8E60

class cSC4AudioAmbienceManager_0049CB10
{
public:
    bool _DoStageUpdate(uint32_t elapsed);
private:
    char pad_0x00[0x24];
    cISC4OccupantManager_0049CB10 *mOccupantManager;   // +0x24
    cISC4OccupantFilter_0049CB10 *mOccupantFilter;     // +0x28
    LayerList_0049CB10 mLayers;                        // +0x2c
    char pad_0x30[4];
    cS3DVector3 mPosition;                        // +0x34
    cS3DVector3 mDirection;                       // +0x40
    char pad_0x4c[0x68];
    RandomIterator_0049CB10 mCellIterator;             // +0xb4
    char pad_0xe4[4];
    cRZTimer mTimer;                        // +0xe8
};
#pragma code_seg(".text$0049CB10")
bool RandomIterator_0049CB10::GetNext(int *x, int *y)
{
    if (mState == 2)
        return false;
    if (!mUseSequence)
    {
        int count = mCells.size();
        if (mIndex < count)
        {
            unsigned short cell = mCells[mIndex++];
            *x = (unsigned char)(cell >> 8);
            *y = (unsigned char)cell;
            if (mIndex == count)
                mState = 2;
            return true;
        }
    }
    else if (++mIndex <= mCount)
    {
        mCurrent = (mStep + mCurrent) % mCount;
        *x = mCurrent % mRect.Width() + mRect.left;
        *y = mCurrent / mRect.Width() + mRect.top;
        if (mIndex == mCount)
            mState = 2;
        return true;
    }
    mState = 2;
    return false;
}
#pragma code_seg()
#pragma code_seg(".text$004E94E0")
bool cSC4AudioAmbienceManager_0049CB10::_DoStageUpdate(uint32_t elapsed)
{
    mTimer.Restart();
    bool done = false;
    while (mTimer.GetElapsedTime() < 1000)
    {
        int x, z;
        if (!mCellIterator.GetNext(&x, &z))
        {
            done = true;
            break;
        }
        x <<= 1;
        z <<= 1;
        CellPoint_0049CB10 first, last;
        first.x = x;
        first.z = z;
        last.x = x + 1;
        last.z = z + 1;
        mOccupantManager->IterateOccupants(IterateOccupantsOnTickCallback_0049CB10, this, &first, &last, mOccupantFilter);
        LayerList_0049CB10::iterator it, end;
        for (it = mLayers.begin(), end = mLayers.end(); it != end; ++it)
            (*it)->HandleCell(x, z);
        for (it = mLayers.begin(), end = mLayers.end(); it != end; ++it)
            (*it)->HandleCell(x + 1, z);
        for (it = mLayers.begin(), end = mLayers.end(); it != end; ++it)
            (*it)->HandleCell(x, z + 1);
        for (it = mLayers.begin(), end = mLayers.end(); it != end; ++it)
            (*it)->HandleCell(x + 1, z + 1);
    }
    for (LayerList_0049CB10::iterator it = mLayers.begin(), end = mLayers.end(); it != end; ++it)
        (*it)->Update(elapsed, mPosition, mDirection);
    return done;
}
#pragma code_seg()
