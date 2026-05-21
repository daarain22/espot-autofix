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
* $Name______:DcmAppl_DcmCheckSeed$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Seca_Inf.h"

#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF) )




/**
 *  @ingroup DCM_TPL
 *  DcmAppl_DcmCheckSeed :
 *  Request to application for validation of seed value.This function checks whether the seed passed is Valid or not.\n
 *  ( More Information:- The API DcmAppl_DcmGetSeed() gives the seed from the application.\n
 *  To validate whether the seed sent by the application is valid or not this API is called again with the seed sent from the application as the input.)\n
 *
 *
 *  @param[in]           SeedLen         Seed length as configured for access type\n
 *  @param[in]           Seed            Pointer for provided seed\n
 *
 *  @retval              Dcm_StatusType  DCM_E_OK         Seed is valid\n
 *                                       DCM_E_SEED_NOK   Seed Invalid\n
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Dcm_StatusType,DCM_APPL_CODE) DcmAppl_DcmCheckSeed(
                                                    VAR(uint8,AUTOMATIC) SeedLen,
                                                    P2CONST(uint8,AUTOMATIC,DCM_INTERN_CONST) Seed
                                                  )
{
    VAR(uint8,AUTOMATIC) ret_val;    /* Local varibale for return value */
    VAR(uint8,AUTOMATIC) ctIndex;

    ctIndex = 0;   /* Initialisation */

    ret_val = E_OK;   /* Initialisation */

    /* If Seed is not equal to 0x0000.. or 0xFFFF.. then Seed is a valid seed */
    if((Seed[0] == 0x00) || (Seed[0] == 0xFF))
    {
        for(ctIndex = 1; ctIndex < SeedLen; ctIndex++)
        {
            if(Seed[ctIndex-1] != Seed[ctIndex])
            {
                break;
            }
        }
    }

    if(ctIndex >= SeedLen)
    {
        ret_val = DCM_E_SEED_NOK; /* seed is invalid */
    }

    return (ret_val);
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif /*(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF)*/
