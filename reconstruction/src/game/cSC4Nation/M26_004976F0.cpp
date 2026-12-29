typedef unsigned char undefined;
undefined *  GetRegionDirectory_004976F0();
undefined *  GetRegionDownloadDirectory_00497700();
extern undefined DAT_00b21708;
extern undefined DAT_00b2171c;

#pragma code_seg(".text$004976F0")
undefined *  GetRegionDirectory_004976F0()
{
  return &DAT_00b21708;
}

#pragma code_seg(".text$00497700")
undefined *  GetRegionDownloadDirectory_00497700()
{
  return &DAT_00b2171c;
}
#pragma code_seg()
