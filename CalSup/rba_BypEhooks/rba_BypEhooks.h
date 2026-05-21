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

#ifndef RBA_BYPEHOOKS_H
#define RBA_BYPEHOOKS_H


#define RBA_BYP_MEMMAP_H "rba_Byp_MemMap.h"
/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

#if (RBA_BYP_EHOOKS_ENABLE != 0)


#if (RBA_BYP_EHOOKS_NVRAM_SIZE_U32>0)
#include "rba_Memlay.h"
RBA_MEMLAY_USE_ENVRAM(extern uint32, rba_BypEhooks_NvRamReserved_au32 [RBA_BYP_EHOOKS_NVRAM_SIZE_U32]);
#endif



/* Functions */
#define  RBA_BYP_START_SEC_CODE
#include RBA_BYP_MEMMAP_H
extern uint32 rba_BypEhooks_isModified(void);
extern void   rba_BypEhooks_InitRam (void);
#define  RBA_BYP_STOP_SEC_CODE
#include RBA_BYP_MEMMAP_H
#endif



/* RBA_BYPEHOOKS_H */
#endif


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
