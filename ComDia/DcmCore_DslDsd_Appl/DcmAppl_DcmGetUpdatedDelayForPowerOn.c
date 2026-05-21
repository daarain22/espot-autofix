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
* $Name______:DcmAppl_DcmGetUpdatedDelayForPowerOn$
* $Variant___:AR40.9.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Seca_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF) )


/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmGetUpdatedDelayForPowerOn :\n
 *  Providing the means to the application to change the power On delay for security access service on COLD start.\n
 *  More Information :-(The user can change the power on Delay for the particular security level during the power on Init.
 *  Failed attempt count before the reset is restored from NVM(application) and passed as an input parameter to this appl funtion.
 *  The user can refer to this failed attempt count and accordingly return the delay for power ON.
 *
 *  If the user does not want to change the power on Delay at this point, then no need to change the appl function as the input value DelayTime is returned by default from this appl function.
 *  DelayTime is the configured power on delay for the particular security level. Hence the configured delay shall be retained in Dcm if this appl function is not modified by the user )
 *
 * @param[in]           SecurityLevel        Security level for which the updated power on delay is requested.
 * @param[in]           Delaycount           Failed attempt count restored from NVM
 * @param[in]           DelayTime            configured power on Delay time in (milliseconds) for that security level
 *
 * @retval              DelayTime            Updated power on delay time in milliseconds
 *
 */
 #define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

FUNC(uint32,DCM_APPL_CODE) DcmAppl_DcmGetUpdatedDelayForPowerOn(
                                                            VAR(uint8,AUTOMATIC) SecurityLevel,
                                                            VAR(uint8,AUTOMATIC) Delaycount,
                                                            VAR(uint32,AUTOMATIC) DelayTime
                                                                )
{
    /* dummy code to remove compiler warning */
    PARAM_UNUSED(SecurityLevel);
    PARAM_UNUSED(Delaycount);
    /*TESTCODE-START
    DelayTime = DcmTest_DcmAppl_DcmGetUpdatedDelayForPowerOn(SecurityLevel,Delaycount,DelayTime);
    TESTCODE-END*/
    return (DelayTime);
}


#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /*(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF)*/
