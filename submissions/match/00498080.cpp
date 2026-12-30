#include <string>

class cString_00498080 : public std::string
{
public:
	std::string &Assign(const std::string &other);
};

#pragma code_seg(".text$00498080")
std::string &cString_00498080::Assign(const std::string &other)
{
	return assign(other);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1272_00498080_M.cpp
// replaces-volatile: std::string assign
