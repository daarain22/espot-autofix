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
* $Name______:PduR_Com$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* Support for PduR_ComTransmit()  */

#include "PduR_Cfg.h"
#if defined(PDUR_COM_SUPPORT) && (PDUR_COM_SUPPORT != 0)

#include "IPduR.h"
/* Include appropriate header files to declare the
 * prototypes with which we must comply
 */
#include "PduR_Com.h"

#if defined(PDUR_MULTICAST_TO_IF_SUPPORT) && (PDUR_MULTICAST_TO_IF_SUPPORT == 1) && (PDUR_COM_CANCELTX_SUPPORT != 0)
#include "PduR_Mc.h"
#endif

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_ComTransmit
 *      This function is called by AUTOSAR COM to request a transmission.
 *
 * \param           PduIdType id: ID of AUTOSAR COM I-PDU to be transmitted.
 *                  PduR_TxPduInfoPtr ptr: A pointer to a structure with I-PDU related data that shall be transmitted
 *                                         data length and pointer to I-SDU buffer
 *
 * \retval          E_OK Transmit request has been accepted
 *                  E_NOT_OK Transmit request has not been accepted
 *
 * \seealso         PDUR201, PDUR218
 * \usedresources
 **************************************************************************************************
 */
FUNC( Std_ReturnType, PDUR_CODE ) PduR_ComTransmit( VAR(PduIdType, AUTOMATIC) id,
		PduR_TxPduInfoPtr ptr)
		{

#if defined(PDUR_MIN_ROUTING_PREBUILD_COM) && (PDUR_MIN_ROUTING_PREBUILD_COM != 0)
	return ((Std_ReturnType)PDUR_ROUTINGFN_1ARG( COM, UP, LO, TX, TRANSMIT, PduR_aComTransmit, (id), (ptr) ));
#else

	return ((Std_ReturnType)PduR_dComTransmit( (id) , (ptr)));


#endif /* PDUR_MIN_ROUTING_PREBUILD_COM */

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
 * PduR_dComTransmit - Function to be invoked DET enable for PduR_ComTransmit
 *      This function is called by AUTOSAR COM to request a transmission.
 *
 *
 * \param           PduIdType id: ID of AUTOSAR COM I-PDU to be transmitted.
 *                  PduR_TxPduInfoPtr ptr: A pointer to a structure with I-PDU related data that shall be transmitted
 *                                         data length and pointer to I-SDU buffer
 *
 * \retval          E_OK Transmit request has been accepted
 *                  E_NOT_OK Transmit request has not been accepted
 *
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC( Std_ReturnType, PDUR_CODE ) PduR_dComTransmit( VAR(PduIdType, AUTOMATIC) id, PduR_TxPduInfoPtr ptr)
{


    #ifdef PDUR_MONITORING_HOOK_COM
        Pdur_monitoringHookCom(PDUR_EVENT_TRANSMIT, id);
    #endif

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
    /* Log check point for testing*/
    PDUR_LOG_CHECK_POINT(PDUR_SID_COMTX)
    /* Returns the state */
    PDUR_CHECK_STATE_RET(PDUR_SID_COMTX, E_NOT_OK)

    /* Checks for invalid pointer */
    PDUR_CHECK_PTR_RET(PDUR_SID_COMTX, ptr, E_NOT_OK)

   /* If the PDU identifier is not within the specified range then PDUR_E_PDU_ID_INVALID is
    reported via DET.*/
    if ( ( id >= PDUR_NR_VALID_IDS(comToLo) ) || ( PduR_iComTransmitFunc(id) == NULL_PTR ) )
    {
        PDUR_REPORT_ERROR(PDUR_SID_COMTX, PDUR_E_PDU_ID_INVALID);
        return E_NOT_OK;
    }
#endif /* PDUR_DEV_ERROR_DETECT */

    /*Calls the Lower layer TransmitFunction */

return PduR_iComTransmitFunc(id)( PduR_iComTransmitID(id), ptr );

    /* MISRA RULE 82 VIOLATION: more than one return path */
}

#if defined(PDUR_COM_CANCELRX_SUPPORT) && (PDUR_COM_CANCELRX_SUPPORT != 0)
/**
 *  PduR_ComCancelReceive:  \n
 *  This function is called by AUTOSAR COM to request a receive cancellation. \n
 *
 *  @param  In:      id - ID of AUTOSAR COM I-PDU to be transmitted. \n
 *\n
 *  @return          E_OK: Cancellation request has been accepted.\n
 *                   E_NOT_OK: Cancellation request has not been accepted.\n
 */
FUNC( Std_ReturnType, PDUR_CODE ) PduR_ComCancelReceive( VAR(PduIdType, AUTOMATIC) id )
{
/* DET Checks if DET is enabled */
#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
    /* Returns the state */
    PDUR_CHECK_STATE_RET(PDUR_SID_COMCNCLRX, E_NOT_OK)

    if ( ( id >= PDUR_NR_VALID_COM_CANCELRX_IDS ) || ( PduR_iComTransmitFunc(id) == NULL_PTR ) )
        {
            PDUR_REPORT_ERROR(PDUR_SID_COMCNCLRX, PDUR_E_PDU_ID_INVALID);
            return E_NOT_OK;
        }
#endif /* PDUR_DEV_ERROR_DETECT */

/* PDUR0726 is rejected as we did not find any use case for Routing path being disabled only for Cancel Reception.
 * If PDUR0726 is requested by any customer, then uncomment the following code block to support it. */
//#if defined(PDUR_MODE_DEPENDENT_ROUTING) && (PDUR_MODE_DEPENDENT_ROUTING != 0)
//    if (PDUR_RPG_ENROUTING_INFO[PDUR_COM_CANCELRX_BASE[(id)].RpgIdx] == FALSE )
//        {
//            return E_NOT_OK;
//        }
//#endif  /* #if defined(PDUR_MODE_DEPENDENT_ROUTING) && (PDUR_MODE_DEPENDENT_ROUTING != 0) */
    return PduR_iComCancelReceiveFunc(id)(PduR_iComCancelReceiveID(id));
}

#endif  /* PDUR_COM_CANCELRX_SUPPORT */
/* ------------------------------------------------------------------------ */
/* End section for code */
#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

#if defined(PDUR_COM_CANCELTX_SUPPORT) && (PDUR_COM_CANCELTX_SUPPORT != 0)
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_ComCancelTransmit
 *      This function is called by the COM to request a transmission cancellation
 *
 * \param           PduIdType id: ID of COM I-PDU to be cancelled the transmission.
 *
 * \retval          E_OK Cancellation request has been accepted
 *                  E_NOT_OK Cancellation request has not been accepted
 *
 **************************************************************************************************
 */

FUNC( Std_ReturnType, PDUR_CODE ) PduR_ComCancelTransmit( VAR(PduIdType,AUTOMATIC) id)
{
    VAR( Std_ReturnType, AUTOMATIC) r;

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
    /* DET Checks if DET is enabled */
    PDUR_CHECK_STATE_RET(PDUR_SID_COMCNCLTX, E_NOT_OK)

    if ( ( id >= PDUR_NR_VALID_IDS(comToLo) ) || ( PduR_iComCancelTransmitFunc(id) == NULL_PTR ) )
    {
        PDUR_REPORT_ERROR(PDUR_SID_COMCNCLTX, PDUR_E_PDU_ID_INVALID);
        return  E_NOT_OK;
    }
#endif /* PDUR_DEV_ERROR_DETECT */

    r = PduR_iComCancelTransmitFunc(id)( PduR_iComCancelTransmitID(id) );

    return r;
}

#if (PDUR_MULTICAST_TO_IF_SUPPORT != 0) || (PDUR_MULTICAST_TO_TP_SUPPORT != 0)
/**
 **************************************************************************************************
 * PduR_MF_Com_CancelTransmit_Func
 *      Support function to handle multicast from PduR_CancelTransmit
 *
 * \param           PduIdType id            :multicast ID whose transmission is to be cancelled.
 *
 * \retval          E_NOT_OK - cancellation of Multi-cast transmission is not supported
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( Std_ReturnType, PDUR_CODE ) PduR_MF_Com_CancelTransmit_Func(VAR(PduIdType, AUTOMATIC) id)
{
    return PduR_MF_CancelTransmit_UpToLo(PDUR_COM_MC_TX_BASE, id);
}

#endif /* (PDUR_MULTICAST_TO_IF_SUPPORT != 0) || (PDUR_MULTICAST_TO_TP_SUPPORT != 0) */

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

#endif /* PDUR_COM_CANCELTX_SUPPORT */

#endif /* PDUR_COM_SUPPORT */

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
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00489806 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00503652 [PduR] I-PDU Gateway for CDD layers
*   CSCRM00437581 [PDUR4.0] P11 Mischellaneous_Code_Changes_02
* 
* AR40.4.0.0; 2     29.06.2012 KNA1COB
*   remove unused variable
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
* $
*********************************************************************************************************
</BASDKey>*/
