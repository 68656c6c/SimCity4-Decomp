#define GZ_UNKNOWN_NOVTABLE
// cGZLua5 default error reporter (0x008B9360): builds the
// "GZLua5 script error" report (thread id, error type, message) in a
// cRZString; the release build does nothing with it.
#include <string>
#include "gzcom.h"
#include "cRZString.h"

class cIGZLua5Thread_008B9360
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual int GetID();   // +0x28
};

#pragma code_seg(".text$008B9360")
void default_error_reporter_008B9360(cIGZLua5Thread_008B9360 *thread, int errorType, const char *message)
{
	cRZString report("GZLua5 script error !\n\n");
	cRZString typeName("Unknown\n");
	switch (errorType)
	{
	case 1:
		typeName = "Run-time\n";
		break;
	case 2:
		typeName = "File-related\n";
		break;
	case 3:
		typeName = "Syntax\n";
		break;
	case 4:
		typeName = "Allocation\n";
		break;
	case 5:
		typeName = "Unknown\n";
		break;
	}
	report += "  Thread ID :\t";
	if (thread)
	{
		cRZString buffer;
		cIGZString &idBuffer = buffer;
		cRZString idText(idBuffer.Sprintf("%i\n", thread->GetID()));
		report += idText;
	}
	else
		report += "Unknown\n";
	report += " Error Type :\t" + typeName;
	report += "\n===========================================================================================\n" + cRZString(message) + "\n===========================================================================================\n\n";
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
