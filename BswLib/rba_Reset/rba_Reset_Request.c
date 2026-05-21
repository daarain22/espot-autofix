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


/**
 *********************************************************************************************************************
 * \moduledescription
 *              reset utilities
 *
 * \scope           API
 *********************************************************************************************************************
 */

/*
 *********************************************************************************************************************
 * Includes

 *********************************************************************************************************************
 */
#include "rba_Reset.h"
#include "rba_Reset_Prv.h"
#include "rba_BswSrv.h"
#include "rba_MemLay.h"
#include "rba_Reg.h"
#include "Mcu.h"


/*
 *********************************************************************************************************************

 * used functions
 *********************************************************************************************************************
 */
#if(RBA_MEMLAY_MAKE_ENVIRONMENT != BOOTCTRL)

#define RBA_RESET_START_SEC_DEFAULT_CODE
#include "rba_Reset_MemMap.h"
/* Start MemMap for default code */
/**
 *********************************************************************************************************************

 * rba_Reset_Request - triggers a reset.
 *
 * This function will be called from the ASW. It will save different information
 * about the system and then restart the system.
 *
 * \param           uint8 dResetGrp_u8 : group for SWResets
 * \param           uint16 dResetIdentifier_u16 : identifier of SWReset type
 * \param           uint32 dUserDefined_u32 : user defined 32-bit value
 * \return          none
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
void rba_Reset_Request(rba_Reset_Grp_ten dResetGrp_en, rba_Reset_Id_ten dResetIdentifier_en, uint32 dUserDefined_u32)
{
    /* disable interrupts and set spinlock */
    rba_Reset_GetResetLock();

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    asm volatile ("mov.d %0, %%a11" : "=d" (rba_Reset_Env_pst->Loc_u32));                   /* move from reg to var */
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    asm volatile ("mflr %0":"=r" (rba_Reset_Env_pst->Loc_u32));
#endif

    /* store reset Group */
    rba_Reset_Env_pst->Grp_en = dResetGrp_en;

    /* store reset ID */
    rba_Reset_Env_pst->Type_en = dResetIdentifier_en;

    /* store reset complement */
    rba_Reset_Env_pst->TypeCompl_u16 = (uint16)RBA_RESET_STORE_COMPL((uint16)rba_Reset_Env_pst->Type_en);

    /* store user defined 32bit value */
    rba_Reset_Env_pst->UserDefined_u32 = dUserDefined_u32;

    /* store timestamp of current reset */
    rba_Reset_Env_pst->TiStampCurr_u64 = Mcu_Rb_GetSysTime();

    /* call reset specific callback function if configured - only when rba_Reset comp is used in ASW - */
    /* for CB the configpointer is not set and due to that the access should not be done               */
#if(RBA_MEMLAY_MAKE_ENVIRONMENT == ASW)
    if((*rba_Reset_CurConf_ppcst)->CallbackFctPtrTable_pacpfct[0] != NULL_PTR)
    {
        (*rba_Reset_CurConf_ppcst)->CallbackFctPtrTable_pacpfct[0]();
    }
#endif
    /* MSC shutdown must not be done anymore. Msc devices for MDG1 provides a frame monitoring which prevents   */
    /* that incomplete frames will lead to inconsistent settings of powerstages.                                */
    /* RST5 will also be activated in all cases of reset (also softresets), due to that all devices will reset  */

    /* execute reset */
    rba_Reset_PerformReset(RESET_SHFCTRST_MODE);
}


#define RBA_RESET_STOP_SEC_DEFAULT_CODE
#include "rba_Reset_MemMap.h"
#endif


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
