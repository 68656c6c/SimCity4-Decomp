#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

#include <new>
#include <vector>
struct G1724R_0047D6B0_0047D6B0 { unsigned char type; char unknown_0x01[0x33]; };
struct G1724L_0047D6B0_0047D6B0 { char unknown_0x00[0x90]; std::vector<G1724R_0047D6B0_0047D6B0> objs; };
struct G1724_0047D6B0_0047D6B0 {
	char unknown_0x00[0x190];
	G1724L_0047D6B0_0047D6B0 *lot;
	bool Check(G1724R_0047D6B0_0047D6B0 *r, int a); // 0x0047B640
	uint32_t Ask_0047D6B0(cRZString &msg, int buttons); // 0x0047D610
	bool Verify(int a, bool show);
};
#pragma code_seg(".text$0047D6B0")
bool G1724_0047D6B0_0047D6B0::Verify(int a, bool show)
{
	bool r = true;
	G1724L_0047D6B0_0047D6B0 *l = lot;
	G1724R_0047D6B0_0047D6B0 *it = l->objs.begin();
	G1724R_0047D6B0_0047D6B0 *end = l->objs.end();
	for (; it != end; ++it) {
		if (it->type == 0 || it->type == 4 || it->type == 1) {
			if (!Check(it, a)) {
				if (show) {
					uint32_t res;
					{
						cRZString msg("One or more lot objects don't fit within the lot bounds. Do you want to continue or cancel?");
						res = Ask_0047D6B0(msg, 1);
					}
					if (res == 0x5301814a)
						break;
				}
				r = false;
				break;
			}
		}
	}
	return r;
}
#pragma code_seg()
