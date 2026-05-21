/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Ifl$
 * $Class_____:H$
 * $Name______:Ifl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef IFL_H
#define IFL_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "Std_Types.h"
#include "Ifl_Types.h"
#include "Ifl_Cfg.h"

#if((defined(IFL_CFG_MEMCOPY)) && (IFL_CFG_MEMCOPY == IFL_CFG_MEMCOPY_RBABSWSRV))	

/* To use 64 - bit memcopy function from rba_bswsrv.h  */
#include "rba_BswSrv.h"

#endif

/* Patch to speed up the run of QAC tool */
#if (!defined(__QACDF__) || (defined(__QACDF__) && defined(__SRVLIBS__)))

#include "Ifl_Ipo_Inl.h"

#endif


/*
 **********************************************************************************************************************
 * Module Version Information
 **********************************************************************************************************************
 */
#define IFL_MODULE_ID                   209
#define IFL_VENDOR_ID                   6
#define IFL_SW_MAJOR_VERSION            10
#define IFL_SW_MINOR_VERSION            0
#define IFL_SW_PATCH_VERSION            0
#define IFL_AR_RELEASE_MAJOR_VERSION    4
#define IFL_AR_RELEASE_MINOR_VERSION    0
#define IFL_AR_RELEASE_REVISION_VERSION 3


/*
 **********************************************************************************************************************
 * GetVersionInfo
 **********************************************************************************************************************
 */
#if (IFL_VERSIONINFOAPI == STD_ON)
    #define IFL_START_SEC_CODE
    #include "Ifl_MemMap.h"
    extern void Ifl_GetVersionInfo(Std_VersionInfoType* versionInfo);
    #define IFL_STOP_SEC_CODE
    #include "Ifl_MemMap.h"
#endif


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   updated the fix for Err4773 and inclusion of rba_bswsrv
 * 
 * AR40.9.1.0; 1     29.04.2015 NDI1COB
 *   SW_MINOR_VERSION updated
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker added
 * 
 * AR40.9.0.0; 0     28.01.2015 MRE1COB
 *   Version Updated
 * 
 * AR40.8.0.0; 0     23.07.2014 MRE1COB
 *   SW version Updated
 * 
 * AR40.7.0.0; 0     15.01.2014 MRE1COB
 *   Review Comments Incorporated
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Floating Point Interpolation Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Floating Point Interpolation Routines Library
 * 
 * AR40.2.0.0; 0     09.08.2011 VKA2FE
 *   Floating Point Interpolation Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Floating Point Interpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Ifl$
 **********************************************************************************************************************
</BASDKey>*/

/* IFL_H */
#endif
