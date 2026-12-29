typedef unsigned int u32;
#define P(p,o) (*(u32*)((char*)(p)+(o)))
#define SW(o) { u32 t_ = P(a,o); P(a,o) = P(b,o); P(b,o) = t_; }

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg(".text$0058D830")
u32 FUN_0058d830() { return 0x49822f75; }
#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()
