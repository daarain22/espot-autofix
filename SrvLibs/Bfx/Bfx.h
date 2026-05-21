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
 * $Namespace_:\Comp\Bfx$
 * $Class_____:H$
 * $Name______:Bfx$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef BFX_H
#define BFX_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "Std_Types.h"
#include "Bfx_Types.h"
#include "Bfx_Cfg.h"

/* Patch to speed up the run of QAC tool */
#if (!defined(__QACDF__) || (defined(__QACDF__) && defined(__SRVLIBS__)))

#include "Bfx_Bit_Inl.h"
#if ((BFX_CFG_OPTIMIZATION == BFX_CFG_TCCOMMON) || (BFX_CFG_OPTIMIZATION == BFX_CFG_TC27XX))
    #include "rba_BfxTCCommon_Bit_Inl.h"
#endif
#if ((BFX_CFG_OPTIMIZATION == BFX_CFG_MPCCOMMON) || (BFX_CFG_OPTIMIZATION == BFX_CFG_MPCCUT2))
    #include "rba_BfxMPCCommon_Bit_Inl.h"
#endif

#endif


/*
 **********************************************************************************************************************
 * Module Version Information
 **********************************************************************************************************************
 */
#define BFX_MODULE_ID                   205
#define BFX_VENDOR_ID                   6
#define BFX_SW_MAJOR_VERSION            10
#define BFX_SW_MINOR_VERSION            0
#define BFX_SW_PATCH_VERSION            0
#define BFX_AR_RELEASE_MAJOR_VERSION    4
#define BFX_AR_RELEASE_MINOR_VERSION    0
#define BFX_AR_RELEASE_REVISION_VERSION 3


/*
 **********************************************************************************************************************
 * GetVersionInfo
 **********************************************************************************************************************
 */
#if (BFX_VERSIONINFOAPI == STD_ON)
    #define BFX_START_SEC_CODE
    #include "Bfx_MemMap.h"
    extern void Bfx_GetVersionInfo(Std_VersionInfoType* versionInfo);
    #define BFX_STOP_SEC_CODE
    #include "Bfx_MemMap.h"
#endif


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   SW VERSION updated
 * 
 * AR40.9.1.0; 1     29.04.2015 NDI1COB
 *   SW_MINOR_VERSION updated
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.9.0.0; 0     29.01.2015 MRE1COB
 *   SwVersion Updated
 * 
 * AR40.8.0.0; 0     23.07.2014 MRE1COB
 *   SW Version Updated
 * 
 * AR40.7.0.0; 0     15.01.2014 MRE1COB
 *   Cut2 Controller update
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Bit Handling Library
 * 
 * AR40.4.0.0; 1     04.07.2012 VKA2FE
 *   Bit Handling Library
 * 
 * AR40.4.0.0; 0     29.06.2012 VKA2FE
 *   Bit Handling Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Bit Handling Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Bfx$
 **********************************************************************************************************************
</BASDKey>*/

/* BFX_H */
#endif
