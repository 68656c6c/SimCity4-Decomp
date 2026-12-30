// flags: o1
#include <map>

class cVariant_0092A112   // 0x14 bytes
{
public:
	cVariant_0092A112();    // 0x009166D4
	~cVariant_0092A112();   // 0x00915EB5

private:
	char data[0x14];
};

class cParameterSet_0092A112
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
	virtual void Append(const cVariant_0092A112 &value);   // +0x20
	void Resize(unsigned count);

private:
	unsigned refCount;
	std::map<unsigned, cVariant_0092A112> parameters;   // +0x08
};

#pragma code_seg(".text$0092A112")
void cParameterSet_0092A112::Resize(unsigned count)
{
	while (parameters.size() < count)
		Append(cVariant_0092A112());
	while (parameters.size() > count)
		parameters.erase(--parameters.end());
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/o1/cGZCommandParameterSet/PRM_0092A112_MU.cpp
// replaces-volatile: std::map erase(--end())
