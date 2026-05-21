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

#ifndef RBA_EEPADAPTDGS_SUPPLYMEM_CFG_H
#define RBA_EEPADAPTDGS_SUPPLYMEM_CFG_H

/* Available internal RAM size from power supply device */
#define RBA_EEPADAPTDGS_SUPPLYMEM_SIZE              13
#define RBA_EEPADAPTDGS_SUPPLYMEM_SIZE_WITH_CRC     15

/* add power supply memory access */
#define RBA_EEPADAPTDGS_SUPPLYMEM_AVAILABLE  FALSE

#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h" 
	extern Std_ReturnType rba_EepAdaptDGS_ReadSupplyMem(void);
	extern Std_ReturnType rba_EepAdaptDGS_WriteSupplyMem(void);
	extern void rba_EepAdaptDGS_SupplyMem_Init(void);
	extern void rba_EepAdaptDGS_SupplyMem_Proc(void);
#define RBA_EEPADAPTDGS_STOP_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h" 

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_8
#include "rba_EepAdaptDGS_MemMap.h" 
	extern uint8 rba_EepAdaptDGS_SupplyMemInVld_u8;
	extern uint8 rba_EepAdaptDGS_SupplyMemFin_u8;
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_8
#include "rba_EepAdaptDGS_MemMap.h" 


#endif /* RBA_EEPADAPTDGS_SUPPLYMEM_CFG_H */
