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

#ifndef CBFLASHTYPEFLS_DEBUG_H_
#define CBFLASHTYPEFLS_DEBUG_H_
#include "Std_Types.h"
#include "rba_cbconf.h"

typedef enum
{
  DEBUG_NOTUSED,
  DEBUG_ERASE_TRIGGERTORAM_DONE,
  DEBUG_ERASE_TRIGGERTORAM_FAILED,
  DEBUG_ERASE_HSMTORAM_POLL_SUCCESS,
  DEBUG_ERASE_START_DONE,
  DEBUG_ERASE_HSMTORAM_POLL_PENDING,
  DEBUG_ERASE_HSMTORAM_POLL_FAILED,
  DEBUG_ERASE_START_COMMAND,
  DEBUG_ERASE_START_ERROR,
  DEBUG_ERASE_DO,
  DEBUG_ERASE_DO_WRONG_STATE,
  DEBUG_ERASE_DO_HSMTOFLASH_TRIGGER_SUCCESS,
  DEBUG_ERASE_DO_HSMTOFLASH_TRIGGER_ERROR,
  DEBUG_ERASE_DO_HSMTOFLASH_POLL_SUCCESS,
  DEBUG_ERASE_DO_HSMTOFLASH_POLL_ERROR,
  DEBUG_ERASE_DO_HSMTOFLASH_POLL_PENDING,
  DEBUG_ERASE_DO_SUCCESS,

  DEBUG_PROG_START,
  DEBUG_PROG_DO,
  DEBUG_PROG_END,
  DEBUG_INNERPROG_START,
  DEBUG_INNERPROG_DO,
  DEBUG_CALLBACK_CALLED_UNEXPECTED,
  DEBUG_ERRORCALLBACK_CALLED_UNEXPECTED,
  DEBUG_ERRORCALLBACK_PROGERROR,
  DEBUG_ERRORCALLBACK_ERASEERROR,

  DEBUG_CBVERIFYECUSECU_TORAM_TRIGGER,
  DEBUG_CBVERIFYECUSECU_TORAM_SUCCESS,
  DEBUG_CBVERIFYECUSECU_TORAM_ERROR,
  DEBUG_CBVERIFYECUSECU_TOFLASH_TRIGGER,
  DEBUG_CBVERIFYECUSECU_TOFLASH_SUCCESS,
  DEBUG_CBVERIFYECUSECU_TOFLASH_ERROR,




  DEBUG_CBVerifyEcuSecu_ValidateDo_EVALUATED_ERRORNESS,
  DEBUG_CBVerifyEcuSecu_ValidateDo_EVALUATED_SUCCESFULLY,
  DEBUG_CBVerifyEcuSecu_ValidateStart_ERROR,
  DEBUG_CBVerifyEcuSecu_ValidateStart_CBVERIFYECUSECU_EVALUATE,
  DEBUG_CBVerifyEcuSecu_ValidateStart_CBVERIFYECUSECU_EVALUATE_inactive_block,

  DEBUG_CBVerifyEcuSecu_ValidateDo_EVALUATE,

  DEBUG_SECUFLASHUPDATEERROR,
  DEBUG_SECUFLASHUPDATEPENDING,
  DEBUG_SECUFLASHINIT,
  DEBUG_SECUFLASHINITPENDING,
  DEBUG_SECUFLASHINITERROR,
  DEBUG_SECUFLASHFINAL,
  DEBUG_SECUFLASHFINALERROR,
  DEBUG_SECUFLASHFINALERROR_BUT_APPLICATIONMODE,
  DEBUG_SECUFLASHUPDATE,

  DEBUG_SECUFLASH_DECRYPT_RAMMODE_1,
  DEBUG_SECUFLASH_DECRYPT_RAMMODE_2,
  DEBUG_SECUFLASH_DECRYPT_RAMMODE_3,

  DEBUG_SECUFLASH_DECRYPT_FLASH_1,
  DEBUG_SECUFLASH_DECRYPT_FLASH_2,
  DEBUG_SECUFLASH_DECRYPT_FLASH_3



} CBFlashTypeFls_funcNameType;


extern void CBFlashTypeFls_DEBUG_INFO(CBFlashTypeFls_funcNameType funcName, uint32 param1, uint32 param2);


#endif /* CBFLASHTYPEFLS_DEBUG_H_ */
