@echo off
set VC6=C:\SimCity4\ThirdParty\VC6
set PATH=%VC6%\BIN;%PATH%
set INCLUDE=%VC6%\INCLUDE
set LIB=%VC6%\LIB
rem (Visual C++ 6.0 with the back end of its Processor Pack, build 9044)
cd /d C:\SimCity4\SC4000Projects\Ep1
del C:\SimCity4\try\@STEM@.obj 2>nul
"%VC6%\BIN\CL.EXE" /nologo /c /B2C:\SimCity4\ThirdParty\VC6PP\BIN\C2.DLL /IC:\SimCity4\try\include @EXTRA@ /FoC:\SimCity4\try\@STEM@.obj C:\SimCity4\try\@BASE@ | findstr /v /x /c:"@BASE@"
