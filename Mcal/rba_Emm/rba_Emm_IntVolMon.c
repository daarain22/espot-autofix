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
 * \rba_comp rba_Emm_IntVolMon
 *  @{
 */

/*
 * rba_Emm_IntVolMon.c
 *
 *  Created on: 27.02.2014
 *      Author: sba1fe
 */

#include "rba_Emm.h"
#include "rba_Emm_Prv_IntVolMon.h"
#include "rba_Reg.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include RBA_REG_PMCDIG_H       // Voltage Monitoring register inclusion

/* Start MemMap for slow code */
#define RBA_EMM_START_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/**
 ***************************************************************************************************
 * \brief internal voltage monitor init function
 *
 * \param[in,out] void
 *
 * \return void
 *
 * This function initialize the internal voltage monitor with the given values from the EcucValues configuration.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntVolMon_Init();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntVolMon_Init(void)
{
    rba_Emm_SetIntVolMonCfg();
}

/* Stop MemMap for slow code */
#define RBA_EMM_STOP_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */


/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief internal voltage monitor create error function
 *
 * \param[in]   select_u32  error selection
 *
 * \return void
 *
 * With this function it is possible to create internal voltage monitor errors.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntVolMonCreateError(1);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntVolMonCreateError(uint32 select_u32)
{
#if(MCU_RB_MACHINE_DEV != MCU_RB_ST_UC1_DEV3PLUS_ALL)

#if ((MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV4_C2) || (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3_C2) || (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV2_C2))
    PMCDIG.MCR |= 0x00004000uL;   // user self test --> important for voltage test
#endif

    switch(select_u32)
    {
        case 1u:
        {
            PMCDIG.VD_UTST = 0x00000007u;        // RBA_EMM_INTVOLMON_HVD600_A
            /* ***************************************************************************************************** */
            break;
        }
        case 2u:
        {
            PMCDIG.VD_UTST = 0x0000000Du;        // RBA_EMM_INTVOLMON_HVD600_C
            /* ***************************************************************************************************** */
            break;
        }
        case 3u:
        {
            PMCDIG.VD_UTST = 0x00000013u;        // RBA_EMM_INTVOLMON_HVD145_F
            /* ***************************************************************************************************** */
            break;
        }
        case 4u:
        {
            PMCDIG.VD_UTST = 0x00000014u;        // RBA_EMM_INTVOLMON_HVD145_C
            /* ***************************************************************************************************** */
            break;
        }
        case 5u:
        {
            PMCDIG.VD_UTST = 0x0000001Bu;        // RBA_EMM_INTVOLMON_HVD140_C
            /* ***************************************************************************************************** */
            break;
        }
        case 6u:
        {
            PMCDIG.VD_UTST = 0x0000000Au;        // RBA_EMM_INTVOLMON_HVD360_F
            /* ***************************************************************************************************** */
            break;
        }
        default:
        {
            break;
        }
    }

#endif
}

/* Stop MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */

/* ((MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)) */
#endif
/* **************************************** */

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include RBA_REG_SCU_H      // SCU hardware specific addressing inclution

/* Start MemMap for slow code */
#define RBA_EMM_START_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/**
 ***************************************************************************************************
 * \brief internal voltage monitor init function
 *
 * \param[in,out] void
 *
 * \return void
 *
 * This function initialize the internal voltage monitor with the given values from the EcucValues configuration.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntVolMon_Init();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntVolMon_Init(void)
{
    rba_Emm_SetIntVolMonCfg();
}

/* Stop MemMap for slow code */
#define RBA_EMM_STOP_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */


/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief internal voltage monitor create error function
 *
 * \param[in]   select_u32  error selection
 *
 * \return void
 *
 * With this function it is possible to create internal voltage monitor errors.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IntVolMonCreateError(1);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_IntVolMonCreateError(uint32 select_u32)
{
    /* Reset Safety ENDINIT */
    Mcu_Rb_ResetEndInitSfty();
    if((SCU.EVRRSTCON & (1uL << RBA_REG_SCU_EVRRSTCON_LCK_POS)) == (1uL << RBA_REG_SCU_EVRRSTCON_LCK_POS))
    {
        SCU.EVRRSTCON |= (1uL << RBA_REG_SCU_EVRRSTCON_BPRSTSWDOFF_POS)
                      |  (1uL << RBA_REG_SCU_EVRRSTCON_BPRST33OFF_POS);
    }
    /* Set Safety ENDINIT */
    Mcu_Rb_SetEndInitSfty();

    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((SCU.EVROVMON & (1uL << RBA_REG_SCU_EVROVMON_LCK_POS)) == (1uL << RBA_REG_SCU_EVROVMON_LCK_POS))
    {

    }

    switch(select_u32)
    {
        case 1u:     // 5.0V
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();
            /* Over-voltage Configuration Register */
            SCU.EVROVMON = 0x00009EFCu;      // 5V; 3.3V; 1.3V
            /* Set Safety ENDINIT */
            Mcu_Rb_SetEndInitSfty();
            break;
        }
        case 2u:     // 3.3V
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();
            /* Over-voltage Configuration Register */
            SCU.EVROVMON = 0x00F100FCu;      // 5V; 3.3V; 1.3V
            /* Set Safety ENDINIT */
            Mcu_Rb_SetEndInitSfty();
            break;
        }
        case 3u:     // 1.3V
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();
            /* Over-voltage Configuration Register */
            SCU.EVROVMON = 0x00F19E00u;      // 5V; 3.3V; 1.3V
            /* Set Safety ENDINIT */
            Mcu_Rb_SetEndInitSfty();
            break;
        }
        default:
        {
            break;
        }
    }

    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((SCU.EVROVMON & (1uL << RBA_REG_SCU_EVROVMON_LCK_POS)) == (1uL << RBA_REG_SCU_EVROVMON_LCK_POS))
    {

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
