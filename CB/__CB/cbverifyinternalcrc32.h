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

#ifndef __CBVERIFIYINTERNALCRC32_H_
#define __CBVERIFIYINTERNALCRC32_H_
#include "CBVerify.h"
#include "rba_Memlay.h"
#include "rba_Memlay_IbChk.h"

/*
 * The global configuration reference for this verification algorithm
 */
extern CBVerify_Verify_t CBVerifyCRC32;
extern rba_MemLay_IbChk_ResultTable_tst rba_IbChk_TableEntry_st;

/*
 * The init process for this validation algorithm
 */
void CBInternalVerificationCRC32_ini(void);
/*
 * The main background process for this validation algorithm
 */
void CBInternalVerificationCRC32_proc(void);

#endif /* __CBINTERNALVERIFICATIONCRC32_H_ */

