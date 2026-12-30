#include <vector>

class cInterfaceA_005EF810
{
public:
	virtual void MethodA();
};

class cInterfaceB_005EF810
{
public:
	virtual void MethodB();
};

class cInterfaceC_005EF810
{
public:
	virtual void MethodC();
};

class cInterfaceD_005EF810
{
public:
	virtual void MethodD();
};

class cInterfaceE_005EF810
{
public:
	virtual void MethodE();

private:
	int unknown[4];
};

class cInterfaceF_005EF810
{
public:
	virtual void MethodF();

private:
	int unknown[16];
};

class cObjectBase_005EF810 : public cInterfaceA_005EF810, public cInterfaceB_005EF810, public cInterfaceC_005EF810, public cInterfaceD_005EF810,
	public cInterfaceE_005EF810, public cInterfaceF_005EF810
{
public:
	cObjectBase_005EF810();   // 0x005EE050
};

class cInterfaceH_005EF810
{
public:
	virtual void MethodH();
};

class cModelBase_005EF810 : public virtual cInterfaceH_005EF810
{
public:
	cModelBase_005EF810();   // 0x00801CF0
	virtual void MethodG();

private:
	int unknown[9];
};

extern const float gDefaultCoordinate_005EF810;   // 0x00B231A0

struct tVector3_005EF810
{
	tVector3_005EF810() : x(gDefaultCoordinate_005EF810), y(gDefaultCoordinate_005EF810), z(gDefaultCoordinate_005EF810) {}
	tVector3_005EF810(float x, float y, float z) : x(x), y(y), z(z) {}
	void Set(float newX, float newY, float newZ)
	{
		x = newX;
		y = newY;
		z = newZ;
	}
	float x, y, z;
};

struct tTransform_005EF810
{
	tTransform_005EF810()
	{
		scale.Set(1.0f, 1.0f, 1.0f);
		offset.Set(0.0f, 0.0f, 0.0f);
	}
	tVector3_005EF810 scale, offset;
};

class cObject_005EF810 : public cObjectBase_005EF810, public cModelBase_005EF810
{
public:
	cObject_005EF810();
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();
	virtual void MethodD();
	virtual void MethodE();
	virtual void MethodF();
	virtual void MethodG();
	virtual void MethodH();

private:
	std::vector<int> items;       // +0x94
	tTransform_005EF810 transform;       // +0xa0
	tVector3_005EF810 rotation;          // +0xb8
	tVector3_005EF810 position;          // +0xc4
};

#pragma code_seg(".text$005EF810")
cObject_005EF810::cObject_005EF810()
	: rotation(0.0f, 0.0f, 0.0f)
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1053_005EF810_M.cpp
// replaces-volatile: constructor with a virtual base class
