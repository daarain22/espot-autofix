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
* $Name______:CanIf_SetDynamicTxId$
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

/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */


/****************************************************************************************************************/
/* Function name    : CanIf_SetDynamicTxId                                                                      */
/* Syntax           : FUNC(void, CANIF_CODE) CanIf_setDynamicTxId(
                                                                    VAR(PduIdType,AUTOMATIC) CanTxPduId,
                                                                    VAR(Can_IdType,AUTOMATIC) CanId
                                                                  )                                             */
/* Description      : This service reconfigures the corresponding CAN identifier of the requested CAN L-PDU.    */
/* Parameter        : CanTxPduId, CanId                                                                         */
/* Return value     : None                                                                                      */
/****************************************************************************************************************/

/* FC_DeviationPoint_START */
#if ((CANIF_SETDYNAMICTXID_API != STD_OFF) && (CANIF_DYNAMIC_ID != STD_OFF))
/* FC_DeviationPoint_END */

/* FC_CODE_START */
 //#if ((CANIF_SETDYNAMICTXID_API != STD_OFF) )
/* FC_CODE_END */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(void, CANIF_CODE) CanIf_SetDynamicTxId(
                                             VAR(PduIdType,AUTOMATIC) CanTxPduId,
                                             VAR(Can_IdType,AUTOMATIC) CanId
                                           )
{
     /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC, CANIF_CFG_CONST) TxPduConfig_Temp;

    VAR (uint16_least, AUTOMATIC) CanIf_TotalTxPduId;

    P2VAR(uint32,AUTOMATIC,AUTOMATIC) DynIdPtr_Temp;


    #if(CANIF_VARIANT_INFO == 1)
    CanIf_TotalTxPduId = CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0;
    TxPduConfig_Temp = CanIf_TxPduConfig_0;
    DynIdPtr_Temp = CanIf_Dynamic_CanTxPdu_CanId_0;
    #else
    CanIf_TotalTxPduId = CanIf_ConfigSetPtr->NumCanTxPduId + CanIf_ConfigSetPtr->NumDynamicCanTxPduId;
    TxPduConfig_Temp = CanIf_ConfigSetPtr->TxPduConfig;
    DynIdPtr_Temp = CanIf_ConfigSetPtr->DynTxIdPtr;

    /* First check if the parametre passed ie the Tx-PduId is a valid one or not. This check is required to avoid "Fencepost error"
     * in CanIf_TxPduId_CustId_LUT[][]*/
    if(CanTxPduId < CANIF_NUM_CUSTID_ENTRIES)
    {
        /* If valid, get the Cust Id and put it in 'CanTxPduId'.
         * Cust Id is required since the CanIf_TxPduConfig[] is arranged as per CustId*/
        CanTxPduId = CanIf_TxPduId_CustId_LUT[CanTxPduId][CanIf_ActiveCfgSet];

        /*Return if the CustId  == CANIF_TOTAL_TXPDUS, since it means the Tx-Pdu is
         * not present in the active configset*/
        if(CanTxPduId == CANIF_TOTAL_TXPDUS)
        {
            return;
        }
    }
    else
    {
        /*Else return*/
        return;
    }
    #endif


    /* If CAN Interface is uninitialized, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR((FALSE == CanIf_Init_Flag), CANIF_SET_DYNAMIC_TXID_SID,CANIF_E_UNINIT)

    /* If CanTxPduId is invalid, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR((CanTxPduId >= CanIf_TotalTxPduId), CANIF_SET_DYNAMIC_TXID_SID,CANIF_E_INVALID_TXPDUID)

    /* Initialize pointer to Tx L-PDU structure
     * Get the pointer from base address*/
    #if(CANIF_VARIANT_INFO == 1)
    TxPduConfig_Temp = CanIf_TxPduConfig_0 + CanTxPduId;
    #else
    TxPduConfig_Temp = (CanIf_ConfigSetPtr->TxPduConfig) + CanTxPduId;
    #endif


    /* If CanTxPduId is invalid, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR((CANIF_STATIC == TxPduConfig_Temp->CanTxPduIdType),
                                                         CANIF_SET_DYNAMIC_TXID_SID,CANIF_E_INVALID_TXPDUID)

    /* If CanId is invalid, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR(((CANIF_STD == TxPduConfig_Temp->CanIdType) && (CanId > CANIF_CAN_STD_VAL)),
                                CANIF_SET_DYNAMIC_TXID_SID, CANIF_E_PARAM_CANID)

    #if(CANIF_EXTENDED_ID != STD_OFF)
    CANIF_DET_REPORT_ERROR(((CANIF_XTD == TxPduConfig_Temp->CanIdType) && (CanId > CANIF_CAN_XTD_VAL)),
                                CANIF_SET_DYNAMIC_TXID_SID, CANIF_E_PARAM_CANID)
    #endif


    /* Check if the CanTxPduId is configured as Dynamic */
    if((TxPduConfig_Temp->CanTxPduIdType != CANIF_STATIC) && (DynIdPtr_Temp != NULL_PTR))
    {
        /* Enter Critical Section */
        SchM_Enter_CanIf_DynIdNoNest();

        /* Update the new CanId in the global array */
        *(DynIdPtr_Temp + (TxPduConfig_Temp->CanTxPduIdType)) = CanId;

        /* Leave Critical Section */
        SchM_Exit_CanIf_DynIdNoNest();
    }

/* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
} /* End of CanIf_SetDynamicTxId() */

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
* AR40.10.0.0; 1     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00611680	[CanIf][AR40]Change MemMap tags from __SPRAM to __DEFAULT
*   CSCRM00601711	[CanIf] Multi-Core Support
*   CSCRM00588419	[CanIf4.0] Defect correction [Can] pending Rx indication will 
*   be processed by next Can Rx interrupt
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest 
*   understanding
*   CSCRM00610596	[CanIf AR40]Add J1939Tp in the IF case of 
*   CanIf_CfgC_TxPduCfg.xpt
*   CSCRM00599582	[CanIf]Update and extend content of _fs.XML documentation of 
*   ComStd components
*   CSCRM00605299	[CanIf AR40]To fix code generation issues in CanIf
*   CSCRM00608086	[ComStd]CanIf: Service for CanIfTxPduTargetPduId -> 
*   CanIfTxPduId conversion - Improvement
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
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00492400 [CanIf AR40]Update OAW scripts due to discontinuation of CUBEC
*    compatiblity support.
*   CSCRM00409784 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
* 
* AR40.6.0.0; 1     01.01.2013 MOR5COB
*   MISRA changes
* 
* $
*********************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
