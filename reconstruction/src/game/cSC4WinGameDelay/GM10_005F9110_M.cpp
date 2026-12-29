void __cdecl gzFree5e5620(void* p);
struct Base99 { void dtor(); };
struct Member { void dtor(); };
struct C2 { char pad_0xad[0xe0]; Member m; C2* del(unsigned char fl); void base(); };
#pragma code_seg(".text$005F9110")
C2* C2::del(unsigned char fl) { m.dtor(); ((Base99*)this)->dtor(); if (fl & 1) gzFree5e5620(this); return this; }
#pragma code_seg()
