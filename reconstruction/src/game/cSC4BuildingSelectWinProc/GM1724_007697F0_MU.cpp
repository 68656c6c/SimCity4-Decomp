#include <vector>
#include <algorithm>
struct G1724V_007697F0_007697F0 : std::vector<unsigned long> {
	G1724V_007697F0_007697F0(const std::vector<unsigned long> &o); // 0x00462F00
};
struct G1724G_007697F0_007697F0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0;
	virtual const std::vector<unsigned long> &GetStyles() = 0;
	virtual void SetStyles(const std::vector<unsigned long> &v) = 0;
};
extern G1724G_007697F0_007697F0 *gG1724Styles_007697F0_007697F0; // 0x00B43D24
struct G1724_007697F0_007697F0 { void AddActiveStyle(unsigned long style); };
#pragma code_seg(".text$007697F0")
void G1724_007697F0_007697F0::AddActiveStyle(unsigned long style)
{
	G1724G_007697F0_007697F0 *g = gG1724Styles_007697F0_007697F0;
	G1724V_007697F0_007697F0 v(g->GetStyles());
	if (std::find(v.begin(), v.end(), style) == v.end()) {
		v.push_back(style);
		g->SetStyles(v);
	}
}
#pragma code_seg()
