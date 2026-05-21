/* BASDKey_start */
/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Dcm$
 * $Class_____:C_TPL$
 * $Name______:DcmAppl_UserSubServiceModeRuleService$
 * $Variant___:AR40.8.0.0$
 * $Revision__:2$
 **********************************************************************************************************************
 </BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
/*TESTCODE-START
 #include "DcmTest.h"
 TESTCODE-END*/

/**
 * @ingroup DCM_TPL
 * DcmAppl_UserSubServiceModeRuleService :-\n
 * Function to do specific checks on the subfunction parameter before processing the service.The ErrorCode parameter(Nrc_u8) needs to be updated by the application in case of failed checks.
 *
 * @param[in]     Sid_u8 : Service Id under process
 * @param[in]	  Subfunc_u8 : Subfunction of the service under process
 * @param[out]    Nrc_u8 : NRC to be set by the application
 * @retval        Std_ReturnType
 *                E_OK   : SubService specific checks passed successfully \n
 *	              E_NOT_OK  : SubService specific checks failed\n
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_UserSubServiceModeRuleService(P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) Nrc_u8, VAR(uint8,AUTOMATIC) Sid_u8,VAR(uint8,AUTOMATIC) Subfunc_u8)
        {
            VAR(Std_ReturnType,AUTOMATIC) retVal_u8 = E_OK;
            *Nrc_u8 = 0x00;

            /* Read Service 0x19 is while Engine is running */
            /* Check that engine speed is greater than zero */
            if ((Sid_u8 == (uint8)0x19) && (Subfunc_u8 == (uint8)0x1))
            {
                if (Epm_nEng > 0)
                {
                    retVal_u8 = E_OK;
                }
                else
                {
                    retVal_u8 = E_NOT_OK;
                    *Nrc_u8 = DCM_E_CONDITIONSNOTCORRECT;
                }

            }

            /* Jump to programming session is only allowed when engine speed is zero*/
            /* Check that engine speed is equal to zero */
            if ((Sid_u8 == (uint8)0x10) && (Subfunc_u8 == (uint8)0x2))
            {
                if (Epm_nEng == 0)
                {
                    retVal_u8 = E_OK;
                }
                else
                {
                    retVal_u8 = E_NOT_OK;
                    *Nrc_u8 = DCM_E_CONDITIONSNOTCORRECT;
                }

            }

            return (retVal_u8);
        }
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

