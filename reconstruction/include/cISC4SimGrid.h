#ifndef SC4_CISC4SIMGRID_H
#define SC4_CISC4SIMGRID_H
// cISC4SimGrid: a grid of one value per tract of the city, 28 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll),
// work/gx/classtables. A tract is a square of GetTractSize() cells. The tables of the grids are 0x00A878C0 (uint8_t), 0x00A87D40 (uint16_t) and
// 0x00A87C20 (float); they have a destructor as slot 28, which is not declared here.
#include <vector>
#include "gzcom.h"

template <class T> class cISC4SimGrid : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual uint32_t GetInstanceID() const = 0;   // slot 5
	virtual bool SetInstanceID(uint32_t instanceID) = 0;
	virtual T GetCellValue(int32_t cellX, int32_t cellZ) const = 0;
	virtual T GetAverageValueInCellRect(int32_t left, int32_t top, int32_t right, int32_t bottom) const = 0;
	virtual bool SetTractSize(int32_t size) = 0;
	virtual int32_t GetTractSize() const = 0;   // slot 10
	virtual int32_t GetTractShift() const = 0;
	virtual int32_t GetTractCountX() const = 0;
	virtual int32_t GetTractCountZ() const = 0;
	virtual float GetTractWidthX() const = 0;
	virtual float GetTractWidthZ() const = 0;   // slot 15
	virtual float GetOneOverTractWidthX() const = 0;
	virtual float GetOneOverTractWidthZ() const = 0;
	virtual bool TractIsInBounds(uint32_t tractX, uint32_t tractZ) const = 0;
	virtual bool PositionToTract(float x, float z, int32_t &tractX, int32_t &tractZ) const = 0;
	virtual bool TractCornerToPosition(int32_t tractX, int32_t tractZ, float &x, float &z) const = 0;   // slot 20
	virtual bool TractCenterToPosition(int32_t tractX, int32_t tractZ, float &x, float &z) const = 0;
	virtual T GetTractValue(int32_t tractX, int32_t tractZ) const = 0;
	virtual T GetAverageValueInTractRect(int32_t left, int32_t top, int32_t right, int32_t bottom) const = 0;
	// One column of tracts per entry. 0x006FF520 writes through the result of slot 24. In the class table the order of the two is the other way round.
	virtual const std::vector<std::vector<T> > &GetGridData() const = 0;   // slot 25
	virtual std::vector<std::vector<T> > &GetGridData() = 0;   // slot 24
	virtual void SetTractValue(int32_t tractX, int32_t tractZ, T value) = 0;
	virtual void SetTractValues(T value) = 0;   // slot 27
};

#endif
