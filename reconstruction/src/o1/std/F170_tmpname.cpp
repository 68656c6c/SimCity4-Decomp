// flags: o1
// Temporary file names: a unique name is created as an empty file.
#include <windows.h>
#include <time.h>
#include <vector>
#include <string>
#include "cRZString.h"

class cIGZFile : public cIGZUnknown
{
public:
	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags) = 0;
	virtual bool IsOpen() const = 0;
	virtual bool Close() = 0;
	virtual int32_t Position() = 0;
	virtual int32_t Length() = 0;
	virtual bool SetLength(uint32_t length) = 0;
	virtual int32_t SeekToBegin() = 0;
	virtual int32_t SeekToEnd() = 0;
	virtual int32_t SeekToRelativePosition(int32_t offset) = 0;
	virtual int32_t SeekToPosition(int32_t position) = 0;
	virtual int32_t Seek(int32_t offset, int32_t mode) = 0;
	virtual bool Read(void *data, uint32_t byteCount) = 0;
	virtual bool ReadWithCount(void *data, uint32_t &byteCount) = 0;
	virtual bool Write(const void *data, uint32_t byteCount) = 0;
	virtual bool WriteWithCount(const void *data, uint32_t &byteCount) = 0;
	virtual bool Flush() = 0;
	virtual bool Remove() = 0;
	virtual bool Rename(const cIGZString &newName) = 0;
	virtual bool Exists() = 0;
	virtual bool Copy(const cIGZString &srcName, bool overwrite) = 0;
	virtual bool Copy(const cIGZFile &srcFile, bool overwrite) = 0;
	virtual void GetPath(cIGZString &path) const = 0;
	virtual const cIGZString &GetPath() const = 0;
	virtual const char *GetPathCStr() const = 0;
	virtual void SetPath(const cIGZString &path) = 0;
	virtual void SetPath(const char *path) = 0;
	virtual bool GetOpenModes(uint32_t &accessFlags, uint32_t &createMode, uint32_t &shareFlags) = 0;
	virtual void GetBuffering(uint32_t &readBufferSize, uint32_t &writeBufferSize) = 0;
	virtual bool SetBuffering(uint32_t readBufferSize, uint32_t writeBufferSize) = 0;
};

class cRZFile : public cIGZFile
{
public:
	cRZFile();
	cRZFile(const cIGZString &pathStr);
	cRZFile(const char *pathCStr);

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual int32_t Position();
	virtual int32_t Length();
	virtual bool SetLength(uint32_t length);
	virtual int32_t SeekToBegin();
	virtual int32_t SeekToEnd();
	virtual int32_t SeekToRelativePosition(int32_t offset);
	virtual int32_t SeekToPosition(int32_t position);
	virtual int32_t Seek(int32_t offset, int32_t mode);
	virtual bool Read(void *data, uint32_t byteCount);
	virtual bool ReadWithCount(void *data, uint32_t &byteCount);
	virtual bool Write(const void *data, uint32_t byteCount);
	virtual bool WriteWithCount(const void *data, uint32_t &byteCount);
	virtual bool Flush();
	virtual bool Remove();
	virtual bool Rename(const cIGZString &newName);
	virtual bool Exists();
	virtual bool Copy(const cIGZString &srcName, bool overwrite);
	virtual bool Copy(const cIGZFile &srcFile, bool overwrite);
	virtual void GetPath(cIGZString &path) const;
	virtual const cIGZString &GetPath() const;
	virtual const char *GetPathCStr() const;
	virtual void SetPath(const cIGZString &path);
	virtual void SetPath(const char *path);
	virtual bool GetOpenModes(uint32_t &accessFlags, uint32_t &createMode, uint32_t &shareFlags);
	virtual void GetBuffering(uint32_t &readBufferSize, uint32_t &writeBufferSize);
	virtual bool SetBuffering(uint32_t readBufferSize, uint32_t writeBufferSize);
	virtual ~cRZFile();

	bool OpenFile(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags);   // 0x00919B00

protected:
	static bool FileExists(const cIGZString &name);
	static bool Rename(const cIGZString &oldName, const cIGZString &newName);
	static bool Copy(const cIGZString &srcName, const cIGZString &destName, bool overwrite);

protected:
	void UpdateErrorCode();
	bool FillReadBuffer();
	bool FillWriteBuffer(const uint8_t *data, int size);
	bool FlushWriteBuffer();

	cRZString path;                     // +0x04
	bool isOpen;                        // +0x18
	HANDLE fileHandle;                  // +0x1C
	uint32_t accessFlags;               // +0x20
	uint32_t createMode;                // +0x24
	uint32_t shareFlags;                // +0x28
	uint32_t refCount;                  // +0x2C
	uint32_t lastError;                 // +0x30
	cRZString unknown34;                // +0x34
	int32_t position;                   // +0x48 (as the caller sees it)
	uint32_t filePointer;               // +0x4C (the handle's)
	uint32_t readBufferSize;            // +0x50
	std::vector<uint8_t> readBuffer;           // +0x54
	int32_t bufferedReadFilePosition;   // +0x60
	int32_t readBytesBuffered;          // +0x64
	uint32_t writeBufferSize;           // +0x68
	std::vector<uint8_t> writeBuffer;          // +0x6C
	uint32_t bufferedWriteFilePosition; // +0x78
	int32_t writeBytesBuffered;         // +0x7C
};

bool RZGetTempPath(cRZString *path);              // 0x00918D35
uint32_t __cdecl NextCharLenB(const char *text, uint32_t length, int mode);   // 0x009106A9
extern int gRZMaxNameBytes;                      // 0x00B16994

// (cut a name to at most maxBytes, on a character boundary; takes the string in a register)
#pragma code_seg(".text$00918852")
static __declspec(noinline) void TruncateName(cRZString &name, uint32_t maxBytes)
{
	uint32_t i = 0;
	uint32_t size = name.length();
	const char *data = name.c_str();
	while (i < size)
	{
		uint32_t n = NextCharLenB(data + i, size - i, -2);
		if (n == 0 || n + i > maxBytes)
			break;
		i += n;
	}
	if (i < size)
		name.erase(i);
}

// (creates an empty file <temp directory><name><time><suffix>, counting the time down until the name is free)
#pragma code_seg(".text$0091A497")
bool __cdecl MakeTempPathName(cIGZString &name, const cIGZString *suffix)
{
	time_t seed = time(0);
	cRZString tempName;
	cRZString prefix(name);
	cRZString directory;
	cRZString suffixString;
	RZGetTempPath(&directory);
	if (suffix)
		suffixString = *suffix;
	else
		suffixString = ".tmp";
	TruncateName(prefix, gRZMaxNameBytes);
	if (prefix.empty())
		prefix = "RZ_";
	for (int i = 0; i < 10000; i++)
	{
		cRZString unused;   // (constructed and destroyed by the original, never read)
		tempName.Sprintf("%s%s%d%s", directory.c_str(), prefix.c_str(), seed, suffixString.c_str());
		cRZFile file(tempName);
		if (file.OpenFile(3, 0, 0))
		{
			file.Close();
			name.FromChar(tempName.c_str(), tempName.size());
			return true;
		}
		seed--;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/o1/std/F170_tmpname.cpp
// merge-vas: 0091A497

// creates an empty file with an unused name in a directory; the name gets the given or the ".tmp" suffix
#pragma code_seg(".text$0091A686")
bool __cdecl MakeTempFileName(const cIGZString &directory, cIGZString &name, const cIGZString *suffix)
{
	time_t seed = time(0);
	cRZString tempName;
	cRZString prefix(name);
	cRZString suffixString;
	if (suffix)
		suffixString = *suffix;
	else
		suffixString = ".tmp";
	TruncateName(prefix, gRZMaxNameBytes);
	if (prefix.empty())
		prefix = "RZ_";
	for (int i = 0; i < 10000; i++)
	{
		cRZString unused;   // (constructed and destroyed by the original, never read)
		tempName.Sprintf("%s%s%d%s", directory.ToChar(), prefix.c_str(), seed, suffixString.c_str());
		cRZFile file(tempName);
		if (file.OpenFile(3, 0, 0))
		{
			file.Close();
			name.FromChar(tempName.c_str(), tempName.size());
			return true;
		}
		seed--;
	}
	return false;
}
#pragma code_seg()
