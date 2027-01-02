// flags: o1
// Typed property values used by the sound property stores (base vtable
// 0x00AD251C): a type ID, a size, copy, clone-into-buffer and byte-wise
// compare. Instances: 0x00AD25FC (uint32_t, type 0xEB61E4F7), 0x00AD2BA4
// (float, 0xABC78708), 0x00AD4444 (bool, 0xCBA908E1), 0x00AD4468 (int32_t,
// 0x0C264712). The members are template code placed by content. Names are
// inferred.
#include <new>
#include "gzcom.h"
#include "cSndValue.h"

// The clone functions are written per type so that each sits at its address;
// the vtables they store pull in the rest by content.
#define SND_VALUE_CLONE(VA, T, TYPE) 	template <> void tSndValue<T, TYPE>::CloneInto(void *buffer) const 	{ 		if (buffer) 			new (buffer) tSndValue(*this); 	}

#pragma code_seg(".text$00937EF1")
SND_VALUE_CLONE(0x00937EF1, uint32_t, 0xEB61E4F7)
#pragma code_seg(".text$0093BB22")
SND_VALUE_CLONE(0x0093BB22, float, 0xABC78708)
#pragma code_seg(".text$00940C44")
SND_VALUE_CLONE(0x00940C44, bool, 0xCBA908E1)
#pragma code_seg(".text$00940DE8")
SND_VALUE_CLONE(0x00940DE8, int32_t, 0x0C264712)
#pragma code_seg()

template class tSndValue<uint32_t, 0xEB61E4F7>;
template class tSndValue<float, 0xABC78708>;
template class tSndValue<bool, 0xCBA908E1>;
template class tSndValue<int32_t, 0x0C264712>;
