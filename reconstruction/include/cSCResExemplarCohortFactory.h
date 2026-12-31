#ifndef SC4_CSCRESEXEMPLARCOHORTFACTORY_H
#define SC4_CSCRESEXEMPLARCOHORTFACTORY_H
// cSCResExemplarCohortFactory, from src/game/cSCResExemplarFactory/SUB12220154_00680030_MU.cpp.
#include "gzcom.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZPersistResource.h"
class cRZString;

class cSCResExemplarCohortFactory
{
public:
	void *vtable;
	char pad_0x04[0xc];                                         // TODO(layout)
	bool textMode;                                              // +0x10
	bool namesLoaded;                                           // +0x11
	bool GetPropertyReadableName(uint32_t id, cRZString *name); // 0x00680320
	bool SerialWrite(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record);
};

#endif
