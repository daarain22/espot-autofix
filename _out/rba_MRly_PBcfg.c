/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

#include "Std_Types.h"
#include "rba_MRly_Cfg.h"
#include "rba_MRly_PBcfg.h"
#include "rba_MRly_Prv.h"

#define RBA_MRLY_START_SEC_CONST_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H


/* rba_MRlyConfig rba_MRlyConfig_4Cyl */
	CONST(rba_MRly_ConfigType, AUTOMATIC) rba_MRlyConfig_4Cyl =
	{
		rba_MRly_Ctrl_Cfg_AlwaysOn_e, 		/* rba_MRly_Ctrl_Cfg_SwitchBehaviour_ten*/
		rba_MRly_Sens_Cfg_AlwaysOn_e, 		/* rba_MRly_Sens_Cfg_DetecBehaviour_ten */
		rba_MRly_Diag_Cfg_Stk_ShutDown_e,    	/* rba_MRly_Diag_Cfg_StkBehaviour */
	};


#define RBA_MRLY_STOP_SEC_CONST_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H


#define RBA_MRLY_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H
/* Configuration for this driving cycle, must be located to POWER_ON_CLEARED_RAM to be accessible in ShutDown */
/*MISRA RULE 8.8 VIOLATION: Variable is used in TestCD for debugging. */
VAR (rba_MRly_ConfigType, AUTOMATIC) rba_MRly_ActivePbSet_st;
#define RBA_MRLY_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H


#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H

FUNC(void, AUTOMATIC) rba_MRly_PBcfg_Init(const rba_MRly_ConfigType *const PbConfig_cpcst)
{
    /* Get valid post build configuration */
    rba_MRly_ActivePbSet_st = *PbConfig_cpcst;
}

/* Get configuration for main relay diagnosis of sticky relay  */
FUNC(rba_MRly_Diag_Cfg_StkBehaviour_ten, AUTOMATIC) rba_MRly_Pbcfg_Get_Diag_StkBehaviour(void)
{
	return rba_MRly_ActivePbSet_st.rba_MRly_Diag_Cfg_StkBehaviour_en;
}

/* Get configuration for main relay sense detect behaviour */
FUNC(rba_MRly_Sens_Cfg_DetecBehaviour_ten, AUTOMATIC) rba_MRly_Pbcfg_Get_Sens_DetectBehaviour(void)
{
	return rba_MRly_ActivePbSet_st.rba_MRly_Sens_Cfg_DetecBehaviour_en;
}

/* Get configruation for main relay switch behaviour */
FUNC(rba_MRly_Ctrl_Cfg_SwitchBehaviour_ten, AUTOMATIC) rba_MRly_Pbcfg_Get_Ctrl_SwitchBehaviour(void)
{
	return rba_MRly_ActivePbSet_st.rba_MRly_Ctrl_Cfg_SwitchBehaviour_en;
}

#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H

