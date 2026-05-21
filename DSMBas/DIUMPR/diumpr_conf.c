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
 * $History$
 *
 *************************************************************************
 </RBHead>*/

/**
 *************************************************************************************************
 * \moduledescription
 *              DSM - DIUMPR Diagnostic In Use Monitor Performace Ratio
 *
 * \scope       CONF
 *************************************************************************************************
 */

/*
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "diumpr_inf.h"


/*
 *************************************************************************************************
 * Defines
 *************************************************************************************************
 */

/*
 *************************************************************************************************
 * Constants
 *************************************************************************************************
 */
/* constants to transfer configuration information are no longer available               */
/* since libraribility is skipped for IUMPR they are not used internally (resources!)    */
#if (IUMPR_SY > 0)

#if (DIUMPR_NUMRATCFG > 0)

/* constant array with all IUMPR relevant FID's  (IUMPR-Record Idx -> FID mapping)              */
__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
const uint16 DIUMPR_idxRID2FID[DIUMPR_NUMRATCFG] = DIUMPR_RID2FID;
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END
#endif

/*
 *************************************************************************************************
 * Variables
 *************************************************************************************************
 */

/* Implementation for Renesas Compiler requires #pragma section statement for ENVRAM */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif

#if (DIUMPR_NUMRATCLB > 0)
/*  ratio specific numerator */
MEMLAY_USE_ENVRAM(uint16, DIUMPR_ctNum[DIUMPR_NUMRATCLB]);

/*  ratio specific denominator */
MEMLAY_USE_ENVRAM(uint16, DIUMPR_ctDenom[DIUMPR_NUMRATCLB]);

/*  numerator complete status */
MEMLAY_USE_ENVRAM(uint16, DIUMPR_stNumCmplClb[DIUMPR_BYTSIZECLB]);

/*  physical activation status */
MEMLAY_USE_ENVRAM(uint16, DIUMPR_stPhyActvnClb[DIUMPR_BYTSIZECLB]);
#endif

/* general denominator */
MEMLAY_USE_ENVRAM(uint16, DIUMPR_ctGenDenom);

/* ignition cycle counter */
MEMLAY_USE_ENVRAM(uint16, DIUMPR_ctIgn);
#if ((HEVPLINAVL_SC > 0) && (DIUMPR_FUENGOPERTI_SC > 0))
MEMLAY_USE_ENVRAM(uint16, DIUMPR_ctIgnFuEng);
#endif

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

#if (DIUMPR_NUMRATCLB > 0)
/*  ratio specific status - calibratable records*/
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
uint8  DIUMPR_state[DIUMPR_NUMRATCLB];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END
#endif

#if (DIUMPR_NUMSIGCLB > 0)
/* ratio specific activation time */
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
uint8 DIUMPR_tiSigActv[DIUMPR_NUMSIGCLB];

/* ratio specific signal continuous activation time */
uint8 DIUMPR_tiContActv[DIUMPR_NUMSIGCLB];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END
#endif

/* minimum ratio value per group */
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
uint16 DIUMPR_rValRatMin[DIUMPR_NUM_GROUPS_SY];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

/* ratio which caused the minimum value */
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
uint8 DIUMPR_numIndGrp[DIUMPR_NUM_GROUPS_SY];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END

#if (DIUMPR_NUMMSGGRPS > 0)
/* minimum ratio in optional message group */
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
uint16 DIUMPR_rMBGrp[DIUMPR_NUMMSGGRPS];
/* additional messages with numerator und denominator */
#if (DIUMPR_NUMDENOMIDXGRP_SY > 0)
uint16 DIUMPR_ctNumMBGrp[DIUMPR_NUMMSGGRPS];
uint16 DIUMPR_ctDenomMBGrp[DIUMPR_NUMMSGGRPS];
#endif
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END
#endif

#if (DIUMPR_NUMRATCFG > 0)
/*  FID specific IUMPR record status - configured records*/
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
uint8 DIUMPR_St[DIUMPR_NUMRATCFG];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END
#endif

/* Implementation for Renesas Compiler requires #pragma section statement for ENVRAM */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
#if (DIUMPR_NUMRATCFG > 0)
/*  DFC specific IUMPR record numerator */
MEMLAY_USE_ENVRAM(uint16, DIUMPR_Num[DIUMPR_NUMRATCFG]);

/*  DFC specific IUMPR record denominator */
MEMLAY_USE_ENVRAM(uint16, DIUMPR_Den[DIUMPR_NUMRATCFG]);

/*  numerator complete status */
MEMLAY_USE_ENVRAM(uint16, DIUMPR_stNumCmplCfg[DIUMPR_BYTSIZECFG]);

/*  physical activation status */
MEMLAY_USE_ENVRAM(uint16, DIUMPR_stPhyActvnCfg[DIUMPR_BYTSIZECFG]);
#endif
#if DIUMPR_500MD_SY == 1
/*  specific 500 miles denominator (kilometer reading to release increment) */
MEMLAY_USE_ENVRAM(sint32, DIUMPR_500MDlRef);

#if (DIUMPR_NUMSIGCLB > 0)
/*  status of specific 500 miles denominator - needs signal activation data elements too */
MEMLAY_USE_ENVRAM(uint8, DIUMPR_st500MD[DIUMPR_NUMSIGCLB]);
#endif
#if (DIUMPR_NUMRATCFG > 0)
/*  status of specific 500 miles denominator - Variant 2 */
MEMLAY_USE_ENVRAM(uint8, DIUMPR_state500MD[DIUMPR_NUMRATCFG]);
#endif
#endif

#if (DIUMPR_DSTTRVLDSNCERST_SC == 1 )
__PRAGMA_USE__dsm__50ms_1s__RAM__x32__START
sint32 DIUMPR_lRef10m;  /* Reference value for distance (length) in 10m quantization */
__PRAGMA_USE__dsm__50ms_1s__RAM__x32__END

MEMLAY_USE_ENVRAM(uint32, DIUMPR_dstSnceDIUMPRRstInt);    /* Internal Counter DIUMPR_dstSnceDIUMPRRst */
#endif

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/* end of (IUMPR_SY > 0)     - file ignored if IUMPR no requested */
#endif
