#include <math.h>
#include "cIGZCOM.h"
#include "cISC4AdviceSubject.h"
#include "cISC4City.h"
#include "cSC4MySim.h"

cIGZCOM *GZCOM();
extern cISC4City *gCity;   // 0x00B43CEC

#pragma code_seg(".text$00426330")
void cSC4MySim::DoDisaster(uint32_t type, int32_t cellX, int32_t cellZ)
{
	if (!mState)
		return;
	if (type != 0xca380b06 && type != 0xc4c90997)
		return;
	cRZAutoRefCount<cISC4AdviceSubject> subject;
	if (GZCOM()->GetClassObject(0x6a26d049, 0x6a26d050, subject.AsPPVoid()))
	{
		subject->SetLocation((float)cellX, (float)cellZ);
		float x, z;
		gCity->CellCenterToPosition(cellX, cellZ, x, z);
		x -= mResidencePosition.x;
		z -= mResidencePosition.z;
		subject->SetData1((int32_t)sqrt(x * x + z * z));
		switch (type)
		{
		case 0xca380b06:
			PushEvent(0x8ac11a9b, subject);
			break;
		case 0xc4c90997:
			PushEvent(0x2ac14492, subject);
			break;
		}
	}
}
#pragma code_seg()
