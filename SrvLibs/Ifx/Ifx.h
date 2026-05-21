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
 * $Namespace_:\Comp\Ifx$
 * $Class_____:H$
 * $Name______:Ifx$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef IFX_H
#define IFX_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "Std_Types.h"
#include "Ifx_Types.h"
#include "Ifx_Cfg.h"

/* Patch to speed up the run of QAC tool */
#if (!defined(__QACDF__) || (defined(__QACDF__) && defined(__SRVLIBS__)))

#include "Ifx_DPSearch_Inl.h"
#if ((IFX_CFG_OPTIMIZATION == IFX_CFG_MPCCOMMON) || (IFX_CFG_OPTIMIZATION == IFX_CFG_MPCCUT2))
    #include "rba_IfxMPCCommon_DPSearch_Inl.h"
#endif

#if ((IFX_CFG_OPTIMIZATION == IFX_CFG_TCCOMMON) || (IFX_CFG_OPTIMIZATION == IFX_CFG_TC27XX))
    #include "rba_IfxTCCommon_Ipo_Inl.h"
#endif
#if ((IFX_CFG_OPTIMIZATION == IFX_CFG_TC27XX))
    #include "rba_IfxTC27xx_Ipo_Inl.h"
#endif
#if ((IFX_CFG_OPTIMIZATION == IFX_CFG_MPCCOMMON) || (IFX_CFG_OPTIMIZATION == IFX_CFG_MPCCUT2))
    #include "rba_IfxMPCCommon_Ipo_Inl.h"
#endif
#include "Ifx_Ipo_Inl.h"

#endif


/*
 **********************************************************************************************************************
 * Module Version Information
 **********************************************************************************************************************
 */
#define IFX_MODULE_ID                   213
#define IFX_VENDOR_ID                   6
#define IFX_SW_MAJOR_VERSION            10
#define IFX_SW_MINOR_VERSION            0
#define IFX_SW_PATCH_VERSION            0
#define IFX_AR_RELEASE_MAJOR_VERSION    4
#define IFX_AR_RELEASE_MINOR_VERSION    0
#define IFX_AR_RELEASE_REVISION_VERSION 3


/*
 **********************************************************************************************************************
 * GetVersionInfo
 **********************************************************************************************************************
 */
#if (IFX_VERSIONINFOAPI == STD_ON)
    #define IFX_START_SEC_CODE
    #include "Ifx_MemMap.h"
    extern void Ifx_GetVersionInfo(Std_VersionInfoType* versionInfo);
    #define IFX_STOP_SEC_CODE
    #include "Ifx_MemMap.h"
#endif


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 1     29.04.2015 NDI1COB
 *   updated for standalone JDP asm implementation
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.9.0.0; 0     28.01.2015 MRE1COB
 *   Tricore Optimization
 *   Software version Change
 * 
 * AR40.8.1.0; 0     28.08.2014 MRE1COB
 *   GetversionInfo Updated
 * 
 * AR40.8.0.0; 0     23.07.2014 MRE1COB
 *   SW Version Updated
 * 
 * AR40.7.1.0; 0     14.05.2014 MRE1COB
 *   FirstVersion for AR40.7.1.0
 * 
 * AR40.7.0.0; 0     15.01.2014 MRE1COB
 *   Review Comments Incorporated
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Ifx$
 **********************************************************************************************************************
</BASDKey>*/

/* IFX_H */
#endif
