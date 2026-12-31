// flags: o1
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"

bool F90A929_009089B0(const cRZString *s, unsigned idx);      // 0x0090A929
unsigned F90A947_009089B0(const cRZString *s, unsigned idx);  // 0x0090A947

#pragma code_seg(".text$009089B0")
void NormalizeWhitespace_009089B0(cRZString *s, bool pre)
{
	cRZString src(*s, 0, (uint32_t)-1);
	int len = (int)src.size();
	s->erase(0, (unsigned)-1);
	int start;
	int i;
	if (pre)
	{
		start = 0;
		i = 0;
		if (len > 0)
		{
			do
			{
				char c = src[i];
				if (c == '\r')
				{
					s->append(src, start, i - start);
					s->push_back('\n');
					i++;
					if (i < len && src[i] == '\n')
						i++;
					start = i;
				}
				else if (c == '\n')
				{
					s->append(src, start, i - start);
					s->push_back('\n');
					i++;
					start = i;
				}
				else
					i++;
			} while (i < len);
		}
		s->append(src, start, i - start);
	}
	else
	{
		i = 0;
		if (len > 0)
		{
			do
			{
				bool ws = F90A929_009089B0(&src, i);
				if (ws)
				{
					i = F90A947_009089B0(&src, i);
					while (i < len && F90A929_009089B0(&src, i))
						i = F90A947_009089B0(&src, i);
					s->push_back(' ');
				}
				else
				{
					start = i;
					i = F90A947_009089B0(&src, i);
					while (i < len && !F90A929_009089B0(&src, i))
						i = F90A947_009089B0(&src, i);
					s->append(src, start, i - start);
				}
			} while (i < len);
		}
	}
}
#pragma code_seg()
// submitted: e3-b; model claude-fable-5-2
