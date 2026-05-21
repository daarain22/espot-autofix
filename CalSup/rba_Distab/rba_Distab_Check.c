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

/*!
 * \rba_comp rba_Distab
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_Distab.h"
#include "rba_Etks.h"
#include "rba_Reg.h" /* required by rba_Distab_Prv.h */
#include "Mcu.h" /* required by rba_Distab_Prv.h */
#include "rba_Distab_Prv.h"

#ifdef RBA_DISTAB_ENABLE

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Function definitions
 **********************************************************************************************************************
*/
#define  RBA_DISTAB_START_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

/**
 ***************************************************************************************************
 * rba_Distab_Check_Proc - Display table validation.
 *
 * Invalidates all inactive raster. Checks two raster in each call
 *
 * \param   no parameters used (void)
 * \return  no return (void)
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Distab_Check_Proc(void)
{
# if (RBA_DISTAB_TYPE == RBA_DISTAB_V13)
    if(rba_Etks_IsActive() != 0uL)
    {
        uint32 ctRaster_u32;
        uint32 ctCheck_u32;
        const rba_Distab_Info_tst *Info_pcst;

        Info_pcst = &(rba_Distab_Info_cast[0]);
        ctCheck_u32 = 0uL;
        for(ctRaster_u32 = 0uL; ctRaster_u32 < (uint32)RBA_DISTAB_NUM_RASTER; ctRaster_u32++)
        {
            /* invalidate all inactive raster */
            if(Info_pcst->Distab_Info_pcst->stActive_u8 == 0u)
            {
                *(Info_pcst->stValid_pu8) = 0u;
            }
            /* check only active, but still invalid rasters */
            /* ctCheck_u32: Distab_CheckV13 is called only up to 2 times for runtime reasons */
            /* Remaining checks are done on next call. */
            else if((*(Info_pcst->stValid_pu8) == 0u) && (ctCheck_u32 < 2uL))
            {
                rba_Distab_CheckV13(Info_pcst);
                ctCheck_u32++;
            }
            /* raster is active and valid: no action */
            else
            {
            }
            Info_pcst++;
        }
    }
/* #if (RBA_DISTAB_TYPE == RBA_DISTAB_V13) */
# endif
    return;
}

#define  RBA_DISTAB_STOP_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

/* RBA_DISTAB_ENABLE */
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
