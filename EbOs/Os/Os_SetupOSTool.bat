@echo OFF
rem ---------------------------------------------------------------------------------------------------------
rem  
rem  File:       Os_SetupOSToll.bat
rem  Date:       Feb 17 2012
rem  Author:      Thomas Wermter
rem
rem  CopyRight   Robert Bosch GmbH - CDG-SMT/ESB2
rem
rem  Intention:  This file is used to initialize a defined tool environment for the operating system 
rem              generator and to synchronize the project context with its corresponding toolbase
rem              environment.
rem              This file is called by the different target port batch files. It defines which RTA-OS
rem              tool is used.
rem
rem
rem  Date:       March 01 2013
rem  Author:     Achim Schaefer
rem  
rem  Change:     merged scripts
rem
rem ---------------------------------------------------------------------------------------------------------


rem ---------------------------------------------------------------------------------------------------------
rem  Define which RTA-OS Tool shall be used
rem ---------------------------------------------------------------------------------------------------------
    call RTAOSTool_5_4_3.bat


rem ---------------------------------------------------------------------------------------------------------
rem  Setup Toolbase
rem ---------------------------------------------------------------------------------------------------------

    echo ----------------------------------------------------------------------------------------------------
    echo     RTA OS Generator Setup
    echo ----------------------------------------------------------------------------------------------------

rem ---------------------------------------------------------------------------------------------------------
rem  Target Initialization
rem ---------------------------------------------------------------------------------------------------------
    echo.
    echo.|SET /p =  - initialize toolbase target cdg.de .......................................................  

    if "%TBCON_ACTIVE%" NEQ "1"        goto :setupTarget
    if "%TBC_BASECFG%"  EQU "cdg.de"   goto :iniTargetDone

:setupTarget
    SETLOCAL EnableExtensions
    SETLOCAL EnableDelayedExpansion
    call tbcon -UseEnv:cdg.de /app > nul
    if ERRORLEVEL 0                goto :iniTargetDone

:iniTargetFail
    echo fail
    echo.
    echo        Failed with errorcode %ERRORLEVEL%. Check toolbase client installation.
    echo.
	 popd
    exit /b 100

:iniTargetDone
    echo done
    endlocal 
    endlocal



    
rem ---------------------------------------------------------------------------------------------------------
rem  set-up RTA-OS Initialization
rem ---------------------------------------------------------------------------------------------------------
    echo.
    echo.|SET /p =  - checking required rta os version:   

    call tini rtaos.tools %OS_TOOL_VERSION% > NUL

    if ERRORLEVEL  1  GOTO :IniRtaOsFail
    GOTO :IniRtaOsDone


:IniRtaOsFail
    echo.
    echo        Check toolbase client installation. The desired RtaOs version
	 echo          %OS_TOOL_VERSION%
	 echo        is not installed on your local computer.
    echo.
	 popd
    exit /b 200	
	
:IniRtaOsDone

    echo %OS_TOOL_VERSION%  ..................... available and activated
    echo.

    
rem ---------------------------------------------------------------------------------------------------------
rem  set-up OS Target Initialization
rem ---------------------------------------------------------------------------------------------------------

    echo.|SET /p =  - checking required RTA-OS target port version: 

    call tini %OS_TARGET_PORT% %OS_TARGET_PORT_VERSION% > NUL

    if ERRORLEVEL  1  GOTO :IniRtaTargetPortFail
    GOTO :IniRtaTargetPortDone
	
:iniRtaTargetPortFail
    echo.
    echo        Check toolbase client installation. The desired RTA Target Port plugin version
	 echo		  %OS_TARGET_PORT%
 	 echo          %OS_TARGET_PORT_VERSION%
 	 echo        is not installed on your local computer.
    echo.
	 popd
    exit /b 300	

    
:iniRtaTargetPortDone
    echo %OS_TARGET_PORT_VERSION%  ..................... available and activated

    
	
	   
    
