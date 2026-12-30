#include <string>

class cString_00408C20 : public std::string
{
public:
	std::string &Append(const std::string &other);
};

#pragma code_seg(".text$00408C20")
std::string &cString_00408C20::Append(const std::string &other)
{
	return append(other);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/std/PRM_00408C20_M.cpp
// replaces-volatile: std::string append
