#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#include "cSC4NetworkOccupant.h"
#include "cSCProperty.h"

// cSCProperty with the constructor and operator new out of line, as they are called here
class cSCProperty_0061D120 : public cSCProperty
{
public:
	cSCProperty_0061D120(uint32_t propertyID);   // 0x005FDE50
	static void *operator new(size_t size);      // 0x005FD840
};

#pragma code_seg(".text$0061D120")
void cSC4NetworkOccupantWithPreBuiltModel::AddModel(cISCResExemplar *exemplar, const float *offset, uint8_t rotationAndFlip)
{
	SetResExemplar(exemplar);
	SetRotationAndFlip(rotationAndFlip);
	modelOffset[0] = offset[0];
	modelOffset[1] = offset[1];
	modelOffset[2] = offset[2];
	ComputeBoundingBox(&minBound, &maxBound);
	if (exemplar) {
		if (!exemplar->AsISCPropertyHolder()->HasProperty(0x6a845768)) {
			cSCProperty *property = new cSCProperty_0061D120(0x4835c6a6);
			if (property) {
				property->AddRef();
				property->SetPropertyValue(cRZVariant(true));
				AddProperty(property, false);
				property->Release();
			}
		}
	}
}
#pragma code_seg()
