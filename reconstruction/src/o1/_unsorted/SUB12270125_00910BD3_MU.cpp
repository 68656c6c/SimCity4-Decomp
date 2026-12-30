// flags: o1
// Splits a text into fields at a delimiter (a space delimiter also splits at tabs),
// honouring double quotes and trimming blanks (Mac name RZParseDelimitedText_00910BD3).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"

#pragma code_seg(".text$00910BD3")
bool RZParseDelimitedText_00910BD3(const char *text, unsigned length, char delim, cRZString *out, unsigned *count)
{
	const char *end = text + length;
	const char *p = text;
	while (p < end && (*p == ' ' || *p == '\t'))
		p++;
	if (p == end)
	{
		*count = 0;
		return true;
	}
	end--;
	while (end >= text && (*p == ' ' || *p == '\t'))   // (the original tests *p here)
		end--;
	cRZString str(p, end - p + 1);
	unsigned cap = *count;
	*count = 0;
	unsigned i = 0;
	unsigned n = str.size();
	unsigned start = 0;
	unsigned quotes = 0;
	bool ok;
	for (; i < n; i++)
	{
		if (*count >= cap)
			goto done;
		bool sep;
		if (delim == ' ')
			sep = str[i] == ' ' || str[i] == '\t';
		else
			sep = str[i] == delim;
		if (sep)
		{
			if (quotes & 1)
				continue;
			out[*count].assign(str.data() + start, i - start);
			if (delim != ' ' && !out[*count].empty())
			{
				int pos;
				for (pos = out[*count].size() - 1; pos >= 0; pos--)
				{
					char last = out[*count][pos];
					if (last != ' ' && last != '\t')
						break;
				}
				if (pos < (int)out[*count].size() - 1)
					out[*count].resize(pos + 1, 0);
			}
			if (out[*count][0] == '"' && out[*count][out[*count].size() - 1] == '"')
			{
				out[*count].erase(out[*count].size() - 1, 1);
				if (!out[*count].empty())
					out[*count].erase(0, 1);
			}
			while (i + 1 < n && (str[i + 1] == ' ' || str[i + 1] == '\t'))
				i++;
			(*count)++;
			quotes = 0;
			start = i + 1;
		}
		else if (str[i] == '"')
			quotes++;
	}
	if (*count < cap && i - start)
	{
		out[*count].assign(str.data() + start, i - start);
		if (out[*count][0] == '"' && out[*count][out[*count].size() - 1] == '"')
		{
			out[*count].erase(out[*count].size() - 1, 1);
			if (!out[*count].empty())
				out[*count].erase(0, 1);
		}
		(*count)++;
		start = i + 1;
	}
done:
	if (i < n || start < i)
		ok = false;
	else
		ok = true;
	return ok;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
