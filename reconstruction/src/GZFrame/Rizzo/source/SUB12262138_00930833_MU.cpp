// flags: o1
// cRZTextFile::ReadLine (0x00930833)
#define NOMINMAX
#include <windows.h>
#include <vector>
#include <string>
#include <algorithm>
#include <string.h>
#include "cRZFile.h"
#include "cRZTextFile.h"

// the conversions of the line buffers to a cRZString (shared template code)
void ConvertWideToRZString_00930833(const std::basic_string<unsigned short> &src, cRZString &dest);   // 0x0090E901
void ConvertToRZString_00930833(const std::string &src, cRZString &dest);                              // 0x0090FBE5

#pragma code_seg(".text$00930833")
bool cRZTextFile::ReadLine(cIGZString &line)
{
	bool gotAny = false;
	bool wasOpen = IsOpen();
	line.Resize(0);
	if (wasOpen || Open(1, 2, 1))
	{
		int32_t pos = Position();
		int32_t length = Length();
		if (length > pos)
		{
			int32_t charSize = (encoding == 2) + 1;
			int32_t remaining = length - pos;
			bool endOfLine = false;
			if (encoding == 2)
				wideLine.clear();
			else
				narrowLine.clear();
			lineString.Resize(0);
			while (remaining != 0)
			{
				// At most 0x80 bytes are read at a time. The binary leaves 4 more bytes behind them in an otherwise packed
				// frame, so the buffer is a little larger; room for one terminating character is a guess (1 to 4 bytes fit).
				char buffer[0x80 + sizeof(uint16_t)];
				int32_t chunk = remaining > 0x80 ? 0x80 : remaining;
				if (!Read(buffer, chunk))
					break;
				remaining -= chunk;
				int32_t i = 0;
				for (; i < chunk; i += charSize)
				{
					int32_t ch = (charSize == 1) ? (uint8_t)buffer[i] : ((uint16_t *)buffer)[i / 2];
					if (ch == '\r' || ch == '\n')
					{
						endOfLine = true;
						SeekToPosition(pos + i + charSize);
						uint16_t nextChar;
						if (Read(&nextChar, charSize))
						{
							int32_t next = (charSize == 1) ? (uint8_t)nextChar : (uint16_t)nextChar;
							if (!((next == '\r' || next == '\n') && next != ch))
								SeekToRelativePosition(-charSize);
						}
						break;
					}
				}
				if (encoding == 2)
					wideLine.append((unsigned short *)buffer, i);
				else
					narrowLine.append(buffer, i);
				gotAny = true;
				if (endOfLine)
					break;
				pos = Position();
			}
			if (encoding == 2)
				ConvertWideToRZString_00930833(wideLine, lineString);
			else
				ConvertToRZString_00930833(narrowLine, lineString);
			line.FromChar(lineString.data(), lineString.length());
		}
	}
	return gotAny;
}
#pragma code_seg()
