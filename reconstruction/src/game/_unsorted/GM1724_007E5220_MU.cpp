#include <vector>
#include <utility>
#include <new>
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

#include <new>
struct G1724P_007E5220_007E5220 { unsigned int first; cRZString second; __forceinline G1724P_007E5220_007E5220(const G1724P_007E5220_007E5220 &o) : first(o.first), second(o.second) {} };
struct G1724_007E5220_007E5220 : std::vector<G1724P_007E5220_007E5220> {
	void Ovf_007E5220(G1724P_007E5220_007E5220 *pos, const G1724P_007E5220_007E5220 &x, const std::__false_type &, unsigned n, bool atend); // 0x007E52A0
	void Push(const G1724P_007E5220_007E5220 &x);
};
#pragma code_seg(".text$007E5220")
void G1724_007E5220_007E5220::Push(const G1724P_007E5220_007E5220 &x)
{
	if (_M_finish != _M_end_of_storage._M_data) {
		new (_M_finish) G1724P_007E5220_007E5220(x);
		++_M_finish;
	} else
		Ovf_007E5220(_M_finish, x, std::__false_type(), 1, true);
}
#pragma code_seg()
