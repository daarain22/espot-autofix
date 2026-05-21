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


/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "rba_Byp.h"
#include "rba_Byp_rba_BypEhooks.h"

#if(RBA_BYP_EHOOKS_ENABLE != 0)
#include "rba_Memlay.h"
#endif

#include "rba_BypEhooks_Prv_Cfg.h"
#include "rba_BypEhooks_Prv.h"


#if (RBA_BYP_EHOOKS_ENABLE != 0)



/*****************************************************/
/* Reserve ENV-RAN                                   */
/*****************************************************/
#if RBA_BYP_EHOOKS_NVRAM_SIZE_U32>0
RBA_MEMLAY_USE_ENVRAM(uint32 , rba_BypEhooks_NvRamReserved_au32 [RBA_BYP_EHOOKS_NVRAM_SIZE_U32]);
#endif


#define  RBA_BYP_START_SEC_CONST_8
#include RBA_BYP_MEMMAP_H
const uint8 rba_BypEhooks_mrkModified_cu8 = 0u;   /* shall be located in code section */
#define  RBA_BYP_STOP_SEC_CONST_8
#include RBA_BYP_MEMMAP_H



/* (RBA_BYP_EHOOKS_ENABLE != 0) */
#endif


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
