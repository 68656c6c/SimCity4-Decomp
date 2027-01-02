struct G122L_0060E7A0_0060E7A0 {
	virtual void vfn_0x0(); virtual void AddRef(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual unsigned Key();
};
#include <vector>
struct G122M_0060E7A0_0060E7A0 { std::vector<unsigned long> &At_0060E3C0(const unsigned &k); };
struct G122_0060E7A0_0060E7A0 {
	char unknown_0x00[0x20]; G122M_0060E7A0_0060E7A0 m;
	void AddLotConfiguration(G122L_0060E7A0_0060E7A0 *l);
};
#pragma code_seg(".text$0060E7A0")
void G122_0060E7A0_0060E7A0::AddLotConfiguration(G122L_0060E7A0_0060E7A0 *l)
{
	l->AddRef();
	unsigned k = l->Key();
	m.At_0060E3C0(k).push_back((unsigned long &)l);
}
#pragma code_seg()







