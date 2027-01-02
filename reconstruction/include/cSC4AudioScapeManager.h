#ifndef SC4_CSC4AUDIOSCAPEMANAGER_H
#define SC4_CSC4AUDIOSCAPEMANAGER_H
// cSC4AudioScapeManager: the background sounds of things in the city. A layer holds sounds of one kind (traffic, for example) and the places where
// they come from. Places that are close together form a group, and a group plays the sounds of its layer that fit the number of its places.
// 0x98 bytes, constructor 0x004F6140, destructor 0x004F62C0.
// Names of functions and types: those of the Mac build (names/mac64_pairs.tsv and mac64_pairs_2.tsv; some are only likely).
// CenterRemovePosition, HandleSound, _Start and _UpdateLayerGroup have no address there; they are matched by what they do.
// Names of members are ours; the comments say what shows them.
#include <list>
#include <vector>
#include "cIGZMessageTarget2.h"
#include "cIGZSndSys.h"
#include "cIGZSystemService.h"
#include "cISC4AudioScapeManager.h"
#include "cRZAutoRefCount.h"
#include "cRZCriticalSection.h"
#include "cRZString.h"
#include "cRZTimer.h"
#include "cS3DVector3.h"
#include "RZNodePool.h"
#include "SC4Rect.h"

class cSC4AudioScapeManager : public cISC4AudioScapeManager, public cIGZSystemService, public cIGZMessageTarget2
{
public:
	struct tLayer;

	// a sound of a layer, 0x18 bytes (0x004F5E30)
	struct tSoundDef
	{
		tSoundDef() : minInstances(1), maxInstances(0x7FFFFFFF), field_0x08(0), soundID(0), field_0x10(false), radius(50.0f) {}

		uint32_t minInstances;   // +0x00, a group plays the sound when its mInstanceCount is at least this (0x004F6AB0)
		uint32_t maxInstances;   // +0x04, and at most this many
		int32_t field_0x08;      // +0x08, the fourth argument of RegisterLayerSound
		uint32_t soundID;        // +0x0C
		bool field_0x10;         // +0x10, the third argument of RegisterLayerSound
		float radius;            // +0x14, set by InsertInstance 0x004F7300
	};

	// one place, 0x10 bytes. It takes a whole block of the pool for groups (0x004F7300)
	struct tInstance
	{
		tInstance() : id(0), position(0.0f, 0.0f, 0.0f) {}

		uint32_t id;
		cS3DVector3 position;    // +0x04
	};

	// places that are close together, 0x4C bytes from the pool (0x004F52D0 makes its pages)
	struct tGroup
	{
		enum { kVolumeCount = 2 };

		tGroup();                                                  // 0x004F5CD0
		void *operator new(size_t size);                           // from gAudioScapePool; the two sources that make groups have the body
		void operator delete(void *group);

		void CenterAddPosition(const cS3DVector3 &position);       // 0x004F5520
		void CenterRemovePosition(const cS3DVector3 &position);    // 0x004F55A0
		int32_t SetVolume(uint32_t index, uint32_t volume);        // 0x004F56B0, returns mVolume
		void UpdatePositions();                                    // 0x004F5900, tells the sound system where the sounds are
		bool IsPlaying(const tSoundDef *sound) const;              // 0x004F5970, our name
		bool _Start(tSoundDef *sound);                             // 0x004F6050
		bool _Stop(tSoundDef *sound);                              // 0x004F5AF0
		bool StopAllSounds();                                      // 0x004F5B80
		bool RemoveAllInstances();                                 // 0x004F5BF0
		bool RemoveInstance(uint32_t instanceID);                  // 0x004F5C70

		// starts the sound if the group has the right number of places for it, stops it if not
		void HandleSound(tSoundDef *sound)
		{
			if (mInstanceCount >= sound->minInstances && mInstanceCount <= sound->maxInstances)
				_Start(sound);
			else
				_Stop(sound);
		}

		// the same for all sounds of the layer, then UpdatePositions
		void HandleSounds(const tLayer *layer);

		int32_t UpdateVolume()
		{
			mVolume = mVolumes[0];
			for (int i = 1; i < kVolumeCount; ++i)
				mVolume *= mVolumes[i];
			mVolume /= 1024;
			return mVolume;
		}

		cS3DVector3 mCenter;                 // +0x00, mPositionSum / mPositionCount; after a removal the sum is divided by the old count
		cS3DVector3 mPositionSum;            // +0x0C
		int32_t mPositionCount;              // +0x18
		int32_t mUseCount;                   // +0x1C, 0x004F6C80 counts up; 0x004F7850 marks the groups it has taken with it
		float mRadius;                       // +0x20
		std::list<tInstance *> mInstances;   // +0x24
		std::list<tSoundDef *> mSounds;      // +0x28, copies of the sounds that play
		uint32_t mTimeLeft;                  // +0x2C, OnTick deletes the group when it reaches 0
		uint32_t mInstanceCount;             // +0x30, number of places in mInstances; stays 0 in a layer with kNoInstances
		int32_t mSoundCount;                 // +0x34
		int32_t mVolumes[kVolumeCount];        // +0x38, 1024 is the full volume
		int32_t mTargetVolumes[kVolumeCount];  // +0x40, OnTick moves mVolumes there
		int32_t mVolume;                     // +0x48, the product of mVolumes / 1024 (0x004F6050)
	};

	// 0x34 bytes, made by CreateLayer 0x004F64F0
	struct tLayer
	{
		enum
		{
			kRegisterOwnSound = 1,   // CreateLayer registers the sound that has the ID of the layer
			kNoInstances = 4,        // the groups count places, but do not keep them (0x004F7300, 0x004F6C80)
			kKeepGroups = 0x10       // Clear keeps the groups that still have places, and removes the places (0x004F5F20)
		};

		tLayer();                      // 0x004F6340

		bool UnregisterAllSounds();    // 0x004F5AB0
		bool Clear();                  // 0x004F5F20

		// The program shifts the flags, inverts them and tests the lowest bit (0x004F7428, 0x004F6D82), which gives the same result as !(mFlags & kNoInstances) with other code.
		bool KeepsInstances() const { return !((mFlags >> 2) & 1); }

		cRZString mName;                   // +0x00
		int32_t field_0x14;
		uint32_t mID;                      // +0x18
		std::list<tGroup *> mGroups;       // +0x1C
		int32_t mGroupCount;               // +0x20
		uint32_t mFlags;                   // +0x24
		std::list<tSoundDef *> mSounds;    // +0x28
		float mRadius;                     // +0x2C, of new groups
		int32_t mInstanceCount;            // +0x30
	};

	// the groups of one cell of the grid that _GetDistributedGroupPositionsAvg lays over its rectangle: the sum of their centres and their number
	struct tSortingBin
	{
		cS3DVector3 sum;
		int32_t count;
	};

	// Locks for its lifetime. The first word is never written.
	class tLock
	{
	public:
		tLock(cIGZCriticalSection *section) : mSection(section) { mSection->Lock(); }
		~tLock() { mSection->Unlock(); }

	private:
		uint32_t field_0x00;
		cIGZCriticalSection *mSection;
	};

	cSC4AudioScapeManager();                                   // 0x004F6140
	virtual ~cSC4AudioScapeManager();                          // 0x004F62C0

	// cIGZUnknown
	bool QueryInterface(uint32_t riid, void **ppvObj);         // 0x004F5210
	uint32_t AddRef();
	uint32_t Release();                                        // 0x004F5270

	// cISC4AudioScapeManager
	bool Init();                                               // 0x004F53E0
	bool Shutdown();                                           // 0x004F5700
	bool CreateLayer(const cIGZString &name, uint32_t layerID, uint32_t flags, float radius);   // 0x004F64F0
	bool DestroyLayer(uint32_t layerID);                       // 0x004F6A00
	bool ClearLayer(uint32_t layerID);                         // 0x004F65C0
	bool ClearAllLayers(uint32_t flags, bool keepGroups);      // 0x004F6620
	bool GetDistributedGroupPositionsAvgIntersected(uint32_t layerID, uint32_t otherLayerID, SC4Rect<float> &rect, cS3DVector3 *positions, int32_t &count,
		int32_t &total, bool clip);                            // 0x004F7850
	bool GetDistributedGroupPositionsAvg(uint32_t layerID, SC4Rect<float> &rect, cS3DVector3 *positions, int32_t &count, int32_t &total, bool clip);   // 0x004F7AF0
	bool GetGroupPositions(uint32_t layerID, cS3DVector3 *positions, int32_t &count, int32_t &total);   // 0x004F57B0
	bool InsertInstance(uint32_t layerID, uint32_t instanceID, const cS3DVector3 &position, float radius);   // 0x004F51E0
	bool InsertInstance(uint32_t layerID, uint32_t soundID, bool, uint32_t instanceID, const cS3DVector3 &position, float radius);   // 0x004F7300
	bool RemoveInstance(uint32_t layerID, uint32_t instanceID);   // 0x004F6B30
	bool UpdateInstance(uint32_t layerID, uint32_t instanceID, const cS3DVector3 &position, float radius);   // 0x004F7510
	bool RegisterLayerSound(uint32_t layerID, uint32_t soundID, bool, int32_t, int32_t minInstances, int32_t maxInstances);   // 0x004F5E30
	bool UnregisterLayerSound(uint32_t layerID, uint32_t soundID);   // 0x004F5A20

	// cIGZSystemService
	uint32_t GetServiceID();
	void SetServiceID(uint32_t serviceID);
	int32_t GetServicePriority();
	bool IsServiceRunning();                                   // 0x004F6240
	void SetServiceRunning(bool running);                      // 0x004F6250
	bool OnTick(uint32_t totalTickFrames);                     // 0x004F67C0
	bool OnIdle(uint32_t totalIdleFrames);
	int32_t GetServiceTickPriority();

	// cIGZMessageTarget2
	bool DoMessage(cIGZMessage2 *message);

	bool FindLayer(uint32_t layerID, tLayer **layer);          // 0x004F58B0, our name
	bool IsNewInstance(tLayer *layer, uint32_t instanceID);   // 0x004F5860, our name: no group of the layer has this place
	bool _AddInstanceToCorrectGroup(tLayer *layer, tSoundDef *sound, tInstance *instance, const cS3DVector3 &position, float radius, bool create);   // 0x004F6C80
	void _UpdateLayerGroup(tLayer *layer, tSoundDef *sound, tGroup *group);   // 0x004F6AB0
	bool _GetDistributedGroupPositionsAvg(tLayer *layer, SC4Rect<float> &rect, cS3DVector3 *positions, int32_t &count, int32_t &total, bool clip);   // 0x004F6E60

	cRZAutoRefCount<cIGZSndSys> mSndSys;         // +0x0C
	cRZAutoRefCount<cIGZUnknown> mSoundManager;  // +0x10, service 0x1AF85BFB, interface 0x3AF85BB7
	bool mInitialized;                           // +0x14
	int32_t mRefCount;                           // +0x18
	int32_t field_0x1C;
	cRZTimer mTimer;                             // +0x20
	uint32_t mLastTick;                          // +0x38, time of the last OnTick
	cRZCriticalSection mSection_0x3C;
	cRZCriticalSection mLayerSection;            // +0x44, for mLayers
	cRZCriticalSection mFadingSection;           // +0x4C, for mFadingGroups
	std::list<tLayer *> mLayers;                 // +0x54
	std::list<tGroup *> mFadingGroups;           // +0x58, OnTick deletes them when their time is over
	std::list<tGroup *> mList_0x5C;
	cS3DVector3 mVector_0x60;
	cS3DVector3 mVector_0x6C;
	int32_t field_0x78;
	int32_t field_0x7C;
	uint32_t mServiceID;                         // +0x80, 0x49E50BA1
	bool mServiceRunning;                        // +0x84
	std::vector<tSortingBin> mSortingBins;       // +0x88
};

__forceinline void cSC4AudioScapeManager::tGroup::HandleSounds(const tLayer *layer)
{
	for (std::list<tSoundDef *>::const_iterator it = layer->mSounds.begin(), last = layer->mSounds.end(); it != last; ++it)
	{
		if (*it)
			HandleSound(*it);
	}
	UpdatePositions();
}

extern cRZAutoRefCount<cIGZSndSys> gSndSys;                  // 0x00B21AEC, set by Init
extern cBlockPool<0x2000, 0x40000050> gAudioScapePool;       // 0x00B098A8, for tGroup and tInstance

inline void cSC4AudioScapeManager::tGroup::operator delete(void *group) { gAudioScapePool.Free(group); }

// 0x004F5610, tells the sound system to start a sound. playingID is the address of the tSoundDef copy (0x004F6050); the third argument is not used.
bool _PostStart(uint32_t soundID, uint32_t playingID, bool, uint32_t volume);

typedef char cSC4AudioScapeManager_size[sizeof(cSC4AudioScapeManager) == 0x98 ? 1 : -1];
typedef char cSC4AudioScapeManager_tGroup_size[sizeof(cSC4AudioScapeManager::tGroup) == 0x4C ? 1 : -1];
typedef char cSC4AudioScapeManager_tLayer_size[sizeof(cSC4AudioScapeManager::tLayer) == 0x34 ? 1 : -1];
typedef char cSC4AudioScapeManager_tSoundDef_size[sizeof(cSC4AudioScapeManager::tSoundDef) == 0x18 ? 1 : -1];

#endif
