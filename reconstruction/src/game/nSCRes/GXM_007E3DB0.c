typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_007e3db0(unsigned int *self, int _edx, byte param_2);
void __fastcall FUN_007e5030(unsigned int *param_1);
unsigned int __fastcall FUN_007e5140(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();
extern unsigned char PTR_FUN_00a9f7a8;























































/* mac: cSC4RenderProperties::cProperties::cProperties (mac 006bf52e, fp) */


















/* mac: (anonymous_namespace)::cRuleCommand::RegisterCommands (mac 0076606c, vtable) */



/* mac: nSCRes::cEndBlockCommand::~cEndBlockCommand (mac 0077955a, vtable) */
#pragma code_seg(".text$007E3DB0")
unsigned int * __fastcall FUN_007e3db0(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00a9f7a8;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}















/* mac: (anonymous_namespace)::cRuleCommand::Parse (mac 00768144, string) */









/* mac: cSC4RuleParser::cSC4RuleParser (mac 003df66e, calls) */









#pragma code_seg(".text$007E5140")
unsigned int __fastcall FUN_007e5140(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_007e5030)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}











