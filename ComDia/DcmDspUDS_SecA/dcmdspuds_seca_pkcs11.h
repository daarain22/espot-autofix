/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef DCMDSPUDS_SECA_PKCS11_H_
#define DCMDSPUDS_SECA_PKCS11_H_

#include "rba_EcuSecu.h"

#define DCMDSPUDS_SECA_DET_SUPPORT_ENABLED 1


#define DCMDSPUDS_SECA_MODULE_ID 0xF101
#define DCMDSPUDS_SECA_INSTANCE_ID 0x00
#define DCMDSPUDS_SECA_HSM_INTERFACE 0x00
#define DCM_HSM_NOT_FOUND 0x01
#define DCM_HSM_MEMORY_NOT_UNLOCKED 0x02

/*Service handler uses below mentioned DET API interface function to report the development error to DET Module */
#if (DCMDSPUDS_SECA_DET_SUPPORT_ENABLED != 0)
#include "det.h"
#define     DCMDSPUDS_SECA_DET_ERROR(DCM_ApiId, DCM_ErrorId) PARAM_UNUSED(Det_ReportError(DCMDSPUDS_SECA_MODULE_ID, DCMDSPUDS_SECA_INSTANCE_ID, DCM_ApiId, DCM_ErrorId));
#else
#define     DCMDSPUDS_SECA_DET_ERROR(DCM_ApiId, DCM_ErrorId)
#endif

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
 */
typedef struct
{
  uint16 ContentIdentifier;
  void (*fPtr)(void);
} functionPointer_t;




/* Init function to be called before any other of the following functions can be used. */
void DcmDspUDS_SecA_HSM_Ini(void);
RBA_ECUSECU_CK_RV DcmDspUDS_SecA_PKCS11_Initialize(RBA_ECUSECU_CK_VOID_PTR pInitArgs_pv);
uint32 DcmDspUDS_EcuSecu_SecuAccGenerateRandom(uint8 idPK_u8, uint8* xSeed_pu8, uint32 numSeedMaxLength_u32, uint32* numSeedLength_pu32);
uint32 DcmDspUDS_EcuSecu_SecuAccVerify(uint8 idPK_u8, uint8* xxKey_pu8, uint32 numKeyLength_u32);


#endif /* DCMDSPUDS_SECA_PKCS11_H_ */
