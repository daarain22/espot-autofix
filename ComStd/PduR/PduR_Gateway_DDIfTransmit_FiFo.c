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
* $Name______:PduR_Gateway_DDIfTransmit_FiFo$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* Provides a FIFO for gatewaying to an IF layer which uses data direct transmission.  */

#include "PduR_Gw.h"
/* Check for Gatewaying support during pre-compile time */
#if defined(PDUR_IFGATEWAY_SUPPORT) && (PDUR_IFGATEWAY_SUPPORT != 0)

#include "IPduR.h"
#include "Dem.h"           /* For Dem_ReportErrorStatus */
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || (DEM_AR_RELEASE_MAJOR_VERSION != PDUR_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || (DEM_AR_RELEASE_MINOR_VERSION != PDUR_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/* The signature needs to be compatible with <Lo>_Transmit */

FUNC( Std_ReturnType, PDUR_CODE ) PduR_GF_DDIf_FIFO_Transmit_Func(VAR(PduIdType, AUTOMATIC) id, PduR_TxPduInfoPtr info)
{
    VAR(Std_ReturnType, AUTOMATIC) RetVal;
    VAR(PduInfoType, AUTOMATIC)    infoBuf;
    P2CONST( PduR_GT_If, AUTOMATIC, PDUR_CONST ) gt = PDUR_GW_IF_BASE + id;
    PduR_FifoType        fifo   = (PduR_FifoType)(gt->buffer);
    PduR_FifoDynIfPtr    dyn    = (PduR_FifoDynIfPtr)(fifo->dyn);

    
    VAR(uint16_least, AUTOMATIC)  i;

    /*  MEDC17 Core Adaptation */
    /* Enter Critical Section */

    
    SchM_Enter_PduR_LockIFGatewayTx();

    /* At various points in this function we call <Lo>If_Transmit().
     * We do not need to keep the resource protecting the FIFO locked for the duration of the
     * call to <Lo>If_Transmit() since, for the following reasons, we can be sure that we will not
     * re-enter <Lo>If_Transmit() preemptively (for the same PDU ID) from another task:
     * - This function is not re-entrant for the same PDU ID, so it cannot cause a re-entrant call
     *   to <Lo>If_Tranmsit().
     * - The only other place where we could call <Lo>If_Transmit() is from PduR_GF_DDIf_FIFO_TxConfirmation_Func(),
     *   but this will only occur if the FIFO is non-empty, and, when we call <Lo>If_Transmit() from this function,
     *   we can be sure the FIFO *is* empty (and it cannot be re-filled, since this function is not re-entrant
     *   for the same PDU ID).
     * See Bugzilla 13110 for further discussion of these matters.
     */

    /* PDUR_CUBAS_begin 258 *//* PDUR_CUBAS 193 PDUR_CUBAS 195 PDUR_CUBAS 197 */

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
    infoBuf.SduDataPtr = info->SduDataPtr;

    /* Check for Tx Confirmation pending*/
    if( 0 == dyn->txConfPending )
    {
        /* There is no TX confirmation pending, so forward the PDU. */
        RetVal = PduR_loTransmitTable[gt->transmitID].PduR_loTransmitFunc( gt->loId, &infoBuf );
        /* Retval gives the status about the transmitted data */
        if(RetVal == E_OK)
        {
            dyn->txConfPending = 1;
        }
        else
        {
            /* Error occured during transmission */
            #if defined(PDUR_DEM_PDU_INSTANCE_LOST) && (PDUR_DEM_PDU_INSTANCE_LOST != 0)
             Dem_ReportErrorStatus( PDUR_E_PDU_INSTANCE_LOST, DEM_EVENT_STATUS_FAILED );
            #endif /* PDUR_DEM_PDU_INSTANCE_LOST */
        }
    }
    /* There is a TX confirmation pending. Is the FIFO not full yet? */
    else if( dyn->used != fifo->nrElts )
    {
        /* Store our PDU in the FIFO. */
        /*  memcpy( dyn->writePtr, info->SduDataPtr, fifo->eltSize );        */
        /*  MEDC17 Core Adaptation, since we are not including string.h file */

        /* START: MEDC17 Core Adaptation, as memcpy( ) is present in string.h file which we are not including  */
        /* Copy the SduDataPtr into Temp */

        for(i = 0 ; i < infoBuf.SduLength ; i++)
        {
            *( (dyn->writePtr) + i) = *( (info->SduDataPtr) + i );

        }

        /* END: MEDC17 Core Adaptation, as memcpy( ) is present in string.h file which we are not including  */
        /* FIFO Routines */
        PDUR_FIFO_INC_AND_WRAP( fifo, dyn->writePtr );
        dyn->used++;

    }
    /* There is a TX confirmation pending, and the FIFO is full. */
    else
    {
        /* We assume that the TX confirmation which we are waiting for has got lost. Therefore
         * we flush the FIFO and force another transmission in an attempt to unblock things. */

        /* Remove all elements from the FIFO; do not reset txConfPending. */
        dyn->writePtr = dyn->readPtr;
        dyn->used = 0;


        /* Report the loss of the FIFO contents to the DEM: PDUR_CUBAS 103.
        * See Bugzilla 12468 for reasons why we deviate from the spec by not checking the size of the
        * FIFO before calling the DEM. */
        #if defined(PDUR_DEM_PDU_INSTANCE_LOST) && (PDUR_DEM_PDU_INSTANCE_LOST != 0)
         Dem_ReportErrorStatus( PDUR_E_PDU_INSTANCE_LOST, DEM_EVENT_STATUS_FAILED );
        #endif /* PDUR_DEM_PDU_INSTANCE_LOST */

        /* See note above about re-entrancy of this function call. */
        (void)PduR_loTransmitTable[gt->transmitID].PduR_loTransmitFunc( gt->loId, &infoBuf );
    }
    /* PDUR_CUBAS_end 258 */

    /* MEDC17 Core Adaptation */
    SchM_Exit_PduR_LockIFGatewayTx();
    /* Exit Critical Section */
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
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   CSCRM00514069;CSCRM00514077;CSCRM00782242;CSCRM00881941;CSCRM00882016;CSCRM0
*   0893798;CSCRM00895649;CSCRM00902183;CSCRM00911023;CSCRM00938201;CSCRM0095130
*   3;CSCRM00881998;CSCRM00893937;CSCRM00909385;CSCRM00910120;CSCRM00930309;CSCR
*   M00934389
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
* $
*********************************************************************************************************
</BASDKey>*/
