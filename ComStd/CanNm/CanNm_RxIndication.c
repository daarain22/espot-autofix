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
* $Namespace_:\Comp\CanNm$
* $Class_____:C$
* $Name______:CanNm_RxIndication$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanNm_Inl.h"



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
LOCAL_INLINE void CanNm_ProcessRxPdu(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps,
        P2CONST(PduInfoType, AUTOMATIC, CANNM_APPL_DATA) PduInfoPtr
);

/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : CanNm_RxIndication

 Description      : This is the AUTOSAR interface to get the indication of a received NM message by CAN
                    This function is called by the CanIf after a CAN NM I-PDU has been received.
 Parameter        : PduInfoPtr - Pointer to received data and length
                  : RxPduId - ID of the received I-PDU
 Return value     : None
 ***************************************************************************************************
 */

#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(void, CANNM_CODE) CanNm_RxIndication(
        VAR(PduIdType, AUTOMATIC) RxPduId,
        P2CONST(PduInfoType, AUTOMATIC, CANNM_APPL_DATA) PduInfoPtr
)
{

    /* Pointer to Configuration Data */
    P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs;

    /* Pointer to RAM data */
    P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps;

    /**** End Of Declarations ****/

    /********************************* Start: DET *************************************/

    /* Report DET if RxPduId is Invalid */
    CANNM_DET_REPORT_ERROR((RxPduId >= CANNM_NUMBER_OF_CHANNELS),
            (uint8)RxPduId, CANNM_SID_RXINDICATION, CANNM_E_INVALID_PDUID)

    /* Report DET if received Pointer is a Null Pointer*/
    CANNM_DET_REPORT_ERROR(((PduInfoPtr == NULL_PTR) || (PduInfoPtr->SduDataPtr == NULL_PTR)),
            (uint8)RxPduId, CANNM_SID_RXINDICATION, CANNM_E_NULL_POINTER)

    /* Report DET if CANNM is Uninitialized */
    CANNM_DET_REPORT_ERROR((CanNm_RamData_s[RxPduId].State_u8 == NM_STATE_UNINIT),
            (uint8)RxPduId, CANNM_SID_RXINDICATION, CANNM_E_NO_INIT)

    /*********************************  End: DET  *************************************/
    /* Initialize pointer to RAM structure */
    RamPtr_ps = &CanNm_RamData_s[RxPduId];

    /* Initialize pointer to Config structure */
    ConfigPtr_pcs = &CanNm_ConfigData_cs[RxPduId];

    /* If PN is enabled, perform corresponding pre-processing of the received IPdu */
#if (CANNM_PN_ENABLED != STD_OFF)
    {
        boolean ProcessPdu_b;
        /* local array to received data */
        uint8 data_u8[CANNM_PN_INFOLENGTH];
        P2CONST(uint8, AUTOMATIC, CANNM_APPL_CONST)  PnFilterMask_pcu8;
        uint8 PNIBitStatus_u8;
        uint8_least index;

        /* Read the PNI status bit from the CBV */
        PNIBitStatus_u8 = PduInfoPtr->SduDataPtr[ConfigPtr_pcs->ControlBitVectorPos_u8] & CANNM_CBV_PNI_STATUS;

        /* Local copy for the PN Filter Mask array */
        PnFilterMask_pcu8 = CanNm_GlobalConfigData_pcs->PnFilterMask_pcu8;
        for (index = 0; index < CANNM_PN_INFOLENGTH; index++)
        {
            data_u8[index] = PduInfoPtr->SduDataPtr[CANNM_PN_INFO_OFFSET +index] & PnFilterMask_pcu8[index];
        }

        ProcessPdu_b = TRUE;

        /*Rx PDU filtering is required only if Pn is activated for the channel
        If AllNmMessagesKeepAwake_b is set, then PDU has to be processed anyways */
        if((!CANNM_GetAllNmMessagesKeepAwake(ConfigPtr_pcs)) && (CANNM_GetPnMsgFilteringStatus(RamPtr_ps)))
        {
            if(PNIBitStatus_u8)
            {
                /* Since PNI bit is set, perform RX PDU filtering */
                for (index = 0; index < CANNM_PN_INFOLENGTH; index++)
                {
                    /* Check if any PN , which is relevant for ECU, is requested */
                    if (data_u8[index] != 0)
                    {
                        /* If any relevant PN is requested, stop searching for more. */
                        /* Since default value of ProcessPdu_b is TRUE, Pdu will be processed */
                        break;
                    }
                }
                /* No relevant PN is requested, ignore the message */
                if (CANNM_PN_INFOLENGTH == index)
                {
                    ProcessPdu_b = FALSE;
                }
            }
            else
            {
                /* Ignore the PDU, as PNI bit is not set */
                ProcessPdu_b = FALSE;

            }
        }
#if (CANNM_EIRACALC_ENABLED != STD_OFF)
        {
            /* EIRA should not be calculated when
             * 1. The corresponding channel has configured CanNmPNEnabled to FALSE
             * 2. The received message has no PNI bit set in the CBV  */
            if (CANNM_GetPnEnabledStatus(ConfigPtr_pcs) && (PNIBitStatus_u8))
            {
                /* Loop over all the PN-Info bytes to check for PN's which are relevant to this ECU and which are requested */
                for (index = 0;index < CANNM_PN_INFOLENGTH;index++)
                {
                    /* Check if any PN , which is relevant for ECU, is requested */
                    if (data_u8[index] != 0)
                    {
                        CanNM_EIRACurrentStatus_au8[index] = CanNM_EIRACurrentStatus_au8[index] | data_u8[index];
                    }
                }
            }
        }
#endif
#if (CANNM_ERACALC_ENABLED != STD_OFF)
        {
            /* ERA should not be calculated when
             * 1. The corresponding channel has configured CanNmPNEnabled to TRUE
             * 2. The received message has no PNI bit set in the CBV
             * 3. The corresponding channel has configured ERA status to TRUE */
            if (CANNM_GetPnEnabledStatus(ConfigPtr_pcs) && (PNIBitStatus_u8)&& CANNM_GetEraEnabledStatus(ConfigPtr_pcs))
            {
                uint8 start_index_status;

                start_index_status = CANNM_GetStartIndex_ERAStatus(ConfigPtr_pcs->ChannelOffset_u8);
                /* Loop over all the PN-Info bytes to check for PN's which are relevant to this ECU and which are requested */
                for (index = 0;index < CANNM_PN_INFOLENGTH;index++)
                {
                    /* Check if any PN , which is relevant for ECU, is requested */
                    if (data_u8[index] != 0)
                    {
                        CanNM_ERACurrentStatus_au8[start_index_status + index] = CanNM_ERACurrentStatus_au8[start_index_status + index] | data_u8[index];

                    }
                }
            }
        }
#endif


        if (ProcessPdu_b)
        {
            CanNm_ProcessRxPdu(ConfigPtr_pcs,RamPtr_ps,PduInfoPtr);
        }
    }
#else
    /* PN not enabled, process the receied Pdu */
    CanNm_ProcessRxPdu(ConfigPtr_pcs,RamPtr_ps,PduInfoPtr);
#endif /* #ifdef CANNM_PN_ENABLED */



    return;
}
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"


/***************************************************************************************************
 Function name    : CanNm_ProcessRxPdu
 Description      : This inline function processes the received Pdu.
 Parameter        : ConfigPtr_pcs - pointer to the Configuration structure
                  : RamPtr_ps - pointer to the RAM structure
                  : PduInfoPtr - pointer to the received data buffer
 Return value     : None
 ***************************************************************************************************/
LOCAL_INLINE void CanNm_ProcessRxPdu(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps,
        P2CONST(PduInfoType, AUTOMATIC, CANNM_APPL_DATA) PduInfoPtr
)
{
    /* Pointer to the received Nm message */
    P2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA) SduPtr;

    /* Copy the Node Id */
    if (ConfigPtr_pcs->NodeIdPos_u8 != CANNM_PDU_OFF)
    {
        /*Copy received node id to RxNodeId ram variable*/
        RamPtr_ps->RxNodeId_u8 = PduInfoPtr->SduDataPtr[ConfigPtr_pcs->NodeIdPos_u8];

    }

    /* Copy the Control bit vector */
    if (ConfigPtr_pcs->ControlBitVectorPos_u8 != CANNM_PDU_OFF)
    {
        /*Copy received control bit vector to RxCtrlBitVector_u8 ram variable*/
        RamPtr_ps->RxCtrlBitVector_u8 = PduInfoPtr->SduDataPtr[ConfigPtr_pcs->ControlBitVectorPos_u8];

    }

    /* Calculate the pointer to received Nm message */
    SduPtr = &(PduInfoPtr->SduDataPtr[0]);

    /* Enter Critical Section */
    /* This line might throw MISRA warning if critical section RXINDICATION is not defined */
    /* suspend interrupts to provide Data consistency */
    SchM_Enter_CanNm_RxIndicationNoNest();

    /* This is an internal function with predictable run-time; hence doesn't affect interrupt lock */
    CanNm_CopyBuffer(SduPtr,RamPtr_ps->RxBuffer_au8,ConfigPtr_pcs->PduLength_u8);

    /* enable interrupts */
    /* Leave Critical Section */
    /* This line might throw MISRA warning if critical section RXINDICATION is not defined */
    SchM_Exit_CanNm_RxIndicationNoNest();

    /* Set the Rx Indication flag */
    RamPtr_ps->RxIndication_b = TRUE;

    /* indication that at least one message is received */
    /* set at this point so that indication is effective only after copying this PDU's data */
    RamPtr_ps->RxStatus_b = TRUE;

    /* Indicate reception to Nm Interface if configured to do so */
#if (CANNM_PDU_RX_INDICATION_ENABLED != STD_OFF)
    Nm_PduRxIndication(ConfigPtr_pcs->NetworkHandle);
#endif


}

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782244;CSCRM00881944;CSCRM00881975;CSCRM00882019;CSCRM00893937;CSCRM0
*   0902183;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00855712;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     04.04.2015 BSH4KOR
*   CSCRM00835835
* 
* AR40.16.2.0; 0     12.03.2015 BSH4KOR
*   CSCRM00788994	[ComStd][CanNm] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582038	[CanNm AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
* 
* AR40.8.0.0; 0     27.05.2013 KHS4KOR
*   CSCRM00514113 [CANNM 40]:Implement Repeat Message Request feature
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00489805 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00513158 [CanNm40] Fix integration issues
*   CSCRM00499233 [NM40] Change certain validation ERROR to WARNING
* 
* AR40.6.0.0; 1     26.12.2012 KNA1COB
*   for AWB 1.6.0 templates are updated.
*   CSCRM00476593 : Integration of freeCUBAS changes(Hex Neutral) into CUBAS 
*   development line.
* 
* AR40.6.0.0; 0     26.12.2012 KNA1COB
*   for AWB 1.6.0 templates are updated.
*   Comments updated in all files.
* 
* AR40.6_2012-12; 0     21.12.2012 SMO2COB
*   CSCRM00445757:[CanNm40] Implement feature Partial Networking ERA
* 
* $
*********************************************************************************************************
</BASDKey>*/
