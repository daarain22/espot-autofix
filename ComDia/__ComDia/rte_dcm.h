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
* $Class_____:H_TPL$
* $Name______:Rte_Dcm$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#ifndef RTE_DCM_H
#define RTE_DCM_H
#include "Rte_Dcm_Type.h"

/* In case RTE support is enabled in DCM the the user should not consider this file */
/* Rte_Dcm.h generated from RTEGEN should replace this file. If projects required to use this file,uncomment the extern declaration and then use it. */
/**
 * @ingroup DCMCORE_DSLDSD_AUTOSAR
 * Dcm_GetSecurityLevel : API to get the active security level
 * @param[in]           None
 * @retval          active security
 */
//extern FUNC(Std_ReturnType,DCM_CODE) Dcm_GetSecurityLevel (CONSTP2VAR(Dcm_SecLevelType, AUTOMATIC, DCM_APPL_DATA) SecLevel);
/**
 * @ingroup DCMCORE_DSLDSD_AUTOSAR
 * Dcm_GetActiveProtocol : API to get the active protocol id
 * @param[in]           ActiveProtocol: Address of global variable Passed by the appl.
 * @retval          None
 */
//extern FUNC(Std_ReturnType,DCM_CODE) Dcm_GetActiveProtocol(CONSTP2VAR(Dcm_ProtocolType, AUTOMATIC, DCM_APPL_DATA) ActiveProtocol);
/**
 * @ingroup DCMCORE_DSLDSD_AUTOSAR
 * Dcm_GetSecurityLevel : API to get the active session id
 * @param[in]           SesCtrlType
 * @retval          active session id
 */
//extern FUNC(Std_ReturnType,DCM_CODE) Dcm_GetSesCtrlType(CONSTP2VAR(Dcm_SesCtrlType, AUTOMATIC, DCM_APPL_DATA)  SesCtrlType);

#if ((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF) && ((DCM_CFG_RTE_VERSION_USED != DCM_PRV_AR_3_2_1) && (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4)))
/**
* @ingroup DCMCORE_DSLDSD_AUTOSAR
*  Dcm_ResetToDefaultSession: The call to this function allows the application to reset the current session to
*  Default Session.
*  @param                   : None
*  @retval                  : E_OK
*/
//extern FUNC(Std_ReturnType,DCM_CODE) Dcm_ResetToDefaultSession(void);
#endif

/**
* @ingroup DCMCORE_DSLDSD_AUTOSAR
*  Dcm_TriggerOnEvent: The call to this function allows to trigger an event linked to a ResponseOnEvent request.
*  On the function call, the DCM will execute the associated service. This function
*  shall be called only if the associated event has been activated through a xxx_ActivateEvent() call.
*
*  @param                   : RoeEventId
*  @retval                  : E_OK
*/
//extern FUNC(Std_ReturnType,DCM_CODE) Dcm_TriggerOnEvent( uint8 RoeEventId );



#endif /* RTE_DCM_H */

