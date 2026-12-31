void RZSTLFree(void *block);
extern unsigned char PTR_FUN_00a80810;


struct V1 { virtual int s0(int); virtual int s1(int); virtual int s2(int); virtual int s3(int); virtual int s4(int); virtual int s5(int); virtual int s6(int); virtual int s7(int); virtual int s8(int); virtual int s9(int); virtual int s10(int); virtual int s11(int); virtual int s12(int); virtual int s13(int); virtual int s14(int); virtual int s15(int); virtual int s16(int); virtual int s17(int); virtual int s18(int); virtual int s19(int); virtual int s20(int); virtual int s21(int); virtual int s22(int); virtual int s23(int); virtual int s24(int); virtual int s25(int); virtual int s26(int); virtual int s27(int); virtual int s28(int); virtual int s29(int); virtual int s30(int); virtual int s31(int); virtual int s32(int); virtual int s33(int); virtual int s34(int); virtual int s35(int); virtual int s36(int); virtual int s37(int); virtual int s38(int); virtual int s39(int); virtual int s40(int); virtual int s41(int); virtual int s42(int); virtual int s43(int); virtual int s44(int); virtual int s45(int); virtual int s46(int); virtual int s47(int); virtual int s48(int); virtual int s49(int); virtual int s50(int); virtual int s51(int); virtual int s52(int); virtual int s53(int); virtual int s54(int); virtual int s55(int); virtual int s56(int); virtual int s57(int); virtual int s58(int); virtual int s59(int); virtual int s60(int); virtual int s61(int); virtual int s62(int); virtual int s63(int); virtual int s64(int); virtual int s65(int); virtual int s66(int); virtual int s67(int); virtual int s68(int); virtual int s69(int); virtual int s70(int); virtual int s71(int); virtual int s72(int); virtual int s73(int); virtual int s74(int); virtual int s75(int); virtual int s76(int); virtual int s77(int); virtual int s78(int); virtual int s79(int); virtual int s80(int); virtual int s81(int); virtual int s82(int); virtual int s83(int); virtual int s84(int); virtual int s85(int); virtual int s86(int); virtual int s87(int); virtual int s88(int); virtual int s89(int); virtual int s90(int); virtual int s91(int); virtual int s92(int); virtual int s93(int); virtual int s94(int); virtual int s95(int); virtual int s96(int); virtual int s97(int); virtual int s98(int); virtual int s99(int); virtual int s100(int); virtual int s101(int); virtual int s102(int); virtual int s103(int); virtual int s104(int); virtual int s105(int); virtual int s106(int); virtual int s107(int); virtual int s108(int); virtual int s109(int); virtual int s110(int); virtual int s111(int); virtual int s112(int); virtual int s113(int); virtual int s114(int); virtual int s115(int); virtual int s116(int); virtual int s117(int); virtual int s118(int); virtual int s119(int); virtual int s120(int); virtual int s121(int); virtual int s122(int); virtual int s123(int); virtual int s124(int); virtual int s125(int); virtual int s126(int); virtual int s127(int); };
#define VC1(o,n,a0) ((V1*)(o))->s##n((int)(a0))

#pragma code_seg(".text$004865D0")
struct RZS865 { void *vt; int b; int e; int c; int d; RZS865(const char *); ~RZS865() { vt = &PTR_FUN_00a80810; if (b != 0) RZSTLFree((void *)b); } };
struct Ed865 { int MsgBox(const RZS865 &, int); char Save(int, int); char Close(char, char); };
struct Ch865 { void Closed(Ed865 *); };
char Ed865::Close(char arg2, char arg3)
{
  int arg1 = (int)this;
  char c1;
  int i3;

  c1 = '\0';
  if ((arg2 == '\0') || (*(char *)(arg1 + 300) == '\0')) {
LAB_00486646:
    c1 = '\x01';
  }
  else {
    {
      i3 = MsgBox(RZS865("Do you want to save this lot configuration?"), 4);
    }
    if (i3 == 0x5301814c) goto LAB_00486646;
    if (i3 == 0x53018149) {
      c1 = '\x01';
      goto LAB_0048666b;
    }
    if (i3 == 0x53018147) {
      return '\0';
    }
  }
  if ((arg3 != '\0') && (*(char *)(arg1 + 300) != '\0')) {
    c1 = Save(0,1);
  }
  if (c1 != 0) {
LAB_0048666b:
  if (*(int *)(arg1 + 0x15c) != 0) {
    (*(Ch865 **)(arg1 + 0x15c))->Closed(this);
  }
  VC1(*(int **)(arg1 + 0x48),16,arg1);
  }
  return c1;
}
#pragma code_seg()












