#ifndef SC4_CIGZWINSCROLLBAR2_H
#define SC4_CIGZWINSCROLLBAR2_H
// cIGZWinScrollbar2 (IID 0x4B42DA53): 26 slots (vtable 0x00AE4088 of cGZWinScrollbar2). Names, parameters and const of slots 4 to 25: the
// Mac build (work/gx/classtables/fnslots.tsv); it has no names for the result types and for slot 3 (AsIGZWin is our name).
// cl puts all overloads of a name where the first one stands, the last one declared first: GetValue is written in reverse.
#include "gzcom.h"

class cIGZBuffer;
class cIGZWin;
struct cRZSize;

class cIGZWinScrollbar2 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3, 0x0095BA6F
	virtual bool SetOrientation(int32_t orientation) = 0;           // slot 4, 0x009D7DB1; 0: horizontal, 1: vertical
	virtual bool GetOrientation(int32_t &orientation) const = 0;    // slot 5, 0x009D7DD2
	virtual bool SetValue(int32_t value, bool notify) = 0;          // slot 6, 0x009D7DE1
	virtual int32_t GetValue() const = 0;                           // slot 8, 0x009D7E63
	virtual bool GetValue(int32_t &value) const = 0;                // slot 7, 0x009D7E67
	virtual bool SetMinimumValue(int32_t value) = 0;                // slot 9, 0x009D7E75
	virtual bool GetMinimumValue(int32_t &value) const = 0;         // slot 10, 0x009C48C0
	virtual bool SetMaximumValue(int32_t value) = 0;                // slot 11, 0x009D7EA6
	virtual bool GetMaximumValue(int32_t &value) const = 0;         // slot 12, 0x009D7ED7
	virtual bool SetVisibleRange(int32_t value) = 0;                // slot 13, 0x009D848E
	virtual bool GetVisibleRange(int32_t &value) const = 0;         // slot 14, 0x009329A0
	virtual bool SetPageOverlapRange(int32_t value) = 0;            // slot 15, 0x009D84D4
	virtual bool GetPageOverlapRange(int32_t &value) const = 0;     // slot 16, 0x00932A04
	virtual bool SetIncrementDelta(int32_t value) = 0;              // slot 17, 0x009D84F3
	virtual bool GetIncrementDelta(int32_t &value) const = 0;       // slot 18, 0x009D7EE5
	virtual bool SetArrowsImage(cIGZBuffer *image) = 0;             // slot 19, 0x009D8512
	virtual cIGZBuffer *GetArrowsImage() const = 0;                 // slot 20, 0x009D8539
	virtual bool SetContainerImage(cIGZBuffer *image) = 0;          // slot 21, 0x009D853D
	virtual cIGZBuffer *GetContainerImage() const = 0;              // slot 22, 0x009D8564
	virtual bool SetThumbImage(cIGZBuffer *image) = 0;              // slot 23, 0x009D8568
	virtual cIGZBuffer *GetThumbImage() const = 0;                  // slot 24, 0x009D858F
	virtual bool GetMinimumSize(cRZSize &size) const = 0;           // slot 25, 0x009D8593; width and height, 0 where the bar takes any size
};

#endif
