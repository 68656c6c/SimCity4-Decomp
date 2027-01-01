#ifndef SC4_CIGZCLIPBOARD78_H
#define SC4_CIGZCLIPBOARD78_H

#include "gzcom.h"

class cIGZString;

class cIGZClipboard78
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init(); virtual bool Shutdown(); virtual int32_t GetID(); virtual void SetID(int32_t id); virtual bool GetChangeNotificationEnabled(); virtual void SetChangeNotificationEnabled(uint8_t b);
	virtual uint32_t GetChangeCount();
	virtual bool IsClipboardDataTypeAvailable(uint32_t type);                    // 10
	virtual uint32_t GetAvailableClipboardDataTypes(uint32_t *arr, uint32_t *count);   // 11
	virtual cIGZUnknown *GetClipboardData(uint32_t type);                        // 13
	virtual bool GetClipboardData(uint32_t type, uint32_t iid, void **out);      // 12
	virtual bool SetClipboardData(cIGZUnknown *d, uint32_t notify);                  // 14
	virtual void Clear(uint32_t type);                                           // 15
	virtual bool GetClipboardText(cIGZString *out);                              // 17
	virtual bool GetClipboardText(uint32_t a, uint32_t b, uint32_t c);           // 16
	virtual bool m18(uint32_t a, uint32_t b, uint32_t c, uint32_t d);            // 18
	virtual bool SetClipboardText(const cIGZString *s, uint32_t a);              // 19
};

#endif
