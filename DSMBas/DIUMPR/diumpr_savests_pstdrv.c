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

/*
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */
#include "common.h" /* Project definitions                                                      */
#include "diumpr_inf.h"


/*
 *************************************************************************************************
 * Variables
 *************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 *
 * DIUMPR_SaveStatus - function called in postdrive
 *
 *          This functuion saves bits of numerator complete (DFC_st.tested or per API) and physical
 *          activation condition of status into ENVRam for the current DCY including ignition off,
 *          such that the requests from the belonging preceding key-on cycles will not get lost.
 *
 *
 * \param           void
 * \return          void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

void DIUMPR_SaveStatus(void)
{
#if (IUMPR_SY > 0)
#if ((DIUMPR_NUMRATCLB > 0) || (DIUMPR_NUMRATCFG > 0)    )
    uint16 mask = 0x01;
    uint16 tempNumCmpl = 0u;
    uint16 tempPhyActvn = 0u;
    uint16 idx;
    bool stTemp;
#if (DIUMPR_NUMRATCLB > 0)
    for (idx = 0; idx < DIUMPR_NUMRATCLB; idx++)
    {
        stTemp = ((DIUMPR_state[idx] & DIUMPR_RLS_NUM_MSK) > 0u);
        tempNumCmpl = stTemp ? (mask | tempNumCmpl) : tempNumCmpl;

        stTemp = ((DIUMPR_state[idx] & DIUMPR_ACTV_CON_MSK) > 0u);
        tempPhyActvn = stTemp ? (mask | tempPhyActvn) : tempPhyActvn;
        mask = mask << 0x01u;

        if ( (mask == 0u) || (idx == (DIUMPR_NUMRATCLB -1u)))
        {
            /* completely collected 16 bits or the rest are saved to the respective bit array */
            DIUMPR_stNumCmplClb[idx >> 4u] = tempNumCmpl;
            DIUMPR_stPhyActvnClb[idx >> 4u] = tempPhyActvn;

            mask = 0x01;
            tempNumCmpl = 0u;
            tempPhyActvn = 0u;
        }
    }
#endif
#if (DIUMPR_NUMRATCFG > 0)
    for (idx = 0; idx < DIUMPR_NUMRATCFG; idx++)
    {
        stTemp = ((DIUMPR_St[idx] & DIUMPR_RLS_NUM_MSK) > 0u);
        tempNumCmpl = stTemp ? (mask | tempNumCmpl) : tempNumCmpl;

        stTemp = ((DIUMPR_St[idx] & DIUMPR_ACTV_CON_MSK) > 0u);
        tempPhyActvn = stTemp ? (mask | tempPhyActvn) : tempPhyActvn;
        mask = mask << 0x01u;

        if ( (mask == 0u) || (idx == (DIUMPR_NUMRATCFG -1u)))
        {
            /* completely collected 16 bits or the rest are saved to the respective bit array */
            DIUMPR_stNumCmplCfg[idx >> 4u] = tempNumCmpl;
            DIUMPR_stPhyActvnCfg[idx >> 4u] = tempPhyActvn;

            mask = 0x01;
            tempNumCmpl = 0u;
            tempPhyActvn = 0u;
        }
    }
#endif
#endif
#endif
}
