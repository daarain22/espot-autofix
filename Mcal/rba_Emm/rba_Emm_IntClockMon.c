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
 * \rba_comp rba_Emm_IntClockMon
 *  @{
 */

/*
 * rba_Emm_IntClockMon.c
 *
 *  Created on: 31.03.2014
 *      Author: sba1fe
 */

#include "rba_Emm.h"
#include "rba_Reg.h"
#include "rba_Emm_Prv_IntClockMon.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include RBA_REG_CMU_H      // CMU hardware specific address inclusion

/* Start MemMap for slow code */
#define RBA_EMM_START_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ************************** */

/**
 ***************************************************************************************************
 * \brief internal clock monitor init function
 *
 * \param[in,out] void
 *
 * \return void
 *
 * This function initialize the internal clock monitor with the given values from the EcucValues configuration.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntClockMon_Init();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntClockMon_Init(void)
{
    rba_Emm_SetIntClockMonCfg();
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief internal clock monitor create error function
 *
 * \param[in,out] void
 *
 * \return void
 *
 * With this function it is possible to create internal clock monitor errors.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntClockMonCreateError();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntClockMonCreateError(void)
{
#if(MCU_RB_MACHINE_DEV != MCU_RB_ST_UC1_DEV3PLUS_ALL)

    CMU_SXBAR.HFREFR = 0x00000000u;
    CMU_SXBAR.LFREFR = 0x00000FFFu;

    CMU_ADCSD.HFREFR = 0x00000000u;
    CMU_ADCSD.LFREFR = 0x00000FFFu;

    CMU_PBRIDGE.HFREFR = 0x00000000u;
    CMU_PBRIDGE.LFREFR = 0x00000FFFu;

    CMU_PLL.HFREFR = 0x00000000u;
    CMU_PLL.LFREFR = 0x00000FFFu;

#if ((MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV3_ALL) && (MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV2_ALL))
    CMU_CORE.HFREFR = 0x00000000u;
    CMU_CORE.LFREFR = 0x00000FFFu;
#endif

    CMU_FXBAR.HFREFR = 0x00000000u;
    CMU_FXBAR.LFREFR = 0x00000FFFu;

    CMU_SENT.HFREFR = 0x00000000u;
    CMU_SENT.LFREFR = 0x00000FFFu;

    CMU_ADCSAR.HFREFR = 0x00000000u;
    CMU_ADCSAR.LFREFR = 0x00000FFFu;

    CMU_PER.HFREFR = 0x00000000u;
    CMU_PER.LFREFR = 0x00000FFFu;

#endif
}

/* Stop MemMap for slow code */
#define RBA_EMM_STOP_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ************************* */

/* ((MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)) */
#endif
/* **************************************** */



#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include RBA_REG_SCU_H      // SCU hardware specific address inclusion

/* Start MemMap for slow code */
#define RBA_EMM_START_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ************************** */

/**
 ***************************************************************************************************
 * \brief internal clock monitor init function
 *
 * \param[in,out] void
 *
 * \return void
 *
 * This function initialize the internal clock monitor with the given values from the EcucValues configuration.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntClockMon_Init();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntClockMon_Init(void)
{
    rba_Emm_SetIntClockMonCfg();
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief internal clock monitor create error function
 *
 * \param[in,out] void
 *
 * \return void
 *
 * With this function it is possible to create internal clock monitor errors.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntClockMonCreateError();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntClockMonCreateError(void)
{
    /* Reset Safety ENDINIT */
    Mcu_Rb_ResetEndInitSfty();

    /* PLL; ERAY PLL; SRI clock */
    SCU.CCUCON3 = 0x00010101u;

    /* SPB clock; STM clock; GTM clock */
    SCU.CCUCON4 = 0x00010101u;

    /* Update Request: This bit triggers the update for the CCU, beside CCUCON3.PLLERAY. Please note that setting this *
     * bit request a CCU update based on both registers (CCUCON3 and CCUCON4), so only one UP bit have to be set.      */
    SCU.CCUCON4 |= 0x40000000u;

    /* Set ENDINIT */
    Mcu_Rb_SetEndInitSfty();
}

/* Stop MemMap for slow code */
#define RBA_EMM_STOP_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ************************* */

/* #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */
#endif
/* ******************************************** */

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
