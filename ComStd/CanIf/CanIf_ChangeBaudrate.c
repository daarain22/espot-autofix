/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanIf$
* $Class_____:C$
* $Name______:CanIf_ChangeBaudrate$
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


#if (CANIF_PUBLIC_CHANGE_BAUDRATE_SUPPORT == STD_ON)
/*Can.h included for Can_ChangeBaudrate()*/
/*Version check done in CanIf_SetController.c*/
#include "Can.h"
#endif
/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */
/**************************************************************************************************/
/* Function name    : CanIf_CheckBaudrate                                                   */
/* Syntax           : FUNC(void, CANIF_CODE) CanIf_ChangeBaudrate(
                                                                        VAR (uint8,AUTOMATIC) Controller,
                                VAR(uint32,AUTOMATIC) dBaudRate_u32 VAR(uint32,AUTOMATIC) dBaudRate_u32 
                                                                       )                          */
/* Description      : This service returns E_OK if the baud rate(dBaudRate_u32) is configured for the 
                      particular Controller, else returns E_NOT_OK.                               */
/* Parameter        : Controller ,  dBaudRate_u32                                                 */
/* Return value     : Std_ReturnType                                                              */
/**************************************************************************************************/
#if (CANIF_PUBLIC_CHANGE_BAUDRATE_SUPPORT == STD_ON)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(Std_ReturnType, CANIF_CODE) CanIf_ChangeBaudrate(
                                                VAR (uint8,AUTOMATIC) Controller,
                                                CONST(uint32,AUTOMATIC) dBaudRate_u32
                                                )
{

    /* Variable to store the CanStatus returned by Can_ChangeBaudrate() */
    VAR(Std_ReturnType,AUTOMATIC) CanStatus;

    VAR (uint8, AUTOMATIC) CanIf_Num_Controllers;

    #if(CANIF_VARIANT_INFO == 1)
    CanIf_Num_Controllers = CANIF_NUM_CONTROLLERS_0;
    #else
    CanIf_Num_Controllers = CanIf_ConfigSetPtr->NumControllers;
    #endif

    /* If Controller is invalid, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR_NOK((Controller >= CanIf_Num_Controllers),
                                (CANIF_CHANGEBAUDRATE_SID),
                                (CANIF_E_PARAM_CONTROLLERID)
                               )

        
    CanStatus = Can_ChangeBaudrate(Controller,dBaudRate_u32);

    return(CanStatus);

    
}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif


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
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00699825;CSCRM00850625;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     01.04.2015 BSH4KOR
*   CSCRM00823532;CSCRM00782054;CSCRM00774551;CSCRM00797886;CSCRM00835835
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00670223	[ComStd][CanIf][AR40]Update OAW scripts to generate correct 
*   configuration within BSWMD file for calibration ans measurement data in A2L
*   CSCRM00669664	[CUBAS][CanIf] CDG-SMT identification in BAMF
*   CSCRM00671602	[CanIf AR40]Updating J1939Tp_CanIf_Aspects.ext file
*   CSCRM00686084	[ComStd][CanIf]Ignore the CanFD bit in CanIf
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00581166	[CanIf AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582101	[CanIf AR40]Correction in CanIf header file structure.
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.8.0.0; 0     02.07.2013 KHS4KOR
*   CSCRM00525201	[CanTp][CanIf] ComStd should use symbolic name references for 
*   Diagnosis path
*   CSCRM00541941	[CanTp][CanIf AR40]Introduction of null checks for optional 
*   parametres in CanTp_CanIf_Aspects.ext
*   CSCRM00505883	[ComStd][CANIF] Introduction of PostBuildSelectable for 
*   Master/Slave use-case
*   CSCRM00533002	[CanIf] provide getRxHandleNumber(PduName) function in oAW
*   CSCRM00542753	[J1939Tp][CanIf] ComStd should use symbolic name references 
*   for Diagnosis path
*   CSCRM00537048	[CanIf_AR4.0]Bugfix for CanIf_Transmit()
*   CSCRM00515866	[ComStd-CAN-Ar40]CanIf, CanSm, CanNm shall support 
*   Postbuild-Selectable
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS modules
* 
* AR40.4.0.0; 1     26.06.2012 KNA1COB
*   CSCRM00414307	[CUBAS] History info in C- and H- header
*   CSCRM00417080	[ComStd]EcuC-ParamDef change of path
*   CSCRM00404517	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
*   CSCRM00404491	[CANIF4.0] P1 Removal/Modification of APIs
*   CSCRM00371410	[CANIF4.0] P1 TxConfirmation Polling Support
*   CSCRM00404496	[CANIF4.0] P2 CanIfControllerModeIndication
*   CSCRM00404509	[CANIF4.0] P3 Modifications in Error Management
*   CSCRM00403996	[CanStackAR40]Support Change Baudrate feature as per CanSM SWS
*    Ar40 Rev 3
*   CSCRM00423946	[CANIF] Introduce support for J1939tp
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   CSCRM00414307 : [CUBAS] History info in C- and H- header.
*   CSCRM00417080 : [ComStd]EcuC-ParamDef change of path.
*   
*   CSCRM00403996 : [CanIfAR40]Support Change Baudrate feature as per CanSM SWS 
*   Ar40 Rev 3
* 
* AR40.3.0.0; 1     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* $
*********************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
