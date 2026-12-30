#include <string.h>

#define GZ_UNKNOWN_NOVTABLE
#include "gzcom.h"

#include <string.h>
#include <string>
#include "cRZString.h"

struct STARTUPINFOA__005C3CB0 { unsigned long cb; char *lpReserved, *lpDesktop, *lpTitle; unsigned long dwX, dwY, dwXSize, dwYSize, dwXCountChars, dwYCountChars, dwFillAttribute, dwFlags; unsigned short wShowWindow, cbReserved2; unsigned char *lpReserved2; void *hStdInput, *hStdOutput, *hStdError; };
struct PROCESS_INFORMATION__005C3CB0 { void *hProcess; void *hThread; unsigned long dwProcessId, dwThreadId; };
extern "C" __declspec(dllimport) int __stdcall CreateProcessA_005C3CB0(const char *app, char *cmd, void *pa, void *ta, int inherit, unsigned long flags, void *env, const char *dir, STARTUPINFOA__005C3CB0 *si, PROCESS_INFORMATION__005C3CB0 *pi);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForInputIdle_005C3CB0(void *h, unsigned long ms);
extern "C" __declspec(dllimport) int __stdcall CloseHandle_005C3CB0(void *h);

class cInternetServiceA_005C3CB0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cInternetServiceB_005C3CB0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	int fields[5];
};
class cIInternetBrowser_005C3CB0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void s3_005C3CB0(); virtual void s4_005C3CB0(); virtual void s5_005C3CB0(); virtual void s6_005C3CB0();
	virtual void s7_005C3CB0(); virtual void s8_005C3CB0(); virtual void s9_005C3CB0(); virtual void s10_005C3CB0(); virtual void s11_005C3CB0();
	virtual bool LaunchBrowser(cIGZString &url);   // slot 12
};

class cInternetService_005C3CB0 : public cInternetServiceA_005C3CB0, public cInternetServiceB_005C3CB0, public cIInternetBrowser_005C3CB0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	bool GetBrowserCommandLine_005C3CB0(cRZString &out);   // 0x005C3140
	virtual bool LaunchBrowser(cIGZString &url);
};

#pragma code_seg(".text$005C3CB0")
bool cInternetService_005C3CB0::LaunchBrowser(cIGZString &url)
{
	bool ok = false;
	STARTUPINFOA__005C3CB0 si;
	memset(&si, 0, sizeof(si));
	si.cb = sizeof(si);
	PROCESS_INFORMATION__005C3CB0 pi;
	cRZString cmd;
	GetBrowserCommandLine_005C3CB0(cmd);
	uint32_t pos = cmd.find("\"%1\"");
	if (pos == std::string::npos)
		cmd.Append(url);
	else
		cmd.replace(pos, 4, url.ToChar());
	if (!cmd.empty())
	{
		int created = CreateProcessA_005C3CB0(0, (char *)cmd.c_str(), 0, 0, 0, 0, 0, 0, &si, &pi);
		WaitForInputIdle_005C3CB0(pi.hProcess, 3000);
		if (created)
		{
			CloseHandle_005C3CB0(pi.hThread);
			CloseHandle_005C3CB0(pi.hProcess);
			ok = true;
		}
		else
		{
			cRZString msg("cInternetService::LaunchBrowser : Failed attempt to launch a new process using the command line: ");
			msg += cmd;
		}
	}
	return ok;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
