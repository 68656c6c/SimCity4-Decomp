#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
#include "cSC4FloraSimulator.h"
#include "cSCPropertyHelp.h"

extern cIGZPersistResourceManager *gResourceManager_00B43CA8;

#pragma code_seg(".text$006B03B0")
void cSC4FloraSimulator::AddStaticFloraDataStatic(const cGZPersistResourceKey &key, void *simulator)
{
	cISCResExemplar *exemplar;
	uint32_t kind;
	if (gResourceManager_00B43CA8->GetResource(key, 0xa52160f5, (void **)&exemplar, 0, 0))
	{
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		kind = 0;
		if (cSCPropertyHelp::GetPropertyValue(properties, 0x10, kind) && kind == 15)
			static_cast<cSC4FloraSimulator *>(simulator)->AddStaticFloraData(key, exemplar);
		exemplar->Release();
	}
}
#pragma code_seg()
