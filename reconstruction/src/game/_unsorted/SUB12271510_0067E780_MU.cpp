// one property value of a text exemplar: "Type:count:{values}" (0067E780) and its caller, which reads one line (0067F0D0)
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cIGZVariant.h"
#include "cRZString.h"
#pragma intrinsic(memcmp)

struct cIGZPersistDBSerialRecord_0067E780;
// whole text of a text record, with the current read position
struct cTextReader_0067E780 {
    std::vector<char> text;
    const char *cur, *end;
    cTextReader_0067E780(cIGZPersistDBSerialRecord_0067E780 &record);                    // 0067CAC0
    bool SplitLine(cRZString &name, cRZString &value);                 // 0067E0B0
};
uint32_t ParseNumber_0067E780(const char *text);                                // 0x0090FE93
uint64_t ParseNumber64_0067E780(const char *text);                              // 0x0090FD90
double RZStringToDouble_0067E780(const char *text);                             // 0x00910991
void *operator new[](size_t size);                                     // 0x005E55E0
void operator delete[](void *block);                                   // 0x005E5620
// file-static helper: "Type:count:{values}"; the text arrives in eax
#pragma code_seg(".text$0067E780")
static bool ParseVariant_0067E780(const cRZString &text, cIGZVariant &value)
{
	cRZString type;
	cRZString rest(text);
	rest.SplitTokenDelimited(':', type);
	uint32_t count = ParseNumber_0067E780(rest.c_str());
	rest.SplitTokenDelimited(':');
	uint32_t kind = 0;
	if (type == "Uint8")
		kind = 2;
	else if (type == "Sint8")
		kind = 3;
	else if (type == "Uint16")
		kind = 4;
	else if (type == "Sint16")
		kind = 5;
	else if (type == "Uint32")
		kind = 6;
	else if (type == "Sint32")
		kind = 7;
	else if (type == "Uint64")
		kind = 8;
	else if (type == "Sint64")
		kind = 9;
	else if (type == "Float32")
		kind = 10;
	else if (type == "String")
		kind = 0x800e;
	else if (type == "Bool")
		kind = 1;
	if (kind == 0x800e)
		count = 0;
	if (kind != 0 && rest.BeginsWith("{", 1))
	{
	rest.SplitTokenDelimited('{');
	// A string is a case of a switch, as in the writer 0x0067C590: the Right() and Left() temporaries have stack slots of
	// their own in the binary (frame 0x80); in an if/else cl lets them share one (frame 0x58).
	switch (kind)
	{
	case 0x800e:
	{
		cRZString string;
		rest.SplitTokenDelimited('}', string);
		string.Trim();
		if (string.BeginsWith("\"", 1))
			string = string.Right(string.size() - 1);
		if (string.EndsWith("\"", 1))
			string = string.Left(string.size() - 1);
		value.SetValString(string);
		return true;
	}
	default:
		if (count == 0)
		{
			if (kind == 10)
			{
				float number = static_cast<float>(RZStringToDouble_0067E780(rest.c_str()));
				value.SetValFloat32(number);
			}
			else if (kind == 1)
			{
				rest.LTrim();
				rest.MakeLower();
				bool flag = rest.BeginsWith("true", 4);
				value.SetValBool(flag);
			}
			else if (kind != 8 && kind != 9)
			{
				uint32_t number = ParseNumber_0067E780(rest.c_str());
				switch (kind)
				{
				case 2: value.SetValUint8(static_cast<uint8_t>(number)); break;
				case 3: value.SetValSint8(static_cast<int8_t>(number)); break;
				case 4: value.SetValUint16(static_cast<uint16_t>(number)); break;
				case 5: value.SetValSint16(static_cast<int16_t>(number)); break;
				case 6: value.SetValUint32(number); break;
				case 7: value.SetValSint32(number); break;
				}
			}
			else
			{
				uint64_t number = ParseNumber64_0067E780(rest.c_str());
				if (kind == 8)
					value.SetValUint64(number);
				else
					value.SetValSint64(number);
			}
		}
		else
		{
			switch (kind)
			{
			case 1:
			{
				bool *values = new bool[count];
				rest.MakeLower();
				for (uint32_t i = 0; i < count; ++i)
				{
					rest.LTrim();
					values[i] = rest.BeginsWith("true", 4);
					rest.SplitTokenDelimited(',');
				}
				value.RefBool(values, count);
				delete[] values;
				break;
			}
			case 2:
			{
				uint8_t *values = new uint8_t[count];
				for (uint32_t i = 0; i < count; ++i)
				{
					rest.LTrim();
					values[i] = static_cast<uint8_t>(ParseNumber_0067E780(rest.c_str()));
					rest.SplitTokenDelimited(',');
				}
				value.RefUint8(values, count);
				delete[] values;
				break;
			}
			case 3:
			{
				int8_t *values = new int8_t[count];
				for (uint32_t i = 0; i < count; ++i)
				{
					rest.LTrim();
					values[i] = static_cast<int8_t>(ParseNumber_0067E780(rest.c_str()));
					rest.SplitTokenDelimited(',');
				}
				value.RefSint8(values, count);
				delete[] values;
				break;
			}
			case 4:
			{
				uint16_t *values = new uint16_t[count];
				for (uint32_t i = 0; i < count; ++i)
				{
					rest.LTrim();
					values[i] = static_cast<uint16_t>(ParseNumber_0067E780(rest.c_str()));
					rest.SplitTokenDelimited(',');
				}
				value.RefUint16(values, count);
				delete[] values;
				break;
			}
			case 5:
			{
				int16_t *values = new int16_t[count];
				for (uint32_t i = 0; i < count; ++i)
				{
					rest.LTrim();
					values[i] = static_cast<int16_t>(ParseNumber_0067E780(rest.c_str()));
					rest.SplitTokenDelimited(',');
				}
				value.RefSint16(values, count);
				delete[] values;
				break;
			}
			case 6:
			{
				uint32_t *values = new uint32_t[count];
				for (uint32_t i = 0; i < count; ++i)
				{
					rest.LTrim();
					values[i] = ParseNumber_0067E780(rest.c_str());
					rest.SplitTokenDelimited(',');
				}
				value.RefUint32(values, count);
				delete[] values;
				break;
			}
			case 7:
			{
				int32_t *values = new int32_t[count];
				for (uint32_t i = 0; i < count; ++i)
				{
					rest.LTrim();
					values[i] = static_cast<int32_t>(ParseNumber_0067E780(rest.c_str()));
					rest.SplitTokenDelimited(',');
				}
				value.RefSint32(values, count);
				delete[] values;
				break;
			}
			case 8:
			{
				uint64_t *values = new uint64_t[count];
				for (uint32_t i = 0; i < count; ++i)
				{
					rest.LTrim();
					values[i] = ParseNumber64_0067E780(rest.c_str());
					rest.SplitTokenDelimited(',');
				}
				value.RefUint64(values, count);
				delete[] values;
				break;
			}
			case 9:
			{
				int64_t *values = new int64_t[count];
				for (uint32_t i = 0; i < count; ++i)
				{
					rest.LTrim();
					values[i] = static_cast<int64_t>(ParseNumber64_0067E780(rest.c_str()));
					rest.SplitTokenDelimited(',');
				}
				value.RefSint64(values, count);
				delete[] values;
				break;
			}
			case 10:
			{
				float *values = new float[count];
				uint32_t i;
				for (i = 0; i < count - 1; ++i)
				{
					cRZString item;
					rest.LTrim();
					rest.SplitTokenDelimited(',', item);
					values[i] = static_cast<float>(RZStringToDouble_0067E780(item.c_str()));
				}
				cRZString item;
				rest.LTrim();
				rest.SplitTokenDelimited('}', item);
				values[i] = static_cast<float>(RZStringToDouble_0067E780(item.c_str()));
				value.RefFloat32(values, count);
				delete[] values;
				break;
			}
			}
		}
		break;
	}
		return true;
	}
	return false;
}
#pragma code_seg(".text$0067F0D0")
bool ReadPropertyLine_0067E780(cTextReader_0067E780 &reader, uint32_t &id, cIGZVariant &value)
{
	cRZString name;
	cRZString text;
	if (reader.SplitLine(name, text))
	{
		id = ParseNumber_0067E780(name.c_str());
		return ParseVariant_0067E780(text, value) != 0;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
