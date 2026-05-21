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
* $Name______:DcmAppl_DcmReadDataNRC$
* $Variant___:AR40.7.0.0$
* $Revision__:4$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Rdbi_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/

#if ( (DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF))

#define DCM_START_SEC_VAR_NO_INIT_8
#include "Dcm_Cfg_MemMap.h"

static Dcm_NegativeResponseCodeType rememberedNegRespCode;

#define DCM_STOP_SEC_VAR_NO_INIT_8
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**
 *  @ingroup DCM_TPL
 *  DcmDspUDS_DID_RememberNRC :-\n
 *  Read data functions of DIDs may call this function to set a negative response code. In case they return E_NOT_OK
 *  the DcmDspUDS_RDBI service (and all other depended) will take this as a negative response for the further
 *  processing.
 *  @param[in]    ErrorCode     : NRC to be returned on for the current ReadDataFunction
 */
extern void DcmDspUDS_DID_RememberNRC(VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) ErrorCode);
void DcmDspUDS_DID_RememberNRC(VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) ErrorCode)
{
  rememberedNegRespCode = ErrorCode;
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmReadDataNRC :-\n
 * ReadData function has returned E_NOT_OK, Invoke the DcmAppl_DcmReadDataNRC to obtain the NRC from the application.
 *
 * @param[in]     Did : DID for which readdata has returned E_NOT_OK
 * @param[in]     DidSignalPosn : Signalposition within the DID whose readdata function has returned E_NOT_OK
 * @param[out]    ErrorCode     : NRC to be set by the application
 * @retval        Std_ReturnType,
 *                E_OK      : The application has set the NRC successfully\n
 *                E_NOT_OK  : The application has not set the NRC successfully\n
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmReadDataNRC(VAR(uint16,AUTOMATIC) Did, VAR(uint32,AUTOMATIC) DidSignalPosn, P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode)
{
    PARAM_UNUSED(DidSignalPosn);
    PARAM_UNUSED(Did);
    *ErrorCode=rememberedNegRespCode;
    /* Reset the NRC to get the same behavior like before without DcmAppl_DcmReadDataNRC () -> GENERALREJECT*/
    rememberedNegRespCode = 0x0;
    return (E_OK);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

