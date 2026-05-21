/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Misc\rba_BswLibAdapt$
* $Class_____:H$
* $Name______:reset$
* $Variant___:AR40.3.1.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


/**
 ***************************************************************************************************
 * \moduledescription
 *              global header file for reset functions
 *
 * \scope           API
 ***************************************************************************************************
 */
#ifndef _RESET_H
#define _RESET_H

/* function call redefines */
#define Reset_SWResetRequest            rba_Reset_Request
#define Reset_SoftReset                 rba_Reset_SoftReset
#define Reset_SWResetInit               rba_Reset_Init
#define Reset_SWResetMonitor_Proc       rba_Reset_Monitor_Proc
#define Reset_SWResetMonitor_Ini        rba_Reset_Monitor_Ini
#define Reset_SWResetMonitor_Shutdown   rba_Reset_Monitor_Shutdown
#define Reset_ProtRAMTest               rba_Reset_ProtRAMTest
#define Reset_ProtRAMCheckIO            rba_Reset_ProtRAMCheckIO
#define Reset_SetWdogMarker             rba_Reset_SetWdogMarker

/* define redefines */
#define SWRESET_POWERON_E               RBA_RESET_POWERON_E

/* includes */
#include "rba_Reset.h"
#include "rba_Reset_Prv.h"
#include "syc_reset.h"

typedef unsigned long long   uint64_reset_adapt;

/* SoftwareReset environment structure */
struct Reset_Environment
{
    uint32 adLoc;
    uint32 xUserValue;
    uint16 xId;
    uint8  xGrp;
    uint8  ctRst;
};

/* SoftwareReset environment structure */
typedef struct
{
    uint64_reset_adapt tiStampCurr_u64;                     /* timestamp of current SoftwareReset */
    uint64_reset_adapt tiStampLast_u64;                        /* timestamp of last SoftwareReset */
    uint32 dUserDefined_u32;                                                /* user specific data */
    uint32 regLoc_u32;                                  /* location where SoftwareReset is issued */
    uint16 dResetType_u16;                                             /* SoftwareReset Type (ID) */
    uint16 dResetTypeCompl_u16;            /* SoftwareReset complement of SoftwareReset Type (ID) */
    uint8  dSysState_u8[3];                                               /* current system state */
    uint8  dResetGrp_u8;                                           /* Reset-Gruppe (HW,WDT,SB,... */
    uint8  ctReset_u8;                                                   /* SoftwareReset counter */
    uint8  dLoopCond_u8;                                                /* loopconditions reached */
    uint16 dComplConfigPtr_u16;           /* complement of lower 16 bit of swreset config pointer */
}SBReset_EnvSWReset_t;

RBA_MEMLAY_USE_FIRSTAVAILABLE(extern struct Reset_Environment, Reset_Env);   /* includes special environments of the actual reset */
RBA_MEMLAY_USE_FIRSTAVAILABLE(extern SBReset_EnvSWReset_t, *Reset_dActEnvSWReset_ps);
RBA_MEMLAY_USE_FIRSTAVAILABLE(extern SBReset_EnvSWReset_t, Reset_dActEnvSWReset_s);

extern void rba_Reset_Adapter(void);
extern boolean Reset_EcuWasOff(void);


#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.3.1.0; 0     14.10.2014 WIP2FE
*   CSCRM00704131: [BswLib] remove Reset_DSMHandling_Proc_Ini() from BswLib
* 
* AR40.1.0.0; 0     25.06.2013 JWI2SI
*   changes after review
* 
* 0.4.0; 1     11.12.2012 WIP2FE
*   add syc_reset.h for DGS legacy syc reset ids.
* 
* 0.4.0; 0     25.10.2012 WIP2FE
*   Git BASD transfer 10_2012
* 
* 0.2.0; 0     01.03.2012 MZT2FE
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/
