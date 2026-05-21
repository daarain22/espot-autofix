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
</RBHead>*/


/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

// possible defines to set or check the configuration datas...

#include "rba_Emm.h"
#include "rba_Emm_Prv.h"
#include "rba_Emm_Prv_IntTempMon.h"
#include "rba_Emm_Prv_IntClockMon.h"
#include "rba_Emm_Prv_IntVolMon.h"
#include "Mcu_rba_Emm.h"
#include "rba_Reg.h"
#include "rba_Reset.h"

/* Start MemMap for slow code */
#define RBA_EMM_START_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include RBA_REG_PMCDIG_H       // Voltage Monitoring register inclusion
#include RBA_REG_CMU_H      // CMU hardware specific address inclusion

void rba_Emm_SetPesEnConfiguration(void)
{
</RBA_EMM_FCCU_PESEN_CONFIG/>
}

void rba_Emm_SetFccuConfiguration(void)
{

</RBA_EMM_FCCU_INIT_CONFIG/>

}

void rba_Emm_SetIntTempMonCfg(void)
{
</RBA_EMM_INT_TEMP_MON_CONFIG_JDP/>
}

void rba_Emm_SetIntClockMonCfg(void)
{
</RBA_EMM_INT_CLOCK_MON_CONFIG_JDP/>
}

void rba_Emm_SetIntVolMonCfg(void)
{
</RBA_EMM_INT_VOL_MON_CONFIG_JDP/>
}

/* (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) */
#endif
/* ************************************** */

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include RBA_REG_SCU_H      // SCU hardware specific addressing inclusion
#include RBA_REG_SMU_H      // SMU hardware specific addressing inclusion

void rba_Emm_SetPesEnConfiguration(void)
{

}

void rba_Emm_SetAccEnConfiguration(void)
{

}

void rba_Emm_SetSmuConfiguration(void)
{

    rba_Emm_ErrorReactionCfg_tst rba_Emm_ErrorReactionCfg_st;

    rba_Emm_ErrorReactionCfg_st.almGrpBitPosition_u32   = 0x00000010u;
    rba_Emm_ErrorReactionCfg_st.almGrpCf0_u32           = 0x00000010u;
    rba_Emm_ErrorReactionCfg_st.almGrpCf1_u32           = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.almGrpCf2_u32           = 0x00000010u;
    rba_Emm_ErrorReactionCfg_st.almGrpErrorPin_u32      = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.almGrpIndex_u32         = 2u;

    rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the ALM group configuration



}

void rba_Emm_SetIntTempMonCfg(void)
{

}

void rba_Emm_SetIntClockMonCfg(void)
{

}

void rba_Emm_SetIntVolMonCfg(void)
{

}

/* (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */
#endif
/* ************************************** */

/* Start MemMap for slow code */
#define RBA_EMM_STOP_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
