// cSC4ResidentialSimulator::DoesOrdinanceAffectOccupant (name and parameter types from the 64-bit Mac edition): tells whether one of the
// values of an occupant property stands in the list of an ordinance; an empty list lets every occupant through.
#include <list>
#include <algorithm>
#include "cIGZVariant.h"
#include "cISC4Occupant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F94F0")
bool cSC4ResidentialSimulator::DoesOrdinanceAffectOccupant(cISC4Occupant *occupant, const tOrdinanceEffects &effects, uint32_t effectProperty)
{
	cISCPropertyHolder *holder = occupant->AsPropertyHolder();
	if (!effects.affectedValues.empty())
	{
		const cISCProperty *property = holder->GetProperty(effectProperty);
		if (property)
		{
			const cIGZVariant *value = property->GetPropertyValue();
			const int *ids = value->RefSint32();
			for (uint32_t i = 0; i < value->GetCount(); )
			{
				std::list<uint32_t>::const_iterator it = std::find(effects.affectedValues.begin(), effects.affectedValues.end(), ids[i]);
				if (it != effects.affectedValues.end())
					return true;
				// codegen-only: both arms do the same, so the test changes nothing, and cl removes it. Inferred: the binary shows one
				// plain increment; it only shows by its registers (effects in ebp, ids in ebx) that ids is named once more here.
				if (ids)
					++i;
				else
					++i;
			}
			return false;
		}
		return false;
	}
	return true;
}
#pragma code_seg()
