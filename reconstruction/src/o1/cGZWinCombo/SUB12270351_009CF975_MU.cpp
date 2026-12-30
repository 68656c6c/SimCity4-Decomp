// flags: o1
// cGZWinCombo_009CF975::InsertString (class tables, slot 27 of the interface at +0xD8): adds one line to
// the list at an index (0 = front, -2 or past the end = back).
#include <list>
#include "gzcom.h"
#include <string>
#include "cRZString.h"

class cIGZWinCombo_009CF975 : public cIGZUnknown
{
public:
	virtual bool InsertString(const cIGZString &text, int32_t index);   // TODO(layout): slot 27 of the interface
};

// (offsets from the interface at +0xD8)
class cGZWinCombo_009CF975 : public cIGZWinCombo_009CF975
{
public:
	virtual bool InsertString(const cIGZString &text, int32_t index);

private:
	uint32_t pad_0x04;
	std::list<cRZString> mStrings;   // +0x08
	uint32_t pad_0x0c[2];
	int32_t mStringCount;            // +0x14
	char pad_0x18[0x5f - 0x18];
	bool mbDirty;                    // +0x5f
};

#pragma code_seg(".text$009CF975")
bool cGZWinCombo_009CF975::InsertString(const cIGZString &text, int32_t index)
{
	if (index == 0)
	{
		cRZString line(text);
		mStrings.push_front(line);
	}
	else if (index < mStringCount && index != -2)
	{
		std::list<cRZString>::iterator it = mStrings.begin();
		for (int32_t i = 0; it != mStrings.end(); ++it, i++)
		{
			if (i == index)
			{
				{
					cRZString line(text);
					mStrings.insert(it, line);
				}
				mStringCount++;
				mbDirty = true;
				return true;
			}
		}
		return false;
	}
	else
	{
		cRZString line(text);
		mStrings.push_back(line);
	}
	mStringCount++;
	mbDirty = true;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
