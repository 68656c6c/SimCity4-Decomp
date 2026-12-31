// flags: o1
// cRZRadio (service id 0x1D07B39F, ctor 0x008D35AB, size 0x90): the radio service.
// Bases: cRZSystemService (+0, cRZUnknown at +4), cIGZRadio (+0x1C, vtable 0x00ACC310),
// the sound event handler cISndHandler (+0x20, vtable 0x00ACC2FC). Methods that override cIGZRadio
// virtuals only are compiled with the secondary this. Names from the Mac build / gzcom.
#include <string>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include "cRZString.h"
#include "cIGZSystemService.h"
#include "cRZSystemService.h"
#include "cIGZRadio.h"
#include "cISnd5B523BA4.h"
#include "cRZRadio.h"

struct sStr78_008D319B;

struct sStr78_008D319B   // a string temporary whose destructor is the plain one
{
	uint32_t vp;
	std::string s;
	uint32_t rc;
	sStr78_008D319B(const std::string &src);   // 0x00408B90
};

// the radio sound object (+0x6C) and the interface 0x09D002D2 of it
template <class B, int N> struct IdxB_008D319B {};
template <class B, int N> struct FillOn_008D319B : FillOn_008D319B<B, N - 1> { virtual void f(IdxB_008D319B<B, N>) = 0; };
template <class B> struct FillOn_008D319B<B, 0> : B { };


// the framework (0x008793EC): slots 9-12


// the parameters as this function asks for the busy state
struct BusyState_008D319B { bool active; operator bool() const { return active; } };
__forceinline BusyState_008D319B IsBusy_008D319B(cISndParams *data) { BusyState_008D319B state = { data->GetData1() != 0 }; return state; }

// a station seen through slot 23 (start playing a selection of a kind)
class cStationX_008D319B : public FillOn_008D319B<cIGZRadioStation, 8>
{
public:
	virtual void PlayKind(uint32_t kind) = 0;
};

class cIGZService0054B7D5;

#pragma code_seg(".text$008D319B")
bool cRZRadio::DoEvent(cISnd5B523BA4 *event)
{
	bool handled = false;
	cISndParams *data = event->GetParams();
	switch (event->GetId())
	{
	case 0xab186e5:
		sound->Stop();
		handled = true;
		break;
	case 0xab1a61e:
		{
			uint32_t v = data->GetData1();
			volume = v;
			if (sound && !b89)
				sound->SetVolume(v);
			handled = true;
		}
		break;
	case 0x4ab186e9:
		if (sound && sound->IsPlaying())
		{
			uint32_t x = sound->GetVolume();
			sound->FadeVolume(x, data->GetData1(), data->GetData2(), true);
			b71 = true;
		}
		handled = true;
		break;
	case 0x6ab1a480:
		if (sound && (IsBusy_008D319B(data) || !sound->IsPlaying()))
		{
			sound->Stop();
			if (!stations.empty())
			{
				cIGZRadioStation *st = stations[current];
				*((uint8_t *)st + 0x24) = 0;
				((cStationX_008D319B *)st)->PlayKind(0);
			}
			handled = true;
		}
		break;
	case 0xeab186df:
		if (data->GetHasString())
		{
			sound->Stop();
			cRZString *s = 0;
			data->GetString(0x89b7dc8, (void **)&s);
			ApplyVolume(s);
			if (s)
				s->Release();
		}
		handled = true;
		break;
	case 0xeab1a483:
		if (sound)
		{
			playing = sound->IsPlaying();
			b89 = sound->IsFading();
		}
		handled = true;
		break;
	}
	return handled;
}

#pragma code_seg()
