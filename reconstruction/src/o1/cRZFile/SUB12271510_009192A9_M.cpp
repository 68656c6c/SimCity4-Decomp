// flags: o1
// cRZFile: the framework's cIGZFile over a Win32 file handle, with read and
// write buffering (vtable 0x00ABFED0). Interface order follows Scion; the
// layout is the original's, which has 0x14 more bytes than Scion's before
// the position (assumed here to be a second string).
#include <windows.h>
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
	virtual bool Copy(const cIGZFile &srcFile, bool overwrite) = 0;
	virtual bool Copy(const cIGZString &srcName, bool overwrite) = 0;
	virtual void GetPath(cIGZString &path) const = 0;
	virtual const cIGZString &GetPath() const = 0;
	virtual const char *GetPathCStr() const = 0;
	virtual void SetPath(const cIGZString &path) = 0;
	virtual void SetPath(const char *path) = 0;
	virtual bool GetOpenModes(uint32_t &accessFlags, uint32_t &createMode, uint32_t &shareFlags) = 0;
	virtual void GetBuffering(uint32_t &readBufferSize, uint32_t &writeBufferSize) = 0;
	virtual bool SetBuffering(uint32_t readBufferSize, uint32_t writeBufferSize) = 0;
};

// The buffers' resize(n) is an out-of-line STLport instantiation in the
// original (0x00478AA0); this STLport would expand it inline, so it is
// called through a non-inline declaration with the same signature.
class tRZFileBuffer : public std::vector<uint8_t>
{
public:
	void ResizeNotInline(size_type newSize);
};

class cRZFile : public cIGZFile
{
public:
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
	virtual bool Copy(const cIGZFile &srcFile, bool overwrite);
	virtual bool Copy(const cIGZString &srcName, bool overwrite);
	virtual void GetPath(cIGZString &path) const;
	virtual const cIGZString &GetPath() const;
	virtual const char *GetPathCStr() const;
	virtual void SetPath(const cIGZString &path);
	virtual void SetPath(const char *path);
	virtual bool GetOpenModes(uint32_t &accessFlags, uint32_t &createMode, uint32_t &shareFlags);
	virtual void GetBuffering(uint32_t &readBufferSize, uint32_t &writeBufferSize);
	virtual bool SetBuffering(uint32_t readBufferSize, uint32_t writeBufferSize);
	virtual ~cRZFile();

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
	tRZFileBuffer readBuffer;           // +0x54
	int32_t bufferedReadFilePosition;   // +0x60
	int32_t readBytesBuffered;          // +0x64
	uint32_t writeBufferSize;           // +0x68
	tRZFileBuffer writeBuffer;          // +0x6C
	uint32_t bufferedWriteFilePosition; // +0x78
	int32_t writeBytesBuffered;         // +0x7C
};

#pragma code_seg(".text$009192A9")
bool cRZFile::ReadWithCount(void *data, uint32_t &byteCount)
{
    if (isOpen)
    {
        if (byteCount != 0)
        {
            if (writeBytesBuffered != 0)
            {
                FlushWriteBuffer();
            }
            if (readBufferSize != 0)
            {
                uint8_t *dest = (uint8_t *)data;
                int32_t remaining = byteCount;
                bool result = true;
                int32_t count;
                if (position >= bufferedReadFilePosition)
                {
                    if (position < bufferedReadFilePosition + readBytesBuffered)
                    {
                        int32_t offset = position - bufferedReadFilePosition;
                        count = readBytesBuffered - offset < remaining ? readBytesBuffered - offset : remaining;
                        memcpy(dest, &readBuffer[0] + offset, count);
                        dest += count;
                        remaining -= count;
                        position += count;
                    }
                }
                while (remaining != 0)
                {
                    bufferedReadFilePosition = 0;
                    readBytesBuffered = 0;
                    if (filePointer != position)
                    {
                        result = SeekToPosition(position) == position;
                    }
                    if (!result)
                    {
                        break;
                    }
                    result = FillReadBuffer();
                    if (!result || readBytesBuffered == 0)
                    {
                        break;
                    }
                    count = readBytesBuffered < remaining ? readBytesBuffered : remaining;
                    memcpy(dest, &readBuffer[0], count);
                    dest += count;
                    remaining -= count;
                    position += count;
                }
                byteCount -= remaining;
                return result;
            }
            BOOL ok = ReadFile(fileHandle, data, byteCount, (DWORD *)&byteCount, NULL);
            if (ok)
            {
                filePointer += byteCount;
            }
            else
            {
                filePointer = SetFilePointer(fileHandle, 0, NULL, FILE_CURRENT);
                UpdateErrorCode();
            }
            position = filePointer;
            return ok != 0;
        }
        return true;
    }
    return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
