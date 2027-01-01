// flags: o1
#include "cGZDBSegmentPackedFile.h"

bool __cdecl GetPathDirectory(const cIGZString &path, cIGZString &directory);                          // 0x0091A847
bool __cdecl RZMakeTempFileName(const cIGZString &directory, cIGZString &fileName, int32_t unknown);   // 0x0091A686

#pragma code_seg(".text$00972233")
bool cGZDBSegmentPackedFile::CompactDatabase()
{
	cRZCriticalSectionHolder lock(criticalSection);
	bool result = false;
	if (!isCompacting)
	{
		isCompacting = true;
		if (openFlags & 3)
		{
			if (holes.size() == 0)
			{
				if (header.holeEntryCount)
				{
					FreeSpace(header.holeRecordOffset, header.holeRecordSize);
					header.holeEntryCount = 0;
					header.holeRecordOffset = 0;
					header.holeRecordSize = 0;
					holesChanged = false;
				}
				else
					result = true;
			}
			if (holes.size() != 0 && (openFlags & 2) && openRecords.size() == 0)
			{
				if (header.holeEntryCount)
				{
					FreeSpace(header.holeRecordOffset, header.holeRecordSize);
					header.holeEntryCount = 0;
					header.holeRecordOffset = 0;
					header.holeRecordSize = 0;
					holesChanged = false;
				}
				if (recordIndex->size() == 0)
				{
					compressedRecords.clear();
					header.indexEntryCount = 0;
					header.indexRecordOffset = 0;
					header.indexTableSize = 0;
					recordsChanged = false;
					file.SetLength(0x60);
					result = true;
				}
				else
				{
					cRZString tmp1("TempDBSegmentPackedFile_");
					cRZString tmp2("TempDBSegmentPackedFile_");
					cRZString base;
					GetPathDirectory(path, base);
					if (RZMakeTempFileName(base, tmp1, 0))
					{
						if (RZMakeTempFileName(base, tmp2, 0))
						{
							if (cRZFile::FileExists(tmp2))
								cRZFile::Remove(tmp2);
							cGZDBSegmentPackedFile *other = new cGZDBSegmentPackedFile;
							other->AddRef();
							if (other->Init())
							{
								other->SetPath(tmp1);
								if (other->Open(true, true))
								{
									cGZPersistDBSegment *seg = other;
									if (CopyDatabaseRecords(seg, 0, false, true) != (uint32_t)-1)
									{
										other->SetHoleUseFlags(0);
										if (other->Close())
										{
											other->Shutdown();
											holeUseFlags &= ~1;
											if (Close())
											{
												if (cRZFile::Rename(path, tmp2))
												{
													if (cRZFile::Rename(tmp1, path))
														result = Open((openFlags | 1) != 0, (openFlags | 2) != 0);
													else
														cRZFile::Rename(tmp2, path);
												}
											}
										}
									}
									if (other->IsOpen())
										other->Close();
								}
								other->Shutdown();
							}
							other->Release();
							if (cRZFile::FileExists(tmp2))
								cRZFile::Remove(tmp2);
						}
						if (cRZFile::FileExists(tmp1))
							cRZFile::Remove(tmp1);
					}
				}
			}
		}
		isCompacting = false;
	}
	return result;
}

#pragma code_seg()
