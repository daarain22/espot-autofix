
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
 *****************************************************************************/	


#include "common.h"  
#include "mrly2med_inf.h"

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
/* process prototypes for MRLY2MED_IMPL */
void MRly2MED_Proc_10ms(void);
void MRly2MED_Proc_Ini(void);
#if (POSTDRV_SOFTRST_SY == 0)
void MRly2MED_Proc_ReIni(void);
#endif

#define START_SECTION_Fast_Codemem
#include "pragma.h"

void MRly2MED_Proc_10ms(void)
{
  /* _Proc_10ms: sequence call #1  */
  PUT_B_hr_msg(MRly_st);
}

#define STOP_SECTION_Fast_Codemem
#include "pragma.h"

#define START_SECTION_Slow_Codemem
#include "pragma.h"

void MRly2MED_Proc_Ini(void)
{
  /* _Proc_Ini: sequence call #1  */
  PUT_B_hr_msg(MRly_st);
}

#define STOP_SECTION_Slow_Codemem
#include "pragma.h"

#if (POSTDRV_SOFTRST_SY == 0)

#define START_SECTION_Slow_Codemem
#include "pragma.h"

void MRly2MED_Proc_ReIni(void)
{
  /* Proc_ReIni: sequence call #1  */
    PUT_B_hr_msg(MRly_st);
}

#define STOP_SECTION_Slow_Codemem
#include "pragma.h"

#endif

/* end of code for MRLY2MED_IMPL */
