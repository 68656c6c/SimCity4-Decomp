#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

#include <new>
struct G1724Q_005E8250_005E8250 { int x, y; cRZString s; G1724Q_005E8250_005E8250(const G1724Q_005E8250_005E8250 &o) : x(o.x), y(o.y), s(o.s) {} };
struct G1724_005E8250_005E8250 {
	cRZString first;
	G1724Q_005E8250_005E8250 second;
	G1724_005E8250_005E8250(const cRZString &a, const G1724Q_005E8250_005E8250 &b);
};
#pragma code_seg(".text$005E8250")
G1724_005E8250_005E8250::G1724_005E8250_005E8250(const cRZString &a, const G1724Q_005E8250_005E8250 &b) : first(a), second(b)
{
}
#pragma code_seg()
