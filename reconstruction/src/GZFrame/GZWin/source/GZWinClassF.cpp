// flags: o1
// The tree window (interface 0x3AE8BAD2, vtables 0x00AE3240 and 0x00AE2FE0); class and members in cGZWinF2.h.
#include <map>
#include <string>
#include "gzcom.h"
#include "cGZWinF2.h"

#pragma code_seg(".text$009CFA42")
bool cGZWinF2::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x3AE8BAD2)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinF2 *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009D006C")
uint32_t cGZWinF2::Release()
{
	if (refCount > 1)
		return --refCount;
	SelfDestroy();
	return 0;
}

#pragma code_seg(".text$009CFAA6")
bool cGZWinF2::GetFlagF(uint32_t mask)
{
	return (flags & mask) != 0;
}

#pragma code_seg(".text$009CFAB9")
void cGZWinF2::SetPair138(int32_t a, int32_t b)
{
	if (pair138a != a || pair138b != b)
	{
		pair138b = b;
		dirty = true;
		pair138a = a;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009CFAF2")
void cGZWinF2::GetPair138(int32_t *a, int32_t *b)
{
	*a = pair138a;
	*b = pair138b;
}

#pragma code_seg(".text$009CFB0D")
void cGZWinF2::SetInt134(int32_t v)
{
	if (int134 != v)
	{
		dirty = true;
		int134 = v;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009CFB32")
void cGZWinF2::SetPair16C(int32_t a, int32_t b)
{
	pair16Ca = a;
	pair16Cb = b;
}

#pragma code_seg(".text$009CFB49")
void cGZWinF2::GetPair16C(int32_t *a, int32_t *b)
{
	*a = pair16Ca;
	*b = pair16Cb;
}

#pragma code_seg(".text$009CFB64")
void cGZWinF2::SetInt128(int32_t v)
{
	if (int128 != v)
	{
		dirty = true;
		int128 = v;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009CFB89")
void cGZWinF2::SetInt130(uint32_t v)
{
	if (v > count)
		v = count;
	if (int130 != v)
	{
		dirty = true;
		int130 = v;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009CFBBA")
uint32_t cGZWinF2::GetInt130()
{
	return int130;
}

#pragma code_seg(".text$009CFBC1")
void cGZWinF2::SetInt124(uint32_t v)
{
	uint32_t n = ConvertNativeToPackedRGB(v);
	if (int124 != n)
	{
		int124 = n;
		dirty = true;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009CFBF8")
uint32_t cGZWinF2::GetColor124()
{
	return ConvertPackedRGBToNative(int124);
}

#pragma code_seg(".text$009CFC0C")
int32_t cGZWinF2::GetInt180()
{
	return defaultColors[3];
}

#pragma code_seg(".text$009CFC13")
void cGZWinF2::PullBack()
{
	RemoveItem(0);
}

#pragma code_seg(".text$009CFC1B")
void cGZWinF2::SetObj(cIGZObjF2 *newObj)
{
	if (defObj != newObj)
	{
		if (newObj)
			newObj->AddRef();
		if (defObj)
			defObj->Release();
		defObj = newObj;
	}
}

#pragma code_seg(".text$009CFC50")
int32_t cGZWinF2::GetArr(int32_t index)
{
	if (index < 4)
		return defaultColors[index];
	return 0;
}

#pragma code_seg(".text$009CFC67")
void cGZWinF2::SetArr(int32_t index, int32_t value)
{
	if (index < 4)
		defaultColors[index] = value;
}

#pragma code_seg(".text$009D21F2")
int32_t cGZWinF2::GetItemInt1C(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
		return item->f1C;
	return 0;
}

#pragma code_seg(".text$009D2209")
bool cGZWinF2::SetItemInt1C(int32_t id, int32_t value)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		item->f1C = value;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D22BD")
cIGZObjF2 *cGZWinF2::GetItemObj(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
		return item->obj;
	return 0;
}

#pragma code_seg(".text$009D2226")
int32_t cGZWinF2::GetItemField(int32_t id, int32_t which)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		switch (which)
		{
		case 0:
			return item->f34;
		case 1:
			return item->f38;
		case 2:
			return item->f3C;
		case 3:
			return item->f40;
		}
	}
	return -1;
}

#pragma code_seg(".text$009D2343")
int32_t cGZWinF2::GetItemField2(int32_t id, int32_t which)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		switch (which)
		{
		case 0:
			return item->f24;
		case 1:
			return item->f2C;
		case 2:
			return item->f28;
		case 3:
			return item->f30;
		}
	}
	return 0;
}

#pragma code_seg(".text$009CFCE8")
void cGZWinF2::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	cGZWin::SetArea(left, top, right, bottom);
	dirty = true;
}

#pragma code_seg(".text$009D3F56")
bool cGZWinF2::Init()
{
	cGZWin::Init();
	if (!flag11C)
		InternalInit();
	Layout354F();
	return true;
}

#pragma code_seg(".text$009CFF09")
bool cGZWinF2::GZOnMouseWheel(int32_t x, int32_t z, uint32_t mouseFlags, int32_t delta)
{
	if (sbB)
	{
		uint32_t pos = pos158;
		if (delta < 0)
		{
			if (base168 + pos >= limit160)
				return true;
			pos++;
		}
		else
		{
			if (pos <= 0)
				return true;
			pos--;
		}
		sbB->SetValue(pos);
	}
	return true;
}
#pragma code_seg()
