@echo off

rem Batch to convert graphviz/dot files to a format which is useable by
rem Logile is typically stored in _log\swb\filegroup\batch

rem Set defaults
set RUNDOT_TOOLPATH=
set RUNDOT_SEARCHPATH=

rem Define temporary file
set RUNDOT_TMPFILE=%1\rba_BswM_ConfigTools_Report_RunDot.txt

@echo rba_BswM_ConfigTools_Report_Dot2Svg %DATE% %TIME%
@echo 0: %0
@echo 1: %1
@echo.

rem check arguments
if "%1"=="" echo Error: invalid argument, a input path must be specified as first argument! && exit /B 1

rem Search for input files (BswM_*.dot) and abort if there is none
@echo Searching for BswM_*.dot
rem @echo %TIME% > %RUNDOT_TMPFILE%
rem dir %1 >> %RUNDOT_TMPFILE%
dir /s /b %1\BswM_*.dot > %RUNDOT_TMPFILE%
if "%ERRORLEVEL%"=="1" @echo No dot files found, aborting now. && goto end

rem Retrieve latest path to eg_dot.exe from toolbase
if "%TB_ECL_EXTERNAL_LIBS_HOME%"=="" call tini ecl_external_libs latest
if NOT "%TB_ECL_EXTERNAL_LIBS_HOME%"=="" set RUNDOT_SEARCHPATH=%TB_ECL_EXTERNAL_LIBS_HOME%
if "%RUNDOT_SEARCHPATH%"=="" set RUNDOT_SEARCHPATH=C:\toolbase
@echo TB_ECL_EXTERNAL_LIBS_HOME=%TB_ECL_EXTERNAL_LIBS_HOME%
@echo RUNDOT_SEARCHPATH=%RUNDOT_SEARCHPATH%

rem Search for eg_dot.exe in the toolbase and store results in temporary file, ordered by date of the file (latest ist newest)
rem According to EMT-Gfell, search in external libs is sufficient
@echo Searching for eg_dot.exe...

for /f "usebackq delims==" %%i in (`dir /s /oD /b %RUNDOT_SEARCHPATH%\*eg_dot.exe`) do set RUNDOT_TOOLPATH=%%i
if "%ERRORLEVEL%"=="1" goto fnf_error

rem Check findings
if "%RUNDOT_TOOLPATH%"=="" goto fnf_error
if not exist "%RUNDOT_TOOLPATH%" goto fnf_error
@echo eg_dot.exe found: %RUNDOT_TOOLPATH%

rem Display version information
%RUNDOT_TOOLPATH% -V

rem Call dot with generated files
for %%i in (%1\BswM_*.dot) do echo Converting "%%~dpi%%~nxi" to "%%~dpi%%~ni.svg" && %RUNDOT_TOOLPATH% -Tsvg %%~dspi%%~nxi -o %%~dspi%%~ni.svg

goto end

:fnf_error
@echo Error: eg_dot.exe not found. Please make sure your toolbase is up to date. && exit /B 1

:end

rem Delete temporary file again which is not used anymore
if exist %RUNDOT_TMPFILE% del %RUNDOT_TMPFILE%

