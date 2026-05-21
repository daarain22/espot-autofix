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

#include "Eep.h"
#include "rba_EepAdaptDGS_Prv.h"
#include "Fee.h"
#include "reset.h"

#if (EEP_ADAPTER_USED == 1)
#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_8
#include "rba_EepAdaptDGS_MemMap.h"
    uint8 Eep_OrderStat_u8;
    /* Statemachine of post-/predrive saving, initvalue = EEP_POSTDRV_INI = 0 */
    uint8   Eep_stPostDrv;
    /* the variable Eep_StoreAllBlocks_u8 is used to controll the behaviout of function Eep_StoreEepram.
     * It is possible to store all blocks, independent if they have a write back moment or not, or only
     * blocks with a configured writeback moment. */
    uint8   Eep_StoreAllBlocks_u8;  /* initialization value is EEP_STORE_ALL_BLOCKS = 0 */
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_8
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"
    /* Global variables of layer EEP */
    /* MISRA RULE 8.5 VIOLATION: This is no function declaration but a variable only with an external linkage */
    Eep_GlobVars_t Eep_GlobVars_s;
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"

/* Marker to check validity of EEPRAM --> Has to be put to PROTRAM
 * The variable will be set to 0 by RAM-Test if the ProtRAM has to be cleared. In function
 * Eep_EepRamIni it is checked if the variable is 0. In this case Eepram has to be restored. */
#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"
    volatile Eep_EepRamInit_t Eep_EepRamInit_e;
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_CALIB_8
#include "rba_EepAdaptDGS_MemMap.h"
    /* Should be modified with INCA */
    const volatile uint8  Eep_ClrWrCounter_CW;
    const volatile uint8  Eep_EnFirstInit_CW;
    const volatile uint8  Eep_EnvRamClr_CW;
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_CALIB_8
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_BOOLEAN
#include "rba_EepAdaptDGS_MemMap.h"
/* variable Eep_PostDrv_Active_b is used to detect aborted afterrun by a tricky mechanism.
 * The System controll will call the different Eep functions to save Eepram in a 10ms raster:
 * Begin of PostDrive:  Eep_Postdrive_Bgn
 * End of PostDrive:    Eep_Postdrive_End
 * PreDrive:            Eep_PreDrive_End
 * Each time when one of these eep function will be called, the variable Eep_PostDrv_Active_b is set to
 * TRUE. In the Monitoring process of the Eep (Eep_StateMon_100ms, called in 100ms raster), the value of
 * Eep_PostDrv_Active_b is checked. If the value is TRUE, the monitoring process sets the value back to
 * FALSE. If the monitoring process detects that the state is still FALSE, saving of RAM is finished, or
 * the afterrung was aborted. */
boolean    Eep_PostDrv_Active_b = FALSE;
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_16
#include "rba_EepAdaptDGS_MemMap.h"
/* the variable Eep_PostdrvBlkIdx_s16 contains the blockindex of the block which is currently stored
 * during Post-/PreDrive. */
sint16  Eep_PostdrvBlkIdx_s16;
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_16
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_16
#include "rba_EepAdaptDGS_MemMap.h"
    /** Variable to check how often the functions Eep_Write and Eep_Init was called in the current
        driving cycle (DrivingCycle = PowerOn --> ShutDown)**/
    uint16 Eep_ctCallWrFkt;           /* this variable is part of the PROTRAM */
    uint16 Eep_xBlockIndex_u16;
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_16
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_16
#include "rba_EepAdaptDGS_MemMap.h"
    /** Variable to check how often the functions Eep_Write and Eep_Init was called max. times in a
        driving cycle (DrivingCycle = PowerOn --> ShutDown)**/
    uint16 Eep_ctMaxCallWrFkt;        /* this variable is stored in the ENVRAM */

    /** This Variable is checked during plaustest and is incremented each time when Eep_Write or
        Eep_Init is callled. The variable is a free running counter and is reseted only if the envram
        is reseted **/
    uint16 Eep_ctAbsCallWrFkt;        /* this variable is stored in the ENVRAM */
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_16
#include "rba_EepAdaptDGS_MemMap.h"

/* most globale eep variables should be set to 0 after each initialization (Reset or Softreset) */
/* main statemashine variable of Eep */
Eep_MainState_t Eep_stMain;         /* initialization value of this variable is EEP_INI_RUN = 0 */


#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
/**
 ***************************************************************************************************
 * Copy block content hash
 *
 * This function copy block content hash (necessary for migration)
 * behind the data in the block buffer.
 *
 * \param   Blocknumber   Block number
 * \return  None
 * \retval  None
 ***************************************************************************************************
 */
void Eep_CopyContentHash2BlkBuffer(uint16 Blocknumber)
{
    /* MISRA RULE 11.4 VIOLATION: Function pointer cast neccessary and without a problem */
    uint8* ptrData_pu8 = (uint8*)&Eep_BlkBuf_au32[0];
    uint16* ptrHash_pu16 = (uint16*)(void*)&ptrData_pu8[EEP_GET_BLK_LENGTH(Blocknumber)];
    *ptrHash_pu16 = EEP_GET_CONTENT_HASH(Blocknumber);
}

#define RBA_EEPADAPTDGS_STOP_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
