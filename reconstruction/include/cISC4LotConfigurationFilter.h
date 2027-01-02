#ifndef SC4_CISC4LOTCONFIGURATIONFILTER_H
#define SC4_CISC4LOTCONFIGURATIONFILTER_H

// cISC4LotConfigurationFilter: chooses lot configurations, for cISC4LotConfigurationManager. The names of the classes and functions are those of the
// Mac build, where cLotSizesFilter belongs to SC4TractDeveloper.cpp too; that the class table below is its table is our assignment.
#include "gzcom.h"
#include "cISC4GrowthDeveloper.h"

class cISC4LotConfiguration;

class cISC4LotConfigurationFilter : public cIGZUnknown
{
public:
	virtual bool IsLotConfigurationIncluded(cISC4LotConfiguration *pConfig) = 0;   // slot 3
};

// Accepts the configurations for one wealth and one purpose (0x0c bytes), class table 0x00AB30DC. Not reference counted: AddRef() and Release() give 1
// (0x008CD450). The tract developer keeps one for each pair, 0x00709650.
class cLotSizesFilter : public cISC4LotConfigurationFilter
{
public:
	cLotSizesFilter(cISC4GrowthDeveloper *developer) : wealth(developer->GetWealth()), purpose(developer->GetPurpose()) {}

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsLotConfigurationIncluded(cISC4LotConfiguration *pConfig);   // 0x00704950

	int32_t wealth;    // +0x04, our names
	int32_t purpose;   // +0x08
};

#endif
