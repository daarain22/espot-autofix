/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Deliveries\DGS_MDG1$
 * $Class_____:C$
 * $Name______:DcmDspUds_Seca_Appl$
 * $Variant___:0.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/

#include "DcmDspUds_Seca_Inf.h"
#include "rba_memlay.h"
#include "rba_EcuSecu.h"
#include "rba_BswSrv.h"
#include "dcmdspuds_seca_pkcs11.h"

#if ( (DCM_DSP_UDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF) )
#include "DcmDspUds_Seca_Priv.h"
#include "DcmDspUds_Seca_ApplPriv.h"

#include "Mcu.h"

#include "det.h"

#ifndef DCM_SECA_ID
#define DCM_SECA_ID             0xF0
#define idPK_u8                 0x1
#endif

/**
 * @ingroup DCM_TPL
 * Dcm_GetSeed :-\n
 * Request to application for provision of seed value.This template without the argument "OpStatus" is
 * used iff the api is synchronous.
 *
 *
 * @param[in] SecLevel_u8
 * @param[in] Seedlen_u8
 * @param[in] AccDataRecsize_u8
 * @param[in] SecurityAccessDataRecord
 * @param[out] Seed
 * @param[out]ErrorCode
 *
 * @retval          E_OK:       \n
 *                  E_NOT_OK:
 */

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmAppl_DcmGetSeed(VAR(Dcm_SecLevelType,AUTOMATIC) SecLevel_u8,
        VAR(uint8,AUTOMATIC) Seedlen_u8, VAR(uint8,AUTOMATIC) AccDataRecsize_u8,
        P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) SecurityAccessDataRecord,P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Seed,P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode)
{
    VAR(Std_ReturnType,AUTOMATIC) retGetSeed = E_NOT_OK; /* return type of this API */
    VAR(uint32, AUTOMATIC) SeedLenRet_u32;

    /* dummy code to remove compiler warning */
    PARAM_UNUSED(SecLevel_u8);
    PARAM_UNUSED(SecurityAccessDataRecord);
    PARAM_UNUSED(AccDataRecsize_u8);
    PARAM_UNUSED(ErrorCode);

    /* Optional: Check optional conditions on the AccDataRec here.*/
    /* calculate the seed: function may be edited different behaviour */
    retGetSeed =(uint8)DcmDspUDS_EcuSecu_SecuAccGenerateRandom(idPK_u8, Seed, (uint32) Seedlen_u8 , &SeedLenRet_u32);
    if (retGetSeed== RBA_ECUSECU_SECUACC_PENDING_E)
        {
        retGetSeed = DCM_E_PENDING;
        }
        else if (retGetSeed == RBA_ECUSECU_SECUACC_NOT_OK_E)
        {
            retGetSeed = DCM_E_COMPARE_KEY_FAILED;
        }
        else
        {
            retGetSeed = E_OK;
        }
    return (retGetSeed);
}

/**
 * @ingroup DCM_TPL
 * Dcm_CompareKey :-\n
 * Request to application for comparing key.This template without the argument "OpStatus" is
 * used iff the api is synchronous.The 'Key' to be compared is passed to the api.\n
 *
 * @param[in]  KeyLen
 * @param[in]  Key
 * @param[in]  OpStatus
 * @retval     E_NOT_OK\n
 *             E_OK \n
 *             E_COMPARE_KEY_FAILED\n
 */

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmAppl_DcmCompareKey(VAR(uint8,AUTOMATIC) KeyLen,
        P2VAR(uint8,AUTOMATIC,DCM_INTERN_CONST) Key)
{

    VAR(uint32,AUTOMATIC) retVerify;
    VAR(Std_ReturnType,AUTOMATIC) retCompare;

    retVerify = DcmDspUDS_EcuSecu_SecuAccVerify(idPK_u8, Key, (uint32) KeyLen);
    if (retVerify == RBA_ECUSECU_SECUACC_PENDING_E)
    {
        retCompare = DCM_E_PENDING;
    }
    else if (retVerify == RBA_ECUSECU_SECUACC_NOT_OK_E)
    {
        retCompare = DCM_E_COMPARE_KEY_FAILED;
    }
    else
    {
        retCompare = E_OK;
    }
    return (retCompare);
}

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
 *  @retval              DCM_E_OK         Seed is valid\n
 *                       DCM_E_SEED_NOK   Seed Invalid\n
 */
FUNC(Dcm_StatusType,DCM_APPL_CODE) DcmAppl_DcmCheckSeed(VAR(uint8,AUTOMATIC) SeedLen,
        P2CONST(uint8,AUTOMATIC,DCM_INTERN_CONST) Seed)
{
    VAR(uint8,AUTOMATIC) ret_val; /* Local varibale for return value */
    VAR(uint8,AUTOMATIC) ctIndex;

    ctIndex = 0; /* Initialisation */

    ret_val = E_OK; /* Initialisation */

    /* If Seed is not equal to 0x0000.. or 0xFFFF.. then Seed is a valid seed */
    if ((Seed[0] == 0x00) || (Seed[0] == 0xFF))
    {
        for (ctIndex = 1; ctIndex < SeedLen; ctIndex++)
        {
            if (Seed[ctIndex - 1] != Seed[ctIndex])
            {
                break;
            }
        }
    }

    if (ctIndex >= SeedLen)
    {
        ret_val = DCM_E_SEED_NOK; /* seed is invalid */
    }

    return (ret_val);
}

/**
 **************************************************************************************************
 * DcmAppl_DcmGetUpdatedDelayTime :
 *  Request to application to provide the updated delay time in microseconds.
 *  More Information (When the delay count is exceeded the delay timer should be started for
 *  the corresponding security level.If the delay count is exceeded this API is called with input
 *  parameter DelayTime (configured in SECA configuration) so that the application can change the
 *  Delay time if needed, depending on the number of times delay timer is activated.
 *  Ex: Delay Timer value for Security level 0x01 is 100ms, Delay count configured is 0x03
 *  If Number of attempts performed to unlock security level is 3 the delay timer should be started.
 *  Call the API DcmAppl_DcmGetUpdatedDelayTime(Delay Time) which can change the delay time value
 *  and returns the updated delay time (Delay Time * n) where n = 1,2,3 etc.)
 *  This API will return the same value sent to this function if the time is not changed by user
 *
 *
 * \param           DelayTimercount      Number of times delay timer is activated
 *                  DelayTime            Delay time (us) introduced after failed access attempts
 *
 * \retval          DelayTime            Updated Delay time or poweron delay time in microseconds
 *
 * \seealso
 *
 **************************************************************************************************
 */
FUNC(uint32,DCM_APPL_CODE) DcmAppl_DcmGetUpdatedDelayTime(VAR(uint8,AUTOMATIC) SecurityLevel,
        VAR(uint8,AUTOMATIC) Delaycount, VAR(uint32,AUTOMATIC) DelayTime)
{
    /* dummy code to remove compiler warning */
    PARAM_UNUSED(SecurityLevel);
    PARAM_UNUSED(Delaycount);

    return (DelayTime);
}

/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmSecaInvalidKey :-\n
 *  If the Key sent by the tester is invalid for a particular security level then
 *  this API is called with the index of the security table. This API will increment the delay
 *  counter, Lock counter and check if the Delay timer count exceeds the maximum value.
 *  If delay counter exceeds maximum value the Delay timer is started by resetting delay counter value.
 *  More information (Using the API DcmAppl_DcmCompareKey the check for the validity of the key sent
 *  from the tester will be performed for the KEY request.If the key sent from the tester is invalid (DcmAppl_DcmCompareKey  returns
 *  DCM_E_COMPARE_KEY_FAILED)  then the notification is given to application to perform any  operations if required.\n
 *
 *  If the all the updations from application is completed ,then the function should return E_OK;if something is in
 *  progress it should return DCM_E_PENDING.The function should be aware about the return value for the previous call because in
 *  case of DCM_E_PENDING ,DCM will call the function repeatedly  for the same security level until it gets E_OK/E_NOT_OK.\n
 *
 *  Ex: Tester Sends the key request and DcmAppl_DcmCompareKey returns DCM_E_COMPARE_KEY_FAILED.
 *  Notification is given to application that the key is invalid (DcmAppl_DcmSecaInValidKey).)
 *
 *
 * @param[in]           SecTabIdx        Index of the Security Table in configuration(Security level).\n
 *
 * @retval              Std_ReturnType \n
 *                                 E_OK  All the operations are done.\n
 *                                 E_NOT_OK  some operations  didn't happen properly.\n
 *                                 DCM_E_PENDING Some operations are in progress.\n
 *
 */

FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmSecaInvalidKey(VAR(uint8,AUTOMATIC) SecTabIdx)
{
    /* dummy code to remove compiler warning */
    PARAM_UNUSED(SecTabIdx);

    return (E_OK);
}

/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmSecaValidKey :-\n
 *  If the Key sent by the tester is valid this API called with the index of the
 *  security table which contains the security level for which key was sent.
 *  This API will reset the delay counter, Lock counter and the Delay timer count.
 *  More Information: (Using the API DcmAppl_DcmCompareKey the check for the validity of the
 *  key sent from the tester will be performed for the KEY request.
 *  If the key sent from the tester is valid (DcmAppl_DcmCompareKey  returns DCM_E_OK) then
 *  the notification is given to application to perform any operations if required.
 *  If the all the operations from application is completed ,then the function should return E_OK;if something is in
 *  progress it should return DCM_E_PENDING.The function should be aware about the return value for the previous call because in
 *  case of DCM_E_PENDING ,DCM will call the function repeatedly  for the same security level until it gets E_OK/E_NOT_OK.
 *
 *  Ex: Tester Sends the key request and DcmAppl_DcmCompareKey returns DCM_E_OK.
 *  Notification is given to application that the key is valid (DcmAppl_DcmSecaValidKey)).
 *
 *
 * @param[in]           SecTabIdx   Index of the Security Table in configuration(Security level).\n
 *
 * @retval              Std_ReturnType  \n
 *                                 E_OK  All the operations are done.\n
 *                                 E_NOT_OK  Some operations  didn't happen properly.\n
 *                                 DCM_E_PENDING Some operations are in progress.\n
 *
 */

FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmSecaValidKey(VAR(uint8,AUTOMATIC) SecTabIdx)
{
    /* dummy code to remove compiler warning */
    (void) (SecTabIdx);

    return (E_OK);
}

/**
 * @ingroup DCM_TPL
 *  DcmAppl_DcmSecurityLevelLocked:-For each security level the number of unsuccessful attempts after which the
 *  security level is locked will be configured (Lock Count).If this Lock count is reached, the corresponding
 *  security level will be locked and a notification is given to application is given using this API.
 *  Integrator can perform required operations based on the notification.
 *
 *  Ex: Lock count configured for Security Level 0x01 is 0x02.
 *  Tester sends to ECU, 2 key request with invalid Key. ECU sees that the number of attempts has
 *  been reached and locks the security level.
 *  A notification will be given to application using the API DcmAppl_DcmSecurityLevelLocked.
 *
 * @param           SecTabIdx    Index of the Security Table in configuration(Security level)\n
 *
 * @retval          None
 *
 */

FUNC(void,DCM_APPL_CODE) DcmAppl_DcmSecurityLevelLocked(VAR(uint8,AUTOMATIC) SecTabIdx)
{
    /* dummy code to remove compiler warning */
    PARAM_UNUSED(SecTabIdx);

    return;
}

/**
 *  @ingroup DCM_TPL
 *  DcmAppl_StoreDelayCount :-\n
 *  This API stores the delay count value sent as input parameter in NVM (Non volatile memory).
 *  The storage of the delay count value has to be done with reference to the Security level sent.
 *  This function should return  Std_ReturnType based on the NVM updation ;ie,if the NVM updation is complete
 *  it should send E_OK ;if the NVM update is in progress it should return DCM_E_PENDING.If the function
 *  returns DCM_E_PENDING, then in the coming rasters DCM will call the function with the same SecurityLevel
 *  and DelayCount_u8  untill it gets E_OK/E_NOT_OK.So the api should  know the return value for the
 *  previous call to this function.
 *
 * @param[in]                 DelayCount_u8    Delay Count value
 * @param[in]                 SecurityLevel    Security Level
 *
 * @retval                    Std_ReturnType
 *                              E_OK           NVM is updation is done.\n
 *                              E_NOT_OK       NVM is updation didn't happen properly. \n
 *                              DCM_E_PENDING  Nvm updation is in progress.\n (
 *
 */

FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_StoreDelayCount(VAR(Dcm_SecLevelType,AUTOMATIC) SecurityLevel,
        VAR(uint8,AUTOMATIC) DelayCount_u8)
{
    /* dummy code to remove compiler warning */
    (void) (SecurityLevel);
    (void) (DelayCount_u8);
    return (E_OK);
}



#endif /*(DCM_DSP_UDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF)*/
