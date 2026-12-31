#include <math.h>
#include <stddef.h>
#include <list>
#include <vector>
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4PylonOccupant.h"
#include "cISTETerrain.h"
#include "gzcom.h"
#include "cGZAllocatorServiceSTLAllocator.h"

extern float kUnsetCoordinate_0046B060;                     // 0x00B215F8
struct SC4CellRect_0046B060 { int left, top, right, bottom; };

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_0046B060;
class cISC4DispatchStation_0046B060
{
public:
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10_0046B060(); virtual void vfn_0x14_0046B060();
    virtual bool GetSourceOccupants(OccupantList_0046B060 *occupants);
    virtual bool GetVehicleInfo(cISC4Occupant *source, uint32_t *availableMask, int *firstNumber, uint32_t *count);
};
class cSC4PylonOccupant_0046B060 : public cISC4PylonOccupant
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cISC4Occupant *AsOccupant();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetUIState(uint32_t value);
	virtual uint32_t GetUIState();
	virtual void SetBitmapInfo(uint32_t textureIID, const cIGZString &mysimBitmapPath);
	virtual void SetDispatchType(int32_t value);
	virtual int32_t GetDispatchType();
	virtual void SetDispatchState(uint32_t value);
	virtual uint32_t GetDispatchState();
	virtual void SetCallNumber(uint16_t value);
	virtual uint16_t GetCallNumber();
	virtual void SetDragState(bool dragState);
	virtual bool GetDragState();
	virtual void SetSourceOccupant(cISC4Occupant *pOccupant);
	virtual cISC4Occupant *GetSourceOccupant();
	virtual void SetPylonOwner(cIGZUnknown *pOwner);
	virtual cIGZUnknown *GetPylonOwner();
    cSC4PylonOccupant_0046B060(int type);                   // 0x005F1730
    static void *operator new(size_t size);        // 0x005E55E0
private:
    char pad_0x04[0x1c8];
};

class cSC4DispatchManager_0046B060
{
public:
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30_0046B060(); virtual void vfn_0x34_0046B060(); virtual void vfn_0x38_0046B060();
    virtual cISC4DispatchStation_0046B060 *GetDispatchSource_0046B060(int dispatchType);
    bool BeginDispatchTool(int dispatchType);
    void ClearAvailablePylonList_0046B060();                // 0x00469E10
private:
    char pad_0x04[0x18];
    cISC4City *mCity;                              // +0x1c
    char pad_0x20[0x10];
    std::vector<cISC4PylonOccupant *> mAvailablePylons;   // +0x30
    int mDispatchType;                             // +0x3c
};

#pragma code_seg(".text$0046B060")
bool cSC4DispatchManager_0046B060::BeginDispatchTool(int dispatchType)
{
    if (dispatchType == mDispatchType)
        return true;
    cISC4DispatchStation_0046B060 *station = GetDispatchSource_0046B060(dispatchType);
    if (!station)
        return false;
    mDispatchType = dispatchType;
    ClearAvailablePylonList_0046B060();

    OccupantList_0046B060 sources;
    if (station->GetSourceOccupants(&sources))
    {
        for (OccupantList_0046B060::iterator it = sources.begin(); it != sources.end(); ++it)
        {
            cISC4Occupant *source = *it;
            uint32_t availableMask = 0;
            int firstNumber = 0;
            uint32_t count = 0;
            cS3DVector3 start(kUnsetCoordinate_0046B060, kUnsetCoordinate_0046B060, kUnsetCoordinate_0046B060);
            cS3DVector3 end(kUnsetCoordinate_0046B060, kUnsetCoordinate_0046B060, kUnsetCoordinate_0046B060);
            if (station->GetVehicleInfo(source, &availableMask, &firstNumber, &count))
            {
                cS3DVector3 direction;
                float spacing;
                if (count > 1)
                {
                    SC4CellRect_0046B060 cells;
                    source->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(cells));
                    mCity->CellCornerToPosition(cells.left, cells.top, start.x, start.z);
                    mCity->CellCornerToPosition(cells.right + 1, cells.bottom + 1, end.x, end.z);
                    start.y = mCity->GetTerrain()->GetAltitude(start.x, start.z);
                    end.y = mCity->GetTerrain()->GetAltitude(end.x, end.z);

                    cS3DVector3 delta = end - start;
                    direction = delta;
                    float length = direction.Length();
                    spacing = length / (count + 1);
                    if (length > 0.0f)
                        direction *= 1.0f / length;
                }
                else
                {
                    source->GetPosition(&start);
                    direction = cS3DVector3(0.0f, 0.0f, 0.0f);
                    spacing = 0.0f;
                }
                for (uint8_t i = 0; i < count; i++)
                {
                    if (availableMask & (1 << i))
                    {
                        cSC4PylonOccupant_0046B060 *pylon = new cSC4PylonOccupant_0046B060(1);
                        pylon->AddRef();
                        pylon->Init();
                        end = direction * spacing * (float)(i + 1) + start;
                        pylon->SetCallNumber(firstNumber + i);
                        pylon->SetDispatchState(0);
                        pylon->SetDispatchType(mDispatchType);
                        pylon->SetUIState(1);
                        pylon->SetSourceOccupant(source);
                        pylon->AsOccupant()->SetPosition(&end);
                        mAvailablePylons.push_back(pylon);
                    }
                }
            }
        }
        mCity->GetOccupantManager()->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(sources));
    }
    return true;
}
#pragma code_seg()
