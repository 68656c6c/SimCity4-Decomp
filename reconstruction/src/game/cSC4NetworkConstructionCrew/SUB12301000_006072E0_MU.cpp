#include <math.h>
#pragma intrinsic(sin, cos)
#include <vector>
#include <hash_map>

typedef unsigned int uint32_t;

struct cS3DVector3_006072E0
{
	float x, y, z;
	cS3DVector3_006072E0() {}
	cS3DVector3_006072E0(const cS3DVector3_006072E0 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_006072E0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_006072E0 &operator=(const cS3DVector3_006072E0 &o)
	{
		x = o.x;
		y = o.y;
		z = o.z;
		return *this;
	}
	cS3DVector3_006072E0 &operator+=(const cS3DVector3_006072E0 &o)
	{
		x += o.x;
		y += o.y;
		z += o.z;
		return *this;
	}
	cS3DVector3_006072E0 operator+(const cS3DVector3_006072E0 &o) const { return cS3DVector3_006072E0(x + o.x, y + o.y, z + o.z); }
	cS3DVector3_006072E0 operator-(const cS3DVector3_006072E0 &o) const { return cS3DVector3_006072E0(x - o.x, y - o.y, z - o.z); }
	cS3DVector3_006072E0 operator*(float s) const { return cS3DVector3_006072E0(x * s, y * s, z * s); }
};
struct cS3DVector2_006072E0
{
	float x, z;
	cS3DVector2_006072E0(float ax, float az) : x(ax), z(az) {}
	cS3DVector2_006072E0(const cS3DVector2_006072E0 &o) : x(o.x), z(o.z) {}
};

inline float Dot_006072E0(const cS3DVector3_006072E0 &a, const cS3DVector3_006072E0 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

struct cRZTime_006072E0
{
	uint32_t ticks;
	cRZTime_006072E0();                               // 0x00470B50
};

class cRZRandom_006072E0
{
public:
	explicit cRZRandom_006072E0(uint32_t seed);       // 0x00913A5C
	uint32_t Uniform(uint32_t limit);        // 0x00913A06
	double Uniform(double low, double high); // 0x00913A46
	uint32_t integerSeed;
	uint32_t doubleSeed;
	int hasSavedGaussianNoise;
	double savedGaussianNoise;
};
extern cRZRandom_006072E0 DAT_00b43e88_006072E0;
extern double gDegreesToRadians_006072E0;             // 0x00B43E80
extern float gUnsetCoordinate_006072E0;               // 0x00B43E64
cS3DVector2_006072E0 RandomUnitVector_006072E0(cRZRandom_006072E0 &random);    // 0x0080B680

typedef std::hash_map<uint32_t, std::vector<cS3DVector3_006072E0> > PathMap_006072E0;

class cISC4AnimationState_006072E0
{
public:
	virtual void vfn_0x00() = 0;
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void SetFrame(uint32_t frame) = 0;
	virtual void vfn_0x2c() = 0;
	virtual uint32_t GetFrameCount() = 0;
};

class cISC4Automaton_006072E0
{
public:
	virtual void vfn_0x00() = 0;
	virtual uint32_t AddRef() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void SetOrientation(const cS3DVector3_006072E0 &orientation) = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void SetAutomataFlag(int state, int) = 0;
	virtual void vfn_0x7c() = 0;
	virtual void vfn_0x80() = 0;
	virtual void vfn_0x84() = 0;
	virtual void vfn_0x88() = 0;
	virtual void vfn_0x8c() = 0;
	virtual void vfn_0x90() = 0;
	virtual void vfn_0x94() = 0;
	virtual void vfn_0x98() = 0;
	virtual void vfn_0x9c() = 0;
	virtual void vfn_0xa0() = 0;
	virtual void vfn_0xa4() = 0;
	virtual void vfn_0xa8() = 0;
	virtual void vfn_0xac() = 0;
	virtual void vfn_0xb0() = 0;
	virtual void vfn_0xb4() = 0;
	virtual void vfn_0xb8() = 0;
	virtual void vfn_0xbc() = 0;
	virtual void vfn_0xc0() = 0;
	virtual void vfn_0xc4() = 0;
	virtual void vfn_0xc8() = 0;
	virtual void vfn_0xcc() = 0;
	virtual void vfn_0xd0() = 0;
	virtual void vfn_0xd4() = 0;
	virtual void vfn_0xd8() = 0;
	virtual void vfn_0xdc() = 0;
	virtual void vfn_0xe0() = 0;
	virtual void vfn_0xe4() = 0;
	virtual void vfn_0xe8() = 0;
	virtual void vfn_0xec() = 0;
	virtual void vfn_0xf0() = 0;
	virtual void vfn_0xf4() = 0;
	virtual void vfn_0xf8() = 0;
	virtual void vfn_0xfc() = 0;
	virtual void vfn_0x100() = 0;
	virtual void vfn_0x104() = 0;
	virtual void vfn_0x108() = 0;
	virtual void vfn_0x10c() = 0;
	virtual void vfn_0x110() = 0;
	virtual void vfn_0x114() = 0;
	virtual void vfn_0x118() = 0;
	virtual void vfn_0x11c() = 0;
	virtual void vfn_0x120() = 0;
	virtual void vfn_0x124() = 0;
	virtual void vfn_0x128() = 0;
	virtual void vfn_0x12c() = 0;
	virtual void vfn_0x130() = 0;
	virtual void vfn_0x134() = 0;
	virtual void vfn_0x138() = 0;
	virtual void vfn_0x13c() = 0;
	virtual void vfn_0x140() = 0;
	virtual void vfn_0x144() = 0;
	virtual cISC4AnimationState_006072E0 *GetAnimation() = 0;
};

struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey() : type(0), group(0), instance(0) {}
};
class cISC4AutomataManager_006072E0
{
public:
	virtual void vfn_0x00() = 0;
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual cISC4Automaton_006072E0 *CreateAutomaton(uint32_t group, const cS3DVector3_006072E0 &position, uint32_t flags, const cGZPersistResourceKey &model, int, int, int) = 0;
};
class cISC4City_006072E0
{
public:
	virtual void vfn_0x00() = 0;
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0;
	virtual void vfn_0x80() = 0;
	virtual void vfn_0x84() = 0;
	virtual void vfn_0x88() = 0;
	virtual void vfn_0x8c() = 0;
	virtual void vfn_0x90() = 0;
	virtual void vfn_0x94() = 0;
	virtual void vfn_0x98() = 0;
	virtual void vfn_0x9c() = 0;
	virtual void vfn_0xa0() = 0;
	virtual void vfn_0xa4() = 0;
	virtual void vfn_0xa8() = 0;
	virtual void vfn_0xac() = 0;
	virtual cISC4AutomataManager_006072E0 *GetPedestrianManager() = 0;
};
extern cISC4City_006072E0 *gCity_006072E0;                     // 0x00B43CEC

class cISC4PathInfo_006072E0
{
public:
	virtual void vfn_0x00() = 0;
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0;
	virtual bool HasOwnAltitude() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual const PathMap_006072E0 &GetPaths() = 0;
};
class cISC4NetworkOccupant_006072E0
{
public:
	virtual void vfn_0x00() = 0;
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0;
	virtual void vfn_0x80() = 0;
	virtual void vfn_0x84() = 0;
	virtual void vfn_0x88() = 0;
	virtual void vfn_0x8c() = 0;
	virtual void vfn_0x90() = 0;
	virtual void vfn_0x94() = 0;
	virtual void vfn_0x98() = 0;
	virtual void vfn_0x9c() = 0;
	virtual void vfn_0xa0() = 0;
	virtual void vfn_0xa4() = 0;
	virtual void vfn_0xa8() = 0;
	virtual void vfn_0xac() = 0;
	virtual void vfn_0xb0() = 0;
	virtual void vfn_0xb4() = 0;
	virtual void vfn_0xb8() = 0;
	virtual void vfn_0xbc() = 0;
	virtual void vfn_0xc0() = 0;
	virtual cISC4PathInfo_006072E0 *GetPathInfo() = 0;
	virtual void vfn_0xc8() = 0;
	virtual void vfn_0xcc() = 0;
	virtual void vfn_0xd0() = 0;
	virtual void vfn_0xd4() = 0;
	virtual void vfn_0xd8() = 0;
	virtual void vfn_0xdc() = 0;
	virtual float GetAltitude(float x, float z) = 0;
};

struct tConstructionSite_006072E0
{
	char pad_0x00[8];
	cISC4NetworkOccupant_006072E0 *occupant;          // +0x08
	char pad_0x0c[4];
	std::vector<cISC4Automaton_006072E0 *> workers;   // +0x10
};

class cSC4NetworkConstructionCrew_006072E0
{
public:
	static void __stdcall AddWorkers(tConstructionSite_006072E0 *site);
};

static const float kPathFractions[3] = { 0.25f, 0.5f, 0.75f };

#pragma code_seg(".text$006072E0")
void __stdcall cSC4NetworkConstructionCrew_006072E0::AddWorkers(tConstructionSite_006072E0 *site)
{
	if (!site->occupant)
		return;
	cISC4AutomataManager_006072E0 *automata = gCity_006072E0->GetPedestrianManager();
	std::vector<cS3DVector3_006072E0> points;
	cISC4PathInfo_006072E0 *pathInfo = site->occupant->GetPathInfo();
	if (!pathInfo)
		return;
	PathMap_006072E0 paths(pathInfo->GetPaths());
	for (PathMap_006072E0::iterator it = paths.begin(); it != paths.end(); ++it)
	{
		std::vector<cS3DVector3_006072E0> &path = it->second;
		cS3DVector3_006072E0 start = path[0];
		cS3DVector3_006072E0 end = path[path.size() - 1];
		cS3DVector3_006072E0 direction = end - start;
		for (uint32_t i = 0; i < 3; ++i)
		{
			cS3DVector3_006072E0 point = start + direction * kPathFractions[i];
			if (!pathInfo->HasOwnAltitude())
				point.y = site->occupant->GetAltitude(point.x, point.z);
			float degrees = (float)DAT_00b43e88_006072E0.Uniform(0.0, 360.0);
			float toRadians = (float)gDegreesToRadians_006072E0;
			float angle = degrees * toRadians;
			float cosine = (float)cos(angle);
			float sine = (float)sin(angle);
			cS3DVector3_006072E0 axisX(1.0f, 0.0f, 0.0f);
			cS3DVector3_006072E0 axisZ(0.0f, 0.0f, 1.0f);
			cS3DVector3_006072E0 right = axisX * cosine - axisZ * sine;
			cS3DVector3_006072E0 forward = axisX * sine + axisZ * cosine;
			cS3DVector3_006072E0 heading(Dot_006072E0(right, axisX), 0.0f, Dot_006072E0(forward, axisX));
			double distance = DAT_00b43e88_006072E0.Uniform(0.0, 2.5);
			cS3DVector3_006072E0 offset = heading * (float)distance;
			offset += point;
			points.push_back(offset);
		}
	}
	cS3DVector3_006072E0 position(gUnsetCoordinate_006072E0, gUnsetCoordinate_006072E0, gUnsetCoordinate_006072E0);
	int count = DAT_00b43e88_006072E0.Uniform(4) + 4;
	for (int i = 0; i < count && !points.empty(); ++i)
	{
		uint32_t index = DAT_00b43e88_006072E0.Uniform(points.size());
		position = points[index];
		points.erase(points.begin() + index);
		cISC4Automaton_006072E0 *created = automata->CreateAutomaton(0x4101, position, 0x3a000, cGZPersistResourceKey(), 0, 0, 0);
		if (created)
		{
			created->SetAutomataFlag(2, 0);
			cISC4Automaton_006072E0 *worker = created;        // a second pointer: its stack home is written here, after SetAutomataFlag (0060775C)
			worker->AddRef();
			cISC4AnimationState_006072E0 *animation = worker->GetAnimation();
			if (animation)
				animation->SetFrame(DAT_00b43e88_006072E0.Uniform(animation->GetFrameCount()));
			cS3DVector3_006072E0 orientation(0.0f, 0.0f, 0.0f);
			cRZRandom_006072E0 random(cRZTime_006072E0().ticks);
			cS3DVector2_006072E0 heading = RandomUnitVector_006072E0(random);
			orientation.x = heading.x;
			orientation.y = 0.0f;
			orientation.z = heading.z;
			worker->SetOrientation(orientation);
			site->workers.push_back(worker);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
