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
***************************************************************************************************
</RBHead>*/


#ifndef RBA_IOEXTCY327_PRV_H
#define RBA_IOEXTCY327_PRV_H

/**
 ***************************************************************************************************
 * moduledescription  :  private header for RBA_IOEXTCY327 device driver
 *
 ***************************************************************************************************
 */

#include "Mcu.h"
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) ||          \
        (MCU_AR_RELEASE_MAJOR_VERSION !=RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) ||         \
        (MCU_AR_RELEASE_MINOR_VERSION !=RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) ||       \
        (DET_AR_RELEASE_MAJOR_VERSION !=RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) ||        \
        (DET_AR_RELEASE_MINOR_VERSION !=RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

#include "Bfx.h"
#if (!defined(BFX_AR_RELEASE_MAJOR_VERSION) ||      \
        (BFX_AR_RELEASE_MAJOR_VERSION !=RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(BFX_AR_RELEASE_MINOR_VERSION) ||       \
        (BFX_AR_RELEASE_MINOR_VERSION !=RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "NvM.h"
#if (!defined(NVM_AR_RELEASE_MAJOR_VERSION) ||       \
        (NVM_AR_RELEASE_MAJOR_VERSION !=RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(NVM_AR_RELEASE_MINOR_VERSION) ||        \
        (NVM_AR_RELEASE_MINOR_VERSION !=RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)

// mask corresponding to R_WAK_CAN & CAN_STBY
#define RBA_IOEXTCY327_CANWAK_LOCK_MSK                (RBA_IOEXTCY327_WAKCAN_RCANWAK_MSK | \
                                                      RBA_IOEXTCY327_WAKCAN_CANSTBY_MSK)

#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */

// Service IDs
#define RBA_IOEXTCY327_SERVICE_ID_GETVERSIONINFO      0x01 // Service ID of the rba_IoExtCy327_GetVersionInfo API
#define RBA_IOEXTCY327_SERVICE_ID_INIT                0x02 // Service ID of the rba_IoExtCy327_Init API
#define RBA_IOEXTCY327_SERVICE_ID_GET_STC             0x03 // Service ID of the rba_IoExtCy327_GetStc API
#define RBA_IOEXTCY327_SERVICE_ID_SET_STC             0x04 // Service ID of the rba_IoExtCy327_SetStc API
#define RBA_IOEXTCY327_SERVICE_ID_START_STC           0x05 // Service ID of the rba_IoExtCy327_StartStc API
#define RBA_IOEXTCY327_SERVICE_ID_STOP_STC            0x06 // Service ID of the rba_IoExtCy327_StopStc API
#define RBA_IOEXTCY327_SERVICE_ID_PWR_GET_WAK_SRC     0x07 // Service ID of the rba_IoExtCy327_GetWakeUpSource API
#define RBA_IOEXTCY327_SERVICE_ID_OPEN_MRLY           0x08 // Service ID of the rba_IoExtCy327_OpenMrly API
#define RBA_IOEXTCY327_SERVICE_ID_FINISH_WAKEUP       0x09 // Service ID of the rba_IoExtCy327_FinishWakeUp API
#define RBA_IOEXTCY327_SERVICE_ID_PSOFF               0x0A // Service ID of the rba_IoExtCy327_SwitchOffPwrSply API
#define RBA_IOEXTCY327_SERVICE_ID_PWRSET              0x0B // Service ID of the PwrSet sequencing
#define RBA_IOEXTCY327_SERVICE_ID_ABSAPI              0x0C // Service ID of the abstract APIs in use
#define RBA_IOEXTCY327_SERVICE_ID_MRLYTESTIMP         0x0D // Service ID of the rba_IoExtCy327_SetMrlyTestImp
#define RBA_IOEXTCY327_SERVICE_ID_GETMRLYERRINFO      0x0E // Service ID of the rba_IoExtCy327_GetMrlyErrInfo
#define RBA_IOEXTCY327_SERVICE_ID_PWR_SET_CAN_WAK_COND  0x0F// ServiceID of rba_IoExtCy327_PwrSetCanWakCond
#define RBA_IOEXTCY327_SERVICE_ID_GET_DIAG_INFO       0x10 // Service ID of the rba_IoExtCy327_SplyGetDiagInfo
#define RBA_IOEXTCY327_SERVICE_ID_MCUDIO_SET          0x20 // Service ID of the rba_IoExtCy327_Diag_Sequence
#define RBA_IOEXTCY327_SERVICE_ID_MEMWR_API           0x30 // Service ID of the rba_IoExtCy327_MemWr
#define RBA_IOEXTCY327_SERVICE_ID_MEMRD_API           0x31 // Service ID of the rba_IoExtCy327_MemRd
#define RBA_IOEXTCY327_SERVICE_ID_KEEPALIVE_ERR_INI   0x32 // Service ID of the rba_IoExtCy327_KeepAliveErrorIni
#define RBA_IOEXTCY327_SERVICE_ID_KEEPALIVE_ERR       0x33 // Service ID of the rba_IoExtCy327_KeepAliveError
#define RBA_IOEXTCY327_SERVICE_ID_DIOWAK_GETAPI       0x40 // Service ID of the rba_IoExtCy327_DIOAPI
#define RBA_IOEXTCY327_SERVICE_ID_DIOWAK_SETAPI       0x41 // Service ID of the rba_IoExtCy327_DIOAPI
#define RBA_IOEXTCY327_SERVICE_ID_PWRSETINITREG       0x42 // Service ID of the rba_IoExtCy327_PWRSETInitReg
#define RBA_IOEXTCY327_SERVICE_ID_GET_VLTSPLY         0x50 // Service ID of the rba_IoExtCy327_SetVltSply
#define RBA_IOEXTCY327_SERVICE_ID_SET_VLTSPLY         0x51 // Service ID of the rba_IoExtCy327_GetVltSply
#define RBA_IOEXTCY327_SERVICE_ID_STCREGSET           0x52 // Service ID of the rba_IoExtCy327_STCREGSET

#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)
#define RBA_IOEXTCY327_SERVICE_ID_CANMODE_FLIP        0x60 // Service ID of the rba_IoExtCy327_CANMODE_FLIP
#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */

#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
// Error codes
#define RBA_IOEXTCY327_E_PARAM_CONFIG            0x01 // Parameter error: invalid pointer to configuration data
#define RBA_IOEXTCY327_E_PARAM_NULL              0x02 // Parameter error: null pointer
#define RBA_IOEXTCY327_E_PARAM_RANGE             0x03 // Parameter error: out of range
#define RBA_IOEXTCY327_E_PARAM_MODE              0x04 // Parameter error: mode not supported
#define RBA_IOEXTCY327_E_STC_DIS                 0x0E // Error: stop-counter is disabled (in this post-build config)
#define RBA_IOEXTCY327_E_COM_SPI                 0x11 // Communication error: SPI Tx or Rx failed
#define RBA_IOEXTCY327_E_SEQ_SPI                 0x12 // SPI Sequence error: Seq not added in SPI queue successfully
#define RBA_IOEXTCY327_E_SEQ_NO_INIT             0x20 // Sequence error: module not initialized yet
#define RBA_IOEXTCY327_E_SEQ_REINIT              0x21 // Sequence error: init API invoked more than once
#define RBA_IOEXTCY327_E_OPEN_MRLY_ST_ON         0x30 // Conditional error: ST is ON, Main Relay can't be opened
#define RBA_IOEXTCY327_E_PSOFF                   0x31 //Conditional error: ST is ON, powersupply can't be switched Off
#define RBA_IOEXTCY327_E_MCUSET_NOK              0x40 // Error: MCUDIO control to port is problematic
#define RBA_IOEXTCY327_E_NVM_WRITE_NOK           0x50 // Error: NVM writing error
#define RBA_IOEXTCY327_E_NVM_READ_NOK            0x51 // Error: NVM reading error
#define RBA_IOEXTCY327_E_NVRAMBLK_SETTING_NOK    0x52 // Error: for setting the RAM block status of an NVRAM block
#define RBA_IOEXTCY327_E_COUNTER_VALUE_ZERO      0x53 // Error: Zero is passed as the value for STC timer.
#define RBA_IOEXTCY327_E_ABS_API_IN_USE          0x60 // Bit API related to Abstract API is in use with Abstract API
#define RBA_IOEXTCY327_E_DIOWAK_SIGNAL_RANGE     0x70 // Signal-id of DIO request is out of valid range.
#define RBA_IOEXTCY327_E_DIOWAK_SIGRQ_INVALID    0x71 // Request to set the configured DIO signal is invalid.
#define RBA_IOEXTCY327_E_DIO_API_IN_USE          0x72 // DIO API are being used for WAKi pin. Pwr API usage invalid.
#define RBA_IOEXTCY327_E_DIOWAK_PINCFG_INVALID   0x73 // Invalid pin configuration for DIO API.
#define RBA_IOEXTCY327_E_VLTSPLY_INVALID_SIG     0x80 // Invalid signal id for VltSply Cntrl.

#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)
#define RBA_IOEXTCY327_E_CANMODE_FLIP            0x90 // Unable to Flip the CAN mode.
#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */

#endif


#define RBA_IOEXTCY327_CHECK_BYTE_MASK           0x3E00u             /* mask for the received checkbytes    */
#define RBA_IOEXTCY327_CHECK_BYTE_VALUE          0x2A00u             /* value of the checkbytes             */

/* SPI commands for the RBA_IOEXTCY327                                                                     */
#define RBA_IOEXTCY327_RD_IDENT                  0xC000u
#define RBA_IOEXTCY327_RD_IDENT0                 RBA_IOEXTCY327_RD_IDENT
#define RBA_IOEXTCY327_RD_IDENT1                 RBA_IOEXTCY327_RD_IDENT
/*                                               0xC100u                                                    */
#define RBA_IOEXTCY327_RD_REV                    0xC200u
/*                                               0xC300u                                                   */
#define RBA_IOEXTCY327_RD_CUI_ADR                0xC400u
#define RBA_IOEXTCY327_WR_CUI_ADR                0xC500u
#define RBA_IOEXTCY327_RD_WAK                    0xC600u
/*                                               0xC700u                                                    */
#define RBA_IOEXTCY327_RD_STATUS                 0xC800u
#define RBA_IOEXTCY327_WR_STATUS                 0xC900u
#define RBA_IOEXTCY327_WR_STATUS0                RBA_IOEXTCY327_WR_STATUS
#define RBA_IOEXTCY327_WR_STATUS1                RBA_IOEXTCY327_WR_STATUS
#define RBA_IOEXTCY327_WR_STATUS2                RBA_IOEXTCY327_WR_STATUS
#define RBA_IOEXTCY327_WR_STATUS3                RBA_IOEXTCY327_WR_STATUS
#define RBA_IOEXTCY327_WR_STATUS_OFF             RBA_IOEXTCY327_WR_STATUS
#define RBA_IOEXTCY327_WR_STATUS_ON              RBA_IOEXTCY327_WR_STATUS
#define RBA_IOEXTCY327_WR_STATUS_ORI             RBA_IOEXTCY327_WR_STATUS
#define RBA_IOEXTCY327_WR_FIN_WAK                RBA_IOEXTCY327_WR_STATUS
#define RBA_IOEXTCY327_WR_FIN_WAK_E              RBA_IOEXTCY327_WR_STATUS
#define RBA_IOEXTCY327_RD_INIT                   0xCA00u
#define RBA_IOEXTCY327_WR_INIT                   0xCB00u
#define RBA_IOEXTCY327_RD_RESP_TIME              0xCC00u
#define RBA_IOEXTCY327_WR_RESP_TIME              0xCD00u
#define RBA_IOEXTCY327_RD_MR                     0xCE00u
#define RBA_IOEXTCY327_RD_MR0                    RBA_IOEXTCY327_RD_MR
#define RBA_IOEXTCY327_RD_MR1                    RBA_IOEXTCY327_RD_MR
#define RBA_IOEXTCY327_RD_MR2                    RBA_IOEXTCY327_RD_MR
#define RBA_IOEXTCY327_RD_MR3                    RBA_IOEXTCY327_RD_MR
#define RBA_IOEXTCY327_RD_MR_SCB                 RBA_IOEXTCY327_RD_MR
#define RBA_IOEXTCY327_RD_MR_OLSCG               RBA_IOEXTCY327_RD_MR
#define RBA_IOEXTCY327_RD_MR_OL                  RBA_IOEXTCY327_RD_MR
#define RBA_IOEXTCY327_WR_MR                     0xCF00u
#define RBA_IOEXTCY327_WR_MR0                    RBA_IOEXTCY327_WR_MR
#define RBA_IOEXTCY327_WR_MR1                    RBA_IOEXTCY327_WR_MR
#define RBA_IOEXTCY327_WR_MR2                    RBA_IOEXTCY327_WR_MR
#define RBA_IOEXTCY327_WR_MR3                    RBA_IOEXTCY327_WR_MR
#define RBA_IOEXTCY327_WR_MR_ORI                 RBA_IOEXTCY327_WR_MR
#define RBA_IOEXTCY327_RD_DIA_Gx_SCG             0xD000u
/*                                               0xD100u                                                    */
#define RBA_IOEXTCY327_RD_DIA_Gx_REG             0xD200u
/*                                               0xD300u                                                    */
#define RBA_IOEXTCY327_RD_VREG                   0xD400u
#define RBA_IOEXTCY327_WR_VREG                   0xD500u
#define RBA_IOEXTCY327_RD_REGOV                  0xD600u
/*                                               0xD700u                                                    */
#define RBA_IOEXTCY327_RD_WAKPIN_INI             0xD800u
#define RBA_IOEXTCY327_WR_WAKPIN_INI             0xD900u
#define RBA_IOEXTCY327_RD_WAK_CAN                0xDA00u
#define RBA_IOEXTCY327_WR_WAK_CAN                0xDB00u
#define RBA_IOEXTCY327_RD_CAN_DIAG               0xDC00u
/*                                               0xDD00                                                    */
#define RBA_IOEXTCY327_RD_STC0                   0xDE00u
#define RBA_IOEXTCY327_RD_STC_TRIG               0xDE00u       /*Trigger to capture STC value to Shadow Reg */
#define RBA_IOEXTCY327_WR_STC0                   0xDF00u
#define RBA_IOEXTCY327_RD_STC1                   0xE000u
#define RBA_IOEXTCY327_WR_STC1                   0xE100u
#define RBA_IOEXTCY327_RD_STC2                   0xE200u
#define RBA_IOEXTCY327_WR_STC2                   0xE300u
#define RBA_IOEXTCY327_RD_STC_CON                0xE400u
#define RBA_IOEXTCY327_WR_STC_CON                0xE500u
/*                                               0xE600                                                    */
#define RBA_IOEXTCY327_WR_RESP                   0xE700u
#define RBA_IOEXTCY327_WR_RESP3                  RBA_IOEXTCY327_WR_RESP
#define RBA_IOEXTCY327_WR_RESP2                  RBA_IOEXTCY327_WR_RESP
#define RBA_IOEXTCY327_WR_RESP1                  RBA_IOEXTCY327_WR_RESP
#define RBA_IOEXTCY327_WR_RESP0                  RBA_IOEXTCY327_WR_RESP
#define RBA_IOEXTCY327_RD_REQULO                 0xE800u
/*                                               0xE900u                                                    */
#define RBA_IOEXTCY327_RD_REQUHI                 0xEA00u
/*                                               0xEB00u                                                    */
#define RBA_IOEXTCY327_RD_CNT                    0xEC00u
/*                                               0xED00u                                                    */
#define RBA_IOEXTCY327_RD_AB1_LOCK               0xEE00u
#define RBA_IOEXTCY327_WR_AB1_LOCK               0xEF00u
#define RBA_IOEXTCY327_RD_CUI                    0xF000u
#define RBA_IOEXTCY327_WR_CUI                    0xF100u
#define RBA_IOEXTCY327_RD_CONF                   0xF200u
#define RBA_IOEXTCY327_WR_CONF                   0xF300u
#define RBA_IOEXTCY327_RD_SYSSTAT                0xF400u
/*                                               0xF500                                                    */
/*                                               0xF600                                                    */
#define RBA_IOEXTCY327_UNLOCK                    0xF755u
/*                                               0xF800                                                    */
#define RBA_IOEXTCY327_LOCK                      0xF9AAu
/*                                               0xFA00                                                    */
#define RBA_IOEXTCY327_SW_RST                    0xFBA5u
/*                                               0xFC00                                                    */
#define RBA_IOEXTCY327_RSTC_SW                   0xFD5Au
/*                                               0xFE00                                                    */
#define RBA_IOEXTCY327_TAP_ACCESS                0xFF00u

#define RBA_IOEXTCY327_WR_RST5_SW         0xFDC3 /**RST5_SW command 'FD' followed by fixed sequence 'C3'**/
/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/**************************************************************************************************/
/* definitions Chip information                                                          */
/**************************************************************************************************/
#define RBA_IOEXTCY327_STEP_A      0x0Au
#define RBA_IOEXTCY327_STEP_B      0x0Bu


/* possible monitoring module SPI transaction types                                               */
#define RBA_IOEXTCY327_NOTRANS_E  0u                 /* no transaction                                      */
#define RBA_IOEXTCY327_RESPTIME_E 1u                 /* "set response time" transaction                     */
#define RBA_IOEXTCY327_TRANSMIT_E 2u                 /* "standard" transaction                              */
#define RBA_IOEXTCY327_REQQUERY_E 3u                 /* "request query" transaction                         */

/**************************************************************************************************/
/* definitions NVRAM information                                                          */
/**************************************************************************************************/
#define RBA_IOEXTCY327_NVRAM_SIZE         16       /* 16 Registers (8 Bit Each) available for Customer Use         */

#if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON)
#define RBA_IOEXTCY327_PRV_STC_NVM_BUF0   0        /* 0th buffer of NVRAM writting to store STC attrib for STC Mode*/
#define RBA_IOEXTCY327_PRV_STC_NVM_BUF1   1        /* 1st buffer of NVRAM writting to store STC attrib for STC Mode*/

#define RBA_IOEXTCY327_PRV_STC_NVM_BUFLEN 2        /* Lenth of NVRAM buffer used to store STC attrib for STC Mode  */

#define RBA_IOEXTCY327_STCMODE_PRV_BIT15_SET  0x8000u /* 15 th bit of prot is used to indicate the occurence of
                                                                  Software reset of softreset*/
#endif

/*
 ***************************************************************************************************
 * Variables and Structs
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
/* This struct contains variable internal data for RBA_IOEXTCY327                                                   */

/* Defines for abstract APIs - Start section                                                                        */

#define RBA_IOEXTCY327_PRV_NPSS           FALSE
#define RBA_IOEXTCY327_PRV_CLOSE_MRLY     0x00
#define RBA_IOEXTCY327_PRV_FINWAK         0x00
#define RBA_IOEXTCY327_PRV_COMPLETE        0x00
#define RBA_IOEXTCY327_PRV_PENDING         0x01
#define RBA_IOEXTCY327_PRV_PENDING_TX      0x02
#define RBA_IOEXTCY327_PRV_PENDING_TX1     0x03
#define RBA_IOEXTCY327_PRV_FAILED          0x04
#define RBA_IOEXTCY327_PRV_COM_ERR         0xFF
#define RBA_IOEXTCY327_PRV_NO_COM_ERR      0x00
#define RBA_IOEXTCY327_PRV_ST_ON           0x01
#define RBA_IOEXTCY327_PRV_RSETMR_SET      0x01
#define RBA_IOEXTCY327_PRV_E_COM_SPI       0x01u // Communication error: SPI Tx or Rx failed
#define RBA_IOEXTCY327_PRV_E_SEQ_SPI       0x02u // SPI Sequence error: Sequence not added in SPI queue successfully
#define RBA_IOEXTCY327_MSK_WAKEUPSOURCE_NONE     0x00u // No wakup
#define RBA_IOEXTCY327_MSK_CAN_WAKEUP_DIS  0x82u // can wakeup disabled
#define RBA_IOEXTCY327_MSK_CAN_WAKEUP_A    0x42u // CAN wakeup A type
#define RBA_IOEXTCY327_MSK_CAN_WAKEUP_B    0x81u // CAN wakeup B type
#define RBA_IOEXTCY327_MSK_CAN_WAKEUP_C    0x41u // CAN wakeup C type

/* Defines for abstract APIs - End section                                                                          */


#define RBA_IOEXTCY327_CLK_TOLERANCE         1040u             /* factor 1.04 i.e, +4% Tolerance  for Clk            */
#define RBA_IOEXTCY327_CONVFAC               1000u             /* to convert CLK_TOLERANCE factor to 1.04 from 1040, */
                                                              /* after multiplying with RBA_IOEXTCY327_RESPONSETIME */
#define RBA_IOEXTCY327_RESPONSETIME          50000            /* response time of 50 ms -> 50000 us                 */

#define tstCheckByteCy327(bvar)         (((bvar)& RBA_IOEXTCY327_CHECK_BYTE_MASK ) == RBA_IOEXTCY327_CHECK_BYTE_VALUE)

/* define for bits inside the ActSeq_u8 */
#define   RBA_IOEXTCY327_REQ_POWERSET    0x01u
#define   RBA_IOEXTCY327_REQ_STCSET      0x02u
#define   RBA_IOEXTCY327_REQ_NVRWR       0x04u
#define   RBA_IOEXTCY327_REQ_NVRRD       0x08
#define   RBA_IOEXTCY327_REQ_POWERSET2   0x10
#define   RBA_IOEXTCY327_REQ_MRSET       0x20u
#define   RBA_IOEXTCY327_REQ_PSOFSET     0x40u
#define   RBA_IOEXTCY327_REQ_NVR_WRSEQ   0x80u

/* define for bits inside the ActSeq2_u8 */
#define   RBA_IOEXTCY327_REQ_POWERSETINITREG    0x01u
#define   RBA_IOEXTCY327_REQ_STCCONSET          0x02u
#define   RBA_IOEXTCY327_REQ_STCREGSET          0x04u


#define   RBA_IOEXTCY327_MICROSECPERTICK  1600u
/* Define for Peripheral Monitoring */
#define RBA_IOEXTCY327_COM_ERRCTR_LIMIT               10
#define RBA_IOEXTCY327_NO_COM_ERR                     0
#define RBA_IOEXTCY327_COM_ERRCTR_INCRMNT             2

#define RBA_IOEXTCY327_INIT_PM_STATUS_MSK             0xD0u
#define RBA_IOEXTCY327_INIT_PM_INIT_MSK               0x7Fu
#define RBA_IOEXTCY327_INIT_PM_WAKPIN_MSK             0xDFu
#define RBA_IOEXTCY327_INIT_PM_LOCK_MSK               0x20u

#define RBA_IOEXTCY327_CHIP_ONE                       0
#define RBA_IOEXTCY327_CHIP_TWO                       1
/* unique index no. given for RST5_Sw, to maintain the code in pwrshdwn.c*/
#define RBA_IOEXTCY327_WP_IDX_WR_RST5_SW              898
#define RBA_IOEXTCY327_INVALID_SIGNAL_ID              0xFF

#define   RX_COMM_ERR_PRESENT             0u
#define   RX_COMM_ERR_NOTPRESENT          1u

/* define for Maximum number of available memory for System control */
#define RBA_IOEXTCY327_MAX_MEM_AVAL 0X0F
/* define for value to be written into peripheral Monitoring relevant byte of Cy327-RAM for reset condition */
#define  RBA_IOEXTCY327_PM _FLAG        0xA5
#define     RBA_IOEXTCY327_DIO_SIGNAL_START                         0x00u
#define     RBA_IOEXTCY327_DIO_SIGNAL_START_LATCH                   0x01u
#define     RBA_IOEXTCY327_MAX_DIOWAK_SIGNALS                       0x02u
#define     RBA_IOEXTCY327_DIO_STARTLATCH_OFFSET                    0x01u
#define     RBA_IOEXTCY327_DIOWAK_PIN1                              0x01u
#define     RBA_IOEXTCY327_DIOWAK_PIN2                              0x02u
#define     RBA_IOEXTCY327_DIOWAK_PIN3                              0x03u
#define     RBA_IOEXTCY327_DIOWAK_CLR                               0x00u

typedef struct
{
    uint8  xMemData_au8[RBA_IOEXTCY327_MAX_MEM_AVAL];   // array with the stored Data from the Cy327 RAM at Ini.
    uint8  xWrCmdPassed_u8;                             // number of registers written successfully.
    uint8  xWrErrOcc_u8;                                // number of errors occured during register write.
    uint8  xRdCmdPassed_u8;                             // number of registers written successfully.
    uint8  xRdErrOcc_u8;                                // number of errors occured during register write.
    uint8  xRdWasSucc_u8;                               // the reading of the RAM values at Ini was successfull.
} rba_IoExtCy327_GlobalMemAdr_tst;


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */
#if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON)
#define  RBA_IOEXTCY327_START_SEC_VAR_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

extern       Spi_DataType rba_IoExtCy327_xStcSetBuffer_auo[RBA_IOEXTCY327_STCSET_LEN];

#define  RBA_IOEXTCY327_STOP_SEC_VAR_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
#endif

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_32BIT
#include RBA_IOEXTCY327_MEMMAP_H

extern       uint32 rba_IoExtCy327_xStcGetBuffer_u32;

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_32BIT
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

extern       uint8 rba_IoExtCy327_xPowerFailed_u8;

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

//When MEM API is enabled following defines and structures will be used
#if (RBA_IOEXTCY327_CFG_MEM_API ==  STD_ON)
#define  RBA_IOEXTCY327_MEMWR_OFFSET             0x01 //Offset used during data sequence transmission
#define  RBA_IOEXTCY327_MEMWR_SEQ2_OFFSET        0x0A //Offset used for data and address during seq2 transmission
#define  RBA_IOEXTCY327_MEMWR_SEQ3_OFFSET        0x14 //Offset used for data and address during seq3 transmission
#define  RBA_IOEXTCY327_MEMWR_SEQLEN             0x1E //Number of bytes used in transmission
#define  RBA_IOEXTCY327_MEMRD_STATUS_PASSED      0x01 //memory interface status flag to indicate read was success
#define  RBA_IOEXTCY327_MEMRD_STATUS_FAILED      0x00 //memory interface status flag to indicate read was fail
#define  RBA_IOEXTCY327_MEMWR_STATUS_PASSED      0x00 //memory interface status passed
#define  RBA_IOEXTCY327_MEMWR_STATUS_FAILED      0x01 //memory interface status failed
#endif


#define  RBA_IOEXTCY327_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

extern       const rba_IoExtCy327_PbConfig_tst *rba_IoExtCy327_Prv_PbConfig_pcst;
#if (RBA_IOEXTCY327_CFG_MEM_API ==  STD_ON)
extern rba_IoExtCy327_GlobalMemAdr_tst      rba_IoExtCy327_GlobalMemAdr_st;
#endif
#define  RBA_IOEXTCY327_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H



#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

extern       void             rba_IoExtCy327_UpdatePowerGetBuffer(void);
extern       void             rba_IoExtCy327_UpdateStcGetBuffer(void);
extern       void             rba_IoExtCy327_CopyBackPowerSetBuffer(void);
extern       void             rba_IoExtCy327_CopyBackPowerSetInitRegBuffer(void);
extern       void             rba_IoExtCy327_CopyBackSTCRegSetBuffer(void);
extern       void             rba_IoExtCy327_CopyBackStcSetBuffer(void);
extern       void             rba_IoExtCy327_UpdateNvramBuffer(void);
extern       void             rba_IoExtCy327_CopyBackNvramWriteBuffer(void);
extern       uint32           rba_IoExtCy327_Timestamp(void);
extern       void             rba_IoExtCy327_Ini(void);
extern       void             rba_IoExtCy327_Proc_2ms(void);
extern       void             rba_IoExtCy327_Diag_Testimpulse(void);
extern       void             rba_IoExtCy327_PowerSet(uint16 SeqIdx_u16, uint16 bitMask_u16, uint16 bitValue_u16);
extern       void          rba_IoExtCy327_PowerSetInitReg (uint16 SeqIdx_u16, uint16 bitMask_u16, uint16 bitValue_u16);
extern       void          rba_IoExtCy327_STCRegSet (uint16 SeqIdx_u16, uint16 bitMask_u16, uint16 bitValue_u16);
extern       uint8            rba_IoExtCy327_PowerGet(uint16 SeqIdx_u16, uint16 bitMask_u16);
extern       Std_ReturnType   rba_IoExtCy327_PowerGetReg(uint16 SeqIdx_u16, uint8 * xSpiData_u8);


/***Abstract API - Start Section *****/
extern rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_OpenMrly(void);
extern rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_CloseMrly(void);
extern rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_SwitchOnPwrSply(void);
extern rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_SwitchOffPwrSply(void);
extern Std_ReturnType rba_IoExtCy327_GetWakeUpSource(rba_IoSigPwr_stWakeUpSources_tu8 *stSources_pu8);
extern rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_EnableWakeUp(void);
extern rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_FinishWakeUp(void);
extern rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_ReadPwrFailStatus(boolean  *hasFailed_pb);
extern void                          rba_IoExtCy327_SwitchToPollMode(void);
extern Std_ReturnType rba_IoExtCy327_PwrSetCanWakCond( rba_IoSigPwr_CanWakeCond_ten stSignal_en );

/***Abstract API - End Section *****/

/*sensor supply diag - Start section*/
extern Std_ReturnType rba_IoExtCy327_Diag_Sequence(void);

/*sensor supply diag - End section*/

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

#if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON)
#define  RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_16
#include RBA_IOEXTCY327_MEMMAP_H

/* variable in PROT-RAM-area which stores the Stc mode in NVM RAM */
extern uint16 rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUFLEN];

/* indicate the occurence of softreset or software reset */
extern uint16 rba_IoExtCy327_StcMode_Prv_u16;

#define  RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_16
#include RBA_IOEXTCY327_MEMMAP_H
#endif

#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)

#define  RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_8
#include RBA_IOEXTCY327_MEMMAP_H

/* variable in PROT-RAM-area which stores the number of times the Can wake up lock has occured  */
extern uint8 rba_IoExtCy327_CanWakeUpLock_Ctr_u8;

#define  RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_8
#include RBA_IOEXTCY327_MEMMAP_H

#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */

#define  RBA_IOEXTCY327_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

//ToDo - check once when monitoring team define RAM section which will be cleared durning RAM test(not yet defined)
extern       uint8 rba_IoExtCy327_Init_u8;   // Cy327 init successful
extern       uint8 rba_IoExtCy327_ComErr_ini;
extern       uint8 rba_IoExtCy327_ComErrInitReg_ini;
extern       Spi_DataType  rba_IoExtCy327_xPowerSetBuffer_auo[RBA_IOEXTCY327_PWRSET_0_LEN];
extern       Spi_DataType  rba_IoExtCy327_xPowerSetInitRegBuffer_auo[RBA_IOEXTCY327_PWRSETINITREG_0_LEN];
extern       Spi_DataType rba_IoExtCy327_xStcRegSetBuffer_auo[RBA_IOEXTCY327_STCREGSET_0_LEN];
extern       uint16 rba_IoExtCy327_PwrLen_u16;
extern       uint16 rba_IoExtCy327_PwrSetInitRegLen_u16;
extern       uint16 rba_IoExtCy327_STCRegSetLen_u16;
extern       uint16 rba_IoExtCy327_TI1Len_u16;
extern       uint16 rba_IoExtCy327_TI2Len_u16;
extern       rba_IoExtCy327_VarChipInfo_t rba_IoExtCy327_VarChipInfo_s;
extern       uint32  rba_IoExtCy327_stIniErr_au32[RBA_IOEXTCY327_NUM_CHIPS]; /*Initialization Error*/

#define  RBA_IOEXTCY327_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
extern       Spi_DataType  rba_IoExtCy327_xPowerGetBuffer_auo[RBA_IOEXTCY327_PWRGET_LEN] ;
extern       Spi_DataType  rba_IoExtCy327_xNvramWriteBuffer_auo[RBA_IOEXTCY327_NVRWR_LEN];
#define  RBA_IOEXTCY327_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

extern       boolean rba_IoExtCy327_Stc_EcuWakeUp_b ;
extern       boolean rba_IoExtCy327_Block_Stc_Read_Start_b;
extern       boolean rba_IoExtCy327_FakeStcMode_b;
extern       boolean rba_IoExtCy327_Previous_STC_Mode_WakeUpMode_b;
extern       boolean rba_IoExtCy327_Stc_NvmFail_b ;

#define  RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H
extern       boolean rba_IoExtCy327_osHasStarted_b;
extern       boolean rba_IoExtCy327_switchToIntrptMode_b;
extern       boolean rba_IoExtCy327_stSpiInterruptMode_b;
extern       boolean rba_IoExtCy327_CanTout_b ;
extern       boolean rba_IoExtCy327_stComErrHeal_ab[RBA_IOEXTCY327_NUM_CHIPS]; /* Heal Status communication error */
extern       boolean rba_IoExtCy327_KeepAliveDrvErr_ab[RBA_IOEXTCY327_NUM_CHIPS]; /* Pheripheral Error */
extern       boolean rba_IoExtCy327_stIniErr_ab[RBA_IOEXTCY327_NUM_CHIPS]; /*Initialization Error*/
extern       boolean rba_IoExtCy327_G1disable_b;
extern       boolean rba_IoExtCy327_G2disable_b;
extern       boolean rba_IoExtCy327_G3disable_b;
extern       boolean  rba_IoExtCy327_spiDiagSeqDelayFlag_b;  /* used to send the diag sequence 4ms after receive data
                                                                is validated */
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)

extern     boolean rba_IoExtCy327_isAbstractPwrApiInUse_b; /* bit(if TRUE) signifies that Abstract APIs are in use */
extern     boolean rba_IoExtCy327_stDioApiOn_b;   /* flag to denote DIO API has been configured and called.   */
#endif

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTCY327_MEMMAP_H
//ToDo - check once when monitoring team define RAM section which will be cleared durning RAM test(not yet defined)
extern       uint8 rba_IoExtCy327_wak1_u8;//  extern dec for wak(i) -- i =1,2,3
extern       uint8 rba_IoExtCy327_wak2_u8;//  extern dec for wak(i)
extern       uint8 rba_IoExtCy327_wak3_u8;//  extern dec for wak(i)
extern       uint8 rba_IoExtCy327_ctComErr_au8[RBA_IOEXTCY327_NUM_CHIPS];  /* Communication Error */
extern       uint8 rba_IoExtCy327_numLastTrans_u8;
extern       uint8 rba_IoExtCy327_ChipStep_u8;
extern       uint8 rba_IoExtCy327_EvtPortCtrlNumTstpls_u8; /* config data for no. of testpulses*/
extern       uint8 rba_IoExtCy327_cntrG1TstplsRecover_u8;
extern       uint8 rba_IoExtCy327_cntrG2TstplsRecover_u8;
extern       uint8 rba_IoExtCy327_cntrG3TstplsRecover_u8;
extern uint8  rba_IoExtCy327_ctSpiDiagSeq_u8;  /* counter to genarate delay for diag sequence */

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_16BIT
#include RBA_IOEXTCY327_MEMMAP_H

extern       rba_IoSigDio_idSignal_tu16 rba_IoExtCy327_xMcuDio_u16;
extern       uint16 rba_IoExtCy327_EvtTstPlsOnTimeBegin_u16; /* config data for Offtime*/
extern       uint16 rba_IoExtCy327_EvtTstPlsOnTimeEnd_u16;/*config data for ontime + offtime*/

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_16BIT
#include RBA_IOEXTCY327_MEMMAP_H


#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
//ToDo - check once when monitoring team define RAM section which will be cleared durning RAM test(not yet defined)

extern        uint8 rba_IoExtCy327_xNvramBuffer_u8[RBA_IOEXTCY327_NVRAM_SIZE];  /*global buffer for the stop-counter*/
extern       uint16  rba_IoExtCy327_stFaultCOM_u16; //extern for Comm. err while spi comm during ini, Reini, Tx and Rx
extern       rba_IoSigDio_stSignal_ten rba_IoExtCy327_xEvtPinStActive_e;
extern       rba_IoSigDio_stSignal_ten rba_IoExtCy327_xEvtPinStIdle_e;
extern       rba_IoExtCy327_ChipError_tst rba_IoExtCy327_Prv_MainRelayDiag_st;

#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)
extern       rba_IoSigDio_stSignal_ten rba_IoExtCy327_CanRx_en;
#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

/*Only to make the build through*/
#define   RBA_IOEXTCY327_FAULT_PERCENT_00            0u
#define   RBA_IOEXTCY327_FAULT_PERCENT_100           15u
#define   RBA_IOEXTCY327_FAULT_00            0u
#define   RBA_IOEXTCY327_FAULT_100           15u

/**************************************************************************************************
*      Register ID_REG:  (read only with RBA_IOEXTCY327_RD_IDENT)                                *
*                                                                                                *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 1011 0010 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |  <-------------------Device number (0xB2)-------------------->|                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_ID_MSK                    0xFFu  /*                                                  */
#define RBA_IOEXTCY327_ID_BP                     0     /*                                                  */
#define RBA_IOEXTCY327_ID_VALUE                  0xB2  /*  fix value giben by HW                           */
/**************************************************************************************************/



/**************************************************************************************************
*      Register REV_REG:  (read only with RBA_IOEXTCY327_RD_REV)                                 *
*                                                                                                *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = tbd       *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |  <---SW revision------------> | <---------Mask revision------>|                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_REV_MSR_MSK               0x0Fu  /*                                                  */
#define RBA_IOEXTCY327_REV_MSR_BP                0u    /*                                                  */
#define RBA_IOEXTCY327_REV_SWR_MSK               0xF0u  /*                                                  */
#define RBA_IOEXTCY327_REV_SWR_BP                4 u    /*                                                  */
/**************************************************************************************************/



/**************************************************************************************************
*      Register DIA_GX:  (read only with RBA_IOEXTCY327_RD_DIA_Gx_REG)                           *
*      diagnosis sensor supply register                                                          *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 1111 1111 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |SVD4-UV|SVD4-OV|SVD3-UV|SVD3-OV|SVD2-UV|SVD2-OV|SVD1-UV|SVD1-OV|                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_DIAGXREG_SVD1OV_MSK       0x01u  /* Bit=0 : overvoltage                              */
#define RBA_IOEXTCY327_DIAGXREG_SVD1UV_MSK       0x02u  /* Bit=0 : undervoltage                             */
#define RBA_IOEXTCY327_DIAGXREG_SVD2OV_MSK       0x04u  /* Bit=0 : overvoltage                              */
#define RBA_IOEXTCY327_DIAGXREG_SVD2UV_MSK       0x08u  /* Bit=0 : undervoltage                             */
#define RBA_IOEXTCY327_DIAGXREG_SVD3OV_MSK       0x10u  /* Bit=0 : overvoltage                              */
#define RBA_IOEXTCY327_DIAGXREG_SVD3UV_MSK       0x20u  /* Bit=0 : undervoltage                             */
#define RBA_IOEXTCY327_DIAGXREG_SVD4OV_MSK       0x40u  /* Bit=0 : overvoltage                              */
#define RBA_IOEXTCY327_DIAGXREG_SVD4UV_MSK       0x80u  /* Bit=0 : undervoltage                             */

/**************************************************************************************************
*      Register DIA_GX_SCG:  (read only with RBA_IOEXTCY327_RD_DIA_Gx_SCG)                       *
*      diagnosis sensor supply register                                                          *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = xxxx x111 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      | VDL2  | VDL1  | VDL0  |  OT   |G4_SCG |G3_SCG |G2_SCG |G1_SCG |                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_GxTSTPLS_REQ            0x01u  /* Bit=1 : G1 testpulse requested                     */
#define RBA_IOEXTCY327_GxTSTPLS_REQ_CLR        0x00u  /* Bit=1 : G1 testpulse requested                     */
#define RBA_IOEXTCY327_DIAGXSCG_G1SCG_MSK      0x01u  /* Bit=0 : short to ground                            */
#define RBA_IOEXTCY327_DIAGXSCG_G2SCG_MSK      0x02u  /* Bit=0 : short to ground                            */
#define RBA_IOEXTCY327_DIAGXSCG_G3SCG_MSK      0x04u  /* Bit=0 : short to ground                            */
#define RBA_IOEXTCY327_DIAGXSCG_G4SCG_MSK      0x08u  /* Bit=0 : short to ground                            */
#define RBA_IOEXTCY327_DIAGXSCG_OT_MSK         0x10u  /* Bit=0 : overtemp                                   */
#define RBA_IOEXTCY327_DIAGXSCG_VDL0_MSK       0x20u  /* state of pin VDL0                                  */
#define RBA_IOEXTCY327_DIAGXSCG_VDL1_MSK       0x40u  /* state of pin VDL1                                  */
#define RBA_IOEXTCY327_DIAGXSCG_VDL2_MSK       0x80u  /* state of pin VDL2                                  */
/* -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -  */

/**************************************************************************************************
*      Register REG_OV_DIAG:  (read only with RBA_IOEXTCY327_RD_REGOV)                           *
*      overvoltage diag register                                                                 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = xxxx xxxx *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |R_WAK3E|R_WAK2E|R_WAK1E|VDDL_OV|VDDE_OV|VDD3_OV|VDD5_OV|STC_UF |                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_REGOV_STCUF_MSK           0x01u  /* 1 = Stopcounter underflow                        */
#define RBA_IOEXTCY327_REGOV_VDD5OV_MSK          0x02u  /* 0 = overvoltage                                  */
#define RBA_IOEXTCY327_REGOV_VDD3OV_MSK          0x04u  /* 0 = overvoltage                                  */
#define RBA_IOEXTCY327_REGOV_VDDEOV_MSK          0x08u  /* 0 = overvoltage                                  */
#define RBA_IOEXTCY327_REGOV_VDDLOV_MSK          0x10u  /* 0 = overvoltage                                  */
#define RBA_IOEXTCY327_REGOV_RWAK1EVENT_MSK      0x20u  /* R_WAK1_EVENT                                     */
#define RBA_IOEXTCY327_REGOV_RWAK2EVENT_MSK      0x40u  /* R_WAK2_EVENT                                     */
#define RBA_IOEXTCY327_REGOV_RWAK3EVENT_MSK      0x80u  /* R_WAK3_EVENT                                     */

/**************************************************************************************************
*      Register MR_REG:  (read  with RBA_IOEXTCY327_RD_MR)                                       *
*                        (write with RBA_IOEXTCY327_WR_MR) (only bit 0,1,4,5)                    *
*      main relay diagnosis                                                                      *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 1x00 0x00 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |MR_SCB |MR_OL/ |   0   |DIS_ST |R_SETMR| MR_ST | MR_PU | MR_PD |                         *
*      |       |   SCG |       |       |       |       |       |       |                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_MR_MRPU_MSK               0x01u  /* Pull up   enable                                 */
#define RBA_IOEXTCY327_MR_MRPD_MSK               0x02u  /* Pull down enable                                 */
#define RBA_IOEXTCY327_MR_MRST_MSK               0x04u  /* 0 = MR is off;  1 = MR is on                     */
#define RBA_IOEXTCY327_MR_RSETMR_MSK             0x08u  /* 1 = main relay was activated by Wakeup           */
#define RBA_IOEXTCY327_MR_DISST_MSK              0x10u  /* todo */
#define RBA_IOEXTCY327_MR_OLSCG_MSK              0x40u  /* Bit=6 : 0 = error openload/short to ground       */
#define RBA_IOEXTCY327_MR_SCB_MSK                0x80u  /* Bit=7 : 0 = error short to battery               */
#define RBA_IOEXTCY327_MR_OLSCG_ERROR            0u  /* if bit = 0 then error detected        */
#define RBA_IOEXTCY327_MR_SCB_ERROR              0u  /* if bit = 0 then error detected        */
/* -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -  */

/**************************************************************************************************/
/**************************************************************************************************
*      Register STAT:    (read  with RBA_IOEXTCY327_RD_STATUS)                                   *
*                        (write with RBA_IOEXTCY327_WR_STATUS) (only bit 3,4,6,7)                *
*      stauts register                                                                           *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 1101 0xx0 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      | PSOFF |NL=MRLY|INIT_ST|FIN_WAK|FINWAKE|TSTMD3 |  WDA  | ST=T15|                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_STAT_ST_MSK               0x01u  /* filtered signal from pin [ON] -->T15             */
#define RBA_IOEXTCY327_STAT_WDA_MSK              0x02u  /* state of pin [WDA]                               */
#define RBA_IOEXTCY327_STAT_TSTMODEEN_MSK        0x04u  /* testmode enable signal                           */
#define RBA_IOEXTCY327_STAT_FINWAKE_MSK          0x08u  /* 1 = finish wakeup immediately                    */
#define RBA_IOEXTCY327_STAT_FINWAK_MSK           0x10u  /* 1 = finish wakeup                                */
#define RBA_IOEXTCY327_STAT_INITST_MSK           0x20u  /* Bit=0: Lock disable;  Bit=1: Lock enable         */
#define RBA_IOEXTCY327_STAT_NL_MSK               0x40u  /* switch on/off main relay stage                   */
#define RBA_IOEXTCY327_STAT_NL_SET               RBA_IOEXTCY327_STAT_NL_MSK
#define RBA_IOEXTCY327_STAT_PSOFF_MSK            0x80u  /* Switch on/off Voltage regulators                 */

/* -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -  */

/**************************************************************************************************/



/**************************************************************************************************
*      Register WAK:     (read only with RBA_IOEXTCY327_RD_WAK)                                  *
*      wake up register                                                                          *
*      +-------+-------+-------+-------+-------+--------+---------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2    |   1     |   0   |  resetvalue = 0000 0000 *
*      +-------+-------+-------+-------+-------+--------+---------+-------+                         *
*      |RWAKCAN|RWAKSTC|WAKPIN3|WAKPIN3|WAKPIN1|RWAKPIN3|RWAKPIN2|RWAKPIN1|                         *
*      +-------+-------+-------+-------+-------+--------+---------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_WAK_RWAKPIN1_MSK          0x01u  /* wakeup register R_WAK_PIN1                       */
#define RBA_IOEXTCY327_WAK_RWAKPIN2_MSK          0x02u  /* wakeup register R_WAK_PIN2                       */
#define RBA_IOEXTCY327_WAK_RWAKPIN3_MSK          0x04u  /* wakeup register R_WAK_PIN3                       */
#define RBA_IOEXTCY327_WAK_WAKPIN1_MSK           0x08u  /* filter signal at WAK_PIN1                        */
#define RBA_IOEXTCY327_WAK_WAKPIN2_MSK           0x10u  /* filter signal at WAK_PIN2                        */
#define RBA_IOEXTCY327_WAK_WAKPIN3_MSK           0x20u  /* filter signal at WAK_PIN3                        */
#define RBA_IOEXTCY327_WAK_RWAKSTC_MSK           0x40u  /* wakeup register R_WAK_STC (stopcounter)          */
#define RBA_IOEXTCY327_WAK_RWAKCAN_MSK           0x80u  /* wakeup register R_WAK_CAN                        */
#define RBA_IOEXTCY327_WAK_SRC_MASK             (RBA_IOEXTCY327_WAK_RWAKPIN1_MSK | \
                                        RBA_IOEXTCY327_WAK_RWAKPIN2_MSK | \
                                        RBA_IOEXTCY327_WAK_RWAKPIN3_MSK | \
                                        RBA_IOEXTCY327_WAK_RWAKSTC_MSK  | \
                                        RBA_IOEXTCY327_WAK_RWAKCAN_MSK  )

/* -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -  */


/**************************************************************************************************
*      Register WAK_INI:     (read  with RBA_IOEXTCY327_RD_WAKPIN_INI)                           *
*                            (write with RBA_IOEXTCY327_WR_WAKPIN_INI)                           *
*      wake up register                                                                          *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 1000 0111 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |RWAKCAN|RWAKSTC|WAKPIN1|WAKPIN1|WAKPIN1|RWAKPI1|RWAKPI1|RWAKPI1|                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_WAKINI_WAKPIN1CONF_MSK       0x01u  /* 0 = level sensitive; 1 = edge senstivie (dflt)*/
#define RBA_IOEXTCY327_WAKINI_WAKPIN2CONF_MSK       0x02u  /* 0 = level sensitive; 1 = edge senstivie (dflt)*/
#define RBA_IOEXTCY327_WAKINI_WAKPIN3CONF_MSK       0x04u  /* 0 = level sensitive; 1 = edge senstivie (dflt)*/
#define RBA_IOEXTCY327_WAKINI_STCWAKDIS_MSK         0x08u  /* 1 = STC_WAK has no effect                     */
#define RBA_IOEXTCY327_WAKINI_STCOFFDIS_MSK         0x10u  /* 1 = STC_OFF has no effect                     */
#define RBA_IOEXTCY327_WAKINI_ONPINCONF6_MSK        0x40u  /* WAK_PIN debounce time:                        */
#define RBA_IOEXTCY327_WAKINI_ONPINCONF7_MSK        0x80u  /* 00 = 4ms; 01 = 8ms; 10 = 16ms; 11 = 32ms      */
#define RBA_IOEXTCY327_WAKINI_STCOFFWAKDIS_MSK      (RBA_IOEXTCY327_WAKINI_STCOFFDIS_MSK | \
                                                      RBA_IOEXTCY327_WAKINI_STCWAKDIS_MSK)

/*************************************************************************************************
*      Register WAK_CAN:     (read  with RBA_IOEXTCY327_RD_WAK_CAN)                              *
*                            (write with RBA_IOEXTCY327_WR_WAK_CAN) (only 0,1,4,6,7)             *
*      wake up register                                                                          *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 0010 0000 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |C_CAN_ |S_CAN_ |R_CAN_ |CAN_   |R_CAN_ |R_CAN_ |C_CAN_ |S_CAN_ |                         *
*      |WAK_EN |WAK_EN |WAK_EN |STBY   |WAK_   |WAK    |WAK_   |WAK_   |                         *
*      |       |       |       |       |COND   |       |COND   |COND   |                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_WAKCAN_SCANWAKCOND_MSK       0x01u  /* 1 = set   R_CAN_WAK_COND                      */
#define RBA_IOEXTCY327_WAKCAN_CCANWAKCOND_MSK       0x02u  /* 1 = clear R_CAN_WAK_COND                      */
#define RBA_IOEXTCY327_WAKCAN_RCANWAK_MSK           0x04u  /*           R_CAN_WAK                           */
#define RBA_IOEXTCY327_WAKCAN_RCANWAKCOND_MSK       0x08u  /*           R_CAN_WAK_COND                      */
#define RBA_IOEXTCY327_WAKCAN_CANSTBY_MSK           0x10u  /* CAN mode                                      */
#define RBA_IOEXTCY327_WAKCAN_RCANWAKEN_MSK         0x20u  /*           R_CAN_WAK_EN                        */
#define RBA_IOEXTCY327_WAKCAN_SCANWAKEN_MSK         0x40u  /* 1 = set   R_CAN_WAK_EN                        */
#define RBA_IOEXTCY327_WAKCAN_CCANWAKEN_MSK         0x80u  /* 1 = clear R_CAN_WAK_EN                        */


/*************************************************************************************************
*      Register STC_CON:     (read  with RBA_IOEXTCY327_RD_STC_CON)                              *
*                            (write with RBA_IOEXTCY327_WR_STC_CON)                              *
*      stopcounter control register                                                              *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 0000 0010 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |S_R_STC|C_R_STC|R_STC_ |R_STC_ |S_R_STC|C_R_STC|R_PF_  |C_R_PF_|                         *
*      |_MODE  |_MODE  |MODE   |_EN    |_EN    |_EN    |U_SUP  |U_SUP  |                         *
*      |       |       |       |       |       |       |       |       |                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_STCCON_CRPFUSUP_MSK         0x01u  /* 1 = clear R_PR_U_SUB                           */
#define RBA_IOEXTCY327_STCCON_RPFUSUP_MSK          0x02u  /*           R_PR_U_SUB                           */
#define RBA_IOEXTCY327_STCCON_CRSTCEN_MSK          0x04u  /* 1 = clear R_STC_EN                             */
#define RBA_IOEXTCY327_STCCON_SRSTCEN_MSK          0x08u  /* 1 = set   R_STC_EN                             */
#define RBA_IOEXTCY327_STCCON_RSTCEN_MSK           0x10u  /*           R_STC_EN                             */
#define RBA_IOEXTCY327_STCCON_RSTCMODE_MSK         0x20u  /*           R_STC_MODE                           */
#define RBA_IOEXTCY327_STCCON_CRSTCMODE_MSK        0x40u  /* 1 = clear R_STC_MODE                           */
#define RBA_IOEXTCY327_STCCON_SRSTCMODE_MSK        0x80u  /* 1 = set   R_STC_MODE                           */
#define RBA_IOEXTCY327_STCCON_SRSTCEN              0x08u  /* 1 = set   R_STC_EN                           */
#define RBA_IOEXTCY327_STCCON_CRSTCEN              0x04u  /* 1 = clear R_STC_EN                           */
#define RBA_IOEXTCY327_STCCON_CRSTCMODE            0x40u  /* 1 = clear R_STC_MODE                           */
#define RBA_IOEXTCY327_STCCON_SRSTCMODE            0x80u  /* 1 = set   R_STC_MODE                           */

/**************************************************************************************************/

/**************************************************************************************************/
/*      Register INIT:    (read  with RBA_IOEXTCY327_RD_INIT)                                              */
/*                        (write with RBA_IOEXTCY327_WR_INIT)                                              */
/*      init register                                                                             */
/*      +-------+-------+-------+-------+-------+-------+-------+-------+                         */
/*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 0101 0000 */
/*      +-------+-------+-------+-------+-------+-------+-------+-------+                         */
/*      |   0   |RSTC_UV|INIT_WDR|NL_RST|CAN_TDI|  G3   |  G2   |  G1   |                         */
/*      +-------+-------+-------+-------+-------+-------+-------+-------+                         */
/*                                                                                                */
/**************************************************************************************************/
#define RBA_IOEXTCY327_INIT_GX_ENA                0x00  /* 0 = supply GX enabled                           */
#define RBA_IOEXTCY327_INIT_G1_MSK                0x01u  /* 0 = supply G1 enabled                           */
#define RBA_IOEXTCY327_INIT_G2_MSK                0x02u  /* 0 = supply G1 enabled                           */
#define RBA_IOEXTCY327_INIT_G3_MSK                0x04u  /* 0 = supply G1 enabled                           */
#define RBA_IOEXTCY327_INIT_CANTDI_MSK            0x08u  /* 1 = WDA disables CAN driver                     */
#define RBA_IOEXTCY327_INIT_NLRST_MSK             0x10u  /* KL15 reset                                      */
#define RBA_IOEXTCY327_INIT_WDR_MSK               0x20u  /* monitoring module reset                         */
#define RBA_IOEXTCY327_INIT_RSTCUV_MSK            0x40u  /* Detection of undervoltage reset possible        */


/**************************************************************************************************
*      Register RESP_TIME:  (read  with RBA_IOEXTCY327_RD_RESP_TIME)                             *
*                           (write with RBA_IOEXTCY327_WR_RESP_TIME)                             *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 0011 1111 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   0   |   0   | <--------------Response time ---------------->|                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_RETI_TIME_MASK            0x3Fu  /* 6-bit response time                              */
#define RBA_IOEXTCY327_RETI_TIME_BP              0u    /*                                                  */
/**************************************************************************************************/

/**************************************************************************************************
*      Register REQULO:  (read only with RBA_IOEXTCY327_RD_REQULO)                               *
*                                                                                                *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 1110 0000 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |  WDA  |<--------ERRCNT------->|<-----------REQUEST----------->|                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_REQULO_REQUEST_MASK       0x0Fu  /* 4-bit question                                   */
#define RBA_IOEXTCY327_REQULO_REQUEST_BP         0u     /*                                                  */
#define RBA_IOEXTCY327_REQULO_ERRCNT_MASK        0x70u  /* state of ERROR COUNTER                           */
#define RBA_IOEXTCY327_REQULO_ERRCNT_BP          4u     /*                                                  */
#define RBA_IOEXTCY327_REQULO_WDA_INT_MASK       0x80u  /* Bit = 1: ERROR COUNTER > 4                       */
#define RBA_IOEXTCY327_REQULO_WDA_INT_BP         7u     /*                                                  */
/**************************************************************************************************/

/**************************************************************************************************
*      Register REQUHI:  (read only with RBA_IOEXTCY327_RD_REQUHI)                               *
*                                                                                                *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 1100 0000 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |    RESP_CNT   |RESP_  |RESP_Z0|  CHRT | W_RESP|NO_RESP|RESP_TO|                         *
*      |               |    ERR|       |       |       |       |_EARLY |                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_REQUHI_MASK               0xFFu  /* all bits of register                             */
#define RBA_IOEXTCY327_REQUHI_BP                 0

#define RBA_IOEXTCY327_REQUHI_EARLY_MASK         0x01  /* response befor time window is opened             */
#define RBA_IOEXTCY327_REQUHI_EARLY_BP           0

#define RBA_IOEXTCY327_REQUHI_NO_RESP_MASK       0x02  /* no response (restart is done automatically)      */
#define RBA_IOEXTCY327_REQUHI_NO_RESP_BP         1

#define RBA_IOEXTCY327_REQUHI_WRONG_RESP_MASK    0x04  /* rong response                                    */
#define RBA_IOEXTCY327_REQUHI_WRONG_RESP_BP      2

#define RBA_IOEXTCY327_REQUHI_CHANGE_MASK        0x08  /* response time changed                            */
#define RBA_IOEXTCY327_REQUHI_CHANGE_BP          3

#define RBA_IOEXTCY327_REQUHI_RESP_Z0_MASK       0x10  /* response time is set to 0ms                      */
#define RBA_IOEXTCY327_REQUHI_RESP_Z0_BP         4

#define RBA_IOEXTCY327_REQUHI_RESP_ERR_MASK      0x20  /* 1 byte of response is incorrect                  */
#define RBA_IOEXTCY327_REQUHI_RESP_ERR_BP        5

#define RBA_IOEXTCY327_REQUHI_RESP_CNT_MASK      0xC0  /* counter for receiving the 4 response bytes       */
#define RBA_IOEXTCY327_REQUHI_RESP_CNT_BP        6
/**************************************************************************************************/

/**************************************************************************************************
*      Register AB1_Lock:  (read  with RBA_IOEXTCY327_RD_AB1_LOCK)                               *
*                          (write with RBA_IOEXTCY327_WR_AB1_LOCK)                               *
*                                                                                                *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 1000 0000 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |WDGRLIM| TST1  | TST0  |AB1LOCK|           lock time           |                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_AB1LOCK_LOCKTIME_MSK       0x0Fu  /* locktime x 3 min typ.                           */
#define RBA_IOEXTCY327_AB1LOCK_AB1LOCK_MSK        0x10u  /* 0 = AB1 is fully functional                     */
#define RBA_IOEXTCY327_AB1LOCK_TST0_MSK           0x20u  /* tbd                                             */
#define RBA_IOEXTCY327_AB1LOCK_TST1_MSK           0x40u  /* tbd                                             */
#define RBA_IOEXTCY327_AB1LOCK_WDGRESETLIMIT_MSK  0x80u /* 1 = up to 7 WDG resets are possible             */
/**************************************************************************************************/

/**************************************************************************************************
*      Register CAN_DIAG:  (read only with RBA_IOEXTCY327_RD_CAN_DIAG)                           *
*                                                                                                *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 0111 1111 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   0   |CANTOUT|CLSCVDD|CHSCVDD|CL_SCG |CH_SCG |CL_SCB |CH_SCB |                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_CANDIAG_CHSCB_MSK         0x01u  /* 0 = CanHigh short to battery                     */
#define RBA_IOEXTCY327_CANDIAG_CLSCB_MSK         0x02u  /* 0 = CanLow  short to battery                     */
#define RBA_IOEXTCY327_CANDIAG_CHSCG_MSK         0x04u  /* 0 = CanHigh short to ground                      */
#define RBA_IOEXTCY327_CANDIAG_CLSCG_MSK         0x08u  /* 0 = CanLow  short to ground                      */
#define RBA_IOEXTCY327_CANDIAG_CHSVDD_MSK        0x10u  /* 0 = CanHigh short to VDD                         */
#define RBA_IOEXTCY327_CANDIAG_CLSVDD_MSK        0x20u  /* 0 = CanLow  short to VDD                         */
#define RBA_IOEXTCY327_CANDIAG_CANTOUT_MSK       0x40u  /* 0 = CAN dominant timeout occurred                */
/**************************************************************************************************
*      Register VREG:  (read  with RBA_IOEXTCY327_RD_VREG)                                       *
*                      (write with RBA_IOEXTCY327_WR_VREG)                                       *
*                                                                                                *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 0001 0xx1 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |BO_VOLT|BO_CONF|VPRCONF|BO_TLIM| BO_EN | BO_ON | VDDE  |ON_VDDE|                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_VREG_ONVDDE_MSK           0x01u  /* 1 = VDDE regulator enabled                       */
#define RBA_IOEXTCY327_VREG_VDDE_MSK             0x02u  /* 0 = 3,3V; 1 = 5V                                 */
#define RBA_IOEXTCY327_VREG_BOON_MSK             0x04u  /* 1 = Booster is active                            */
#define RBA_IOEXTCY327_VREG_BOEN_MSK             0x08u  /* 1 = Booster is enabled                           */
#define RBA_IOEXTCY327_VREG_BOOSTTLIM_MSK        0x10u  /* 1 = Booster is limited to 2s max                 */
#define RBA_IOEXTCY327_VREG_VPRCONF_MSK          0x20u  /* 0 = 6,0V; 1 = 6,5V                               */
#define RBA_IOEXTCY327_VREG_BOOSTCONF_MSK        0x40u  /* 0 = 1 inductance concept; 1 = 2 inductances conc */
#define RBA_IOEXTCY327_VREG_BOOSTVOLTAGE_MSK     0x80u  /* 0 = 6,5V; 1 = 7,0V                               */

/*    ++++ writing only during initialisation! ++++ writing only during initialisation! ++++      */

/**************************************************************************************************
*      Register CONF:  (read  with RBA_IOEXTCY327_RD_CONF)                                       *
*                      (write with RBA_IOEXTCY327_WR_CONF)                                       *
*                                                                                                *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 0001 0xx1 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   0   |RSTC_ON|RSTCSWEN|  0   |LIN_REF|SO_PD2 |SO_PD1 | BO_PH |                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_CONF_BOPH_MSK             0x01u  /* 1 = Boost_LS and Buck1_LS switch in phase        */
#define RBA_IOEXTCY327_CONF_SOPD1_MSK            0x02u  /* SPI SO port driver strengh                       */
#define RBA_IOEXTCY327_CONF_SOPD2_MSK            0x04u  /* 00=strong ... 11=weak                            */
#define RBA_IOEXTCY327_CONF_LINREF_MSK           0x08u  /* Lin reference voltage: 0=U_SUP; 1=VDD5           */
#define RBA_IOEXTCY327_CONF_RSTCSWEN_MSK         0x20u  /* 1 = SW RSTC reset is possible                    */
#define RBA_IOEXTCY327_CONF_RSTCON_MSK           0x40u  /* 1 = T15-ON reset is possible                     */

/*    ++++ writing only during initialisation! ++++ writing only during initialisation! ++++      */
/**************************************************************************************************/

/*************************************************************************************************
*      Register SYSSTAT:  (read only with RBA_IOEXTCY327_RD_SYSSTAT)                             *
*                                                                                                *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |  resetvalue = 1x01 1000 *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*      |WDB_INT\| WDB\ |   0   |RST5UV\| RST5\ |RSTON\ |PFUBSTBY| PF_UB|                         *
*      +-------+-------+-------+-------+-------+-------+-------+-------+                         *
*                                                                                                *
**************************************************************************************************/
#define RBA_IOEXTCY327_SYSSTAT_PFUB_MSK          0x01u  /* Bit=1: UB supply was lost                        */
#define RBA_IOEXTCY327_SYSSTAT_PFUBSTBY_MSK      0x02u  /* Bit=1: UB_STBY supply was lost                   */
#define RBA_IOEXTCY327_SYSSTAT_RSTON_MSK         0x04u  /* Bit=1: RSTON\ has occurred (latched)             */
#define RBA_IOEXTCY327_SYSSTAT_RST5UV_MSK        0x08u  /* Bit=1: RST5_UV has occurred (latchted)           */
#define RBA_IOEXTCY327_SYSSTAT_RST5_MSK          0x10u  /* Bit=1: RST5\ pin has occurred (latchted)         */
#define RBA_IOEXTCY327_SYSSTAT_RST5_SW_MSK       0x20u  /* Bit=1: RST5_sw\ pin has occurred (latchted)      */
#define RBA_IOEXTCY327_SYSSTAT_WDB_MSK           0x40u  /* state of pin WDB\                                */
#define RBA_IOEXTCY327_SYSSTAT_WDBINT_MSK        0x80u  /* 1 if ErrCnt>7; 0 if ErrCnt<3                     */

/**************************************************************************************************/
/* definitions testimpulse/diagn main relay                                                       */
/**************************************************************************************************/
// ==================================================================================================
// provide Bitpos for Error Info interfaces of devices - given by Rba_IoDiagPs
//
//      updated since last call
//      |
//      | Testimpulse finished
//      | | T0 testimpulse running
//      | | | T0 testimpulse requested
//      | | | | T1 testimpulse running
//      | | | | | T1 testimpulse requested
//      | | | | | | T2 testimpulse running
//      | | | | | | | T2 testimpulse requested
//      | | | | | | | |
//      | | | | | | | |
//      | | | | | | | |
//      | | | | | | | |               COM error (communication error)
//      | | | | | | | |               |
//      | | | | | | | |               |         OL tested flag
//      | | | | | | | |               |         | OT tested flag
//      | | | | | | | |               |         | | SCG tested flag
//      | | | | | | | |               |         | | | SCB tested flag
//      | | | | | | | |               |         | | | |
//      | | | | | | | |               |         | | | |
//      | | | | | | | |               |         | | | |         OL error (open load)
//      | | | | | | | |               |         | | | |         |
//      | | | | | | | |               |         | | | |         | | SCG error (short to ground)
//      | | | | | | | |               |         | | | |         | | | SCB error (short to battery)
//      | | | | | | | |               |         | | | |         | | | |
//      V V V V V V V V               V         V V V V         V V V V
//     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//     | | | | | | | | |0|0|0|0|0|0|0| |0|0|0|0| | | | |0|0|0|0| |0| | |
//     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//     |       |       |       |       |       |       |       |       |
//     3130292827262524..          ..1615...        ..8 7 6 5 4 3 2 1 0
//                 :                   :               :
//                 :                   :               +-+-+-+-+-+-+-+-+
//                 :                   :               |0|0|0|0| | | | | PwrStgDiag_pst->flgErr_u8
//                 :                   :               +-+-+-+-+-+-+-+-+
//                 :                   +-+-+-+-+-+-+-+-+
//                 :                   |0|0|0|0| | | | |                 PwrStgDiag_pst->flgTester_u8
//                 :                   +-+-+-+-+-+-+-+-+
//                 :   +-+-+-+-+-+-+-+-+
//                 :   |0|0|0|0|0|0|0| |                                 rba_IoExtCy327_Prv_DevVar_st.flgComErr_u8
//                 :   +-+-+-+-+-+-+-+-+
// ....+-+-+-+-+-+-+-+-+
// : : | | | | | | | | |                                                  PwrStgDiag_pst->stTestPulse_u8
// ....+-+-+-+-+-+-+-+-+
//
// =================================================================================================

 /*
 * =================================================================================================
 *
 * \param           void
 * \return          uint32          bit coded error information
 * \retval                          bit0 : SCB error (short to battery)
 * \retval                          bit1 : SCG error (short to ground)
 * \retval                          bit3 : OL error (open load)
 * \retval                          bit8 : SCB tested flag
 * \retval                          bit9 : SCG tested flag
 * \retval                          bit10: OT tested flag
 * \retval                          bit11: OL tested flag
 * \retval                          bit16: COM error (communication error)
 * \retval                          bit24: T2 testimpulse requested
 * \retval                          bit25: T2 testimpulse running
 * \retval                          bit26: T1 testimpulse requested
 * \retval                          bit27: T1 testimpulse running
 * \retval                          bit28: T0 testimpulse requested
 * \retval                          bit29: T0 testimpulse running
 * \retval                          bit30: Testimpulse finished
 * \retval                          bit31: updated since last call
 * =================================================================================================*/
#define RBA_IOEXTCY327_DIAGMR_SCB         0x00000001uL
#define RBA_IOEXTCY327_DIAGMR_SCG         0x00000002uL
#define RBA_IOEXTCY327_DIAGMR_OL          0x00000008uL
#define RBA_IOEXTCY327_DIAGMR_SCB_VALID   0x00000100uL
#define RBA_IOEXTCY327_DIAGMR_SCG_VALID   0x00000200uL
#define RBA_IOEXTCY327_DIAGMR_OT_VALID    0x00000400uL
#define RBA_IOEXTCY327_DIAGMR_OL_VALID    0x00000800uL
#define RBA_IOEXTCY327_DIAGMR_COM         0x00010000uL
#define RBA_IOEXTCY327_DIAGMR_NO_COM      0x00000000uL
#define RBA_IOEXTCY327_DIAGMR_T2_TSTREQ   0x01000000uL
#define RBA_IOEXTCY327_DIAGMR_T2_TSTRUN   0x02000000uL
#define RBA_IOEXTCY327_DIAGMR_T1_TSTREQ   0x04000000uL
#define RBA_IOEXTCY327_DIAGMR_T1_TSTRUN   0x08000000uL
#define RBA_IOEXTCY327_DIAGMR_T0_TSTREQ   0x10000000uL
#define RBA_IOEXTCY327_DIAGMR_T0_TSTRUN   0x20000000uL
#define RBA_IOEXTCY327_DIAGMR_TSTFIN      0x40000000uL
#define RBA_IOEXTCY327_DIAGMR_NEW         0x80000000uL
#define RBA_IOEXTCY327_DIAGMR_TSTPLSS     0x7F000000uL


#define RBA_IOEXTCY327_DIAGMR_LOCK     (RBA_IOEXTCY327_DIAGMR_T0_TSTRUN |                          \
                               RBA_IOEXTCY327_DIAGMR_T1_TSTRUN | RBA_IOEXTCY327_DIAGMR_T2_TSTRUN | \
                               RBA_IOEXTCY327_DIAGMR_T1_TSTREQ | RBA_IOEXTCY327_DIAGMR_T2_TSTREQ)

#define RBA_IOEXTCY327_DIAGMR_ACTV     (RBA_IOEXTCY327_DIAGMR_T0_TSTREQ | RBA_IOEXTCY327_DIAGMR_T0_TSTRUN | \
                               RBA_IOEXTCY327_DIAGMR_T1_TSTRUN | RBA_IOEXTCY327_DIAGMR_T2_TSTRUN | \
                               RBA_IOEXTCY327_DIAGMR_T1_TSTREQ | RBA_IOEXTCY327_DIAGMR_T2_TSTREQ)

/*defination for SS and EVT*/

#define RBA_IOEXTCY327_DIAGSS_NULL        0x00000000uL
#define RBA_IOEXTCY327_DIAGSS_SS1_OV      0x00000001uL
#define RBA_IOEXTCY327_DIAGSS_SS1_SCG     0x00000002uL
#define RBA_IOEXTCY327_DIAGSS_SS1_OT      0x00000004uL
#define RBA_IOEXTCY327_DIAGSS_SS1_UV      0x00000008uL
#define RBA_IOEXTCY327_DIAGSS_SS2_UV      0x00000010uL
#define RBA_IOEXTCY327_DIAGSS_SS2_OV      0x00000020uL
#define RBA_IOEXTCY327_DIAGSS_SS2_SCG     0x00000040uL
#define RBA_IOEXTCY327_DIAGSS_SS3_UV      0x00000080uL
#define RBA_IOEXTCY327_TESTEDFLAG_OV      0x00000100uL
#define RBA_IOEXTCY327_TESTEDFLAG_SCG     0x00000200uL
#define RBA_IOEXTCY327_TESTEDFLAG_OT      0x00000400uL
#define RBA_IOEXTCY327_TESTEDFLAG_UV      0x00000800uL
#define RBA_IOEXTCY327_DIAGSS_SS3_OV      0x00001000uL
#define RBA_IOEXTCY327_DIAGSS_SS3_SCG     0x00002000uL
#define RBA_IOEXTCY327_DIAGSS_SS2_OT      0x00004000uL
#define RBA_IOEXTCY327_DIAGSS_SS3_OT      0x00008000uL
#define RBA_IOEXTCY327_DIAGSS_SS1_COM     0x00010000uL
#define RBA_IOEXTCY327_DIAGSS_SS4_UV      0x00020000uL
#define RBA_IOEXTCY327_DIAGSS_SS4_OV      0x00040000uL
#define RBA_IOEXTCY327_DIAGSS_SS4_SCG     0x00080000uL
#define RBA_IOEXTCY327_DIAGSS_NEW         0x80000000uL
#define RBA_IOEXTCY327_DIAGSS_G1_NEW      RBA_IOEXTCY327_DIAGSS_NEW
#define RBA_IOEXTCY327_DIAGSS_G2_NEW      0x00800000uL
#define RBA_IOEXTCY327_DIAGSS_G3_NEW      0x00400000uL
#define RBA_IOEXTCY327_DIAGSS_G4_NEW      0x00200000uL
#define RBA_IOEXTCY327_DIAGSS_SS4_OT      0x00100000uL
#define RBA_IOEXTCY327_DIAGSS_SS_UV       RBA_IOEXTCY327_DIAGSS_SS1_UV
#define RBA_IOEXTCY327_DIAGSS_SS_OV       RBA_IOEXTCY327_DIAGSS_SS1_OV
#define RBA_IOEXTCY327_DIAGSS_SS_SCG      RBA_IOEXTCY327_DIAGSS_SS1_SCG

#define RBA_IOEXTCY327_DIAGSS_G1_TESTED   0x01000000uL
#define RBA_IOEXTCY327_DIAGSS_G2_TESTED   0x02000000uL
#define RBA_IOEXTCY327_DIAGSS_G3_TESTED   0x04000000uL
#define RBA_IOEXTCY327_DIAGSS_G4_TESTED   0x08000000uL

#define RBA_IOEXTCY327_DIAGSS_Gx_TESTED   RBA_IOEXTCY327_DIAGSS_G1_TESTED | \
                                          RBA_IOEXTCY327_DIAGSS_G2_TESTED | \
                                          RBA_IOEXTCY327_DIAGSS_G3_TESTED | \
                                          RBA_IOEXTCY327_DIAGSS_G4_TESTED

#define RBA_IOEXTCY327_DIAGSS_SS4_OV_CLR     0x00uL
#define RBA_IOEXTCY327_DIAGSS_SS4_OV_MSK     RBA_IOEXTCY327_DIAGSS_SS4_OV
#define RBA_IOEXTCY327_DIAGSS_SS4_SCG_MSK    RBA_IOEXTCY327_DIAGSS_SS4_SCG


#define RBA_IOEXTCY327_DIAGSS_SS2_COM     0x10000000uL
#define RBA_IOEXTCY327_DIAGSS_SS3_COM     0x20000000uL
#define RBA_IOEXTCY327_DIAGSS_SS4_COM     0x40000000uL

/*Bit positions to set the comm error/OT  to IodiagPwr */
#define RBA_IOEXTCY327_DIAPWR_COM         0x00010000uL
#define RBA_IOEXTCY327_DIAPWR_OT          0x00000004uL

#define RBA_IOEXTCY327_DIAGSS_COM         RBA_IOEXTCY327_DIAGSS_SS1_COM  |\
                                          RBA_IOEXTCY327_DIAGSS_SS2_COM  |\
                                          RBA_IOEXTCY327_DIAGSS_SS3_COM  |\
                                          RBA_IOEXTCY327_DIAGSS_SS4_COM


#define RBA_IOEXTCY327_DIAGSS_OT          RBA_IOEXTCY327_DIAGSS_SS1_OT |\
                                          RBA_IOEXTCY327_DIAGSS_SS2_OT |\
                                          RBA_IOEXTCY327_DIAGSS_SS3_OT |\
                                          RBA_IOEXTCY327_DIAGSS_SS4_OT


#define RBA_IOEXTCY327_TESTEDFLAG_GX      RBA_IOEXTCY327_TESTEDFLAG_UV  | \
                                          RBA_IOEXTCY327_TESTEDFLAG_OV  | \
                                          RBA_IOEXTCY327_TESTEDFLAG_OT  | \
                                          RBA_IOEXTCY327_TESTEDFLAG_SCG

#define RBA_IOEXTCY327_DIAGSS_CHIP_ERR_SS1     RBA_IOEXTCY327_DIAGSS_G1_NEW     | \
                                               RBA_IOEXTCY327_DIAGSS_SS1_COM    | \
                                               RBA_IOEXTCY327_DIAGSS_SS1_OT

#define RBA_IOEXTCY327_DIAGSS_CHIP_ERR_SS2     RBA_IOEXTCY327_DIAGSS_G2_NEW     | \
                                               RBA_IOEXTCY327_DIAGSS_SS2_COM    | \
                                               RBA_IOEXTCY327_DIAGSS_SS2_OT

#define RBA_IOEXTCY327_DIAGSS_CHIP_ERR_SS3     RBA_IOEXTCY327_DIAGSS_G3_NEW     | \
                                               RBA_IOEXTCY327_DIAGSS_SS3_COM    | \
                                               RBA_IOEXTCY327_DIAGSS_SS3_OT

#define RBA_IOEXTCY327_DIAGSS_CHIP_ERR_SS4     RBA_IOEXTCY327_DIAGSS_G4_NEW     | \
                                               RBA_IOEXTCY327_DIAGSS_SS4_COM    | \
                                               RBA_IOEXTCY327_DIAGSS_SS4_OT





#define RBA_IOEXTCY327_DIAGSS_ERR                      0x0u
#define RBA_IOEXTCY327_TSTPLS_RECOVER_TIME             0x02
#define RBA_IOEXTCY327_TSTPLS_RECOVER_TIMERST          0x00

#define RBA_IOEXTCY327_EVT_NOTEXIST               0x00FF
#define RBA_IOEXTCY327_EVT_RESET_TSTPLSTIME       0x00
#define RBA_IOEXTCY327_EVT_INIT_TSTPLSTIME        0x01

#define RBA_IOEXTCY327_GX_DELAYDIAG_CNT           0x02

/*sensor supply & EVT signal id - Start section*/
#define RBA_IOEXTCY327_G1                1u
#define RBA_IOEXTCY327_G2                2u
#define RBA_IOEXTCY327_G3                3u
#define RBA_IOEXTCY327_G4                4u
/*sensor supply  & EVT signal id - End section*/

#define RBA_IOEXTCY327_SPI_CHKBYTE_ERR               0x01               /* SPI checkbyte error */
#define RBA_IOEXTCY327_SPI_ACTIVE_TX_ERR             0x02               /* Spi_ActvTx eror */
#define RBA_IOEXTCY327_SPI_DIAGSEQ_ERR_MASK        (RBA_IOEXTCY327_SPI_CHKBYTE_ERR | RBA_IOEXTCY327_SPI_ACTIVE_TX_ERR)
#define RBA_IOEXTCY327_SPI_DIAGSEQ_DLY_CNTR          2

/* define is used by syc for detection of reinit feature */
#define         RBA_IOEXTCY327_REINIT_DEF       1

/*Register bit status*/
#define RBA_IOEXTCY327_STC_NOT_UNDERFLOW_STATE                      0x00
#define RBA_IOEXTCY327_RSTC_MODE_BIT_LOW                            0x00
#define RBA_IOEXTCY327_BIT_NO_EFFECT                                0x00
#define RBA_IOEXTCY327_CAN_DOM_TIME_OUT                             0x00
#define RBA_IOEXTCY327_SCVDD5_C_L                                   0x00
#define RBA_IOEXTCY327_SCVDD5_C_H                                   0x00
#define RBA_IOEXTCY327_SCG_C_L                                      0x00
#define RBA_IOEXTCY327_SCG_C_H                                      0x00
#define RBA_IOEXTCY327_SCB_C_L                                      0x00
#define RBA_IOEXTCY327_SCB_C_H                                      0x00
#define RBA_IOEXTCY327_CAN_WAKUP_COND_LO                            0x00
#define RBA_IOEXTCY327_CANSTBY_LO                                   0x00
#define RBA_IOEXTCY327_WAKPIN3_LO                                   0x00
#define RBA_IOEXTCY327_WAKPIN2_LO                                   0x00
#define RBA_IOEXTCY327_WAKPIN1_LO                                   0x00
#define RBA_IOEXTCY327_VPR_NORMAL_MODE                              0x00
#define RBA_IOEXTCY327_ST_LOW                                       0x00
#define RBA_IOEXTCY327_PSOFF_LOW                                    0x00
#define RBA_IOEXTCY327_RWAKSTC_LOW                                  0x00
#define RBA_IOEXTCY327_RWAKPIN3_LO                                  0x00
#define RBA_IOEXTCY327_RWAKPIN2_LO                                  0x00
#define RBA_IOEXTCY327_RWAKPIN1_LO                                  0x00
#define RBA_IOEXTCY327_RCANWAK_LO                                   0x00
#define RBA_IOEXTCY327_MR_OFF                                       0x00
#define RBA_IOEXTCY327_T15RST_RST_SRC                               0x00
#define RBA_IOEXTCY327_RCANWAKEN_LO                                 0x00
#define RBA_IOEXTCY327_TIME_LIMIT_FN_DISABLED                       0x00
#define RBA_IOEXTCY327_BOOST_FN_DISABLED                            0x00
#define RBA_IOEXTCY327_BOOST_ON_FLAG_CLEARED                        0x00

/*SHIFT OPERATION FOR ENABLING AND DISABLING BIT*/
#define RBA_IOEXTCY327_SHIFT_LEFT_BY_1                              1u
#define RBA_IOEXTCY327_SHIFT_LEFT_BY_2                              2u
#define RBA_IOEXTCY327_SHIFT_LEFT_BY_3                              3u
#define RBA_IOEXTCY327_SHIFT_LEFT_BY_4                              4u
#define RBA_IOEXTCY327_SHIFT_LEFT_BY_5                              5u
#define RBA_IOEXTCY327_SHIFT_LEFT_BY_6                              6u
#define RBA_IOEXTCY327_SHIFT_LEFT_BY_7                              7u
#define RBA_IOEXTCY327_SHIFT_LEFT_BY_8                              8u
#define RBA_IOEXTCY327_SHIFT_LEFT_BY_16                             16u
#define RBA_IOEXTCY327_SHIFT_RIGHT_BY_24                            24u
#define RBA_IOEXTCY327_SHIFT_RIGHT_BY_16                            16u
#define RBA_IOEXTCY327_SHIFT_RIGHT_BY_8                             8u
#define RBA_IOEXTCY327_SHIFT_RIGHT_BY_1                             1u


#define RBA_IOEXTCY327_SET_CH_SCB_ERROR_BIT          ((uint32)1<<RBA_IOEXTCY327_SHIFT_LEFT_BY_1)
#define RBA_IOEXTCY327_SET_CL_SCB_ERROR_BIT          ((uint32)1<<RBA_IOEXTCY327_SHIFT_LEFT_BY_2)
#define RBA_IOEXTCY327_SET_CH_SCG_ERROR_BIT          ((uint32)1<<RBA_IOEXTCY327_SHIFT_LEFT_BY_3)
#define RBA_IOEXTCY327_SET_CL_SCG_ERROR_BIT          ((uint32)1<<RBA_IOEXTCY327_SHIFT_LEFT_BY_4)
#define RBA_IOEXTCY327_SET_CH_SVDD_ERROR_BIT         ((uint32)1<<RBA_IOEXTCY327_SHIFT_LEFT_BY_5)
#define RBA_IOEXTCY327_SET_CL_SVDD_ERROR_BIT         ((uint32)1<<RBA_IOEXTCY327_SHIFT_LEFT_BY_6)
#define RBA_IOEXTCY327_SET_CAN_DOM_TIMOUT_BIT        ((uint32)1<<RBA_IOEXTCY327_SHIFT_LEFT_BY_7)

#define RBA_IOEXTCY327_SETRESP_BIT_24                ((xResponse_u32 >> RBA_IOEXTCY327_SHIFT_RIGHT_BY_24 ) & 0xFFuL)
#define RBA_IOEXTCY327_SETRESP_BIT_16                ((xResponse_u32 >> RBA_IOEXTCY327_SHIFT_RIGHT_BY_16 ) & 0xFFuL)
#define RBA_IOEXTCY327_SETRESP_BIT_8                 ((xResponse_u32 >> RBA_IOEXTCY327_SHIFT_RIGHT_BY_8 ) & 0xFFuL)
#define RBA_IOEXTCY327_SETRESP_BIT_0                 ((xResponse_u32) & 0xFFuL)
#define RBA_IOEXTCY327_MASK_BYTE                      0xFFuL
#define RBA_IOEXTCY327_REGVAL_SET                     0x01
#define RBA_IOEXTCY327_REGVAL_NOT_SET                 0x00u
#define RBA_IOEXTCY327_INI_ERROR                      1
#define RBA_IOEXTCY327_INI_SUCCESSFUL                 1
#define RBA_IOEXTCY327_BIT_NOT_SET                    0u
#define RBA_IOEXTCY327_WAK_SET                        1
#define RBA_IOEXTCY327_WAK_RESET                      0
#define RBA_IOEXTCY327_HIGH                           0x01
#define RBA_IOEXTCY327_LOW                            0x00
#define RBA_IOEXTCY327_INVALID_VALUE                  0xFF
#define RBA_IOEXTCY327_TSTIMPULSE_NOT_REQ_RUNN        0uL
#define RBA_IOEXTCY327_MASK_BIT                       0x01u
#define RBA_IOEXTCY327_MASK_VALUE                     0xFF000000uL
#define RBA_IOEXTCY327_MAX_SIZE                       16
#define RBA_IOEXTCY327_VAL_ZERO                       0
#define RBA_IOEXTCY327_VAL_ZERO_8                    0x00
#define RBA_IOEXTCY327_VAL_ZERO_16                    0x0000
#define RBA_IOEXTCY327_VAL_ZERO_32                    0x00000000uL
#define RBA_IOEXTCY327_SET_STC0_IDX_VAL               (tiRemaining_u32 & 0xFFuL)
#define RBA_IOEXTCY327_SET_STC1_IDX_VAL               ((tiRemaining_u32 & 0xFF00uL)   >>  8uL)
#define RBA_IOEXTCY327_SET_STC2_IDX_VAL               ((tiRemaining_u32 & 0xFF0000uL) >> 16uL)
#define RBA_IOEXTCY327_STCCON_RSTCMODE_HIGH           0x20
#define RBA_IOEXTCY327_WAKINI_STCOFFDIS_HIGH          0x10
#define RBA_IOEXTCY327_RD_SCB_STATUS                  0x80

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

extern uint32  rba_IoExtCy327_tiRespTime_u32;       /* current response time in CPU ticks       */
extern boolean rba_IoExtCy327_stTranOn_b; /* flag to activate transmission to rba_IoExtCy327   */
extern boolean rba_IoExtCy327_stInitDone_b; /* flag used to initialise watchdog         */
extern boolean rba_IoExtCy327_stValidSpi_b; /* flag used to check valid SPI seq         */

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

/************* Array containing all valid ConfigTypes ******************/

 extern const rba_IoExtCy327_PbConfig_tst  *const rba_IoExtCy327_PbConfigTable_apst[RBA_IOEXTCY327_CFG_NUM_CONFIGSETS];


#define  RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

#endif/** End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)**/

/* RBA_IOEXTCY327_PRV_H */
#endif

