/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:C$
* $Name______:DcmCore_DslDsd_CancelTransmit$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


#include "DcmCore_DslDsd_Inf.h"

#if(DCM_CFG_PROTOCOL_PREMPTION_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_CancelTransmit_u8 : Function to cancel the ongoing transmission of the response during
 *                      protocol preemption.
 *
 * \param           None
 *
 *
 * \retval          E_NOT_OK  Ongoing transmission is not canceled
 *                  E_OK      Ongoing transmission is canceled
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(Std_ReturnType,DCM_CODE) Dcm_CancelTransmit_u8(void)
{
    VAR(boolean,AUTOMATIC)  flgCancelTransmit_b;        /* Cancel transmit status */
#if(DCM_PAGEDBUFFER_ENABLED != DCM_CFG_OFF)
    VAR(boolean,AUTOMATIC)  flgPagedBufferTxOn_b;
#endif
    VAR(Dcm_DsldDslStatesType_ten,AUTOMATIC) dataDslState_en; /* Local variable to store DSL state */
    VAR(Dcm_DsldDsdStatesType_ten,AUTOMATIC) stDsdState_en;
    VAR(Std_ReturnType,AUTOMATIC) stCancelTx_u8; /* Status of cancel transmit function */

    stCancelTx_u8 = E_NOT_OK;             /* Set the state to E_NOT_OK */
    /*MR12 RULE VIOLATION: The is required for implementation*/
    flgCancelTransmit_b  = FALSE;                /* Reset the cancel transmit status */
    /* Multicore: Lock added here to ensure that the DSL, DSD states are updated together here.
     * The active request should not modify the state machine variables separately only during
     * this protocol pre-emption scenario
     */
    SchM_Enter_Dcm_Global_NoNest();

    dataDslState_en = Dcm_DsldGlobal_st.stDslState_en; /* Copy the DSL state to local variable */
    stDsdState_en        = Dcm_DsldGlobal_st.stDsdState_en;

#if(DCM_PAGEDBUFFER_ENABLED != DCM_CFG_OFF)
    flgPagedBufferTxOn_b = Dcm_DsldGlobal_st.flgPagedBufferTxOn_b;
#endif

    SchM_Exit_Dcm_Global_NoNest();

    /* If Normal Positive/Negative Response is under transmission, DSL state is DSL_WAIT_FOR_CONFIRMATION */
    /* If ROE/RDPI Type1 response is under transmission, DSL state is DSL_ROETYPE1_RECIEVED and DSD in DSD_SEND */
    if((dataDslState_en == DSL_WAIT_FOR_CONFIRMATION) ||
       ((dataDslState_en == DSL_ROETYPE1_RECIEVED) && (stDsdState_en == DSD_SEND)))
    {
        /* Set the status to Cancel the transmission */
        /*MR12 RULE VIOLATION: The is required for implementation*/
        flgCancelTransmit_b = TRUE;
    }

    #if(DCM_PAGEDBUFFER_ENABLED != DCM_CFG_OFF)
    /* If paged buffer is active then the following cases can occur */
    /* 1. First page is not sent yet as there is ongoing waitpend response */
    /* 2. Consecutive pages are being sent */
    /* 3. All pages are sent to PduR and waiting for Tx confirmation */
    /*MR12 RULE VIOLATION: The is required for implementation*/
    if(flgPagedBufferTxOn_b != FALSE)
    {
        /* Set the status to Cancel the transmission */
        /*MR12 RULE VIOLATION: The is required for implementation*/
        flgCancelTransmit_b = TRUE;

        /* Cancel the paged buffer processing for the active Service */
        DcmAppl_DcmCancelPagedBufferProcessing(Dcm_DsldGlobal_st.dataSid_u8);
    }
    #endif

    /* If Cancellation of transmission is needed */
    /*MR12 RULE VIOLATION: The is required for implementation*/
    if(flgCancelTransmit_b != FALSE)
    {
        /* Call the PduR API to cancel transmission */
        /* Return type is not considered as this is not of any scope for DCM */
        (void)PduR_DcmCancelTransmit(Dcm_DsldGlobal_st.dataOldtxPduId_u8);

        /* Set the status to E_OK */
        stCancelTx_u8 = E_OK;
    }

    return(stCancelTx_u8);
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.9.0.0; 0     20.11.2014 PJR4KOR
*   CSCRM00725114
* 
* AR40.8.0.0; 0     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
* 
* AR40.7.0.0; 2     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.1.0.0; 2     29.09.2011 GET1COB
*   Camel case for file names
* 
* AR40.1.0.0; 1     27.09.2011 OPI2KOR
*   Integration of AR40.1.0.0 changes from AR40.1.0.0_INT variant
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */

