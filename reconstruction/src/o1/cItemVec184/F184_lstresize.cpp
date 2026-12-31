// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cGZWinOutline.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <vector>
#include "cIGZFontService.h"

// (a 4-byte element with out-of-line copy, assignment and destructor)
// A row of cGZWinOutline::scanlines, which is a list of uint32_t. These copies are named for int: symbols.txt has the names for uint32_t
// at other copies (erase 0x00891BAD, copy constructor 0x00916712) than the ones the program calls here (0x0093A22B, 0x0099D8F3).
typedef std::list<int> cItem;

struct cLBx184
{
	void *head;
	cLBx184 &Init(const std::allocator<int> &a = std::allocator<int>());   // 0x004F5A00 (the game-code copy of the list constructor)
	~cLBx184();                           // 0x005650A0 (list destructor)
};
#define protected public
struct cItemVec184 : public std::vector<cItem>
{
	void ResizeFill(size_type n, const cItem &x);   // 0x009CBE66
	void Resize(size_type n);                        // 0x009CBEC0
};

#pragma code_seg(".text$009CBE66")
void cItemVec184::ResizeFill(size_type n, const cItem &x)
{
	if (n < size())
		erase(begin() + n, end());
	else
		insert(end(), n - size(), x);
}

#pragma code_seg(".text$009CBEC0")
void cItemVec184::Resize(size_type n)
{
	cLBx184 tmp;
	tmp.Init(*(const std::allocator<int> *)((const char *)&n + 3));   // (the empty allocator temporary: cl 7.1 put it inside the argument slot)
	ResizeFill(n, *(const cItem *)&tmp);
}

#pragma code_seg()
