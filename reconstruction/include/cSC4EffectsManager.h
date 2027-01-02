#ifndef SC4_CSC4EFFECTSMANAGER_H
#define SC4_CSC4EFFECTSMANAGER_H
// cSC4EffectsManager (interface ID 0xC97CF5CD): creates, updates and draws the visual effects of the city. 0xDF4 bytes, created by 0x005919B0,
// constructor 0x005912B0, destructor 0x0058FA60.
//
// A class of the original: the class tables of the Mac build have it (SC4000/SC4Effects/source/SC4EffectsManager.cpp).
//   base                          vtable
//   +0x000 cISC4EffectsManager    0x00A9F264, 12 slots
//   +0x004 cISC4ViewObject3D      0x00A9F250
//   +0x008 cIGZMessageTarget2     0x00A9F240
//   +0x00C cSC4EffectMaps         0x00A9F210, with its cRZUnknown at +0x10 (0x00A9F1F8)
//   +0x094 cSC4EffectsCollection  0x00A9F198, 24 slots
// QueryInterface (0x0058D9E0) answers 1 and 0xC97CF5CD with the object itself, 0x452294AA with the message target and 0xC97CF5CE with the
// collection, and passes 0x0A5EAA1A on to effectMaps.
//
// Names of functions are those of the Mac build, except where "our name" is written. Names of members are ours: the constructor sets and the
// destructor destroys them at these offsets, and the comments name a function that shows what they hold.
#include <stddef.h>
#include <hash_map>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cIGZMessageTarget2.h"
#include "cISC43DRender.h"
#include "cISC4ComponentDescription.h"
#include "cISC4ComponentEffect.h"
#include "cISC4EffectsManager.h"
#include "cISC4ViewObject3D.h"
#include "cISC4VisualEffect.h"
#include "cISC4WeatherSimulator.h"
#include "cISTETerrain.h"
#include "cRZAutoRefCount.h"
#include "cRZCallbackTimer.h"
#include "cRZRandom.h"
#include "cRZRefCount.h"
#include "cRZUnknown.h"
#include "cS3DBox3.h"
#include "cS3DTransform.h"
#include "cS3DVector2.h"
#include "cS3DVector3.h"
#include "cSC43DRender.h"
#include "SC4DrawContext.h"
#include "SC4Rect.h"

class cIGZCommandParameterSet;
class cIGZMessage2;
class cIGZString;
class cIS3DModelInstance;
class cISC4GameDataRegistry;
class cISC4Occupant;
class cRZCmdLine;
class cSC4EffectsManager;
class cSC4EffectsParticle;
class cSC4PrimitivePool;
class cSCParticle;

// Vertex buffers of the graphics driver, interface ID 0x09CD86F9: 13 slots. Names and order: work/gx/classtables.
class cIGZGDriverVertexBufferExtension : public cIGZUnknown
{
public:
	virtual const char *GetVertexBufferName(uint32_t type) = 0;   // slot 3
	virtual uint32_t VertexBufferType(uint32_t) = 0;
	virtual uint32_t MaxVertices(uint32_t type) = 0;
	virtual uint32_t GetVertices(int32_t type, uint32_t count) = 0;
	virtual uint32_t ContinueVertices(uint32_t type, uint32_t count) = 0;
	virtual void ReleaseVertices(uint32_t type) = 0;
	virtual void DrawPrims(uint32_t type, uint32_t gdPrimType, void *runs, uint32_t runCount) = 0;
	virtual void DrawPrimsIndexed(uint32_t type, uint32_t gdPrimType, uint32_t count, uint16_t *indices) = 0;   // slot 10
	virtual void Reset() = 0;
	virtual ~cIGZGDriverVertexBufferExtension() {}
};

// ---- descriptions: what an effect looks like, read from the effects resource (0x005A51E0) ----

// Particles of an effect, 0x208 bytes, constructor 0x005B1660.
class cSC4ParticlesDescription
{
public:
	uint32_t AddRef();                 // 0x005AF940
	uint32_t Release();                // 0x005B1C80
	uint32_t field_0x00_bit0 : 4;
	uint32_t alwaysVisible : 1;        // 0x00593120 draws them without a look at the camera
	uint32_t field_0x00_bit5 : 27;
	char pad_0x04[0x08 - 0x04];
	uint8_t usesModel : 1;             // 0x00591730 makes an effect with a model
	uint8_t field_0x08_bit1 : 7;
	char pad_0x09[0xd8 - 0x09];
	float depthOffset;                 // +0xD8, 0x00593120 adds it to the depth that the effects are sorted by
	char pad_0xdc[0x1d8 - 0xdc];
	float field_0x1d8;                 // 0x00591730: not 0 takes the particles from the geometry of the model
	char pad_0x1dc[0x204 - 0x1dc];
	int refCount;                      // +0x204
};

// 0x40 bytes, constructor 0x005836A0.
class cSC4DynamicParticleDescription : public cRZRefCount
{
public:
	char pad_0x08[0x40 - 0x08];
};

// 0x64 bytes, constructor 0x00582FE0.
struct cSC4DecalDescription
{
	cSC4DecalDescription();
	cSC4DecalDescription(const cSC4DecalDescription &other);
	cSC4DecalDescription &operator=(const cSC4DecalDescription &other);   // 0x005833F0
	~cSC4DecalDescription();           // 0x00588760
	char pad_0x00[0x64];
};

// A light that colors the whole screen for a time, 0x1C bytes.
struct cSC4LightDescription
{
	cSC4LightDescription() : duration(2.0f) {}
	std::vector<cS3DVector3> colors;   // evenly spread over the duration
	std::vector<float> strengths;      // +0x0C, the same
	float duration;                    // +0x18, 0x00590540 takes one by it
};

// How the camera changes the effects, 0x1C bytes.
struct cSC4CameraParams
{
	cSC4CameraParams();                // 0x00587F30
	// The scale at a place between the first (0) and the last one (1). Our name.
	__forceinline float ScaleAt(float position) const
	{
		int last = scales.size() - 1;
		const float *values = &scales[0];
		float result;
		if (last == 0)
			result = *values;
		else
		{
			float x = (float)(unsigned)last * position;
			float biased = (x - 0.5f) + 12582912.0f;   // rounds down in the low bits
			int index = *reinterpret_cast<int *>(&biased) - 0x4b400000;
			int next = index + 1;
			if (x == (float)next)
				index = next;
			float fraction = x - (float)(unsigned)index;
			if (fraction > 0.0f)
				result = (values[index + 1] - values[index]) * fraction + values[index];
			else
				result = values[index];
		}
		return result;
	}

	std::vector<float> scales;         // one for each zoom level: 0x00593BE0 takes the value at a quarter of the level
	int field_0x0c, field_0x10;
	float field_0x14, field_0x18;
};

// A message that starts an effect, 0x10 bytes.
struct cSC4MessageTriggerDescription
{
	uint32_t messageID;
	std::string effectName;            // +0x04
};

// An effect: its components and the events at its start, 0x38 bytes, destructor 0x0058BE50.
struct cSC4EffectDescription
{
	// One component, 0x6C bytes.
	struct cDescriptionRec
	{
		bool IsChained() const { return chained; }
		bool ContainsLOD(int lod) const { return lodMin <= lod && lod < lodMax; }

		std::string name;              // of the effect that type 2 starts
		int type;                      // +0x0C: 0 particles, 1 decal, 2 effect, 3 to 15 other components, 16 dynamic particles (0x00591730)
		uint32_t ignoreAtEnd : 1;      // +0x10, 0x00591730 copies it to the component, where 0x005BFD70 reads it
		uint32_t chained : 1;          // part of a chain: takes over the particles that end in the chained component before it (0x00591730)
		uint32_t field_0x10_bit2 : 30;
		cS3DTransform transform;       // +0x14
		uint8_t lodMin, lodMax;        // +0x4C, the levels of detail that show it
		uint16_t count;                // +0x4E
		uint16_t delay;                // +0x50, between two of the count
		float emitScale[2];            // +0x54, the option "emitScale" (0x005989D0): the first value at lodMin, the second at lodMax - 1 (0x0058DC50)
		float sizeScale[2];            // +0x5C, the option "sizeScale", used in the same way
		uint16_t group;                // +0x64, components of one group are alternatives
		uint16_t probability;          // +0x66, in parts of 0x10000
		int index;                     // +0x68, in the descriptions of the type
	};
	// A screen shake, a flash or a tint that starts with the effect, 0x18 bytes.
	struct cEventRec
	{
		enum { kShake = 0, kPositioned = 1, kFlash = 2, kTint = 3 };
		bool Has(int flag) const { return ((flags >> flag) & 1) != 0; }

		uint32_t flags;
		std::string name;              // +0x04
		float radius;                  // +0x10, of a flash with a position
		int index;                     // +0x14, in the shakes or lights
	};

	uint32_t flags;
	int priority;                      // the highest one up to effectPriorityLevel is used (0x0058F5A0)
	std::vector<cDescriptionRec> components;   // +0x08
	std::vector<cEventRec> events;     // +0x14
	uint32_t startMessage[3];          // +0x20, type and data, sent by 0x005BE920
	std::string followingEffect;       // +0x2C, StopAncilliary() starts it. Our name
};

// ---- effects that run ----

// What all particle effects read, held by the manager.
struct cSC4GlobalEffectParams
{
	// unset: the value for the parts of a vector that is not set yet. UnsetVector3() stands in the source of the constructor of the manager, 0x005912B0.
	template <class cUnset> explicit cSC4GlobalEffectParams(const cUnset &unset) : particleDensity(1.0f), particleScale(1.0f), wind(UnsetVector3(unset)) {}
	float particleDensity;             // the render property of this name; 0x00593120 lowers it when there are too many particles
	float particleScale;               // the render property of this name
	cS3DVector3 wind;                  // +0x08
	cSC4CameraParams camera;           // +0x14
	float cameraScale;                 // +0x30, the value of camera at the present zoom level
	float particleSizeThreshold;       // the render property of this name, in units of the world
};

// 0x00A9EE78, 0x124 bytes, constructor 0x00583190.
class cSC4DecalEffect : public cISC4ComponentEffect
{
public:
	cSC4DecalEffect();
	bool Init();                       // 0x00581F80
	void Shutdown();                   // 0x00581F10
	void SetDescription(const cSC4DecalDescription &description);   // 0x00583480
	virtual void Start(int32_t transition);
	virtual void Stop(int32_t transition);
	virtual bool IsStarted() const;
	virtual void SetTransforms(const cS3DTransform &localTransform, const cS3DTransform &parentTransform);
	virtual void ApplyEffect(float time);
	virtual bool SetFloatParams(int32_t paramType, const float *data, int32_t dataCount);
	virtual bool SetVoidParams(int32_t paramType, void **data, int32_t dataCount);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Update(float elapsed);   // 0x00582920
	int refCount;                      // +0x04
	char pad_0x08[0x124 - 0x08];
};

// Counts the particles of an effect and runs them (table 0x00AA0F48).
class cSCParticleSimulatorBase : public cIGZUnknown
{
public:
	cSCParticleSimulatorBase();        // 0x005B9F00
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual ~cSCParticleSimulatorBase();
	virtual bool Init();
	virtual bool Shutdown();           // slot 5
	virtual bool Start();
	virtual bool IsStarted() const;
	virtual bool Stop(bool delayed, bool atOnceIfEmpty);
	virtual bool IsInDelayedStop();
	virtual void FinalRelease();       // slot 10
	virtual void AddParticle(cSCParticle *particle);
	virtual void RemoveParticle(cSCParticle *particle);
	virtual void *GetParticles();
	virtual uint32_t RefCount();
	virtual cSCParticle *CreateParticle();   // slot 15
	virtual void DestroyParticle(cSCParticle *particle);

	bool initialized, started;         // +0x04
	uint32_t refCount;                 // +0x08
	bool stopping, field_0x0d;
	void *particles;                   // +0x10, the list
	uint32_t particleCount;            // +0x14
};

// Particles that are flat pictures, 0x220 bytes, constructor 0x005B2B50, tables 0x00AA0EA0 and 0x00AA0E58.
class cSC4ParticlesEffect : public cISC4ComponentEffect, public cSCParticleSimulatorBase
{
public:
	cSC4ParticlesEffect();
	void SuppressEmission();           // 0x005B2230
	void SetVertexBufferExtension(cIGZGDriverVertexBufferExtension *extension);   // 0x005B26B0
	cS3DBox3 BoundingBox() const;      // 0x005B26F0
	virtual void Start(int32_t transition);
	virtual void Stop(int32_t transition);
	virtual bool IsStarted() const;
	virtual void SetTransforms(const cS3DTransform &localTransform, const cS3DTransform &parentTransform);
	virtual void ApplyEffect(float time);
	virtual bool SetFloatParams(int32_t paramType, const float *data, int32_t dataCount);
	virtual bool SetVoidParams(int32_t paramType, void **data, int32_t dataCount);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Update(float elapsed, SC4DrawContext *context);   // slot 9
	virtual void SetDescription(cSC4ParticlesDescription *description);
	virtual void SetModel(cIS3DModelInstance *model);
	virtual void SetTarget(const cS3DVector3 &target);
	virtual void SetGlobalParams(const cSC4GlobalEffectParams *params);
	virtual void PrepareForRendering(SC4DrawContext *context);
	virtual void GenerateNewParticles();   // slot 15
	virtual void SetPrimitivePoolFormat(cSC4PrimitivePool *pool);
	virtual void RenderActiveParticlesVB(SC4DrawContext *context);
	virtual void RenderActiveParticles(SC4DrawContext *context);
	virtual void UpdateActiveParticles();
	virtual void UpdateParticlePhysics(cSC4EffectsParticle *particle, float elapsed);   // slot 20
	virtual bool Init();               // of the second base, like the next
	virtual bool Shutdown();
	virtual cSCParticle *CreateParticle();
	virtual void DestroyParticle(cSCParticle *particle);

	char pad_0x1c[0x24 - 0x1c];
	cSC4ParticlesDescription *description;   // +0x24
	char pad_0x28[0x194 - 0x28];
	cS3DVector3 position;              // +0x194, 0x00593120 sorts the effects by it
	cS3DVector3 boundsMin, boundsMax;  // +0x1A0
	char pad_0x1b8[0x220 - 0x1b8];
};

// Particles that are models, 0x280 bytes, constructor 0x005AC510, tables 0x00AA0C58 and 0x00AA0C10.
class cSC4ModelBasedParticlesEffect : public cSC4ParticlesEffect
{
public:
	cSC4ModelBasedParticlesEffect();
	void SetChainSystem(cSC4ModelBasedParticlesEffect *system);   // 0x005AC1C0, system gets the particles that end here
	virtual void SetModel(cIS3DModelInstance *model);   // slot 11, 0x005AC890
	virtual void SetModelByID(uint32_t modelID);   // slot 21, 0x005AC610. SetModel(unsigned int) in the Mac build, this name is ours
	char pad_0x220[0x280 - 0x220];
};

// Particles from the surface of a model, 0x280 bytes, constructor 0x005A8ED0, tables 0x00AA0B88 and 0x00AA0B40.
class cSC4GeometrySourcedParticlesEffect : public cSC4ParticlesEffect
{
public:
	cSC4GeometrySourcedParticlesEffect();
	char pad_0x220[0x280 - 0x220];
};

// Particles that bounce on the ground (0x00585520), 0xA0 bytes, constructor 0x00583E40, tables 0x00A9EEF0 and 0x00A9EED8.
class cSC4DynamicParticleEffect : public cISC4ComponentEffect, public cRZRefCount
{
public:
	cSC4DynamicParticleEffect();
	virtual void Start(int32_t transition);
	virtual void Stop(int32_t transition);
	virtual bool IsStarted() const;
	virtual void SetTransforms(const cS3DTransform &localTransform, const cS3DTransform &parentTransform);
	virtual void ApplyEffect(float time);
	virtual bool SetFloatParams(int32_t paramType, const float *data, int32_t dataCount);
	virtual bool SetVoidParams(int32_t paramType, void **data, int32_t dataCount);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();               // slot 9
	virtual void Shutdown();
	virtual void SetModel(cIS3DModelInstance *model);   // slot 12
	virtual void SetModel(uint32_t modelID);   // slot 11
	virtual void SetTarget(const cS3DVector3 &target);
	virtual void SetGlobalParams(const cSC4GlobalEffectParams *params);
	virtual void SetDescription(cSC4DynamicParticleDescription *description);   // slot 15
	char pad_0x0c[0xa0 - 0x0c];
};

// An effect with all its components, 0x14C bytes, constructor 0x005C0150. An effect can be a component of another one.
class cSC4VisualEffect : public cISC4VisualEffect, public cISC4ComponentEffect
{
public:
	// A component that runs, 0x44 bytes.
	struct cComponentRec
	{
		enum { kCreatedByDescription = 2, kIgnoreAtEnd = 4 };
		cComponentRec();               // 0x0058E3E0
		cComponentRec(const cComponentRec &other);   // 0x0058E020
		cComponentRec &operator=(const cComponentRec &other);   // 0x0058DBA0
		cS3DTransform transform;
		cRZAutoRefCount<cISC4ComponentEffect> effect;   // +0x38
		int description;               // +0x3C, its index in the components of the description, -1 when AddComponentEffect() added it
		uint32_t flags;                // +0x40
	};
	// The values of one parameter, which ApplyParams() gives to the components.
	struct cParamRec { uint16_t first, count; };   // our name

	cSC4VisualEffect();
	void Shutdown();                   // 0x005BE8F0
	void SetDescription(const cSC4EffectDescription &description);   // 0x005BFF80
	void ApplyParams();                // 0x005BFCD0
	bool CheckIfStopped();             // 0x005BFD70
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Start(int32_t transition);
	virtual void Stop(int32_t transition);
	virtual bool IsStarted() const;
	virtual bool IsStopping() const;
	virtual void SetEffectTransform(const cS3DTransform &transform);
	virtual void SetSourceTransform(const cS3DTransform &transform);
	virtual bool SetModelFromOccupant(cISC4Occupant *occupant);
	virtual void SetFinishNotifyMessage(uint32_t messageType, uint32_t messageData);
	virtual bool SetVectorParams(int32_t paramType, const cS3DVector3 *data, int32_t dataCount);
	virtual bool SetFloatParams(int32_t paramType, const float *data, int32_t dataCount);
	virtual bool SetVoidParams(int32_t paramType, void **data, int32_t dataCount);
	virtual void GetEffectTransform(cS3DTransform &transform);
	virtual void GetSourceTransform(cS3DTransform &transform);
	virtual bool AddComponentEffect(cISC4ComponentEffect *effect, cS3DTransform *localTransform);
	virtual bool CheckEffectFlag(int32_t flag) const;
	virtual void SetTransforms(const cS3DTransform &localTransform, const cS3DTransform &parentTransform);   // of the second base, like the next
	virtual void ApplyEffect(float time);

	uint32_t refCount;                 // +0x08, 1: only the manager holds the effect
	std::string name;                  // +0x0C
	uint32_t group, instance;          // +0x18, the key that it was made by
	int description;                   // +0x20, its index in the effects of the collection or -1
	bool started, stopping;            // +0x24
	uint32_t flags;                    // +0x28, of the description
	uint32_t finishMessage[2];         // +0x2C, type and data, sent when the effect has stopped (0x005BFD70)
	cS3DTransform effectTransform;         // +0x34
	cS3DTransform sourceTransform;         // +0x6C
	cS3DTransform transform_0xa4;      // 0x005919D0 gives it to the components as the transform of the parent
	cS3DTransform transform_0xdc;      // and this one, with their own, as the local transform
	std::vector<cComponentRec> components;   // +0x114
	uint32_t startMessage[3];          // +0x120, of the description
	std::vector<cParamRec> params;     // +0x12C
	std::vector<float> paramValues;    // +0x138
	int shakeID;                       // +0x144, of the screen shake that it started
	cRZAutoRefCount<cSC4EffectsManager> manager;   // +0x148
};

// ---- bases of the manager ----

// Heights above the terrain, such as those of buildings. 0x00586030 adds them to the height of the terrain. Particles and aircraft read them. Interface 0x0A5EAA1A, table 0x00A9EFB4.
class cISC4EffectMaps : public cIGZUnknown
{
public:
	virtual uint32_t MapCount() const = 0;   // slot 3
	virtual uint32_t MapVertsX() const = 0;
	virtual uint32_t MapVertsZ() const = 0;
	virtual float MapLerpedHeight(uint32_t map, float x, float z) const = 0;
	virtual float MapVertexHeight(uint32_t map, uint32_t x, uint32_t z) const = 0;
	virtual cS3DVector3 MapLerpedNormal(uint32_t map, float x, float z) const = 0;   // slot 8
};

// 0x88 bytes, constructor 0x00586890, destructor 0x00586900.
class cSC4EffectMaps : public cISC4EffectMaps, public cRZUnknown
{
public:
	cSC4EffectMaps();
	~cSC4EffectMaps();
	bool Init();                       // 0x005869C0
	bool Shutdown();                   // 0x00586990
	void ClearMaps();                  // 0x00586700
	void DrawTerrainMaps(SC4DrawContext *context);   // 0x00586720
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t MapCount() const;
	virtual uint32_t MapVertsX() const;
	virtual uint32_t MapVertsZ() const;
	virtual float MapLerpedHeight(uint32_t map, float x, float z) const;
	virtual float MapVertexHeight(uint32_t map, uint32_t x, uint32_t z) const;   // always reads the first map
	virtual cS3DVector3 MapLerpedNormal(uint32_t map, float x, float z) const;
	virtual void AddRectToMap(uint32_t map, const SC4Rect<int32_t> &vertices, float height, uint32_t falloff);   // slot 9, falloff: rings around it
	virtual void SetValueAboveTerrain(uint32_t map, const SC4Rect<int32_t> &vertices, float height, uint32_t falloff);
	virtual void ResetValueToTerrain(uint32_t map, const SC4Rect<int32_t> &vertices);

	cRZAutoRefCount<cISTETerrain> terrain;   // +0x0C
	// A level from the terrain (0x005869C0). Where the terrain is lower, 0x00586030 counts the height from 50 below this level, but never returns less
	// than the terrain.
	float field_0x10;
	std::vector<std::vector<float> > maps;   // +0x14, the height above the terrain at each vertex
	char pad_0x20[0x28 - 0x20];
	uint32_t vertexCountX, vertexCountZ;   // +0x28
	char pad_0x30[0x88 - 0x30];
};

// The descriptions of all effects by their names, 0x118 bytes, table 0x00A9F040, constructor 0x0058C580, destructor 0x0058C6E0. The resource of
// the effects file (0x005A4CC0) has it as a base too. Its interface is cISC4EffectsCollection (0xC97CF5CE) with the same slots.
// The maps are of the type of the two functions that look for all entries of a name (0x0058F5A0, 0x005900A0); the functions that read one entry
// fit hash_map as well.
class cSC4EffectsCollection : public cIGZUnknown
{
public:
	struct cEffectKey
	{
		cEffectKey(uint32_t newGroup, uint32_t newInstance) : group(newGroup), instance(newInstance) {}
		bool operator==(const cEffectKey &other) const { return group == other.group && instance == other.instance; }
		uint32_t group, instance;
	};
	struct cEffectKeyHash { size_t operator()(const cEffectKey &key) const { return key.instance ^ key.group; } };   // our name
	// An effect that has a number too, 0x14 bytes. Our name.
	struct cEffectBinding
	{
		std::string name;
		cEffectKey key;                // +0x0C
	};
	typedef std::hash_multimap<std::string, int> cNameMap;   // our name; the index in the vector beside it
	// The descriptions of one type of component. Our name.
	struct cComponentGroup
	{
		cNameMap names;
		std::vector<cRZAutoRefCount<cISC4ComponentDescription> > descriptions;   // +0x14
	};

	cSC4EffectsCollection();
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void BeginCollection();    // slot 3
	virtual void EndCollection();      // 0x00407990
	virtual void AddEffectDescription(const char *name, const cSC4EffectDescription &description);
	virtual bool GetEffectDescription(const char *name, cSC4EffectDescription *description);
	virtual void AddParticleDescription(const char *name, const cSC4ParticlesDescription &description);
	virtual bool GetParticleDescription(const char *name, cSC4ParticlesDescription *description);
	virtual void AddDynamicParticleDescription(const char *name, const cSC4DynamicParticleDescription &description);
	virtual bool GetDynamicParticleDescription(const char *name, cSC4DynamicParticleDescription *description);   // slot 10
	virtual void AddDecalDescription(const char *name, const cSC4DecalDescription &description);
	virtual bool GetDecalDescription(const char *name, cSC4DecalDescription *description);
	virtual void AddShakeDescription(const char *name, const cSC4ShakeDescription &description);
	virtual bool GetShakeDescription(const char *name, cSC4ShakeDescription *description);
	virtual void AddLightDescription(const char *name, const cSC4LightDescription &description);   // slot 15
	virtual bool GetLightDescription(const char *name, cSC4LightDescription *description);
	virtual int AddComponentDescription(const char *name, cISC4ComponentDescription *description);   // returns its index
	virtual bool GetComponentDescription(const char *name, uint32_t type, cISC4ComponentDescription **description);
	virtual void SetCameraParams(const cSC4CameraParams &params);
	virtual void AddEffectBinding(const char *name, uint32_t group, uint32_t instance);   // slot 20
	virtual void AddMessageTrigger(const cSC4MessageTriggerDescription &trigger);
	virtual bool UpdateEffectPriority(const char *name, uint32_t priority, const char *);
	virtual ~cSC4EffectsCollection();  // slot 23

	// offsets in the collection, in brackets in the manager
	cNameMap effectNames;              // +0x004 [0x098]
	std::vector<cSC4EffectDescription> effects;   // +0x018 [0x0AC]
	cNameMap particleNames;            // +0x024 [0x0B8]
	std::vector<cRZAutoRefCount<cSC4ParticlesDescription> > particles;   // +0x038 [0x0CC]
	cNameMap dynamicParticleNames;     // +0x044 [0x0D8]
	std::vector<cRZAutoRefCount<cSC4DynamicParticleDescription> > dynamicParticles;   // +0x058 [0x0EC]
	cNameMap decalNames;               // +0x064 [0x0F8]
	std::vector<cSC4DecalDescription> decals;   // +0x078 [0x10C]
	cNameMap shakeNames;               // +0x084 [0x118]
	std::vector<cSC4ShakeDescription> shakes;   // +0x098 [0x12C]
	cNameMap lightNames;               // +0x0A4 [0x138]
	std::vector<cSC4LightDescription> lights;   // +0x0B8 [0x14C]
	std::vector<cComponentGroup> componentGroups;   // +0x0C4 [0x158], of the types 3 to 15
	bool hasCameraParams;              // +0x0D0 [0x164]
	cSC4CameraParams cameraParams;     // +0x0D4 [0x168]
	std::vector<cEffectBinding> effectBindings;   // +0x0F0 [0x184]
	std::vector<cSC4MessageTriggerDescription> messageTriggers;   // +0x0FC [0x190]
	bool field_0x108;                  // [0x19C]
	std::string keyName;               // +0x10C [0x1A0], the name in small letters while a function looks for it
};

// ---- what the manager reads the effect files with ----

namespace nSCRes
{
	// Runs the commands of a script, class cCommandParser of the Mac build. cIGZUnknown is a virtual base.
	class cICommandParser : public virtual cIGZUnknown
	{
	};

	// Reads the files and passes them to a command parser: class ID 0x5CF9459A, interface ID 0x1CF94583. Names and order of the functions: cFileParser of
	// the Mac build; 0x0058E4E0, 0x00592A10 and 0x00593D00 call the slots 8, 10 and 14. The name of the interface is ours.
	class cIFileParser : public cIGZUnknown
	{
	public:
		virtual bool Init() = 0;       // slot 3
		virtual bool Shutdown() = 0;
		virtual void SetParser(cICommandParser *parser) = 0;
		virtual void AddInputFilePath(const char *path, uint16_t) = 0;
		virtual bool ParseFiles() = 0;   // slot 8
		virtual bool ParseFiles(int, int) = 0;   // slot 7
		virtual void SetParseFilesModified(bool parse) = 0;
		virtual const char *ErrorString() const = 0;   // slot 10
		virtual cICommandParser *Parser() const = 0;
		virtual int NumInputFiles() const = 0;
		virtual const char *InputFilePath(int index) const = 0;
		virtual bool ParseFilesModified() const = 0;   // slot 14
	};
}

// What cSC4EffectsParser adds to a command parser: class ID 0xA956AD14, interface ID 0x6956BABC, table 0x00AA04E0.
class cISC4EffectsParser : public virtual nSCRes::cICommandParser
{
public:
	virtual void SetManager(cISC4EffectsManager *manager) = 0;
	virtual void EnableResourceSaving() = 0;
	virtual void StartTestEffects() = 0;
};

// ---- the manager ----

class cSC4EffectsManager : public cISC4EffectsManager, public cISC4ViewObject3D, public cIGZMessageTarget2, public cSC4EffectMaps, public cSC4EffectsCollection
{
public:
	// A particle effect with its depth, by which Update() sorts them.
	struct tDrawPair                   // after tDrawPairSort of the Mac build
	{
		tDrawPair() {}
		tDrawPair(float newDepth, cSC4ParticlesEffect *newEffect) : depth(newDepth), effect(newEffect) {}
		tDrawPair(const tDrawPair &other) : depth(other.depth), effect(other.effect) {}
		float depth;
		cSC4ParticlesEffect *effect;
	};

	cSC4EffectsManager();
	~cSC4EffectsManager();

	// cIGZUnknown
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();         // 0x0058D840
	virtual uint32_t Release();        // 0x008CD450
	// cISC4EffectsManager
	virtual bool Init();               // 0x00594A30
	virtual bool Shutdown();           // 0x00595060
	virtual bool HasVisualEffect(const char *name);   // 0x005916C0
	virtual bool CreateVisualEffect(const char *name, cISC4VisualEffect **effect);   // 0x005939B0
	virtual bool CreateVisualEffect(uint32_t group, uint32_t instance, cISC4VisualEffect **effect);   // 0x00593AE0
	virtual void GetStatsString(cIGZString &stats);   // 0x0058DA90
	virtual cISC4EffectMaps *GetEffectMaps();   // 0x0058FD40
	virtual float GetTallestBuildingAltitude();   // 0x0058FD50
	virtual void FinalRelease();       // 0x0058D850
	// cISC4ViewObject3D
	virtual bool Update(SC4DrawContext *context);   // 0x00593120
	virtual bool Pick(const cS3DVector3 &origin, const cS3DVector3 &direction, SC4DrawContext *context, float *hit);
	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x00594120
	// cSC4EffectsCollection
	virtual void BeginCollection();    // 0x0058F690
	virtual void EndCollection();      // 0x005900A0

	void CreateFlashMaterials();       // 0x0058D870
	void LoadAllEffects();             // 0x005945B0
	void ParseEffectsFiles();          // 0x0058E4E0
	static bool sCreateEffect(void *state, cIGZCommandParameterSet *arguments, cIGZCommandParameterSet *results, cISC4GameDataRegistry *registry);   // 0x0058F720

	void DoAnimationTick(uint32_t microseconds);   // 0x0058E580
	void DoZoomChanged(int newZoom);   // 0x00593BE0
	void DoRotationChanged();          // 0x0058E4A0
	void DoEffectsTick();              // 0x00593D00
	void DoRenderPropertiesChanged();  // 0x00593E10
	void DoOccupantInserted(cISC4Occupant *occupant);   // 0x0058E720
	void DoOccupantRemoved(cISC4Occupant *occupant);   // 0x00590380
	bool DoSnowCheat(cRZCmdLine &arguments);   // 0x0058F160
	bool DoEffectCheat(cRZCmdLine &arguments);   // 0x00592A10

	void UpdateSnowline();             // 0x0058DD30
	void SetSnowlineState(bool visible);   // 0x0058E800
	cS3DVector3 SurfacePointTo3D(const cS3DVector2 &point);   // 0x0058DE30, our name

	void UpdateActiveVisualEffects();  // 0x00593B90
	void UpdateVisualEffect(cSC4VisualEffect *effect, bool isNew);   // 0x005919D0
	void ActivateNewVisualEffects();   // 0x005921B0
	void DeactivateUnusedVisualEffects();   // 0x005922A0
	void KillOrphanedEffects();        // 0x0058DCE0
	int FindEffectDesc(const std::string &name);   // 0x0058F5A0, our name
	int FindEffectDesc(cEffectKey key);   // 0x0058F2E0, our name
	void CreateComponentFromDescription(const cSC4EffectDescription::cDescriptionRec &description, cSC4VisualEffect::cComponentRec *component,
		cSC4ModelBasedParticlesEffect **chain);   // 0x00591730
	void UpdateLODScale(const cSC4EffectDescription::cDescriptionRec &description, cSC4VisualEffect::cComponentRec *component);   // 0x0058DC50

	cSC4VisualEffect *NewVisualEffect();   // 0x00590A60
	cSC4DecalEffect *NewDecalEffect();   // 0x00591160
	cSC4ParticlesEffect *NewParticlesEffect();   // 0x00590BC0
	cSC4DynamicParticleEffect *NewDynamicParticleEffect();   // 0x00591000
	cSC4ModelBasedParticlesEffect *NewModelBasedParticlesEffect();   // 0x00590D40
	cSC4GeometrySourcedParticlesEffect *NewGeometrySourcedParticlesEffect();   // 0x00590EA0

	void StartAncilliary(cSC4VisualEffect *effect);   // 0x005908A0, the events of its description
	void StopAncilliary(cSC4VisualEffect *effect);   // 0x0058E340
	void StartScreenFlash(const cSC4LightDescription &light, const cS3DVector2 *position, float radius);   // 0x00590540
	void StartLightingTint(const cSC4LightDescription &light);   // 0x0058FE70
	void DrawScreenFlashes(SC4DrawContext *context, float elapsed);   // 0x0058E870
	void UpdateLightingTint(float elapsed);   // 0x0058EC40

	bool initialized;                  // +0x1AC
	bool cityRunning;                  // +0x1AD, set by the message 0xAB96B05F; before it UpdateActiveVisualEffects() does nothing
	bool cityClosing;                  // +0x1AE, set by the message 0x26D31EC2; after it the effect maps do not change
	uint32_t refCount;                 // +0x1B0
	bool updating;                     // +0x1B4, while the active effects change ActivateNewVisualEffects() does nothing
	uint32_t pendingTicks;             // +0x1B8, microseconds of animation time since the last Update()
	float pendingTime;                 // +0x1BC, the same in seconds
	cRZRandomSuper random;             // +0x1C0
	cRZAutoRefCount<cISC4WeatherSimulator> weather;   // +0xB88
	bool reloading;                    // +0xB8C, UpdateVisualEffect() makes all components again
	uint32_t effectPriorityLevel;      // +0xB90, a render property; the highest priority of a description that is used
	// The effects stay in the first vector of their kind for good. The other vectors hold indices: of the effects that run and of those that can be
	// used again. The new ones are those that CreateVisualEffect() made since the last Update().
	std::vector<cRZAutoRefCount<cSC4VisualEffect> > visualEffects;   // +0xB94
	std::vector<unsigned long> newVisualEffects;   // +0xBA0
	std::vector<unsigned long> activeVisualEffects;   // +0xBAC
	std::vector<unsigned long> unusedVisualEffects;   // +0xBB8
	std::vector<cRZAutoRefCount<cSC4DecalEffect> > decalEffects;   // +0xBC4
	std::vector<unsigned long> activeDecalEffects, unusedDecalEffects;
	std::vector<cRZAutoRefCount<cSC4ParticlesEffect> > particlesEffects;   // +0xBE8
	std::vector<unsigned long> activeParticlesEffects, unusedParticlesEffects;
	std::vector<cRZAutoRefCount<cSC4DynamicParticleEffect> > dynamicParticleEffects;   // +0xC0C
	std::vector<unsigned long> activeDynamicParticleEffects, unusedDynamicParticleEffects;
	std::vector<cRZAutoRefCount<cSC4ModelBasedParticlesEffect> > modelBasedParticlesEffects;   // +0xC30
	std::vector<unsigned long> activeModelBasedParticlesEffects, unusedModelBasedParticlesEffects;
	std::vector<cRZAutoRefCount<cSC4GeometrySourcedParticlesEffect> > geometrySourcedParticlesEffects;   // +0xC54
	std::vector<unsigned long> activeGeometrySourcedParticlesEffects, unusedGeometrySourcedParticlesEffects;
	cRZAutoRefCount<nSCRes::cIFileParser> fileParser;   // +0xC78
	cRZAutoRefCount<cISC4EffectsParser> effectsParser;   // +0xC7C
	int zoom;                          // +0xC80
	int lod;                           // +0xC84, zoom level - lodBias + 1, at least 1
	int previousLOD;                   // +0xC88
	int lodBias;                       // +0xC8C, the render property kParticleLODOffset
	uint32_t particleCount;            // +0xC90
	uint32_t playingEffectCount;       // +0xC94
	uint32_t visibleEffectCount;       // +0xC98
	uint32_t visibleDecalCount;        // +0xC9C
	cSC4GlobalEffectParams globalParams;   // +0xCA0
	cRZCallbackTimer effectsTimer;     // +0xCD8, sends the message 0x697D01ED (0x0058D9A0)
	std::hash_map<cEffectKey, int, cEffectKeyHash> effectsByKey;   // +0xD00, index of the effect
	std::hash_map<uint32_t, int> triggersByMessage;   // +0xD14, index in messageTriggers; operator[] is 0x004F8D30
	cSC4LightDescription flash;        // +0xD28
	float flashTime;                   // +0xD44, 0 at the start and 1 at the end
	float flashRate;                   // +0xD48, 1 / duration, 0 when no flash runs
	bool flashHasPosition;             // +0xD4C
	cS3DVector2 flashPosition;         // +0xD50
	float flashRadius;                 // +0xD58
	cSC4PackedRenderState flashMaterial;   // +0xD5C
	cSC4PackedRenderState darkFlashMaterial;   // +0xD64, for a negative strength
	cSC4LightDescription tint;         // +0xD6C
	float tintTime;                    // +0xD88
	float tintRate;                    // +0xD8C
	cRZAutoRefCount<cISC4VisualEffect> atmosphericEffect;   // +0xD90
	cRZAutoRefCount<cISC4VisualEffect> waterEffect;   // +0xD94
	cRZAutoRefCount<cSC4EffectMaps> effectMaps;   // +0xD98
	bool showMaps;                     // +0xD9C, a cheat
	float tallestBuildingAltitude;     // +0xDA0, the highest top of an occupant in effectMaps, mostly buildings (0x0058E720)
	std::vector<tDrawPair> drawList;   // +0xDA4
	std::vector<cSC4ParticlesEffect *> hiddenEffects;   // +0xDB0, outside the picture
	int snowlineID;                    // +0xDBC, the height map 0x07F94207 that the terrain view draws as an overlay, or -1
	float snowline;                    // +0xDC0
	float winterSnowline;              // +0xDC4, the height in the middle of winter: on 1 January, or half a year later in the southern hemisphere (0x0058DD30)
	float summerSnowline;              // +0xDC8
	float snowlineWidth;               // +0xDCC
	std::vector<cRZAutoRefCount<cISC4VisualEffect> > cheatEffects;   // +0xDD0
	bool field_0xddc;                  // changed by the cheat "HeapCheck" (0x4921FF8F)
	cRZAutoRefCount<cISC43DRender> renderer;   // +0xDE0
	cS3DVector2 cityCenter;            // +0xDE4
	cRZAutoRefCount<cIGZGDriverVertexBufferExtension> vertexBufferExtension;   // +0xDEC
	uint32_t field_0xdf0;
};

cSC4EffectsManager *GZCOM_CreatecSC4EffectsManager();   // 0x005919B0
void EffectsTickCallback(void *arg);   // 0x0058D9A0, our name

// The layout is checked here, because the members of the class are public.
typedef char cSC4EffectsManagerLayout[(
	sizeof(cSC4ParticlesDescription) == 0x208 && sizeof(cSC4EffectDescription) == 0x38 && sizeof(cSC4EffectDescription::cDescriptionRec) == 0x6c
	&& sizeof(cSC4EffectDescription::cEventRec) == 0x18 && sizeof(cSC4LightDescription) == 0x1c && sizeof(cSC4CameraParams) == 0x1c
	&& sizeof(cSC4ParticlesEffect) == 0x220 && offsetof(cSC4ParticlesEffect, boundsMin) == 0x1a0 && sizeof(cSC4ModelBasedParticlesEffect) == 0x280
	&& sizeof(cSC4DynamicParticleEffect) == 0xa0 && sizeof(cSC4DecalEffect) == 0x124
	&& sizeof(cSC4VisualEffect) == 0x14c && offsetof(cSC4VisualEffect, components) == 0x114
	&& sizeof(cSC4EffectMaps) == 0x88 && sizeof(cSC4EffectsCollection) == 0x118
	&& offsetof(cSC4EffectsManager, initialized) == 0x1ac && offsetof(cSC4EffectsManager, weather) == 0xb88
	&& offsetof(cSC4EffectsManager, fileParser) == 0xc78 && offsetof(cSC4EffectsManager, effectsTimer) == 0xcd8
	&& offsetof(cSC4EffectsManager, effectMaps) == 0xd98 && sizeof(cSC4EffectsManager) == 0xdf4) ? 1 : -1];
#endif
