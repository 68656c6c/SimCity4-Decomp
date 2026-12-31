typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned long long ulonglong_00649290;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...); typedef double float10_00649290;
extern unsigned char DAT_00aa962c_00649290;
extern unsigned char DAT_00aa9970_00649290;
extern unsigned char DAT_00b0b6d0_00649290;
extern unsigned char DAT_00b0ba68_00649290;
extern unsigned char DAT_00b0ba70_00649290;
extern unsigned char DAT_00b0bc60_00649290;
extern unsigned char DAT_00b0bc88_00649290;
extern unsigned char DAT_00b0be88_00649290;
extern unsigned char DAT_00b0be8c_00649290;
extern unsigned char DAT_00b0be90_00649290;
extern unsigned char DAT_00b0bec4_00649290;
extern unsigned char DAT_00b0c0cc_00649290;
extern unsigned char DAT_00b0c0d8_00649290;
extern unsigned char DAT_00b0c198_00649290;
extern unsigned char DAT_00b0c25c_00649290;
extern unsigned char DAT_00b43ca8_00649290;
extern unsigned char DAT_00b43ccc_00649290;
extern unsigned char DAT_00b43cec_00649290;
extern unsigned char DAT_00b43d0c_00649290;
extern unsigned char DAT_00b45250_00649290;
extern unsigned char DAT_00b46730_00649290;
extern unsigned char DAT_00b46740_00649290;
extern unsigned char DAT_00b46744_00649290;
extern unsigned char DAT_00b46748_00649290;
extern unsigned char DAT_00b4674c_00649290;
extern unsigned char DAT_00b46750_00649290;
extern unsigned char DAT_00b46754_00649290;
extern unsigned char DAT_00b46778_00649290;
extern unsigned char PTR_DAT_00b0bed0_00649290;
extern unsigned char PTR_FUN_00aa9480_00649290;
extern unsigned char PTR_FUN_00aa94cc_00649290;
extern unsigned char PTR_FUN_00aa94d0_00649290;
extern unsigned char PTR_FUN_00aa94e0_00649290;
extern unsigned char PTR_FUN_00aa94f8_00649290;
extern unsigned char PTR_FUN_00aa955c_00649290;
extern unsigned char PTR_FUN_00aa9578_00649290;
extern unsigned char PTR_FUN_00aa9648_00649290;
extern unsigned char PTR_FUN_00aa9694_00649290;
extern unsigned char PTR_FUN_00aa9698_00649290;
extern unsigned char PTR_FUN_00aa96b0_00649290;
extern unsigned char PTR_FUN_00aa9714_00649290;
extern unsigned char PTR_FUN_00aa9730_00649290;
extern unsigned char PTR_FUN_00aa97b8_00649290;
extern unsigned char PTR_FUN_00aa9994_00649290;
extern unsigned char PTR_FUN_00aa99a8_00649290;
extern unsigned char PTR_FUN_00aa9b60_00649290;
extern unsigned char PTR_FUN_00aa9b78_00649290;
extern unsigned char PTR_FUN_00aa9bdc_00649290;
extern unsigned char PTR_FUN_00aa9bf8_00649290;
extern unsigned char PTR_FUN_00aa9c80_00649290;
extern unsigned char PTR_PTR_00aa1f38_00649290;
extern unsigned char PTR_PTR_00aa9b40_00649290;






































































#pragma code_seg(".text$00649290")
struct I_00649290_00649290 { virtual void vfn_0x0(); virtual void AddRef(); };
class cSC4PowerLineOccupant_00649290
{
public:
  void GetConnectedPoles(I_00649290_00649290 **arg2, I_00649290_00649290 **arg3, unsigned char *arg4);

  char unknown_0x00[0x4c];
  I_00649290_00649290 *firstPole;
  I_00649290_00649290 *secondPole;
  unsigned char unknown_0x54;
};

void cSC4PowerLineOccupant_00649290::GetConnectedPoles(I_00649290_00649290 **arg2, I_00649290_00649290 **arg3, unsigned char *arg4)
{
  if (firstPole != 0) {
    (firstPole)->AddRef();
  }
  *arg2 = firstPole;
  if (secondPole != 0) {
    (secondPole)->AddRef();
  }
  *arg3 = secondPole;
  *arg4 = unknown_0x54;
  return;
}







































































