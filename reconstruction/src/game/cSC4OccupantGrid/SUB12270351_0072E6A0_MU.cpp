typedef unsigned int uint32_t;
struct cRZRect
{
	int left, top, right, bottom;
	cRZRect() {}
	cRZRect(int left_, int top_, int right_, int bottom_) : left(left_), top(top_), right(right_), bottom(bottom_) {}
	bool Contains(int x, int y) const { return x >= left && y >= top && x <= right && y <= bottom; }
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
};
class cRZCellMapBool_0072E6A0
{
public:
	cRZCellMapBool_0072E6A0(uint32_t width, uint32_t height, const bool &fill);   // 0x004422A0
	virtual ~cRZCellMapBool_0072E6A0() { DestroyData_0072E6A0(); }
	void DestroyData_0072E6A0();                                                  // 0x00441A60
	bool GetValue(uint32_t x, uint32_t z) const { return (mColumns[x][z >> 5] & (1 << (z & 31))) != 0; }
	void SetValue(uint32_t x, uint32_t z, bool value)
	{
		uint32_t index = z >> 5;
		if (value)
			mColumns[x][index] |= 1 << (z & 31);
		else
			mColumns[x][index] &= ~(1 << (z & 31));
	}

	uint32_t mWidth, mHeight, mWordsPerColumn;
	uint32_t **mColumns;
};
class cSC4CellRegion_0072E6A0
{
public:
	cSC4CellRegion_0072E6A0(const cRZRect &bounds, bool fill) : mBounds(bounds), mCells_0072E6A0(bounds.Width(), bounds.Height(), fill) {}
	bool Contains(int x, int z) const
	{
		uint32_t column = x - mBounds.left, row = z - mBounds.top;
		bool value = false;
		if (column < mCells_0072E6A0.mWidth && row < mCells_0072E6A0.mHeight)
			value = mCells_0072E6A0.GetValue(column, row);
		return value;
	}
	void SetCell(int x, int z, bool value)
	{
		uint32_t column = x - mBounds.left, row = z - mBounds.top;
		mCells_0072E6A0.SetValue(column, row, value);
	}

	cRZRect mBounds;
	cRZCellMapBool_0072E6A0 mCells_0072E6A0;   // +0x10
};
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
		area = cRZRect(left, top, right, bottom);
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
	cRZRect area;             // +0x10
};
struct cIGZMessage2Standard_0072E6A0
{
	virtual void vfn_0x00_0072E6A0(); virtual uint32_t AddRef(); virtual uint32_t Release(); virtual void vfn_0x0c_0072E6A0(); virtual void vfn_0x10_0072E6A0();
	virtual void SetType(uint32_t type);   // +0x14
	virtual void vfn_0x18_0072E6A0(); virtual void vfn_0x1c_0072E6A0(); virtual void vfn_0x20_0072E6A0(); virtual void vfn_0x24_0072E6A0(); virtual void vfn_0x28_0072E6A0();
	virtual void SetData1(int value);      // +0x2c
};
struct cRZMessage2Standard_0072E6A0 : cIGZMessage2Standard_0072E6A0
{
	static void *operator new(unsigned int size);   // 0x9133DA
	cRZMessage2Standard_0072E6A0();                          // 0x9134D6
	char pad_0x4[0x28];
};
struct cIGZMessageServer2_0072E6A0 { virtual void vfn_0x00_0072E6A0(); virtual void vfn_0x04_0072E6A0(); virtual void vfn_0x08_0072E6A0(); virtual void vfn_0x0c_0072E6A0(); virtual void MessagePost(cIGZMessage2Standard_0072E6A0 *message, int flag); };   // +0x10
struct cISC4Lot_0072E6A0
{
	virtual void vfn_0x00_0072E6A0(); virtual void vfn_0x04_0072E6A0(); virtual void vfn_0x08_0072E6A0(); virtual void vfn_0x0c_0072E6A0(); virtual void vfn_0x10_0072E6A0(); virtual void vfn_0x14_0072E6A0(); virtual void vfn_0x18_0072E6A0(); virtual void vfn_0x1c_0072E6A0(); virtual void vfn_0x20_0072E6A0(); virtual void vfn_0x24_0072E6A0(); virtual void vfn_0x28_0072E6A0(); virtual void vfn_0x2c_0072E6A0(); virtual void vfn_0x30_0072E6A0(); virtual void vfn_0x34_0072E6A0();
	virtual void GetBoundingRect(cRZRect &rect);   // +0x38
	virtual void vfn_0x3c_0072E6A0(); virtual void vfn_0x40_0072E6A0(); virtual void vfn_0x44_0072E6A0(); virtual void vfn_0x48_0072E6A0(); virtual void vfn_0x4c_0072E6A0(); virtual void vfn_0x50_0072E6A0(); virtual void vfn_0x54_0072E6A0(); virtual void vfn_0x58_0072E6A0();
	virtual int GetFacing();
	virtual void vfn_0x60_0072E6A0(); virtual void vfn_0x64_0072E6A0(); virtual void vfn_0x68_0072E6A0(); virtual void vfn_0x6c_0072E6A0(); virtual void vfn_0x70_0072E6A0(); virtual void vfn_0x74_0072E6A0(); virtual void vfn_0x78_0072E6A0();
	virtual int GetZoneType();
};
struct OccupantFilter_0072E6A0 { virtual void vfn_0x00_0072E6A0(); virtual void vfn_0x04_0072E6A0(); virtual void vfn_0x08_0072E6A0(); virtual void vfn_0x0c_0072E6A0(); virtual void vfn_0x10_0072E6A0(); virtual void vfn_0x14_0072E6A0(); virtual void vfn_0x18_0072E6A0(); virtual void vfn_0x1c_0072E6A0(); virtual void vfn_0x20_0072E6A0(); virtual void vfn_0x24_0072E6A0(); virtual void vfn_0x28_0072E6A0(); virtual void vfn_0x2c_0072E6A0(); virtual void vfn_0x30_0072E6A0(); virtual bool Accepts(int kind); };                    // +0x34
struct OccupantRemover_0072E6A0 { virtual void vfn_0x00_0072E6A0(); virtual void vfn_0x04_0072E6A0(); virtual void vfn_0x08_0072E6A0(); virtual void vfn_0x0c_0072E6A0(); virtual void vfn_0x10_0072E6A0(); virtual void vfn_0x14_0072E6A0(); virtual void vfn_0x18_0072E6A0(); virtual void vfn_0x1c_0072E6A0(); virtual void vfn_0x20_0072E6A0(); virtual void vfn_0x24_0072E6A0(); virtual void vfn_0x28_0072E6A0(); virtual void vfn_0x2c_0072E6A0(); virtual void vfn_0x30_0072E6A0(); virtual void vfn_0x34_0072E6A0(); virtual void vfn_0x38_0072E6A0(); virtual void vfn_0x3c_0072E6A0(); virtual void vfn_0x40_0072E6A0(); virtual void vfn_0x44_0072E6A0(); virtual void vfn_0x48_0072E6A0(); virtual void vfn_0x4c_0072E6A0(); virtual void vfn_0x50_0072E6A0(); virtual void vfn_0x54_0072E6A0(); virtual void vfn_0x58_0072E6A0(); virtual void vfn_0x5c_0072E6A0(); virtual void RemoveOccupant(cISC4Lot_0072E6A0 *lot); };   // +0x60
struct cISC4Demolition_0072E6A0 { virtual void vfn_0x00_0072E6A0(); virtual void vfn_0x04_0072E6A0(); virtual void vfn_0x08_0072E6A0(); virtual void vfn_0x0c_0072E6A0(); virtual void vfn_0x10_0072E6A0(); virtual void vfn_0x14_0072E6A0(); virtual void DemolishRegion(int, cSC4CellRegion_0072E6A0 *region, int, int, int, int, int, int, int, int, int); };   // +0x18
extern cISC4Demolition_0072E6A0 *gDemolition_0072E6A0;   // 0xB43D00
struct OccupantColumn_0072E6A0 { cISC4Lot_0072E6A0 **cells; int pad_0x4; int pad_0x8; };   // TODO(layout): one std::vector per column
struct cSC4OccupantGrid_0072E6A0
{
	virtual void vfn_0x00_0072E6A0(); virtual void vfn_0x04_0072E6A0(); virtual void vfn_0x08_0072E6A0(); virtual void vfn_0x0c_0072E6A0(); virtual void vfn_0x10_0072E6A0(); virtual void vfn_0x14_0072E6A0(); virtual void vfn_0x18_0072E6A0(); virtual void vfn_0x1c_0072E6A0();
	virtual bool TestCell_0072E6A0(int x, int z, int mask);   // +0x20
	OccupantRemover_0072E6A0 remover;                          // +0x04
	char pad_0x8[0x10];
	cIGZMessageServer2_0072E6A0 *messageServer;                // +0x18
	char pad_0x1c[0x24];
	OccupantFilter_0072E6A0 *filter;                           // +0x40
	char pad_0x44[0x10];
	OccupantColumn_0072E6A0 *columns;                          // +0x54
	char pad_0x58[0x48];
	int currentKind;                                  // +0xa0
	void RedrawArea_0072E6A0(int x, int z, int width, int depth, int type);   // 0x72D440
	void ClearRegion(cSC4CellRegion_0072E6A0 *region, bool mark);
};
#pragma code_seg(".text$0072E6A0")
void cSC4OccupantGrid_0072E6A0::ClearRegion(cSC4CellRegion_0072E6A0 *region, bool mark)
{
	cIGZMessage2Standard_0072E6A0 *message = new cRZMessage2Standard_0072E6A0;
	message->AddRef();
	message->SetType(0x49d968c4);
	message->SetData1(1);
	messageServer->MessagePost(message, 0);
	message->Release();

	cScanningIterator_0072E6A0 iterator;
	iterator.SetArea(region->mBounds.left, region->mBounds.top, region->mBounds.right, region->mBounds.bottom);
	iterator.Start(region->mBounds.left, region->mBounds.top);
	bool marked = false;
	cSC4CellRegion_0072E6A0 markedCells_0072E6A0(region->mBounds, false);
	int x, z;
	while (iterator.GetNext(x, z))
	{
		if (!region->Contains(x, z))
			continue;
		cISC4Lot_0072E6A0 *lot = columns[x].cells[z];
		if (lot)
		{
			cRZRect rect;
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
		gDemolition_0072E6A0->DemolishRegion(1, &markedCells_0072E6A0, 1, 1, 0, 0, 0, 0, 0, 0, 0);

	message = new cRZMessage2Standard_0072E6A0;
	message->AddRef();
	message->SetType(0x49d968c4);
	message->SetData1(0);
	messageServer->MessagePost(message, 0);
	message->Release();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
