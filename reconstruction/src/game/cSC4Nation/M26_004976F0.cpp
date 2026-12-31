unsigned char *  GetRegionDirectory_004976F0();
unsigned char *  GetRegionDownloadDirectory_00497700();
extern unsigned char DAT_00b21708;
extern unsigned char DAT_00b2171c;

#pragma code_seg(".text$004976F0")
unsigned char *  GetRegionDirectory_004976F0()
{
  return &DAT_00b21708;
}

#pragma code_seg(".text$00497700")
unsigned char *  GetRegionDownloadDirectory_00497700()
{
  return &DAT_00b2171c;
}
#pragma code_seg()
