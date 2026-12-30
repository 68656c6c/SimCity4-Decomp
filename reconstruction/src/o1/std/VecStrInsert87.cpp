// flags: o1
// File time, temp path, volume name, wildcard string match.
#include <windows.h>
#include <time.h>
#include <sys/stat.h>
#include <vector>
#include <list>
#include <map>
#include <utility>
#include <deque>
#include <string.h>
#include <string>
#include "gzcom.h"

// (the string as a plain struct: no vptr store in its destructor)
struct sStrV
{
	void *vp;
	std::string s;
	uint32_t rc;
	sStrV();                                                      // 0x00578390
	sStrV(const sStrV &o, uint32_t pos = 0, uint32_t n = (uint32_t)-1);   // 0x00408BE0
	sStrV &operator=(const sStrV &o);                             // 0x00424380
};
template class std::vector<sStrV>;
// @place 00914AC9 ?insert@?$vector@UsStrV@@V?$allocator@UsStrV@@@_STL@@@_STL@@QAEPAUsStrV@@PAU3@ABU3@@Z
