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
 *********************************************************************************************************************
 * \moduledescription
 *              friend header file only usable for CB (customerblock) in DGS projects
 *
 * \scope           API
 *********************************************************************************************************************
 */
#ifndef RBA_RESET_CB_H
#define RBA_RESET_CB_H

/* includes */
#include "Std_Types.h"
#include "rba_MemLay.h"

/* typedef for reset handling */
typedef struct
{
    uint64_reset TiStampCurr_u64;                                                     /* timestamp of current reset */
    uint64_reset TiStampLast_u64;                                                        /* timestamp of last reset */
    uint32 UserDefined_u32;                                          /* user defined vaule, free for individual use */
    uint32 Loc_u32;                                                       /* location where the reset was triggered */
    rba_Reset_Id_ten Type_en;                                                                           /* reset id */
    uint16 TypeCompl_u16;                                                                 /* complement of reset id */
    rba_Reset_Grp_ten  Grp_en;                                                                    /* reset group id */
    uint8  CntrReset_u8;                                     /* count the number of reset since last power on reset */
    uint8  LoopCond_u8;                                                            /* reset loop conditions reached */
    uint16 ComplConfigPtr_u16;                                /* complement of lower 16 bit of reset config pointer */
}rba_Reset_Env_tst;

/* extern declarations of variables */
/* points to the current reset environment structure */
RBA_MEMLAY_USE_FIRSTAVAILABLE(extern rba_Reset_Env_tst,*rba_Reset_Env_pst);


extern void rba_Reset_DestroyRstConfPtr(void);                       /* function only for customer block usage !!!! */

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
