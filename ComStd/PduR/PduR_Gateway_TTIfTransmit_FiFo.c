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
* $Name______:PduR_Gateway_TTIfTransmit_FiFo$
* $Variant___:AR40.17.1.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* Provides a FIFO for gatewaying to an IF layer which uses trigger transmit
 * transmission. Note also that PDUR254 specifies that an item of state called TxIdx shall be
 * associated with each FIFO. This is logically equivalent to the readPtr which
 * we maintain for the FIFO anyway and so is not supplied separately.
 */

#include "IPduR.h"
#if defined(PDUR_IFGATEWAY_SUPPORT) && (PDUR_IFGATEWAY_SUPPORT != 0)
#include "PduR_Gw.h"

#include "Dem.h"           /* Dem_ReportErrorStatus */
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || (DEM_AR_RELEASE_MAJOR_VERSION != PDUR_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || (DEM_AR_RELEASE_MINOR_VERSION != PDUR_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "PduR.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_GF_TTIf_FIFO_Transmit_Func -
 *  Provides a FIFO for gatewaying to an IF layer which uses trigger transmit
 *  transmission. Note also that PDUR254 specifies that an item of state called TxIdx shall be
 *  associated with each FIFO. This is logically equivalent to the readPtr which
 *  we maintain for the FIFO anyway and so is not supplied separately.
 *
 *
 * \param           PduIdType gwayId          : Gateway ID that has been received
 *                  PduR_TxPduInfoPtr info: A pointer to a structure with PDU related data that shall be transmitted:
 *                                          data length and pointer to buffer
 * \retval          Std_ReturnType  - E_OK
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
/* The signature needs to be compatible with <Lo>_Transmit */
/* PDUR_CUBAS 253 */


FUNC( Std_ReturnType, PDUR_CODE ) PduR_GF_TTIf_FIFO_Transmit_Func( VAR(PduIdType, AUTOMATIC) gwayId,
                                                                   PduR_TxPduInfoPtr info)
{
    P2CONST( PduR_GT_If, AUTOMATIC, PDUR_CONST ) gt = PDUR_GW_IF_BASE + gwayId;
    PduR_FifoType        fifo   = (PduR_FifoType)(gt->buffer);
    PduR_FifoDynIfPtr    dyn    = (PduR_FifoDynIfPtr)(fifo->dyn);
    VAR(PduInfoType, AUTOMATIC)    infoBuf;
    VAR(int, AUTOMATIC)  callTx   = 0;
    VAR(int, AUTOMATIC)  logError = 0;


    VAR(uint16, AUTOMATIC)  i;

    SchM_Enter_PduR_LockIFGatewayTriggerTxNoNest(); /* Enter critical area */

    /* At various points in this function we call <Lo>If_Transmit().
     * We do not need to keep the resource protecting the FIFO locked for the duration of the
     * call to <Lo>If_Transmit() since, for the following reasons, we can be sure that we will not
     * re-enter <Lo>If_Transmit() preemptively (for the same PDU ID) from another task:
     * - This function is not re-entrant for the same PDU ID, so it cannot cause a re-entrant call
     *   to <Lo>If_Tranmsit().
     * - The only other place where we could call <Lo>If_Transmit() is from PduR_GF_TTIf_FIFO_TxConfirmation(),
     *   but this will only occur if the FIFO contains >1 element, and, when we call <Lo>If_Transmit() from
     *   this function, we can be sure the FIFO has 1 element (and it cannot be filled further, since
     *   this function is not re-entrant for the same PDU ID).
     * See Bugzilla 13110 for further discussion of these matters.
     */

    /*check if sdu length is greater than fifo size*/
    if(info->SduLength > fifo->eltSize)
    {
        infoBuf.SduLength = fifo->eltSize;
    }
    else
    {
        infoBuf.SduLength = info->SduLength;
    }
    /* Update the Actual length in the Dyn*/
    dyn->actLen = infoBuf.SduLength;

    /* Check if there is TX confirmation pending */
    if( 0 == dyn->txConfPending )
    {
        /* If There is no TX confirmation pending,so forward the PDU immediately. */
        dyn->txConfPending = 1;
        callTx = 1;

        /* Fall through and enqueue the PDU. */
    }
    /* There is a TX confirmation pending. Is the FIFO full? */
    else
    {
        if( dyn->used == fifo->nrElts )
        {
            /* If The TX confirmation is lost flush the FIFO and force another transmission in an attempt to unblock things. */

            /* Remove all elements from the FIFO; do not reset txConfPending. */
            dyn->writePtr = dyn->readPtr;
            dyn->used = 0;

            /* Forward the PDU immediately. */
            callTx = 1;

            /* Report the loss of the FIFO contents to the DEM*/
                         
            logError = 1;

            /* Fall through and enqueue the PDU. */
        }
        else
        {
            /* To remove MISRA */
        }

    }

    /* Store the PDU in the FIFO. */

    for(i = 0 ; i < infoBuf.SduLength ; i++)
    {
        *((dyn->writePtr)+i) = *((info->SduDataPtr)+i);
    }

    PDUR_FIFO_INC_AND_WRAP( fifo, dyn->writePtr );
    dyn->used++; /* increment the number of bytes used */

    SchM_Exit_PduR_LockIFGatewayTriggerTxNoNest(); /* exit critical resource */

    /* Call other APIs after we have unlocked our resource */

    if( 1 == logError )
    {
        #if defined(PDUR_DEM_PDU_INSTANCE_LOST) && (PDUR_DEM_PDU_INSTANCE_LOST != 0)
         Dem_ReportErrorStatus( PDUR_E_PDU_INSTANCE_LOST, DEM_EVENT_STATUS_FAILED );
        #endif /* PDUR_DEM_PDU_INSTANCE_LOST */
    }

    if( 1 == callTx )
    {
        /* Forward the PDU to the configured lower layer. */
        /* PDUR_CUBAS 178 */
        infoBuf.SduDataPtr = info->SduDataPtr;

        /* See note above about re-entrancy of this function call. */
        if( E_OK != PduR_loTransmitTable[(gt->transmitID)].PduR_loTransmitFunc( gt->loId, &infoBuf ))
        {
            /* The lower layer failed to accept the PDU for transmission (and ought to have logged an
             * error). We must remove the PDU from the FIFO.
             *
             * PDUR255 states that we should only set TxConfP if transmission is successful;
             * we do it slightly differently by setting TxConfP before transmission and unsetting
             * it again if transmission fails. Our approach is necessary in case the lower layer calls
             * TxConfirmation() before we have a chance to set TxConfP.
             *
             * The note above about the re-entrancy of <Lo>If_Transmit() also implies that no-one else
             * has been manipulating the FIFO since we unlocked it, so it is safe for us to remove the
             * failed PDU from the FIFO. */
            dyn->readPtr = dyn->writePtr = fifo->begin;
            dyn->used = 0;
            dyn->txConfPending = 0;

            #if defined(PDUR_DEM_PDU_INSTANCE_LOST) && (PDUR_DEM_PDU_INSTANCE_LOST != 0)
             Dem_ReportErrorStatus( PDUR_E_PDU_INSTANCE_LOST, DEM_EVENT_STATUS_FAILED );
            #endif /* PDUR_DEM_PDU_INSTANCE_LOST */

        }
    }

    

    /* This return code will always be discarded by one of our callers. */
    return E_OK;
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"
#endif /* PDUR_IFGATEWAY_SUPPORT */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403;CSCRM00830296;CSCRM00856937
* 
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM00788969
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
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00489806 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00503652 [PduR] I-PDU Gateway for CDD layers
*   CSCRM00437581 [PDUR4.0] P11 Mischellaneous_Code_Changes_02
* 
* AR40.6.0.0; 0     05.12.2012 KNA1COB
*   CSCRM00437579 : [PDUR4.0] P9 I-PDU Gateway to IF's
* 
* AR40.4.0.0; 1     26.06.2012 KNA1COB
*   CSCRM00375217	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
*   CSCRM00418044	[ComStd]The signature of the API <msn>_TriggerTransmit() is 
*   changed in all 
*   
*   the modules.
*   CSCRM00418048	[ComStd]The signature of the API <msn>_TriggerTransmit() is 
*   changed in all 
*   
*   the modules.
*   CSCRM00418071	[PDUR] OAW templates causes Java Stack Overflow error in some 
*   scenarios
*   CSCRM00416194	[PduR]: Compiler error in PduR_IpduMTriggerTransmit.c (Defect:
*    
*   
*   CSCRM00414128)
*   CSCRM00404541	[PDUR4.0] P6 OAW Restructure
*   CSCRM00405678	[PDUR] P1 support interfaces for DCM and TP implementation 
*   specifics to 
*   
*   SAWJ1939Tp
*   CSCRM00404543	[PduR40] PDUR modifications to support Ethernet stack
*   CSCRM00423570	[PDUR] Dem.h header file include to be uniform across modules
*   CSCRM00423574	[PDUR] Update of DCM and Tp Related Interfaces to AR4.0.2
*   CSCRM00424827	[PDUR] GetVersion Info macro has to be moved into 
*   Pdur_GetVersion info file 	
*   
*   	       to avoid misra warning
*   
*   CSCRM00404028	[PduR40] PDUR modifications to support Ethernet stack
*   
*   CSCRM00410384	DNC_CUBAS_ComStack_COMMON	[ComStd] Package Delivery AR40.4.0.0
*   CSCRM00417080	DNC_CUBAS_ComStack_COMMON	[ComStd]EcuC-ParamDef change of path
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   CSCRM00414307 : [CUBAS] History info in C- and H- header.
*   CSCRM00417080 : [ComStd]EcuC-ParamDef change of path.
* 
* AR40.3.0.0; 0     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* AR40.01.00.00; 1     30.09.2011 UDA1KOR
*   CamelCase Changes
* 
* $
*********************************************************************************************************
</BASDKey>*/
