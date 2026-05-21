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
 * @file rba_T15_Prv_Signal.h
 * @brief Header for privat T15 functions for signal calculation
 */

#ifndef RBA_T15_PRV_SIGNAL_H_
#define RBA_T15_PRV_SIGNAL_H_

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

#include "Std_Types.h"
#include "rba_T15_Cfg.h"


/*
 ***********************************************************************************************************************
 * Declarations
 ***********************************************************************************************************************
 */


#define RBA_T15_START_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"

extern FUNC(void, AUTOMATIC) rba_T15_Signal_Callout_GetSubIni(rba_T15_Signal_Pair_tst* pair_pst);
extern FUNC(void, AUTOMATIC) rba_T15_Signal_Callout_GetSub1(rba_T15_Signal_Pair_tst* pair_pst);
extern FUNC(void, AUTOMATIC) rba_T15_Signal_Callout_GetSub2(rba_T15_Signal_Pair_tst* pair_pst);
extern FUNC(void, AUTOMATIC) rba_T15_Signal_GetDbg(rba_T15_Signal_Pair_tst* pair_pst);

#if(defined(RBA_T15_CFG_DEBUG_FOR_SERIES_ENABLED) || defined(RBA_T15_CFG_DEBUG_ENABLED))
extern VAR(rba_T15_Signal_Status_ten, AUTOMATIC)       rba_T15_DbgVal_en;
#endif


#if(defined(RBA_T15_CFG_DEBUG_ENABLED))
extern VAR(rba_T15_Signal_StatusValid_ten, AUTOMATIC)  rba_T15_DbgActv_en;
#endif


#define RBA_T15_STOP_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"



/* RBA_T15_PRV_SIGNAL_H_ */
#endif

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

