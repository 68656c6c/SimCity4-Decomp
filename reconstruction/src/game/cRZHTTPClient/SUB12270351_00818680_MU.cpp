// Splits an HTTP date (RFC 1123, RFC 850 or asctime form) into its fields (names inferred).
#define GZ_UNKNOWN_NOVTABLE 1
#include <string>
#include "gzcom.h"

#include <stdio.h>
#include <stdlib.h>
#include "cRZString.h"

int RZHTTPDateFormat_00818680(const cRZString *date);          // 0x00818490: 1 to 4, 0 when unknown
int RZHTTPDayOfWeek_00818680(const char *name, int longName);  // 0x00817DF0
int RZHTTPMonth_00818680(const char *name);                    // 0x00817E70
extern int DAT_00abf8a0_00818680[];                            // days before each month

#pragma code_seg(".text$00818680")
bool RZParseHTTPDate_00818680(const cRZString *date, int *dayOfWeek, int *day, int *month, uint32_t *year, int *dayOfYear,
	uint32_t *hour, uint32_t *minute, uint32_t *second)
{
	cRZString text(*date);
	char words[10][48];
	char rest[96];
	int format = RZHTTPDateFormat_00818680(date);
	if (date->size() < 48)
	{
		if (format == 1)
		{
			text[3] = ' ';
			text[7] = ' ';
			text[11] = ' ';
			text[19] = ' ';
			text[22] = ' ';
			if (sscanf(text.c_str(), "%s%s%s%s%s%s%s%s", words[0], words[1], words[2], words[3], words[4], words[5], words[6], words[7]) == 8)
			{
				*dayOfWeek = RZHTTPDayOfWeek_00818680(words[0], 0);
				*day = atoi(words[1]);
				*month = RZHTTPMonth_00818680(words[2]);
				uint32_t fullYear = atoi(words[3]);
				*year = fullYear;
				if (fullYear < 50)
					*year = fullYear + 2000;
				else if (fullYear < 100)
					*year = fullYear + 1900;
				bool leapYear = (*year % 4 == 0 && *year % 100 != 0) || *year % 400 == 0;
				*dayOfYear = DAT_00abf8a0_00818680[*month] + (leapYear ? 1 : 0) + *day + 1;
				*hour = atoi(words[4]);
				*minute = atoi(words[5]);
				*second = atoi(words[6]);
				return true;
			}
		}
		else if (format == 2 || format == 3)
		{
			uint32_t position = text.find(',', 0);
			if (position < text.size() && position + 17 < text.size())
			{
				text[position] = ' ';
				text[position + 4] = ' ';
				text[position + 8] = ' ';
				if (format == 2)
				{
					text[position + 14] = ' ';
					text[position + 17] = ' ';
				}
				else
				{
					text[position + 16] = ' ';
					text[position + 19] = ' ';
				}
				if (sscanf(text.c_str(), "%s%s%s%s%s%s%s%s", words[0], words[1], words[2], words[3], words[4], words[5], words[6], words[7]) == 8)
				{
					*dayOfWeek = RZHTTPDayOfWeek_00818680(words[0], 1);
					*day = atoi(words[1]);
					*month = RZHTTPMonth_00818680(words[2]);
					uint32_t fullYear = atoi(words[3]);
					*year = fullYear;
					if (fullYear < 50)
						*year = fullYear + 2000;
					else if (fullYear < 100)
						*year = fullYear + 1900;
					bool leapYear = (*year % 4 == 0 && *year % 100 != 0) || *year % 400 == 0;
					*dayOfYear = DAT_00abf8a0_00818680[*month] + (leapYear ? 1 : 0) + *day + 1;
					*hour = atoi(words[4]);
					*minute = atoi(words[5]);
					*second = atoi(words[6]);
					return true;
				}
			}
		}
		else if (format == 4)
		{
			uint32_t position = text.find(':', 0);
			text[position] = ' ';
			text[position + 2] = ' ';
			if (position < text.size() && position + 2 < text.size())
			{
				if (sscanf(text.c_str(), "%s%s%s%s%s%s%s", words[0], words[1], words[2], words[3], words[4], words[5], words[6]) == 7)
				{
					*dayOfWeek = RZHTTPDayOfWeek_00818680(words[0], 0);
					*month = RZHTTPMonth_00818680(words[1]);
					*day = atoi(words[2]);
					*hour = atoi(words[3]);
					*minute = atoi(words[4]);
					*second = atoi(words[5]);
					uint32_t fullYear = atoi(words[6]);
					*year = fullYear;
					if (fullYear < 50)
						*year = fullYear + 2000;
					else if (fullYear < 100)
						*year = fullYear + 1900;
					bool leapYear = (*year % 4 == 0 && *year % 100 != 0) || *year % 400 == 0;
					*dayOfYear = DAT_00abf8a0_00818680[*month] + (leapYear ? 1 : 0) + *day + 1;
					return true;
				}
			}
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
