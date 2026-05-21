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
 * $Name______:diagadapt_confirmation$
 * $Variant___:AR40.8.0.0$
 * $Revision__:2$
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
/**
 ***************************************************************************************************
 * DiagAdapt_Confirmation
 *  This function confirms the successful transmission or a transmission error of a diagnostic response.
 *  This is the right time to perform any application state transitions.
 *
 * \param     idContext     Current context identifier which can be used to retrieve the relation
 *                          between request and confirmation.Within the confirmation, the Dcm_MsgContext
 *                          is no more available, so the idContext can be used to represent this relation.
 *            dcmRxPduId    DcmRxPduId on which the request was received. The source of the request can have
 *                          consequences for message processing.The idContext is also part of the Dcm_MsgContext.
 *            status        Status indication about confirmation (differentiate failure indication and normal
 *                          confirmation).
 * \return          none
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */


void DiagAdapt_Confirmation(Dcm_IdContextType idContext, PduIdType dcmRxPduId,Dcm_ConfirmationStatusType status)
{
	(void)(idContext);
	(void)(dcmRxPduId);
	if(DiagAdapt_State_s.CurrentActiveService_e == DIAGADAPT_CONFIRMATION)
	{
		if (status == DCM_RES_POS_OK)
		{
			if (DiagAdapt_reqFunction_pf != NULL_PTR)
			{
				/* Call Exec function, if set by the MEDC17 service */
				DiagAdapt_reqFunction_pf();

			}
		}
		/*
		 * With the call of this function, the execution of the service is complete.
		 * Reset the variable CurrentActiveService_e to DIAGADAPT_INI
		 */
		DiagAdapt_State_s.CurrentActiveService_e = DIAGADAPT_INI;

		/* Stop the scheduling */
		DiagAdapt_State_s.ScheduleActive_b = FALSE;
		/*
		 * Reset the Exec Function Request. This should be reset ie resepctive of whether exec function
		 * is executed or not
		 */
		DiagAdapt_reqFunction_pf = NULL_PTR;
	}
}




/**
 ***************************************************************************************************
 * DiagAdapt_ConfirmationRespPend
 *  This function confirms the successful transmission of waitpend response.
 *
 * \param     status        Status indication about confirmation (differentiate failure indication and normal
 *                          confirmation).
 * \return          none
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (DCM_FORCE_RESPPEND_ENABLED != DCM_CFG_OFF)
void DiagAdapt_ConfirmationRespPend(Dcm_ConfirmationStatusType status)
{
	/* This state confirms the successful transmission of waitpend response */
	if (status == DCM_RES_NEG_OK)
	{
		if (DiagAdapt_reqFunction_pf != NULL_PTR)
		{
			/* Call Exec function, if set by the MEDC17 service */
			DiagAdapt_reqFunction_pf();
		}
	}
	/*
	 * Reset the Exec Function Request. This should be reset ie resepctive of whether exec function
	 * is executed or not
	 */
	DiagAdapt_reqFunction_pf = NULL_PTR;
}
#endif /* #if (DCM_FORCE_RESPPEND_ENABLED != DCM_CFG_OFF) */


/**
 ***************************************************************************************************
 *	DiagAdapt_Confirmation_GeneralReject
 *  This function DiagAdapt will be invoked by Dcm when request is rejected due to maximum number of Wait Pending messages and this function
 *  will not be invoked from DcmAppl_Dcmconfirmation for correct results.
 *
 * \param     idContext     Current context identifier which can be used to retrieve the relation
 *                          between request and confirmation.Within the confirmation, the Dcm_MsgContext
 *                          is no more available, so the idContext can be used to represent this relation.
 *
 * \return          none
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void DiagAdapt_Confirmation_GeneralReject(Dcm_IdContextType idContext)
{
	(void)(idContext);

	/* Reset the DiagAdapt state machine */
	DiagAdapt_State_s.CurrentActiveService_e = DIAGADAPT_INI;

	/* Scheduling is made inactive */
	DiagAdapt_State_s.ScheduleActive_b = FALSE;

	/* Initialise Request function pointer to NULL */
	DiagAdapt_reqFunction_pf = NULL_PTR;
}


