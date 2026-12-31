// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

#pragma code_seg(".text$0067A960")
cRZString NextToken_0067A960(cRZString &source, const char *delimiters)
{
	cRZString token_0067A960(source);
	source = "";
	if (delimiters && strlen(delimiters) != 0)
	{
		int position = token_0067A960.find_first_of(delimiters, 0);
		if (position == -1)
			return token_0067A960;
		source = token_0067A960.Right(token_0067A960.size() - position - 1);
		token_0067A960 = token_0067A960.Left(position);
		return token_0067A960;
	}
	return token_0067A960;
}
#pragma code_seg()
// @place 00676690 ?find_first_of@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEIPBDI@Z
