// flags: o1
// cGZSndSys (class name from the Mac build; class ID 0xE41CE9FD, created by director
// 0xE9D3A40B, constructor 0x00968773, 0x128 bytes): the sound service 0x106077D2.
// It is a dispatcher: it holds lists of child objects (the sound backends) and
// forwards listener, environment and per-sound settings to them while keeping
// copies of the values itself. Six interfaces: the service 0x106077D2 (primary,
// vtable 0x00AD7180), cIGZSystemService (+4, 0x00AD714C), cIGZMessageTarget2
// (+8, 0x00AD713C), the listener 0x406077D2 (+0xC, 0x00AD7110), the
// environment 0x5B30E7B3 (+0x10, 0x00AD70DC) and 0xAB79E31C (+0x14,
// 0x00AD70C8). The other names are inferred.
#include <windows.h>
#include <string.h>
#include <string>
#include <list>
#include <map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZCriticalSection.h"
#include "cRZTimer.h"
#include "models/RZSysServPtr.h"
#include "cIGZMessage2.h"
#include "cIGZMessageTarget2.h"
#include "cISndChild.h"
#include "cISndEnvironment.h"
#include "cISndHandler.h"
#include "cISndListener.h"
#include "cISndMaster.h"
#include "cISndMixer.h"
#include "cISndService.h"
#include "cIGZSystemService.h"
#include "cGZSndSys.h"

#pragma code_seg(".text$00966792")
uint32_t cGZSndSys::AddRef()
{
	return ++refCount;
}

#pragma code_seg(".text$00966799")
uint32_t cGZSndSys::Release()
{
	if (refCount <= 1)
	{
		delete this;
		return 0;
	}
	return --refCount;
}

#pragma code_seg(".text$009667B3")
void cGZSndSys::SetDataDirectory(cIGZString const &str)
{
	name.Copy(str);
	hasName = true;
}

#pragma code_seg(".text$009667CA")
void cGZSndSys::GetPosition(float *x, float *y, float *z)
{
	*x = listenerPos[0];
	*y = listenerPos[1];
	*z = listenerPos[2];
}

#pragma code_seg(".text$009667F1")
void cGZSndSys::GetOrientation(float *a, float *b, float *c, float *d, float *e, float *f)
{
	*a = listenerOri[0];
	*b = listenerOri[1];
	*c = listenerOri[2];
	*d = listenerOri[3];
	*e = listenerOri[4];
	*f = listenerOri[5];
}

#pragma code_seg(".text$0096683A")
void cGZSndSys::GetVelocity(float *x, float *y, float *z)
{
	*x = velocity[0];
	*y = velocity[1];
	*z = velocity[2];
}

#pragma code_seg(".text$009668EC")
void cGZSndSys::GetDopplerFactor(float *v)
{
	*v = valueA;
}

#pragma code_seg(".text$009668FB")
void cGZSndSys::GetRolloffFactor(float *v)
{
	*v = valueB;
}

#pragma code_seg(".text$0096690A")
void cGZSndSys::GetDistanceFactor(float *v)
{
	*v = valueC;
}

#pragma code_seg(".text$00966919")
uint32_t cGZSndSys::GetMasterVolume()
{
	return volume;
}

#pragma code_seg(".text$00966920")
bool cGZSndSys::EnableUpdates()
{
	forward = true;
	return true;
}

#pragma code_seg(".text$00966927")
bool cGZSndSys::DisableUpdates()
{
	forward = false;
	return true;
}

#pragma code_seg(".text$009676D2")
uint32_t cGZSndSys::GetUnknownC0()
{
	return sections.size();
}

#pragma code_seg(".text$0096831B")
bool cGZSndSys::GetFlag3D()
{
	return flag3D;
}

#pragma code_seg(".text$0096831F")
void cGZSndSys::SetFlag3D(bool value)
{
	flag3D = value;
}

#pragma code_seg(".text$00968329")
bool cGZSndSys::GetEnabledFlag()
{
	return flag3C;
}

#pragma code_seg(".text$0096832D")
void cGZSndSys::SetEnabledFlag(bool value)
{
	flag3C = value;
}

#pragma code_seg(".text$00968337")
cRZCriticalSection *cGZSndSys::GetCriticalSection()
{
	return &lock60;
}

#pragma code_seg(".text$00968345")
void cGZSndSys::SetTestMode(bool value)
{
	flag121 = value;
}

#pragma code_seg(".text$00968352")
bool cGZSndSys::GetTestMode()
{
	return flag121;
}

#pragma code_seg(".text$009683D9")
cIGZUnknown *cGZSndSys::GetObjectD8()
{
	return objectD8;
}

#pragma code_seg(".text$009683E0")
cIGZUnknown *cGZSndSys::GetObjectDC()
{
	return objectDC;
}

#pragma code_seg(".text$00966F31")
bool cGZSndSys::GetObjectD8Ref(cIGZUnknown **out)
{
	*out = objectD8;
	if (objectD8)
		objectD8->AddRef();
	return objectD8 != 0;
}

#pragma code_seg(".text$00966F63")
bool cGZSndSys::GetObjectDCRef(cIGZUnknown **out)
{
	*out = objectDC;
	if (objectDC)
		objectDC->AddRef();
	return objectDC != 0;
}

#pragma code_seg(".text$0096833B")
void cGZSndSys::SetServiceID(uint32_t id)
{
	serviceId = id;
}

#pragma code_seg(".text$00968303")
cISndListener *cGZSndSys::GetListenerInterface()
{
	return this;
}

#pragma code_seg(".text$0096830F")
cISndEnvironment *cGZSndSys::AsIGZSnd3DListenerEx()
{
	return this;
}

#pragma code_seg(".text$00967056")
bool cGZSndSys::SetPosition(float x, float y, float z)
{
	listenerPos[0] = x;
	listenerPos[1] = y;
	listenerPos[2] = z;
	cRZCriticalSectionHolder guard(lock98);
	InterlockedIncrement(&childrenBusy);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
	{
		cRZAutoRefCount<cISnd406077D2> child;
		if ((*it)->QueryInterface(0x406077D2, (void **)&child.p))
			child->SetPosition(x, y, z);
	}
	InterlockedDecrement(&childrenBusy);
	return true;
}

#pragma code_seg(".text$00967109")
bool cGZSndSys::SetOrientation(float a, float b, float c, float d, float e, float f)
{
	listenerOri[0] = a;
	listenerOri[1] = b;
	listenerOri[2] = c;
	listenerOri[3] = d;
	listenerOri[4] = e;
	listenerOri[5] = f;
	cRZCriticalSectionHolder guard(lock98);
	InterlockedIncrement(&childrenBusy);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
	{
		cRZAutoRefCount<cISnd406077D2> child;
		if ((*it)->QueryInterface(0x406077D2, (void **)&child.p))
			child->SetOrientation(a, b, c, d, e, f);
	}
	InterlockedDecrement(&childrenBusy);
	return true;
}

#pragma code_seg(".text$009671EC")
bool cGZSndSys::SetVelocity(float x, float y, float z)
{
	velocity[0] = x;
	velocity[1] = y;
	velocity[2] = z;
	cRZCriticalSectionHolder guard(lock98);
	InterlockedIncrement(&childrenBusy);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
	{
		cRZAutoRefCount<cISnd5B30E7B3> child;
		if ((*it)->QueryInterface(0x5B30E7B3, (void **)&child.p))
			child->SetVelocity(x, y, z);
	}
	InterlockedDecrement(&childrenBusy);
	return true;
}

#pragma code_seg(".text$0096742C")
bool cGZSndSys::SetDopplerFactor(float v)
{
	valueA = v;
	cRZCriticalSectionHolder guard(lock98);
	InterlockedIncrement(&childrenBusy);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
	{
		cRZAutoRefCount<cISnd5B30E7B3> child;
		if ((*it)->QueryInterface(0x5B30E7B3, (void **)&child.p))
			child->SetDopplerFactor(v);
	}
	InterlockedDecrement(&childrenBusy);
	return true;
}

#pragma code_seg(".text$009674BD")
bool cGZSndSys::SetRolloffFactor(float v)
{
	valueB = v;
	cRZCriticalSectionHolder guard(lock98);
	InterlockedIncrement(&childrenBusy);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
	{
		cRZAutoRefCount<cISnd5B30E7B3> child;
		if ((*it)->QueryInterface(0x5B30E7B3, (void **)&child.p))
			child->SetRolloffFactor(v);
	}
	InterlockedDecrement(&childrenBusy);
	return true;
}

#pragma code_seg(".text$0096754E")
bool cGZSndSys::SetDistanceFactor(float v)
{
	valueC = v;
	cRZCriticalSectionHolder guard(lock98);
	InterlockedIncrement(&childrenBusy);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
	{
		cRZAutoRefCount<cISnd5B30E7B3> child;
		if ((*it)->QueryInterface(0x5B30E7B3, (void **)&child.p))
			child->SetDistanceFactor(v);
	}
	InterlockedDecrement(&childrenBusy);
	return true;
}

#pragma code_seg(".text$00966861")
void cGZSndSys::GetAll(float *a0, float *a1, float *a2, float *a3, float *a4, float *a5,
	float *a6, float *a7, float *a8, float *a9, float *a10, float *a11)
{
	*a0 = listenerPos[0];
	*a1 = listenerPos[1];
	*a2 = listenerPos[2];
	*a6 = listenerOri[0];
	*a7 = listenerOri[1];
	*a8 = listenerOri[2];
	*a9 = listenerOri[3];
	*a10 = listenerOri[4];
	*a11 = listenerOri[5];
	*a3 = velocity[0];
	*a4 = velocity[1];
	*a5 = velocity[2];
}

#pragma code_seg(".text$0096729F")
bool cGZSndSys::SetAll(float a0, float a1, float a2, float a3, float a4, float a5,
	float a6, float a7, float a8, float a9, float a10, float a11)
{
	a0 = listenerPos[0];
	a1 = listenerPos[1];
	a2 = listenerPos[2];
	a6 = listenerOri[0];
	a7 = listenerOri[1];
	a8 = listenerOri[2];
	a9 = listenerOri[3];
	a10 = listenerOri[4];
	a11 = listenerOri[5];
	a3 = velocity[0];
	a4 = velocity[1];
	a5 = velocity[2];
	cRZCriticalSectionHolder guard(lock98);
	InterlockedIncrement(&childrenBusy);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
	{
		cIGZUnknown *item = *it;
		cRZAutoRefCount<cISnd406077D2> listener;
		if (item->QueryInterface(0x406077D2, (void **)&listener.p))
		{
			cRZAutoRefCount<cISnd5B30E7B3> env;
			if (item->QueryInterface(0x5B30E7B3, (void **)&env.p))
				env->SetVelocity(a3, a4, a5);
			listener->SetOrientation(a6, a7, a8, a9, a10, a11);
			listener->SetPosition(a0, a1, a2);
		}
	}
	InterlockedDecrement(&childrenBusy);
	return true;
}

#pragma code_seg(".text$009676D9")
bool cGZSndSys::Mixer03(uint32_t a, float b, uint32_t c, uint32_t d, uint32_t e)
{
	bool result = true;
	cRZCriticalSectionHolder guard(lock98);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
	{
		cRZAutoRefCount<cISndMixer> child;
		if ((*it)->QueryInterface(0xAB79E31C, (void **)&child.p))
			result = child->Mixer03(a, b, c, d, e) ? result : false;
	}
	return result;
}

#pragma code_seg(".text$00967764")
bool cGZSndSys::Mixer04(uint32_t a, float b)
{
	bool result = true;
	cRZCriticalSectionHolder guard(lock98);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
	{
		cRZAutoRefCount<cISndMixer> child;
		if ((*it)->QueryInterface(0xAB79E31C, (void **)&child.p))
			result = child->Mixer04(a, b) ? result : false;
	}
	return result;
}

#pragma code_seg(".text$00966FD9")
void cGZSndSys::CommitDeferredSettings()
{
	cRZCriticalSectionHolder guard(lock98);
	InterlockedIncrement(&childrenBusy);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
	{
		cRZAutoRefCount<cISnd406077D2> child;
		if ((*it)->QueryInterface(0x406077D2, (void **)&child.p))
			child->CommitDeferredSettings();
	}
	InterlockedDecrement(&childrenBusy);
}

// callback of FindPlayingGZSnd/IsSndPlaying: stops (returns false) at the sound with the
// wanted ID and hands it back
#pragma code_seg(".text$00966970")
bool FindSoundCallback(cIGZUnknown *item, uint32_t soundId, cI206077D2 **found)
{
	cI206077D2 *sound = 0;
	if (item->QueryInterface(0x206077D2, (void **)&sound) && sound->GetID() == soundId)
	{
		*found = sound;
		if (sound)
			sound->Release();
		return false;
	}
	if (sound)
		sound->Release();
	return true;
}

#pragma code_seg(".text$009669BE")
bool cGZSndSys::FindPlayingGZSnd(uint32_t soundId, uint32_t iid, void **out)
{
	cI206077D2 *found = 0;
	EnumerateTargets((tObjectCallback)FindSoundCallback, soundId, (uint32_t)&found);
	if (found)
		return found->QueryInterface(iid, out);
	return false;
}

#pragma code_seg(".text$009669F3")
bool cGZSndSys::IsSndPlaying(uint32_t soundId)
{
	cI206077D2 *found = 0;
	EnumerateTargets((tObjectCallback)FindSoundCallback, soundId, (uint32_t)&found);
	return found != 0;
}

#pragma code_seg(".text$00967641")
bool cGZSndSys::EnumerateTargets(tObjectCallback callback, uint32_t a, uint32_t b)
{
	cRZCriticalSectionHolder guard(lock88);
	InterlockedIncrement(&soundsBusy);
	bool result = true;
	tTargetList::iterator endA = soundsA.end();
	for (tTargetList::iterator it = soundsA.begin(); it != endA; ++it)
	{
		result = callback(*it, a, b);
		if (!result)
			break;
	}
	tTargetList::iterator endB = soundsB.end();
	for (tTargetList::iterator it = soundsB.begin(); it != endB; ++it)
	{
		result = callback(*it, a, b);
		if (!result)
			break;
	}
	InterlockedDecrement(&soundsBusy);
	return result;
}

#pragma code_seg(".text$00966F95")
bool cGZSndSys::IsRegisteredRenderer(cISndChild *child)
{
	bool found = false;
	cRZCriticalSectionHolder guard(lock98);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
		if (it->p == child)
			found = true;
	return found;
}

#pragma code_seg(".text$00967B1A")
uint32_t cGZSndSys::NumRenderers()
{
	return children.size();
}

#pragma code_seg(".text$00967819")
bool cGZSndSys::UnregisterRenderer(cISndChild *child)
{
	bool found = false;
	cRZCriticalSectionHolder guard(lock98);
	InterlockedIncrement(&childrenBusy);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
	{
		if (it->p == child)
		{
			children.erase(it);
			found = true;
			break;
		}
	}
	InterlockedDecrement(&childrenBusy);
	return found;
}

#pragma code_seg(".text$00966AB2")
bool cGZSndSys::PostEvent(uint32_t id, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26)
{
	cISnd5B523BA4 *sound = 0;
	if (CreateSound(id, 0x5B523BA4, (void **)&sound, 0, 0, 0, 0))
	{
		if (sound)
		{
			sound->GetParams()->SetP11(p11);
			sound->GetParams()->SetP16(p16);
			sound->GetParams()->SetP21(p21);
			sound->GetParams()->SetP26(p26);
			bool result = PostEvent(sound);
			if (sound)
				sound->Release();
			return result;
		}
	}
	else if (sound)
		sound->Release();
	return false;
}

#pragma code_seg(".text$00966B55")
bool cGZSndSys::PostEvent(uint32_t id, cIGZUnknown *p33, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26)
{
	cISnd5B523BA4 *sound = 0;
	if (CreateSound(id, 0x5B523BA4, (void **)&sound, 0, 0, 0, 0))
	{
		if (sound)
		{
			sound->GetParams()->SetP33(p33);
			sound->GetParams()->SetP11(p11);
			sound->GetParams()->SetP16(p16);
			sound->GetParams()->SetP21(p21);
			sound->GetParams()->SetP26(p26);
			bool result = PostEvent(sound);
			if (sound)
				sound->Release();
			return result;
		}
	}
	else if (sound)
		sound->Release();
	return false;
}

#pragma code_seg(".text$00966C15")
bool cGZSndSys::PostEvent(uint32_t id, cIGZString *p30, uint32_t, uint32_t, uint32_t, uint32_t)
{
	cISnd5B523BA4 *sound = 0;
	if (CreateSound(id, 0x5B523BA4, (void **)&sound, 0, 0, 0, 0))
	{
		if (sound)
		{
			sound->GetParams()->SetP30(p30);
			bool result = PostEvent(sound);
			if (sound)
				sound->Release();
			return result;
		}
	}
	else if (sound)
		sound->Release();
	return false;
}

#pragma code_seg(".text$00966C82")
bool cGZSndSys::Svc07(uint32_t id, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26)
{
	cRZCriticalSectionHolder guard(lock60);
	cISnd5B523BA4 *sound = 0;
	if (CreateSound(id, 0x5B523BA4, (void **)&sound, 0, 0, 0, 0))
	{
		if (sound)
		{
			sound->GetParams()->SetP11(p11);
			sound->GetParams()->SetP16(p16);
			sound->GetParams()->SetP21(p21);
			sound->GetParams()->SetP26(p26);
			bool result = DoEvent(sound);
			if (sound)
				sound->Release();
			return result;
		}
	}
	else if (sound)
		sound->Release();
	return false;
}

#pragma code_seg(".text$00966D3B")
bool cGZSndSys::Svc05(uint32_t id, cIGZString *p30, uint32_t, uint32_t, uint32_t, uint32_t)
{
	cRZCriticalSectionHolder guard(lock60);
	cISnd5B523BA4 *sound = 0;
	if (CreateSound(id, 0x5B523BA4, (void **)&sound, 0, 0, 0, 0))
	{
		if (sound)
		{
			sound->GetParams()->SetP30(p30);
			bool result = DoEvent(sound);
			if (sound)
				sound->Release();
			return result;
		}
	}
	else if (sound)
		sound->Release();
	return false;
}

#pragma code_seg(".text$00966DBE")
bool cGZSndSys::Svc06(uint32_t id, cIGZUnknown *p33, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26)
{
	cRZCriticalSectionHolder guard(lock60);
	cISnd5B523BA4 *sound = 0;
	if (CreateSound(id, 0x5B523BA4, (void **)&sound, 0, 0, 0, 0))
	{
		if (sound)
		{
			sound->GetParams()->SetP33(p33);
			sound->GetParams()->SetP11(p11);
			sound->GetParams()->SetP16(p16);
			sound->GetParams()->SetP21(p21);
			sound->GetParams()->SetP26(p26);
			bool result = DoEvent(sound);
			if (sound)
				sound->Release();
			return result;
		}
	}
	else if (sound)
		sound->Release();
	return false;
}

#pragma code_seg(".text$00966A1B")
bool cGZSndSys::DoMessage(cIGZMessage2 *message)
{
	if (message->GetType() == 0xDB53383B)
	{
		cISnd5B523BA4 *sound = 0;
		bool ok = message->QueryInterface(0x5B523BA4, (void **)&sound);
		if (ok)
		{
			if (!sound)
				return false;
			if (NumRenderers())
				ok = DoEvent(sound);
			if (sound)
				sound->Release();
			return ok;
		}
		if (sound)
			sound->Release();
	}
	return false;
}

#pragma code_seg(".text$00966A95")
bool cGZSndSys::PostEvent(cISnd5B523BA4 *sound)
{
	cISndMaster *m = master;
	m->Submit(sound->GetParams());
	return true;
}

#pragma code_seg(".text$00967EFA")
bool cGZSndSys::RegisterEventHandler(cISndHandler *handler)
{
	cRZCriticalSectionHolder guard(lockB4);
	if (busyAC)
		listA4.push_front(cRefB<cISndHandler>(handler));
	else
	{
		UnregisterEventHandler(handler);
		listA0.push_front(cRefB<cISndHandler>(handler));
	}
	return true;
}

#pragma code_seg(".text$00967F66")
bool cGZSndSys::UnregisterEventHandler(cISndHandler *handler)
{
	cRZCriticalSectionHolder guard(lockB4);
	if (busyAC)
		listA8.push_back(cRefB<cISndHandler>(handler));
	else
	{
		for (tHandlerList::iterator it = listA0.begin(); it != listA0.end(); ++it)
		{
			if (it->p == handler)
			{
				listA0.erase(it);
				break;
			}
		}
	}
	return true;
}

#pragma code_seg(".text$00967CEE")
bool cGZSndSys::RegisterRenderer(cISndChild *child)
{
	cRZCriticalSectionHolder guard(lock98);
	if (!IsRegisteredRenderer(child))
	{
		InterlockedIncrement(&childrenBusy);
		children.push_back(child);
		InterlockedDecrement(&childrenBusy);
	}
	return true;
}

#pragma code_seg(".text$00967E4F")
bool cGZSndSys::UnregisterTarget(cI5B34F0AF *target)
{
	if (!shuttingDown)
	{
		cRZCriticalSectionHolder guard(lock88);
		if (soundsBusy)
			pendingRemove.push_back(cRefA<cI5B34F0AF>(target));
		else
		{
			for (tTargetList::iterator it = soundsA.begin(); it != soundsA.end(); ++it)
			{
				if (it->p == target)
				{
					soundsA.erase(it);
					break;
				}
			}
			for (tTargetList::iterator it = soundsB.begin(); it != soundsB.end(); ++it)
			{
				if (it->p == target)
				{
					soundsB.erase(it);
					break;
				}
			}
		}
	}
	return true;
}

#pragma code_seg(".text$00967D61")
bool cGZSndSys::AddToMainlineReleaseList(cIGZUnknown *sink)
{
	cRZCriticalSectionHolder guard(lockD0);
	InterlockedIncrement(&sinksBusy);
	sink->AddRef();
	{
		cRefB<cIGZUnknown> ref(sink);
		sinks.push_back(ref);
	}
	sink->Release();
	InterlockedDecrement(&sinksBusy);
	return true;
}

#pragma code_seg(".text$009675DF")
bool cGZSndSys::SetMasterVolume(uint32_t)
{
	cRZCriticalSectionHolder guard(lock98);
	InterlockedIncrement(&childrenBusy);
	for (tChildList::iterator it = children.begin(); it != children.end(); ++it)
		(*it)->SetVolume(volume);
	InterlockedDecrement(&childrenBusy);
	return true;
}

#pragma code_seg(".text$00967ACB")
bool cGZSndSys::GetExtensionDefaultDataSourceClassIdMappingClassId(uint32_t index, uint32_t *out)
{
	tSections::iterator it = sections.begin();
	tSections::iterator end = sections.end();
	while (index)
	{
		if (it == end)
			return false;
		++it;
		--index;
	}
	if (it != end)
	{
		*out = it->second;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009679AD")
bool cGZSndSys::DoEvent(cISnd5B523BA4 *event)
{
	cRZCriticalSectionHolder guardA(lock60);
	cRZCriticalSectionHolder guardB(lockB4);
	InterlockedIncrement(&busyAC);
	bool result = false;
	{
		tHandlerList::iterator end = listA0.end();
		for (tHandlerList::iterator it = listA0.begin(); it != end; ++it)
		{
			if ((*it)->DoEvent(event))
			{
				result = true;
				break;
			}
		}
	}
	InterlockedDecrement(&busyAC);
	if (busyAC == 0)
	{
		InterlockedIncrement(&busyB0);
		while (!listA4.empty())
		{
			RegisterEventHandler(listA4.front());
			listA4.pop_front();
		}
		while (!listA8.empty())
		{
			UnregisterEventHandler(listA8.front());
			listA8.pop_front();
		}
		InterlockedDecrement(&busyB0);
	}
	{
		cRZCriticalSectionHolder guardC(lockD0);
		InterlockedIncrement(&sinksBusy);
		sinks.clear();
		InterlockedDecrement(&sinksBusy);
	}
	return result;
}

#pragma code_seg(".text$00967885")
bool cGZSndSys::CallEach(tObjectCallback callback, uint32_t a, uint32_t b)
{
	if (forward)
	{
		cRZCriticalSectionHolder guard(lock88);
		InterlockedIncrement(&soundsBusy);
		tTargetList::iterator endA = soundsA.end();
		for (tTargetList::iterator it = soundsA.begin(); it != endA; ++it)
			if (!callback(*it, a, b))
				break;
		if (timer.GetElapsedTime() > 250)
		{
			timer.Restart();
			tTargetList::iterator endB = soundsB.end();
			for (tTargetList::iterator it = soundsB.begin(); it != endB; ++it)
				if (!callback(*it, a, b))
					break;
		}
		InterlockedDecrement(&soundsBusy);
		if (soundsBusy == 0)
		{
			InterlockedIncrement(&pendingBusy);
			while (!pendingRemove.empty())
			{
				UnregisterTarget(pendingRemove.front());
				pendingRemove.pop_front();
			}
			while (!pendingAddA.empty())
			{
				RegisterTarget(pendingAddA.front(), 0x14);
				pendingAddA.pop_front();
			}
			while (!pendingAddB.empty())
			{
				RegisterTarget(pendingAddB.front(), 0xFA);
				pendingAddB.pop_front();
			}
			InterlockedDecrement(&pendingBusy);
		}
	}
	return true;
}

// callback of Update: gives every sound target the tick
#pragma code_seg(".text$0096692E")
bool UpdateCallback(cIGZUnknown *target, uint32_t tick)
{
	((cI5B34F0AF *)target)->Tick(tick);
	return true;
}

#pragma code_seg(".text$00967BA1")
void cGZSndSys::Panic()
{
	cRZCriticalSectionHolder guardA(lock60);
	cRZCriticalSectionHolder guardB(lock88);
	InterlockedIncrement(&soundsBusy);
	std::list<cIGZUnknown *> sounds;
	soundsA.size();
	for (tTargetList::iterator it = soundsA.begin(); it != soundsA.end(); ++it)
	{
		cI206077D2 *sound = 0;
		if ((*it)->QueryInterface(0x206077D2, (void **)&sound))
			sounds.insert(sounds.end(), sound);
		if (sound)
			sound->Release();
	}
	soundsB.size();
	for (tTargetList::iterator it = soundsB.begin(); it != soundsB.end(); ++it)
	{
		cI206077D2 *sound = 0;
		if ((*it)->QueryInterface(0x206077D2, (void **)&sound))
			sounds.insert(sounds.end(), sound);
		if (sound)
			sound->Release();
	}
	while (sounds.size())
	{
		((cI206077D2 *)sounds.front())->Kill();
		sounds.pop_front();
	}
	InterlockedDecrement(&soundsBusy);
}

#pragma code_seg(".text$009689E9")
bool cGZSndSys::SetExtensionDefaultDataSourceClassId(cIGZString const &name, uint32_t value)
{
	cRZString key;
	key.Copy(name);
	key.MakeLower();
	key.Trim();
	if (*key.begin() == '.')
		key = key.Right(key.size() - 1);
	if (key.size())
	{
		sections.Index(key) = value;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009686B6")
bool cGZSndSys::GetExtensionDefaultDataSourceClassId(cIGZString const &name, uint32_t *value)
{
	cRZString key;
	key.Copy(name);
	key.MakeLower();
	key.Trim();
	if (*key.begin() == '.')
		key = key.Right(key.size() - 1);
	void *node = sections.find(key);
	if (node != *(void **)&sections)
	{
		*value = *(uint32_t *)((char *)node + 0x24);
		return true;
	}
	return false;
}

// the sound object's interface look-up: the 0x5B523BA4 interface is the second
// base (+0x2C), everything else is the first base's
#pragma code_seg(".text$0096BA2B")
bool cSndObj::QueryInterface(uint32_t iid, void **out)
{
	if (iid == 0x5B523BA4)
	{
		*out = static_cast<cISnd5B523BA4 *>(this);
		AddRef();
		return true;
	}
	return cRZMessage2Standard::QueryInterface(iid, out);
}

#pragma code_seg(".text$0096693E")
uint32_t cGZSndSys::GetSoundSystemThreadId()
{
	if (!fader)
		return 0;
	return fader->GetScheduler()->GetThreadId();
}

// (the linker folded this with the identical one of the sound stream classes)
#pragma code_seg(".text$0096C061")
cIGZString *cGZSndSys::GetSoundPath()
{
	return &name;
}

#pragma code_seg(".text$00967B2E")
bool cGZSndSys::Update(uint32_t tick)
{
	cRZCriticalSectionHolder guard(lock60);
	if (!GetFlag3D())
		return false;
	cIGZUnknown *message = 0;
	for (;;)
	{
		bool got = master->GetNextMessage(&message);
		if (!got)
			break;
		static_cast<cIGZMessageTarget2 *>(this)->DoMessage((cIGZMessage2 *)message);
		message->Release();
	}
	uint32_t local;
	CallEach((tObjectCallback)UpdateCallback, tick, (uint32_t)&local);
	return true;
}

#pragma code_seg(".text$009681FA")
cGZSndSys::~cGZSndSys()
{
	forward = false;
}

#pragma code_seg(".text$00968773")
cGZSndSys::cGZSndSys()
	: hasName(false), master(), refCount(0), serviceId(0x23CECBA0), flag3C(true), flag3D(false), timer(4),
	unk58(0), fader(0), forward(true), soundsBusy(0), pendingBusy(0), childrenBusy(0), busyAC(0), busyB0(0),
	sinksBusy(0), objectD8(), objectDC()
{
	volume = 0x400;
	listenerPos[0] = 0.0f;
	listenerPos[1] = 0.0f;
	listenerPos[2] = 0.0f;
	listenerOri[0] = 0.0f;
	listenerOri[1] = 1.0f;
	listenerOri[2] = 0.0f;
	listenerOri[3] = 0.0f;
	listenerOri[4] = 0.0f;
	listenerOri[5] = 0.0f;
	velocity[0] = 0.0f;
	velocity[1] = 0.0f;
	velocity[2] = 0.0f;
	valueA = 0.0f;
	valueB = 1.0f;
	valueC = 0.0f;
	shuttingDown = false;
	flag121 = false;
	cRZSysServPtrGame<cIServiceE0203660, 0xE0203660, 0x2073215D> service;
	if (service)
	{
		cRZString text(service->GetName());
		cGZSndSys::SetDataDirectory(text);
	}
}

#pragma code_seg()
