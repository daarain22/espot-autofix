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
* $Class_____:H$
* $Name______:Dcm_Export$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCM_EXPORT_H
#define _DCM_EXPORT_H

/**************************************************************************************************/
/* Included  header files                                                                         */
/**************************************************************************************************/
#define DCM_START_SEC_CODE
#include "Dcm_Cfg_MemMap.h"

#if(DCM_CFG_DIAGADAPT_SUPPORT_ENABLED!=DCM_CFG_OFF)
/*
 ***************************************************************************************************
 *    Function prototypes                                                                          */
/**************************************************************************************************/
/**
 * @ingroup DCMCORE_DSLDSD_AUTOSAR
 * Dcm_GetActiveProtocol :API to get the active protocol id
 * @param[in]            :ActiveProtocol: Address of global variable Passed by the appl.
 * @retval               :E_OK:If the protocol is active
 * @retval               :E_NOT_OK:If the protocol is  not active
 */
/*MR12 RULE 8.5 VIOLATION: This extern declaration is  required for diagAdapt support */
extern FUNC(Std_ReturnType, Dcm_CODE) Dcm_GetActiveProtocol(CONSTP2VAR(Dcm_ProtocolType, AUTOMATIC, RTE_APPL_DATA) ActiveProtocol);
/**
 * @ingroup DCMCORE_DSLDSD_AUTOSAR
 * Dcm_GetSecurityLevel : API to get the active session id
 * @param[in]           :SesCtrlType: Address of global variable Passed by the appl.
 * @retval              : E_OK
 */
/*MR12 RULE 8.5 VIOLATION: This extern declaration is  required for diagAdapt support */
extern FUNC(Std_ReturnType, Dcm_CODE) Dcm_GetSesCtrlType(CONSTP2VAR(Dcm_SesCtrlType, AUTOMATIC, RTE_APPL_DATA) SesCtrlType);
/**
 * @ingroup DCMCORE_DSLDSD_AUTOSAR
 * Dcm_GetSecurityLevel : API to get the active security level
 * @param[in]           :SecLevel: Address of global variable Passed by the appl.
 * @retval              :E_OK
 */
/*MR12 RULE 8.5 VIOLATION: This extern declaration is  required for diagAdapt support */
extern FUNC(Std_ReturnType, Dcm_CODE) Dcm_GetSecurityLevel(CONSTP2VAR(Dcm_SecLevelType, AUTOMATIC, RTE_APPL_DATA) SecLevel);


/**
* @ingroup DCMCORE_DSLDSD_AUTOSAR
*  Dcm_ResetToDefaultSession: The call to this function allows the application to reset the current session to
*  Default Session.
*  @param                   : None
*  @retval                  : E_OK - The request for resetting the session to default session is accepted.The session transition will be processed in the next Dcm main function
*                             E_NOT_OK - If Dcm is not free and processing some other request.The application has to call the service again in this case to Reset the session to Default
*/
/* MR12 RULE 8.5 VIOLATION:This is required for providing Dcm_ResetToDefaultSession declaration to DiagAdapt RTE AR4.0 enabled configuration */
extern FUNC(Std_ReturnType, Dcm_CODE) Dcm_ResetToDefaultSession(void);

#endif
#define DCM_STOP_SEC_CODE
#include "Dcm_Cfg_MemMap.h"
#endif
/* DCM_EXPORT_H_ */
/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 0     24.04.2015 PJR4KOR
*   CSCRM00364395
* 
* AR40.9.0.0; 1     06.01.2015 MER3KOR
*   CSCRM00741196
* 
* AR40.9.0.0; 0     16.10.2014 MER3KOR
*   CSCRM00719317
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */

