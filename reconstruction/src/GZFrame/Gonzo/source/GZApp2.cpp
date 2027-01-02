// flags: o1
// cGZApp: the application object, a cRZSystemService (service ID 0x66,
// priority -2,000,000) that is also cIGZApp, with its module name
// (vtables 0x00AC31E4, 0x00AC31CC for the cRZUnknown part, 0x00AC3190 for
// cIGZApp); and cGZCOM::Release. Both Release methods drop a reference
// through the cRZSystemService base's cRZUnknown (RemoveRef, a virtual call).
#include "cRZString.h"
#include "cRZUnknown.h"
#include "cIGZApp.h"
#include "cIGZCOM.h"
#include "cIGZSystemService.h"
#include "cRZSystemService.h"
#include "cGZApp.h"

class cIGZFramework;

// layout: cIGZCOM +0x00, cRZSystemService +0x04
class cGZCOM : public cIGZCOM, public cRZSystemService
{
public:
	virtual uint32_t Release();
};

#pragma code_seg(".text$0087B103")
uint32_t cGZApp::Release()
{
	return RemoveRef();
}

#pragma code_seg(".text$0087B144")
cGZApp::cGZApp(const char *name)
	: cRZSystemService(0x66, -2000000), moduleName(name)  // 0x66: GZIID_cIGZApp
{
}

#pragma code_seg(".text$0087B180")
cGZApp::~cGZApp()
{
}

#pragma code_seg(".text$0087B37D")
uint32_t cGZCOM::Release()
{
	return RemoveRef();
}

#pragma code_seg()
