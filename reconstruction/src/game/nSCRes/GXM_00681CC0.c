typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int __fastcall FUN_00681cc0(unsigned int self, int _edx, byte param_2);
void __fastcall FUN_00681f60(unsigned int *param_1);
unsigned int * __fastcall FUN_00681ff0(unsigned int *self, int _edx, byte param_2);
uint FUN_005e5620();
uint FUN_006817e0();
uint FUN_0090d990();
extern unsigned char PTR_FUN_00aaf4e0;
extern unsigned char PTR_FUN_00aaf4f0;







#pragma code_seg(".text$00681CC0")
unsigned int __fastcall FUN_00681cc0(unsigned int self, int _edx, byte param_2)
{
  FUN_006817e0();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}






/* mac: nSCRes::cFileParser::AddInputFilePath (mac 0041e342, fp) */



#pragma code_seg(".text$00681F60")
void __fastcall FUN_00681f60(unsigned int *param_1)
{
  *param_1 = &PTR_FUN_00aaf4f0;
  param_1[2] = &PTR_FUN_00aaf4e0;
  FUN_0090d990();
  return;
}






#pragma code_seg(".text$00681FF0")
unsigned int * __fastcall FUN_00681ff0(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00aaf4f0;
  self[2] = &PTR_FUN_00aaf4e0;
  FUN_0090d990();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSCResFilterFixedGroupAndTypeId::cSCResFilterFixedGroupAndTypeId (mac 0017493e, fp) */



/* mac: cSCResKeyInputView::getNextID (mac 00287320, fp) */



/* mac: cSCResKeyInputView::cSCResKeyInputView (mac 00287776, fp) */



/* mac: cSCResKeyInputView::createButton (mac 00286346, fp) */



/* mac: cSCResKeyInputView::doSpinnerChange (mac 002874c6, fp) */






/* mac: cSCResKeyInputView::~cSCResKeyInputView (mac 00286264, vtable) */



/* mac: cSCResKeyInputView::Init (mac 00286482, const) */



/* mac: cSCResKeyInputView::DoMessage (mac 00287636, vtable) */






/* mac: cSCResKeyEnumerator::QueryInterface (mac 003ac7a0, const) */










































/* mac: cSCResKeyTableEntryView::setSaveStatus (mac 003c8d56, calls) */















/* mac: cSCResKeyTableEntryView::deleteKey (mac 003c915a, fp) */



/* mac: cSCResKeyTableEntryView::cSCResKeyTableEntryView (mac 003ca67c, fp) */


