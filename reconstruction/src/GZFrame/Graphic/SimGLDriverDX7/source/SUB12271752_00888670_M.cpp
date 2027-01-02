// resize of the Direct3D 7 driver's texture stages (a vector of nSGLDX7::sStage).
#include <vector>
#include "sStage.h"

namespace nSGLDX7
{

// (as in DX7Context.cpp: the game's vector, whose resize takes the value by reference)
class cStageVector : public std::vector<sStage>
{
public:
	void resize(size_type count);   // 0x00888670
	void resize(size_type count, const sStage &value)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
};

#pragma code_seg(".text$00888670")
void cStageVector::resize(size_type count)
{
	resize(count, sStage());
}
#pragma code_seg()
}
