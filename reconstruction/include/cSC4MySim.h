#ifndef SC4_CSC4MYSIM_H
#define SC4_CSC4MYSIM_H
// cSC4MySim (class ID 0x4A1DBBBF): a Sim that the player moves into the city, 0x2B8 bytes, constructor 0x00429890, created by 0x0042A9F0.
// cSC4MyStreetSim, the Sims who belong to the city, is derived from it.
//
// A class of the original: the class tables of the Mac build have it with these bases (SC4000/SC4Advisors/source/SC4MySim.cpp).
//   base                      vtable
//   +0x00 cRZUnknown          0x00A85218, 17 slots
//   +0x08 cISC4Advisor        0x00A851C0
//   +0x0C cIGZSerializable    0x00A851A4
//   +0x10 cIGZMessageTarget2  0x00A85194
//   +0xB8 cISC4MySim          0x00A85080, 69 slots
// QueryInterface (0x00424B00) answers 0x8BC01FFE with the object itself and 0x0A1DA42F with the last base.
//
// The names of functions are those of the Mac build, except where "our name" is written. The names of the members are ours: the constructor sets
// and the destructor (0x00429D90) destroys them at these offsets, and the comments say what shows what they hold.
#include <stddef.h>
#include <list>
#include <map>
#include <vector>
#include "gzcom.h"
#include "cGZPersistResourceKey.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cIGZWinProc.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4Lot.h"
#include "cISC4MySim.h"
#include "cISC4Occupant.h"
#include "cISC4PropOccupant.h"
#include "cISC4PylonOccupant.h"
#include "cISC4RegionalCity.h"
#include "cISC4ViewInputControl.h"
#include "cISC4VisualEffect.h"
#include "cISCLua.h"
#include "cRZAutoRefCount.h"
#include "cRZRandom.h"
#include "cRZString.h"
#include "cRZTimer.h"
#include "cRZUnknown.h"
#include "cS3DVector3.h"
#include "cSC4Advisor.h"

class cIGZBuffer;
class cIGZWin;
class cSC4MySim;
struct cRZPoint;
struct cRZRect;

// An advice that a Sim shows in a balloon over its head (interface ID 0x6B70E6D9). 15 slots: the table 0x00A855E0 of cSC4MySimBalloonAdvice.
// The Mac build has the names but not their slots: what the functions do gives the slots of 5 to 14, the order of the Mac functions agrees.
class cISC4MySimBalloonAdvice : public cIGZUnknown
{
public:
	virtual cISC4Advice *AsISC4Advice() = 0;                      // slot 4 (cl puts the last overload first), both are 0x0042F750
	virtual const cISC4Advice *AsISC4Advice() const = 0;          // slot 3
	virtual cIGZString *GetTextBalloon() = 0;                     // 0x0040D3A0
	virtual uint32_t GetTextBalloonID() = 0;                      // 0x006AAC50
	virtual int32_t GetIconBalloonCount() = 0;                    // 0x0042F880
	virtual const char *GetIconBalloon(int32_t index) = 0;        // 0x0042F8A0, the text GetIconBalloonID reads
	virtual uint32_t GetIconBalloonID(int32_t index) = 0;         // 0x0042F8E0, the instance ID in that text
	virtual uint32_t GetSoundID(bool male) = 0;                   // slot 10, 0x0042F760
	virtual int32_t GetSoundChance() = 0;                         // 0x0068D1B0
	virtual bool GetRawTrigger() = 0;                             // 0x0042F6F0
	virtual void SetStatusFlags(int32_t flags, bool on) = 0;      // 0x0042F780
	virtual bool CheckStatusFlags(int32_t flags) const = 0;       // 0x0042F7D0
};

// The object that owns the Sims of a city, 13 slots: the table 0x00A85544 of cSC4MySimAgentSimulator. The names and arguments are those of the Mac
// build, each function has its own address there. The results are read from the code; void where the program does not show one.
class cISC4MySimAgentSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;                                                            // slot 3, 0x0042EC30
	virtual bool Shutdown() = 0;                                                        // 0x0042E500
	virtual bool GetActiveMySims(std::vector<cRZAutoRefCount<cISC4MySim> > &sims) = 0;  // 0x0042F4A0
	virtual void MoveIn(cRZString &name, bool isMale, uint8_t sign, cRZString &bio, uint32_t bitmapIID, cRZString &bitmapFilePath, uint8_t slot) = 0;   // 0x0042E990, the last argument is the place of the Sim, 0 to 4
	virtual void TrackLocation(cISC4MySim *sim) = 0;                                    // 0x0042E9F0
	virtual void HideLocation() = 0;                                                    // 0x0042EA70
	virtual cISC4MySim *MySimLivesHere(cISC4BuildingOccupant *residence) = 0;           // slot 9, 0x0042EB60, 0 when none does
	virtual void CancelMoveIn() = 0;                                                    // 0x0042E3A0, calls cSC4MySim::CancelViewInput
	virtual void SetActiveUIPanelSim(int32_t slot) = 0;                                 // 0x0042E910
	virtual cISC4MySim *GetActiveUIPanelSim(int32_t &slot) = 0;                         // slot 12, 0x0042E960
};

void SendMySimsChangedMessage();   // 0x00424FE0, the message 0xAA25827C

// The box with a picture and a text that cSC4MySim shows at the residence, 21 slots. cSC4WinCalloutBox has the interface at +0x00 (table 0x00AB69D0,
// constructor 0x00799DD0). The names of the interface and of its functions and the types of their arguments are those of the Mac build, the order is
// that of the table. The names of the arguments and the result types are ours.
class cISC4WinCalloutBox : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;                                            // slot 3, 0x005FD7E0
	virtual void SetBackgroundImage(cIGZBuffer *image, int32_t marginY, int32_t unknown) = 0;   // 0x007982C0, negative: 8 and 3
	virtual cIGZBuffer *GetBackgroundImage() const = 0;                         // 0x00798370
	virtual void SetTitle(const cIGZString &title) = 0;                         // 0x00797F80
	virtual const cIGZString *GetTitle() const = 0;                             // 0x00797FD0
	virtual void SetText(const cIGZString &text) = 0;                           // slot 8, 0x00797FE0
	virtual const cIGZString *GetText() const = 0;                              // 0x00798030
	virtual void SetTitleFontStyle(uint32_t style) = 0;                         // 0x00798380
	virtual void SetTextFontStyle(uint32_t style) = 0;                          // 0x007983E0
	virtual void SetIcon(cIGZBuffer *icon) = 0;                                 // slot 12, 0x00798440
	virtual cIGZBuffer *GetIcon() const = 0;                                    // 0x005A4DE0
	virtual void SetIconMeter(cIGZBuffer *meter, uint32_t unknown, float value) = 0;   // 0x007984D0
	virtual void SetPointOfInterest(const cRZPoint &point) = 0;                 // slot 15, 0x007985F0
	virtual const cRZPoint &GetPointOfInterest() const = 0;                     // 0x00798040
	virtual void SetAvoidanceRect(const cRZRect &rect) = 0;                     // 0x00798630
	virtual const cRZRect &GetAvoidanceRect() const = 0;                        // 0x00798050
	virtual void SetConstraintRect(const cRZRect &rect) = 0;                    // 0x007986A0
	virtual const cRZRect &GetConstraintRect() const = 0;                       // slot 20, 0x00798060
};

// What cSC4MySim uses of cSC4MySimBalloonWinProc, which draws the balloons: table 0x00A8576C, 8 slots. The constructor is 0x00430B60.
class cSC4MySimBalloonWinProc : public cIGZWinProc
{
public:
	virtual void SetHiddenDuration(int32_t milliseconds) = 0;                    // slot 5, 0x004302C0
	virtual void SetShownDuration(int32_t milliseconds) = 0;                     // 0x004302D0
	virtual void SetFadeDuration(int32_t milliseconds) = 0;                      // slot 7, 0x006CE0F0
};

// What cSC4MySim uses of cSC4MySimDispatch, the object that sends a Sim through the city: 0x18C bytes, constructor 0x00433A60. It is no base of
// cSC4MySim and has no header of its own yet. The members that are not listed are the reason why there is no check of its size here.
class cSC4MySimDispatch : public cRZUnknown,     // vtable 0x00A857CC, 9 slots
	public cIGZMessageTarget2,                   // +0x08, vtable 0x00A857BC
	public cIGZSerializable                      // +0x0C, vtable 0x00A857A4
{
public:
	// a place the Sim is at or goes to, 0x28 bytes
	class cLocation
	{
	public:
		cLocation();                                       // 0x00431320
		cLocation(const cLocation &other);                 // 0x00425890
		cLocation &operator=(const cLocation &other);      // 0x00425F80
		~cLocation() {}
		bool operator==(const cLocation &other) const;     // 0x00431640
		bool IsValid() const;                              // 0x00434F90
		void SetCellPosition(int32_t x, int32_t z);        // 0x004311B0
		void SetByCommute();                               // 0x004311E0
		bool SetByOccupant(cISC4Occupant *occupant);       // 0x00431430

		cRZAutoRefCount<cISC4Occupant> mOccupant;
		float mX;                   // +0x04, world position
		float mZ;                   // +0x08
		int32_t mCellX;             // +0x0C
		int32_t mCellZ;             // +0x10
		int32_t mCityX;             // +0x14, place of a neighbour city in the region (0x0042D150)
		int32_t mCityZ;             // +0x18
		bool mInThisCity;           // +0x1C, true: mCellX and mCellZ count, false: mCityX and mCityZ (IsValid)
		bool mIsCommute;            // +0x1D, set by SetByCommute and ChangeJob
		int32_t mWaitMinutes;       // +0x20, how long the Sim stays (0x00426CE0)
		int32_t mField_0x24;
	};

	enum eModelType { kModelCar, kModelPedestrian, kModelRandomWalk };   // the type is that of the Mac build, the names of the values are ours

	cSC4MySimDispatch(cSC4MySim *sim);                     // 0x00433A60

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x004311F0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual ~cSC4MySimDispatch();                          // 0x00434650
	virtual bool CanUDriveIt();                            // slot 6, 0x00431D00
	virtual bool EnterUDriveIt();                          // 0x00437340
	virtual bool ExitUDriveIt();                           // 0x00434360
	virtual bool DoMessage(cIGZMessage2 *msg);             // cIGZMessageTarget2, 0x00437500
	virtual bool Write(cIGZOStream &out);                  // cIGZSerializable, 0x00432440
	virtual bool Read(cIGZIStream &in);                    // 0x00434760
	virtual uint32_t GetGZCLSID();                         // 0x00433D40

	bool Init();                                           // 0x00433EB0
	bool Shutdown();                                       // 0x00434670
	bool CheckFlags(int32_t flags);                        // 0x00431260
	int32_t GetState();                                    // 0x0068D1B0, the name is not certain
	cLocation &GetCurrentLocation();                       // 0x00698CD0
	cLocation &GetCurrentDestination();                    // 0x00431290
	cLocation &GetCurrentDefaultDestination();             // 0x004312A0
	cLocation &GetCurrentCommuteDestination();             // 0x004312B0
	bool SetDefaultDestination(const cLocation &location);                       // 0x00435030
	bool SetCurrentCommuteDestination(const cLocation &location, bool notify);   // 0x004350D0
	bool AddDestinationLocation(const cLocation &location, int32_t unknown);     // 0x00434BA0
	bool GoTo(const cLocation &location);                                        // 0x00437130
	void TeleportToCommuteLocation();                                            // 0x00431C70
	int32_t StartTracking(int32_t bitmapID, const cRZString &bitmapPath);        // 0x00435610, returns mTrackHandle
	bool StopTracking();                                                         // 0x00431F70
	bool SetModelBaseResKey(eModelType type, const cGZPersistResourceKey &key, int32_t offset);   // 0x00434FF0
	bool SetModelOffset(eModelType type, int32_t offset, bool unknown);          // 0x00432860

	bool mFollowCamera;            // +0x10, set by cSC4MySim::DispatchToolSetFollowCamera
	int32_t mApproachDistance;     // +0x14, this and the next four: from the tuning constants (InitFromTuning)
	int32_t mDestinationProximity;   // +0x18
	int32_t mMinIdleTime;          // +0x1C
	int32_t mMinTimeAtLocation;    // +0x20
	int32_t mMinTimeAtTransitSwitch;   // +0x24
	char pad_0x28[0x3C - 0x28];
	int32_t mTrackHandle;          // +0x3C, cSC4MySim::get_track_handle
	int32_t mState;                // +0x40, GetState
};

class cSC4MySim : public cSC4Advisor, public cISC4MySim
{
public:
	// one balloon of this Sim (Mac: cBalloonInfo), 12 bytes
	struct cBalloonInfo
	{
		cRZAutoRefCount<cISC4MySimBalloonAdvice> advice;
		int32_t nextDay;      // +0x04, simulate_balloons skips it before this day, unless `all` is set: mDay + GetFrequencyInDays(), 0 while it is in a queue
		int32_t pushTime;     // +0x08, mBalloonTime when it was pushed (0x004276E0)
	};

	cSC4MySim();                             // 0x00429890
	virtual ~cSC4MySim();                    // 0x00429D90

	virtual bool QueryInterface(uint32_t iid, void **outPtr);                 // 0x00424B00
	virtual uint32_t AddRef() { return cSC4Advisor::AddRef(); }               // 0x00424B60
	virtual uint32_t Release() { return cSC4Advisor::Release(); }             // 0x00424B70

	// cISC4Advisor
	virtual bool Init(int32_t advisorRow);                                    // 0x0042CCF0
	virtual bool Shutdown();                                                 // 0x00428C20
	virtual cRZString *GetPersonalName() const;                              // 0x0042D000

	// cIGZSerializable
	virtual bool Write(cIGZOStream &out);                                    // 0x004251A0
	virtual bool Read(cIGZIStream &in);                                      // 0x00425490
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cIGZMessage2 *msg);                               // 0x0042D150

	// cSC4Advisor, and the part of the tool that sends the Sim through the city (slots 9 to 16)
	virtual void simulate_day();                                             // slot 6, 0x0042DC90
	virtual void simulate_day_events();                                      // 0x004286C0
	virtual void simulate_month();                                           // 0x0042DDF0
	virtual cISC4PylonOccupant *DispatchToolBegin();                         // slot 9, 0x0042CB10
	virtual bool DispatchToolEnd();                                          // 0x004264C0
	virtual bool DispatchToolLockPylon(bool lock);                           // 0x00427120
	virtual bool DispatchToolIsPylonLocked();                                // 0x00424E20
	virtual cISC4PylonOccupant *DispatchToolGetPylon();                      // 0x00426560
	virtual void DispatchToolSetFollowCamera(bool follow);                   // 0x00426570
	virtual bool DispatchToolCanDispatch(float x, float z);                  // 0x00426580
	virtual int32_t get_track_handle();                                      // slot 16, 0x00426950

	// cISC4MySim
	virtual cISC4Advisor *AsAdvisor();                                       // slot 3, 0x00429C90
	virtual void MoveIn(uint8_t slot, cIGZString &name, bool isMale, int32_t sign, cRZString &bio, uint32_t bitmapIID, cRZString &bitmapFilePath);   // 0x0042D880
	virtual bool FindNewResidence();                                         // 0x0042A700
	virtual bool ChangeResidence(cISC4BuildingOccupant *residence);          // 0x00426C10
	virtual bool TestForResidence(cISC4BuildingOccupant *residence, bool useFilter, bool checkWealth);   // 0x00425CA0
	virtual bool ChangeJob(cISC4BuildingOccupant *job);                      // 0x00425D70
	virtual bool DeleteFromGame();                                           // 0x0042DF50
	virtual uint8_t GetSlot() const;                                         // slot 10, 0x0040CE50
	virtual cISC4BuildingOccupant *GetResidence() const;                     // 0x00517F70
	virtual cISC4BuildingOccupant *GetJob() const;                           // 0x0060FB80
	virtual void SetResidence(cISC4BuildingOccupant *residence);             // 0x0042E020
	virtual bool GetLocation(float *position) const;                         // 0x004265D0
	virtual void GetVehicleKey(cGZPersistResourceKey &key) const;            // 0x00424C80
	virtual uint8_t GetSign() const;                                         // 0x00424CA0
	virtual uint8_t GetAge() const;                                          // 0x00424CB0
	virtual bool IsMale() const;                                             // 0x00424D90
	virtual uint32_t GetWealth() const;                                      // 0x006AAEB0
	virtual bool IsActive() const;                                           // slot 20, 0x00449550
	virtual cRZString *GetBio() const;                                       // 0x00698CD0
	virtual uint32_t GetBitmapID() const;                                    // 0x00407AC0
	virtual cRZString *GetBitmapFile() const;                                // 0x00424CC0
	virtual bool GetBitmapBuffer(cIGZBuffer **buffer) const;                 // 0x0042BDB0
	virtual cRZString *GetHomeName() const;                                  // 0x00425DD0
	virtual cRZString *GetJobName() const;                                   // 0x00425DF0
	virtual cRZString *GetJobTitle() const;                                  // slot 28, 0x00425E30
	virtual bool GetEQAsText(cIGZString &text);                              // 0x00424CD0
	virtual bool GetHQAsText(cIGZString &text);                              // slot 30, 0x00424D00
	virtual void Find();                                                     // 0x004293B0
	virtual void ShowResidence();                                            // 0x00429590
	virtual void HideResidence();                                            // 0x00425E70
	virtual void ShowLocation();                                             // 0x0042C820
	virtual void HideLocation();                                             // 0x004288D0
	virtual void SetPylonVisibility(bool visible);                           // 0x00425F00
	virtual void UpdateResidence();                                          // 0x00425EA0
	virtual void LeaveForWork();                                             // 0x00426EF0
	virtual void ReturnHome();                                               // 0x00426F60
	virtual void AnnounceMoveIn();                                           // slot 40, 0x0042BF70
	virtual void DoScriptCommand(int32_t command);                           // 0x0042DB50
	virtual void DoBuildingAdded(cISC4BuildingOccupant *building);           // 0x00426060
	virtual void DoBuildingChanged(cISC4BuildingOccupant *building);         // 0x0042C020
	virtual void DoBuildingRemoved(cISC4BuildingOccupant *building, uint32_t reason);   // 0x0042C940
	virtual void DoFireAdded(float x, float z);                              // 0x00426120
	virtual void DoPipeBurst(float x, float z);                              // 0x004261D0
	virtual void DoTornado(float x, float z);                                // 0x00426280
	virtual void DoDisaster(uint32_t type, int32_t cellX, int32_t cellZ);    // 0x00426330
	virtual void DoNeighborConnectionRemoved(int32_t cellX, int32_t cellZ);  // 0x00426460
	virtual int32_t DistanceToClosest(uint32_t buildingType);                // slot 50, 0x00427600
	virtual int32_t DistanceToClosestSpecial(uint32_t buildingType);         // 0x00426AE0
	virtual SC4Percentage LocalSchoolGrade(uint32_t occupantGroup);          // 0x00429FE0
	virtual SC4Percentage LocalHospitalGrade(uint32_t occupantGroup);        // 0x0042A200
	virtual void PlayNightSound();                                           // 0x00426EC0
	virtual bool GetCurrentScreenLocationXY(int32_t *x, int32_t *y);         // 0x00425F20
	virtual void GetJobTitle(cISC4BuildingOccupant *job, cIGZString &title); // slot 27, 0x00424BD0
	virtual bool RequestToPlaySound();                                       // slot 56, 0x00424DE0
	virtual bool SetCar(const cISCResExemplar *exemplar);                    // 0x00426660
	virtual bool SetPedestrian(const cISCResExemplar *exemplar);             // 0x004272B0
	virtual uint32_t GetModelButtonBitmapID(bool pedestrian);                // 0x00429CB0
	virtual cISC4MySimBalloonAdvice *GetNextBalloonAdvice();                 // slot 60, 0x004275E0
	virtual cISC4MySimBalloonAdvice *GetNextBalloonEventAdvice();            // 0x004275F0
	virtual cISC4MySimBalloonAdvice *GetCurrentBalloonAdvice() const;        // 0x00427410
	virtual cISC4MySimBalloonAdvice *GetCurrentBalloonEventAdvice() const;   // 0x00427440
	virtual bool CanUDriveIt();                                              // 0x00426A00
	virtual bool EnterUDriveIt();                                            // 0x00426A20
	virtual bool ExitUDriveIt();                                             // 0x00426A40
	virtual bool CreateDispatchTool();                                       // 0x00426830
	virtual bool ActivateLuaContext();                                       // slot 68, 0x00429830

	int32_t DistanceToOccupant(cISC4Occupant *occupant);                     // 0x00424B80, from the residence. The name is that of a Mac build, the match is not certain
	static void CancelViewInput();                                           // 0x00425150
	int32_t PickIdleOffset();                                                // 0x004258F0
	bool is_pylon_location(const cSC4MySimDispatch::cLocation &location);    // 0x004259E0
	bool FindNewJob();                                                       // 0x00425A30
	void RemoveHomeSound();                                                  // 0x00426000
	bool ReleasePylon();                                                     // 0x00426480, our name
	cGZPersistResourceKey GetRandomWalkModelKey();                           // 0x00426760, the name is not certain
	bool CreateChangeHouseTool();                                            // 0x004268C0
	bool CreateChangeJobTool();                                              // 0x00426970
	bool MoveOut();                                                          // 0x00426BA0
	bool DispatchCommute();                                                  // 0x00426CE0
	void PlayHomeSound(uint32_t soundID);                                    // 0x00426DF0
	void PlayNoCommuteSound();                                               // 0x00426EA0, our name
	void LeaveCity();                                                        // 0x00426FA0
	void StartGhostEffect();                                                 // 0x00427030
	bool pop_balloon_queue(int32_t queue, int32_t flags);                    // 0x00427490
	cISC4MySimBalloonAdvice *get_next_balloon(int32_t queue);                // 0x00427540, the name is not certain
	void empty_all_balloon_queues();                                         // 0x00427690
	void push_balloon_queue(int32_t queue, int32_t index);                   // 0x004276E0
	void UpdateTripVariables(int32_t fromX, int32_t fromZ, int32_t toX, int32_t toZ, bool unknown);   // 0x00427770
	void simulate_balloons(bool all);                                        // 0x00428590
	void Die();                                                              // 0x00428900
	bool InitFromTuning();                                                   // 0x00428970
	void CreateLuaTable();                                                   // 0x00429040
	void UpdateQuickVariables();                                             // 0x00429080
	void UpdateLocalBuildings();                                             // 0x0042A420
	void UpdateVariables();                                                  // 0x0042AA40
	void QuitJob();                                                          // 0x0042C050
	void init_balloons();                                                    // 0x0042C0E0
	void FailCommute();                                                      // 0x0042C8E0
	void Retire();                                                           // 0x0042CA30, our name
	void Spawn();                                                            // 0x0042CA60
	void IncreaseWealth();                                                   // 0x0042CAD0
	bool CheckCommute();                                                     // 0x0042D9E0
	void ResetAdvisorState();                                                // 0x0042DBF0

	static cRZAutoRefCount<cISC4ViewInputControl> mspViewInputControl;       // 0x00B20E0C, the tool of a Sim that is active

protected:
	friend struct cSC4MySimLayout;
	uint8_t mSlot;                                     // +0xBC, GetSlot
	int32_t mState;                                    // +0xC0, 0: not in the city, 1: moved in, 2: at home, 3: at work, 4: on the way to work, 5: on the way home, 6: sent elsewhere (0x0042D150)
	cRZAutoRefCount<cISC4BuildingOccupant> mResidence; // +0xC4
	int32_t mResidenceCellX;                           // +0xC8
	int32_t mResidenceCellZ;                           // +0xCC
	cS3DVector3 mResidencePosition;                    // +0xD0
	cRZAutoRefCount<cISC4Lot> mResidenceLot;           // +0xDC
	cRZAutoRefCount<cISC4BuildingOccupant> mJob;       // +0xE0
	cRZAutoRefCount<cISC4RegionalCity> mJobCity;       // +0xE4, the neighbour city with the job; then there is no mJob
	int32_t mJobCityX;                                 // +0xE8, its place in the region
	int32_t mJobCityZ;                                 // +0xEC
	int32_t mJobCellX;                                 // +0xF0
	int32_t mJobCellZ;                                 // +0xF4
	cRZAutoRefCount<cIGZUnknown> mField_0xF8;          // Shutdown calls slot 13 with 0 before it lets go; nothing read so far sets it
	int32_t mDaysWithoutJob;                           // +0xFC, counted by simulate_day
	cGZPersistResourceKey mVehicleKey;                 // +0x100, GetVehicleKey
	int32_t mWealth;                                   // +0x10C, GetWealth
	uint16_t mGeneration;                              // +0x110, 1 when the Sim moves in
	uint8_t mSign;                                     // +0x112, GetSign
	bool mIsMale;                                      // +0x113, IsMale
	cRZString mBio;                                    // +0x114, GetBio
	uint8_t mAge;                                      // +0x128, GetAge
	uint8_t mBirthMonth;                               // +0x129, 0 to 11: simulate_month counts mAge up in it
	uint32_t mBitmapID;                                // +0x12C, GetBitmapID. 0: the picture is the file mBitmapFile
	cRZString mBitmapFile;                             // +0x130, GetBitmapFile
	cRZAutoRefCount<cISC4WinCalloutBox> mResidenceBox; // +0x144, made by ShowResidence
	bool mResidenceShown;                              // +0x148, ShowResidence, HideResidence
	uint8_t mField_0x149;                              // only the constructor touches it
	cRZAutoRefCount<cIGZUnknown> mField_0x14C;         // only the constructor and the destructor touch it
	int32_t mTrackHandle;                              // +0x150, get_track_handle while there is no dispatch
	int32_t mCommuteCost;                              // +0x154, CheckCommute: cost of the path from the residence to the job
	bool mRetired;                                     // +0x158
	uint32_t mLastLocalDisaster;                       // +0x15C, DoBuildingRemoved: type of the last reported disaster, when the residence or the job was lost in one
	bool mCheckCommute;                                // +0x160, the next simulate_day calls CheckCommute
	int32_t mLuaTable;                                 // +0x164, reference to the table of this Sim in mLua
	cRZAutoRefCount<cRZString> mHomeName;              // +0x168, GetHomeName
	cRZAutoRefCount<cRZString> mJobName;               // +0x16C, GetJobName
	cRZAutoRefCount<cRZString> mJobTitle;              // +0x170, GetJobTitle
	cRZAutoRefCount<cRZString> mJobCityName;           // +0x174
	cRZAutoRefCount<cRZString> mNameWithGeneration;    // +0x178, GetPersonalName
	float mEQ;                                         // +0x17C, GetEQAsText
	float mHQ;                                         // +0x180, GetHQAsText
	cRZAutoRefCount<cIGZUnknown> mField_0x184;
	cRZAutoRefCount<cIGZUnknown> mField_0x188;
	cRZAutoRefCount<cISC4VisualEffect> mGhostEffect;   // +0x18C, StartGhostEffect
	cRZRandom mRandom;                                 // +0x190
	float mEQHistory[6];                               // +0x1A8, one value a month (simulate_month)
	float mHQHistory[6];                               // +0x1C0
	uint8_t mEQHistoryIndex;                           // +0x1D8, the oldest value, the next to be replaced
	uint8_t mHQHistoryIndex;                           // +0x1D9
	float mEQChange;                                   // +0x1DC, against the oldest value
	float mHQChange;                                   // +0x1E0
	bool mInitialized;                                 // +0x1E4
	std::map<uint32_t, int32_t> *mBuildingDistances;   // +0x1E8, building type -> distance to the nearest one (UpdateLocalBuildings, DistanceToClosest)
	cRZAutoRefCount<cISC4PropOccupant> mHomeSound;     // +0x1EC, PlayHomeSound, RemoveHomeSound
	cRZAutoRefCount<cISCLua> mLua;                     // +0x1F0, the script of the advisors (Init)
	cRZAutoRefCount<cRZString> mUnknownText;           // +0x1F4, the result of GetHomeName, GetJobName and GetJobTitle when nothing is known
	cRZAutoRefCount<cRZString> mUnemployedText;        // +0x1F8, the one of GetJobName and GetJobTitle without a job
	cRZAutoRefCount<cRZString> mRetiredText;           // +0x1FC, the one of both when mRetired is set
	int32_t mBalloonTime;                              // +0x200, copied into cBalloonInfo; only the constructor sets it, to 0
	uint32_t mPedestrianButtonID;                      // +0x204, GetModelButtonBitmapID(true)
	uint32_t mCarButtonID;                             // +0x208, GetModelButtonBitmapID(false)
	cRZAutoRefCount<cSC4MySimDispatch> mDispatch;      // +0x20C
	bool mLocationShown;                               // +0x210, ShowLocation, HideLocation. No balloon is pushed while it is false
	std::vector<cBalloonInfo> mBalloons;               // +0x214
	std::multimap<int32_t, int32_t> mEventBalloons;    // +0x220, event ID -> index in mBalloons
	std::list<int32_t> mAdviceQueue;                   // +0x22C, queue 2: indices in mBalloons
	std::list<int32_t> mEventQueue;                    // +0x230, queue 1
	int32_t mNextBalloon;                              // +0x234, the balloon that simulate_balloons looks at next
	cRZAutoRefCount<cSC4MySimBalloonWinProc> mBalloonWinProc;   // +0x238
	int32_t mDefaultCarModel;                          // +0x23C, MYSIM_TRIP_DEFAULT_CAR_MODEL of the tuning constants
	int32_t mLocalAreaSize;                            // +0x240, MYSIM_TRIP_LOCAL_AREA_SIZE there
	bool mDispatchToolActive;                          // +0x244, between DispatchToolBegin and DispatchToolEnd
	bool mPylonLocked;                                 // +0x245, DispatchToolLockPylon
	cRZAutoRefCount<cISC4PylonOccupant> mPylon;        // +0x248, marks the place the Sim is sent to
	cGZPersistResourceKey mCarKey;                     // +0x24C, SetCar
	cGZPersistResourceKey mPedestrianKey;              // +0x258, SetPedestrian
	int32_t mLastTripUpdateDay;                        // +0x264, simulate_day: UpdateTripVariables once a day
	cRZTimer mPylonTimer;                              // +0x268, simulate_day takes the pylon away after 5 seconds
	cRZTimer mBalloonTimer;                            // +0x280, simulate_balloons while the game is paused (0x0042D150)
	int32_t mDispatchDay;                              // +0x298, mDay when DispatchToolLockPylon sent the Sim away
	uint32_t mLastSoundTime;                           // +0x29C, RequestToPlaySound: at most one sound in 4 seconds
	cRZTimer mSoundTimer;                              // +0x2A0
};

// compile-time checks of the layout
struct cSC4MySimLayout
{
	typedef char Location[sizeof(cSC4MySimDispatch::cLocation) == 0x28 ? 1 : -1];
	typedef char Dispatch[offsetof(cSC4MySimDispatch, mTrackHandle) == 0x3C ? 1 : -1];
	typedef char Balloon[sizeof(cSC4MySim::cBalloonInfo) == 0x0C ? 1 : -1];
	typedef char Slot[offsetof(cSC4MySim, mSlot) == 0xBC ? 1 : -1];
	typedef char Lot[offsetof(cSC4MySim, mResidenceLot) == 0xDC ? 1 : -1];
	typedef char Bio[offsetof(cSC4MySim, mBio) == 0x114 ? 1 : -1];
	typedef char Box[offsetof(cSC4MySim, mResidenceBox) == 0x144 ? 1 : -1];
	typedef char EQ[offsetof(cSC4MySim, mEQ) == 0x17C ? 1 : -1];
	typedef char History[offsetof(cSC4MySim, mEQHistory) == 0x1A8 ? 1 : -1];
	typedef char Distances[offsetof(cSC4MySim, mBuildingDistances) == 0x1E8 ? 1 : -1];
	typedef char DispatchField[offsetof(cSC4MySim, mDispatch) == 0x20C ? 1 : -1];
	typedef char Queue[offsetof(cSC4MySim, mEventQueue) == 0x230 ? 1 : -1];
	typedef char Pylon[offsetof(cSC4MySim, mPylon) == 0x248 ? 1 : -1];
	typedef char Timer[offsetof(cSC4MySim, mPylonTimer) == 0x268 ? 1 : -1];
	typedef char Sound[offsetof(cSC4MySim, mSoundTimer) == 0x2A0 ? 1 : -1];
	typedef char Size[sizeof(cSC4MySim) == 0x2B8 ? 1 : -1];
};

#endif
