#ifndef SC4_CSC4AUTOMATON_H
#define SC4_CSC4AUTOMATON_H
// cSC4Automaton (0x1e4 bytes): base of everything that moves by itself in the city: vehicles, pedestrians, aircraft, watercraft.
// SC4000/SC4Automata/source/SC4Automata.cpp in the Mac builds, which give the names of the functions and of most types.
// Order of the virtual functions: class tables 0x00A95AC0 (129 slots), 0x00A95A38, 0x00A95A1C, 0x00A959B8, 0x00A959A0 and 0x00A95990.
// Names of the fields are ours. They are shown by the constructor (0x005140A0), the destructor (0x00513E60) and the functions named beside them.
#include <stddef.h>
#include <list>
#include <vector>
#include "cGZPersistResourceKey.h"
#include "cIGZMessageTarget2.h"
#include "cIS3DModelInstance.h"
#include "cISC4AutomataController.h"
#include "cISC4Automaton.h"
#include "cRZAutoRefCount.h"
#include "cS3DBox3.h"
#include "cS3DVector3.h"
#include "cSC4Occupant.h"

class cIGZCommandParameterSet;
class cISC4GameDataRegistry;
class cISC4LightingManager;
class cISC4NetworkOccupant;
class cISC4VisualEffect;
class cSC4DynamicParticle;
class cSC4DynamicParticleSystem;
class cSC4TrafficEffect;
class cSC4AutomataManager;
class cSC4Automaton;
class cSC4OccupantGroupTemplate;

// cIS3DModelInstanceAnimated (IID 0xA818EDD8): the class table 0x00ABD088 has 21 slots of its own. Slots named after
// their offset are placeholders: their arguments and results are not declared. The meaning of the number that four of the others return is open.
// cIS3DModelInstance is a virtual base: its table is found through the second pointer of the object.
class cIS3DModelInstanceAnimated : public virtual cIS3DModelInstance
{
public:
	virtual cIS3DModelInstance *AsModelInstance() = 0;   // 0x007FAF40, name is ours
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual int32_t SetZoomAndRotation(int32_t zoom, int32_t rotation) = 0;   // 0x007FC0A0
	virtual void vfn_0x24() = 0;
	virtual int32_t SetFrame(int32_t frame) = 0;   // 0x007FDAF0
	virtual int32_t GetFrame() = 0;   // 0x007FAF90, name is ours
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual int32_t SetAutoFrameRate(float rate) = 0;   // 0x007FC170
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual int32_t SetOpacity(bool translucent, float opacity) = 0;   // 0x007FB340 in the class table 0x00ABD220 of the sprite
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
};

// cS3DModelProcessor (0x40 bytes): lights a model. Its fields are not needed here.
class cS3DModelProcessor
{
public:
	cS3DModelProcessor();   // 0x00803060
	~cS3DModelProcessor();   // 0x008030A0
	bool SetModel(cIS3DModelInstance *model);   // 0x008038D0
	void LightModel(cISC4LightingManager *lighting, bool param_2);   // 0x00803E10

	cIS3DModelInstance *model;                    // +0x00
	char pad_0x04[0x3c];
};

// cSC4ModelRegEffects (0x14 bytes, class table 0x00AA4060): the effects at the registration points of a model. Slots named after
// their offset are placeholders: except for 0x1c their arguments and results are not declared. 0x20 is the other AddRegEffect(), which gets transformations too.
class cSC4ModelRegEffects
{
public:
	cSC4ModelRegEffects();   // 0x005E8670
	~cSC4ModelRegEffects();   // 0x00513E00

	virtual bool Init();   // 0x005E5E50
	virtual void vfn_0x04();
	virtual void SetModel(cIS3DModelInstance *newModel);   // 0x005E5E60, name is ours
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void StartAllEffects(int32_t transition);   // 0x005E7580
	virtual void vfn_0x1c(int32_t transition);
	virtual void vfn_0x20();
	virtual cISC4VisualEffect *AddRegEffect(const cRZString &key, const cRZString &effectName);   // 0x005E7A10
	virtual cISC4VisualEffect *FindRegEffect(const cRZString &key);   // 0x005E7A60
	virtual void RemoveRegEffect(const cRZString &key);   // 0x005E82D0
	virtual bool StartNamedEffects(const cRZString &key, int32_t transition, bool param_3);   // 0x005E7660
	virtual void StopNamedEffects(const cRZString &key, int32_t transition);   // 0x005E7750
	virtual void ToggleNamedEffects(const cRZString &key, int32_t transition, bool param_3);   // 0x005E77F0
	virtual void RecreateNamedEffects(const cRZString &key, int32_t transition, bool param_3);   // 0x005E78E0
	virtual void InitEffectsList();   // 0x005E8320

	cRZAutoRefCount<cIS3DModelInstance> model;    // +0x04
	uint32_t effects[3];                          // +0x08, a map from names to effects
};

// A value that moves from start to target over the duration, in seconds (our name).
struct cTimedValue
{
	float GetCurrent() const;   // 0x004FA960
	void Set(float newTarget, float newDuration);   // 0x004FDF90, name is ours

	float start;
	float target;
	float duration;
	float elapsed;
};

// tBehaviorTemplate: how an automaton moves, from the automata script. Only the fields that are known.
struct tBehaviorTemplate
{
	char pad_0x00[0x30];
	float speedFactorLow;        // +0x30, SetSpeedFromBehaviorTemplate() chooses between the two
	float speedFactorHigh;       // +0x34
	int32_t speedLow;            // +0x38, per hour
	int32_t speedHigh;           // +0x3c
	float speedChangeTime;       // +0x40
	bool setsFlag0x2000;         // +0x44, HandleEnterState() sets the flag of the automaton for each of the six
	bool setsFlag0x20000;        // +0x45
	bool setsFlag0x40000;        // +0x46
	bool setsFlag0x4000;         // +0x47
	bool setsFlag0x400000;       // +0x48
	bool setsFlag0x800000;       // +0x49
	char pad_0x4a[2];
	float pathOffset;            // +0x4c, added to the one of the automaton, cSC4TrafficAutomaton::OffsetPathPoint()
	float turnTimeMin;           // +0x50, this one and the next ones: DoRandomWalkTick()
	float turnTimeMax;           // +0x54
	float turnRange;             // +0x58, in turns
	float turnMinimum;           // +0x5c, in turns
	char pad_0x60[8];
	float walkTimeMin;           // +0x68, 1e-05 means that the automaton never stops
	float walkTimeMax;           // +0x6c
	float idleTimeMin;           // +0x70
	float idleTimeMax;           // +0x74
	float idleSpeedChangeTime;   // +0x78
};

// tAutomataState (0x28 bytes, class table 0x00A95384): what an automaton does at the moment. The other states derive from it and add their fields behind.
class tAutomataState
{
public:
	virtual void Shutdown(cISC4Automaton *automaton);   // 0x00505E20
	virtual bool Write(cIGZOStream &stream) const;   // 0x00509D00
	virtual bool Read(cIGZIStream &stream);   // 0x00505E50

	uint32_t stateType;                           // +0x04
	cISC4AutomataController *controller;          // +0x08, released by Shutdown()
	uint32_t field_0x0c;
	float timeLeft;                               // +0x10, DoStateTick()
	bool field_0x14;
	uint32_t sound;                               // +0x18, StartSFX() and StopSFX()
	uint32_t animOffset;                          // +0x1c, PlayAnim()
	uint32_t savedFlags;                          // +0x20, flags of the automaton before this state
	tBehaviorTemplate *behavior;                  // +0x24
};

// State 0xb, walks around without a goal (0x40 bytes), DoRandomWalkTick().
class tAutomataStateRandomWalk : public tAutomataState
{
public:
	cS3DVector3 direction;                        // +0x28
	float turnTime;                               // +0x34, seconds to the next turn
	float stateTime;                              // +0x38, positive: walking, negative: standing
	bool isIdle;                                  // +0x3c, the idle animation runs
};

// State 0xe (0x40 bytes). That this is tAutomataStatePlummet of the Mac build follows from its place among the other states only.
class tAutomataStatePlummet : public tAutomataState
{
public:
	float fallSpeed;                              // +0x28, per millisecond; this one and the next ones: cSC4Vehicle::DoPlummetTick() (0x0055E1F0)
	float rockSpeed;                              // +0x2c, changes its sign at each end
	float startSlope;                             // +0x30, height part of the direction, it rocks about this value
	float rockTime;                               // +0x34, milliseconds left before it falls
	float sinkTime;                               // +0x38, milliseconds left before it goes away in the water
	cISC4VisualEffect *splash;                    // +0x3c, counted
};

// State 0xf (0x30 bytes), DoPlopJumpTick().
class tAutomataStatePlopJump : public tAutomataState
{
public:
	float groundHeight;                           // +0x28
	float fallSpeed;                              // +0x2c
};

// State 0x13, a second model that plays an animation beside the automaton (0x34 bytes).
class tAutomataStateAttachAnim : public tAutomataState
{
public:
	cRZAutoRefCount<cIS3DModelInstanceAnimated> model;   // +0x28, HandleExitState() removes it
	uint32_t field_0x2c;
	uint32_t field_0x30;
};

// State 0x15 (0x44 bytes), cSC4Vehicle::DoPullOverTick() (0x0055E550), constructor 0x00506330.
class tAutomataStatePullOver : public tAutomataState
{
public:
	float time;                                   // +0x28, milliseconds since it began
	cS3DVector3 along;                            // +0x2c, direction of travel
	cS3DVector3 side;                             // +0x38, direction of the roadside, away from the occupant of the controller
};

// State 0x10, driven by the player (0x274 bytes). HandleEnterState() sets the fields; the use of most of them is still open.
class tAutomataStatePlayerDrive : public tAutomataState
{
public:
	float field_0x28;                             // +0x28, throttle of a vehicle, 0x0055C600; pitch of a helicopter, 0x005399D0
	float field_0x2c;                             // +0x2c, speed that a vehicle goes to, 0x0055EA20; throttle or brake of an airplane, 0x00501080; lift of a helicopter
	float field_0x30;                             // +0x30, 0 for a vehicle and an airplane, -100 for a helicopter
	float field_0x34;                             // +0x34, greatest speed of a vehicle from its automata group, 1 when the group has no drive parameters, 0x0055B6D0; 1 for an airplane, 100 for a helicopter
	cS3DVector3 driveDirection;                   // +0x38, starts as the direction of the automaton
	cS3DVector3 rearPosition;                     // +0x44, starts half a radius behind the position
	cS3DVector3 previousDirection;                // +0x50
	float field_0x5c;                             // +0x5c, turn angle of a vehicle, 0x0055C600; roll that the controls of an airplane or a helicopter ask for
	uint32_t damage;                              // +0x60, 0x0055F3F0 compares it with the hit points of the automata group
	cSC4TrafficEffect *trafficEffect;             // +0x64, effect in the cSC4TrafficEffectManager of the automata manager, HandleExitState() stops it
	cSC4TrafficEffect *accident;                  // +0x68, another effect there, set when the damage is too much (0x0055F3F0)
	cSC4DynamicParticleSystem *particleSystem;    // +0x6c, the shared particle system, counted by its users, cSC4TrafficAutomaton::HandleEnterState() gets it
	cSC4DynamicParticle *particle;                // +0x70, particle in that system
	cISC4VisualEffect *effect;                    // +0x74, counted, udriveit_injured or udriveit_crash, 0x0055F3F0, HandleExitState() stops and releases it
	cISC4NetworkOccupant *lastFlaggedOccupant;    // +0x78, counted, the last piece of network with the flag 0x80000, 0x0055C030
	float commandTimes[13];                       // +0x7c, time since each command, -1 when it is not given, DoPlayerDriveTick()
	char pad_0xb0[0x34];
	bool field_0xe4[13];
	char pad_0xf1[3];
	uint32_t field_0xf4[13];
	int32_t field_0x128[13];
	uint32_t field_0x15c[13];
	float field_0x190[13];
	uint32_t field_0x1c4[13];
	bool field_0x1f8[13];
	bool keepEffect[13];                          // +0x205, one for each key effect, StopKeyEffects()
	char pad_0x212[2];
	uint32_t field_0x214;
	uint32_t field_0x218;
	cS3DVector3 field_0x21c;                      // +0x21c, for a helicopter the place its search light points at
	bool offRoad;                                 // +0x228, 0x0054AAE0
	bool field_0x229;
	int32_t field_0x22c;
	int32_t field_0x230;
	float field_0x234;                            // +0x234, greatest roll of an airplane or a helicopter
	float field_0x238;                            // +0x238, the roll that its controls ask for
	char pad_0x23c[0x30];
	int32_t cellX;                                // +0x26c, cell of the automaton, DoPlayerDriveTick()
	int32_t cellZ;                                // +0x270
};

// State 0x14, a collision with its visual effect (0x2c bytes).
class tAutomataStateCollide : public tAutomataState
{
public:
	cISC4VisualEffect *effect;                    // +0x28, counted, AddToCollisionSystem() sets it and Shutdown() (0x00506190) stops it
};

class cSC4Automaton : public cISC4Automaton, public cSC4Occupant, public cIGZMessageTarget2
{
public:
	// The numbers are those of LoadAuxiliaryModel(); the type is from the Mac build.
	enum AuxiliaryModelSpecifier { kAuxiliaryModel1 = 1, kAuxiliaryModel2, kAuxiliaryModel3 };

	cSC4Automaton(cSC4AutomataManager *manager, cGZPersistResourceKey key);   // 0x005140A0

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00505D80
	virtual uint32_t AddRef();   // 0x005E28F0
	virtual uint32_t Release();   // 0x005E2900

	// cISC4Automaton
	virtual bool Init();   // 0x005101D0
	virtual bool Shutdown();   // 0x0050BA50
	virtual cISC4Occupant *AsOccupant() const;   // 0x005FD7E0
	virtual cISC4Occupant *AsOccupant();   // 0x005FD7E0
	virtual void GetPosition(cS3DVector3 &position);   // 0x00505520
	virtual void SetPosition(const cS3DVector3 &position);   // 0x00507D90
	virtual void SetVisible(bool visible);   // 0x0050E390
	virtual void SetDestination(const cS3DVector3 &destination);   // 0x00505560
	virtual void GetDestination(cS3DVector3 &destination);   // 0x004ADB30
	virtual bool GetTransform(cS3DTransform &transform);   // 0x00509400
	virtual void Remove(bool param_1);   // 0x00509130
	virtual void SetOrientation(const cS3DVector3 &orientation);   // 0x0050AF10
	virtual bool GetOrientation(cS3DVector3 &orientation);   // 0x00505540
	virtual void MoveTo(const cS3DVector3 *position, const cS3DVector3 *direction);   // 0x005080C0
	virtual float GetRadius() const;   // 0x00741760
	virtual bool GetDisabled() const;   // 0x004FAD70
	virtual bool PlayAnim(const cGZPersistResourceKey &key);   // 0x00510210
	virtual bool PlayAnim(uint32_t instanceOffset);   // 0x00510240
	virtual bool PlayAnimByName(const cRZString &name);   // 0x00505880
	virtual bool AttachAnim(const cGZPersistResourceKey &key, uint32_t playMode, bool param_3, float param_4);   // 0x005102A0
	virtual uint16_t GetCallNumber() const;   // 0x0098CAF0
	virtual void SetCallNumber(uint16_t value);   // 0x00648F10
	virtual void SetDispatchState(uint32_t value);   // 0x00648F10
	virtual uint32_t GetDispatchState() const;   // 0x004FAD00
	virtual uint32_t GetDispatchInfoID() const;   // 0x007C9FC0
	virtual void SetDispatchInfoID(uint32_t id);   // 0x004FAD10
	virtual void ReturnToSourceOccupant();   // 0x00407990
	virtual void SetAutomataFlag(int32_t flag, bool value);   // 0x004FAD20
	virtual bool CheckAutomataFlag(int32_t flag) const;   // 0x004FAD60
	virtual float GetOpacity() const;   // 0x004FB360
	virtual void SetOpacity(float param_1, float param_2);   // 0x0050B360
	virtual float GetCurrentSpeed() const;   // 0x004FB370
	virtual float GetDefaultSpeed() const;   // 0x004FACE0
	virtual void SetSpeed(float param_1, float param_2);   // 0x004FB570
	virtual float GetMaxSpeed() const;   // 0x00505AF0
	virtual float GetActualSpeed() const;   // 0x004FACF0
	virtual void AddCallback(cIGZMessageTarget2 *target);   // 0x0050D490
	virtual void RemoveCallback(cIGZMessageTarget2 *target);   // 0x0050BB90
	virtual void AddRegEffect(const cRZString &param_1, const cRZString &param_2);   // 0x00505970
	virtual void *FindRegEffect(const cRZString &name);   // 0x005059A0
	virtual void RemoveRegEffect(const cRZString &name);   // 0x005059B0
	virtual bool StartNamedEffects(const cRZString &name, int32_t param_2, bool param_3);   // 0x004FADF0
	virtual void StopNamedEffects(const cRZString &name, int32_t param_2);   // 0x004FAE00
	virtual void ToggleNamedEffects(const cRZString &name, int32_t param_2, bool param_3);   // 0x004FAE30
	virtual void RecreateNamedEffects(const cRZString &name, int32_t param_2, bool param_3);   // 0x004FAE60
	virtual cISC4Automaton *GetLeader() const;   // 0x004FAF50
	virtual void SetLeader(cISC4Automaton *leader);   // 0x00507D50
	virtual cISC4Automaton *FindDrivingAutomaton();   // 0x00441A50
	virtual bool SetState(uint32_t param_1, cISC4AutomataController *controller, float param_3, bool param_4, uint32_t param_5, uint32_t param_6, const tBehaviorTemplate *param_7);   // 0x00509860
	virtual bool PushState(uint32_t param_1, cISC4AutomataController *controller, float param_3, bool param_4, uint32_t param_5, uint32_t param_6, const tBehaviorTemplate *param_7);   // 0x0050EF50
	virtual bool PopState();   // 0x0050B660
	virtual bool SetBehavior(const tBehaviorTemplate *behavior, cISC4AutomataController *controller);   // 0x00505B10
	virtual bool PushBehavior(const tBehaviorTemplate *behavior, cISC4AutomataController *controller);   // 0x0050B740
	virtual tAutomataState *GetState();   // 0x005098E0
	virtual tAutomataState *FindState(uint32_t param_1);   // 0x0050B710
	virtual tAutomataState *PrevState(const tAutomataState *state);   // 0x00509900
	virtual tBehaviorTemplate *GetBehavior();   // 0x00509920
	virtual bool HandlePlayerDriveCommand(int32_t command, bool param_2);   // 0x005056A0
	virtual bool StartSFX(uint32_t param_1);   // 0x00509950
	virtual bool StopSFX(uint32_t param_1);   // 0x00505B50
	virtual uint8_t GetPriority();   // 0x007D2A10
	virtual void SetPriority(uint8_t priority);   // 0x004FACD0
	virtual bool HandleCollision(cISC4Automaton *other, const cS3DVector3 &param_2);   // 0x00505BE0
	virtual void GetCollidePosition(cS3DVector3 &position);   // 0x00505A40
	virtual uint32_t GetAutomataGroup();   // 0x00505D40
	virtual void RegisterInGameDataRegistry();   // 0x0050EC10
	virtual void UnregisterInGameDataRegistry();   // 0x0050B5E0

	virtual bool PlaceInOccupantManager(bool place);   // 0x00507E60   slot 70
	virtual bool PlaceInRenderer(bool place);   // 0x00507F70
	virtual bool DoAnimationTick(uint32_t time, float elapsed);   // 0x00508740
	virtual bool ShouldCollide(cSC4Automaton *other);   // 0x005059C0
	virtual void SetZoomAndRotation(int32_t zoom, int32_t rotation);   // 0x00509660
	virtual bool SetTransform(const cS3DTransform &transform);   // 0x00509440
	virtual uint32_t GetAnimOffsetByName(const cRZString &name);   // 0x005058A0
	virtual void EnableActiveSound(bool enable);   // 0x0050C330
	virtual void UpdateActiveSound(float elapsed);   // 0x0050A130
	virtual void HandleReachedRouteDestination();   // 0x00505820
	virtual void HandleDispatched(const cS3DVector3 &position, cISC4Occupant *occupant);   // 0x00505860
	virtual bool HandleRemoveController(cISC4AutomataController *controller);   // 0x0050B290
	virtual cIS3DModelInstanceAnimated *GetModelInstance();   // 0x004FB340
	virtual void UpdateOpacity(float elapsed);   // 0x005091C0
	virtual void SetSpeedFromBehaviorTemplate(const tBehaviorTemplate *behavior);   // 0x00505780
	virtual bool GetMarkedForRemove() const;   // 0x004FAD80
	virtual bool GetSelfControlling() const;   // 0x004FAD90
	virtual bool GetReachedDestination() const;   // 0x004FADA0
	virtual bool GetSpecialRouteFlag() const;   // 0x004FADB0
	virtual void SetMarkedForRemove(bool value);   // 0x004FADC0
	virtual void SetSpecialRouteFlag(bool value);   // 0x004FADD0
	virtual void SetSelfControlling(bool value);   // 0x004FADE0
	virtual cRZString &GetDebugFlagsText() const;   // 0x00511A90
	virtual cRZString &GetDebugExtraText() const;   // 0x0050F0A0
	virtual tAutomataState *CreateAutomataState(uint32_t stateType);   // 0x0050B7F0
	virtual void SetAutomataGroup(cSC4OccupantGroupTemplate *group);   // 0x0050F140
	virtual cGZPersistResourceKey GetModelResourceKey(int32_t index);   // 0x00507E00
	virtual bool LoadModels();   // 0x0050E8B0
	virtual bool UnloadModels();   // 0x0050D3C0
	virtual bool LoadAuxiliaryModel(AuxiliaryModelSpecifier which, cIS3DModelInstanceAnimated **model);   // 0x0050EB20
	virtual void FinishMove(bool moved, bool turned);   // 0x00508610
	virtual bool PostInit();   // 0x0050CE60
	virtual void SendCallbackMessage(uint32_t event, uint32_t data);   // 0x0050B540
	virtual bool UpdateAnimation(float elapsed);   // 0x005089F0
	virtual void UpdateEffects();   // 0x00505940
	virtual void UpdateAttraction();   // 0x005096B0
	virtual void InitLighting();   // 0x005093A0
	virtual void UpdateLighting();   // 0x00509290
	virtual void ClearStateStack();   // 0x0050D510
	virtual bool DoStateTick(float elapsed);   // 0x00508AA0
	virtual bool HandleEnterState(tAutomataState *state);   // 0x00511450
	virtual bool HandleExitState(const tAutomataState *state);   // 0x0050E3F0
	virtual bool DoIdleTick(float elapsed);   // 0x005055C0
	virtual bool DoRandomWalkTick(float elapsed);   // 0x0050CF90
	virtual bool DoPlopJumpTick(float elapsed);   // 0x005055F0
	virtual bool DoPlayerDriveTick(float elapsed);   // 0x00508C50
	virtual bool DoBumpedTick(float elapsed);   // 0x00505690
	virtual bool DoMagnetTick(float elapsed);   // 0x00508E10
	virtual bool DoScriptedTick(float elapsed);   // 0x00505690
	virtual bool DoAttachAnimTick(float elapsed);   // 0x00508F80
	virtual bool DoCollideTick(float elapsed);   // 0x00508D70
	virtual bool TranslatePlayerDriveCommands(tAutomataStatePlayerDrive *state, float elapsed);   // 0x00509070
	virtual bool GetChaseVector(cS3DVector3 &vector);   // 0x00509600
	virtual cSC4Automaton *GetCollidingAutomaton(float elapsed);   // 0x00505AA0
	virtual void RecalculateLeaders();   // 0x00407990
	virtual float GetSpeedModifier() const;   // 0x00505AB0
	virtual void InitGhostModel();   // 0x00514340
	virtual void ShutdownGhostModel();   // 0x00508D00
	virtual void UpdateGhostModel();   // 0x0050AFD0

	// cSC4Occupant
	virtual void GetPosition(cS3DVector3 *position);   // 0x004FAED0, calls the one of cISC4Automaton
	virtual void SetPosition(const cS3DVector3 *position);   // 0x004FAEE0
	virtual void GetBoundingBox(cS3DVector3 *minCorner, cS3DVector3 *maxCorner);   // 0x00505580
	virtual bool Write(cIGZOStream &stream);   // 0x0050AC00
	virtual bool Read(cIGZIStream &stream);   // 0x0050DFD0

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x00507CD0

	virtual ~cSC4Automaton();   // 0x00513E60

	void PositionModelInstance(cIS3DModelInstance *model);   // 0x005094A0
	bool RemoveModelInstance(cIS3DModelInstanceAnimated *model);   // 0x0050B400
	void InitKeyEffects();   // 0x0050D580
	void StartAllEffects();   // 0x0050D6A0
	void StopKeyEffects();   // 0x0050D870
	cIS3DModelInstanceAnimated *AddModelInstance(const cGZPersistResourceKey &key);   // 0x0050E4D0
	void ReplaceModelInstance(cIS3DModelInstanceAnimated *model, const cGZPersistResourceKey &key);   // 0x0050E620
	void InitEffectsList();   // 0x0050EBB0
	bool AddModelResourceKey(const cGZPersistResourceKey &key);   // 0x00510360
	bool AddToCollisionSystem(tAutomataStateCollide *state);   // 0x00510910
	static bool sRemove(void *result, cIGZCommandParameterSet *in, cIGZCommandParameterSet *out, cISC4GameDataRegistry *registry);   // 0x00509AB0

	bool isInitialized;                           // +0x3c
	cS3DVector3 position;                         // +0x40
	cS3DVector3 destination;                      // +0x4c
	cS3DVector3 direction;                        // +0x58
	cS3DVector3 litPosition;                      // +0x64, where UpdateLighting() lit the model last
	cS3DVector3 litDirection;                     // +0x70
	float radius;                                 // +0x7c, GetRadius()
	float defaultSpeed;                           // +0x80, GetDefaultSpeed()
	uint32_t automataFlags;                       // +0x84, CheckAutomataFlag()
	uint32_t dispatchInfoID;                      // +0x88, GetDispatchInfoID()
	uint32_t field_0x8c;
	bool field_0x90;
	float actualSpeed;                            // +0x94, GetActualSpeed()
	cRZAutoRefCount<cISC4AutomataController> attractionController;   // +0x98, this one and the next three: UpdateAttraction()
	float field_0x9c;
	float attractionStrength;                     // +0xa0, in percent, cSC4TrafficAutomaton::ApplyAttractionWeight()
	cS3DVector3 attraction;                       // +0xa4, added to the walking direction, UpdateAttraction()
	cRZAutoRefCount<cISC4Automaton> leader;       // +0xb0, GetLeader()
	std::vector<tAutomataState *> states;         // +0xb4, the last one is the state now, GetState()
	std::vector<cGZPersistResourceKey> modelKeys; // +0xc0
	cRZAutoRefCount<cIS3DModelInstanceAnimated> ghostModel;   // +0xcc, InitGhostModel()
	cS3DModelProcessor ghostModelProcessor;       // +0xd0
	std::vector<cIS3DModelInstanceAnimated *> models;   // +0x110, GetModelInstance() gives the first one
	cGZPersistResourceKey animationKey;           // +0x11c, PlayAnim()
	uint32_t modelInstance;                       // +0x128, instance of the first model key
	cS3DModelProcessor modelProcessor;            // +0x12c
	uint32_t field_0x16c;
	cS3DBox3 bounds;                              // +0x170, of the first model, GetBoundingBox()
	std::list<cRZAutoRefCount<cIGZMessageTarget2> > callbacks;   // +0x188, AddCallback()
	cSC4ModelRegEffects effects;                  // +0x18c
	cTimedValue speed;                            // +0x1a0, GetCurrentSpeed()
	cTimedValue opacity;                          // +0x1b0, GetOpacity()
	float collideTime;                            // +0x1c0, DoCollideTick()
	uint32_t automataGroup;                       // +0x1c4, GetAutomataGroup()
	std::vector<uint32_t> sounds;                 // +0x1c8, one for each zoom, UpdateActiveSound()
	uint32_t activeSoundHandle;                   // +0x1d4
	uint32_t activeSound;                         // +0x1d8
	bool activeSoundEnabled;                      // +0x1dc, EnableActiveSound()
	float timeSinceSoundUpdate;                   // +0x1e0

private:
	struct CheckLayout;
};

struct cSC4Automaton::CheckLayout
{
	typedef char Behavior[offsetof(tBehaviorTemplate, idleSpeedChangeTime) == 0x78 ? 1 : -1];
	typedef char State[sizeof(tAutomataState) == 0x28 ? 1 : -1];
	typedef char RandomWalk[sizeof(tAutomataStateRandomWalk) == 0x40 ? 1 : -1];
	typedef char PlayerDrive[sizeof(tAutomataStatePlayerDrive) == 0x274 && offsetof(tAutomataStatePlayerDrive, keepEffect) == 0x205 ? 1 : -1];
	typedef char Processor[sizeof(cS3DModelProcessor) == 0x40 ? 1 : -1];
	typedef char AtInitialized[offsetof(cSC4Automaton, isInitialized) == 0x3c ? 1 : -1];
	typedef char AtStates[offsetof(cSC4Automaton, states) == 0xb4 ? 1 : -1];
	typedef char AtModels[offsetof(cSC4Automaton, models) == 0x110 ? 1 : -1];
	typedef char AtBounds[offsetof(cSC4Automaton, bounds) == 0x170 ? 1 : -1];
	typedef char AtSpeed[offsetof(cSC4Automaton, speed) == 0x1a0 ? 1 : -1];
	typedef char AtSounds[offsetof(cSC4Automaton, sounds) == 0x1c8 ? 1 : -1];
	typedef char Size[sizeof(cSC4Automaton) == 0x1e4 ? 1 : -1];
};

#endif
