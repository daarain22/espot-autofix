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

/*
 * rba_Emm_rba_Gtm.h
 *
 *  Created on: 24.09.2013
 *      Author: sba1fe
 */


#ifndef RBA_EMM_RBA_GTM_H
#define RBA_EMM_RBA_GTM_H

#include "Mcu.h"
#include "rba_Reg.h"
#include "Mcu_rba_Emm.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_MTU_H      // MTU hardware specific addressing inclution
#endif

LOCAL_INLINE void rba_Emm_MtuGtmWorkaroundDisableEccAddrErr(void);
LOCAL_INLINE void rba_Emm_MtuGtmWorkaroundEnableEccAddrErr(void);

/* workaround for GTM RAM address failure */
/**
 ***************************************************************************************************
 * \brief disables ECC error tracking for the GTM
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function disables the ECC error tracking functionality for the GTM.
 * Is needed as workaround for the SRAM init bug.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_MtuGtmWorkaroundDisableEccAddrErr();
 * }
 * \endcode
 *
 * \attention Intended only for the use of the GTM!
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_MtuGtmWorkaroundDisableEccAddrErr(void)
{
#if ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) && (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3))
    if(MTU.CLC == 0x00000000u)
    {
        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();

        MTU.MC[32].ECCD = 0x780Fu;       // Errata MTU_TC.005

        MTU.MC[32].ECCD &= (uint16)(~(1uL << RBA_REG_MTU_MCx_ECCD_AENE_POS));

        /* Set Safety ENDINIT */
        Mcu_Rb_SetEndInitSfty();
    }
#endif
}

/**
 ***************************************************************************************************
 * \brief enables ECC error tracking for the GTM
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function enables the ECC error tracking functionality for the GTM.
 * Is needed as workaround for the SRAM init bug.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_MtuGtmWorkaroundDisableEccAddrErr();
 * }
 * \endcode
 *
 * \attention Intended only for the use of the GTM!
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_MtuGtmWorkaroundEnableEccAddrErr(void)
{
#if ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) && (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3))
    if(MTU.CLC == 0x00000000u)
    {
        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();

        MTU.MC[32].ECCD = 0x780Fu;       // Errata MTU_TC.005

        MTU.MC[32].ECCD |= (uint16)(1uL << RBA_REG_MTU_MCx_ECCD_AENE_POS);

        /* Set Safety ENDINIT */
        Mcu_Rb_SetEndInitSfty();
    }
#endif
}

/* RBA_EMM_RBA_GTM_H */
#endif
/* ****************** */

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
