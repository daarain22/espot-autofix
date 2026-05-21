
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
 <RBHead> */
 /*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h" 
#include "syc2me_inf.h"
#include "rba_EepAdaptDGS.h"
/*
***************************************************************************************
* Include of Own Component Specific Headertext for SYC2ME_IMPL
***************************************************************************************
*/
#ifndef SY_PSTDRST
  #error >>>> 'SY_PSTDRST' undefined !
#endif
#ifndef POSTDRV_SOFTRST_SY
  #error >>>> 'POSTDRV_SOFTRST_SY' undefined !
#endif
#if (SY_PSTDRST != POSTDRV_SOFTRST_SY)
  #error >>>> 'SY_PSTDRST' and 'POSTDRV_SOFTRST_SY' not consistent
#endif
 /*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
 
/* process prototypes for SYC2ME_IMPL */
void SyC2ME_Proc_100ms(void);
void SyC2ME_Proc_10ms(void);
void SyC2ME_Proc_Ini(void);

#if (POSTDRV_SOFTRST_SY == 0)
void SyC2ME_Proc_ReIni(void);
#endif
/*
* Default case in switch statement of SYC2ME_Proc_10ms is left out intentionally:
* - in case of new/unknown state in Mx17 the most appropriate representation in ME(D)9
*   is to show the old state.
*/

/* method prototypes for STATES_IMPL */
static void STATES_IMPL_calc(bit preDrive, bit drive, bit postDrive);

/* begin of code for SYC2ME_IMPL */

#define START_SECTION_Slow_Codemem
#include "pragma.h"

void SyC2ME_Proc_100ms(void)
{
  /* Proc_100ms: sequence call #1  */
  if (SyC_stSub == SYC_POSTDRIVE)
  {
    /* If-block: sequence call #1/Then #1  */
    if (GET_nltrstdone_msg)
    {
      /* If-block: sequence call #1/Then #1/Then #1  */
      /* assignment to tnachl_w: min=0, max=65535, hex=10phys+0, limit=(maxBitLength: true, assign: true), zero incl.=true  */
      (tnachl_w_msg = Add_limit_u16u8_u16(tnachl_w_msg, (uint8)1));
    }
    else
    {
      /* If-block: sequence call #1/Then #1/Else #1  */
      /* assignment to tnachl_w: min=0, max=65535, hex=10phys+0, limit=(maxBitLength: true, assign: true), zero incl.=true  */
      (tnachl_w_msg = (uint16)1);
    }                           /* end if */
    /* If-block: sequence call #1/Then #2  */
    PUT_nltrstdone_msg(true);
  }                             /* end if */
}

#define STOP_SECTION_Slow_Codemem
#include "pragma.h"

#define START_SECTION_Fast_Codemem
#include "pragma.h"

void SyC2ME_Proc_10ms(void)
{
  /* Proc_10ms: sequence call #1  */
  switch (SyC_stSub)
  {
    case SYC_PREDRIVE:
      /* Switch-block: sequence call #1/case:1 #1  */
      STATES_IMPL_calc(true, false, false);
      break;
    case SYC_DRIVE:
      /* Switch-block: sequence call #1/case:2 #1  */
      STATES_IMPL_calc(false, true, false);
      break;
    case SYC_POSTDRIVE:
      /* Switch-block: sequence call #1/case:3 #1  */
      STATES_IMPL_calc(false, false, true);
      break;
    default:
      break;
  }                             /* end switch */
}

#define STOP_SECTION_Fast_Codemem
#include "pragma.h"

#define START_SECTION_Slow_Codemem
#include "pragma.h"

void SyC2ME_Proc_Ini(void)
{
  /* Proc_Ini: sequence call #1  */
  STATES_IMPL_calc(true, false, false);
  /* Proc_Ini: sequence call #2  */
  if ((Eep_EnvRamInvld != FALSE) || (Eep_EnvRamHist != FALSE))
  {
    /* If-block: sequence call #2/Then #1  */
    /* assignment to tnachl_w: min=0, max=65535, hex=10phys+0, limit=(maxBitLength: true, assign: true), zero incl.=true  */
    (tnachl_w_msg = (uint16)0);
  }                             /* end if */
}

#define STOP_SECTION_Slow_Codemem
#include "pragma.h"

#if (POSTDRV_SOFTRST_SY == 0)

#define START_SECTION_Slow_Codemem
#include "pragma.h"

void SyC2ME_Proc_ReIni(void)
{
  /* Proc_ReIni: sequence call #1  */
#if (POSTDRV_SOFTRST_SY == 0)
  /* If-block: sequence call #1/Then #1  */
  if (T15_st)
  {
    /* If-block: sequence call #1/Then #1/Then #1  */
    STATES_IMPL_calc(false, true, false);
  }
  else
  {
    /* If-block: sequence call #1/Then #1/Else #1  */
    STATES_IMPL_calc(true, false, false);
  }                             /* end if */
  /* If-block: sequence call #1/Then #2  */
  PUT_nltrstdone_msg(false);
#endif
}

#define STOP_SECTION_Slow_Codemem
#include "pragma.h"

#endif

/* end of code for SYC2ME_IMPL */

/* begin of code for STATES_IMPL */

#define START_SECTION_Fast_Codemem
#include "pragma.h"

static void STATES_IMPL_calc(bit preDrive, bit drive, bit postDrive)
{
  /* calc: sequence call #1  */
  SUSPENDINTERRUPTS_IMPL_SuspInt();
  /* calc: sequence call #2  */
  PUT_B_wakeup_msg(preDrive);
  /* calc: sequence call #3  */
  PUT_B_norm_msg(drive);
  /* calc: sequence call #4  */
  PUT_B_nachlauf_msg(postDrive);
  /* calc: sequence call #5  */
  PUT_B_nachl_msg(GET_B_nachlauf_msg);
  /* calc: sequence call #6  */
  RESUMEINTERRUPTS_IMPL_ResInt();
}

#define STOP_SECTION_Fast_Codemem
#include "pragma.h"

/* end of code for STATES_IMPL */

/**** test used systemconstants ****/
#ifndef POSTDRV_SOFTRST_SY
#error >>>> 'POSTDRV_SOFTRST_SY' undefined!
#endif
