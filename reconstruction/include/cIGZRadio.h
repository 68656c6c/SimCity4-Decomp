#ifndef SC4_CIGZRADIO_H
#define SC4_CIGZRADIO_H
// cIGZRadio: 37 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 6, 8, 25, 26, 29, 30, 31, 33, 35, 36 is not the one of gzcom-dll: the program returns something else, or nothing.
// Slot 13 takes void * (gzcom-dll: void **), slot 16 uint32_t, slots 32 and 33 take cRZString (gzcom-dll: cIGZString).
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cRZString;
class cI206077D2;

class cIGZRadioStation;
class cIGZString;

class cIGZRadio : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool OnIdle() = 0;
	virtual cI206077D2 *GetRadioSound() = 0;
	virtual bool PlaySong(const cIGZString &sSongName) = 0;
	virtual void PlayNextSong(bool bUnknown) = 0;
	virtual bool GetCurrentStation(uint32_t &dwStationID) = 0;   // slot 10
	virtual bool GetCurrentStation(char *pszStationName) = 0;   // slot 9
	virtual cIGZRadioStation *GetStation(uint32_t dwStationID) = 0;   // slot 12
	virtual bool SetStation(uint32_t dwStationID) = 0;   // slot 14
	virtual cIGZRadioStation *GetStation(const char *pszStationName) = 0;   // slot 11
	virtual bool SetStation(const char *pszStationName, void *pFadeOptions) = 0;   // slot 13
	virtual int32_t GetVolume() = 0;
	virtual bool SetVolume(uint32_t nVolume) = 0;
	virtual int32_t GetStationCount() = 0;
	virtual bool IsStationAvailable(const char *pszStationName) = 0;
	virtual bool AddStation(cIGZRadioStation *pStation) = 0;
	virtual bool RemoveStation(cIGZRadioStation *pStation, bool bRelease) = 0;   // slot 21
	virtual bool RemoveStation(const char *pszStationName, bool bRelease) = 0;   // slot 20
	virtual bool RemoveAllStations(bool bRelease) = 0;
	virtual bool TurnOn(bool bToggle) = 0;
	virtual bool IsOn() = 0;
	virtual void Mute(bool bToggle) = 0;
	virtual bool GetOption(int32_t nRadioOption) = 0;
	virtual void SetOption(bool bSet, int32_t nRadioOption) = 0;   // 0x008D2B74 pops 8 bytes
	virtual bool GetRadioDirectory(cIGZString &sPath) = 0;
	virtual cIGZString &SetRadioDirectory(const cIGZString &sPath) = 0;
	virtual void SetOnDemandState(bool bState) = 0;   // slot 30
	virtual void StopPlayback() = 0;
	virtual bool GetCurrentSong(cRZString &sSongName) = 0;
	virtual void SetCurrentSong(const cRZString &sSongName) = 0;
	virtual bool IsPlaying() = 0;
	virtual void ReadSettings(void *pRadioSettings) = 0;
	virtual void WriteSettings(void *pRadioSettings) = 0;
};

#endif
