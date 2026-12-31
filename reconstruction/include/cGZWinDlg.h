#ifndef SC4_CGZWINDLG_H
#define SC4_CGZWINDLG_H
// cGZWinDlg (Mac name; constructor 0x009CDB5A): the base of the dialog windows, cGZWin with the interface cIGZWinDlg (IID 0xC12E57E2) at +0xD8.
// Vtables 0x00AE2398 (window) and 0x00AE25F4 (interface). No members of its own.
#include "cGZWin.h"

class cIGZWinDlg : public cIGZUnknown
{
public:
	virtual void Post(uint32_t data) = 0;   // slot 3; name ours: posts message 0xF with the window and data to the window manager
};

class cGZWinDlg : public cGZWin, public cIGZWinDlg
{
public:
	cGZWinDlg();   // 0x009CDB5A
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009DA629
	virtual uint32_t AddRef();   // 0x008FB729
	virtual uint32_t Release();   // 0x008FB72E
	virtual bool GZOnCharacter(uint8_t character);   // 0x0091559A
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009DA676
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x0092B33A
	virtual ~cGZWinDlg();   // 0x009DA656
	virtual void Post(uint32_t data);   // 0x009DA6C5
};

#endif
