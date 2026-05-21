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
* $Namespace_:\Comp\CanIf$
* $Class_____:C$
* $Name______:CanIf_SetBaudrate$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanIf_Priv.h"

/* FC_FileVariationPoint_START */
#if (CANIF_PUBLIC_SET_BAUDRATE_SUPPORT == STD_ON)
/*Version check done in CanIf_SetController.c*/
#include "Can.h"
#endif
/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */
/**************************************************************************************************/
/* Function name    : CanIf_SetBaudrate                                                     */
/* Syntax           : FUNC(void, CANIF_CODE) CanIf_SetBaudrate(
                                                       VAR (uint8,AUTOMATIC) Controller,
                                                       CONST(uint16,AUTOMATIC) BaudRateConfigID
                                                    )                                        */
/* Description      : This service returns E_OK if the baudrate is changed successfully for
                      all Can controllers else returns E_NOT_OK                                */
/* Parameter        : Controller ,  BaudRateConfigID                                           */
/* Return value     : Std_ReturnType                                                           */
/**************************************************************************************************/
#if (CANIF_PUBLIC_SET_BAUDRATE_SUPPORT == STD_ON)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(Std_ReturnType, CANIF_CODE) CanIf_SetBaudrate(
                                         VAR(uint8,AUTOMATIC) Controller,
                                         CONST(uint16,AUTOMATIC) BaudRateConfigID
                                         )
{

    /* Variable to store the CanStatus returned by Can_SetBaudrate() */
    VAR(Std_ReturnType,AUTOMATIC) CanStatus;

    VAR (uint8, AUTOMATIC) CanIf_Num_Controllers;

    #if(CANIF_VARIANT_INFO == 1)
    CanIf_Num_Controllers = CANIF_NUM_CONTROLLERS_0;
    #else
    CanIf_Num_Controllers = CanIf_ConfigSetPtr->NumControllers;
    #endif

    /* If Controller is invalid, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR_NOK((Controller >= CanIf_Num_Controllers),
                                (CANIF_SETBAUDRATE_SID),
                                (CANIF_E_PARAM_CONTROLLERID)
                               )


    CanStatus = Can_SetBaudrate(Controller,BaudRateConfigID);

    return(CanStatus);


}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif
/* FC_FileVariationPoint_END */

 /* FC_VariationPoint_START */
/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00784039;CSCRM00892934;CSCRM00893937;CSCRM00894635;CSCRM00934603;CSCRM0
*   0832240;CSCRM00882025;CSCRM00882331;CSCRM00902183;CSCRM00910861;CSCRM0093820
*   1;CSCRM00947770
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00893279;CSCRM00835761;CSCRM00878627;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     03.06.2015 BSH4KOR
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
