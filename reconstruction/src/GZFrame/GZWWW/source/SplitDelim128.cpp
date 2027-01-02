// flags: o1
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"

bool F90A929(const cRZString *s, unsigned idx);      // 0x0090A929
unsigned F90A947(const cRZString *s, unsigned idx);  // 0x0090A947
void StripWhiteSpace(cRZString *s);   // 0x008FEB74

#pragma code_seg(".text$00900138")
void SplitTag(cRZString *s, cRZString *out)
{
	unsigned len = s->size();
	unsigned i = 0;
	if (len)
	{
		do
		{
			if (F90A929(s, i))
			{
				unsigned e = F90A947(s, i);
				out->assign(*(std::string *)s, e, len - e);
				s->resize(i);
				goto done;
			}
			i = F90A947(s, i);
		} while (i < len);
	}
	out->erase(0, (unsigned)-1);
done:
	StripWhiteSpace(s);
	s->MakeUpper();
	StripWhiteSpace(out);
}
#pragma code_seg()
