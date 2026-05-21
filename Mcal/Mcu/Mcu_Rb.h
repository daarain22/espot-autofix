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

#ifndef MCU_RB_H
#define MCU_RB_H
/*!
 * \rba_comp Mcu
 *  @{
 */

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
/*-------------------------------------------------------------------------------------------------------------------*
 * Prototypes
 *-------------------------------------------------------------------------------------------------------------------*/
#define MCU_START_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"

void Mcu_Rb_SetEndInit      (void);
void Mcu_Rb_ResetEndInit    (void);
void Mcu_Rb_SetEndInitSfty  (void);
void Mcu_Rb_ResetEndInitSfty(void);

#define MCU_STOP_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"

#if (MCU_RB_ERROR_INTERRUPTS == STD_ON)
typedef struct
{
    uint8 ctFPIErr_u8;
    uint8 ctXBAR_Prot_Err_u8;
    uint8 ctXBAR_Sta_Err_u8;
    uint8 ctXBAR_TransID_Err_u8;
} Mcu_Rb_ErrStat_tst;
/* MCU_RB_ERROR_INTERRUPTS == STD_ON */
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/
/* MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 */
#endif

/* ToDo replace later with #define from global header */
#define MCU_Rb_MAXUINT32     0xFFFFFFFFuL

/* This is always FALSE in none HSM make environments (HSM has their own MCU where this is always TRUE) */
/* This is only done to simplify life (#ifdef MCU_RB_HSM_SWBACTIVE .. ) for components which needs to   */
/* compile on HSM and  "normal" softwarebuild */
#define MCU_RB_HSM_SWBACTIVE FALSE

/* MCU_RB_H */
#endif

/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
