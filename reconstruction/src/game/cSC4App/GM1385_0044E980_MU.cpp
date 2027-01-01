#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "cSC4App.h"

extern const char *DAT_00b07ed4_0044E980;   // the file name of the uploader
bool RZFileExists(const cIGZString &path);   // 0x00919E96
void RZConvertToSystemEncoding(const cRZString &source, cRZString *destination, int encoding);   // 0x0091152F
void FUN_0091234f_0044E980(char *, char *, int);

#pragma code_seg(".text$0044E980")
// The program is looked for in the plug-in folder of the user, then in that of the game, then in the folder of the game.
void cSC4App::LaunchExceptionReportUploader()
{
	cRZString path;
	GetUserPluginDirectory(path);
	path += DAT_00b07ed4_0044E980;
	if (RZFileExists(path))
	{
		RZConvertToSystemEncoding(path, &path, -1);
		FUN_0091234f_0044E980(const_cast<char *>(path.c_str()), const_cast<char *>(path.c_str()), 0);
	}
	else
	{
		GetPluginDirectory(path);
		path += DAT_00b07ed4_0044E980;
		if (RZFileExists(path))
		{
			RZConvertToSystemEncoding(path, &path, -1);
			FUN_0091234f_0044E980(const_cast<char *>(path.c_str()), const_cast<char *>(path.c_str()), 0);
		}
		else
		{
			GetAppDirectory(path);
			path += DAT_00b07ed4_0044E980;
			if (RZFileExists(path))
			{
				RZConvertToSystemEncoding(path, &path, -1);
				FUN_0091234f_0044E980(const_cast<char *>(path.c_str()), const_cast<char *>(path.c_str()), 0);
			}
		}
	}
}
#pragma code_seg()
