/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef _RBA_MEMLAY_PRV_CFG_H
#define _RBA_MEMLAY_PRV_CFG_H


#include "main.h"
#include "rba_Dme.h"
#define RBA_MEMLAY_START_SEC_LABEL_ONLY
#include "rba_MemLay_MemMap.h"
extern uint32 __SYSRAM_START[];
extern uint32 __SYSRAM_SIZE[];
extern uint32 __PRAM0_START[];
extern uint32 __PRAM0_SIZE[];
extern uint32 __PRAM1_START[];
extern uint32 __PRAM1_SIZE[];
extern uint32 __PRAM2_START[];
extern uint32 __PRAM2_SIZE[];
extern uint32 __RAM2_START[];
extern uint32 __RAM2_SIZE[];
extern uint32 __RAM1_START[];
extern uint32 __RAM1_SIZE[];
extern uint32 __RAM_PORST_CLRD_START[];
extern uint32 __PORSTRAM_SIZE[];
extern uint32 __INITVAR0_SDATA_FLASH_START[];
extern uint32 __INITVAR0_SDATA_START[];
extern uint32 __INITVAR_SDATA_REINI_VAR0_SIZE[];
extern uint32 __INITVAR1_SDATA_FLASH_START[];
extern uint32 __INITVAR1_SDATA_START[];
extern uint32 __INITVAR_SDATA_REINI_VAR1_SIZE[];
extern uint32 __INITVAR2_SDATA_FLASH_START[];
extern uint32 __INITVAR2_SDATA_START[];
extern uint32 __INITVAR_SDATA_REINI_VAR2_SIZE[];
extern uint32 __INITVAR0_DATA_FLASH_START[];
extern uint32 __INITVAR0_DATA_START[];
extern uint32 __INITVAR0_DATA_REINI_VAR0_SIZE[];
extern uint32 __INITVAR1_DATA_FLASH_START[];
extern uint32 __INITVAR1_DATA_START[];
extern uint32 __INITVAR1_DATA_REINI_VAR1_SIZE[];
extern uint32 __INITVAR2_DATA_FLASH_START[];
extern uint32 __INITVAR2_DATA_START[];
extern uint32 __INITVAR2_DATA_REINI_VAR2_SIZE[];
extern uint32 __INITVARSYS_DATA_FLASH_START[];
extern uint32 __INITVARSYS_DATA_START[];
extern uint32 __INITVARSYS_DATA_REINI_VARSYS_SIZE[];
extern uint32 __INITVAR0_ZDATA_FLASH_START[];
extern uint32 __INITVAR0_ZDATA_START[];
extern uint32 __INITVAR_ZDATA_REINI_VAR0_SIZE[];
extern uint32 __INITVAR1_ZDATA_FLASH_START[];
extern uint32 __INITVAR1_ZDATA_START[];
extern uint32 __INITVAR_ZDATA_REINI_VAR1_SIZE[];
extern uint32 __INITVAR2_ZDATA_FLASH_START[];
extern uint32 __INITVAR2_ZDATA_START[];
extern uint32 __INITVAR_ZDATA_REINI_VAR2_SIZE[];
extern uint32 __REINI_SBSS_VAR0_START[];
extern uint32 __REINI_SBSS_VAR0_SIZE[];
extern uint32 __REINI_BSS_VAR0_START[];
extern uint32 __REINI_BSS_VAR0_SIZE[];
extern uint32 __REINI_SBSS_VAR1_START[];
extern uint32 __REINI_SBSS_VAR1_SIZE[];
extern uint32 __REINI_BSS_VAR1_START[];
extern uint32 __REINI_BSS_VAR1_SIZE[];
extern uint32 __REINI_SBSS_VAR2_START[];
extern uint32 __REINI_SBSS_VAR2_SIZE[];
extern uint32 __REINI_BSS_VAR2_START[];
extern uint32 __REINI_BSS_VAR2_SIZE[];
extern uint32 __REINI_BSS_VARSYS_START[];
extern uint32 __REINI_BSS_VARSYS_SIZE[];
extern uint32 __REINI_ZBSS_VAR0_START[];
extern uint32 __REINI_ZBSS_VAR0_SIZE[];
extern uint32 __REINI_ZBSS_VAR1_START[];
extern uint32 __REINI_ZBSS_VAR1_SIZE[];
extern uint32 __REINI_ZBSS_VAR2_START[];
extern uint32 __REINI_ZBSS_VAR2_SIZE[];
extern uint32 __INITVAR0_SDATA_SIZE[];
extern uint32 __INITVAR1_SDATA_SIZE[];
extern uint32 __INITVAR2_SDATA_SIZE[];
extern uint32 __INITVAR0_DATA_SIZE[];
extern uint32 __INITVARSYS_DATA_SIZE[];
extern uint32 __INITVAR1_DATA_SIZE[];
extern uint32 __INITVAR2_DATA_SIZE[];
extern uint32 __INITVAR0_ZDATA_SIZE[];
extern uint32 __INITVAR1_ZDATA_SIZE[];
extern uint32 __INITVAR2_ZDATA_SIZE[];
extern uint32 __PRAM_FNC_0_FLASH_START[];
extern uint32 __PRAM_FNC_0_START[];
extern uint32 __PRAM_FNC_0_SIZE[];
extern uint32 __PRAM_FNC_ALL_FLASH_START[];
extern uint32 __PRAM_FNC_ALL_SIZE[];
extern uint32 __PRAM_FNC_1_FLASH_START[];
extern uint32 __PRAM_FNC_1_START[];
extern uint32 __PRAM_FNC_1_SIZE[];
extern uint32 __PRAM_FNC_2_FLASH_START[];
extern uint32 __PRAM_FNC_2_START[];
extern uint32 __PRAM_FNC_2_SIZE[];
extern uint32 __INITDMA_DATA_FLASH_START[];
extern uint32 __DMA_INIT_BUFFER_START[];
extern uint32 __INITDMA_DATA_SIZE[];
extern uint32 __RAM0_START[];
extern uint32 __RAM0_SIZE[];
extern uint32 __PROTSYSRAM_START[];
extern uint32 __PROTSYSRAM_SIZE[];
extern uint32 __PROTRAM0_START[];
extern uint32 __PROTRAM0_SIZE[];
extern uint32 __PROTRAM1_START[];
extern uint32 __PROTRAM1_SIZE[];
extern uint32 __PROTRAM2_START[];
extern uint32 __PROTRAM2_SIZE[];
extern uint32 __PRAM0_FREE_START[];
extern uint32 __PRAM0_FREE_SIZE[];
extern uint32 __PRAM1_FREE_START[];
extern uint32 __PRAM1_FREE_SIZE[];
extern uint32 __PRAM2_FREE_START[];
extern uint32 __PRAM2_FREE_SIZE[];
extern uint32 __SYSRAM_FREE_START[];
extern uint32 __SYSRAM_FREE_SIZE[];
extern uint32 __RAM0_FREE_START[];
extern uint32 __RAM0_FREE_SIZE[];
extern uint32 __RAM1_FREE_START[];
extern uint32 __RAM1_FREE_SIZE[];
extern uint32 __RAM2_FREE_START[];
extern uint32 __RAM2_FREE_SIZE[];
#define RBA_MEMLAY_STOP_SEC_LABEL_ONLY
#include "rba_MemLay_MemMap.h"

#endif

