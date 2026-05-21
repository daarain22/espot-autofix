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

/*!
 * \rba_comp rba_Amu_Isr
 *  @{
 */

#ifndef RBA_AMU_ISR_H
#define RBA_AMU_ISR_H

#include "Mcu_Cfg_Machine.h"


#include "rba_Amu_Prv_Types.h"

// extern declarations are only present if Amu is configured
#if (RBA_AMU_CFG_USED == STD_ON)

#define RBA_AMU_START_SCTN_CODE_FAST
#include "rba_Amu_MemMap.h"

#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
static void rba_Amu_CalcHandlerISR(uint8 idxHwUnit_en);
static void rba_Amu_ErrorHandlerISR(uint8 idxHwUnit_en);
#endif

#endif //(RBA_AMU_CFG_USED == STD_ON)

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

extern void rba_AmuJdp_CalcHwUnit0_Isr(void);
extern void rba_AmuJdp_CalcHwUnit1_Isr(void);
extern void rba_AmuJdp_ErrorHwUnit0_Isr(void);
extern void rba_AmuJdp_ErrorHwUnit1_Isr(void);
extern void rba_AmuJdp_DmaHwUnit0_Isr(void);
extern void rba_AmuJdp_DmaHwUnit1_Isr(void);

#else

extern void rba_Amu_Limit0_ISR_Proc(void);
extern void rba_Amu_Limit1_ISR_Proc(void);
extern void rba_Amu_Ready_SR0_Proc(void);
extern void rba_Amu_Ready_SR1_Proc(void);
extern void rba_Amu_DMA_Error_SR_Proc(void);
extern void rba_Amu_DMA_Ready_SR_Proc(void);

#endif

#define RBA_AMU_STOP_SCTN_CODE_FAST
#include "rba_Amu_MemMap.h"



#endif //RBA_AMU_ISR_H

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
