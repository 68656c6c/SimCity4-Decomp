#include "cIGZMessage2Standard.h"
#include "cIGZMessageServer2.h"
#include "cISC4Demolition.h"
#include "cISC4Lot.h"
#include "SC4CellRegion.h"

// walks the cells of an area row by row; constructor, SetArea and Start as in the integrated 0x0060FC30
class cScanningIterator_0072E6A0
{
public:
	cScanningIterator_0072E6A0() : x(0), z(0), step(1), area((int)0x80000000, (int)0x80000000, 0x7fffffff, 0x7fffffff)
	{
		Start(0, 0);
	}
	void SetArea(int left, int top, int right, int bottom)
	{
		area = SC4Rect<int32_t>(left, top, right, bottom);
		if (area.right < area.left)
			area.right = area.left;
		if (area.bottom < area.top)
			area.bottom = area.top;
	}
	void Start(int startX, int startZ)
	{
		x = startX;
		z = startZ;
		state = 0;
		if (!area.Contains(x, z))
			state = 2;
	}
	bool GetNext(int &cellX, int &cellZ)
	{
		if (state == 2)
			return false;
		if (state == 0)
			state = 1;
		else
		{
			x += step;
			if (x > area.right)
			{
				x = area.left;
				z += step;
				if (z > area.bottom)
				{
					state = 2;
					return false;
				}
			}
		}
		cellX = x;
		cellZ = z;
		return true;
	}
	char state;               // 0 not started, 1 running, 2 done
	int x, z;                 // +0x04
	int step;                 // +0x0c
	SC4Rect<int32_t> area;             // +0x10
};
struct cRZMessage2Standard_0072E6A0 : cIGZMessage2Standard
{
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t dwTypeIID, void **ppUnknown) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t dwType);
	virtual bool operator==(const cIGZMessage2 &msgOther) const;
	virtual bool operator<(const cIGZMessage2 &msgOther) const;
	virtual bool GetHasData1() const;
	virtual void *GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(void *ulData);
	virtual void SetVoid1(void *pData);
	virtual bool GetHasData2() const;
	virtual void *GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(void *ulData);
	virtual void SetVoid2(void *pData);
	virtual bool GetHasData3() const;
	virtual void *GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(void *ulData);
	virtual void SetVoid3(void *pData);
	virtual bool GetHasData4() const;
	virtual void *GetData4() const;
	virtual void *GetVoid4() const;
	virtual void SetData4(void *ulData);
	virtual void SetVoid4(void *pData);
	virtual bool GetHasString() const;
	virtual bool GetString(uint32_t dwMaxLen, void **ppStringOut) const;
	virtual void SetString(cIGZString *pString);
	virtual bool GetHasIGZUnknown() const;
	virtual cIGZUnknown *GetIGZUnknown() const;
	virtual void SetIGZUnknown(cIGZUnknown *pObj);
	virtual bool GetHasExtra() const;
	virtual bool GetExtra(uint32_t dwLen, void **ppOut) const;
	virtual void SetExtra(cIGZSerializable *pSerializable);
	static void *operator new(unsigned int size);   // 0x9133DA
	cRZMessage2Standard_0072E6A0();                          // 0x9134D6
	char pad_0x4[0x28];
};
struct OccupantFilter_0072E6A0 { virtual void vfn_0x00_0072E6A0(); virtual void vfn_0x04_0072E6A0(); virtual void vfn_0x08_0072E6A0(); virtual void vfn_0x0c_0072E6A0(); virtual void vfn_0x10_0072E6A0(); virtual void vfn_0x14_0072E6A0(); virtual void vfn_0x18_0072E6A0(); virtual void vfn_0x1c_0072E6A0(); virtual void vfn_0x20_0072E6A0(); virtual void vfn_0x24_0072E6A0(); virtual void vfn_0x28_0072E6A0(); virtual void vfn_0x2c_0072E6A0(); virtual void vfn_0x30_0072E6A0(); virtual bool Accepts(int kind); };                    // +0x34
struct OccupantRemover_0072E6A0 { virtual void vfn_0x00_0072E6A0(); virtual void vfn_0x04_0072E6A0(); virtual void vfn_0x08_0072E6A0(); virtual void vfn_0x0c_0072E6A0(); virtual void vfn_0x10_0072E6A0(); virtual void vfn_0x14_0072E6A0(); virtual void vfn_0x18_0072E6A0(); virtual void vfn_0x1c_0072E6A0(); virtual void vfn_0x20_0072E6A0(); virtual void vfn_0x24_0072E6A0(); virtual void vfn_0x28_0072E6A0(); virtual void vfn_0x2c_0072E6A0(); virtual void vfn_0x30_0072E6A0(); virtual void vfn_0x34_0072E6A0(); virtual void vfn_0x38_0072E6A0(); virtual void vfn_0x3c_0072E6A0(); virtual void vfn_0x40_0072E6A0(); virtual void vfn_0x44_0072E6A0(); virtual void vfn_0x48_0072E6A0(); virtual void vfn_0x4c_0072E6A0(); virtual void vfn_0x50_0072E6A0(); virtual void vfn_0x54_0072E6A0(); virtual void vfn_0x58_0072E6A0(); virtual void vfn_0x5c_0072E6A0(); virtual void RemoveOccupant(cISC4Lot *lot); };   // +0x60
extern cISC4Demolition *gDemolition_0072E6A0;   // 0xB43D00
struct OccupantColumn_0072E6A0 { cISC4Lot **cells; int pad_0x4; int pad_0x8; };   // TODO(layout): one std::vector per column
struct cSC4OccupantGrid_0072E6A0
{
	virtual void vfn_0x00_0072E6A0(); virtual void vfn_0x04_0072E6A0(); virtual void vfn_0x08_0072E6A0(); virtual void vfn_0x0c_0072E6A0(); virtual void vfn_0x10_0072E6A0(); virtual void vfn_0x14_0072E6A0(); virtual void vfn_0x18_0072E6A0(); virtual void vfn_0x1c_0072E6A0();
	virtual bool TestCell_0072E6A0(int x, int z, int mask);   // +0x20
	OccupantRemover_0072E6A0 remover;                          // +0x04
	char pad_0x8[0x10];
	cIGZMessageServer2 *messageServer;                // +0x18
	char pad_0x1c[0x24];
	OccupantFilter_0072E6A0 *filter;                           // +0x40
	char pad_0x44[0x10];
	OccupantColumn_0072E6A0 *columns;                          // +0x54
	char pad_0x58[0x48];
	int currentKind;                                  // +0xa0
	void RedrawArea_0072E6A0(int x, int z, int width, int depth, int type);   // 0x72D440
	void ClearRegion(SC4CellRegion<int32_t> *region, bool mark);
};
#pragma code_seg(".text$0072E6A0")
void cSC4OccupantGrid_0072E6A0::ClearRegion(SC4CellRegion<int32_t> *region, bool mark)
{
	cIGZMessage2Standard *message = new cRZMessage2Standard_0072E6A0;
	message->AddRef();
	message->SetType(0x49d968c4);
	message->SetData1(reinterpret_cast<void *>(1));
	messageServer->MessagePost(message, 0);
	message->Release();

	cScanningIterator_0072E6A0 iterator;
	iterator.SetArea(region->mBounds.left, region->mBounds.top, region->mBounds.right, region->mBounds.bottom);
	iterator.Start(region->mBounds.left, region->mBounds.top);
	bool marked = false;
	SC4CellRegion<int32_t> markedCells_0072E6A0(region->mBounds, false);
	int x, z;
	while (iterator.GetNext(x, z))
	{
		if (!region->Contains(x, z))
			continue;
		cISC4Lot *lot = columns[x].cells[z];
		if (lot)
		{
			SC4Rect<int32_t> rect;
			lot->GetBoundingRect(rect);
			int type = lot->GetFacing();
			currentKind = lot->GetZoneType();
			if (filter->Accepts(currentKind) || currentKind == 11 || currentKind == 12)
			{
				remover.RemoveOccupant(lot);
				RedrawArea_0072E6A0(rect.left, rect.top, rect.right - rect.left + 1, rect.bottom - rect.top + 1, type);
			}
			currentKind = 0;
		}
		if (mark && TestCell_0072E6A0(x, z, 0x808) && !TestCell_0072E6A0(x, z, 0x1747))
		{
			markedCells_0072E6A0.SetCell(x, z, true);
			marked = true;
		}
	}
	if (marked)
		gDemolition_0072E6A0->DemolishRegion(1, markedCells_0072E6A0, 1, 1, 0, 0, 0, 0, 0, 0, 0);

	message = new cRZMessage2Standard_0072E6A0;
	message->AddRef();
	message->SetType(0x49d968c4);
	message->SetData1(0);
	messageServer->MessagePost(message, 0);
	message->Release();
}
#pragma code_seg()
