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
* $Name______:PduR_IpduM$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#include "PduR_Cfg.h"
/*check for PDUR IPDUM SUPPORT */
#if defined(PDUR_IPDUM_SUPPORT) && (PDUR_IPDUM_SUPPORT != 0)

#include "IPduR.h"
/* Include appropriate header files to declare the
 * prototypes with which we must comply
 */
#include "PduR_IpduM.h"

#if defined(PDUR_MULTICAST_TO_IF_SUPPORT) && (PDUR_MULTICAST_TO_IF_SUPPORT == 1) && (PDUR_IPDUM_CANCELTX_SUPPORT != 0)
#include "PduR_Mc.h"
#endif

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_IpduMRxIndication
 *    This function is called by the IPDUM (acting as a lower layer module) after the PDU has been received.
 *
 *
 * \param           PduIdType Id    : ID of IPDUM I-PDU that has been received.
 *                  const uint8 *ptr: Pointer to IPDUM SDU (buffer of received payload)
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( void, PDUR_CODE ) PduR_IpduMRxIndication( VAR(PduIdType, AUTOMATIC) id, PduR_IfRxSduPtr ptr)
{
    PduR_rIpduMRxIndication((id), (ptr));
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
 * PduR_IpduMTxConfirmation - This function is called by the FlexRay Interface after the PDU has been transmitted on the
 *                           FlexRay network.
 *
 *
 * \param           PduIdType id -  ID of IPDUM I-PDU to be transmitted.
 *
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC( void, PDUR_CODE ) PduR_IpduMTxConfirmation( VAR(PduIdType, AUTOMATIC) id)
{
    PduR_rIpduMTxConfirmation(id);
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
 * PduR_IpduMTransmit
 *     This function is called by IPDUM (acting as an upper layer module) to request a transmission on a lower layer
 *     module (e.g. CanIf, FrIf, LinIf).
 *
 * \param           PduIdType id: ID of IPDUM I-PDU to be transmitted.
 *                  PduR_TxPduInfoPtr ptr: A pointer to a structure with I-PDU related data that shall be transmitted:
 *                                         data length and pointer to I-SDU buffer
 *
 *
 * \retval          E_OK Transmit request has been accepted
 *                  E_NOT_OK Transmit request has not been accepted
 *
 * \seealso         PDUR237, PDUR238
 * \usedresources
 **************************************************************************************************
 */

FUNC( Std_ReturnType, PDUR_CODE ) PduR_IpduMTransmit( VAR(PduIdType, AUTOMATIC) id, PduR_TxPduInfoPtr ptr)
{
    return (PduR_rIpduMTransmit((id), (ptr)));
}


/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"


/**
 **************************************************************************************************
 * PduR_IpduMTriggerTransmit
 *      Functions to be invoked to fill ipdum buffers with init values.
 *
 * \param           PduIdType PdumTxPduId           :ID of I-PDU to be transmitted.
 *                  PduInfoType IpduM_BuffInitValues:Pointer to PduInfoStructure containing SDU data pointer and
 *                                        SDU length of a transmit buffer.
 *
 * \retval
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC( Std_ReturnType, PDUR_CODE ) PduR_IpduMTriggerTransmit( VAR(PduIdType, AUTOMATIC) PdumTxPduId, P2VAR(PduInfoType, AUTOMATIC, IPDUM_APPL_DATA)   IpduM_BuffInitValues )
{
    /*PduR_IpduMTxConfirmationID is passed to get ComTxPduId, and fill Com_Init values into IpduM_BuffInitValues pointer*/
    return ((Std_ReturnType)Com_TriggerTransmit(PduR_iIpduMTxConfirmationID(PdumTxPduId),IpduM_BuffInitValues));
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
 * PduR_IpduMRxIndication - Function to be invoked DET enable for PduR_dIpduMRxIndication
 *    This function is called by the IPDUM (acting as a lower layer module) after the PDU has been received.
 *
 *
 * \param           PduIdType Id    : ID of IPDUM I-PDU that has been received.
 *                  const uint8 *ptr: Pointer to IPDUM SDU (buffer of received payload)
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( void, PDUR_CODE ) PduR_dIpduMRxIndication( VAR(PduIdType,AUTOMATIC) id, PduR_IfRxSduPtr ptr )
{

    #ifdef PDUR_MONITORING_HOOK_IPDUM
        Pdur_monitoringHookIpduM(PDUR_EVENT_RXINDICATION, id);
    #endif


    PDUR_LOG_CHECK_POINT(PDUR_SID_IPDUMRXIND)


    PDUR_CHECK_STATE_VOID(PDUR_SID_IPDUMRXIND)



    PDUR_CHECK_PTR_VOID(PDUR_SID_IPDUMRXIND, ptr)


    if ( ( id >= PDUR_NR_VALID_IPDUMIFRXTOUP_IDS ) || ( PduR_iIpduMRxIndicationFunc(id) == NULL_PTR ) )
    {
        PDUR_REPORT_ERROR(PDUR_SID_IPDUMRXIND, PDUR_E_PDU_ID_INVALID);
        return;
    }


    PduR_iIpduMRxIndicationFunc(id)( PduR_iIpduMRxIndicationID(id), ptr );
    /* MISRA RULE 82 VIOLATION: more than one return path */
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
 * PduR_IpduMTransmit - Function to be invoked DET enable for PduR_IpduMTransmit
 *     This function is called by IPDUM (acting as an upper layer module) to request a transmission on a lower layer
 *     module (e.g. CanIf, FrIf, LinIf).
 *
 * \param           PduIdType id: ID of IPDUM I-PDU to be transmitted.
 *                  PduR_TxPduInfoPtr ptr: A pointer to a structure with I-PDU related data that shall be transmitted:
 *                                         data length and pointer to I-SDU buffer
 *
 *
 * \retval          E_OK Transmit request has been accepted
 *                  E_NOT_OK Transmit request has not been accepted
 *
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( Std_ReturnType, PDUR_CODE ) PduR_dIpduMTransmit( VAR(PduIdType,AUTOMATIC) id, PduR_TxPduInfoPtr ptr)
{

    #ifdef PDUR_MONITORING_HOOK_IPDUM
        Pdur_monitoringHookIpduM(PDUR_EVENT_TRANSMIT, id);
    #endif


    PDUR_LOG_CHECK_POINT(PDUR_SID_IPDUMTX)


    PDUR_CHECK_STATE_RET(PDUR_SID_IPDUMTX, E_NOT_OK)



    PDUR_CHECK_PTR_RET(PDUR_SID_IPDUMTX, ptr, E_NOT_OK)


    if ( ( id >= PDUR_NR_VALID_IDS(ipdumToLo) ) || ( PduR_iIpduMTransmitFunc(id) == NULL_PTR ) )
    {
        PDUR_REPORT_ERROR(PDUR_SID_IPDUMTX, PDUR_E_PDU_ID_INVALID);
        return E_NOT_OK;
    }


    return PduR_iIpduMTransmitFunc(id)( PduR_iIpduMTransmitID(id), ptr );
    /* MISRA RULE 82 VIOLATION: more than one return path */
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
 * PduR_dIpduMTxConfirmation - Function to be invoked DET enable for PduR_dIpduMTxConfirmation
 * This function is called by the FlexRay Interface after the PDU has been transmitted on
 *                             the FlexRay network.
 *
 *
 * \param           PduIdType id -  ID of IPDUM I-PDU to be transmitted.
 *
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( void, PDUR_CODE ) PduR_dIpduMTxConfirmation( VAR(PduIdType,AUTOMATIC) id)
{

    #ifdef PDUR_MONITORING_HOOK_IPDUM
        Pdur_monitoringHookIpduM(PDUR_EVENT_TRANSMITCONFIRMATION, id);
    #endif


    PDUR_LOG_CHECK_POINT(PDUR_SID_IPDUMTXCONF)


    PDUR_CHECK_STATE_VOID(PDUR_SID_IPDUMTXCONF)



    if ( ( id >= PDUR_NR_VALID_IPDUMIFTXTOUP_IDS ) || ( PduR_iIpduMTxConfirmationFunc(id) == NULL_PTR ) )
    {
        PDUR_REPORT_ERROR(PDUR_SID_IPDUMTXCONF, PDUR_E_PDU_ID_INVALID);
        return;
    }


    PduR_iIpduMTxConfirmationFunc(id)( PduR_iIpduMTxConfirmationID(id) );
    /* MISRA RULE 82 VIOLATION: more than one return path */
}
/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

#if defined(PDUR_IPDUM_CANCELTX_SUPPORT) && (PDUR_IPDUM_CANCELTX_SUPPORT != 0)
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_IpduMCancelTransmit
 *      This function is called by the IPDUM to request a transmission cancellation
 *
 * \param           PduIdType id: ID of IPDUM I-PDU to be cancelled the transmission.
 *
 * \retval          E_OK Cancellation request has been accepted
 *                  E_NOT_OK Cancellation request has not been accepted
 *
 **************************************************************************************************
 */

FUNC( Std_ReturnType, PDUR_CODE ) PduR_IpduMCancelTransmit( VAR(PduIdType,AUTOMATIC) id)
{
    VAR( Std_ReturnType, AUTOMATIC) r;

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
    /* DET Checks if DET is enabled */
    PDUR_CHECK_STATE_RET(PDUR_SID_IPDUMCNCLTX, E_NOT_OK)

    if ( ( id >= PDUR_NR_VALID_IPDUMIFTXTOUP_IDS ) || ( PduR_iIpduMCancelTransmitFunc(id) == NULL_PTR ) )
    {
        PDUR_REPORT_ERROR(PDUR_SID_IPDUMCNCLTX, PDUR_E_PDU_ID_INVALID);
        return  E_NOT_OK;
    }
#endif /* PDUR_DEV_ERROR_DETECT */

    r = PduR_iIpduMCancelTransmitFunc(id)( PduR_iIpduMCancelTransmitID(id) );

    return r;
}

#if defined(PDUR_MULTICAST_TO_IF_SUPPORT) && (PDUR_MULTICAST_TO_IF_SUPPORT != 0)
/**
 **************************************************************************************************
 * PduR_MF_IpduM_CancelTransmit_Func
 *      Support function to handle multicast from PduR_CancelTransmit
 *
 * \param           PduIdType id            :multicast ID whose transmission is to be cancelled.
 *
 * \retval          E_NOT_OK - cancellation of Multi-cast transmission is not supported
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( Std_ReturnType, PDUR_CODE ) PduR_MF_IpduM_CancelTransmit_Func(VAR(PduIdType, AUTOMATIC) id)
{
    return PduR_MF_CancelTransmit_UpToLo(PDUR_IPDUM_MC_TX_BASE, id);
}

#endif /* PDUR_MULTICAST_TO_IF_SUPPORT */

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

#endif /* PDUR_IPDUM_CANCELTX_SUPPORT */

#endif /* PDUR_IPDUM_SUPPORT */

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
* AR40.5.0.0; 1     28.09.2012 MUS5KOR
*   CSCRM00440940 : [Pdur] Pdur Sources Merging, OAW templates update and RTMG 
*   extensions
*   CSCRM00404539 : [PDUR4.0] P5 Mischellaneous_Code_Changes_01
* 
* AR40.5.0.0; 0     25.09.2012 MUS5KOR
*   CSCRM00440940 : [Pdur] Pdur Sources Merging, OAW templates update and RTMG 
*   extensions
*   CSCRM00404539 : [PDUR4.0] P5 Mischellaneous_Code_Changes_01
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
