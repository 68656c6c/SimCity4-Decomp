// ParseFiles of the parser that owns DoParseFile (0x680EA0). cParseError is named by its type descriptor
// at 0xB0A548; the other class, member and method names are inferred from what the calls do.
#include <vector>
#define GZ_UNKNOWN_NOVTABLE   // the root interface has no vtable stores in this object (see gzcom.h)
#include "models/RZString.h"

class cRZTimer_006812F0
{
public:
	void Restart();
	void GetElapsedTime(float *seconds);
	void Reset();
	uint32_t mData[6];
};

namespace nSCRes
{

	// (only the slots used here; names after what the calls do)
	class cIParseTarget_006812F0
	{
	public:
		virtual void vfn_0x00() = 0;
		virtual void vfn_0x04() = 0;
		virtual void Begin() = 0;
		virtual void Commit() = 0;
		virtual void End() = 0;
		virtual void vfn_0x14() = 0;
		virtual void vfn_0x18() = 0;
		virtual void vfn_0x1C() = 0;
		virtual void vfn_0x20() = 0;
		virtual void vfn_0x24() = 0;
		virtual void vfn_0x28() = 0;
		virtual bool IsReady() = 0;
	};

	class cParseError
	{
	public:
		virtual const char *GetMessage() const;
		int mCode;
	};

	struct cParseFile_006812F0
	{
		cRZString mDirectory;
		cRZString mFileName;
		bool mRequired;
	};

	class cFileParser_006812F0
	{
	public:
		virtual bool ParseFiles(int first, int count);
		int DoParseFile(const char *fileName, const char *directory);

		uint32_t pad_0x04[3];
		cIParseTarget_006812F0 *mTarget;
		std::vector<cParseFile_006812F0> mFiles;
		cRZString mMessage;
		bool mStopped;
		uint32_t pad_0x38[4];
		cRZTimer_006812F0 mTimer;
	};
}

// Inferred: the original fetches the elapsed seconds, never reads them and has two fwait (00681373, 0068139F). cl leaves these
// when the value is passed on to something that generates no code, not for the address, a reference or a plain statement.
// An empty trace function is the simplest such use; its name and purpose are guessed.
inline void TraceParseTime_006812F0(float) {}
#pragma code_seg(".text$006812F0")
bool nSCRes::cFileParser_006812F0::ParseFiles(int first, int count)
{
	bool failed = false;
	if (mTarget && mTarget->IsReady())
	{
		int lineCount = 0;
		mStopped = false;
		mTarget->Begin();
		for (int i = 0; i < count; ++i)
		{
			bool ok = true;
			mTimer.Restart();
			const cParseFile_006812F0 &file = mFiles[first + i];
			try
			{
				int lines = DoParseFile(file.mFileName.ToChar(), file.mDirectory.ToChar());
				float seconds;
				mTimer.GetElapsedTime(&seconds);
				TraceParseTime_006812F0(seconds);
				lineCount += lines;
			}
			catch (const cParseError &error)
			{
				if (file.mRequired || error.mCode != 2)
				{
					mMessage = error.GetMessage();
					if (file.mRequired)
						ok = false;
				}
			}
			failed = failed || !ok;
			mTimer.Reset();
		}
		if (!failed)
		{
			mTarget->Commit();
			mMessage.Sprintf("Successfully parsed %d lines", lineCount);
		}
		mTarget->End();
	}
	else
	{
		mMessage = "Not ready to parse";
	}
	return !failed;
}
#pragma code_seg()
