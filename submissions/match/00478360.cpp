extern int gDefault_00478360;   // 0x00B21670

struct tVector2_00478360
{
	void Set(float newX, float newY) { x = newX; y = newY; }
	float x;
	float y;
};

struct tBounds_00478360
{
	tBounds_00478360()
	{
		second.Set(0, 0);
		first.Set(0, 0);
	}
	tVector2_00478360 first;
	tVector2_00478360 second;
};

class cObject_00478360
{
public:
	cObject_00478360();

private:
	int f00;
	int f04, f08, f0c;
	tBounds_00478360 bounds;   // +0x10
	int f20, f24;
	int f28, f2c, f30;
};

#pragma code_seg(".text$00478360")
cObject_00478360::cObject_00478360()
	: f04(gDefault_00478360), f08(gDefault_00478360), f0c(gDefault_00478360)
{
	bounds.second.Set(1.0f, 1.0f);
	f28 = 0;
	f2c = 0;
	f30 = 0;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4LotConfiguration/GM1237_00478360_M.cpp
// replaces-volatile: constructors that clear and set the two vectors
