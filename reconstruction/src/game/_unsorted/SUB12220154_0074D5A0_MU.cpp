// 0074D5A0: parses one row of 16 comma separated values and collects the distinct values in order
#include <list>
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

uint32_t RZStringToUint_0074D5A0(const char *text);              // 0x0090FE93

extern uint32_t gValueTable[][32][16];                  // 0x00B4B420
extern std::list<uint32_t> gDistinctValues_0074D5A0[];           // 0x00B4BCD8

#pragma code_seg(".text$0074D5A0")
// The callback cSTETerrain::ReadTerrainIniFile (0x0074DC30) passes to the ini reader; the last argument is
// its user data (0 there), declared as the table index it is used as.
void ParseValueRow_0074D5A0(const cIGZString &rowName, const cRZString &values, int table)
{
	cRZString token;
	cRZString rest(values);
	uint32_t (*rows)[16] = gValueTable[table];
	uint32_t *row = rows[RZStringToUint_0074D5A0(rowName.ToChar())];
	for (int i = 0; i < 16; ++i)
	{
		token = rest.SplitToken(",");
		uint32_t value = RZStringToUint_0074D5A0(token.ToChar());
		row[i] = value;
		std::list<uint32_t> &distinct = gDistinctValues_0074D5A0[table];
		std::list<uint32_t>::iterator it = distinct.begin();
		bool found = false;
		for (; it != distinct.end(); ++it)
		{
			if (*it == value)
			{
				found = true;
				break;
			}
			if (*it > value)
				break;
		}
		if (!found)
			distinct.insert(it, value);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
