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
* $Namespace_:\Misc\DiagAdapt$
* $Class_____:C$
* $Name______:diagadapt_dcm$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "diagadapt_inf.h"
#include "diagadapt_prot.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */
/* The file contains all the function which should be called by DCM/RTE */

/**
 ***************************************************************************************************
 * DiagAdapt_StartProtocol -  Start Protocol function.
 *  DiagAdapt_StartProtocol() function should be called at the start of a new protocol.This function should be
 *  called from Dcm_StartProtocol() OR corresponding RTE function,only if the function returns DCM_E_OK.
 *  The function DiagAdapt_StartProtocol() should not be called in other cases as in these cases the new protocol will
 *  not start.
 *
 * \param                   ProtocolID : ID of the protocol,which will be started.
 * \return
 * \retval          none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

void DiagAdapt_StartProtocol(Dcm_ProtocolType ProtocolID)
{
    /* Local variable definition*/
    /* Pointer to Protocol configuration structure */
    DiagAdapt_ProtocolBuffer_Config_t* ProtocolConfig_pcs;
    /* Size of the above table */
    uint ProtocolTableSize_ui;
    /* Index for loop */
    uint Index_ui;

    /* Reset the DiagAdapt state machine */
    DiagAdapt_State_s.CurrentActiveService_e = DIAGADAPT_INI;

    /* Scheduling is made inactive */
    DiagAdapt_State_s.ScheduleActive_b = FALSE;

    /* Initialise pointer and size of Protocol Configuration structure */
    ProtocolConfig_pcs = DiagAdapt_Config_pcs->ProtocolBuffer_Config_pcs;
    ProtocolTableSize_ui = DiagAdapt_Config_pcs->ProtocolTableSize_u8;

    /* Search for the current protocol in Protocol Configuration Structure */
    for (Index_ui = ProtocolTableSize_ui; Index_ui !=0u ; Index_ui--)
    {
        if (ProtocolConfig_pcs->ProtocolID_u8 == ProtocolID)
        {
            /* Update buffer & medium information of the active protocol */
            RxTxBuffer_b = ProtocolConfig_pcs->RxTxBuffer_b;
            DiagAdapt_Medium_u8 = DiagAdapt_GetMediumId();
            break;
        }
        ProtocolConfig_pcs++;
    }
}


/**
 ***************************************************************************************************
 * DiagAdapt_StopProtocol -  Stop Protocol function.
 *  DiagAdapt_StopProtocol() function should be called If a running diagnostic requested is preempted
 *  by a higher priority request (of an other protocol, e.g. OBD), application is requested to abort
 *  further processing of running request and finish with Dcm_ProcessingDone()
 *
 * \param                   ProtocolID : ID of the protocol,which will be started.
 * \return
 * \retval          none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void DiagAdapt_StopProtocol (Dcm_ProtocolType ProtocolID)
{
    /* This function called during the protocol pre-emmption */
	/* in this function global varaible of adapter is reset so that, it can take next request */
    (void)(ProtocolID);

    /* Bring the adapter state to init */
    DiagAdapt_State_s.CurrentActiveService_e = DIAGADAPT_INI;

    /* Scheduling is made inactive */
    DiagAdapt_State_s.ScheduleActive_b = FALSE;

	/* Reset the exec function of running service */
	DiagAdapt_reqFunction_pf = NULL_PTR;

	/* Service Ini will be called by DCM layer for running service. Ini function reset the state of running
	   service */
}
