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

#ifndef CBVERIFYECUSECU_H_
#define CBVERIFYECUSECU_H_

#include "cbverify.h"
#include "flashconfig.h"

#if (FLASHCONFIG_TPROT_FIREWALL_IS_ENABLED)
/*
 * The interface to configure for the EcuSecu (HSM) Verification
 */
extern CBVerify_Verify_t CBVerifyEcuSecu;

void CBVerifyEcuSecu_ini(void);
void CBVerifyEcuSecu_reini(void);
void CBVerifyEcuSecu_proc(void);


typedef enum
{
  CBVERIFYECUSECU_OK,
  CBVERIFYECUSECU_PENDING,
  CBVERIFYECUSECU_ERROR
} CBVerifyEcuSecu_Retval_t;
/* Interface for the CBFlashTypeFls. Used to pass the HSM relevant information */

typedef enum
{
  CBVERIFYECUSECU_HSM_IN_RAM,
  CBVERIFYECUSECU_HSM_IN_FLASH,
  CBVERIFYECUSECU_HSM_IN_TRANS_TO_RAM,
  CBVERIFYECUSECU_HSM_IN_TRANS_TO_FLASH,
  CBVERIFYECUSECU_HSM_NOT_SUPPORTED
} CBVerifyEcuSecu_HSM_Status_t;
CBVerifyEcuSecu_HSM_Status_t CBVerifyEcuSecu_getHSMStatus(void);
CBVerifyEcuSecu_Retval_t CBVerifyEcuSecu_BlockStart(uint32 start, uint32 length);
CBVerifyEcuSecu_Retval_t CBVerifyEcuSecu_DataListener(uint8* data, uint32 length);
CBVerifyEcuSecu_Retval_t CBVerifyEcuSecu_BlockEnd(void);

#endif

#endif /* CBVERIFYECUSECU_H_ */
