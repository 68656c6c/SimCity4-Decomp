@echo off
call "C:\Program Files\Microsoft Visual Studio .NET 2003\Common7\Tools\vsvars32.bat" >nul
set ICL=C:\Program Files\Intel\Compiler60\IA32
set PATH=%ICL%\Bin;%PATH%
set INCLUDE=%ICL%\Include;%INCLUDE%
cd /d C:\SimCity4\SC4000Projects\Ep1
del C:\SimCity4\try\@STEM@.obj 2>nul
icl /nologo /c /DSC4_SUPPORTS_MMX /DSC4_SUPPORTS_SSE /DSC4_SUPPORTS_3DNOW /DSC4_SUPPORTS_RDTSC /DSC4_SUPPORTS_X86 /IC:\SimCity4\try\include /O2 /MT @EXTRA@ /Gy /FoC:\SimCity4\try\@STEM@.obj C:\SimCity4\try\@BASE@ | findstr /v /x /c:"@BASE@"
