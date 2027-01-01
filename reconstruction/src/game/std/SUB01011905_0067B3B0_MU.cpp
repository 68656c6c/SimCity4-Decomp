#include <string>
#include <vector>
#include "cParseError.h"
#include "cRZString.h"

using nSCRes::cParseError;
extern const std::string kCommentMark_0067B3B0;                          // 0x00B479D8
extern const std::string kBlanks_0067B3B0;                               // 0x00B479E4
extern const std::string kQuotes_0067B3B0;                               // 0x00B479F0
extern const std::string kOpenBrackets_0067B3B0;                         // 0x00B479FC
extern const std::string kCloseBrackets_0067B3B0;                        // 0x00B47A08
extern const cRZString kWordEnds_0067B3B0;                               // 0x00B47A38
extern const cRZString kSeparators_0067B3B0;                             // 0x00B47A4C

#pragma code_seg(".text$0067B3B0")
namespace nSCRes
{
// Splits a line into its arguments, returns their number. A bracketed part is one argument without its brackets, the quotes of a
// quoted part are dropped. The same walk as CountArguments (0x0067A320).
int SplitIntoArguments_0067B3B0(std::vector<cRZString> *arguments, const cRZString &line)
{
	int pos = 0;
	uint32_t end = line.find(kCommentMark_0067B3B0);
	arguments->clear();
	while (pos < end)
	{
		pos = line.find_first_not_of(kBlanks_0067B3B0, pos);
		uint32_t start = pos;
		if (start >= end)
			return arguments->size();
		arguments->push_back("");
		// codegen-only: the 0 is written out in this search only; without it the code differs
		uint32_t bracket = kOpenBrackets_0067B3B0.find(line[pos], 0);
		if (bracket < end)
		{
			char open = line[pos];
			char close = kCloseBrackets_0067B3B0[bracket];
			uint32_t closeAt = pos;
			uint32_t openAt = pos;
			do
			{
				closeAt = line.find(close, closeAt + 1);
				openAt = line.find(open, openAt + 1);
				if (closeAt >= end)
					throw cParseError(6, "Missing end bracket");
			}
			while (openAt < closeAt);
			arguments->back().append(line, pos + 1, closeAt - pos - 1);
			pos = closeAt + 1;
		}
		else
		{
			for (;;)
			{
				uint32_t wordEnd = line.find_first_of(kWordEnds_0067B3B0, start);
				pos = wordEnd;
				arguments->back().append(line, start, wordEnd - start);
				if (wordEnd >= end)
					return arguments->size();
				// codegen-only: the binary reads line[wordEnd] anew for each of the three searches; that the characters, the indices
				// found (as in the bracket test) and the start of the quoted part have names of their own is inferred from the registers
				char separator = line[wordEnd];
				uint32_t separatorIndex = kSeparators_0067B3B0.find(separator);
				if (separatorIndex < end)
					break;
				char mark = line[wordEnd];
				uint32_t quoteIndex = kQuotes_0067B3B0.find(mark);
				if (quoteIndex < end)
				{
					uint32_t quoteStart = wordEnd;
					char quote = line[quoteStart];
					uint32_t quoteEnd = line.find(quote, quoteStart + 1);
					pos = quoteEnd;
					if (quoteEnd >= end)
						throw cParseError(5, "Missing end quote");
					arguments->back().append(line, quoteStart + 1, quoteEnd - quoteStart - 1);
				}
				start = pos + 1;
			}
		}
	}
	return arguments->size();
}
}
#pragma code_seg()
