// cGZHttpService::FindBrowserCommand: works out the command line that opens the user's web browser from the
// registry, the titles of the open windows and the registered application paths.
#include <string>
#include "cRZString.h"
#include <vector>

typedef void *HKEY;
typedef void *HWND;
#define HKEY_CLASSES_ROOT reinterpret_cast<HKEY>(0x80000000)
#define HKEY_LOCAL_MACHINE reinterpret_cast<HKEY>(0x80000002)
typedef std::vector<std::string> WindowTitleList;
extern "C" __declspec(dllimport) int __stdcall EnumWindows(int(__stdcall *callback)(HWND, WindowTitleList *), WindowTitleList *titles);
int __stdcall CollectWindowTitle(HWND window, WindowTitleList *titles);   // 0x5C30A0

// parts of the browsers' command lines
extern cRZString gExplorerProgramName;                                      // 0xB22F18
extern cRZString gNetscapeProgramName;                                      // 0xB22F2C
extern cRZString gAmericaOnlineProgramName;                                 // 0xB22F40

class cGZHttpService
{
public:
	void FindBrowserCommand(cRZString &command);
	cRZString ReadRegistryString(HKEY root, const cIGZString &subKey);      // 0x5C2D10
};

#pragma code_seg(".text$005C3140")
void cGZHttpService::FindBrowserCommand(cRZString &command)
{
	bool isExplorerOpen = false;
	bool isNetscapeOpen = false;
	bool isAmericaOnlineOpen = false;
	cRZString handler("");
	std::string explorerTitle("- microsoft internet explorer");
	std::string netscapeTitle("- netscape");
	std::string americaOnlineTitle("america  online");

	handler = ReadRegistryString(HKEY_CLASSES_ROOT, cRZString("http\\shell\\open\\command"));
	handler.MakeLower();

	// a browser that is open shows its name at the end or the start of a window title
	WindowTitleList *titles = new WindowTitleList;
	EnumWindows(CollectWindowTitle, titles);
	cRZString title;
	for (WindowTitleList::iterator it = titles->begin(); it != titles->end(); ++it)
	{
		title = *it;
		title.MakeLower();
		// codegen-only: a second name for the title, used in the first test only; found by trial, known only from the bytes.
		// Without it cl adds the terms of the first substring's address in another order. An unread local does the same.
		const std::string &text = title;
		if (text.size() >= explorerTitle.size() &&
			text.substr(text.size() - explorerTitle.size(), explorerTitle.size()) == explorerTitle)
			isExplorerOpen = true;
		else if (title.size() >= netscapeTitle.size() &&
			title.substr(title.size() - netscapeTitle.size(), netscapeTitle.size()) == netscapeTitle)
			isNetscapeOpen = true;
		else if (title.size() >= americaOnlineTitle.size() &&
			title.substr(0, americaOnlineTitle.size()) == americaOnlineTitle)
			isAmericaOnlineOpen = true;
	}
	delete titles;

	if (isExplorerOpen || isNetscapeOpen || isAmericaOnlineOpen)
	{
		if ((isExplorerOpen && handler.find(gExplorerProgramName) != std::string::npos) ||
			(isNetscapeOpen && handler.find(gNetscapeProgramName) != std::string::npos) ||
			(isAmericaOnlineOpen && handler.find(gAmericaOnlineProgramName) != std::string::npos))
		{
			command = handler;
		}
		else
		{
			if (isNetscapeOpen && command.empty())
				command = ReadRegistryString(HKEY_LOCAL_MACHINE, cRZString("Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\Netscape.exe"));
			if (isExplorerOpen && command.empty())
				command = ReadRegistryString(HKEY_LOCAL_MACHINE, cRZString("Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\IEXPLORE.EXE"));
			if (isAmericaOnlineOpen && command.empty())
				command = ReadRegistryString(HKEY_LOCAL_MACHINE, cRZString("Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\Aol.exe"));
		}
	}
	if (command.empty())
	{
		if (!handler.empty() && handler.find("aol.exe") == std::string::npos)
			command = handler;
		if (command.empty())
			command = ReadRegistryString(HKEY_LOCAL_MACHINE, cRZString("Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\Netscape.exe"));
		if (command.empty())
			command = ReadRegistryString(HKEY_LOCAL_MACHINE, cRZString("Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\IEXPLORE.EXE"));
	}

	// keep the program's path only
	if (!command.empty())
	{
		command.MakeLower();
		int i = command.Strlen();
		while (i >= 0)
		{
			if (command[i] == '"')
				command.erase(i, 1);
			--i;
		}
		// codegen-only: the one-pass block (left early when there is no ".exe"); known only from the bytes, with a plain if
		// cl calls the second erase instead of expanding it (rel 0.244). The form was found by noratheexplora.
		do
		{
			std::string::size_type extension = command.rfind(".exe");
			if (extension == std::string::npos)
				break;
			command.erase(extension + 4, 0xffff);
		} while (false);
		if (command.find("aol.exe") != std::string::npos)
			command += " -u";
		else
			command += " ";
	}
}
#pragma code_seg()
