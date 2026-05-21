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
* $Namespace_:\Comp\PduR$
* $Class_____:C$
* $Name______:PduR_Multicast_LoTpTxToUp$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* Support functions for mapping TpTx callbacks to the upper layer  */

#include "IPduR.h"
#include "PduR_Mc.h"

/* Only enabled if Multicast to Tp support is enabled */
/* This macro has to be generated in PduR_Cfg.h if TP Multicast is required */
#if defined(PDUR_MULTICAST_TO_TP_SUPPORT) && (PDUR_MULTICAST_TO_TP_SUPPORT != 0)
/* ------------------------------------------------------------------------ */

/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_MF_McTpTx_ProvideTxBuffer
 *                  Provide the support functions for mapping TpTx callbacks to the upper layer
 *
 *
 *
 * \param           PduIdType mcId        :multicast ID that has to be transmitted.
 *                  PduR_TpTxPduInfoPtrPtr ptr:Pointer to pointer to PduInfoStructure containing SDU data pointer and
 *                                             SDU length of a transmit buffer.
 *                  uint16 len                :length of the requested transmit buffer.
 *
 * \retval          BUFREQ_OK       - Buffer request accomplished successful
 *                  BUFREQ_E_BUSY   - Currently no buffer of the requested size is available
 *                  BUFREQ_E_NOT_OK - Buffer request not successful, no buffer provided.
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_MF_McTpTx_CopyTxData( VAR(PduIdType, AUTOMATIC) mcId,
                                                                     PduR_TpTxPduInfoPtr ptr,
                                                                     P2VAR(RetryInfoType, TYPEDEF, PDUR_APPL_DATA) retry,
                                                                     P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) availableDataPtr )
{
    VAR(BufReq_ReturnType, AUTOMATIC) r;


    P2CONST( PduR_MT_LoTpTxToUp, AUTOMATIC, PDUR_CONST ) mcTable = PDUR_LOTP_TX_MC_BASE + mcId;
    P2VAR( PduR_MS_LoTpTxToUp, AUTOMATIC, PDUR_VAR_NOINIT) state = PDUR_LOTP_TX_STATE_BASE + mcId;

    SchM_Enter_PduR_LockMcTpTxCopyTxData();

    if (state->pduPtr == 0)
    {
        /* If I-PDU is invoked or a previous request failed,forward the request to the upper layer */

        state->allocError = PduR_upTpCopyTxDataTable[mcTable->toUp.upProvideTxBufID].PduR_upTpCopyTxDataFunc(mcTable->toUp.upId, state->pduPtr, retry, availableDataPtr);
        if (state->allocError != BUFREQ_OK)
        {
            /* Request failed: ensure retry */
            state->pduPtr = 0;
        }
    }
    if(ptr != 0)
    {
    }

/*    *ptr = state->pduPtr; */
    ptr = state->pduPtr;
    r = state->allocError;
    /* exit critical area */
    SchM_Exit_PduR_LockMcTpTxCopyTxData();

    return r;

}
/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"


/**
 **************************************************************************************************
 * PduR_MF_McTpTx_TxConfirmation
 *                  Provide the support functions for mapping TpTx callbacks to the upper layer
 *
 *   with Result  =  NTFRSLT_OK after the complete TP data have successfully been transmitted,
 *   with Result != NTFRSLT_OK if an error (e.g. timeout) has occurred during the TP transmission.
 *                  This enables unlocking of the transmit buffer.
 *
 *
 * \param           PduR_LayerType layerId:Not used
 *                  PduIdType mcId        :multicast ID that has been transmitted.
 *                  NotifResultType result:Result of the TP reception.
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( void, PDUR_CODE ) PduR_MF_McTpTx_TxConfirmation( VAR(PduR_LayerType, AUTOMATIC) layerId,
                                                       VAR(PduIdType, AUTOMATIC) mcId,
                                                       VAR(NotifResultType, AUTOMATIC) result)
{

    P2CONST( PduR_MT_LoTpTxToUp, AUTOMATIC, PDUR_CONST ) mcTable = PDUR_LOTP_TX_MC_BASE + mcId;
    P2VAR(   PduR_MS_LoTpTxToUp, AUTOMATIC, PDUR_VAR_NOINIT) state = PDUR_LOTP_TX_STATE_BASE + mcId;

    (void)layerId; /* To remove warning */
     /*enter critical area */
    SchM_Enter_PduR_LockMcTpTxConf();

    /* Latch the first transmission error reported by a lower layer */
    if (state->txFailure == NTFRSLT_OK)
    {
        state->txFailure = result;
    }


    /* Wait until all (expected) layers have finished with the buffer */
    /* increment the counter for destination PDUs */
    state->txConf += 1;
    if (state->txConf == mcTable->destLowerLayers)
    {
        /* Notify the upper layer */
        PduR_upTpTxConfirmationTable[mcTable->toUp.upTxConfirmationID].PduR_upTpTxConfirmationFunc (mcTable->toUp.upId, state->txFailure);        /* PDUR_CUBAS 208 */

        /* Reset all state for this IPDU */
        PduR_iInit_multicast(state);
    }

    /* exit critical area */
    SchM_Exit_PduR_LockMcTpTxConf();
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   CSCRM00514069;CSCRM00514077;CSCRM00782242;CSCRM00881941;CSCRM00882016;CSCRM0
*   0893798;CSCRM00895649;CSCRM00902183;CSCRM00911023;CSCRM00938201;CSCRM0095130
*   3;CSCRM00881998;CSCRM00893937;CSCRM00909385;CSCRM00910120;CSCRM00930309;CSCR
*   M00934389
* 
* AR40.17.2.0; 0     16.06.2015 BSH4KOR
*   CSCRM00874884;CSCRM00880573;CSCRM00830296;CSCRM00850495;CSCRM00878616
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403;CSCRM00830296;CSCRM00856937
* 
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM00788969
* 
* AR40.14.0.0; 0     02.07.2014 KHS4KOR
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
*   CSCRM00671005	[PduR Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
*   CSCRM00677277	[ComStd PDUR40] PduR component shall be updated due to the 
*   change of the SoAd API name according to AUTOSAR 4.1.1
*   CSCRM00679947	[ComStd][PduR] Code generation should not generate unnecessary
*    defines
* 
* AR40.10.0.0; 1     25.11.2013 KHS4KOR
*   CSCRM00599668	[PduR AR40]  Correct file names in include statements.
*   CSCRM00591882	[PduR] Correct Id's in PduR has to be generated for SoAd
*   CSCRM00588833	[CUBAS] Change of AR-Package path in references within ARXML 
*   files
*   CSCRM00598180	[PduR 4.0] Multi-Core Support
* 
* AR40.10.0.0; 0     29.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00586606	[PduR]Provide function-reference of BSW-diagnostics to support
*    DSM MULTICORE concept (call-context)
*   CSCRM00582070	[PduR AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
*   CSCRM00582026	[PduR] oAW TypeSystem BugFix
*   CSCRM00582246	[PduR] Make shortnames in PduRRoutingPath unique
* 
* AR40.9.0.0; 0     28.08.2013 KHS4KOR
*   CSCRM00555602	[ComStd][PduRouter] Provide DLT interface: PduR_DltTransmit
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00489806 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00503652 [PduR] I-PDU Gateway for CDD layers
*   CSCRM00437581 [PDUR4.0] P11 Mischellaneous_Code_Changes_02
* 
* AR40.6.0.0; 0     21.12.2012 KNA1COB
*   CSCRM00469902 : [PDUR] Code Coverage and RTMG improvement for PDUR.
* 
* $
*********************************************************************************************************
</BASDKey>*/
