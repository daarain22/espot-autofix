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
 * \rba_comp rba_Emm_IntTempMon
 *  @{
 */

/*
 * rba_Emm_IntTempMon.c
 *
 *  Created on: 02.04.2014
 *      Author: sba1fe
 */

#include "rba_Emm.h"
#include "rba_Emm_Prv_IntTempMon.h"
#include "rba_Reg.h"
#include "rba_BswSrv.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include RBA_REG_PMCDIG_H       // Voltage Monitoring register inclusion

/* Start MemMap for slow code */
#define RBA_EMM_START_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ************************** */

/**
 ***************************************************************************************************
 * \brief internal temperature monitor init function
 *
 * \param[in,out] void
 *
 * \return void
 *
 * This function initialize the internal temperature monitor with the given values from the EcucValues configuration.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntTempMon_Init();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntTempMon_Init(void)
{
    /* TEMP_0 = -40 centigrade; TEMP_2 = 150 centigrade; TEMP_3 = 165 centigrade */
    rba_Emm_SetIntTempMonCfg();
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief internal temperature monitor create error function
 *
 * \param[in,out] void
 *
 * \return void
 *
 * With this function it is possible to create internal temperature monitor errors.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntTempMonCreateError();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntTempMonCreateError(void)
{
    (void)rba_Emm_FakeFailureSet(0);
}


/**
 ***************************************************************************************************
 * \brief disable internal temperature monitoring
 *
 * \param[in,out] void
 *
 * \return void
 *
 * This function will disable all temperature monitoring events
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntTempMon_Disable();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntTempMon_Disable(void)
{
    PMCDIG.CTL_TD = 0x00000000uL;     // Digital Output Disable. Analog Output Disable.
    /* FCCU Event Enable Register */
    PMCDIG.FEE_TD = 0x00000000uL;    // 0 = disable all FCCU events
    /* Reset Event Enable Register */
    PMCDIG.REE_TD = 0x00000000uL;    // 0 = disable all system resets
}



/* Stop MemMap for slow code */
#define RBA_EMM_STOP_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ************************* */

/* ((MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)) */
#endif
/* **************************************** */



#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include RBA_REG_SCU_H

/* Start MemMap for slow code */
#define RBA_EMM_START_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ************************** */

/**
 ***************************************************************************************************
 * \brief internal temperature monitor init function
 *
 * \param[in,out] void
 *
 * \return void
 *
 * This function initialize the internal temperature monitor with the given values from the EcucValues configuration.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntTempMon_Init();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntTempMon_Init(void)
{
    rba_Emm_SetIntTempMonCfg();
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief internal temperature monitor create error function
 *
 * \param[in,out] void
 *
 * \return void
 *
 * With this function it is possible to create internal temperature monitor errors.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntTempMonCreateError();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntTempMonCreateError(void)
{
    /*  */

    /* SCU_DTSCON[30:29] == 00 */
    if((SCU.DTSCON & 0x60000000u) == 0x00000000u)
    {
        if((SCU.DTSLIM & 0x40000000u) == 0x00000000u)
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            SCU.DTSLIM = 0x000003FFu;    // upper limit: -285 centigrade; lower limit: 195,3 centigrade

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();
        }
        else
        {
            // HSM has locked this register!
        }
    }
    /* SCU_DTSCON[30:29] == 01 */
    if((SCU.DTSCON & 0x60000000u) == 0x20000000u)
    {
        if((SCU.DTSLIM & 0x40000000u) == 0x00000000u)
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            SCU.DTSLIM = 0x000003FFu;    // upper limit: -306 centigrade; lower limit: 178,6 centigrade

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();
        }
        else
        {
            // HSM has locked this register!
        }
    }
}

/* Stop MemMap for slow code */
#define RBA_EMM_STOP_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ************************* */

/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/**
 ***************************************************************************************************
 * \brief internal temperature monitor trigger measurement function
 *
 * \param[in,out] void
 *
 * \return void
 *
 * This function trigger a new measurement for a actual temperature result.
 * This function should called in the 10ms task.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntTempMonTriggerMeasurement();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntTempMonTriggerMeasurement(void)
{
    static uint32 counterTempMon = 0;

    if((SCU.DTSCON & 0x00000001u) == 0x00000000u) // The DTS is powered
    {
        if((SCU.DTSSTAT & 0x0000C000u) == 0x00004000u)
        {
            rba_BswSrv_AtomicSetBit32(&(SCU.DTSCON), 1u);        // equal to SCU.DTSCON |= 0x00000002; but atomic
        }
        else
        {
            counterTempMon++;
            // DTS not ready or busy
            /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
            while((SCU.DTSSTAT & 0x0000C000u) != 0x00004000u)
            {
                ;
            }

            rba_BswSrv_AtomicSetBit32(&(SCU.DTSCON), 1u);        // equal to SCU.DTSCON |= 0x00000002; but atomic
        }
    }
}


/* Stop MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */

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
