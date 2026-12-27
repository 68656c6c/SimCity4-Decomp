#include <set>
#include <vector>
typedef int int32_t;
typedef unsigned int uint32_t;

class cISC4LotConfiguration_00707680;

// The game's STL takes the fill value of resize by reference (0x6BDF10); this build's STLport takes it by value.
class cValueVector_00707680 : public std::vector<uint32_t>
{
public:
	void resize(size_type count, const uint32_t &fill = 0);   // 0x006BDF10
};

// copied as one block by 0x00707240
struct sFourValues_00707680
{
	sFourValues_00707680() : field_0x00_00707680(-1), field_0x04_00707680(-1), field_0x08_00707680(-1), field_0x0c_00707680(-1) {}
	int32_t field_0x00_00707680, field_0x04_00707680, field_0x08_00707680, field_0x0c_00707680;
};

// One candidate lot of the tract developer; the member types follow the copy assignment at 0x00707240.
class cCandidateLot_00707680
{
public:
	cCandidateLot_00707680();

	void *field_0x00_00707680;
	void *field_0x04_00707680;
	int32_t field_0x08_00707680;
	int32_t field_0x0c_00707680;
	int32_t field_0x10_00707680;
	bool field_0x14_00707680;
	bool field_0x15_00707680;
	std::set<cISC4LotConfiguration_00707680 *> configurations;   // +0x18
	int32_t field_0x24_00707680;
	int32_t field_0x28_00707680;
	int32_t field_0x2c;                                 // not set here
	int32_t field_0x30;                                 // not set here
	float field_0x34_00707680;
	sFourValues_00707680 field_0x38;
	int32_t field_0x48[9];                              // not set here
	bool field_0x6c_00707680;
	cValueVector_00707680 field_0x70;
	cValueVector_00707680 field_0x7c;
	cValueVector_00707680 field_0x88;
	cValueVector_00707680 field_0x94;
	bool field_0xa0_00707680;
};

#pragma code_seg(".text$00707680")
cCandidateLot_00707680::cCandidateLot_00707680()
	: field_0x00_00707680(0), field_0x04_00707680(0), field_0x08_00707680(-1), field_0x0c_00707680(-1), field_0x10_00707680(-1), field_0x14_00707680(false), field_0x15_00707680(false),
	  field_0x24_00707680(-1), field_0x28_00707680(-1), field_0x34_00707680(-1.0f), field_0x6c_00707680(false), field_0xa0_00707680(false)
{
	field_0x70.resize(4);
	field_0x7c.resize(4);
	field_0x88.resize(4);
	field_0x94.resize(4);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
