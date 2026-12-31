typedef unsigned int uint; typedef unsigned char byte;
typedef long long longlong;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_004a2310(unsigned int *self, int _edx, byte param_2);
uint FUN_005e5620();
extern unsigned char PTR_FUN_00a8f900;
extern unsigned char PTR_FUN_00a8f918;
extern unsigned char PTR_FUN_00a8f928;























































#pragma code_seg(".text$004A2310")
unsigned int * __fastcall FUN_004a2310(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00a8f928;
  self[1] = &PTR_FUN_00a8f918;
  self[2] = &PTR_FUN_00a8f900;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}






/* mac: cSC4PropManager::Read (mac 0012ced8, fp) */



/* mac: cSC4PropManager::CreateGenericProp (mac 0012cf92, fp) */



/* mac: cSC4PropManager::PostPropExemplarDataUpdatedMessage (mac 0012d4fc, const) */















/* mac: cSC4PropManager::LoadPropProperties (mac 0012eb1c, fp) */



/* mac: cSC4PropManager::CreateProp (mac 0012ec86, fp) */









/* mac: __gnu_cxx::hash_map<unsigned_long,cGZPersistResourceKey,__gnu_cxx::hash<unsigned_long>,std::equal_to<unsigned_long>,std::allocator<cGZPersistResourceKey>>::operator[] (mac 0065a162, calls) */



/* mac: cSC4PropManager::DoMessage (mac 0012e090, fp) */





