#ifndef SC4_CISC4PROPDEVELOPER_H
#define SC4_CISC4PROPDEVELOPER_H
// cISC4PropDeveloper: 11 slots. Names and order: the class table 0x00AB29F8 of cSC4PropDeveloper with the names that the Mac builds give its slots
// (work/gx/classtables). Slot 11 there is the destructor of cSC4PropDeveloper, which is not declared here.
#include "gzcom.h"

class cISC4PropRequester;

class cISC4PropDeveloper : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool AddPropRequester(cISC4PropRequester *requester) = 0;
	virtual bool RemovePropRequester(cISC4PropRequester *requester) = 0;
	virtual void UpdateAllOptionalProps() = 0;
	virtual void ShowSignsAndLabels(bool show) = 0;
	virtual void ToggleSignsAndLabels() = 0;
	virtual bool AreSignsAndLabelsVisible() = 0;   // slot 10
};

#endif
