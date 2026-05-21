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
 * \rba_comp rba_Emm
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Emm.h"
#include "rba_Emm_Prv.h"
#include "rba_Emm_Prv_IntTempMon.h"
#include "rba_Reg.h"
#include "Port.h"
#include "rba_BswSrv.h"
#include "rba_MemLay.h"
#include "rba_Reset.h"

/*
 ***************************************************************************************************
 * Global Variables
 ***************************************************************************************************
 */

/* Start MemMap for global struct declaration */
#define RBA_EMM_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#include "rba_Emm_MemMap.h"
/* ****************************************** */

static rba_Emm_StatesId_tst rba_Emm_StatesId_st;
static rba_Emm_Data_tst *rba_Emm_DataDebug_pst;

static uint32 rba_Emm_CheckForTrimmedDeviceFlag_u32;

/* Stop MemMap for global struct declaration */
#define RBA_EMM_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#include "rba_Emm_MemMap.h"
/* ***************************************** */


#if ((MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1))

#include RBA_REG_FCCU_H     // FCCU hardware specific addressing inclusion

/*
 ***************************************************************************************************
 * Global Variables
 ***************************************************************************************************
 */

/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/**
 ***************************************************************************************************
 * \brief FCCU initialization function
 *
 * \param[in,out] void
 *
 * \return void
 *
 * This function initialize the FCCU with the given pre compiled configurations (arxml).
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_Init();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_Init(void)
{
    Std_ReturnType xRet = E_OK;

    rba_Emm_ErrorReactionCfg_tst rba_Emm_ErrorReactionCfg_st;

    rba_Emm_RefreshAllStatusRegister();

    rba_Emm_DataDebug_pst = rba_Emm_GetFixRamDataPointer();
    (void)rba_Emm_DataDebug_pst;    // not read in this function only set; cast is required to remove MISRA warning

    /* before configuration disable the PES for the PINs */
    Port_Rb_SetPES(PORT_PES_DISABLE);

    /* unlock the configuration registers */
    xRet = rba_Emm_ConfigurationLock(FALSE);

    if(xRet == E_OK)
    {
        /* FCCU CFG Timeout Register */
        FCCU.CFG_TO = 0x00000007u;       // 000: Time-out = 64 us ... 111: Time-out = 8.192 ms


        /* read FCCU status register */
        FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
        /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
        while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
        {

        }    // wait for idle
        FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP3;
        /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
        while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
        {

        }    // wait for success

        if((FCCU.STAT & RBA_EMM_FCCU_STATE_FLAGS) == RBA_EMM_FCCU_STATE_NORMAL)     // check for NORMAL state
        {
            /* ****************************************************************************** */
            /* set FCCU into CONFIG state */
            rba_Emm_SetConfigState();
            /* ****************************************************************************** */

            FCCU.CFG = RBA_EMM_FCCU_CFG_FOM_BI_STABLE;

#ifdef RBA_EMM_ACTIVATE_SW_RECOVERABLE_MODE
            /* Recoverable fault configuration (SW) */
            FCCU.NCF_CFG[0] = 0xFFFFFFFFu;
            FCCU.NCF_CFG[1] = 0xFFFFFFFFu;
            FCCU.NCF_CFG[2] = 0xFFFFFFFFu;
            FCCU.NCF_CFG[3] = 0xFFFFFFFFu;
#else
            /* Recoverable fault configuration (HW) */
            FCCU.NCF_CFG[0] = 0x00000000u;
            FCCU.NCF_CFG[1] = 0x00400000u;       // external error pin event --> SW;
            FCCU.NCF_CFG[2] = 0x00000000u;
            FCCU.NCF_CFG[3] = 0x00000000u;
#endif

            /* 0: FCCU moves into the FAULT state if the respective fault is enabled */
            FCCU.NCF_TOE[0] = 0x00000000u;
            FCCU.NCF_TOE[1] = 0x00000000u;
            FCCU.NCF_TOE[2] = 0x00000000u;
            FCCU.NCF_TOE[3] = 0x00000000u;

            /* Set the FCCU NCF Time-out Register to 65535 * 16 MHz = 4.095 ms */
            FCCU.NCF_TO = 0x0000FFFFu;

            /* ******************************* reaction config area ************************************************** */
            /* static configuration for the fake failure (failure 6) */
            rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     = 0x00000040u;
            rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          = 0x00000000u;
            rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        = 0x00000000u;
            rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          = 0x00000000u;
            rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   = 0x00000040u;
            rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     = 0x00000040u;
            rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32        = 0u;

            rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the Error group configuration
            /* ***************************************************** */

            /* set the FCCU configuration of the arxml configuration */
            rba_Emm_SetFccuConfiguration();

            /* ******************************************************************************************************* */

            FCCU.DELTA_T = 0x0u;     // minimum active Errorpin time 250us

            /* ****************************************************************************** */
            /* set FCCU into NORMAL state */
            rba_Emm_ResetConfigState();
            /* ****************************************************************************** */
        }
    }

    rba_Emm_RefreshAllStatusRegister();

    /* check for a trimmed device before enable the monitors */
    if(rba_Emm_CheckForTrimmedDevice() == E_OK)
    {
        /* internal temperature monitor init */
        rba_Emm_IntTempMon_Init();

        /* internal clock monitor init */
        rba_Emm_IntClockMon_Init();

        /* internal voltage monitor init */
        rba_Emm_IntVolMon_Init();
    }
    else
    {
        /* disable internal temperature monitor */
        rba_Emm_IntTempMon_Disable();
    }



    /* ECC Test correctable/uncorrectable/overflow */
//    #include "TestCd_rba_Emm.h"

//    rba_Emm_EccCorrCoreAddr_tst rba_Emm_EccCorrCoreAddr_st;
//    rba_Emm_EccUnCorrCoreAddr_tst rba_Emm_EccUnCorrCoreAddr_st;
//
//    rba_Emm_EccReadUnCorrCoreAddresses(&rba_Emm_EccUnCorrCoreAddr_st);
//    (void)rba_Emm_EccUnCorrCoreAddr_st;
//
//    TestCd_rba_Emm_EccSysRamCorrTest();
//
//    rba_Emm_EccReadCorrCoreAddresses(&rba_Emm_EccCorrCoreAddr_st);
//
//    rba_Emm_EccClearCorrCoreAddresses();
//    rba_Emm_EccClearUnCorrCoreAddresses();
//
//    rba_Emm_EccReadCorrCoreAddresses(&rba_Emm_EccCorrCoreAddr_st);
//    (void)rba_Emm_EccCorrCoreAddr_st;

    /* flash error */
//    rba_Emm_EccCorrFlashAddr_tst rba_Emm_EccCorrFlashAddr_st;
//    rba_Emm_EccUnCorrFlashAddr_tst rba_Emm_EccUnCorrFlashAddr_st;
//
//    TestCd_rba_Emm_TriggerFlashCorrEccError();
//    TestCd_rba_Emm_TriggerFlashUnCorrEccError();
//
//    rba_Emm_EccClearCorrFlashAddresses();
//
//    rba_Emm_EccReadCorrFlashAddresses(&rba_Emm_EccCorrFlashAddr_st);
//    (void)rba_Emm_EccCorrFlashAddr_st;
//
//    rba_Emm_EccClearUnCorrFlashAddresses();
//
//    rba_Emm_EccReadUnCorrFlashAddresses(&rba_Emm_EccUnCorrFlashAddr_st);
//    rba_Emm_EccReadUnCorrFlashAddresses(&rba_Emm_EccUnCorrFlashAddr_st);
//    (void)rba_Emm_EccUnCorrFlashAddr_st;
    /* ******************************************* */
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief FCCU error group configuration set function
 *
 * \param[in]   values_cpcst   configuration values for e failure group
 *
 * \return void
 *
 * This function is for setting the configuration (NMI, IRQ, Reset, ErrorPin) of the FCCU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      // JDP
 *      rba_Emm_ErrorReactionCfg_tst values;
 *      values.fccuBitPosition_u32     = 0x40201080;
 *      values.fccuNmiCfg_u32          = 0x00001000;
 *      values.fccuResetCfg_u32        = 0x00200000;
 *      values.fccuIrqCfg_u32          = 0x40000000;
 *      values.fccuNoReactionCfg_u32   = 0x00000080;
 *      values.fccuErrorPinCfg_u32     = 0x40201000;
 *      values.fccuGrpIndex_u32        = 0;
 *
 *      rba_Emm_SetBitValues(&values);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_SetBitValues(const rba_Emm_ErrorReactionCfg_tst *const values_cpcst)
{                                           /* set an error group configuration including error pin */

    // this function should only called in config state... configuration access in all other states are not possible

    boolean resetCfgBits_ab[32];
    uint32 i_u32;

    /* error enable conf */
    uint32 xFCCU_preEnableCfg_u32;

    /* error IRQ conf */
    uint32 xFCCU_preIrqCfg_u32;
    /* RF Time-out Enable Register (FCCU_RF_TOEn) */
    uint32 xFCCU_preToe_u32;        /* needed for FCCU interrupt ALARM state */

    /* error NMI conf */
    uint32 xFCCU_preNmiCfg_u32;

    /* error Reset conf */
    uint32 xFCCU_preResetCfg0_u32;
    uint32 xFCCU_preResetCfg1_u32;

    /* error pin conf */
    uint32 xFCCU_preErrPinCfg_u32;

    if(values_cpcst->fccuBitPosition_u32 > 0x0u)
    {
        /* find out the bit positions */
        for(i_u32 = 32u; i_u32 > 0u; i_u32--)
        {
            if ((values_cpcst->fccuBitPosition_u32 & (1uL << (i_u32 - 1uL))) == (1uL << (i_u32 - 1uL)))
            {
                resetCfgBits_ab[i_u32 - 1u] = !FALSE;
            }
            else
            {
                resetCfgBits_ab[i_u32 - 1u] = FALSE;
            }
        }

        /* set common lock */
        rba_BswSrv_GetLockCommon();

        /* get current error configuration */
        /* read enable configuration */
        xFCCU_preEnableCfg_u32 = FCCU.NCFE[values_cpcst->fccuGrpIndex_u32];

        /* read IRQ configuration */
        xFCCU_preIrqCfg_u32 = FCCU.IRQ_ALARM_EN[values_cpcst->fccuGrpIndex_u32];
        /* read RF Time-out Enable Register */
        xFCCU_preToe_u32 = FCCU.NCF_TOE[values_cpcst->fccuGrpIndex_u32];    /* needed for FCCU interrupt ALARM state */

        /* read NMI configuration */
        xFCCU_preNmiCfg_u32 = FCCU.NMI_EN[values_cpcst->fccuGrpIndex_u32];

        /* read Error Pin configuration */
        xFCCU_preErrPinCfg_u32 = FCCU.EOUT_SIG_EN[values_cpcst->fccuGrpIndex_u32];

        /* read Reset configuration */
        xFCCU_preResetCfg0_u32 = FCCU.NCFS_CFG[((values_cpcst->fccuGrpIndex_u32 * 2u) + 0u)];
        xFCCU_preResetCfg1_u32 = FCCU.NCFS_CFG[((values_cpcst->fccuGrpIndex_u32 * 2u) + 1u)];


        /* clear the bit positions to write */
        xFCCU_preEnableCfg_u32 &= ~values_cpcst->fccuBitPosition_u32;
        xFCCU_preIrqCfg_u32 &= ~values_cpcst->fccuBitPosition_u32;
        xFCCU_preToe_u32 &= ~values_cpcst->fccuBitPosition_u32;     /* needed for FCCU interrupt ALARM state */
        xFCCU_preNmiCfg_u32 &= ~values_cpcst->fccuBitPosition_u32;
        xFCCU_preErrPinCfg_u32 &= ~values_cpcst->fccuBitPosition_u32;

        /* clear the bit position for the resets */
        for(i_u32 = 0u; i_u32 < 16u; i_u32++)
        {
            if(resetCfgBits_ab[i_u32] == !FALSE)
            {
                xFCCU_preResetCfg0_u32 &= ~(3uL << (i_u32 * 2uL));
            }
        }
        for(i_u32 = 16u; i_u32 < 32u; i_u32++)
        {
            if(resetCfgBits_ab[i_u32] == !FALSE)
            {
                xFCCU_preResetCfg1_u32 &= ~(3uL << ((i_u32 - 16uL) * 2uL));
            }
        }

        /* create the new bit configuration */
        xFCCU_preEnableCfg_u32 |= values_cpcst->fccuNmiCfg_u32;
        xFCCU_preEnableCfg_u32 |= values_cpcst->fccuIrqCfg_u32;
        xFCCU_preEnableCfg_u32 |= values_cpcst->fccuResetCfg_u32;
        xFCCU_preEnableCfg_u32 |= values_cpcst->fccuErrorPinCfg_u32;

        xFCCU_preIrqCfg_u32    |= values_cpcst->fccuIrqCfg_u32;
        xFCCU_preToe_u32       |= values_cpcst->fccuIrqCfg_u32;     /* needed for FCCU interrupt ALARM state */

        xFCCU_preNmiCfg_u32    |= values_cpcst->fccuNmiCfg_u32;
        xFCCU_preErrPinCfg_u32 |= values_cpcst->fccuErrorPinCfg_u32;

        /* create the new reset configuration */
        for(i_u32 = 0u; i_u32 < 16u; i_u32++)
        {
            if((resetCfgBits_ab[i_u32] == !FALSE) && ((values_cpcst->fccuResetCfg_u32 & (1uL << i_u32)) == (1uL << i_u32)))
            {
                xFCCU_preResetCfg0_u32 |= (1uL << (i_u32 * 2uL));       // short reset
//                xFCCU_preResetCfg0_u32 |= (1uL << ((i_u32 * 2uL) + 1uL));       // long reset
            }
        }

        for(i_u32 = 16u; i_u32 < 32u; i_u32++)
        {
            if((resetCfgBits_ab[i_u32] == !FALSE) && ((values_cpcst->fccuResetCfg_u32 & (1uL << i_u32)) == (1uL << i_u32)))
            {
                xFCCU_preResetCfg1_u32 |= (1uL << ((i_u32 - 16uL) * 2uL));      // short reset
//                xFCCU_preResetCfg1_u32 |= (1uL << (((i_u32-16uL) * 2uL) + 1uL));      // long reset
            }
        }

        /* write the new bit configuration to the registers */
        FCCU.NCFE[values_cpcst->fccuGrpIndex_u32] = xFCCU_preEnableCfg_u32;
        FCCU.IRQ_ALARM_EN[values_cpcst->fccuGrpIndex_u32] = xFCCU_preIrqCfg_u32;
        FCCU.NCF_TOE[values_cpcst->fccuGrpIndex_u32] = xFCCU_preToe_u32;    /* needed for FCCU interrupt ALARM state */
        FCCU.NMI_EN[values_cpcst->fccuGrpIndex_u32] = xFCCU_preNmiCfg_u32;

#if (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3)   // first JDP dev3
        FCCU.EOUT_SIG_EN[values_cpcst->fccuGrpIndex_u32] = 0x00000000u;
#else
        FCCU.EOUT_SIG_EN[values_cpcst->fccuGrpIndex_u32] = xFCCU_preErrPinCfg_u32;
#endif

        /* write the new Reset configuration */
        FCCU.NCFS_CFG[((values_cpcst->fccuGrpIndex_u32 * 2u) + 0u)] = xFCCU_preResetCfg0_u32;
        FCCU.NCFS_CFG[((values_cpcst->fccuGrpIndex_u32 * 2u) + 1u)] = xFCCU_preResetCfg1_u32;

        /* release common lock */
        rba_BswSrv_ReleaseLockCommon();
    }
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief connecting the FCCU with the ErrorPin
 *
 * Connects the EMM with the Error Pin if it is needed. Otherwise the pin can be used
 * as a normal pin.
 *
 * \param[in]       mode_u8   RBA_EMM_OPENDRAIN or RBA_EMM_PUSHPULL
 *
 * \return void
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_LatchErrorPinConf(RBA_EMM_OPENDRAIN);
 *      // or
 *      rba_Emm_LatchErrorPinConf(RBA_EMM_PUSHPULL);
 * }
 * \endcode
 *
 * \note For JDP Dev4 Cut1 is not given the full functionality!!!
 ***************************************************************************************************
 */
void rba_Emm_LatchErrorPinConf(uint8 mode_u8)
{

    // no error pin functionality for dev 3
#if (MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV3)
    /* ***** */
    //TODO: error pin functionallity should be checked for the other devices/steps/cuts

    if(mode_u8 == RBA_EMM_OPENDRAIN)
    {
        FCCU.CFG |= RBA_EMM_FCCU_CFG_SET_AFTER_RESET + RBA_EMM_FCCU_CFG_OD_BIT;   // write to start FCCU functioning; FCCU acts independent of above SW control; fcc_eout[1] actve high fcc_eout[0] active low; Bi-Stable
    }

    if(mode_u8 == RBA_EMM_PUSHPULL)
    {
        FCCU.CFG &= ~((uint32)RBA_EMM_FCCU_CFG_OD_BIT);
        FCCU.CFG |= RBA_EMM_FCCU_CFG_SET_AFTER_RESET;   // write to start FCCU functioning; FCCU acts independent of above SW control; fcc_eout[1] actve high fcc_eout[0] active low; Bi-Stable
    }

    /* ***** */
#else
    /* this var is used for JDP Dev2 and JDP Dev4 */
    (void)mode_u8;
#endif

}

/* Start MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/* Start MemMap for Safety APIs */
#define RBA_EMM_START_SEC_API_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */
/**
 ***************************************************************************************************
 * \brief switches the FCCU from NORMAL state to CONFIG state (JDP specific function)
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function switches the FCCU from NORMAL state to CONFIG state. If it is switched
 * a watchdog timer run in background until the FCCU switch back to NORMAL state
 * (witch rba_Emm_ResetConfigState() for example) in a specific time. If not an error occurred!!!
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_SetConfigState();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_SetConfigState(void)
{
    uint32 tmp_u32;
    /* ****************************************************************************** */
    /* set FCCU into CONFIG state */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle

    /* set common lock */
    rba_BswSrv_GetLockCommon();

    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle

    tmp_u32 = FCCU.CTRL;
    FCCU.CTRLK = RBA_EMM_FCCU_CTRLK_OP1;            // Set the FCCU into the CONFIG state [OP1]
    FCCU.CTRL = (tmp_u32 | RBA_EMM_FCCU_CTRL_OP1);  // this command do not work with |=
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while(((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS))
    {

    } // wait for success

    /* release common lock */
    rba_BswSrv_ReleaseLockCommon();
    /* ****************************************************************************** */
}

/**
 ***************************************************************************************************
 * \brief switches the FCCU from CONFIG state to NORMAL state (JDP specific function)
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function is needed to switch the FCCU back in NORMAL state in a defined time.
 * See also the description of rba_Emm_SetConfigState().
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_ResetConfigState();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_ResetConfigState(void)
{
    uint32 tmp_u32;
    /* ****************************************************************************** */
    /* set FCCU into NORMAL state */

    /* set common lock */
    rba_BswSrv_GetLockCommon();

    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle

    tmp_u32 = FCCU.CTRL;
    FCCU.CTRLK = RBA_EMM_FCCU_CTRLK_OP2;            // Set the FCCU into the NORMAL state [OP2]
    FCCU.CTRL = (tmp_u32 | RBA_EMM_FCCU_CTRL_OP2);  // this command do not work with |=
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while(((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS))
    {

    } // wait for success

    /* release common lock */
    rba_BswSrv_ReleaseLockCommon();
    /* ****************************************************************************** */
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief a function to refresh the different status registers of the FCCU
 *
 * \param[in,out]   void
 *
 * \return  void
 *
 * Not all FCCU status register are refreshed automatically. For this case is this function.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_RefreshAllStatusRegister();
 * }
 * \endcode
 *
 * \note Move to private functions because workaround.
 ***************************************************************************************************
 */
void rba_Emm_RefreshAllStatusRegister(void)
{

    /* read FCCU status register */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP3;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* read N2AF status register */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP4;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* read A2FF status register */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP5;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* read N2FF status register */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP6;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* read F2AF status register */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP7;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* read the alarm status register (RF) */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP10;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* read the ALARM timer */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP17;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* read the CFG timer */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP19;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

}

/**
 ***************************************************************************************************
 * \brief generates a fake failure in the FCCU
 *
 * \param[in]   failureNo_u32   0..127 but there are only 0..55 implemented
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * This function can be used to create a "fake" failure for any error that is defined in the FCCU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_FakeFailureSet(12);     // for failure No. 12
 * }
 * \endcode
 *
 * \note Failures 16..24 are not functional (HW Err 7960). Errors should be tested trough the
 *       function rba_Emm_EccCreateRamFailure()!
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_FakeFailureSet(uint32 failureNo_u32)
{
    Std_ReturnType xRet = E_OK;

    if(failureNo_u32 < 56u)
    {
        FCCU.NCFF = failureNo_u32;      // actuel range 0..55 (0..127)
    }
    else
    {
        xRet = E_NOT_OK;
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief FCCU set configuration lock/unlock function
 *
 * \param[in]       state   TRUE = lock; FALSE = unlock
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * This function is for unlocking or locking the configuration register of the FCCU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_ConfigurationLock(TRUE);     // lock the configuration
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_ConfigurationLock(boolean state_b)
{
    Std_ReturnType xRet = E_OK;

    /* check write access to the keys register */
    if(state_b == FALSE)
    {
        FCCU.TRANS_LOCK = RBA_EMM_FCCU_CONF_UNLOCK;
    }

    if(state_b != FALSE)
    {
        FCCU.TRANS_LOCK = RBA_EMM_FCCU_CONF_LOCK;
    }

    /* check not possible because register value only writable */
    return xRet;
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief get rba_Emm_Data_pst address function
 *
 * \param[in,out]   void
 *
 * \retval  rba_Emm_Data_tst*       pointer to the rba_Emm_Data_st in fix ram
 *
 * This function tries to get a valid address for the rba_Emm_Data_pst.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_Data_tst *rba_Emm_Data_pst;
 *
 *      rba_Emm_Data_pst = rba_Emm_GetFixRamDataPointer();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
rba_Emm_Data_tst* rba_Emm_GetFixRamDataPointer(void)
{
    uint32 addrInfBlk_u32;
    rba_MemLay_InfoTable_tst *InfTab_EntryPtr_pst;

    addrInfBlk_u32 = 0x0u;
    /* get the address of the global SWReset environment variable */

    if (rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID, 0x0087, &InfTab_EntryPtr_pst) == E_OK)
    {
        /* MR12 RULE 11.4, 11.6 VIOLATION: cast cannot be avoided here */
        addrInfBlk_u32 = (uint32)InfTab_EntryPtr_pst->adrInfTabCont_pv;
    }
    else
    {
        addrInfBlk_u32 = 0;
    }

    /* MR12 RULE 11.4, 11.6 VIOLATION: cast cannot be avoided here */
    return (rba_Emm_Data_tst *)addrInfBlk_u32;
}

/**
 ***************************************************************************************************
 * \brief clears all error flags in the FCCU
 *
 * \param[in,out]   void
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * This function clears all status flags in the different failure status registers.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_ErrorFlagsClearAll();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_ErrorFlagsClearAll(void)
{
    Std_ReturnType xRet = E_OK;
    uint32 i_u32;

    rba_Emm_Data_tst *rba_Emm_Data_pst;

    /* set common lock */
    rba_BswSrv_GetLockCommon();

    /* read the alarm status register (RF) */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle

    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP10;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* clear the alarm status register */
    for(i_u32 = 0u; i_u32 < 4u; i_u32++)
    {
        FCCU.NCFK = RBA_EMM_FCCU_RECOV_FAULT_KEY;
        FCCU.NCFS[i_u32] = 0xFFFFFFFFu;
        /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
        while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
        {

        }   // wait for success
    }

    /* read the alarm status register back */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP10;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* clear also the saved status register values in fix-ram */
    rba_Emm_Data_pst = rba_Emm_GetFixRamDataPointer();
    if(NULL_PTR != rba_Emm_Data_pst)
    {
        rba_Emm_Data_pst->fccuRegisterS0_u32 = 0x0u;
        rba_Emm_Data_pst->fccuRegisterS1_u32 = 0x0u;
        rba_Emm_Data_pst->fccuRegisterS2_u32 = 0x0u;
        rba_Emm_Data_pst->fccuRegisterS3_u32 = 0x0u;

        rba_Emm_Data_pst->fccuRegisterS0comp_u32 = ~(rba_Emm_Data_pst->fccuRegisterS0_u32);
        rba_Emm_Data_pst->fccuRegisterS1comp_u32 = ~(rba_Emm_Data_pst->fccuRegisterS1_u32);
        rba_Emm_Data_pst->fccuRegisterS2comp_u32 = ~(rba_Emm_Data_pst->fccuRegisterS2_u32);
        rba_Emm_Data_pst->fccuRegisterS3comp_u32 = ~(rba_Emm_Data_pst->fccuRegisterS3_u32);
    }

    /* release common lock */
    rba_BswSrv_ReleaseLockCommon();

    for(i_u32 = 0u; i_u32 < 4u; i_u32++)
    {
        if(FCCU.NCFS[i_u32] != 0x0u)
        {
            xRet = E_NOT_OK;
        }
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief clears one or more error flags in a specific register in the FCCU
 *
 * \param[in]       regIndex    the index which failure status register to be edit (JDP 0..3; IFX 0..7)
 * \param[in]       regValue    the value with one or more bits that should be clear
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * This function clears one or more error flags in a specific failure status register.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      uint32 regIndex = 1;
 *      uint32 regValue = 0xB31AC9F4;
 *      xRet = rba_Emm_ErrorFlagsClear(regIndex, regValue);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_ErrorFlagsClear(uint32 regIndex_u32, uint32 regValue_u32)
{
    Std_ReturnType xRet = E_OK;
    rba_Emm_Data_tst *rba_Emm_Data_pst;

    /* set common lock */
    rba_BswSrv_GetLockCommon();

    /* read the alarm status register (RF) */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle

    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP10;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success


    /* clear the alarm status register */
    FCCU.NCFK = RBA_EMM_FCCU_RECOV_FAULT_KEY;
    FCCU.NCFS[regIndex_u32] = regValue_u32;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success


    /* read the alarm status register back */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP10;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* clear also the saved status register values in fix-ram */
    rba_Emm_Data_pst = rba_Emm_GetFixRamDataPointer();
    if(NULL_PTR != rba_Emm_Data_pst)
    {
        switch(regIndex_u32)
        {
            case 0u:
            {
                rba_Emm_Data_pst->fccuRegisterS0_u32 &= ~(regValue_u32);
                rba_Emm_Data_pst->fccuRegisterS0comp_u32 = ~(rba_Emm_Data_pst->fccuRegisterS0_u32);
                break;
            }
            case 1u:
            {
                rba_Emm_Data_pst->fccuRegisterS1_u32 &= ~(regValue_u32);
                rba_Emm_Data_pst->fccuRegisterS1comp_u32 = ~(rba_Emm_Data_pst->fccuRegisterS1_u32);
                break;
            }
            case 2u:
            {
                rba_Emm_Data_pst->fccuRegisterS2_u32 &= ~(regValue_u32);
                rba_Emm_Data_pst->fccuRegisterS2comp_u32 = ~(rba_Emm_Data_pst->fccuRegisterS2_u32);
                break;
            }
            case 3u:
            {
                rba_Emm_Data_pst->fccuRegisterS3_u32 &= ~(regValue_u32);
                rba_Emm_Data_pst->fccuRegisterS3comp_u32 = ~(rba_Emm_Data_pst->fccuRegisterS3_u32);
                break;
            }
            default:
            {
                // unknown status register index
                break;
            }
        }
    }

    /* release common lock */
    rba_BswSrv_ReleaseLockCommon();

    if((FCCU.NCFS[regIndex_u32] & regValue_u32) != 0x0u)
    {
        xRet = E_NOT_OK;
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief FCCU set permanent lock function
 *
 * \param[in,out]   void
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * This function locks the configuration register of the FCCU permanently until Reset.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_PermanentLock();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_PermanentLock(void)
{
    Std_ReturnType xRet = E_OK;

    FCCU.PERMNT_LOCK = RBA_EMM_FCCU_PERM_LOCK;          // locks the configuration register permanently until reset

    /* check not possible because register value only writable */
    return xRet;
}

/**
 ***************************************************************************************************
 * \brief releases the ErrorPin
 *
 * Releases the ErrorPin and set him to high.
 *
 * \param[in]   key_u32     RBA_EMM_ERROR_PIN_RELEASE_KEY
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *
 *      xRet = rba_Emm_ErrorPinRelease(RBA_EMM_ERROR_PIN_RELEASE_KEY);
 * }
 * \endcode
 *
 * \attention This function may only be used under common lock!!!
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_ErrorPinRelease(uint32 value_u32)
{
    Std_ReturnType xRet = E_NOT_OK;

    /* check for EMM state and error pin state */

    /* set common lock */
    rba_BswSrv_GetLockCommon();

    /* read FCCU status register */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle

    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP3;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* release common lock */
    rba_BswSrv_ReleaseLockCommon();

    if(value_u32 == RBA_EMM_ERROR_PIN_RELEASE_KEY)
    {
        if((FCCU.STAT & RBA_EMM_FCCU_STATE_FLAGS) == RBA_EMM_FCCU_STATE_NORMAL)     // check for NORMAL state
        {
            xRet = E_OK;
        }
    }
    else
    {
        xRet = E_NOT_OK;
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief activates the ErrorPin
 *
 * Activates the ErrorPin and set him to low.
 * This function only works if the FCCU is in a FAULT free state --> NORMAL state.
 * For this function it is important that the configuration lock isn't activated.
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_ConfigurationLock(FALSE);
 *      rba_Emm_ErrorPinActivate();
 *      rba_Emm_ConfigurationLock(TRUE);
 * }
 * \endcode
 *
 * \attention This function may only be used under common lock!!!
 ***************************************************************************************************
 */
void rba_Emm_ErrorPinActivate(void)
{
    rba_Emm_ErrorReactionCfg_tst rba_Emm_ErrorReactionCfg_st;

    /* configure and make a fake error to activate the error pin */

    /* set common lock */
    rba_BswSrv_GetLockCommon();

    /* read FCCU status register */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle

    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP3;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* release common lock */
    rba_BswSrv_ReleaseLockCommon();

    /* check for EMM state and error pin state !!! */
    if((FCCU.STAT & RBA_EMM_FCCU_STATE_FLAGS) == RBA_EMM_FCCU_STATE_NORMAL)     // check for NORMAL state
    {
        rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     = 0x00000040u;
        rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   = 0x00000040u;
        rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     = 0x00000040u;
        rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32        = 0u;

        /* ****************************************************************************** */
        /* set FCCU into CONFIG state */
        rba_Emm_SetConfigState();
        /* ****************************************************************************** */

        rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the Error group configuration

        /* ****************************************************************************** */
        /* set FCCU into NORMAL state */
        rba_Emm_ResetConfigState();
        /* ****************************************************************************** */
    }

    /* create the fake failure */
    (void)rba_Emm_FakeFailureSet(6);
}

/**
 ***************************************************************************************************
 * \brief Reset Function with ErrorPin
 *
 * This function creates a failure in the EMM with a software reset and ErrorPin as result.
 * This function only works if the FCCU is in a FAULT free state --> NORMAL state.
 * For this function it is important that the configuration lock isn't activated.
 *
 * \param[in,out]   void
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *
 *      xRet = rba_Emm_ResetSoftwareAlarm();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_TriggerSoftwareAlarmReset(void)
{
    Std_ReturnType xRet = E_OK;

    rba_Emm_ErrorReactionCfg_tst rba_Emm_ErrorReactionCfg_st;

    /* set common lock */
    rba_BswSrv_GetLockCommon();

    /* read FCCU status register */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle

    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP3;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* release common lock */
    rba_BswSrv_ReleaseLockCommon();

    if((FCCU.STAT & RBA_EMM_FCCU_STATE_FLAGS) == RBA_EMM_FCCU_STATE_NORMAL)     // check for NORMAL state
    {
        rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     = 0x00000040u;
        rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          = 0x00000040u;
        rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     = 0x00000040u;
        rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32        = 0u;

        /* ****************************************************************************** */
        /* set FCCU into CONFIG state */
        rba_Emm_SetConfigState();
        /* ****************************************************************************** */

        rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the Error group configuration

        /* ****************************************************************************** */
        /* set FCCU into NORMAL state */
        rba_Emm_ResetConfigState();
        /* ****************************************************************************** */

        xRet = E_OK;
    }
    else
    {
        xRet = E_NOT_OK;
    }

    /* create the fake failure */
    (void)rba_Emm_FakeFailureSet(6);

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief reads the error flags of the FCCU
 *
 * \param[in,out]   void
 *
 * \retval  rba_Emm_ErrorStatusFlags_tst    structure with all error flag values
 *
 * This function reads the failure groups error flags and save it in a structure.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_ErrorStatusFlags_tst rba_Emm_ErrorStatusFlags_st;
 *      rba_Emm_ErrorStatusFlags_st = rba_Emm_ReadErrorStatusFlags();
 * }
 * \endcode
 *
 * \attention This function may only be used under common lock!!!
 ***************************************************************************************************
 */
rba_Emm_ErrorStatusFlags_tst rba_Emm_ReadErrorStatusFlags(void)
{
    rba_Emm_ErrorStatusFlags_tst rba_Emm_ErrorStatusFlags_st;

    rba_Emm_Data_tst *rba_Emm_Data_pst;

    /* set common lock */
    rba_BswSrv_GetLockCommon();

    /* read the alarm status register (RF) */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle

    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP10;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* clear also the saved status register values in fix-ram */
    rba_Emm_Data_pst = rba_Emm_GetFixRamDataPointer();
    if(NULL_PTR != rba_Emm_Data_pst)
    {
        if((rba_Emm_Data_pst->fccuRegisterS0_u32 == ~(rba_Emm_Data_pst->fccuRegisterS0comp_u32)) &&
           (rba_Emm_Data_pst->fccuRegisterS1_u32 == ~(rba_Emm_Data_pst->fccuRegisterS1comp_u32)) &&
           (rba_Emm_Data_pst->fccuRegisterS2_u32 == ~(rba_Emm_Data_pst->fccuRegisterS2comp_u32)) &&
           (rba_Emm_Data_pst->fccuRegisterS3_u32 == ~(rba_Emm_Data_pst->fccuRegisterS3comp_u32))
          )
        {
            rba_Emm_ErrorStatusFlags_st.rfStatus0_u32 = (FCCU.NCFS[0] | rba_Emm_Data_pst->fccuRegisterS0_u32);
            rba_Emm_ErrorStatusFlags_st.rfStatus1_u32 = (FCCU.NCFS[1] | rba_Emm_Data_pst->fccuRegisterS1_u32);
            rba_Emm_ErrorStatusFlags_st.rfStatus2_u32 = (FCCU.NCFS[2] | rba_Emm_Data_pst->fccuRegisterS2_u32);
            rba_Emm_ErrorStatusFlags_st.rfStatus3_u32 = (FCCU.NCFS[3] | rba_Emm_Data_pst->fccuRegisterS3_u32);
        }
        else
        {
            /* invalid saved data from BootCtrl --> clear structure data and perform a software reset */
            rba_Emm_Data_pst->fccuRegisterS0_u32 = 0x0u;
            rba_Emm_Data_pst->fccuRegisterS1_u32 = 0x0u;
            rba_Emm_Data_pst->fccuRegisterS2_u32 = 0x0u;
            rba_Emm_Data_pst->fccuRegisterS3_u32 = 0x0u;

            rba_Emm_Data_pst->fccuRegisterS0comp_u32 = ~(rba_Emm_Data_pst->fccuRegisterS0_u32);
            rba_Emm_Data_pst->fccuRegisterS1comp_u32 = ~(rba_Emm_Data_pst->fccuRegisterS1_u32);
            rba_Emm_Data_pst->fccuRegisterS2comp_u32 = ~(rba_Emm_Data_pst->fccuRegisterS2_u32);
            rba_Emm_Data_pst->fccuRegisterS3comp_u32 = ~(rba_Emm_Data_pst->fccuRegisterS3_u32);

            /* needed to remove compiler warning */
            rba_Emm_ErrorStatusFlags_st.rfStatus0_u32 = 0x0u;
            rba_Emm_ErrorStatusFlags_st.rfStatus1_u32 = 0x0u;
            rba_Emm_ErrorStatusFlags_st.rfStatus2_u32 = 0x0u;
            rba_Emm_ErrorStatusFlags_st.rfStatus3_u32 = 0x0u;

            rba_Reset_Request(RBA_EMM_RESET_GROUP, RBA_EMM_INVALID_STAT_RESET, 0);
        }
    }
    else
    {
        rba_Emm_ErrorStatusFlags_st.rfStatus0_u32 = FCCU.NCFS[0];
        rba_Emm_ErrorStatusFlags_st.rfStatus1_u32 = FCCU.NCFS[1];
        rba_Emm_ErrorStatusFlags_st.rfStatus2_u32 = FCCU.NCFS[2];
        rba_Emm_ErrorStatusFlags_st.rfStatus3_u32 = FCCU.NCFS[3];
    }

    /* release common lock */
    rba_BswSrv_ReleaseLockCommon();

    return rba_Emm_ErrorStatusFlags_st;
}

/**
 ***************************************************************************************************
 * \brief reads the state of the FCCU
 *
 * \param[in,out]   void
 *
 * \return uint8        <br>
 *                      <br>RBA_EMM_FCCU_STATE_NORMAL   --> NORMAL state
 *                      <br>RBA_EMM_FCCU_STATE_CONFIG   --> CONFIG state
 *                      <br>RBA_EMM_FCCU_STATE_ALARM    --> ALARM state
 *                      <br>RBA_EMM_FCCU_STATE_FAULT    --> FAULT state
 *                      <br>RBA_EMM_E_FCCU_STATE_ERROR  --> undefined state
 *
 * This function reads the current state of the FCCU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint8 xRet;
 *      xRet = rba_Emm_GetEmmState();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
uint8 rba_Emm_GetEmmState(void)
{
    /* set common lock */
    rba_BswSrv_GetLockCommon();

    /* read FCCU status register */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle

    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP3;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* release common lock */
    rba_BswSrv_ReleaseLockCommon();

    switch(FCCU.STAT & RBA_EMM_FCCU_STATE_FLAGS)        // check SMU for the same flag check
    {
        case RBA_EMM_FCCU_STATE_NORMAL:
            rba_Emm_StatesId_st.rba_Emm_FccuStateId_en = RBA_EMM_FCCU_STATE_NORMAL_E;
            break;
        case RBA_EMM_FCCU_STATE_CONFIG:
            rba_Emm_StatesId_st.rba_Emm_FccuStateId_en = RBA_EMM_FCCU_STATE_CONFIG_E;
            break;
        case RBA_EMM_FCCU_STATE_ALARM:
            rba_Emm_StatesId_st.rba_Emm_FccuStateId_en = RBA_EMM_FCCU_STATE_ALARM_E;
            break;
        case RBA_EMM_FCCU_STATE_FAULT:
            rba_Emm_StatesId_st.rba_Emm_FccuStateId_en = RBA_EMM_FCCU_STATE_FAULT_E;
            break;
        default:
            rba_Emm_StatesId_st.rba_Emm_FccuStateId_en = RBA_EMM_E_FCCU_STATE_ERROR_E;
            break;
    }

    return (uint8)rba_Emm_StatesId_st.rba_Emm_FccuStateId_en;
}

/**
 ***************************************************************************************************
 * \brief reads the state of the error pin of the FCCU
 *
 * \param[in,out]   void
 *
 * \return uint8            <br>
 *                          <br>RBA_EMM_FCCU_PHYS_ERR_PIN_LOW   --> error pin activated
 *                          <br>RBA_EMM_FCCU_PHYS_ERR_PIN_HIGH  --> error pin released
 *
 * This function reads the state of the error pin of the FCCU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint8 xRet;
 *      xRet = rba_Emm_GetErrorPinState();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
uint8 rba_Emm_GetErrorPinState(void)
{
    /* set common lock */
    rba_BswSrv_GetLockCommon();

    /* read FCCU status register */
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP15;     // set idle
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != 0x0u)
    {

    }    // wait for idle
    FCCU.CTRL |= RBA_EMM_FCCU_CTRL_OP3;
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((FCCU.CTRL & RBA_EMM_FCCU_CTRL_OPS_SUCCESS) != RBA_EMM_FCCU_CTRL_OPS_SUCCESS)
    {

    }    // wait for success

    /* release common lock */
    rba_BswSrv_ReleaseLockCommon();

    if((FCCU.STAT & RBA_EMM_FCCU_PHYS_ERR_PIN_FLAGS) == RBA_EMM_FCCU_PHYS_ERR_PIN_LOW)
    {
        rba_Emm_StatesId_st.rba_Emm_ErrorPinStateId_en = RBA_EMM_ERROR_PIN_LOW_E;
    }
    else        // RBA_EMM_FCCU_PHYS_ERR_PIN_HIGH
    {
        rba_Emm_StatesId_st.rba_Emm_ErrorPinStateId_en = RBA_EMM_ERROR_PIN_HIGH_E;
    }

    return (uint8)rba_Emm_StatesId_st.rba_Emm_ErrorPinStateId_en;
}

/**
 ***************************************************************************************************
 * \brief FCCU port emergency stop enable function
 *
 * \param[in]   key_u32     RBA_EMM_ENABLE_PES_KEY     non trivial key == 0xDEADD00D
 *
 * \return void
 *
 * Enables the Port Emergency Stop functionality.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EnablePES(RBA_EMM_ENABLE_PES_KEY);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_EnablePES(uint32 key_u32)
{
    if(key_u32 == RBA_EMM_ENABLE_PES_KEY)
    {
        /* enable PES direct in Port */
        Port_Rb_SetPES(PORT_PES_ENABLE);
    }
}

/**
 ***************************************************************************************************
 * \brief FCCU port emergency stop disable function
 *
 * \param[in]   key_u32     RBA_EMM_DISABLE_PES_KEY     non trivial key == 0xDEADBABE
 *
 * \return void
 *
 * Disables the Port Emergency Stop functionality.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_DisablePES(RBA_EMM_DISABLE_PES_KEY);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_DisablePES(uint32 key_u32)
{
    if(key_u32 == RBA_EMM_DISABLE_PES_KEY)
    {
        /* disable PES direct in Port */
        Port_Rb_SetPES(PORT_PES_DISABLE);
    }

}

/**
 ***************************************************************************************************
 * \brief Lock Step Core error creation function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function creates a lock step core failure.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_CreateLockStepFault();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_CreateLockStepFault(void)
{
    (void)rba_Emm_FakeFailureSet(51u);
}

/**
 ***************************************************************************************************
 * \brief debugger detection and reconfiguration of the lockstep core error reaction
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function checks if the debugger is connected and if it is connected the lockstep core
 * error reaction will be turn off.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_DebugConfiguration();
 * }
 * \endcode
 *
 * \note This function is for the cyclic checks if the debugger is connected during running.
 ***************************************************************************************************
 */
void rba_Emm_DebugConfiguration(void)
{
    rba_Emm_ErrorReactionCfg_tst rba_Emm_ErrorReactionCfg_st;

    static uint8 rba_Emm_debuggerAlreadySetFlag_u8 = 0u;

    /* MR12 RULE 13.5 VIOLATION: called functions has no side effects */
    if((Mcu_Rb_DetectDebugger() != FALSE) && (rba_Emm_GetEmmState() == 0x0u) && (rba_Emm_debuggerAlreadySetFlag_u8 == 0x0u))
    {
        (void)rba_Emm_ConfigurationLock(FALSE);       // unlock the configuration

        /* ****************************************************************************** */
        /* set FCCU into CONFIG state */
        rba_Emm_SetConfigState();
        /* ****************************************************************************** */

#if(MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
        /* disable RCCU_Core0_ALARM, RCCU_Core1_ALARM and RCCU_Core2_ALARM (error 10,11,12) error reaction for debugging */
        rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     = 0x00001C00u;
        rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   = 0x00001C00u;
        rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32        = 0u;

        rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the Error group configuration
#else
        /* disable RCCU_0 and RCCU_1 (error 10 and 11) error reaction for debugging */
        rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     = 0x00000C00u;
        rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   = 0x00000C00u;
        rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32        = 0u;

        rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the Error group configuration

        /* also disable XBIC error (error 35 and 40) if debugger is connected --> workaround for e6994*/
        rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     = 0x000C0108u;
        rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   = 0x000C0108u;
        rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32        = 1u;

        rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the Error group configuration
#endif

        /* ****************************************************************************** */
        /* set FCCU into NORMAL state */
        rba_Emm_ResetConfigState();
        /* ****************************************************************************** */

        rba_Emm_debuggerAlreadySetFlag_u8 = 0x1u;
    }
}

/**
 ***************************************************************************************************
 * \brief FCCU set glitch filter bypass on/off function
 *
 * \param[in]       state   TRUE = bypassed; FALSE = not bypassed
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * With this function it is possible to set or reset the glitch filter bypass.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_SetGlitchBypass(TRUE);     // glitch filter bypassed
 * }
 * \endcode
 *
 * \note This function is for the external error pin event workaround.
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_SetGlitchBypass(boolean state_b)
{
    Std_ReturnType xRet = E_NOT_OK;

    /* set common lock */
    rba_BswSrv_GetLockCommon();

    if(state_b == FALSE)    // not bypassed
    {
        FCCU.CTRL &= ~(RBA_EMM_FCCU_CTRL_GLITCHFIL_BY);

        if((FCCU.CTRL & RBA_EMM_FCCU_CTRL_GLITCHFIL_BY) == RBA_EMM_FCCU_CTRL_GLITCHFIL_NOT_BY)
        {
            xRet = E_OK;
        }
    }
    else                    // bypassed
    {
        FCCU.CTRL |= RBA_EMM_FCCU_CTRL_GLITCHFIL_BY;

        if((FCCU.CTRL & RBA_EMM_FCCU_CTRL_GLITCHFIL_BY) == RBA_EMM_FCCU_CTRL_GLITCHFIL_BY)
        {
            xRet = E_OK;
        }
    }

    /* release common lock */
    rba_BswSrv_ReleaseLockCommon();

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief function to set the port driver strength and weak pull up
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function set the driver strength and weak pull up for the error pin.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_SetErrorPinStrengthAndPullUp();
 * }
 * \endcode
 *
 * \note This function is for the external error pin event workaround.
 ***************************************************************************************************
 */
void rba_Emm_SetErrorPinStrengthAndPullUp(void)
{
    SIUL2_PD.MSCR[27] &= ~(0x70010000u);     // clear cfg: Strong; Weak pullup
//    SIUL2_PD.MSCR[27] |= 0x20010000;        // set cfg: Strong; Weak pullup
    SIUL2_PD.MSCR[27] |= 0x20000000u;        // set cfg: Strong; Weak pullup
}

/**
 ***************************************************************************************************
 * \brief function to get the glitch filter bypass state
 *
 * \param[in,out]   void
 *
 * \return uint32       RBA_EMM_FCCU_CTRL_GLITCHFIL_NOT_BY
 *                      RBA_EMM_FCCU_CTRL_GLITCHFIL_BY
 *
 * This function gives the state of the glitch filter back.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint32 returnValue;
 *      returnValue = rba_Emm_GetGlitchBypassState();
 * }
 * \endcode
 *
 * \note This function is for the external error pin event workaround.
 ***************************************************************************************************
 */
uint32 rba_Emm_GetGlitchBypassState(void)
{
    uint32 returnValue;

    if((FCCU.CTRL & RBA_EMM_FCCU_CTRL_GLITCHFIL_BY) == RBA_EMM_FCCU_CTRL_GLITCHFIL_NOT_BY)  // not bypassed
    {
        returnValue = RBA_EMM_FCCU_CTRL_GLITCHFIL_NOT_BY;
    }
    else                                                                                    // bypassed
    {
        returnValue = RBA_EMM_FCCU_CTRL_GLITCHFIL_BY;
    }

    return returnValue;
}

/**
 ***************************************************************************************************
 * \brief check function for trimmed or not trimmed devices
 *
 * \param[in,out]   void
 *
 * \retval  E_OK        device is trimmed
 * \retval  E_NOT_OK    device is not trimmed
 *
 * This function checks for trimmed or not trimmed devices.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_CheckForTrimmedDevice();
 * }
 * \endcode
 *
 * \note This function is needed for the temperature/clock/voltage monitoring.
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_CheckForTrimmedDevice(void)
{
    Std_ReturnType xRet;
    uint32 temp_32;

    (void)rba_Emm_CheckForTrimmedDeviceFlag_u32;    // not needed for JDP at the moment

    /* read UID location 0x004000B4 for trim indicator flags */
    /* MISRA RULE 1.1,9.1 VIOLATION: this pointer cast is needed at this position */
    temp_32 = *(volatile uint32*)0x004000B4;

    /* 0xA for TSENS Trimmed ,0xF untrimmed
     * 0xA for ADCBG Trimmed ,0xF untrimmed
     * 0xA for Compcell Trimmed ,0xF untrimmed
     * 0xA for PMC Trimmed ,0xF untrimmed
     * 0xA for IRC16M Trimmed ,0xF untrimmed */
    if((temp_32 & 0x00FFFFF0u) == 0x00AAAAA0u)    // --> 0x00AAAAA0
    {
        xRet = E_OK;        // device is trimmed
    }
    else
    {
        xRet = E_NOT_OK;    // device is not trimmed
    }

    return xRet;
}

/* Stop MemMap for Safety APIs */
#define RBA_EMM_STOP_SEC_API_CODE
#include "rba_Emm_MemMap.h"
/* *************************** */



/* (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) */
#endif
/* ************************************** */


#if ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1))

#include RBA_REG_SMU_H      // SMU hardware specific addressing inclusion
#include RBA_REG_SCU_H      // SCU hardware specific addressing inclusion

/*
 ***************************************************************************************************
 * Global Variables
 ***************************************************************************************************
 */

/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/**
 ***************************************************************************************************
 * \brief SMU initialization function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function initialize the SMU with the given pre compiled configurations (arxml).
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_Init();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_Init(void)
{
    Std_ReturnType xRet = E_OK;
    rba_Emm_ErrorReactionCfg_tst rba_Emm_ErrorReactionCfg_st;

    rba_Emm_DataDebug_pst = rba_Emm_GetFixRamDataPointer();
    (void)rba_Emm_DataDebug_pst;

    /* SCU reset configuration check; if not configured... than do this now. */
    if((SCU.RSTCON & 0x000000C0u) != (uint32)RBA_EMM_SCU_RESET_CONF)
    {
        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();
        /* application reset for SW reset, application reset for SMU, disable ESR0 reset */
        SCU.RSTCON &= ~(0x000000C0uL);            // clear the flags first before configuration set
        SCU.RSTCON |= RBA_EMM_SCU_RESET_CONF;   /* application reset for SW reset, application reset for SMU, disable ESR0 reset */
        /* Set ENDINIT */
        Mcu_Rb_SetEndInitSfty();
    }

    /* needed for reset */
    if((SCU.STSTAT & RBA_EMM_SCU_LUDIS_STAT_BIT) != RBA_EMM_SCU_LUDIS_STAT_BIT)
    {
        SCU.SYSCON |= RBA_EMM_SCU_LUDIS_SYSCON_BIT;
    }

    /* needed for NMI functionality in the SMU */
    if((SCU.TRAPDIS & 0x00000008u) == 0x00000008u)        // if SMUT trap request is disabled... enable it!
    {
        /* Reset ENDINIT */
        Mcu_Rb_ResetEndInit();
        SCU.TRAPDIS &= ~(0x00000008uL);       // enables the NMI generation for the SMU
        /* Set ENDINIT */
        Mcu_Rb_SetEndInit();
    }

    /* before configuration disable the PES for the PINs */
    Port_Rb_SetPES(PORT_PES_DISABLE);

    /* configuration lock (0x000000BC) */
    if((SMU.KEYS & RBA_EMM_KEYS_CFGLCK) != RBA_EMM_KEYS_CFGLCK)
    {
        xRet = rba_Emm_ConfigurationLock(FALSE);        // 0xBC is already written in the SB SMU init
    }

    /* if state machine in START state switch to RUN state */
    if((xRet == E_OK) && ((SMU.DBG & RBA_EMM_DBG_SSM_BITS) == RBA_EMM_DBG_SSM_START))
    {
        /* SMU_Start(ARG) makes the SMU state machine to go to RUN state
         * SMU_Start(ARG)-> write 0x0 to SMU_CMD */
        xRet = rba_Emm_CmdWrite(RBA_EMM_CMD_START);             // write start command
    }

    if(xRet == E_OK)
    {
        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();

        /* setup the RTC */
        SMU.RTC = 0x003FFF01;       // 0x003FFF01 default value of the RTC configuration

        /* setup the FSP */
        SMU.FSP = RBA_EMM_FSP_RESET_VALUE;      // bi stable

        /* example FAULT to RUN State Transition */
        SMU.AGC = RBA_EMM_AGC_ENA_FAULT_TO_RUN;

        /* Set ENDINIT */
        Mcu_Rb_SetEndInitSfty();

        rba_Emm_SetPesEnConfiguration();        // config through ParamDef

        /* static configuration for software alarm 0 */
        rba_Emm_ErrorReactionCfg_st.almGrpBitPosition_u32   = 0x00000001;
        rba_Emm_ErrorReactionCfg_st.almGrpCf0_u32           = 0x00000000;
        rba_Emm_ErrorReactionCfg_st.almGrpCf1_u32           = 0x00000001;
        rba_Emm_ErrorReactionCfg_st.almGrpCf2_u32           = 0x00000001;
        rba_Emm_ErrorReactionCfg_st.almGrpErrorPin_u32      = 0x00000001;
        rba_Emm_ErrorReactionCfg_st.almGrpIndex_u32         = 5;

        rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the ALM group configuration

        /* set the chosen error reaction configuration */
        rba_Emm_SetSmuConfiguration();     // call the generated configuration function (rba_Emm_Cfg.c)

        if((SMU.PCTL & RBA_EMM_PCTL_LATCH_BITS) == RBA_EMM_PCTL_LATCH_BITS)
        {

            /* configure PES functionality for SMU */
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            /* enable PES in SMU */
            SMU.FSP |= RBA_EMM_FSP_PES_BIT;

            SCU.EMSR |= RBA_EMM_SCU_EMSR_POL_LOW + RBA_EMM_SCU_EMSR_ENON_ENA;     // POL (Input Polarity) --> Input is active low; ENON (Enable ON) --> Setting of EMSF is enabled

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();

            /* set EMSFM for PES event */
            if((SMU.STS & RBA_EMM_STS_FSP0_BIT) != RBA_EMM_STS_FSP0_BIT)
            {
                /* Reset Safety ENDINIT */
                Mcu_Rb_ResetEndInitSfty();

                SCU.EMSR |= RBA_EMM_SCU_EMSFM_SET;

                /* Set ENDINIT */
                Mcu_Rb_SetEndInitSfty();
            }
            else
            {
                // error pin is in high state...
            }
            /* *********************** */
        }

        /* lock the configuration */
        if((SMU.KEYS & RBA_EMM_KEYS_CFGLCK) == RBA_EMM_KEYS_CFGLCK)
        {
            xRet = rba_Emm_ConfigurationLock(TRUE);
        }

        /* access rights for SMU configuration (bus master) */
        rba_Emm_SetAccEnConfiguration();        // config through ParamDef

        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();
        /* set CERBERUS DMA access */
        SMU.ACCEN0 |= RBA_EMM_ACCEN_DMA_CERBERUS;
        /* Set ENDINIT */
        Mcu_Rb_SetEndInitSfty();
    }

    /* check for a trimmed device before enable the monitors */
    if(rba_Emm_CheckForTrimmedDevice() == E_OK)
    {
        /* internal temperature monitor init */
        rba_Emm_IntTempMon_Init();

        /* internal clock monitor init */
        rba_Emm_IntClockMon_Init();

        /* internal voltage monitor init */
        rba_Emm_IntVolMon_Init();
    }



    /* ***** ECC error tests ***** */
//    #include "TestCd_rba_Emm.h"

//    rba_Emm_EccCorrCoreAddr_tst rba_Emm_EccCorrCoreAddr_st;
//    rba_Emm_EccUnCorrCoreAddr_tst rba_Emm_EccUnCorrCoreAddr_st;
//
//    rba_Emm_EccReadUnCorrCoreAddresses(&rba_Emm_EccUnCorrCoreAddr_st);  // read after NMI
//
//    TestCd_rba_Emm_EccSysRamCorrTest();
//
//    rba_Emm_EccReadCorrCoreAddresses(&rba_Emm_EccCorrCoreAddr_st);
//
//    rba_Emm_EccClearCorrCoreAddresses();
//    rba_Emm_EccReadCorrCoreAddresses(&rba_Emm_EccCorrCoreAddr_st);
//    (void)rba_Emm_EccCorrCoreAddr_st;
//
//    rba_Emm_EccReadUnCorrCoreAddresses(&rba_Emm_EccUnCorrCoreAddr_st);  // read without NMI
//    rba_Emm_EccClearUnCorrCoreAddresses();
//    rba_Emm_EccReadUnCorrCoreAddresses(&rba_Emm_EccUnCorrCoreAddr_st);  // read without NMI
//    (void)rba_Emm_EccUnCorrCoreAddr_st;

    /* flash error */
//    rba_Emm_EccCorrFlashAddr_tst rba_Emm_EccCorrFlashAddr_st;
//    rba_Emm_EccUnCorrFlashAddr_tst rba_Emm_EccUnCorrFlashAddr_st;
//
//    TestCd_rba_Emm_TriggerFlashCorrEccError();
//    TestCd_rba_Emm_TriggerFlashUnCorrEccError();
//
//    rba_Emm_EccClearCorrFlashAddresses();
//
//    rba_Emm_EccReadCorrFlashAddresses(&rba_Emm_EccCorrFlashAddr_st);
//    (void)rba_Emm_EccCorrFlashAddr_st;
//
//    rba_Emm_EccClearUnCorrFlashAddresses();
//
//    rba_Emm_EccReadUnCorrFlashAddresses(&rba_Emm_EccUnCorrFlashAddr_st);
//    rba_Emm_EccReadUnCorrFlashAddresses(&rba_Emm_EccUnCorrFlashAddr_st);
//    (void)rba_Emm_EccUnCorrFlashAddr_st;
    /* *************************** */
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief SMU command function
 *
 * \param[in]       cmd_u32     specific commands for the SMU
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * With this function you can set a command to the SMU and checks the status of the command.
 *
 * \rb_example Example
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_CmdWrite(RBA_EMM_CMD_START);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_CmdWrite(uint32 cmd_u32)
{
    Std_ReturnType xRet = E_OK;

    /* Reset Safety ENDINIT */
    Mcu_Rb_ResetEndInitSfty();

    /* write SMU command to SMU command register */
    SMU.CMD = cmd_u32;
    /* readback register to ensure it is written */
    (void)SMU.CMD;

    /* Set ENDINIT */
    Mcu_Rb_SetEndInitSfty();

    /* check the command status */
    if((SMU.STS & RBA_EMM_STS_RES_BIT) == RBA_EMM_STS_RES_BIT)      // command failed
    {
        xRet = E_NOT_OK;
    }
    else                                                            // command pass
    {
        if((SMU.STS & cmd_u32) != cmd_u32)
        {
            xRet = E_NOT_OK;
        }
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief SMU alarm group configuration set function
 *
 * \param[in]   values_cpcst   a value structure with the data to be set in the different
 *                          configuration registers
 *
 * \return void
 *
 * This function is to set the pre compiled configuration data from the arxml configuration.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_AlmGrpConfig_tst rba_Emm_AlmGrpConfig_st;
 *
 *      rba_Emm_AlmGrpConfig_st.almGrpBitPosition_u32   = 0x0A050010;
 *      rba_Emm_AlmGrpConfig_st.almGrpCf0_u32           = 0x0A050010;
 *      rba_Emm_AlmGrpConfig_st.almGrpCf1_u32           = 0x00050000;
 *      rba_Emm_AlmGrpConfig_st.almGrpCf2_u32           = 0x0A000010;
 *      rba_Emm_AlmGrpConfig_st.almGrpErrorPin_u32      = 0x0A050000;
 *      rba_Emm_AlmGrpConfig_st.almGrpIndex_u32         = 2;
 *
 *      rba_Emm_SetBitValues(&rba_Emm_AlmGrpConfig_st);          // set the ALM group configuration
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_SetBitValues(const rba_Emm_ErrorReactionCfg_tst *const values_cpcst)           /* set an alarm group configuration including error pin */
{
    uint32 xSMU_preCF0_u32;
    uint32 xSMU_preCF1_u32;
    uint32 xSMU_preCF2_u32;
    uint32 xSMU_preFSP_u32;

    rba_BswSrv_GetLockCommon();

    /* get current AG configuration */
    xSMU_preCF0_u32 = SMU.AGCF[values_cpcst->almGrpIndex_u32].CF[0];
    xSMU_preCF1_u32 = SMU.AGCF[values_cpcst->almGrpIndex_u32].CF[1];
    xSMU_preCF2_u32 = SMU.AGCF[values_cpcst->almGrpIndex_u32].CF[2];
    xSMU_preFSP_u32 = SMU.AGCONF[values_cpcst->almGrpIndex_u32].FSP;

    if(values_cpcst->almGrpBitPosition_u32 > 0x0u)
    {
        /* clear the bit positions to write */
        xSMU_preCF0_u32 &= ~values_cpcst->almGrpBitPosition_u32; // bitPositions;
        xSMU_preCF1_u32 &= ~values_cpcst->almGrpBitPosition_u32;
        xSMU_preCF2_u32 &= ~values_cpcst->almGrpBitPosition_u32;
        xSMU_preFSP_u32 &= ~values_cpcst->almGrpBitPosition_u32;

        /* create the new bit configuration */
        xSMU_preCF0_u32 |= values_cpcst->almGrpCf0_u32; //cf0;
        xSMU_preCF1_u32 |= values_cpcst->almGrpCf1_u32; //cf1;
        xSMU_preCF2_u32 |= values_cpcst->almGrpCf2_u32; //cf2;
        xSMU_preFSP_u32 |= values_cpcst->almGrpErrorPin_u32; // errorPins;

        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();

        /* write the new bit configuration to the registers */
        SMU.AGCF[values_cpcst->almGrpIndex_u32].CF[0] = xSMU_preCF0_u32;
        SMU.AGCF[values_cpcst->almGrpIndex_u32].CF[1] = xSMU_preCF1_u32;
        SMU.AGCF[values_cpcst->almGrpIndex_u32].CF[2] = xSMU_preCF2_u32;
        SMU.AGCONF[values_cpcst->almGrpIndex_u32].FSP = xSMU_preFSP_u32;

        /* Set ENDINIT */
        Mcu_Rb_SetEndInitSfty();
    }

    rba_BswSrv_ReleaseLockCommon();
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief SMU enable interrupt functionality function
 *
 * \param[in]   IGCSx_u32
 * \code
 *                              RBA_EMM_AGC_IGCS0_ISR0      // SMU_IGCS0 - Int Gen Conf Set 0 - Interrupt Service Routine 0
 *                              RBA_EMM_AGC_IGCS0_ISR1      // SMU_IGCS0 - Int Gen Conf Set 0 - Interrupt Service Routine 1
 *                              RBA_EMM_AGC_IGCS0_ISR2      // SMU_IGCS0 - Int Gen Conf Set 0 - Interrupt Service Routine 2
 *                              RBA_EMM_AGC_IGCS1_ISR0      // SMU_IGCS1 - Int Gen Conf Set 1 - Interrupt Service Routine 0
 *                              RBA_EMM_AGC_IGCS1_ISR1      // SMU_IGCS1 - Int Gen Conf Set 1 - Interrupt Service Routine 1
 *                              RBA_EMM_AGC_IGCS1_ISR2      // SMU_IGCS1 - Int Gen Conf Set 1 - Interrupt Service Routine 2
 *                              RBA_EMM_AGC_IGCS2_ISR0      // SMU_IGCS2 - Int Gen Conf Set 2 - Interrupt Service Routine 0
 *                              RBA_EMM_AGC_IGCS2_ISR1      // SMU_IGCS2 - Int Gen Conf Set 2 - Interrupt Service Routine 1
 *                              RBA_EMM_AGC_IGCS2_ISR2      // SMU_IGCS2 - Int Gen Conf Set 2 - Interrupt Service Routine 2
 * \endcode
 * \return void
 *
 * With this function it is possible to activate a special interrupt functionality of the SMU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EnableIGCSx(RBA_EMM_AGC_IGCS0_ISR0);    // RBA_EMM_AGC_IGCS0
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_EnableIGCSx(uint32 IGCSx_u32)
{

    if((SMU.AGC & IGCSx_u32) != IGCSx_u32)
    {
        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();

        SMU.AGC |= IGCSx_u32;

        /* Set ENDINIT */
        Mcu_Rb_SetEndInitSfty();
    }

}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief connecting the SMU with the ErrorPin
 *
 * \param[in]   mode_u8         dummy parameter for device independent
 *
 * \return void
 *
 * This function latch the error pin to the SMU with the given configuration of the port.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_LatchErrorPinConf(RBA_EMM_PUSHPULL);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_LatchErrorPinConf(uint8 mode_u8)
{
    (void)mode_u8;

    /* Reset Safety ENDINIT */
    Mcu_Rb_ResetEndInitSfty();

    /* Configuration of Pin 33.8 as Error Pin and connect this Pin to the SMU */
    SMU.PCTL = RBA_EMM_PCTL_HWDIR + RBA_EMM_PCTL_HWEN + RBA_EMM_PCTL_PCS;        //  --> PCS, HWEN, HWDIR set to 1

    /* Set ENDINIT */
    Mcu_Rb_SetEndInitSfty();
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief SMU PES activate function
 *
 * \param[in,out]   void
 *
 * \retval  E_OK                        OK
 * \retval  rba_Emm_CmdStatusCheck()    specific return value
 *
 * Triggers the activation of the Port Emergency Stop (PES). The PES is also directly controlled
 * by the SMU when entering the FAULT state.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_ActivatePES();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_ActivatePES(void)           /* error pin activate */
{
    Std_ReturnType xRet = E_OK;

    /* SMU_ReleaseFSP(ARG) Turns the FSP into the inactive fault free state. */
    xRet = rba_Emm_CmdWrite(RBA_EMM_CMD_ACTIVATE_PES);           // write activate FSP command

    return xRet;
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief SMU port emergency stop - clears the EMSF flag
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function releases the PES event throw clearing the EMSF flag.
 * Should be called after a external PES event if the disabled ports shall continue working.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_PinsReleasePES();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_PinsReleasePES(void)
{
    Std_ReturnType xRet = E_OK;

    if((SMU.STS & RBA_EMM_STS_FSP0_BIT) == RBA_EMM_STS_FSP0_BIT)
    {
        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();

        SCU.EMSR |= RBA_EMM_SCU_EMSFM_CLEAR;        // in error pin release function

        SCU.EMSR |= RBA_EMM_SCU_SEMSFM_CLEAR;       // in error pin release function

        /* Set ENDINIT */
        Mcu_Rb_SetEndInitSfty();
    }
    else
    {
        // error pin low
        xRet = E_NOT_OK;
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief SMU port emergency stop - clears the SEMSF flag
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function releases the PES event throw clearing the SEMSF flag.
 * Should be called after a internal PES event if the disabled ports shall continue working.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_PinsSoftReleasePES();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_PinsSoftReleasePES(void)
{
    /* Reset Safety ENDINIT */
    Mcu_Rb_ResetEndInitSfty();

    SCU.EMSR |= RBA_EMM_SCU_SEMSFM_CLEAR;

    /* Set ENDINIT */
    Mcu_Rb_SetEndInitSfty();
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief SMU get port emergency stop status function
 *
 * \param[in,out]   void
 *
 * \retval  RBA_EMM_SMU_PES             // error pin with PES activation from SMU
 * \retval  RBA_EMM_PES_FROM_OUTSIDE    // error pin with PES activation from outside (for example WDA)
 * \retval  RBA_EMM_NO_PES              // no error pin with PES activation
 *
 * This functions checks the status of the PES.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint32 xRet;
 *      xRet = rba_Emm_GetStatusPES();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
uint32 rba_Emm_GetStatusPES(void)
{
    uint32 retValue_u32 = RBA_EMM_NO_PES;

    if(((SCU.EMSR & RBA_EMM_SCU_SEMSF) == RBA_EMM_SCU_SEMSF)) // && ((SMU.AG[2] & 0x80000000) == 0x80000000))         // SEMSF check
    {
        // error pin with PES activation from SMU
        retValue_u32 = RBA_EMM_SMU_PES;
    }
    else
    {
        if(((SCU.EMSR & RBA_EMM_SCU_EMSF) == RBA_EMM_SCU_EMSF) && ((SCU.EMSR & RBA_EMM_SCU_MODE) == 0x00000000u)) // ((SMU.AG[3] & 0x20000000) == 0x20000000))     // EMSF check
        {
            // error pin with PES activation from outside (for example WDA)
            retValue_u32 = RBA_EMM_PES_FROM_OUTSIDE;
        }
    }

    return retValue_u32;
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief get rba_Emm_Data_pst address function
 *
 * \param[in,out]   void
 *
 * \retval  rba_Emm_Data_tst*       pointer to the rba_Emm_Data_st in fix ram
 *
 * This function tries to get a valid address for the rba_Emm_Data_pst.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_Data_tst *rba_Emm_Data_pst;
 *
 *      rba_Emm_Data_pst = rba_Emm_GetFixRamDataPointer();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
rba_Emm_Data_tst* rba_Emm_GetFixRamDataPointer(void)
{
    uint32 addrInfBlk_u32;
    rba_MemLay_InfoTable_tst *InfTab_EntryPtr_pst;

    addrInfBlk_u32 = 0x0uL;
    /* get the address of the global SWReset environment variable */

    if (rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID, 0x0087, &InfTab_EntryPtr_pst) == E_OK)
    {
        /* MR12 RULE 11.4, 11.6 VIOLATION: cast cannot be avoided here */
        addrInfBlk_u32 = (uint32)InfTab_EntryPtr_pst->adrInfTabCont_pv;
    }
    else
    {
        addrInfBlk_u32 = 0;
    }

    /* MR12 RULE 11.4, 11.6 VIOLATION: cast cannot be avoided here */
    return (rba_Emm_Data_tst *)addrInfBlk_u32;
}

/* Stop MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */


/* Start MemMap for Safety APIs */
#define RBA_EMM_START_SEC_API_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */

/**
 ***************************************************************************************************
 * \brief SMU set configuration lock/unlock function
 *
 * \param[in]   state_b         TRUE --> lock OR FALSE --> unlock
 *
 * \retval  E_OK --> SMU configuration is possible
 * \retval  E_NOT_OK --> SMU configuration is not possible
 *
 * This function is for unlocking or locking the configuration register of the SMU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_ConfigurationLock(TRUE);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_ConfigurationLock(boolean state_b)
{
    Std_ReturnType xRet = E_NOT_OK;

    /* check write access to the keys register */
    /* Reset Safety ENDINIT */
    Mcu_Rb_ResetEndInitSfty();
    SMU.KEYS = 0x00;
    /* Set ENDINIT */
    Mcu_Rb_SetEndInitSfty();

    if(SMU.KEYS == 0x0u)
    {
        if(state_b == FALSE)
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            SMU.KEYS = RBA_EMM_KEYS_CFGLCK;        // SMU configuration is possible

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();

            /* read back register */
            if(SMU.KEYS == RBA_EMM_KEYS_CFGLCK)
            {
                xRet = E_OK;
            }
        }
    }
    else
    {
        xRet = E_NOT_OK;
    }
    return xRet;
}

/**
 ***************************************************************************************************
 * \brief SMU set permanent lock function
 *
 * \param[in,out]   void
 *
 * \retval  E_OK
 * \retval  E_NOT_OK
 *
 * This function locks the configuration register of the FCCU permanently until Reset.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_PermanentLock();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_PermanentLock(void)
{
    Std_ReturnType xRet = E_NOT_OK;

    /* permanent lock (0x0000FF00) */
    if((SMU.KEYS & RBA_EMM_KEYS_PERLCK) != RBA_EMM_KEYS_PERLCK)
    {
        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();

        SMU.KEYS = RBA_EMM_KEYS_PERLCK;

        /* Set ENDINIT */
        Mcu_Rb_SetEndInitSfty();
    }

    /* check for the correct value in the KEYS register */
    if((SMU.KEYS & RBA_EMM_KEYS_PERLCK) == RBA_EMM_KEYS_PERLCK)
    {
        xRet = E_OK;
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief SMU alarm group clear function (clears all alarm groups)
 *
 * \param[in,out]   void
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * This function clears all status flags in the different failure status registers.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_ErrorFlagsClearAll();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_ErrorFlagsClearAll(void)     /* clear all AG register */
{
    Std_ReturnType xRet = E_OK;
    uint32 index_u32 = 0;

    rba_Emm_Data_tst *rba_Emm_Data_pst;

    while((index_u32 < 7u) && (xRet == E_OK))        // 7 alarm groups
    {
        /* SMU_ASCE(ARG) Alarm Status Clear Enable Command.
         * Software shall execute this command prior to clear a AG<n> alarm status bit.
         * This command sets the ASCE bit in the SMU_STS register.*/
        xRet = rba_Emm_CmdWrite(RBA_EMM_CMD_ASCE);      // write command

        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();

        SMU.AG[index_u32] = SMU.AG[index_u32];      // set every bit to 1... clears the AG register

        /* Set ENDINIT */
        Mcu_Rb_SetEndInitSfty();

        index_u32++;
    }

    /* clear also the saved status register values in fix-ram */
    rba_Emm_Data_pst = rba_Emm_GetFixRamDataPointer();
    if(NULL_PTR != rba_Emm_Data_pst)
    {
        rba_Emm_Data_pst->smuRegisterAg0_u32 = 0;
        rba_Emm_Data_pst->smuRegisterAg1_u32 = 0;
        rba_Emm_Data_pst->smuRegisterAg2_u32 = 0;
        rba_Emm_Data_pst->smuRegisterAg3_u32 = 0;
        rba_Emm_Data_pst->smuRegisterAg4_u32 = 0;
        rba_Emm_Data_pst->smuRegisterAg5_u32 = 0;
        rba_Emm_Data_pst->smuRegisterAg6_u32 = 0;

        rba_Emm_Data_pst->smuRegisterAg0comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg0_u32);
        rba_Emm_Data_pst->smuRegisterAg1comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg1_u32);
        rba_Emm_Data_pst->smuRegisterAg2comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg2_u32);
        rba_Emm_Data_pst->smuRegisterAg3comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg3_u32);
        rba_Emm_Data_pst->smuRegisterAg4comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg4_u32);
        rba_Emm_Data_pst->smuRegisterAg5comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg5_u32);
        rba_Emm_Data_pst->smuRegisterAg6comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg6_u32);
    }

    index_u32 = 0;
    while((index_u32 < 7u) && (xRet == E_OK))        // 7 alarm groups
    {
        if(SMU.AG[index_u32] != 0x0u)
        {
            xRet = E_NOT_OK;
        }

        index_u32++;
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief SMU alarm group clear function (clears a separate alarm group)
 *
 * \param[in]   regIndex_u32    the chosen alarm group register (0..6)
 * \param[in]   regValue_u32    the chosen flag oder flags to be clear
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * This function clears one or more error flags in a specific failure status register.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_ErrorFlagsClear(3, 0xA5A5A5A5);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_ErrorFlagsClear(uint32 regIndex_u32, uint32 regValue_u32)        /* clear separate AG register */
{
    Std_ReturnType xRet = E_OK;

    rba_Emm_Data_tst *rba_Emm_Data_pst;

    /* SMU_ASCE(ARG) Alarm Status Clear Enable Command.
     * Software shall execute this command prior to clear a AG<n> alarm status bit.
     * This command sets the ASCE bit in the SMU_STS register.*/
    xRet = rba_Emm_CmdWrite(RBA_EMM_CMD_ASCE);      // write command

    if((xRet == E_OK) && (regIndex_u32 < 7u))
    {
        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();

        SMU.AG[regIndex_u32] = (SMU.AG[regIndex_u32] & regValue_u32);        // clear the status bits in the AG register

        /* Set ENDINIT */
        Mcu_Rb_SetEndInitSfty();
    }
    else
    {
        xRet = E_NOT_OK;
    }

    if(xRet == E_OK)
    {
        /* clear also the saved status register values in fix-ram */
        rba_Emm_Data_pst = rba_Emm_GetFixRamDataPointer();
        if(NULL_PTR != rba_Emm_Data_pst)
        {
            switch(regIndex_u32)
            {
                case 0u:
                {
                    rba_Emm_Data_pst->smuRegisterAg0_u32 &= ~(regValue_u32);
                    rba_Emm_Data_pst->smuRegisterAg0comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg0_u32);
                    break;
                }
                case 1u:
                {
                    rba_Emm_Data_pst->smuRegisterAg1_u32 &= ~(regValue_u32);
                    rba_Emm_Data_pst->smuRegisterAg1comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg1_u32);
                    break;
                }
                case 2u:
                {
                    rba_Emm_Data_pst->smuRegisterAg2_u32 &= ~(regValue_u32);
                    rba_Emm_Data_pst->smuRegisterAg2comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg2_u32);
                    break;
                }
                case 3u:
                {
                    rba_Emm_Data_pst->smuRegisterAg3_u32 &= ~(regValue_u32);
                    rba_Emm_Data_pst->smuRegisterAg3comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg3_u32);
                    break;
                }
                case 4u:
                {
                    rba_Emm_Data_pst->smuRegisterAg4_u32 &= ~(regValue_u32);
                    rba_Emm_Data_pst->smuRegisterAg4comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg4_u32);
                    break;
                }
                case 5u:
                {
                    rba_Emm_Data_pst->smuRegisterAg5_u32 &= ~(regValue_u32);
                    rba_Emm_Data_pst->smuRegisterAg5comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg5_u32);
                    break;
                }
                case 6u:
                {
                    rba_Emm_Data_pst->smuRegisterAg6_u32 &= ~(regValue_u32);
                    rba_Emm_Data_pst->smuRegisterAg6comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg6_u32);
                    break;
                }
                default:
                {
                    // unknown status register index
                    break;
                }
            }
        }

        if((SMU.AG[regIndex_u32] & regValue_u32) != 0x0u)
        {
            xRet = E_NOT_OK;
        }
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief SMU error pin release function
 *
 * \param[in,out]   value_u32       RBA_EMM_ERROR_PIN_RELEASE_KEY   non trivial value -> 0xCAFEAFFE
 *
 * \retval  E_OK                        OK
 * \retval  rba_Emm_CmdStatusCheck()    specific return value
 *
 * Turns the FSP into the inactive fault free state.
 * This function should only be used in SMU START or FAULT state.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_ErrorPinRelease(RBA_EMM_ERROR_PIN_RELEASE_KEY);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_ErrorPinRelease(uint32 value_u32)            /* error pin release */
{
    Std_ReturnType xRet = E_OK;

    if(value_u32 == RBA_EMM_ERROR_PIN_RELEASE_KEY)
    {
        /* SMU_ReleaseFSP(ARG) Turns the FSP into the inactive fault free state. */
        xRet = rba_Emm_CmdWrite(RBA_EMM_CMD_RELEASE_FSP);           // write release FSP command

        /* reset the PES event in the SCU */
        if((SMU.STS & RBA_EMM_STS_FSP0_BIT) == RBA_EMM_STS_FSP0_BIT)
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            SCU.EMSR |= RBA_EMM_SCU_EMSFM_CLEAR;        // in error pin release function

            SCU.EMSR |= RBA_EMM_SCU_SEMSFM_CLEAR;       // in error pin release function

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();
        }
        else
        {
            // error pin low
            xRet = E_NOT_OK;
        }
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief SMU error pin activate function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * Activates the Fault Signaling Protocol. Turns the FSP into the active fault state.
 * For this function it is important that the configuration lock isn't activated.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_ConfigurationLock(FALSE);
 *      rba_Emm_ErrorPinActivate();
 *      rba_Emm_ConfigurationLock(TRUE);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_ErrorPinActivate(void)
{

    rba_Emm_ErrorReactionCfg_tst rba_Emm_ErrorReactionCfg_st;

    rba_Emm_ErrorReactionCfg_st.almGrpBitPosition_u32   = 0x00000001;
    rba_Emm_ErrorReactionCfg_st.almGrpCf0_u32           = 0x00000000;
    rba_Emm_ErrorReactionCfg_st.almGrpCf1_u32           = 0x00000000;
    rba_Emm_ErrorReactionCfg_st.almGrpCf2_u32           = 0x00000000;
    rba_Emm_ErrorReactionCfg_st.almGrpErrorPin_u32      = 0x00000001;
    rba_Emm_ErrorReactionCfg_st.almGrpIndex_u32         = 5;

    rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);         // set the ALM group configuration

    (void)rba_Emm_IfxSoftwareAlarm(RBA_EMM_CMD_ARG_SOFT_ALARM0);         // trigger a software alarm to set the error pin

}

/**
 ***************************************************************************************************
 * \brief Reset Function with ErrorPin
 *
 * This function creates a failure in the EMM with a software reset and ErrorPin as result.
 *
 * \param[in,out]   void
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *
 *      xRet = rba_Emm_TriggerSoftwareAlarmReset();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_TriggerSoftwareAlarmReset(void)
{
    Std_ReturnType xRet = E_OK;

    /* reconfigure the softalarm 0 to reset with errorpin */
    rba_Emm_ErrorReactionCfg_tst rba_Emm_ErrorReactionCfg_st;

    rba_Emm_ErrorReactionCfg_st.almGrpBitPosition_u32   = 0x00000001;
    rba_Emm_ErrorReactionCfg_st.almGrpCf0_u32           = 0x00000000;
    rba_Emm_ErrorReactionCfg_st.almGrpCf1_u32           = 0x00000001;
    rba_Emm_ErrorReactionCfg_st.almGrpCf2_u32           = 0x00000001;
    rba_Emm_ErrorReactionCfg_st.almGrpErrorPin_u32      = 0x00000001;
    rba_Emm_ErrorReactionCfg_st.almGrpIndex_u32         = 5;

    rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the ALM group configuration

    /* set the fake error */
    (void)rba_Emm_IfxSoftwareAlarm(RBA_EMM_CMD_ARG_SOFT_ALARM0);

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief SMU read back the status register (AG and AD)
 *
 * \param[in,out]   void
 *
 * \retval  rba_Emm_ErrorStatusFlags_tst     structure with all error flag values
 *
 * This function reads the failure groups error flags and save it in a structure.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_ErrorStatusFlags_tst rba_Emm_ErrorStatusFlags_st;
 *
 *      rba_Emm_ErrorStatusFlags_st = rba_Emm_ReadErrorStatusFlags();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
rba_Emm_ErrorStatusFlags_tst rba_Emm_ReadErrorStatusFlags(void)
{
    rba_Emm_ErrorStatusFlags_tst rba_Emm_ErrorStatusFlags_st;

    rba_Emm_Data_tst *rba_Emm_Data_pst;

    /* clear also the saved status register values in fix-ram */
    rba_Emm_Data_pst = rba_Emm_GetFixRamDataPointer();
    if(NULL_PTR != rba_Emm_Data_pst)
    {
        if(((rba_Emm_Data_pst->smuRegisterAg0_u32 == ~(rba_Emm_Data_pst->smuRegisterAg0comp_u32))   &&
            (rba_Emm_Data_pst->smuRegisterAg1_u32 == ~(rba_Emm_Data_pst->smuRegisterAg1comp_u32))   &&
            (rba_Emm_Data_pst->smuRegisterAg2_u32 == ~(rba_Emm_Data_pst->smuRegisterAg2comp_u32))   &&
            (rba_Emm_Data_pst->smuRegisterAg3_u32 == ~(rba_Emm_Data_pst->smuRegisterAg3comp_u32))   &&
            (rba_Emm_Data_pst->smuRegisterAg4_u32 == ~(rba_Emm_Data_pst->smuRegisterAg4comp_u32))   &&
            (rba_Emm_Data_pst->smuRegisterAg5_u32 == ~(rba_Emm_Data_pst->smuRegisterAg5comp_u32))   &&
            (rba_Emm_Data_pst->smuRegisterAg6_u32 == ~(rba_Emm_Data_pst->smuRegisterAg6comp_u32)))  ||
           /* Compatibly check for not builded complement in older BootCtrl versions */
           ((rba_Emm_Data_pst->smuRegisterAg0_u32 == 0x0u)      &&
            (rba_Emm_Data_pst->smuRegisterAg1_u32 == 0x0u)      &&
            (rba_Emm_Data_pst->smuRegisterAg2_u32 == 0x0u)      &&
            (rba_Emm_Data_pst->smuRegisterAg3_u32 == 0x0u)      &&
            (rba_Emm_Data_pst->smuRegisterAg4_u32 == 0x0u)      &&
            (rba_Emm_Data_pst->smuRegisterAg5_u32 == 0x0u)      &&
            (rba_Emm_Data_pst->smuRegisterAg6_u32 == 0x0u)      &&
            (rba_Emm_Data_pst->smuRegisterAg0comp_u32 == 0x0u)  &&
            (rba_Emm_Data_pst->smuRegisterAg1comp_u32 == 0x0u)  &&
            (rba_Emm_Data_pst->smuRegisterAg2comp_u32 == 0x0u)  &&
            (rba_Emm_Data_pst->smuRegisterAg3comp_u32 == 0x0u)  &&
            (rba_Emm_Data_pst->smuRegisterAg4comp_u32 == 0x0u)  &&
            (rba_Emm_Data_pst->smuRegisterAg5comp_u32 == 0x0u)  &&
            (rba_Emm_Data_pst->smuRegisterAg6comp_u32 == 0x0u))
          )
        {
            /* read SMU alarm groups status register */
            rba_Emm_ErrorStatusFlags_st.almGrpStatus0_u32 = (SMU.AG[0] | rba_Emm_Data_pst->smuRegisterAg0_u32);
            rba_Emm_ErrorStatusFlags_st.almGrpStatus1_u32 = (SMU.AG[1] | rba_Emm_Data_pst->smuRegisterAg1_u32);
            rba_Emm_ErrorStatusFlags_st.almGrpStatus2_u32 = (SMU.AG[2] | rba_Emm_Data_pst->smuRegisterAg2_u32);
            rba_Emm_ErrorStatusFlags_st.almGrpStatus3_u32 = (SMU.AG[3] | rba_Emm_Data_pst->smuRegisterAg3_u32);
            rba_Emm_ErrorStatusFlags_st.almGrpStatus4_u32 = (SMU.AG[4] | rba_Emm_Data_pst->smuRegisterAg4_u32);
            rba_Emm_ErrorStatusFlags_st.almGrpStatus5_u32 = (SMU.AG[5] | rba_Emm_Data_pst->smuRegisterAg5_u32);
            rba_Emm_ErrorStatusFlags_st.almGrpStatus6_u32 = (SMU.AG[6] | rba_Emm_Data_pst->smuRegisterAg6_u32);
        }
        else
        {
            /* invalid saved data from BootCtrl --> clear structure data and perform a software reset */
            rba_Emm_Data_pst->smuRegisterAg0_u32 = 0x0u;
            rba_Emm_Data_pst->smuRegisterAg1_u32 = 0x0u;
            rba_Emm_Data_pst->smuRegisterAg2_u32 = 0x0u;
            rba_Emm_Data_pst->smuRegisterAg3_u32 = 0x0u;
            rba_Emm_Data_pst->smuRegisterAg4_u32 = 0x0u;
            rba_Emm_Data_pst->smuRegisterAg5_u32 = 0x0u;
            rba_Emm_Data_pst->smuRegisterAg6_u32 = 0x0u;

            /* build complement for cleared fix-ram values */
            rba_Emm_Data_pst->smuRegisterAg0comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg0_u32);
            rba_Emm_Data_pst->smuRegisterAg1comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg1_u32);
            rba_Emm_Data_pst->smuRegisterAg2comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg2_u32);
            rba_Emm_Data_pst->smuRegisterAg3comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg3_u32);
            rba_Emm_Data_pst->smuRegisterAg4comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg4_u32);
            rba_Emm_Data_pst->smuRegisterAg5comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg5_u32);
            rba_Emm_Data_pst->smuRegisterAg6comp_u32 = ~(rba_Emm_Data_pst->smuRegisterAg6_u32);

            rba_Reset_Request(RBA_EMM_RESET_GROUP, RBA_EMM_INVALID_STAT_RESET, 0x0u);
        }
    }
    else
    {
        /* read SMU alarm groups status register */
        rba_Emm_ErrorStatusFlags_st.almGrpStatus0_u32 = SMU.AG[0];
        rba_Emm_ErrorStatusFlags_st.almGrpStatus1_u32 = SMU.AG[1];
        rba_Emm_ErrorStatusFlags_st.almGrpStatus2_u32 = SMU.AG[2];
        rba_Emm_ErrorStatusFlags_st.almGrpStatus3_u32 = SMU.AG[3];
        rba_Emm_ErrorStatusFlags_st.almGrpStatus4_u32 = SMU.AG[4];
        rba_Emm_ErrorStatusFlags_st.almGrpStatus5_u32 = SMU.AG[5];
        rba_Emm_ErrorStatusFlags_st.almGrpStatus6_u32 = SMU.AG[6];
    }

    /* read SMU alarm groups debug register */
    rba_Emm_ErrorStatusFlags_st.almGrpDebug0_u32 = SMU.AD[0];
    rba_Emm_ErrorStatusFlags_st.almGrpDebug1_u32 = SMU.AD[1];
    rba_Emm_ErrorStatusFlags_st.almGrpDebug2_u32 = SMU.AD[2];
    rba_Emm_ErrorStatusFlags_st.almGrpDebug3_u32 = SMU.AD[3];
    rba_Emm_ErrorStatusFlags_st.almGrpDebug4_u32 = SMU.AD[4];
    rba_Emm_ErrorStatusFlags_st.almGrpDebug5_u32 = SMU.AD[5];
    rba_Emm_ErrorStatusFlags_st.almGrpDebug6_u32 = SMU.AD[6];

    return rba_Emm_ErrorStatusFlags_st;
}

/**
 ***************************************************************************************************
 * \brief get the SMU state machine state
 *
 * \param[in,out]   void

 * \retval  RBA_EMM_DBG_SSM_START --> START state
 * \retval  RBA_EMM_DBG_SSM_RUN --> RUN state
 * \retval  RBA_EMM_DBG_SSM_FAULT --> FAULT state
 * \retval  RBA_EMM_E_DBG_STATE_ERROR --> undefined state
 *
 * This function reads the current state of the SMU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint8 xRet;
 *      xRet = rba_Emm_GetEmmState();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
uint8 rba_Emm_GetEmmState(void)
{
    uint8 xRet;

    switch(SMU.DBG)
    {
        case RBA_EMM_DBG_SSM_START:
            rba_Emm_StatesId_st.rba_Emm_DbgStateId_en = RBA_EMM_DBG_SSM_START_E;
            xRet = (uint8)rba_Emm_StatesId_st.rba_Emm_DbgStateId_en;
            break;
        case RBA_EMM_DBG_SSM_RUN:
            rba_Emm_StatesId_st.rba_Emm_DbgStateId_en = RBA_EMM_DBG_SSM_RUN_E;
            xRet = (uint8)rba_Emm_StatesId_st.rba_Emm_DbgStateId_en;
            break;
        case RBA_EMM_DBG_SSM_FAULT:
            rba_Emm_StatesId_st.rba_Emm_DbgStateId_en = RBA_EMM_DBG_SSM_FAULT_E;
            xRet = (uint8)rba_Emm_StatesId_st.rba_Emm_DbgStateId_en;
            break;
        default:
            rba_Emm_StatesId_st.rba_Emm_DbgStateId_en = RBA_EMM_E_DBG_STATE_ERROR_E;
            xRet = (uint8)rba_Emm_StatesId_st.rba_Emm_DbgStateId_en;
            break;
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief get the SMU statemachine state
 *
 * \param[in,out]   void
 *
 * \retval  RBA_EMM_ERROR_PIN_HIGH --> error pin released
 * \retval  RBA_EMM_ERROR_PIN_LOW --> error pin activated
 *
 * This function reads the state of the error pin of the SMU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint8 xRet;
 *      xRet = rba_Emm_GetErrorPinState();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
uint8 rba_Emm_GetErrorPinState(void)
{
    uint8 xRet;

    if((SMU.STS & RBA_EMM_STS_FSP0_BIT) == RBA_EMM_STS_FSP0_BIT)
    {
        rba_Emm_StatesId_st.rba_Emm_ErrorPinStateId_en = RBA_EMM_ERROR_PIN_HIGH_E;
        xRet = (uint8)rba_Emm_StatesId_st.rba_Emm_ErrorPinStateId_en;
    }
    else
    {
        rba_Emm_StatesId_st.rba_Emm_ErrorPinStateId_en = RBA_EMM_ERROR_PIN_LOW_E;
        xRet = (uint8)rba_Emm_StatesId_st.rba_Emm_ErrorPinStateId_en;
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief SMU port emergency stop enable function
 *
 * \param[in]   key_u32     RBA_EMM_ENABLE_PES_KEY     non trivial key == 0xDEADD00D
 *
 * \return void
 *
 * Enables the Port Emergency Stop functionality.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EnablePES(RBA_EMM_ENABLE_PES_KEY);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_EnablePES(uint32 key_u32)
{
    if(key_u32 == RBA_EMM_ENABLE_PES_KEY)
    {
        Port_Rb_SetPES(PORT_PES_ENABLE);
    }
}

/**
 ***************************************************************************************************
 * \brief SMU port emergency stop disable function
 *
 * \param[in]   key_u32     RBA_EMM_DISABLE_PES_KEY     non trivial key == 0xDEADBABE
 *
 * \return void
 *
 * Disables the Port Emergency Stop functionality.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_DisablePES(RBA_EMM_DISABLE_PES_KEY);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_DisablePES(uint32 key_u32)
{
    if(key_u32 == RBA_EMM_DISABLE_PES_KEY)
    {
        Port_Rb_SetPES(PORT_PES_DISABLE);
    }
}

/**
 ***************************************************************************************************
 * \brief Lock Step Core error creation function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function creates a lock step core failure.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_CreateLockStepFault();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_CreateLockStepFault(void)
{

#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3)
    SCU.LCLTEST = 0x00000002;
#endif

}

/**
 ***************************************************************************************************
 * \brief debugger detection and reconfiguration of the bus error reaction
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function checks if the debugger is connected and if it is connected the bus error
 * reaction will be turn off.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_DebugConfiguration();
 * }
 * \endcode
 *
 * \note This function is for the cyclic checks if the debugger is connected during running.
 ***************************************************************************************************
 */
void rba_Emm_DebugConfiguration(void)
{
    rba_Emm_ErrorReactionCfg_tst rba_Emm_ErrorReactionCfg_st;

    static uint8 rba_Emm_debuggerAlreadySetFlag_u8 = 0;

    if((Mcu_Rb_DetectDebugger() != FALSE) && (rba_Emm_debuggerAlreadySetFlag_u8 == 0x0u))
    {
        (void)rba_Emm_ConfigurationLock(FALSE);       // unlock the configuration

        rba_Emm_ErrorReactionCfg_st.almGrpBitPosition_u32   = 0x80000000u;
        rba_Emm_ErrorReactionCfg_st.almGrpCf0_u32           = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.almGrpCf1_u32           = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.almGrpCf2_u32           = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.almGrpErrorPin_u32      = 0x00000000u;
        rba_Emm_ErrorReactionCfg_st.almGrpIndex_u32         = 3u;

        rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the ALM group configuration

        rba_Emm_debuggerAlreadySetFlag_u8 = 0x1u;
    }
}

/**
 ***************************************************************************************************
 * \brief SMU activate a software alarm (IFX specific)
 *
 * \param[in]   value_u32   RBA_EMM_CMD_ARG_SOFT_ALARM0..15
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * With this function it is possible to trigger a software alarm to the SMU. There are 16 different
 * software arlams possible.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_IfxSoftwareAlarm(RBA_EMM_CMD_ARG_SOFT_ALARM0);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_IfxSoftwareAlarm(uint32 value_u32)
{
    Std_ReturnType xRet = E_OK;

    xRet = rba_Emm_CmdWrite(RBA_EMM_CMD_ALARM + value_u32);

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief switch the SMU from START to RUN state
 *
 * \param[in,out]   void
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * This function switches the SMU from START to RUN state. This function is only needed
 * if the SMU is not started in the SB.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_SwitchStartToRunState();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
 Std_ReturnType rba_Emm_SwitchStartToRunState(void)
{
    Std_ReturnType xRet = E_NOT_OK;

    /* if state machine in START state switch to RUN state */
    if((SMU.DBG & RBA_EMM_DBG_SSM_BITS) == RBA_EMM_DBG_SSM_START)
    {
        /* SMU_Start(ARG) makes the SMU state machine to go to RUN state
         * SMU_Start(ARG)-> write 0x0 to SMU_CMD */
        xRet = rba_Emm_CmdWrite(RBA_EMM_CMD_START);             // write start command
    }
    else if((SMU.DBG & RBA_EMM_DBG_SSM_BITS) == RBA_EMM_DBG_SSM_RUN)
    {
        xRet = E_OK;
    }
    else
    {
        xRet = E_NOT_OK;
    }

    return xRet;
}

/**
***************************************************************************************************
* \brief SMU access enable set function
*
* \param[in]   value_u32
* \code
*                              RBA_EMM_ACCEN_CPU0      // enable access for CPU0
*                              RBA_EMM_ACCEN_CPU1      // enable access for CPU1
*                              RBA_EMM_ACCEN_CPU2      // enable access for CPU2
*                              RBA_EMM_ACCEN_DMA       // enable access for DMA
*                              RBA_EMM_ACCEN_NO_ACCESS // no access to the SMU
*                              // see rba_Emm.h for more details
* \endcode
*
* \return void
*
* With this function it is possible to configure the access rights who has access to the SMU
* configuration registers.
*
* \rb_example Example:
* \code
* void main(void)
* {
*      rba_Emm_AccEnConfiguration(RBA_EMM_ACCEN_NO_ACCESS);                    // no one access
*      // or
*      rba_Emm_AccEnConfiguration(RBA_EMM_ACCEN_CPU0);                         // one access
*      // or
*      rba_Emm_AccEnConfiguration(RBA_EMM_ACCEN_CPU0 + RBA_EMM_ACCEN_CPU1);    // for more than one
* }
* \endcode
*
***************************************************************************************************
*/
void rba_Emm_AccEnConfiguration(uint32 value_u32)
{
    /* Reset Safety ENDINIT */
    Mcu_Rb_ResetEndInitSfty();

    /* SMU Access Enable Register */
    SMU.ACCEN0 = value_u32;

    /* Set ENDINIT */
    Mcu_Rb_SetEndInitSfty();
}

/**
 ***************************************************************************************************
 * \brief check function for trimmed or not trimmed devices
 *
 * \param[in,out]   void
 *
 * \retval  E_OK        device is trimmed
 * \retval  E_NOT_OK    device is not trimmed
 *
 * This function checks for trimmed or not trimmed devices.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_CheckForTrimmedDevice();
 * }
 * \endcode
 *
 * \note This function is needed for the temperature/clock/voltage monitoring.
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_CheckForTrimmedDevice(void)
{
    Std_ReturnType xRet;
    uint32 temp_32;

    /* check global variable for flags */
    if(rba_Emm_CheckForTrimmedDeviceFlag_u32 == 0x0u)
    {
        /* read UID location 0xAF101380 for trim indicator flags */
        temp_32 = *(volatile uint32*)0xAF101380u;

        if(temp_32 == 0x80658383u)
        {
            /* global device trimmed flags */
            rba_Emm_CheckForTrimmedDeviceFlag_u32 = temp_32;
            xRet = E_OK;        // device is trimmed
        }
        else
        {
            /* global device not trimmed flags */
            rba_Emm_CheckForTrimmedDeviceFlag_u32 = 0xA5A5A5A5u;
            xRet = E_NOT_OK;    // device is not trimmed
        }
    }
    /* already checked at startup */
    else if(rba_Emm_CheckForTrimmedDeviceFlag_u32 == 0x80658383u)
    {
        xRet = E_OK;        // device is trimmed
    }
    else
    {
        xRet = E_NOT_OK;    // device is not trimmed
    }

    return xRet;
}

/* Stop MemMap for Safety APIs */
#define RBA_EMM_STOP_SEC_API_CODE
#include "rba_Emm_MemMap.h"
/* *************************** */


/* (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */
#endif
/* ************************************** */

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
