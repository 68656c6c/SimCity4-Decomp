#ifndef SC4_CISC4FLAMMABILITYSIMULATOR_H
#define SC4_CISC4FLAMMABILITYSIMULATOR_H
// cISC4FlammabilitySimulator: 9 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

template <class T> class cISC4SimGrid;

class cISC4FlammabilitySimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4SimGrid<uint8_t> *GetFlammabilityGrid() = 0;
	virtual bool IsCellFlammable(int32_t x, int32_t z) = 0;
	virtual bool GetFlammabilityHotspot(uint8_t *param_1, int32_t *param_2, int32_t *param_3) = 0;
	virtual uint8_t GetAverageFlammability() = 0;
};

#endif
