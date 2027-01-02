// flags: o1
// Not done here: Slot07 0x0093EAA1 (clone/copy of the property maps), Update
// 0x0093DF4C (EH function), Interpret 0x0093C229 (the instruction interpreter, "TRACK ERROR"
// strings), the vector/list/set helpers of the other instantiations; near misses
// (f182: replacement copy of src/o1/SndTrack.cpp adding PlayNote 0x0093BFEF.)
// UpdatePitch 0x0093B508 and SpawnChild 0x0093C0EC are in dec/w4_near_track.cpp.
#include "cHitTrackPlayer.h"

#pragma code_seg(".text$0093A897")
uint32_t cHitTrackPlayer::AddRef()
{
	return ++refCount;
}

#pragma code_seg(".text$0093A89E")
uint32_t cHitTrackPlayer::Release()
{
	if (refCount <= 1)
	{
		delete this;
		return 0;
	}
	return --refCount;
}

#pragma code_seg(".text$0093AA6F")
void cHitTrackPlayer::SetErrorCondition()
{
	bc4 = true;
}

#pragma code_seg(".text$0093AA77")
bool cHitTrackPlayer::GetErrorCondition()
{
	return bc4;
}


#pragma code_seg(".text$0093A8BA")
bool cHitTrackPlayer::Play(uint32_t a, uint32_t, uint32_t)
{
	return Play(a, 0, 0, 0);
}

#pragma code_seg(".text$0093A94C")
bool cHitTrackPlayer::Slot25(uint32_t, uint32_t)
{
	IsPlaying();
	return false;
}

#pragma code_seg(".text$0093A959")
bool cHitTrackPlayer::CurrentPlayPosition(uint32_t *out)
{
	if (IsPlaying())
		*out = f6c;
	else
		*out = f70;
	return true;
}

#pragma code_seg(".text$0093A97C")
bool cHitTrackPlayer::SetObject(cIGZUnknown *object)
{
	if (pc0)
		pc0->Release();
	pc0 = object;
	if (object)
		object->AddRef();
	return true;
}

#pragma code_seg(".text$0093A9A3")
bool cHitTrackPlayer::ClearObject()
{
	if (pc0)
	{
		pc0->Release();
		pc0 = 0;
	}
	return true;
}

#pragma code_seg(".text$0093AC5D")
bool cHitTrackPlayer::Shutdown()
{
	if (a80)
		a80->Shutdown();
	a7c = 0;
	a80 = 0;
	return true;
}

#pragma code_seg(".text$0093AC87")
bool cHitTrackPlayer::GetTrackDef(uint32_t iid, void **out)
{
	cITrackPropMap *map = regs[1];
	if (map)
		return map->QueryInterface(iid, out);
	return false;
}

#pragma code_seg(".text$0093AC9D")
bool cHitTrackPlayer::SetHitList(cIPersistSeg *object)
{
	aac = object;
	return true;
}

#pragma code_seg(".text$0093ACB1")
bool cHitTrackPlayer::GetHitList(uint32_t iid, void **out)
{
	if (ab0)
		return ab0->QueryInterface(iid, out);
	if (!aac)
		return aac->QueryInterface(iid, out);
	return false;
}

#pragma code_seg(".text$0093ADAA")
bool cHitTrackPlayer::Reset()
{
	regs[0]->Clear();
	return true;
}

#pragma code_seg(".text$0093ADBA")
bool cHitTrackPlayer::Slot28()
{
	if (a7c)
	{
		if (a80->IsPlaying())
			a80->Kill();
	}
	return true;
}

#pragma code_seg(".text$0093AE78")
bool cHitTrackPlayer::Restart()
{
	if (a7c)
		return a80->Stop();
	return false;
}

#pragma code_seg(".text$0093AE8C")
bool cHitTrackPlayer::PushState()
{
	if (a7c && a88)
	{
		a88->HandleTimerCallback(static_cast<cIPropertyStore *>(this), a7c);
		return true;
	}
	return false;
}

#pragma code_seg(".text$0093AF41")
bool cHitTrackPlayer::Load()
{
	if (++f40 == 1 && a7c)
		a80->Load();
	return true;
}

#pragma code_seg(".text$0093AF5D")
bool cHitTrackPlayer::Unload()
{
	if (--f40 == 0 && a7c)
		a80->Unload();
	return true;
}

#pragma code_seg(".text$0093AF73")
bool cHitTrackPlayer::Changed()
{
	PushState();
	return true;
}

#pragma code_seg(".text$0093AFEE")
bool cHitTrackPlayer::IsPlaying()
{
	if (b58)
		return true;
	std::list<cRZAutoRefCount<cI206077D2> >::iterator end = list98.end();
	for (std::list<cRZAutoRefCount<cI206077D2> >::iterator it = list98.begin(); it != end; ++it)
	{
		if ((*it)->IsPlaying())
			return true;
	}
	return false;
}

#pragma code_seg(".text$0093E43D")
cIDD583E2D *cHitTrackPlayer::AsIGZSndMultipleSources()
{
	return this;
}

#pragma code_seg(".text$0093E449")
void cHitTrackPlayer::SetID(uint32_t s)
{
	state = s;
}

#pragma code_seg(".text$0093E453")
uint32_t cHitTrackPlayer::GetSoundPriority()
{
	return GetRegisterVal(0x13);
}

#pragma code_seg(".text$0093E45E")
void cHitTrackPlayer::SetSoundPriority(uint32_t v)
{
	SetRegisterVal(0x13, v, false);
}

#pragma code_seg(".text$0093E471")
uint32_t cHitTrackPlayer::GetOriginalFrequency()
{
	return GetRegisterVal(0x49);
}

#pragma code_seg(".text$0093E482")
bool cHitTrackPlayer::IsLoaded()
{
	return f40 != 0;
}

#pragma code_seg(".text$0093E48B")
bool cHitTrackPlayer::IsPaused()
{
	return f5c != 0;
}

#pragma code_seg(".text$0093E494")
uint32_t cHitTrackPlayer::GetVolume()
{
	return GetRegisterVal(0x15);
}

#pragma code_seg(".text$0093E49F")
bool cHitTrackPlayer::SetVolume(uint32_t v)
{
	return SetRegisterVal(0x15, v, false);
}

#pragma code_seg(".text$0093E4B2")
bool cHitTrackPlayer::SetProperty17(uint32_t v)
{
	return SetRegisterVal(0x17, v, false);
}

#pragma code_seg(".text$0093E4C5")
uint32_t cHitTrackPlayer::GetPan()
{
	return GetRegisterVal(0x16);
}

#pragma code_seg(".text$0093E4D0")
bool cHitTrackPlayer::SetPan(uint32_t v)
{
	return SetRegisterVal(0x16, v, false);
}

#pragma code_seg(".text$0093E4E3")
bool cHitTrackPlayer::SetProperty19(uint32_t v)
{
	return SetRegisterVal(0x19, v, false);
}

#pragma code_seg(".text$0093E4F6")
bool cHitTrackPlayer::SetProperty1A(uint32_t v)
{
	return SetRegisterVal(0x1A, v, false);
}

#pragma code_seg(".text$0093E509")
bool cHitTrackPlayer::IsFading()
{
	return GetRegisterVal(0x2A) != 0;
}

#pragma code_seg(".text$0093E51A")
uint32_t cHitTrackPlayer::GetFrequency()
{
	return GetRegisterVal(0x17);
}

#pragma code_seg(".text$0093E525")
bool cHitTrackPlayer::SetName(cIGZString *s)
{
	cIGZString &r = name;
	r.Copy(*s);
	return true;
}


#pragma code_seg(".text$0093A7EB")
int cHitTrackPlayer::CheckedRegId(int id)
{
	if (id > 0x4A)
	{
		RZGetServiceBB1BD9A8()->Log(static_cast<cITrack *>(this), "Illegal Register Id");
		return 1;
	}
	return id;
}

#pragma code_seg(".text$0093A8CB")
void cHitTrackPlayer::CompareInt(int a, int b)
{
	cmpEq = a == b;
	cmpGt = a > b;
	cmpLt = a < b;
}

#pragma code_seg(".text$0093A8F9")
void cHitTrackPlayer::CompareFloat(float a, float b)
{
	cmpEq = a == b;
	cmpGt = a > b;
	cmpLt = a < b;
}

#pragma code_seg(".text$0093A9BC")
void cHitTrackPlayer::GetPosition(float *x, float *y, float *z)
{
	*x = (float)(int)GetRegisterVal(0xFFCC4D2D);
	*y = (float)(int)GetRegisterVal(0xFF4A01D6);
	*z = (float)(int)GetRegisterVal(0xFF469820);
}

#pragma code_seg(".text$0093AA0E")
bool cHitTrackPlayer::SetPosition(float x, float y, float z)
{
	SetRegisterVal(0xFFCC4D2D, (uint32_t)x, false);
	SetRegisterVal(0xFF4A01D6, (uint32_t)y, false);
	SetRegisterVal(0xFF469820, (uint32_t)z, false);
	return SetRegisterVal(0xFFCC156F, 0, false);
}

#pragma code_seg(".text$0093AEB1")
bool cHitTrackPlayer::SetTrackDataEntryPoint(uint32_t id)
{
	cRZSysServPtrGame<cIGZServiceBB1BD9A8, 0xBB1BD9A8, 0x1B2CE671> service;
	cIResBlock *block;
	uint32_t size;
	size = 0;
	block = 0;
	bool ok = false;
	if (service->GetResource(id, &block, &size))
	{
		f68 = block->GetBase();
		f74 = f70 = f6c = f68 + size;
		ok = true;
	}
	return ok;
}

#pragma code_seg(".text$0093AF0D")
bool cHitTrackPlayer::SetFrequency(uint32_t frequency)
{
	SetRegisterVal(0xFF099DB2, frequency, false);
	if (a7c)
		return a7c->SetRegisterVal(0xFF099DB2, frequency, false);
	return true;
}

#pragma code_seg(".text$0093B01E")
bool cHitTrackPlayer::Pause(bool loop)
{
	std::list<cRZAutoRefCount<cI206077D2> >::iterator end = list98.end();
	f5c = 1;
	for (std::list<cRZAutoRefCount<cI206077D2> >::iterator it = list98.begin(); it != end; ++it)
		(*it)->Pause(loop);
	if (IsPlaying())
	{
		if (loop && a7c)
			a80->Pause(loop);
		GetService913C9E()->UnregisterTarget(this);
	}
	return true;
}

#pragma code_seg(".text$0093B08B")
bool cHitTrackPlayer::Unpause()
{
	std::list<cRZAutoRefCount<cI206077D2> >::iterator end = list98.end();
	f5c = 0;
	for (std::list<cRZAutoRefCount<cI206077D2> >::iterator it = list98.begin(); it != end; ++it)
		(*it)->Unpause();
	if (a7c && a80->IsPaused())
		a80->Unpause();
	HandleTimerCallback(0);
	if (IsPlaying())
		GetService913C9E()->RegisterTarget(this, 0x14);
	return !GetErrorCondition();
}

#pragma code_seg(".text$0093E2D8")
bool cHitTrackPlayer::Step()
{
	if (!IsPlaying())
		PlayPause();
	Pause(false);
	return DoCommand();
}


#pragma code_seg(".text$0093A810")
bool cHitTrackPlayer::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 1)
		*outPtr = static_cast<cITrack *>(this);
	else if (iid == 0xFD584467)
		*outPtr = static_cast<cIPropertyStore *>(this);
	else if (iid == 0x5B34F0AF)
		*outPtr = static_cast<cI5B34F0AF *>(this);
	else if (iid == 0xAA11A64F)
		*outPtr = static_cast<cIAA11A64F *>(this);
	else if (iid == 0xBB1BE367)
		*outPtr = static_cast<cITrack *>(this);
	else if (iid == 0x206077D2)
		*outPtr = static_cast<cI206077D2 *>(this);
	else if (iid == 0x306077D2)
		*outPtr = static_cast<cI306077D2 *>(this);
	else if (iid == 0xDD583E2D)
		*outPtr = static_cast<cIDD583E2D *>(this);
	else if (iid == 0xE9D00A9A)
		*outPtr = static_cast<cIE9D00A9A *>(this);
	else
		return false;
	AddRef();
	return true;
}

#pragma code_seg(".text$0093B200")
uint32_t cHitTrackPlayer::GetRegisterVal(uint32_t id)
{
	uint32_t key = id;
	if (id <= 0xFF)
	{
		uint32_t mapped = SndPropertyIdFromIndex(id);
		if (mapped)
			key = mapped;
	}
	std::vector<cSndRef<cITrackPropMap> >::iterator it = regs.begin();
	cSndUint32Value value;
	std::vector<cSndRef<cITrackPropMap> >::iterator end = regs.end();
	for (; it != end; ++it)
	{
		if (*it && (*it)->Find(key, value))
			return value.value;
	}
	return 0;
}

#pragma code_seg(".text$0093ADDD")
float cHitTrackPlayer::GetRegisterFloat(uint32_t id)
{
	cSndFloatValue value;
	std::vector<cSndRef<cITrackPropMap> >::iterator end = regs.end();
	for (std::vector<cSndRef<cITrackPropMap> >::iterator it = regs.begin(); it != end; ++it)
	{
		if (*it && (*it)->Find(id, value))
			return value.value;
	}
	return 0.0f;
}

#pragma code_seg(".text$0093AE2D")
bool cHitTrackPlayer::HasRegisterVal(uint32_t id)
{
	uint32_t key = id;
	if (id <= 0xFF)
	{
		uint32_t mapped = SndPropertyIdFromIndex(id);
		if (mapped)
			key = mapped;
	}
	std::vector<cSndRef<cITrackPropMap> >::iterator it = regs.begin();
	if (it[0]->Contains(key))
		return true;
	return it[1]->Contains(key);
}

#pragma code_seg(".text$0093B268")
bool cHitTrackPlayer::SetRegisterVal(uint32_t id, uint32_t value, bool quiet)
{
	uint32_t key = id;
	if (id <= 0xFF)
	{
		uint32_t mapped = SndPropertyIdFromIndex(id);
		if (mapped)
			key = mapped;
	}
	cITrack *self = this;
	CompareInt(value, 0);
	cSndRef<cITrackPropMap> map = regs[0];
	{
		cSndUint32Value v(value);
		map->Insert(key, v);
	}
	std::list<cRZAutoRefCount<cI206077D2> >::iterator end = list98.end();
	for (std::list<cRZAutoRefCount<cI206077D2> >::iterator it = list98.begin(); it != end; ++it)
	{
		cRZAutoRefCount<cITrack> track;
		if ((*it)->QueryInterface(0xBB1BE367, (void **)&track.p))
		{
			cRZAutoRefCount<cITrackPropMap> m;
			track->GetTrackDef(0xEBB10CDD, (void **)&m.p);
			if (m)
			{
				if (!m->Contains(key))
					track->AsIGZSndRegisterSet()->SetRegisterVal(key, value, quiet);
			}
		}
	}
	bool result = true;
	if (!quiet)
		result = self->Slot32(key);
	return result;
}

#pragma code_seg(".text$0093B36F")
bool cHitTrackPlayer::SetRegisterFloat(uint32_t id, float value, bool quiet)
{
	cITrack *self = this;
	CompareFloat(value, 0.0f);
	cSndRef<cITrackPropMap> map = regs[0];
	{
		cSndFloatValue v(value);
		map->Insert(id, v);
	}
	std::list<cRZAutoRefCount<cI206077D2> >::iterator end = list98.end();
	for (std::list<cRZAutoRefCount<cI206077D2> >::iterator it = list98.begin(); it != end; ++it)
	{
		cRZAutoRefCount<cITrack> track;
		if ((*it)->QueryInterface(0xBB1BE367, (void **)&track.p))
		{
			cRZAutoRefCount<cITrackPropMap> m;
			track->GetTrackDef(0xEBB10CDD, (void **)&m.p);
			if (m)
			{
				if (!m->Contains(id))
					track->AsIGZSndRegisterSet()->SetRegisterVal(id, (uint32_t)value, quiet);
			}
		}
	}
	bool result = true;
	if (!quiet)
		result = self->Slot32(id);
	return result;
}

#pragma code_seg(".text$0093B481")
void cHitTrackPlayer::ClearRegisterVal(uint32_t id, bool quiet)
{
	uint32_t key = id;
	if (id <= 0xFF)
	{
		uint32_t mapped = SndPropertyIdFromIndex(id);
		if (mapped)
			key = mapped;
	}
	std::list<cRZAutoRefCount<cI206077D2> >::iterator end = list98.end();
	for (std::list<cRZAutoRefCount<cI206077D2> >::iterator it = list98.begin(); it != end; ++it)
	{
		cRZAutoRefCount<cITrack> track;
		if ((*it)->QueryInterface(0xBB1BE367, (void **)&track.p))
			track->AsIGZSndRegisterSet()->ClearRegisterVal(key, false);
	}
	if (!quiet)
		static_cast<cITrack *>(this)->Slot32(key);
}


#pragma code_seg(".text$0093B108")
bool cHitTrackPlayer::Stop()
{
	for (std::list<cRZAutoRefCount<cI206077D2> >::iterator it = list98.begin(); it != list98.end(); ++it)
		(*it)->Stop();
	if (IsPlaying())
	{
		if (a7c && a80->IsPlaying() && GetRegisterVal(0xFF595FFD) && !GetRegisterVal(0xFF0AD592))
		{
			SetRegisterVal(0xFF47F685, 0xFF53DBF3, true);
			SetRegisterVal(0xFF2D16F2, 0, true);
			uint32_t divisor = GetRegisterVal(0xFF595FFD);
			uint32_t rate = GetRegisterVal(0xFF53DBF3) * 1000 / divisor;
			SetRegisterVal(0xFFD1C82F, rate, true);
			if (GetRegisterVal(0xFFD1C82F))
				SetRegisterVal(0xFF0AD592, 1, false);
			b100 = true;
		}
		else
			Kill();
	}
	return true;
}

#pragma code_seg(".text$0093BBF0")
bool cHitTrackPlayer::Kill()
{
	while (!list98.empty())
	{
		list98.front()->Kill();
		list98.pop_front();
	}
	Restart();
	if (a7c)
		a80->Kill();
	SetRegisterVal(0xFF0AD592, 0, false);
	b100 = false;
	a84 = 0;
	f44 = 0;
	f6c = f70;
	AddRef();
	GetService913C9E()->UnregisterTarget(this);
	targets.erase(targets.begin(), targets.end());
	RZGetServiceBB1BD9A8()->Slot39(this, 0);
	if (pc0)
		static_cast<cIParentObj *>(pc0)->Notify(this);
	SetRegisterVal(0xFF245400, 0, false);
	if (b58)
	{
		b58 = false;
		Release();
	}
	Release();
	return true;
}

#pragma code_seg(".text$0093E146")
bool cHitTrackPlayer::Play(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
	if (IsPlaying())
	{
		if (GetRegisterVal(0xFF303B1B))
			Kill();
		else
			return true;
	}
	SetRegisterVal(0xFF141C48, a, true);
	SetRegisterVal(0xFF9250B3, b, true);
	SetRegisterVal(0xFF9EC945, c, true);
	SetRegisterVal(0xFF1885BE, d, true);
	switch (GetRegisterVal(0xFF4DCD0D))
	{
	case 1:
		SetRegisterVal(0xFF90AAC8, a, true);
		SetRegisterVal(0xFF3EC880, b, true);
		break;
	case 2:
		SetRegisterVal(0xFFB4335C, a, true);
		break;
	case 3:
		SetRegisterVal(0xFFB4335C, a, true);
		SetRegisterVal(0xFF90AAC8, b, true);
		SetRegisterVal(0xFF3EC880, c, true);
		break;
	case 4:
		SetRegisterVal(0xFFCC4D2D, a, true);
		SetRegisterVal(0xFF4A01D6, b, true);
		SetRegisterVal(0xFF469820, c, true);
		break;
	case 5:
		SetRegisterVal(0xFFB4335C, a, true);
		SetRegisterVal(0xFFCC4D2D, b, true);
		SetRegisterVal(0xFF4A01D6, c, true);
		SetRegisterVal(0xFF469820, d, true);
		break;
	}
	bool result = PlayPause();
	uint32_t child = GetRegisterVal(0xFF59FDD8);
	if (child)
		StartSndDependent(child);
	if (result)
		result = Unpause();
	return result;
}


#pragma code_seg(".text$0093DE0F")
bool cHitTrackPlayer::AddId(uint32_t id)
{
	if (ids.find(id) != ids.end())
		ids.insert(id);
	return Changed();
}

#pragma code_seg(".text$0093E303")
bool cHitTrackPlayer::RemoveSource(uint32_t id)
{
	cIdSet::iterator it = ids.find(id);
	if (it != ids.end())
	{
		ids.erase(it);
		return Changed();
	}
	return false;
}

#pragma code_seg(".text$0093E339")
bool cHitTrackPlayer::ClearIds()
{
	ids.clear();
	return Changed();
}

#pragma code_seg(".text$0093E75C")
cIdSet cHitTrackPlayer::GetIds()
{
	return ids;
}


#pragma code_seg(".text$0093B791")
bool cHitTrackPlayer::PlayPause()
{
	uint32_t sound = GetRegisterVal(0xFFB0333D);
	if (sound)
	{
		cISndInfoA *info = RZGetServiceBB1BD9A8()->Lookup(sound);
		if (info && !info->GetInfo()->Get20())
			return true;
	}
	if (IsPlaying() && IsPaused())
	{
		f5c = 1;
		return Unpause();
	}
	b100 = false;
	if (GetRegisterVal(0xFFFF4E79))
	{
		if (GetRegisterVal(0xFF0AD592))
			SetRegisterVal(0xFF53DBF3, GetRegisterVal(0xFF2D16F2), true);
		SetRegisterVal(0xFF47F685, 0xFF53DBF3, true);
		SetRegisterVal(0xFF2D16F2, GetRegisterVal(0xFF53DBF3), true);
		SetRegisterVal(0xFF53DBF3, 0, true);
		SetRegisterVal(0xFFD1C82F, (int)GetRegisterVal(0xFF2D16F2) * 1000 / (int)GetRegisterVal(0xFFFF4E79), true);
		if (GetRegisterVal(0xFFD1C82F))
			SetRegisterVal(0xFF0AD592, 1, false);
	}
	f5c = 0;
	uint32_t track = GetRegisterVal(0xFFAEC905);
	SetRegisterVal(0xFFAEC905, track, false);
	PushState();
	bool registered = SetRegisterVal(0xFF5F15E1, GetRegisterVal(0xFF5F15E1), false);
	if (!registered)
		return false;
	f6c = f70;
	f74 = f70;
	ab0 = aac;
	uint32_t service = GetRegisterVal(0xFF3C2160);
	if (service)
	{
		cRZSysServPtrGame<cIGZServiceBB1BD9A8, 0xBB1BD9A8, 0x1B2CE671> svc;
		if (!svc->CreateInto(service, 0xDB1ACFB2, (void **)&ab0))
			return false;
	}
	f44 = GetRegisterVal(0xFF0246FE);
	UpdatePitch();
	b58 = true;
	AddRef();
	SetRegisterVal(0xFF245400, 1, false);
	return true;
}

#pragma code_seg(".text$0093BD06")
bool cHitTrackPlayer::Slot32(uint32_t id)
{
	uint32_t value = GetRegisterVal(id);
	switch ((int)id)
	{
	case 0xFF2D16F2:
		if (value)
			b100 = false;
		break;
	case 0xFF099DB2:
		UpdatePitch();
		break;
	case 0xFF5F15E1:
		if (!SetTrackDataEntryPoint(value))
			return false;
		break;
	case 0xFF3071B9:
	case 0xFF0150F2:
	case 0xFF734343:
	case 0xFF86FE79:
	case 0xFFD3D39B:
		if (a7c)
			a7c->SetRegisterFloat(id, GetRegisterFloat(id), false);
		break;
	case 0xFFAEC905:
		UpdatePatch();
		break;
	case 0xFFB36659:
		if (a7c)
		{
			if (GetRegisterVal(0xFFB36659))
				a80->Pause(false);
			else
				a80->Unpause();
		}
		break;
	case 0xFF3EC880:
	case 0xFF40FF96:
	case 0xFF444C9A:
	case 0xFF469820:
	case 0xFF4A01D6:
	case 0xFF4C6660:
	case 0xFF53DBF3:
	case 0xFF90AAC8:
	case 0xFFA6A614:
	case 0xFFAAB623:
		PushState();
		break;
	case 0xFFC20061:
	case 0xFFC6B36D:
	case 0xFFCC3B29:
	case 0xFFCC4D2D:
	case 0xFFCE9997:
		PushState();
		break;
	case 0xFFC6E666:
		a84 = 0;
		if (value)
		{
			std::list<cRZAutoRefCount<cI206077D2> >::iterator end = list98.end();
			std::list<cRZAutoRefCount<cI206077D2> >::iterator it = list98.begin();
			for (; it != end; ++it)
			{
				if ((*it)->GetID() == value)
				{
					if (!(*it)->QueryInterface(0xEBB10CDD, a84.AsPPVoid()))
						RZGetServiceBB1BD9A8()->Log(static_cast<cITrack *>(this), "Attempt to set target to object with no register interface");
					break;
				}
			}
		}
		break;
	case 0xFF050A94:
	case 0xFF595FFD:
	case 0xFF7E5922:
	case 0xFFA42951:
	case 0xFFA9B525:
	case 0xFFBDB196:
	case 0xFFF3EDF2:
	case 0xFFF7B8DF:
	case 0xFFFF4E79:
		if (a7c)
			a7c->SetRegisterVal(id, value, false);
		break;
	}
	return true;
}


#pragma code_seg(".text$0093B9AE")
bool cHitTrackPlayer::UpdatePatch()
{
	{
	uint32_t sound = GetRegisterVal(0xFFAEC905);
	uint32_t other = GetRegisterVal(0xFF6F9546);
	if (other && sound == other)
	{
		RZGetServiceBB1BD9A8()->Log(static_cast<cITrack *>(this), "Recursive sound id");
		return false;
	}
	if (sound != f64)
	{
		a7c = 0;
		a80 = 0;
		f64 = sound;
	}
	if (!a7c && sound)
	{
		if (!a94->CreateSound(sound, 0, 0, 0xFD584467, a7c.AsPPVoid()))
		{
			RZGetServiceBB1BD9A8()->Log(static_cast<cITrack *>(this), "Sample file not found");
			return false;
		}
	}
	}
	if (a7c)
	{
		a7c->QueryInterface(0x206077D2, a80.AsPPVoid());
		uint32_t syncId = GetRegisterVal(0xFF891EAA);
		if (syncId)
		{
			a88 = a8c->GetSync(syncId);
			if (a88)
				a88->Bind(this, a7c);
		}
		a7c->SetRegisterVal(0xFFF7B8DF, GetRegisterVal(0xFFF7B8DF), false);
	}
	PushState();
	UpdatePitch();
	return true;
}


#pragma code_seg(".text$0093AA7E")
double SndPow(double x, int n)
{
	unsigned int e = n < 0 ? -n : n;
	double result = 1.0;
	for (;;)
	{
		if (e & 1)
			result *= x;
		e >>= 1;
		if (!e)
			break;
		x *= x;
	}
	if (n < 0)
		return 1.0 / result;
	return result;
}

#pragma code_seg(".text$0093ACD6")
float cHitTrackPlayer::CompletionTime()
{
	if (!a7c)
		return 0.0f;
	cRZAutoRefCount<cI09D002D2> sound;
	if (!a7c->QueryInterface(0x09D002D2, (void **)&sound.p))
		return 0.0f;
	cSndRef<cISndObj28> object(sound->GetObject28());
	if (!object)
		return 0.0f;
	cSndLength *length = object->GetLength();
	if (!length || !length->length)
		return 0.0f;
	return (float)object->GetPosition() / (float)length->length;
}


#pragma code_seg(".text$0093E8F4")
cHitTrackPlayer::cHitTrackPlayer() : f38(0), state(0), f40(0), f44(0), f48(0), refCount(0), b58(false), f5c(0), f64(0), f68(0),
	cmpEq(false), cmpGt(false), cmpLt(false), pc0(0), bc4(false), b100(false)
{
	regs.Resize(10);
	f70 = 0;
	f4c = 0;
	f54 = 0;
	cRZSysServPtrGame<cIGZService106077D2, 0x106077D2, 0x23CECBA0> soundService;
	a90 = soundService;
	cRZSysServPtrGame<cIGZServiceBB1BD9A8, 0xBB1BD9A8, 0x1B2CE671> logService;
	a8c = logService;
	cRZSysServPtrGame<cIGZService3AF85BB7, 0x3AF85BB7, 0x1AF85BFB> createService;
	a94 = createService;
	++gSndTrackCount;
}

#pragma code_seg(".text$0093E60A")
cHitTrackPlayer::~cHitTrackPlayer()
{
	if (pc0)
		pc0->Release();
	aac = 0;
	ab0 = 0;
	a7c = 0;
	a80 = 0;
	--gSndTrackCount;
}


#pragma code_seg(".text$0093A8B5")
bool cHitTrackPlayer::Update(uint32_t elapsed)
{
	return HandleTimerCallback(elapsed);
}

#pragma code_seg(".text$0093E602")
bool cHitTrackPlayer::Notify()
{
	return PushState();
}


// Callbacks over a child sound: if its id source (0x456B8F1D) reports `id`, stop (0x93AB4B)
// or restart (0x93ABD4) it. Both return false when they matched. (names inferred)
#pragma code_seg(".text$0093AB4B")
bool SndStopIfId(cIGZUnknown *object, uint32_t id, uint32_t)
{
	cRZAutoRefCount<cITrack> track;
	if (object->QueryInterface(0xBB1BE367, (void **)&track.p))
	{
		cRZAutoRefCount<cISndIdSource> source;
		if (track->GetTrackDef(0x456B8F1D, (void **)&source.p) && source->GetId() == id)
		{
			track->AsIGZSnd()->Kill();
			return false;
		}
	}
	return true;
}

#pragma code_seg(".text$0093ABD4")
bool SndRestartIfId(cIGZUnknown *object, uint32_t id, uint32_t)
{
	cRZAutoRefCount<cITrack> track;
	if (object->QueryInterface(0xBB1BE367, (void **)&track.p))
	{
		cRZAutoRefCount<cISndIdSource> source;
		if (track->GetTrackDef(0x456B8F1D, (void **)&source.p) && source->GetId() == id)
		{
			track->AsIGZSnd()->Stop();
			return false;
		}
	}
	return true;
}

#pragma code_seg(".text$0093BFEF")
bool cHitTrackPlayer::NoteOn(uint32_t)
{
	if (!a7c)
	{
		RZGetServiceBB1BD9A8()->Log(static_cast<cITrack *>(this), "Attempt to play note with no channel");
		return false;
	}
	UpdatePatch();
	bool r = a80->Play(0x400, 0, 1);
	PushState();
	UpdatePitch();
	return r;
}
#pragma code_seg()
