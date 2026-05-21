 /*<BASDKey>
 **********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2015 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanTrcv$
* $Class_____:XPT$
* $Name______:cantrcv_copyright$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
 
/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: B_BSW_AR40.18.0.3                Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1                Tool Version
 * $Model______: 2.3.0.4                 ECU Parameter Definition Version
 *

 </VersionHead>*/


#include "CanTrcv_Prv.h"

#define CANTRCV_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "CanTrcv_MemMap.h"

CONST(uint8, CANTRCV_CFG) CanTrcv_TrcvType[]=
{
    CANTRCV_TRCVTYPE_CY327,
    CANTRCV_TRCVTYPE_DEFAULT
};


CONST(CanTrcv_FctP_tst, CANTRCV_CFG) CanTrcv_FctP_st[]=
{
    {    // Trcv:CanTrcv_CY327   Type: CY327
        &CanTrcv_Init_CY327,
        &CanTrcv_SetOpMode_CY327,
        &CanTrcv_GetOpMode_CY327,
        &CanTrcv_GetBusWuReason_CY327,
        &CanTrcv_SetWakeupMode_CY327,
        NULL_PTR
    },
    {    // Trcv:CanTrcv_TJA1042   Type: TJA1042
        &CanTrcv_Init_rba,
        &CanTrcv_SetOpMode_rba,
        &CanTrcv_GetOpMode_rba,
        &CanTrcv_GetBusWuReason_rba,
        &CanTrcv_SetWakeupMode_rba,
        NULL_PTR
    }
};


#define CANTRCV_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "CanTrcv_MemMap.h"

