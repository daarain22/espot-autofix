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
* $Name______:PduR_Gateway_TpTxConf$
* $Variant___:AR40.17.2.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#include "IPduR.h"
#if defined(PDUR_TPGATEWAY_SUPPORT) && (PDUR_TPGATEWAY_SUPPORT != 0)
#include "PduR_Gw.h"

#ifdef PDUR_BUFFERPOOL_SUPPORT
#include "PduR_BufferPool.h"
#endif /* PDUR_BUFFERPOOL_SUPPORT */

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_GF_Tp_TxConfirmation_Func - This function is called by a transport protocol module after the I-PDU has been transmitted
 *									on its network, the result will reveal if the transmission was successful or not.
 *
 * \param           PduIdType gwId            - Identification of the transmitted I-PDU.
 *                  NotifResultType result    - Result of the transmission of the I-PDU.
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC( void, PDUR_CODE ) PduR_GF_Tp_TxConfirmation_Func( VAR(PduIdType, AUTOMATIC) gwId,
                                                   VAR(NotifResultType, AUTOMATIC) result)
{
    /* Start: Variable declaration */
    PduR_GT_TpPtr      gt;
    /* Fetch the fixed Buffer details */
    P2CONST( PduR_FIFO_Tp_fixed, TYPEDEF, PDUR_CONST ) fifo;
    /* Fetch the RAM structure details  */
    PduR_TpSessDynPtr  SessionPtr;
    PduR_TpConnDynPtr ConnectionPtr;
    /* End: Variable declaration */

    /* Start: Variable Initialization */
    gt = PDUR_GW_TP_BASE+gwId;
    fifo = (gt->buffer);
    ConnectionPtr = fifo->connectionTable;
    SessionPtr = ConnectionPtr->primarySession;
    /* End: Variable Initialization */

    /* Check if the RX and TX status of the Session Ptr , it shouldn't be IDLE during TxConfirmation */
    if ((SessionPtr->Rx_Status == PDUR_SESSION_IDLE) || (SessionPtr->Tx_Status == PDUR_TX_IDLE))
    {
        return;
    }
    /* FC_VariationPoint_START */
#ifdef PDUR_QUEUEING_SUPPORT
    /* Check the value of activeSessionCount, at this stage it shouldn't be 0 */
    if ( ConnectionPtr->activeSessionCount != 0)
    {
        /* Close the session */
        ConnectionPtr->activeSessionCount--;
        /* Transmission on primary session finished */
        /* Clear the session states */
        PduR_ResetPduR_FIFO_Tp_dynamic_Structure(SessionPtr);
    }
    else
    {
        /* active session count is zero, so return!!*/
        return;
    }
    /* After closing this session, if another active session is found , then switch the sessions */
    if(ConnectionPtr->activeSessionCount == 1)
    {
        /* The present secondary session becomes the primary session */
        ConnectionPtr->primarySession =  ConnectionPtr->secondarySession;
        /* Just closed session, becomes secondary session */
        ConnectionPtr->secondarySession = SessionPtr;

        /* Check for pending operations on the new primary session */
        SessionPtr = ConnectionPtr->primarySession;

        if((SessionPtr->Tx_Status == PDUR_TX_IDLE) && (SessionPtr->numRxLength == SessionPtr->SduLength))
        {
            VAR(PduInfoType,AUTOMATIC) readerPduInfo;
            VAR(Std_ReturnType, AUTOMATIC)  Ret_val;

            /* Ensure that the reader's PduInfo object is initialized */
            readerPduInfo.SduDataPtr = SessionPtr->readPtr;
            /* 1st time call, the complete length should be transmitted to lower layer when TpTransmit is called */
            readerPduInfo.SduLength  = SessionPtr->SduLength;

            /* Call DestLoTp transmit once the TpThreshold is reached*/
            Ret_val = PduR_loTransmitTable[(gt->loTransmitID)].PduR_loTransmitFunc(gt->loId, &readerPduInfo);

            /* check the return value of the LoTp Transmit API */
            if(Ret_val == E_OK)
            {
                SessionPtr->Tx_Status = PDUR_TX_INPROGRESS;
                /* After the first time the numRxLength reaches Tp threshold, call <LoTp>_Transmit */
            }
            else
            {
                /* Clear the session states */
                PduR_ResetPduR_FIFO_Tp_dynamic_Structure(SessionPtr);
                /* If Dest LoTP Transmit function returns E_NOT_OK, immediately cancel the reception*/
                ConnectionPtr->activeSessionCount--;
            }
        }

    }
    if(ConnectionPtr->activeSessionCount == 0)
    {
         /* Release the acquired buffers . The below function will release buffer only if buffer pool is used */
        PduR_ReleaseTpBuffer(gt);
    }
#else
    /* FC_VariationPoint_END */
    /* Release the acquired buffers . The below function will release buffer only if buffer pool is used */
    PduR_ReleaseTpBuffer(gt);
    /* Clear the session states */
    PduR_ResetPduR_FIFO_Tp_dynamic_Structure(SessionPtr);
    /* FC_VariationPoint_START */
#endif /* #ifdef PDUR_QUEUEING_SUPPORT */
    /* FC_VariationPoint_END */

}
/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"
#endif /* PDUR_TPGATEWAY_SUPPORT */

/*<BASDKey>
*********************************************************************************************************
* $History___:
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
* AR40.16.1.0; 0     02.02.2015 BSH4KOR
*   CSCRM00779453	[AEEE-Pro] : *Cfg_BSWMD.arxml not getting registered to 
*   MetaDataFramework in AEEE-Pro
*   CSCRM00766318	[PduR] Support for Queueing in PduR
* 
* AR40.16.0.0; 0     13.01.2015 BSH4KOR
*   CSCRM00759929	[CUBAS_Nm]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
*   CSCRM00756289	[PduR] Modify current design in PduR to support buffer pool 
*   and queueing
*   CSCRM00765399	[ComStd][ComSrv] Update doors specifications for Aspice 
*   compliant - Part1
*   CSCRM00754926	[PduR] Support for Buffer Pools in PduR
*   CSCRM00768952	[PduR 4.0] Fix for the defect CSCRM00756928 (Err4473)
*   CSCRM00759918	[CUBAS_PduR]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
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
* AR40.8.0.0; 1     08.07.2013 KHS4KOR
*   CSCRM00517892	[PduR] Usage of Symbolic names for Diagnosis path in PduR
*   CSCRM00535551	[PduR] Removal of KLineTp and UpL related code from PduR 
*   templates
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS moduls
*   CSCRM00534519	[PduR 4.0] Fix for Wrong file inclusion in PduR_Com.h
*   CSCRM00545208	[Pdur 4.0] : Fix for difference in function name & function 
*   definition when Tx Muticast Routing path is configured from IpduM to 
*   Multiple LoIf.
*   CSCRM00529240	[PduR] Handling of Tx Confirmation incase of communication 
*   interface multicast transmission
*   CSCRM00531088	[PduR] Different usecases with communication interface 
*   multicast transmission
*   CSCRM00545576	[PduR] Change Cdd user module header file name
*   CSCRM00442392	[PDUR4.0] IPDU Gateways for TP
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
* 
* AR40.8.0.0; 0     03.07.2013 KHS4KOR
*   CSCRM00517892	[PduR] Usage of Symbolic names for Diagnosis path in PduR
*   CSCRM00535551	[PduR] Removal of KLineTp and UpL related code from PduR 
*   templates
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS moduls
*   CSCRM00534519	[PduR 4.0] Fix for Wrong file inclusion in PduR_Com.h
*   CSCRM00545208	[Pdur 4.0] : Fix for difference in function name & function 
*   definition when Tx Muticast Routing path is configured from IpduM to 
*   Multiple LoIf.
*   CSCRM00529240	[PduR] Handling of Tx Confirmation incase of communication 
*   interface multicast transmission
*   CSCRM00531088	[PduR] Different usecases with communication interface 
*   multicast transmission
*   CSCRM00545576	[PduR] Change Cdd user module header file name
*   CSCRM00442392	[PDUR4.0] IPDU Gateways for TP
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
* 
* $
*********************************************************************************************************
</BASDKey>*/
