// cSC4LotManager_00734380::Read: reads the grid of lots; the list of lots gets each lot of the grid once.
#include <hash_set>
#include <list>
#include <vector>
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

#define VFN4_00734380(a) virtual void vfn_##a##0(); virtual void vfn_##a##4(); virtual void vfn_##a##8(); virtual void vfn_##a##c();

class cIGZIStream_00734380
{
public:
	VFN4_00734380(0x0)
	virtual void vfn_0x10_00734380(); virtual void vfn_0x14_00734380(); virtual void vfn_0x18_00734380();
	virtual bool GetUint16(uint16_t &value);              // +0x1c
	virtual void vfn_0x20_00734380();
	virtual bool GetUint32(uint32_t &value);              // +0x24
	virtual void vfn_0x28_00734380(); virtual void vfn_0x2c_00734380();
	VFN4_00734380(0x3)
	virtual void vfn_0x40_00734380(); virtual void vfn_0x44_00734380();
	virtual char GetError();                              // +0x48
};
class cISC4Lot_00734380
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
typedef std::vector<cISC4Lot_00734380 *> LotRow_00734380;
// the hash of the integrated 0x0072BA50
struct cLotHash_00734380
{
	size_t operator()(cISC4Lot_00734380 *lot) const { return reinterpret_cast<size_t>(lot) >> 2; }
};
// the empty row that fills the grid: three zero words, the binary runs no destructor for it
struct tEmptyRow_00734380
{
	cISC4Lot_00734380 **first, **last, **capacity;
};
struct tLotGrid_00734380
{
	LotRow_00734380 *first, *last, *capacity;
	void resize(uint32_t count, const LotRow_00734380 &value);     // 0x005D1290
	LotRow_00734380 &operator[](uint32_t index) { return first[index]; }
};
bool ReadObject_00734380(cIGZIStream_00734380 *stream, uint32_t clsid, cISC4Lot_00734380 **object, int flags);   // 0x005D9730

// `this` is the serializable base, 12 bytes into the lot manager
class cSC4LotManager_00734380
{
public:
	bool Read(cIGZIStream_00734380 *stream);
private:
	char pad_0x00[5];
	bool loaded;                                          // +0x05
	char pad_0x06[0x48 - 0x06];
	tLotGrid_00734380 grid;                                        // +0x48
	std::list<cISC4Lot_00734380 *> lots;                           // +0x54
	int field_0x58;
	int lotCount;                                         // +0x5c
};

#pragma code_seg(".text$00734380")
bool cSC4LotManager_00734380::Read(cIGZIStream_00734380 *stream)
{
	loaded = true;
	uint16_t version;
	stream->GetUint16(version);
	if (version != 1)
		return false;
	std::hash_set<cISC4Lot_00734380 *, cLotHash_00734380> known(100);
	uint32_t rows, columns;
	stream->GetUint32(rows);
	stream->GetUint32(columns);
	{
		tEmptyRow_00734380 empty;
		empty.first = 0;
		empty.last = 0;
		empty.capacity = 0;
		grid.resize(rows, reinterpret_cast<const LotRow_00734380 &>(empty));
	}
	for (uint32_t i = 0; i < rows; i++)
	{
		LotRow_00734380 &row = grid[i];
		row.resize(columns);
		for (uint32_t j = 0; j < columns; j++)
		{
			cISC4Lot_00734380 *lot = 0;
			ReadObject_00734380(stream, 0xe818fced, &lot, 0);
			row[j] = lot;
			if (lot)
			{
				if (!known.insert(lot).second)
					lot->Release();
				else
				{
					lots.push_back(lot);
					lotCount++;
				}
			}
		}
	}
	return stream->GetError() == 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
