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
 * $History___: 
 * 
 * 
 * $ 
 * 
 ************************************************************************* 
 </RBHead>*/
 

#ifndef _ACCI_STATE_PRIV_H
#define _ACCI_STATE_PRIV_H

/*
***************************************************************************************
* Prototypes
***************************************************************************************
*/

/* method prototypes for ACC_STATE_IMPL */
static void ACC_STATE_IMPL_Acc_active(void);
static void ACC_STATE_IMPL_Acc_engfault(void);
static void ACC_STATE_IMPL_Acc_EntryActive(void);
static void ACC_STATE_IMPL_Acc_EntryInactive(void);
static void ACC_STATE_IMPL_Acc_EntryOverride(void);
static void ACC_STATE_IMPL_Acc_ExitInactive(void);
static void ACC_STATE_IMPL_Acc_ExitOverride(void);
static void ACC_STATE_IMPL_Acc_inactive(void);
static void ACC_STATE_IMPL_Acc_inactiveNoRamp(void);
static void ACC_STATE_IMPL_Acc_inactiveRamp(void);
static void ACC_STATE_IMPL_Acc_locked(void);
static void ACC_STATE_IMPL_Acc_override(void);
static void ACC_STATE_IMPL_Acc_prelocked(void);
static void ACC_STATE_IMPL_ACCI_StM_Proc(void);
static void ACC_STATE_IMPL_ACCI_StM_Proc_Ini(void);
static void ACC_STATE_IMPL_ACCI_StM_Trigger(void);
static uint8 ACC_STATE_IMPL_condition1(void);
static uint8 ACC_STATE_IMPL_condition2(void);
static uint8 ACC_STATE_IMPL_condition3(void);
static bit ACC_STATE_IMPL_condition4(void);
static bit ACC_STATE_IMPL_DriverBrakes(void);
static bit ACC_STATE_IMPL_Lockcondition1(void);
static bit ACC_STATE_IMPL_Lockcondition2(void);
static bit ACC_STATE_IMPL_Lockcondition3(void);
static bit ACC_STATE_IMPL_NoOverride(void);
static bit ACC_STATE_IMPL_NoRamp(void);
static void ACC_STATE_IMPL_NotPlausNPL(void);
static void ACC_STATE_IMPL_NotPlausSIG(void);
static bit ACC_STATE_IMPL_Override(void);

/* method prototypes for CCTL_SETBYTE_IMPL */
static uint8 CCTL_SETBYTE_IMPL_Byte(uint8 Bit_0, uint8 Bit_1, uint8 Bit_2, uint8 Bit_3, uint8 Bit_4, uint8 Bit_5, uint8 Bit_6, uint8 Bit_7);

/* _ACCI_STATE_PRIV_H */
#endif
