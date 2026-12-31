#ifndef SC4_CIGZFRAMEWORK_H
#define SC4_CIGZFRAMEWORK_H
// cIGZFramework: 40 slots. Names and order: gzcom-dll, which spells it cIGZFrameWork (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The program sets no result in OnTick, OnIdle, SetDebugLevel and SetApplication; gzcom-dll has bool.
#include "gzcom.h"

class cIGZApp;
class cIGZCmdLine;
class cIGZCOM;
class cIGZExceptionNotification;
class cIGZFrameworkHooks;
class cIGZIStream;
class cIGZOStream;
class cIGZSystemService;
class cIGZDebugStream;


class cIGZFramework : public cIGZUnknown
{
public:
	virtual bool AddSystemService(cIGZSystemService *pService) = 0;   // slot 3
	virtual bool RemoveSystemService(cIGZSystemService *pService) = 0;
	virtual bool GetSystemService(uint32_t srvid, uint32_t riid, void **ppService) = 0;
	virtual bool EnumSystemServices(void *enumerator, cIGZUnknown *context, uint32_t iid) = 0;   // enumerator: cIGZUnknownEnumerator *; one more declaration of a class in this header changes the code of 0x0042C0E0 and 0x006FF520
	virtual bool AddHook(cIGZFrameworkHooks *pHooks) = 0;
	virtual bool RemoveHook(cIGZFrameworkHooks *pHooks) = 0;
	virtual bool AddToTick(cIGZSystemService *pService) = 0;
	virtual bool RemoveFromTick(cIGZSystemService *pService) = 0;   // slot 10
	virtual bool AddToOnIdle(cIGZSystemService *pService) = 0;
	virtual bool RemoveFromOnIdle(cIGZSystemService *pService) = 0;
	virtual int32_t GetOnIdleInterval() const = 0;
	virtual void SetOnIdleInterval(int32_t nInterval) = 0;   // 0x0087944F sets no result; gzcom-dll has bool
	virtual void OnTick(uint32_t totalTickFrames) = 0;
	virtual void OnIdle() = 0;
	virtual bool IsTickEnabled() const = 0;
	virtual void ToggleTick(bool bTick) = 0;
	virtual void Quit(int exitCode) = 0;
	virtual void AbortiveQuit(int exitCode) = 0;   // slot 20
	virtual cIGZCmdLine *CommandLine() = 0;
	virtual bool IsInstall() const = 0;
	virtual cIGZCOM *GetCOMObject() = 0;
	virtual int32_t GetState() const = 0;
	virtual cIGZDebugStream *GetDebugStream() = 0;
	virtual cIGZDebugStream *DefaultDebugStream() = 0;
	virtual cIGZDebugStream *DebugStream() = 0;
	virtual void SetDebugStream(cIGZDebugStream *debugStream) = 0;   // 0x008794BF sets no result; gzcom-dll has bool
	virtual void SetDebugLevel(int32_t level) = 0;
	virtual int GetDebugLevel() const = 0;   // slot 30
	virtual cIGZOStream *StdOut() = 0;
	virtual cIGZOStream *StdErr() = 0;
	virtual cIGZIStream *StdIn() = 0;
	virtual bool GetStream(int32_t type, uint32_t riid, void **ppvObj) = 0;
	virtual bool SetStream(int32_t type, cIGZUnknown *pUnknown) = 0;
	virtual void SetApplication(cIGZApp *app) = 0;
	virtual cIGZApp *Application() const = 0;
	virtual void ReportException(const char *szExcText) = 0;
	virtual cIGZExceptionNotification *ExceptionNotificationObj() const = 0;
};

#endif

