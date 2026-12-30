// Opens a URL in the shell: ShellExecute("open", "url:" + url); 0x005F9790 is notified on success.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "cRZString.h"

typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef short int16_t;
typedef signed char int8_t;
typedef __int64 int64_t;
typedef unsigned __int64 uint64_t;

// cRZUnknown: the framework's reference-counted cIGZUnknown implementation
// (vtable 0x00ACE638). Constructor and destructor are out of line.

// Smart pointer that releases a GZCOM interface when it goes out of scope.

void Notify_005F9790();
#pragma code_seg(".text$005FA810")
bool OpenURL_005FA810(const cRZString *url, bool notify)
{
	bool ok = false;
	cRZString cmd("url:");
	cmd += cRZString(*url);
	if ((int)ShellExecuteA(0, "open", cmd.c_str(), 0, 0, SW_SHOWNORMAL) > 32) {
		if (notify) Notify_005F9790();
		ok = true;
	}
	return ok;
}
#pragma code_seg()
// submitted: wave7-d; model claude-opus-5-5
