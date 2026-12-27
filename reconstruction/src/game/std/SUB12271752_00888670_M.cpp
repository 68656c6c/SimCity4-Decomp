// resize of the Direct3D 7 driver's texture stages (a vector of nSGLDX7::sStage).
#include <vector>
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

namespace nSGLDX7
{
struct sStage
{
	sStage();
	uint8_t dirty, enabled, flag02, pad03;
	uint32_t texture, unknown08, wrapS, wrapT, minFilter, magFilter, texEnvParam, combineChanged, rgbMode, alphaMode;
	uint32_t rgbSource[3], alphaSource[3], rgbOperand[3], alphaOperand[3];
	uint32_t rgbScale, alphaScale, rest[7];
};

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
