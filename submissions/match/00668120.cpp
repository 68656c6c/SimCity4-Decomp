#include <map>

class cITool_00668120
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
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void Activate();   // +0x38
};

struct sCommand_00668120
{
	int id;
	cITool_00668120 *tool;
};

class cToolOwner_00668120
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
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void CancelTool();                           // +0x34
	virtual bool SetTool(int id, cITool_00668120 *tool);        // +0x38

private:
	int fields[6];
};

class cICommandTarget_00668120
{
public:
	virtual bool DoCommand(int key);

private:
	int fields[8];
};

// DoCommand is called through the second base at +0x1c.
class cOwner_00668120 : public cToolOwner_00668120, public cICommandTarget_00668120
{
public:
	virtual bool DoCommand(int key);

private:
	std::map<int, sCommand_00668120> commands;   // +0x40
};

#pragma code_seg(".text$00668120")
bool cOwner_00668120::DoCommand(int key)
{
	if (key == 0)
	{
		CancelTool();
		return true;
	}
	std::map<int, sCommand_00668120>::iterator it = commands.find(key);
	if (it != commands.end())
	{
		it->second.tool->Activate();
		return SetTool(it->second.id, it->second.tool);
	}
	return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_00668120_MU.cpp
// replaces-volatile: std::map find
