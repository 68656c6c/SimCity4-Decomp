// flags: o1
// More methods of the browser disk cache (see src/o1/NetCache.cpp; names inferred).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZFile.h"
#include "NetworkFileCache.h"
#include "cRZIniFile.h"
#include "sCacheBuf.h"
bool RZIsValidDirectory(const cRZString &dir);      // 0x0091B6CA
bool MakeDirectory91B738(const cRZString &dir);     // 0x0091B738

extern "C" long __cdecl time(long *t);

struct cBrowserStr
{
	uint8_t data[0x14];
	__forceinline cBrowserStr() { Construct(); }
	__forceinline ~cBrowserStr() { reinterpret_cast<cRZString *>(this)->cRZString::~cRZString(); }
	void Construct();   // 0x00578390
};

extern "C" void __cdecl RZStringSprintf(cRZString *string, const char *format, ...);
extern "C" const char *G_B16148;
extern "C" const char *G_B1614C;
extern "C" const char *G_B16150;
extern "C" const char *G_B16144;
void RZGetDefaultCacheDir(cRZString *out);   // 0x00918D35 (cdecl)

#include <hash_map>
typedef std::hash_map<cRZString, sCacheEntry, sCacheHash, sCacheEq> tCacheMap;

#pragma code_seg(".text$008FD258")
void NetworkFileCache::PurgeExpired()
{
	c58 = 0;
	for (tCacheMap::iterator it = map.begin(); it != map.end(); )
	{
		sCacheEntry &e = it->second;
		if ((unsigned)time(0) >= (unsigned)e.a2c)
		{
			tCacheMap::iterator cur = it;
			++it;
			if (e.buf)
				e.buf->Release();
			RemoveCachedFile(e);
			map.erase(cur);
		}
		else
			++it;
	}
}

#pragma code_seg(".text$008FD5B0")
bool NetworkFileCache::GetCachedDataAsFile(int key, cBrowserStr *out)
{
	c54++;
	if (++c58 > 0x28)
		PurgeExpired();
	tCacheMap::iterator it = map.find(*(const cRZString *)key);
	if (it != map.end())
	{
		sCacheEntry &e = it->second;
		int now = time(0);
		if (now >= e.a2c)
		{
			if (e.buf)
				e.buf->Release();
			RemoveCachedFile(e);
			map.erase(it);
		}
		else
		{
			if (out)
			{
				if (e.buf && e.name.size() == 0)
				{
					if (V26(key, &e))
					{
						if (!WriteDataToFile(&e.name, e.buf->data, e.a18))
							e.name.resize(0);
					}
				}
				*(cRZString *)out = dir;
				((cRZString *)out)->append(e.name);
			}
			e.a28 = now;
			return e.name.size() != 0;
		}
	}
	return false;
}

#pragma code_seg(".text$008FD69C")
bool NetworkFileCache::RemoveCachedData(const cRZString &key)
{
	c54++;
	if (++c58 > 0x28)
		PurgeExpired();
	tCacheMap::iterator it = map.find(key);
	if (it != map.end())
	{
		sCacheEntry &e = it->second;
		if (e.buf)
			e.buf->Release();
		RemoveCachedFile(e);
		map.erase(it);
	}
	return true;
}

#pragma code_seg(".text$008FC7D7")
bool NetworkFileCache::WriteDataToFile(const cRZString *key, const void *data, unsigned n)
{
	cRZString path(*static_cast<std::string *>(const_cast<cRZString *>(&dir)) + *static_cast<std::string *>(const_cast<cRZString *>(key)));
	cRZFile f(path);
	bool ok = false;
	if (f.Open(2, 3, 1))
	{
		if (f.Write(data, n))
			ok++;
		f.Close();
	}
	return ok;
}
#pragma code_seg()

#pragma code_seg(".text$008FC887")
int NetworkFileCache::FileSize(const cRZString *key)
{
	cRZString path(*static_cast<std::string *>(const_cast<cRZString *>(&dir)) + *static_cast<std::string *>(const_cast<cRZString *>(key)));
	cRZFile f(path);
	int n = 0;
	if (f.Open(1, 2, 1))
	{
		n = f.Length();
		f.Close();
	}
	return n;
}

#pragma code_seg(".text$008FC9B1")
bool NetworkFileCache::UpdateCacheIniFile()
{
	tCacheMap::iterator it = map.begin();
	unsigned i = 0;
	cRZString section(G_B16148);
	cRZString key;
	cRZString value;
	cRZString path(*static_cast<std::string *>(const_cast<cRZString *>(&dir)) + *static_cast<std::string *>(const_cast<cRZString *>(&name)));
	cRZIniFile ini(path);
	cRZFile::Remove(path);
	for (; it != map.end(); ++it)
	{
		std::pair<const cRZString, sCacheEntry> &p = *it;
		sCacheEntry &e = p.second;
		if (e.name.size() == 0 && e.buf)
		{
			if (V26((int)&p.first, &e))
			{
				if (!WriteDataToFile(&e.name, e.buf->data, e.a18))
					e.name.resize(0);
			}
		}
		if (e.name.size() != 0)
		{
			RZStringSprintf(&key, "CacheEntry%05u", i);
			RZStringSprintf(&value, "%s,%s,%u,%u,%u,%d,%d,%d", p.first.c_str(), e.name.c_str(), e.a18, e.a1c, e.a20, e.a24, e.a28, e.a2c);
			ini.WriteEntry(section, key, value);
			i++;
		}
	}
	return true;
}

#pragma code_seg(".text$008FD3F6")
bool NetworkFileCache::GetCachedDataAsData(int key, sCacheBuf **out)
{
	bool ok = false;
	c54++;
	if (++c58 > 0x28)
		PurgeExpired();
	tCacheMap::iterator it = map.find(*(const cRZString *)key);
	if (it != map.end())
	{
		sCacheEntry &e = it->second;
		int now = time(0);
		if (now >= e.a2c)
		{
			if (e.buf)
				e.buf->Release();
			RemoveCachedFile(e);
			map.erase(it);
		}
		else
		{
			if (out)
			{
				if (e.buf)
				{
					e.buf->refs++;
					*out = e.buf;
					ok = true;
					goto touch;
				}
				{
					cRZString path(dir);
					path.append(e.name);
					cRZFile f(path);
					if (f.Open(1, 2, 1))
					{
						int n = f.Length();
						if (n)
						{
							e.a18 = n;
							sCacheBuf *b = (sCacheBuf *)operator new(sizeof(sCacheBuf));
							if (b)
							{
								b->data = new char[n];
								b->size = n;
								b->refs = 0;
							}
							else
								b = 0;
							e.buf = b;
							e.buf->refs++;
							if (f.Read(e.buf->data, n))
								ok = true;
						}
						f.Close();
						if (ok)
						{
							e.buf->refs++;
							*out = e.buf;
							goto done;
						}
					}
					if (e.buf)
						e.buf->Release();
					cRZFile::Remove(path);
					map.erase(it);
				}
			done:;
			}
			else
				ok = true;
			if (ok)
			{
			touch:
				e.a28 = now;
			}
		}
	}
	return ok;
}

#pragma code_seg(".text$008FCD49")
bool NetworkFileCache::GetNewCacheFileName(cRZString *url, cRZString *outName)
{
	int t = time(0);
	cBrowserStr path;
	cRZFile f;
	cRZString ext;
	unsigned len = url->size();
	unsigned pos = url->rfind('.');
	if (pos < len)
	{
		unsigned n = len - pos;
		if (n <= 8 && n >= 2)
			ext.assign(*static_cast<std::string *>(url), pos, n);
	}
	for (unsigned i = 0; i < ext.size(); )
	{
		char c = ext[i];
		if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '.')
			i++;
		else
			ext.erase(i, 1);
	}
	ext.append(G_B1614C);
	for (int k = 0; k < 10000; t--, k++)
	{
		outName->Sprintf("%d%s", t, ext.c_str());
		*(cRZString *)&path = dir;
		((cRZString *)&path)->append(*static_cast<std::string *>(outName));
		f.SetPath(*(cRZString *)&path);
		if (f.Open(2, 0, 1))
		{
			f.Close();
			return true;
		}
	}
	return false;
}


#pragma code_seg(".text$008FDDE8")
bool NetworkFileCache::Init()
{
	if (!pad04)
	{
		if (dir.size() == 0)
		{
			RZGetDefaultCacheDir(&dir);
			dir.append("Maxis Network Cache\\");
		}
		if (!RZIsValidDirectory(dir))
			MakeDirectory91B738(dir);
		ReadCacheIniFile();
		RemoveUnusedCachedFiles();
		pad04 = 1;
	}
	return true;
}

#pragma code_seg(".text$008FD389")
NetworkFileCache::NetworkFileCache() : pad04(0), refs(0), dir(), name(G_B16144), map()
{
	c54 = 0;
	c58 = 0;
	defA = 0x2DC6C0;
	defB = 0x7A120;
	defTtl = 0x69780;
}

#pragma code_seg()
