@echo off

rem Specify the filename of the .zip report
set REPORT_ZIP_FILE=my_fc_unittest_report.zip

rem Specify the CTC Report Option: mcdc,m,d,f,s or mcdc or m or d or f or s
set CTC_REPORT_OPTION = s

rem Specify the SRV_MDG option: 0(BCU Service library)/1(MDG Service library)/2(MDGEvo Service library)
set SRV_MDG=1

rem [BCU-GeneratedCommand-Start]
call :run_bcu_cmd
rem [BCU-GeneratedCommand-End]

exit /b 0

:run_bcu_cmd
set REPORT_ZIP_FILE=my_fc_unittest_report%SCENARIO%.zip
set REPORT_HTML_FILE=bcu_unittest_report%SCENARIO%.html
set CTC_HTML_REPORT=CTC-HTML-REPORT%SCENARIO%
call "%~dp0\bcu.cmd" -ctc -exe %* make run getcov zip
