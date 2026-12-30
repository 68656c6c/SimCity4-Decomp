#include <list>
#include <vector>

struct tPart_0064DA00
{
	~tPart_0064DA00();   // 0x004638B0
	int unknown;
	int data[2];
};

struct tEntry_0064DA00
{
	tEntry_0064DA00(const tEntry_0064DA00 &other);
	tEntry_0064DA00 &operator=(const tEntry_0064DA00 &other);
	void *occupant;
	std::list<int> items;   // +0x04
	int unknown[3];
	tPart_0064DA00 first;          // +0x14
	tPart_0064DA00 second;         // +0x20
};

class cIOccupant_0064DA00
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
	virtual void GetPosition(int *x, int *z);   // +0x20
};

class cObject_0064DA00
{
public:
	void RemoveOccupant(cIOccupant_0064DA00 *occupant, int param);

private:
	void Disconnect(tEntry_0064DA00 *entry, int param);   // 0x0064A560

	char pad_0x00[0xac];
	std::vector<tEntry_0064DA00> entries;   // +0xac
};

#pragma code_seg(".text$0064DA00")
void cObject_0064DA00::RemoveOccupant(cIOccupant_0064DA00 *occupant, int param)
{
	if (occupant)
	{
		int x, z;
		occupant->GetPosition(&x, &z);
		for (std::vector<tEntry_0064DA00>::iterator i = entries.begin(), end = entries.end(); i != end; ++i)
		{
			if (i->occupant == occupant)
			{
				Disconnect(i, param);
				entries.erase(i);
				return;
			}
		}
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4PowerPoleOccupant/GM219_0064DA00_M.cpp
// replaces-volatile: std::vector erase and an out parameter in a local
