
@echo OFF
rem ---------------------------------------------------------------------------------------------------------
rem  
rem  File:       [TargetPort]__Os_gen.bat
rem  Date:       Feb 01 2012
rem  Author:     Thomas Wermter
rem
rem  CopyRight   Robert Bosch GmbH - CDG-SMT/ESB2
rem
rem  Intention:  This file is used to call the RTA-OS generator with the setup targets and given command line
rem
rem
rem  Date:       March 01 2013
rem  Author:     Achim Schaefer
rem  
rem  Change:     merged scripts
rem
rem ---------------------------------------------------------------------------------------------------------

setlocal


REM ******************************************** TARGET PORT START ******************************************
REM -------------------------------------------------------------------------------
   set OS_TARGET_PORT=rtaos.target_tricore.hightec
   set OS_TARGET_PORT_VERSION=5.0.6
	
REM -------------------------------------------------------------------------------
REM ******************************************** TARGET PORT END ********************************************   


pushd %~dp0..\Os\RTAOSTool
call Os_SetupOSTool.bat
popd

rtaosgen.exe --target_include:%CUBASOS_TARGET% %*
endlocal

rem  exit statement added to Support error notification to BCT - AWB/AEEE Tool
exit /b %errorlevel%