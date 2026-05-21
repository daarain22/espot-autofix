/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135.h"
#include "rba_IoExtCj135_Prv.h"

/*********************************************************************************************************************/
/* Variable for storing reset request state                                                                          */
/*********************************************************************************************************************/
#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(rba_IoExtCj135_Rst_ten, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_RstCtrl_en;

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/* Variable for storing monitoring state of interrupts of the CJ135                                                  */
/*********************************************************************************************************************/

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CntIrqMon_u8;
VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CntIntIrqMon_u8;

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/* Variable for storing Int Sync IRQ state                                                                           */
/*********************************************************************************************************************/

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(boolean, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_IntSyncIrqOn_b;

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/* Variable for storing device revision found at INIT sequence of CJ135                                              */
/*********************************************************************************************************************/
#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_Rev_au8[RBA_IOEXTCJ135_MAX_NUM_DEV];
VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_HWRev_au8[RBA_IOEXTCJ135_MAX_NUM_DEV];
VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_ChipId_au8[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/* Variable for storing device type BA or CA Step of CJ135 / CJ136                                                   */
/*********************************************************************************************************************/
#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(rba_IoExtCj135_IcSteps_ten, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_ChipStep_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/*                                                                                                                   */
/* Structure for storing time stamp of last interrupt occurrence, time distance                                      */
/* between two interrupts of CJ135 and duration of ISR while evaluation of measurement data                          */
/*                                                                                                                   */
/*********************************************************************************************************************/

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(rba_IoExtCj135_TStmp_tst, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_TiTStmp_st;

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/*                                                                                                                   */
/* Structure for storing time stamps for debug of cj135 driver only                                                  */
/*                                                                                                                   */
/*********************************************************************************************************************/

#ifdef RBA_IOEXTCJ135_CFG_DEBUG

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(rba_IoExtCj135_DebugTStmp_tst, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_Debug_st;

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

#endif

/*********************************************************************************************************************/
/*                                                                                                                   */
/* Variables for storing errors detected by CJ135 device driver                                                      */
/*                                                                                                                   */
/*********************************************************************************************************************/

/*********************************************************************************************************************/
/*                                                                                                                   */
/* State variables for storing errors of the chip                                                                    */
/*                                                                                                                   */
/*********************************************************************************************************************/
#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(rba_IoExtCj135_RegFail_ten, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_ChipError_aen[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_CHIPERR_NUMVAL_E];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


/*********************************************************************************************************************/
/*                                                                                                                   */
/* Variable for register write access control                                                                        */
/*                                                                                                                   */
/*********************************************************************************************************************/
#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(rba_IoExtCj135_DiaReq_ten, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_DiaReq_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];
VAR(rba_IoExtCj135_IrqMon_ten, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_IrqErr_en;

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/*                                                                                                                   */
/* State variable for storing errors found at the diagnostic registers of the CJ135                                  */
/* The variable contains a copy of contents from registers (DIAG0, DIAG1, CHIP_STAT, DSP_STAT)                       */
/* received with the last diagnostic sequence.                                                                       */
/*                                                                                                                   */
/*********************************************************************************************************************/

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/* evaluation of bank switch error suppressed or desired indicator */
VAR(rba_IoExtCj135_BnkSwtSt_ten, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_EvalBankSwErr_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];

/* One bit for each register. This variable is used to know if the register was written at least once*/
VAR(rba_IoExtCj135_RegBankInf_tst, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_RegBnk_ast[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUMBUF];

/* Register values in DSP of CJ135. The registers cannot be read from the DSP. Hence it is logically
   interpreted that after an IRQ toggle, the register bank values are copied into the DSP mirror.*/
VAR(rba_IoExtCj135_RegBank_tun, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_DspMirror_aun[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUMBUF];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/* SPI errors of the register bank write sequences. One bit for each register bank. except for
   ACTMODE register, which read in the diagnostic sequence. The order of registers is same
   as the enums listed in rba_IoExtCj135_RegVal_ten */

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_16
#include RBA_IOEXTCJ135_MEMMAP_H

/* virtual register for UEGO control */
VAR(uint16, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_Req_Virtual_au16[RBA_IOEXTCJ135_MAX_NUM_DEV];

/* content of Free Register read by diagnostic sequence used for keep alive monitoring */
VAR(uint16, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_Reg_KeepAlive_au16[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_16
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

/* Write request for the SPI sequence. one bit for each SPI sequence.  */
VAR(uint32, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_RegBnkSeq_Req_au32[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(rba_IoExtCj135_DiagStReg_tst, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_DiagStatus_Reg_ast[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUMBUF];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/*                                                                                                                   */
/* Variable for storing state of chip                                                                                */
/*                                                                                                                   */
/*********************************************************************************************************************/
#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(rba_IoExtCj135_ChipSt_ten, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_ChipState_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/*                                                                                                                   */
/* Variable for register write access control                                                                        */
/*                                                                                                                   */
/*********************************************************************************************************************/
#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(rba_IoExtCj135_SetReq_ten, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_SetReq_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/*                                                                                                                   */
/* Variable for storing the state of the system.                                                                     */
/*                                                                                                                   */
/*********************************************************************************************************************/

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(rba_IoExtCj135_SysState_ten, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_SysState_en;

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/*                                                                                                                   */
/* Status of the measurement values read from CJ135.                                                                 */
/*                                                                                                                   */
/*********************************************************************************************************************/

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(rba_IoExtCj135_RamMeasInf_tst, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_RamMeas_Info_ast[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUMBUF];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/* The following SPI sequences will be used for writing data to the registers of the register bank                   */
/*********************************************************************************************************************/

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel ConfDsp                                        [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_ConfDsp_Tx_au16[RBA_IOEXTCJ135_CONFDSP_LEN]) =
{
    RBA_IOEXTCJ135_CONFDSP_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_ConfDsp_Rx_au16[RBA_IOEXTCJ135_CONFDSP_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel IpOff                                          [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_IpOff_Tx_au16[RBA_IOEXTCJ135_IPOFF_LEN]) =
{
    RBA_IOEXTCJ135_IPOFF_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_IpOff_Rx_au16[RBA_IOEXTCJ135_IPOFF_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Mode                                           [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_Mode_Tx_au16[RBA_IOEXTCJ135_MODE_LEN]) =
{
    RBA_IOEXTCJ135_MODE_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Mode_Rx_au16[RBA_IOEXTCJ135_MODE_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel RefPat                                         [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_RefPat_Tx_au16[RBA_IOEXTCJ135_REFPAT_LEN]) =
{
    RBA_IOEXTCJ135_REFPAT_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_RefPat_Rx_au16[RBA_IOEXTCJ135_REFPAT_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel SteerPat                                       [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_SteerPat_Tx_au16[RBA_IOEXTCJ135_STEERPAT_LEN]) =
{
    RBA_IOEXTCJ135_STEERPAT_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_SteerPat_Rx_au16[RBA_IOEXTCJ135_STEERPAT_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Trim                                           [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_Trim_Tx_au16[RBA_IOEXTCJ135_TRIM_LEN]) =
{
    RBA_IOEXTCJ135_TRIM_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Trim_Rx_au16[RBA_IOEXTCJ135_TRIM_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel UnSet                                          [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_UnSet_Tx_au16[RBA_IOEXTCJ135_UNSET_LEN]) =
{
    RBA_IOEXTCJ135_UNSET_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_UnSet_Rx_au16[RBA_IOEXTCJ135_UNSET_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Unb0                                           [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_Unb0_Tx_au16[RBA_IOEXTCJ135_UNB0_LEN]) =
{
    RBA_IOEXTCJ135_UNB0_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Unb0_Rx_au16[RBA_IOEXTCJ135_UNB0_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Unb1                                           [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_Unb1_Tx_au16[RBA_IOEXTCJ135_UNB1_LEN]) =
{
    RBA_IOEXTCJ135_UNB1_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Unb1_Rx_au16[RBA_IOEXTCJ135_UNB1_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Unb2                                           [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_Unb2_Tx_au16[RBA_IOEXTCJ135_UNB2_LEN]) =
{
    RBA_IOEXTCJ135_UNB2_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Unb2_Rx_au16[RBA_IOEXTCJ135_UNB2_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Up0Ln                                          [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_Up0Ln_Tx_au16[RBA_IOEXTCJ135_UP0LN_LEN]) =
{
    RBA_IOEXTCJ135_UP0LN_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Up0Ln_Rx_au16[RBA_IOEXTCJ135_UP0LN_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Up0Rch                                         [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_Up0Rch_Tx_au16[RBA_IOEXTCJ135_UP0RCH_LEN]) =
{
    RBA_IOEXTCJ135_UP0RCH_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Up0Rch_Rx_au16[RBA_IOEXTCJ135_UP0RCH_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Upb0                                           [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_Upb0_Tx_au16[RBA_IOEXTCJ135_UPB0_LEN]) =
{
    RBA_IOEXTCJ135_UPB0_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Upb0_Rx_au16[RBA_IOEXTCJ135_UPB0_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Upb1                                           [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_Upb1_Tx_au16[RBA_IOEXTCJ135_UPB1_LEN]) =
{
    RBA_IOEXTCJ135_UPB1_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Upb1_Rx_au16[RBA_IOEXTCJ135_UPB1_LEN]);

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Upb2                                           [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(uint16, rba_IoExtCj135_Dev0_Upb2_Tx_au16[RBA_IOEXTCJ135_UPB2_LEN]) =
{
    RBA_IOEXTCJ135_UPB2_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Upb2_Rx_au16[RBA_IOEXTCJ135_UPB2_LEN]);



/*********************************************************************************************************************/
/* Array for handling the requests for register values by the higher software layers                                 */
/*********************************************************************************************************************/

#define  RBA_IOEXTCJ135_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*/
/* Generated access pointer list for Reg_Channel                                                                     */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_IoExtCj135_RegCh_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_RegCh_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_REG_CHS]=
{
    { /* DEV0 */ 
        {
            RBA_IOEXTCJ135_SEQ_BIT_CONFDSP,                           /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_ConfDsp_Tx_au16[0],                  /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_ConfDsp_Rx_au16[0]                   /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_IPOFF,                             /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_IpOff_Tx_au16[0],                    /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_IpOff_Rx_au16[0]                     /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_MODE,                              /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Mode_Tx_au16[0],                     /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Mode_Rx_au16[0]                      /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_REFPAT,                            /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_RefPat_Tx_au16[0],                   /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_RefPat_Rx_au16[0]                    /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_STEERPAT,                          /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_SteerPat_Tx_au16[0],                 /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_SteerPat_Rx_au16[0]                  /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_TRIM,                              /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Trim_Tx_au16[0],                     /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Trim_Rx_au16[0]                      /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UNSET,                             /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_UnSet_Tx_au16[0],                    /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_UnSet_Rx_au16[0]                     /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UNBX,                              /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Unb0_Tx_au16[0],                     /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Unb0_Rx_au16[0]                      /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UNBX,                              /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Unb1_Tx_au16[0],                     /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Unb1_Rx_au16[0]                      /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UNBX,                              /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Unb2_Tx_au16[0],                     /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Unb2_Rx_au16[0]                      /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UP0,                               /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Up0Ln_Tx_au16[0],                    /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Up0Ln_Rx_au16[0]                     /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UP0,                               /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Up0Rch_Tx_au16[0],                   /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Up0Rch_Rx_au16[0]                    /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UPBX,                              /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Upb0_Tx_au16[0],                     /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Upb0_Rx_au16[0]                      /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UPBX,                              /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Upb1_Tx_au16[0],                     /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Upb1_Rx_au16[0]                      /* RX data pointer          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UPBX,                              /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Upb2_Tx_au16[0],                     /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Upb2_Rx_au16[0]                      /* RX data pointer          */
        }
    }
};

/*-------------------------------------------------------------------------------------------------------------------*/
/* Generated access list for Reg_Channel SPI Sequences                                                               */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_IoExtCj135_SpiSeq_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_RegSeq_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_REG_SEQS_E]=
{
    { /* DEV0 */
        {
            RBA_IOEXTCJ135_SEQ_BIT_CONFDSP,                           /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_ConfDsp_Seq       /* ConfDsp SPI Sequence         */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_IPOFF,                             /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_IpOff_Seq         /* IpOff SPI Sequence           */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_MODE,                              /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Mode_Seq          /* Mode SPI Sequence            */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_REFPAT,                            /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_RefPat_Seq        /* RefPat SPI Sequence          */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_STEERPAT,                          /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_SteerPat_Seq      /* SteerPat SPI Sequence        */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_TRIM,                              /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Trim_Seq          /* Trim SPI Sequence            */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UNSET,                             /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_UnSet_Seq         /* UnSet SPI Sequence           */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UNBX,                              /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Unbx_Seq          /* Unbx SPI Sequence            */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UP0,                               /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Up0_Seq           /* Up0 SPI Sequence             */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_UPBX,                              /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Upbx_Seq          /* Upbx SPI Sequence            */
        }
    }
};

#define  RBA_IOEXTCJ135_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/* SPI sequence for initialization of all CJ135 devices                                                              */
/*********************************************************************************************************************/

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Ini                                            [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST(const uint16, rba_IoExtCj135_Dev0_Ini_Tx_cau16[RBA_IOEXTCJ135_INI_LEN]) =
{
    RBA_IOEXTCJ135_INI_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Ini_Rx_au16[RBA_IOEXTCJ135_INI_LEN]);


#define  RBA_IOEXTCJ135_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*/
/* Generated access pointer list for Ini_Channel                                                                     */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_IoExtCj135_RomCh_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_IniCh_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_INI_CHS_E]=
{
    { /* DEV0 */ 
        {
            RBA_IOEXTCJ135_SEQ_BIT_INI,                               /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Ini_Tx_cau16[0],                     /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Ini_Rx_au16[0]                       /* RX data pointer          */
        }
    }
};

/*-------------------------------------------------------------------------------------------------------------------*/
/* Generated access list for Ini_Channel SPI Sequences                                                               */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_IoExtCj135_SpiSeq_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_IniSeq_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_INI_SEQS_E]=
{
    { /* DEV0 */
        {
            RBA_IOEXTCJ135_SEQ_BIT_INI,                               /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Ini_Seq           /* Ini SPI Sequence             */
        }
    }
};

#define  RBA_IOEXTCJ135_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/* SPI sequence for diagnosis of all CJ135 devices                                                                   */
/*********************************************************************************************************************/

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Diag                                           [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST(const uint16, rba_IoExtCj135_Dev0_Diag_Tx_cau16[RBA_IOEXTCJ135_DIAG_LEN]) =
{
    RBA_IOEXTCJ135_DIAG_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Diag_Rx_au16[RBA_IOEXTCJ135_DIAG_LEN]);


#define  RBA_IOEXTCJ135_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*/
/* Generated access pointer list for Diag_Channel                                                                    */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_IoExtCj135_RomCh_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_DiagCh_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_DIAG_CHS_E]=
{
    { /* DEV0 */ 
        {
            RBA_IOEXTCJ135_SEQ_BIT_DIAG,                              /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Diag_Tx_cau16[0],                    /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Diag_Rx_au16[0]                      /* RX data pointer          */
        }
    }
};

/*-------------------------------------------------------------------------------------------------------------------*/
/* Generated access list for Diag_Channel SPI Sequences                                                              */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_IoExtCj135_SpiSeq_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_DiagSeq_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_DIAG_SEQS_E]=
{
    { /* DEV0 */
        {
            RBA_IOEXTCJ135_SEQ_BIT_DIAG,                              /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Diag_Seq          /* Diag SPI Sequence            */
        }
    }
};

#define  RBA_IOEXTCJ135_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/* SPI sequence for soft reset of all CJ135 devices                                                                  */
/*********************************************************************************************************************/

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel Softrst                                        [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST(const uint16, rba_IoExtCj135_Dev0_Softrst_Tx_cau16[RBA_IOEXTCJ135_SOFTRST_LEN]) =
{
    RBA_IOEXTCJ135_SOFTRST_CHA
};

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_IoExtCj135_Dev0_Softrst_Rx_au16[RBA_IOEXTCJ135_SOFTRST_LEN]);


#define  RBA_IOEXTCJ135_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*/
/* Generated access pointer list for Softrst_Channel                                                                 */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_IoExtCj135_RomCh_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_SoftrstCh_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_SOFTRST_CHS_E]=
{
    { /* DEV0 */ 
        {
            RBA_IOEXTCJ135_SEQ_BIT_SOFTRST,                           /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_Softrst_Tx_cau16[0],                 /* TX-ROM data pointer      */
            &rba_IoExtCj135_Dev0_Softrst_Rx_au16[0]                   /* RX data pointer          */
        }
    }
};

/*-------------------------------------------------------------------------------------------------------------------*/
/* Generated access list for Softrst_Channel SPI Sequences                                                           */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_IoExtCj135_SpiSeq_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_SoftrstSeq_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_SOFTRST_SEQS_E]=
{
    { /* DEV0 */
        {
            RBA_IOEXTCJ135_SEQ_BIT_SOFTRST,                           /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Softrst_Seq       /* Softrst SPI Sequence         */
        }
    }
};

#define  RBA_IOEXTCJ135_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/* Global array for storing the complete RAM,                                                                        */
/* is used as receive buffer for the following sequences                                                             */
/*********************************************************************************************************************/

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel RdRam1                                         [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST(const uint16, rba_IoExtCj135_Dev0_RdRam1_Tx_cau16[RBA_IOEXTCJ135_RDRAM1_LEN]) =
{
    RBA_IOEXTCJ135_RDRAM1_CHA
};

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel RdRam2                                         [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST(const uint16, rba_IoExtCj135_Dev0_RdRam2_Tx_cau16[RBA_IOEXTCJ135_RDRAM2_LEN]) =
{
    RBA_IOEXTCJ135_RDRAM2_CHA
};

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel RdRam3                                         [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST(const uint16, rba_IoExtCj135_Dev0_RdRam3_Tx_cau16[RBA_IOEXTCJ135_RDRAM3_LEN]) =
{
    RBA_IOEXTCJ135_RDRAM3_CHA
};

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration for the SPI Channel RdRam4                                         [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST(const uint16, rba_IoExtCj135_Dev0_RdRam4_Tx_cau16[RBA_IOEXTCJ135_RDRAM4_LEN]) =
{
    RBA_IOEXTCJ135_RDRAM4_CHA
};


/*-------------------------------------------------------------------------------------------------------------------*/
/* **** Declaration for the SPI Sequence buffer for Ram Access                     [Device 0]                        */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_BUFFER(rba_IoExtCj135_RamBnk_MeasVal_tun, rba_IoExtCj135_RamBnk_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUMBUF]);

#define  RBA_IOEXTCJ135_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*/
/* Generated access pointer list for Ram_Channel                                                                     */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_IoExtCj135_RamCh_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_RamCh_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_RAM_CHS_E]=
{
    { /* DEV0 */ 
        {
            RBA_IOEXTCJ135_SEQ_BIT_RDRAM,                             /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_RdRam1_Tx_cau16[0]                   /* TX-ROM data pointer      */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_RDRAM,                             /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_RdRam2_Tx_cau16[0]                   /* TX-ROM data pointer      */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_RDRAM,                             /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_RdRam3_Tx_cau16[0]                   /* TX-ROM data pointer      */
        },
        {
            RBA_IOEXTCJ135_SEQ_BIT_RDRAM,                             /* sequence request bit pos */
            &rba_IoExtCj135_Dev0_RdRam4_Tx_cau16[0]                   /* TX-ROM data pointer      */
        }
    }
};

/*-------------------------------------------------------------------------------------------------------------------*/
/* Generated access list for Ram_Channel SPI Sequences                                                               */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_IoExtCj135_SpiSeq_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_RamSeq_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_RAM_SEQS_E]=
{
    { /* DEV0 */
        {
            RBA_IOEXTCJ135_SEQ_BIT_RDRAM,                             /* sequence request bit pos */
            SpiConf_SpiSequence_rba_IoExtCj135_Dev0_RdRam_Seq         /* RdRam SPI Sequence           */
        }
    }
};

#define  RBA_IOEXTCJ135_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/* Block for SPI INIT function                                                                                       */
/* Initialise the SPI TX/RX buffer pointer                                                                           */
/*********************************************************************************************************************/

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*/
/* SPI Init function                                                                                                 */
/*-------------------------------------------------------------------------------------------------------------------*/

FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Dev0_Spi_Ini(void)
{
    Std_ReturnType   valUnused_uo = E_OK;

    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_ConfDsp_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_ConfDsp_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_ConfDsp_Rx_au16[0],
                                   RBA_IOEXTCJ135_CONFDSP_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Diag_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Diag_Tx_cau16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Diag_Rx_au16[0],
                                   RBA_IOEXTCJ135_DIAG_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Ini_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Ini_Tx_cau16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Ini_Rx_au16[0],
                                   RBA_IOEXTCJ135_INI_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_IpOff_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_IpOff_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_IpOff_Rx_au16[0],
                                   RBA_IOEXTCJ135_IPOFF_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Mode_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Mode_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Mode_Rx_au16[0],
                                   RBA_IOEXTCJ135_MODE_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_RefPat_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_RefPat_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_RefPat_Rx_au16[0],
                                   RBA_IOEXTCJ135_REFPAT_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Softrst_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Softrst_Tx_cau16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Softrst_Rx_au16[0],
                                   RBA_IOEXTCJ135_SOFTRST_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_SteerPat_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_SteerPat_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_SteerPat_Rx_au16[0],
                                   RBA_IOEXTCJ135_STEERPAT_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Trim_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Trim_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Trim_Rx_au16[0],
                                   RBA_IOEXTCJ135_TRIM_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_UnSet_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_UnSet_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_UnSet_Rx_au16[0],
                                   RBA_IOEXTCJ135_UNSET_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Unb0_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Unb0_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Unb0_Rx_au16[0],
                                   RBA_IOEXTCJ135_UNB0_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Unb1_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Unb1_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Unb1_Rx_au16[0],
                                   RBA_IOEXTCJ135_UNB1_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Unb2_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Unb2_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Unb2_Rx_au16[0],
                                   RBA_IOEXTCJ135_UNB2_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Up0Ln_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Up0Ln_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Up0Ln_Rx_au16[0],
                                   RBA_IOEXTCJ135_UP0LN_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Up0Rch_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Up0Rch_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Up0Rch_Rx_au16[0],
                                   RBA_IOEXTCJ135_UP0RCH_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Upb0_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Upb0_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Upb0_Rx_au16[0],
                                   RBA_IOEXTCJ135_UPB0_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Upb1_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Upb1_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Upb1_Rx_au16[0],
                                   RBA_IOEXTCJ135_UPB1_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Upb2_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Upb2_Tx_au16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_Upb2_Rx_au16[0],
                                   RBA_IOEXTCJ135_UPB2_LEN
                                 );

    (void)valUnused_uo; /* Avoid unused variable warning */
}


/*-------------------------------------------------------------------------------------------------------------------*/
/* SPI Init function calls                                                                                           */
/*-------------------------------------------------------------------------------------------------------------------*/

FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Spi_Ini(uint32 idxDev_u32)
{
    switch(idxDev_u32)
    {
        case (uint32)0:
        {
            rba_IoExtCj135_Dev0_Spi_Ini();
        }
        break;

        default:
        {
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_INI
                                           ,RBA_IOEXTCJ135_E_DEFAULT_PATH_INI
                                           ,(uint8)idxDev_u32
                                          )
        }
        break;
    }
}


/*-------------------------------------------------------------------------------------------------------------------*/
/* SPI Ram Bank switch function                                                                                      */
/*-------------------------------------------------------------------------------------------------------------------*/

FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Dev0_Set_RamBank(uint8 actBuf_u8)
{
    Std_ReturnType valUnused_uo = E_OK;

    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_RdRam1_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_RdRam1_Tx_cau16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_RdRam1_Rx_au16,
                                   RBA_IOEXTCJ135_RDRAM1_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_RdRam2_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_RdRam2_Tx_cau16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_RdRam2_Rx_au16,
                                   RBA_IOEXTCJ135_RDRAM2_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_RdRam3_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_RdRam3_Tx_cau16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_RdRam3_Rx_au16,
                                   RBA_IOEXTCJ135_RDRAM3_LEN
                                 );
    /* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */
    valUnused_uo = Spi_RbSetupEB (
                                   SpiConf_SpiChannel_rba_IoExtCj135_Dev0_RdRam4_Cha,
                                   (const Spi_DataBufferType *)&rba_IoExtCj135_Dev0_RdRam4_Tx_cau16[0],
                                   (Spi_DataBufferType *)&rba_IoExtCj135_Dev0_RdRam4_Rx_au16,
                                   RBA_IOEXTCJ135_RDRAM4_LEN
                                 );
    (void)valUnused_uo; /* Avoid unused variable warning */
}


/*-------------------------------------------------------------------------------------------------------------------*/
/* SPI Ram Bank Init function calls                                                                                  */
/*-------------------------------------------------------------------------------------------------------------------*/

FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Set_RamBank(uint32 idxDev_u32, uint8 actBuf_u8)
{
    switch(idxDev_u32)
    {
        case (uint32)0:
        {
            rba_IoExtCj135_Dev0_Set_RamBank(actBuf_u8);
        }
        break;

        default:
        {
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_RAMBNK
                                           ,RBA_IOEXTCJ135_E_DEFAULT_PATH_SET_RAMBANK
                                           ,(uint8)idxDev_u32
                                          )
        }
        break;
    }
}

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/* GTM Heater defines                                                                                                */
/*********************************************************************************************************************/
#define  RBA_IOEXTCJ135_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


/*-------------------------------------------------------------------------------------------------------------------*/
/* Gtm Heater signal table for GTM                                                                                   */
/*-------------------------------------------------------------------------------------------------------------------*/

CONST(rba_Gtm_SyncPwm_OutId_ten, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_HtrSig_caen [RBA_IOEXTCJ135_MAX_NUM_DEV]= 
{
    rba_Gtm_SyncPwmOut_rba_IoExtCj135_HtrCtrl0
};








#define  RBA_IOEXTCJ135_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

#ifdef RBA_IOEXTCJ135_CFG_DEBUG
VAR(rba_IoExtCj135_HtrPwmDbg_tst,   RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CfgHtrDbg_ast[RBA_IOEXTCJ135_MAX_NUM_DEV];
#endif

VAR(rba_IoExtCj135_HtrPwm_tst,      RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CfgHtr_ast[RBA_IOEXTCJ135_MAX_NUM_DEV];
VAR(rba_IoExtCj135_TstPlsState_ten, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_TstPlsReq_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
VAR(rba_IoExtCj135_diaBuffStore_tst, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_stDiaBuf_ast[RBA_IOEXTCJ135_MAX_NUM_DEV];
#endif

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(boolean, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CfgHtrAvgOn_b;

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
VAR(boolean, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_stQueueEmpty_b;
#endif

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_numSpan_u8;

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
VAR(volatile uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_ctQueueIdx_vu8;
#endif

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H


/*! @} */
