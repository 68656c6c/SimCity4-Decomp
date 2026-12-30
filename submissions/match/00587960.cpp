#include <new>

struct sPart_00587960
{
	int a, b, c;

	sPart_00587960(const sPart_00587960 &other);   // 0x00464760
};

struct sRecord_00587960
{
	int field_0x00, field_0x04;
	sPart_00587960 first;    // +0x08
	sPart_00587960 second;   // +0x14
	int field_0x20, field_0x24;
};

#pragma code_seg(".text$00587960")
// std::uninitialized_fill_n for the record.
sRecord_00587960 *FillRecords_00587960(sRecord_00587960 *first, unsigned int count, const sRecord_00587960 &value)
{
	sRecord_00587960 *current = first;
	for (; count > 0; --count, ++current)
		new (current) sRecord_00587960(value);
	return current;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_00587960_M.cpp
// replaces-volatile: uninitialized_fill_n form with its own running pointer
