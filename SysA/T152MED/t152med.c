
/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 * $FDEF______:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 ***************************************************************************************************
</RBHead>*/
 
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"  
#include "t152med_inf.h"
/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/* Component specific definitions and declarations */

/* process prototypes for T152MED_IMPL */
void T152MED_Proc_10ms(void);
void T152MED_Proc_Ini(void);
#if (POSTDRV_SOFTRST_SY == 0)
void T152MED_Proc_ReIni(void);
#endif

/* begin of code for T152MED_IMPL */

#define START_SECTION_Fast_Codemem
#include "pragma.h"

void T152MED_Proc_10ms(void)
{
    /* Proc_10ms: sequence call #1  */
    PUT_B_kl15_msg(T15_st);
}

#define STOP_SECTION_Fast_Codemem
#include "pragma.h"

#define START_SECTION_Slow_Codemem
#include "pragma.h"

void T152MED_Proc_Ini(void)
{
    /* Proc_Ini: sequence call #1  */
    PUT_B_kl15_msg(T15_st);
}

#define STOP_SECTION_Slow_Codemem
#include "pragma.h"

#if (POSTDRV_SOFTRST_SY == 0)

#define START_SECTION_Slow_Codemem
#include "pragma.h"

void T152MED_Proc_ReIni(void)
{
  /* Proc_ReIni: sequence call #1  */
    PUT_B_kl15_msg(T15_st);
}

#define STOP_SECTION_Slow_Codemem
#include "pragma.h"

#endif

/* end of code for T152MED_IMPL */


