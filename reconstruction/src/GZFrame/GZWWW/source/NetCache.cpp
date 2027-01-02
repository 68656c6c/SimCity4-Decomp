// flags: o1
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZFile.h"
#include "NetworkFileCache.h"
#include "sCacheBuf.h"
bool RZIsPathSeparator(char c);                     // 0x005F8FE0
bool RZIsValidDirectory(const cRZString &dir);      // 0x0091B6CA
bool MakeDirectory91B738(const cRZString &dir);     // 0x0091B738

extern "C" long __cdecl time(long *t);

#include <hash_map>
typedef std::hash_map<cRZString, sCacheEntry, sCacheHash, sCacheEq> tCacheMap;

#pragma code_seg(".text$008FC3EF")
uint32_t NetworkFileCache::Release()
{
	if (refs > 1)
		return --refs;
	delete this;
	return 0;
}

#pragma code_seg(".text$008FCC18")
bool NetworkFileCache::GetCacheDirectory(cRZString &out)
{
	out = dir;
	return true;
}

#pragma code_seg(".text$008FCC2A")
bool NetworkFileCache::SetCacheDirectory(const cRZString &d)
{
	dir = d;
	if (dir.size() != 0)
	{
		if (!RZIsPathSeparator(dir[dir.size() - 1]))
			dir.push_back('\\');
		if (RZIsValidDirectory(dir))
			return true;
		if (MakeDirectory91B738(dir))
			return true;
	}
	return false;
}

#pragma code_seg(".text$008FCC87")
bool NetworkFileCache::GetCacheIniFileName(cRZString &out)
{
	out = name;
	return true;
}

#pragma code_seg(".text$008FCC99")
bool NetworkFileCache::SetCacheIniFileName(const cRZString &n)
{
	cRZString path(dir);
	path.append(name);
	if (cRZFile::FileExists(path))
		cRZFile::Remove(path);
	name = n;
	return true;
}

#pragma code_seg(".text$008FD3D9")
bool NetworkFileCache::Shutdown()
{
	if (pad04)
	{
		UpdateCacheIniFile();
		ClearAll();
		pad04 = 0;
	}
	return true;
}

#pragma code_seg(".text$008FC92D")
sCacheEntry::sCacheEntry(const sCacheEntry &o) : name(o.name), buf(o.buf), a18(o.a18), a1c(o.a1c), a20(o.a20), a24(o.a24), a28(o.a28), a2c(o.a2c)
{
}

#pragma code_seg(".text$008FCD0A")
sCacheEntry &sCacheEntry::operator=(const sCacheEntry &o)
{
	name = o.name;
	buf = o.buf;
	a18 = o.a18;
	a1c = o.a1c;
	a20 = o.a20;
	a24 = o.a24;
	a28 = o.a28;
	a2c = o.a2c;
	return *this;
}

#pragma code_seg(".text$008FC450")
unsigned sCacheHash::operator()(const cRZString &s) const
{
	unsigned h = 0;
	unsigned i = 0;
	unsigned n = s.size();
	for (; i < n; ++i)
		h = (h << 1) ^ s[i];
	return h;
}

#pragma code_seg(".text$008FD227")
bool NetworkFileCache::GetCachedFileInfo(const cRZString &key, sCacheEntry *out)
{
	tCacheMap::iterator it = map.find(key);
	if (it != map.end())
	{
		*out = it->second;
		return true;
	}
	return false;
}

#pragma code_seg(".text$008FD2CC")
void NetworkFileCache::ClearAll()
{
	for (tCacheMap::iterator it = map.begin(); it != map.end(); ++it)
	{
		if (it->second.buf)
			it->second.buf->Release();
	}
	map.clear();
}

#pragma code_seg(".text$008FC5B3")
bool NetworkFileCache::GetCachedFileInfo(const cRZString &key, sCacheEntry **out)
{
	tCacheMap::iterator it = map.find(key);
	if (it != map.end())
	{
		if (out)
			*out = &it->second;
		return true;
	}
	return false;
}

#pragma code_seg(".text$008FC669")
bool NetworkFileCache::RemoveCachedFile(const sCacheEntry &e)
{
	if (e.name.size() != 0)
	{
		cRZString full(static_cast<const std::string &>(dir) + e.name);
		cRZFile::Remove(full);
		return true;
	}
	return false;
}

#pragma code_seg(".text$008FD0DC")
bool NetworkFileCache::IsCachedDataPresent(const cRZString &key)
{
	tCacheMap::iterator it = map.find(key);
	if (it != map.end())
	{
		sCacheEntry &e = it->second;
		if (time(0) >= e.a2c)
		{
			if (e.buf)
				e.buf->Release();
			RemoveCachedFile(e);
			map.erase(it);
		}
		else
			return true;
	}
	return false;
}

#pragma code_seg(".text$008FD145")
bool NetworkFileCache::IsCachedDataPresentAsRAMData(const cRZString &key)
{
	tCacheMap::iterator it = map.find(key);
	if (it != map.end())
	{
		sCacheEntry &e = it->second;
		if (time(0) >= e.a2c)
		{
			if (e.buf)
				e.buf->Release();
			RemoveCachedFile(e);
			map.erase(it);
		}
		else
			return e.buf != 0;
	}
	return false;
}

#pragma code_seg(".text$008FD1B4")
bool NetworkFileCache::IsCachedDataPresentAsFileData(const cRZString &key)
{
	tCacheMap::iterator it = map.find(key);
	if (it != map.end())
	{
		sCacheEntry &e = it->second;
		if (time(0) >= e.a2c)
		{
			if (e.buf)
				e.buf->Release();
			RemoveCachedFile(e);
			map.erase(it);
		}
		else
			return e.name.size() != 0;
	}
	return false;
}

#pragma code_seg()

// Bucket table growth of the cache map (0x008FC4F6): the insert instantiates it.
template <int N> struct cUse { void Run(tCacheMap *map, const tCacheMap::value_type &v) { map->insert(v); } };
template struct cUse<0>;
// @place 008FC4F6 ?resize@?$hashtable@U?$pair@$$CBVcRZString@@UsCacheEntry@@@_STL@@VcRZString@@UsCacheHash@@U?$_Select1st@U?$pair@$$CBVcRZString@@UsCacheEntry@@@_STL@@@2@UsCacheEq@@V?$allocator@U?$pair@$$CBVcRZString@@UsCacheEntry@@@_STL@@@2@@_STL@@QAEXI@Z
