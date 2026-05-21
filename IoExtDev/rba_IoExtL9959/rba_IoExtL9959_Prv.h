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


#ifndef RBA_IOEXTL9959_PRV_H
#define RBA_IOEXTL9959_PRV_H

/*
**********************************************************************************************************************
* Defines/Marcos
**********************************************************************************************************************
*/

#if (RBA_IOEXTL9959_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
    #if (!defined(DET_AR_RELEASE_MAJOR_VERSION) ||                                   \
               (DET_AR_RELEASE_MAJOR_VERSION !=RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
        #error "AUTOSAR major version undefined or mismatched"
    #endif
    #if (!defined(DET_AR_RELEASE_MINOR_VERSION) ||                                   \
               (DET_AR_RELEASE_MINOR_VERSION !=RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR minor version undefined or mismatched"
    #endif
#endif

# include "Spi.h"
# if (!defined(SPI_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (SPI_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(SPI_AR_RELEASE_MINOR_VERSION) ||                                        \
             (SPI_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif


# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                                         /* Service IDs of internal functions                    */
#  define RBA_IOEXTL9959_SERVICE_ID_GET_VERSION_INFO 0x01 /* Service ID of the rba_IoExtL9959_GetVersionInfo     */
#  define RBA_IOEXTL9959_SERVICE_ID_INIT             0x02 /* Service ID of the rba_IoExtL9959_Init               */
#  define RBA_IOEXTL9959_SERVICE_ID_SWITCH_ON        0x03 /* Service ID of the rba_IoExtL9959_SwitchOn           */
#  define RBA_IOEXTL9959_SERVICE_ID_SWITCH_OFF       0x04 /* Service ID of the rba_IoExtL9959_SwitchOff          */
#  define RBA_IOEXTL9959_SERVICE_ID_SET_DUTY_CYCLE   0x05 /* Service ID of the rba_IoExtL9959_SetDutyCycle       */
#  define RBA_IOEXTL9959_SERVICE_ID_SET_PERIOD       0x06 /* Service ID of the rba_IoExtL9959_SetPeriod          */
#  define RBA_IOEXTL9959_SERVICE_ID_GET_STATE        0x07 /* Service ID of the rba_IoExtL9959_GetState           */
#  define RBA_IOEXTL9959_SERVICE_ID_DEVICE_INI       0x08 /* Service ID of the rba_IoExtL9959_Ini                */
#  define RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE     0x09 /* Service ID of the rba_IoExtL9959_StateMachine       */
#  define RBA_IOEXTL9959_SERVICE_ID_PROC_2MS         0x0A /* Service ID of the rba_IoExtL9959_Proc_2ms           */
#  define RBA_IOEXTL9959_SERVICE_ID_PROC_10MS        0x0B /* Service ID of the rba_IoExtL9959_Proc_10ms          */
#  define RBA_IOEXTL9959_SERVICE_ID_EVAL_DIAG        0x0D /* Service ID of the rba_IoExtL9959_EvalDia            */
#  define RBA_IOEXTL9959_SERVICE_ID_KEEPALIVE        0x0E
#  define RBA_IOEXTL9959_SERVICE_ID_OL_TOGDIS        0x0F

#  define RBA_IOEXTL9959_SERVICE_ID_TESTPULSE        0x10 /* Service ID of test pulse handling                   */
#  define RBA_IOEXTL9959_SERVICE_ID_RESTOREPWM       0x11

#  if (RBA_IOEXTL9959_CFG_DIAG_API == STD_ON)             /* Service IDs of diagnostic ifaces                    */
#   define RBA_IOEXTL9959_SERVICE_ID_GETDIAGINFO     0x21
#   define RBA_IOEXTL9959_SERVICE_ID_REQTSTPULSE     0x22
#   define RBA_IOEXTL9959_SERVICE_ID_REQSWTOFFDIAG   0x23
#   define RBA_IOEXTL9959_SERVICE_ID_STSWTOFFDIAG    0x24
#  endif
# if (RBA_IOEXTL9959_CFG_PVMT_API == STD_ON)             /* Service IDs of PVMT ifaces                           */
#   define RBA_IOEXTL9959_SERVICE_ID_GETPVMTSTATUS   0x31
#   define RBA_IOEXTL9959_SERVICE_ID_GETPVMTOPERMODE 0x32
#   define RBA_IOEXTL9959_SERVICE_ID_SETPVMTOPERMODE 0x33
#   define RBA_IOEXTL9959_SERVICE_ID_STARTMONMODE    0x34
#   define RBA_IOEXTL9959_SERVICE_ID_STOPMONMODE     0x35
#   define RBA_IOEXTL9959_SERVICE_ID_REQUPDATE       0x36
#   define RBA_IOEXTL9959_SERVICE_ID_GETABESTATUS    0x37
#  endif

#  define RBA_IOEXTL9959_SERVICE_ID_SPICALLBACK       0x40
/* Error codes                                                                                                       */
#  define RBA_IOEXTL9959_E_PARAM_CONFIG               0x01 /* Parameter error: invalid pointer to configuration data */
#  define RBA_IOEXTL9959_E_NO_INIT                    0x02 /* Ini error: module not initialized yet                  */
#  define RBA_IOEXTL9959_E_SEQ_REINIT                 0x03 /* Sequence error: init API invoked more than once        */
#  define RBA_IOEXTL9959_E_1ST_PARAM                  0x04 /* Parameter error: invalid 1st parameter                 */
#  define RBA_IOEXTL9959_E_2ND_PARAM                  0x05 /* Parameter error: invalid 2st Parameter                 */
#  define RBA_IOEXTL9959_E_3RD_PARAM                  0x06 /* Parameter error: invalid 3rd Parameter                 */
#  define RBA_IOEXTL9959_E_SPI_TX                     0x10 /* rejected call of SPI transmit                          */
#  define RBA_IOEXTL9959_E_DIO_SET                    0x11 /* rejected call of DIO set                               */
#  define RBA_IOEXTL9959_E_PWM_SET                    0x12 /* rejected call of PWM set                               */
#  define RBA_IOEXTL9959_E_SET_Q_ENTRY                0x13 /* rejected call of internal Q entry                      */
#  define RBA_IOEXTL9959_E_TIMER_FETCH                0x14 /* rejected call of timer fetch                           */
#  define RBA_IOEXTL9959_E_TIMER_START                0x15 /* rejected call of timer start                           */
#  define RBA_IOEXTL9959_E_TIMER_RELEASE              0x16 /* rejected call of timer release                         */
# endif

/*
 * ***************************
 * Namespacing of HBR
 * ***************************
 */

/* defines for the stage errors */
# define RBA_IOEXTL9959_ERR_SCB1_VAL                     RBA_IOSIGHBR_SCB1_MSK  /* short to U battery - OUT1          */
# define RBA_IOEXTL9959_ERR_SCG1_VAL                     RBA_IOSIGHBR_SCG1_MSK  /* short to Ground    - OUT1          */
# define RBA_IOEXTL9959_ERR_SCB2_VAL                     RBA_IOSIGHBR_SCB2_MSK  /* short to U battery - OUT2          */
# define RBA_IOEXTL9959_ERR_SCG2_VAL                     RBA_IOSIGHBR_SCG2_MSK  /* short to Ground    - OUT2          */
# define RBA_IOEXTL9959_ERR_SCL_VAL                      RBA_IOSIGHBR_SCOL_MSK  /* Short circuit over load            */
# define RBA_IOEXTL9959_ERR_OL_VAL                       RBA_IOSIGHBR_OL_MSK    /* Open Load                          */
# define RBA_IOEXTL9959_ERR_OT_VAL                       RBA_IOSIGHBR_OT_MSK    /* Over Temperature                   */
# define RBA_IOEXTL9959_ERR_UV_VAL                       RBA_IOSIGHBR_UV_MSK    /* Under Voltage                      */
# define RBA_IOEXTL9959_ERR_CURRLIM_VAL                  RBA_IOSIGHBR_CL_MSK    /* Current Limited                    */
# define RBA_IOEXTL9959_ERR_CURRRED_VAL                  RBA_IOSIGHBR_CR_MSK    /* Current Reduction                  */
# define RBA_IOEXTL9959_ERR_COM_VAL                      RBA_IOSIGHBR_COM_MSK   /* Communication error                */
# define RBA_IOEXTL9959_ERR_NEW_VAL                      0x8000u                /* new value indication               */

/* Switching caller Mode */
# define RBA_IOEXTL9959_MONMODE                          RBA_IOSIGHBR_MONMODE
# define RBA_IOEXTL9959_NORMMODE                         RBA_IOSIGHBR_NORMMODE

/* States of open load switch off test */
# define RBA_IOEXTL9959_OLSWOFF                          RBA_IOSIGHBR_OLSWOFF
# define RBA_IOEXTL9959_NO_OLSWOFF                       RBA_IOSIGHBR_NO_OLSWOFF

/* SPI */
# define RBA_IOEXTL9959_CHECK_BYTE_MASK                  0x3E00                /* mask for the received checkbytes   */
# define RBA_IOEXTL9959_CHECK_BYTE_VALUE                 0x2A00                /* value of the checkbytes            */

# define RBA_IOEXTL9959_MAINTASK_PERIOD_IN_US            10000u

/* Task counter (counter = 0..199 => t = 100/2 * 10ms =  1s) for OT check HW weak point work around. Incrementing ++2 */
# define RBA_IOEXTL9959_OT_CHECK                         199u

/* Stage timings                                                                                                      */
# define RBA_IOEXTL9959_TSTPUL_DDIS_US                   20u   /* Delay disable 12,5us * 1,5 safty = 18,75 ca. 20     */
# define RBA_IOEXTL9959_TSTPUL_SWOFF_EXTENT              2000u /* enable time extent for retest if device is swoff    */

/* test pulse timing                                                                                                  */
# define RBA_IOEXTL9959_WIDTH_TO_DETECT_SCG_US           43u
# define RBA_IOEXTL9959_WIDTH_TO_DETECT_SCB_US           43u
# define RBA_IOEXTL9959_WIDTH_TO_DETECT_SCL_US           87u
# define RBA_IOEXTL9959_WIDTH_TO_DETECT_ERR_US          135u   /* max(SCG, SCL, SCB) * 1,5 = 87 us * 1,5 = 135 us     */

# define RBA_IOEXTL9959_WIDTH_TO_DETECT_OL_US            43u
# define RBA_IOEXTL9959_TSTPUL_DEN_US                    75u    /* reenable wait time                                 */

# define RBA_IOEXTL9959_DELAY_RETEST_US                  450u   /* Retest delay time = 300 us * 1,5                   */
# define RBA_IOEXTL9959_FW_Low_2_US                      (   RBA_IOEXTL9959_DELAY_RETEST_US                            \
                                                          + RBA_IOEXTL9959_WIDTH_TO_DETECT_ERR_US )

# define RBA_IOEXTL9959_TSTPUL_ENDISR_US                 (   RBA_IOEXTL9959_WIDTH_TO_DETECT_ERR_US                     \
                                                          + RBA_IOEXTL9959_TSTPUL_DEN_US)

# define RBA_IOEXTL9959_SWOFFOLHWTIME                    23u /* wait 230ms on safe end of OL diagnosis in swoff mode  */
# define RBA_IOEXTL9959_SWOFFMINTIME                     1u  /* wait  10ms on safe end of SC diagnosis in swoff mode  */

/* defines for tested flags */
# define RBA_IOEXTL9959_TESTEDFLAG_SCB1                  0x01u                   /* short to U battery - OUT1         */
# define RBA_IOEXTL9959_TESTEDFLAG_SCG1                  0x02u                   /* short to Ground    - OUT1         */
# define RBA_IOEXTL9959_TESTEDFLAG_SCB2                  0x04u                   /* short to U battery - OUT2         */
# define RBA_IOEXTL9959_TESTEDFLAG_SCG2                  0x08u                   /* short to Ground    - OUT2         */
# define RBA_IOEXTL9959_TESTEDFLAG_SCL                   0x10u                   /* Short circuit over load           */
# define RBA_IOEXTL9959_TESTEDFLAG_OL                    0x20u                   /* Open Load                         */
# define RBA_IOEXTL9959_TESTEDFLAG_OT                    0x40u                   /* Over Temperature                  */

# define RBA_IOEXTL9959_TESTEDFLAG_VAL                  (RBA_IOEXTL9959_TESTEDFLAG_SCB1  | \
                                                        RBA_IOEXTL9959_TESTEDFLAG_SCG1  | \
                                                        RBA_IOEXTL9959_TESTEDFLAG_SCB2  | \
                                                        RBA_IOEXTL9959_TESTEDFLAG_SCG2  | \
                                                        RBA_IOEXTL9959_TESTEDFLAG_SCL   | \
                                                        RBA_IOEXTL9959_TESTEDFLAG_OL    | \
                                                        RBA_IOEXTL9959_TESTEDFLAG_OT)

# define RBA_IOEXTL9959_TESTEDFLAG_WITHOUT_OL_VAL       (RBA_IOEXTL9959_TESTEDFLAG_SCB1  | \
                                                        RBA_IOEXTL9959_TESTEDFLAG_SCG1  | \
                                                        RBA_IOEXTL9959_TESTEDFLAG_SCB2  | \
                                                        RBA_IOEXTL9959_TESTEDFLAG_SCG2  | \
                                                        RBA_IOEXTL9959_TESTEDFLAG_SCL   | \
                                                        RBA_IOEXTL9959_TESTEDFLAG_OT)

# define RBA_IOEXTL9959_TESTEDFLAG_SHIFT                 16u
# define RBA_IOEXTL9959_ERR_NEW_SHIFT                    16u

# define RBA_IOEXTL9959_ENDISR_ERR_MSK                  (RBA_IOEXTL9959_ERR_SCB1_VAL      | \
                                                        RBA_IOEXTL9959_ERR_SCG1_VAL      | \
                                                        RBA_IOEXTL9959_ERR_SCB2_VAL      | \
                                                        RBA_IOEXTL9959_ERR_SCG2_VAL      | \
                                                        RBA_IOEXTL9959_ERR_SCL_VAL       | \
                                                        RBA_IOEXTL9959_ERR_OT_VAL        | \
                                                        RBA_IOEXTL9959_ERR_OL_VAL)

# define RBA_IOEXTL9959_ERR_VAL                         (RBA_IOEXTL9959_ERR_SCB1_VAL      | \
                                                        RBA_IOEXTL9959_ERR_SCG1_VAL      | \
                                                        RBA_IOEXTL9959_ERR_SCB2_VAL      | \
                                                        RBA_IOEXTL9959_ERR_SCG2_VAL      | \
                                                        RBA_IOEXTL9959_ERR_SCL_VAL       | \
                                                        RBA_IOEXTL9959_ERR_OL_VAL        | \
                                                        RBA_IOEXTL9959_ERR_OT_VAL        | \
                                                        RBA_IOEXTL9959_ERR_UV_VAL        | \
                                                        RBA_IOEXTL9959_ERR_CURRLIM_VAL   | \
                                                        RBA_IOEXTL9959_ERR_CURRRED_VAL   | \
                                                        RBA_IOEXTL9959_ERR_COM_VAL)

/* defines for the TestPulseFlags_u8 */
# define RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_ABB          ((uint8)0x01)   /* BIT 0 SwitchOff diag aborted               */
# define RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_REQ          ((uint8)0x02)   /* BIT 1 switchOff diag requested             */
# define RBA_IOEXTL9959_DIAGFLAG_TSTABORTED             ((uint8)0x08)   /* BIT 3 test pulse aborted                   */
# define RBA_IOEXTL9959_DIAGFLAG_TSTREQ                 ((uint8)0x10)   /* BIT 4 test pulse requested                 */
# define RBA_IOEXTL9959_DIAGFLAG_TSTRUN                 ((uint8)0x20)   /* BIT 5 test pulse running                   */
# define RBA_IOEXTL9959_DIAGFLAG_TSTFIN                 ((uint8)0x40)   /* BIT 6 test pulse finished                  */
# define RBA_IOEXTL9959_DIAGFLAG_NEW                    ((uint8)0x80)   /* BIT 7 test pulse new info                  */

# define RBA_IOEXTL9959_DIAGFLAG_RESET_MSK               ( RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_REQ    \
                                                        | RBA_IOEXTL9959_DIAGFLAG_TSTREQ           \
                                                        | RBA_IOEXTL9959_DIAGFLAG_TSTRUN)
/* L9959 DIA_REG1 bit positions, mask and values */
# define RBA_IOEXTL9959_DIAREG1_DIS_BP                   7u
# define RBA_IOEXTL9959_DIAREG1_DIS_MSK                  0x80u
# define RBA_IOEXTL9959_DIAREG1_DIS_VAL                  0x00u

# define RBA_IOEXTL9959_STATCON_ABE_BP                   2u
# define RBA_IOEXTL9959_STATCON_ABE_MSK                  0x04u

# define RBA_IOEXTL9959_DIAGFLAG_MASK                   (RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_ABB    | \
                                                        RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_REQ    | \
                                                        RBA_IOEXTL9959_DIAGFLAG_TSTABORTED       | \
                                                        RBA_IOEXTL9959_DIAGFLAG_TSTREQ           | \
                                                        RBA_IOEXTL9959_DIAGFLAG_TSTRUN           | \
                                                        RBA_IOEXTL9959_DIAGFLAG_TSTFIN           | \
                                                        RBA_IOEXTL9959_DIAGFLAG_NEW)

# define RBA_IOEXTL9959_DIAGFLAG_SHIFT                  24u

# define RBA_IOEXTL9959_OL_TEST_ERRFLAG                  0x00200020u

/* L9959 Register masks and values */
# define RBA_IOEXTL9959_CONFIG_OLDA_MSK                  0x01u
# define RBA_IOEXTL9959_CONFIG_OLDA_VAL                  0x01u

# define RBA_IOEXTL9959_CONFIG_FW_MSK                    0x80u
# define RBA_IOEXTL9959_CONFIG_FW_VAL                    0x80u

# define RBA_IOEXTL9959_DIAREG1_ERR_MSK                  0x7Fu
# define RBA_IOEXTL9959_DIAREG1_NO_ERR_VAL               0x7Fu

# define RBA_IOEXTL9959_DIAREG1_DIS_BP                   7u
# define RBA_IOEXTL9959_DIAREG1_DIS_MSK                  0x80u
# define RBA_IOEXTL9959_DIAREG1_DIS_VAL                  0x00u

# define RBA_IOEXTL9959_DIAREG1_OT_MSK                   0x40u
# define RBA_IOEXTL9959_DIAREG1_OT_VAL                   0x00u

# define RBA_IOEXTL9959_DIAREG1_SCG1_VAL                 0x01u   /* Short ciruit to ground  on OUT1                   */
# define RBA_IOEXTL9959_DIAREG1_SCG2_VAL                 0x02u   /* Short ciruit to ground  on OUT2                   */
# define RBA_IOEXTL9959_DIAREG1_SCB1_VAL                 0x05u   /* Short ciruit to battery on OUT1                   */
# define RBA_IOEXTL9959_DIAREG1_SCB2_VAL                 0x06u   /* Short ciruit to battery on OUT2                   */
# define RBA_IOEXTL9959_DIAREG1_SCL_VAL                  0x07u   /* Short ciruit over the load                        */
# define RBA_IOEXTL9959_DIAREG1_SCB_VAL                  0x08u   /* Short ciruit to batt   at disabled stage          */
# define RBA_IOEXTL9959_DIAREG1_SCG_VAL                  0x09u   /* Short ciruit to ground at disabled stage          */
# define RBA_IOEXTL9959_DIAREG1_OL_VAL                   0x0Au   /* open load                                         */
# define RBA_IOEXTL9959_DIAREG1_UV_VAL                   0x0Du   /* under voltage                                     */
# define RBA_IOEXTL9959_DIAREG1_NO_ERR                   0x0Fu   /* no error                                          */

# define RBA_IOEXTL9959_DIAREG2_CURRL_BP                 0x06u   /* Current limitation                                */
# define RBA_IOEXTL9959_DIAREG2_CURRR_BP                 0x07u   /* Current reduction temperatur depended             */

# define RBA_IOEXTL9959_DIAREG2_CURRL_MSK               (1u<<RBA_IOEXTL9959_DIAREG2_CURRL_BP)
# define RBA_IOEXTL9959_DIAREG2_CURRR_MSK               (1u<<RBA_IOEXTL9959_DIAREG2_CURRR_BP)

/* Slew rate mask */
# define RBA_IOEXTL9959_SPECREG_SLEW_MSK                 0x04

/* state queue length 20 */
# define RBA_IOEXTL9959_STATEQ_LENGTH                    20

/* Keep alive setting of sepcial function bits */
# define RBA_IOEXTL9959_DIA1_REG_INI                     0xCFu   /* Bit 4 and 5 = 0 keep alive                        */
# define RBA_IOEXTL9959_DIA2_REG_INI                     0xFFu   /* Bit 4 = 1       keep alive                        */

/* masks and values for Var0 .. Var1 special usage bits of the keep alvie concept */
# define RBA_IOEXTL9959_DIA1_ALIVE_MSK                   0x30u
# define RBA_IOEXTL9959_DIA1_ALIVE_VAL                   0x00u
# define RBA_IOEXTL9959_DIA2_ALIVE_MSK                   0x10u
# define RBA_IOEXTL9959_DIA2_ALIVE_VAL                   0x10u

# define RBA_IOEXTL9959_COM_ERRCTR_LIMIT                 0x0Au

/* PVMT monitoring */
# define RBA_IOEXTL9959_PVMT_STATE_MSK                   0x03u
# define RBA_IOEXTL9959_PVMT_CONF_MSK                    0xE0u
# define RBA_IOEXTL9959_PVMT_LIMIT_MSK                   0xB0u
# define RBA_IOEXTL9959_PVMT_LATCH_MSK                   0xD0u


# define RBA_IOEXTL9959_PVMT_VLTG_OK                     0x03u
# define RBA_IOEXTL9959_PVMT_OVERVLTG                    0x02u
# define RBA_IOEXTL9959_PVMT_UNDERVLTG                   0x01u

# define RBA_IOEXTL9959_PVMTLATCH_VAL                    0xA0u
# define RBA_IOEXTL9959_PVMTNOLATCH_VAL                  0x80u
# define RBA_IOEXTL9959_PVMTUPLIM_VAL                    0x00u
# define RBA_IOEXTL9959_PVMTLOLIM_VAL                    0x40u

# define RBA_IOEXTL9959_WRSTATCON_CMD                    0x2C00u

# define RBA_IOEXTL9959_PVMTLATCH                        (RBA_IOEXTL9959_WRSTATCON_CMD | 0xF8u)
# define RBA_IOEXTL9959_PVMTNOLATCH                      (RBA_IOEXTL9959_WRSTATCON_CMD | 0xD8u)
# define RBA_IOEXTL9959_PVMTUPLIM                        (RBA_IOEXTL9959_WRSTATCON_CMD | 0x18u)
# define RBA_IOEXTL9959_PVMTLOLIM                        (RBA_IOEXTL9959_WRSTATCON_CMD | 0x58u)

# define RBA_IOEXTL9959_CLR_DIAGBITS_MSK                 0xFFE7

/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/
/* Definition of post-build structures */
typedef struct
{
    const Spi_ChannelType            idChannel_cuo;                    /* Channel  ID                                 */
    const Spi_SequenceType           idSequence_cuo;                   /* Sequence ID                                 */
    const Spi_DataType*        const dataTx_pauo;                      /* Tx command                                  */
          Spi_DataType*        const dataRx_pauo;                      /* Rx command                                  */
          Spi_NumberOfDataType const nrData_cuo;                       /* number of spi data words                    */
} rba_IoExtL9959_RomSpiCha_tst;

typedef struct
{
    const Spi_ChannelType            idChannel_cuo;                    /* Channel  ID                                 */
    const Spi_SequenceType           idSequence_cuo;                   /* Sequence ID                                 */
          Spi_DataType*        const dataTx_pauo;                      /* Tx command                                  */
          Spi_DataType*        const dataRx_pauo;                      /* Rx command                                  */
          Spi_NumberOfDataType const nrData_cuo;                       /*number of spi data words                     */
} rba_IoExtL9959_RamSpiCha_tst;

typedef struct
{
    const rba_IoExtL9959_RomSpiCha_tst* const MonReadDiaSeq_cacst;         /* Spi read diagnosis for monitoring       */
    const rba_IoExtL9959_RamSpiCha_tst* const MonWrStatconSeq_cacst;       /* Spi write statcon  for monitoring       */
    const rba_IoExtL9959_RamSpiCha_tst* const MonWrStatconBugSeq_cacst;    /* Spi write statcon  for monitoring       */
    const rba_IoExtL9959_RomSpiCha_tst* const ReadConfSeq_cacst;           /* Spi read configuraion sequence          */
    const rba_IoExtL9959_RomSpiCha_tst* const ReadDiaSeq_cacst;            /* Spi read diagnosis sequence             */
    const rba_IoExtL9959_RomSpiCha_tst* const ReadIdSeq_cacst;             /* Spi read identifier sequence            */
    const rba_IoExtL9959_RomSpiCha_tst* const ReadRevSeq_cacst;            /* Spi read revision sequence              */
    const rba_IoExtL9959_RomSpiCha_tst* const ReadSpecSeq_cacst;           /* Spi read special register sequence      */
    const rba_IoExtL9959_RamSpiCha_tst* const TogConfSeq_cacst;            /* Spi toggle OLDA Bit in configuration    */
    const rba_IoExtL9959_RamSpiCha_tst* const TogConfBugSeq_cacst;         /* Spi toggle OLDA Bit in configuration    */
    const rba_IoExtL9959_RamSpiCha_tst* const WriteConfSeq_cacst;          /* Spi write configuration sequence        */
    const rba_IoExtL9959_RamSpiCha_tst* const WriteConfBugSeq_cacst;       /* Spi write configuration sequence        */
    const rba_IoExtL9959_RamSpiCha_tst* const WriteDiaSeq_cacst;           /* Spi write diagnoise sequence            */
    const rba_IoExtL9959_RamSpiCha_tst* const WriteDiaBugSeq_cacst;        /* Spi write diagnoise sequence            */
    const rba_IoExtL9959_RamSpiCha_tst* const WriteSpecSeq_cacst;          /* Spi write special register sequence     */
    const rba_IoExtL9959_RamSpiCha_tst* const WriteSpecBugSeq_cacst;       /* Spi write special register sequence     */
} rba_IoExtL9959_Spi_tst;

/* Signal routing configuration (Connects the device stage to the external MCAL Id's)                                 */
typedef struct
{
    const uint32                     tiPeriodInit_cu32;                /* Initial period                              */
    const sint16                     ratDutyInit_cs16;                 /* Initial duty cycle                          */
    const uint16                     tiSwOffDelay_cu16;                /* Actuator settling time, throttle closing    */
    const rba_IoSigDio_idSignal_tu16 idDirSignal_cu16;                 /* External connection: Dio signal of DIR port */
    const rba_IoSigDio_idSignal_tu16 idDisSignal_cu16;                 /* External connection: Dio signal of the port */
    const rba_IoSigPwm_idSignal_tu16 idPwmSignal_cu16;                 /* External connection: Pwm signal             */
    const uint16                     idExtLibSignal_cu16;              /* rba_IoExtLib-Signal-Id new TestedFlg-Concept*/
    const rba_IoSigDio_stSignal_ten  IdleState_cen;                    /* DIS line state after ini                    */
    const uint8                      devNum_cu8;                       /* Device Number for tested flag calculation   */
    const uint8                      dataConfig_cu8;                   /* Device config data REG_CONFIG               */
    const uint8                      idxDevPreComp_cu8;                /* Unique device nunmber over all Pb configs   */
    const uint8                      specialRegister_cu8;              /* Special register content                    */
} rba_IoExtL9959_DeviceConfig_tst;

typedef struct
{
    const rba_IoExtL9959_DeviceConfig_tst* const Device_cpcst;                /* Device      descriptor array         */
    const uint8*                           const PbIdxTable_cpcu8;            /* Precompile to post build jump table  */
    const uint8*                           const SignalTable_cpcu8;           /* Signal jump table                    */
    const uint8*                           const PvmtSignalTable_cpcu8;       /* Pvmt signal jump table               */
    const rba_IoExtL9959_Spi_tst*          const Spi_cpcst;                   /* Spi         descirptor array         */
    const uint8                                  nrDevices_cu8;               /* Number of devices                    */
} rba_IoExtL9959_PbConfig_tst;

/*
 * Definion of runtime structures
 */

typedef enum
{
    rba_IoExtL9959_Default_e,
    /* Initialization states                                                                                          */
    rba_IoExtL9959_Ini_Start_e,                 /* Post-build data set initializied                                   */
    rba_IoExtL9959_Ini_SetupEB_e,               /* Setup External Buffer of spi channel                               */
    rba_IoExtL9959_Ini_Dev_Conf_e,              /* device configured                                                  */
    rba_IoExtL9959_MonReset_e,                  /* Reset variables for monitoring                                     */
    /* Normal states (add new states always below MonReset)                                                           */
    rba_IoExtL9959_Mon_Switch_On_e,             /* Monitor  device on                                                 */
    rba_IoExtL9959_Mon_Switch_Off_e,            /* Monitor  device off                                                */
    rba_IoExtL9959_Switch_On_e,                 /* DIS low device on                                                  */
    rba_IoExtL9959_Switch_Off_ActDeb_e,         /* DIS high device off actuator not yet debounced                     */
    rba_IoExtL9959_Switch_Off_ActDeb_Rest_e,    /* DIS high device off actuator not yet debounced                     */
    rba_IoExtL9959_Switch_Off_e,                /* DIS high device off actuator         debounced once                */
    rba_IoExtL9959_Switch_Off_OL_e,             /* Reenable during switch off for repeated OL diag                    */
    rba_IoExtL9959_Endisr_Req_e,                /* Enable Disable Reset DIS needed                                    */
    rba_IoExtL9959_Endisr_Run_e,                /* Enable Disable Reset                                               */
    rba_IoExtL9959_Endisr_End_e,                /* Transmit after ENDISR                                              */
    rba_IoExtL9959_Tstpls_Req_e,                /* Test pulse requested                                               */
    rba_IoExtL9959_Tstpls_Fwd_Ctrl_1_e,         /* Test pulse forward control first phase of test pulse               */
    rba_IoExtL9959_Tstpls_FW_Low_1_e,           /* Test pulse free wheeling                                           */
    rba_IoExtL9959_Tstpls_Rev_Ctrl_e,           /* Test pulse reverse control                                         */
    rba_IoExtL9959_Tstpls_FW_Low_2_e,           /* Test pulse free wheeling                                           */
    rba_IoExtL9959_Tstpls_Analysis_e            /* last  phase of test pulse                                          */
} rba_IoExtL9959_States_ten;

typedef enum
{
    rba_IoExtL9959_QueueEntry_Default_e,
    rba_IoExtL9959_QueueEntry_Switch_On_e,
    rba_IoExtL9959_QueueEntry_Switch_Off_e,
    rba_IoExtL9959_QueueEntry_Switch_Off_OL_e,
    rba_IoExtL9959_QueueEntry_Switch_Off_OL_End_e,
    rba_IoExtL9959_QueueEntry_Mon_Start_e,
    rba_IoExtL9959_QueueEntry_Mon_Stop_e,
    rba_IoExtL9959_QueueEntry_Mon_Switch_On_e,
    rba_IoExtL9959_QueueEntry_Mon_Switch_Off_e,
    rba_IoExtL9959_QueueEntry_Req_TstPls_e,
    rba_IoExtL9959_QueueEntry_Exe_TstPls_e,
    rba_IoExtL9959_QueueEntry_10ms_e,
    rba_IoExtL9959_QueueEntry_Req_EnDisr_e,
    rba_IoExtL9959_QueueEntry_Run_EnDisr_e,
    rba_IoExtL9959_QueueEntry_GetError_e
} rba_IoExtL9959_Event_ten;

/* Summary of multicore protection for rba_IoExtL9959_Device_tst variables. If usage is changed rework is needed.
 * +----------------------------+-------------+------------------------------------------------------------------------+
 * | Variablename               | Protection  | Reason/ Usage                                                          |
 * +----------------------------+-------------+------------------------------------------------------------------------+
 * | state_en                   | not needed  | written only in one function ...StateMachine                           |
 * | stateSaved_en              | not needed  | written only in one function ...StateMachine                           |
 * | stEventQueue_aen           | LockCommom  | asynchronous APIs and time scheduled                                   |
 * | idxReadQueue_u8            | LockCommom  | asynchronous APIs and time scheduled                                   |
 * | idxWriteQueue_u8           | LockCommom  | asynchronous APIs and time scheduled                                   |
 * | isBusy_b                   | LockCommom  | asynchronous APIs and time scheduled                                   |
 * +----------------------------+-------------+------------------------------------------------------------------------+
*/
typedef struct
{
    rba_IoExtL9959_States_ten       state_en;                                                  /* State of the device */
    rba_IoExtL9959_States_ten       stateSaved_en;                 /* State to be restored after end of special state */
    rba_IoExtL9959_Event_ten        stEventQueue_aen[RBA_IOEXTL9959_STATEQ_LENGTH];                    /* event queue */
    uint8                           idxReadQueue_u8;              /* Read  index of cyclic state machine caller queue */
    uint8                           idxWriteQueue_u8;             /* Write index of cyclic state machine caller queue */
    uint8                           cntrSpiBugTx_u8;
    boolean                         isBusy_b;  /* Queue is excecuted and must not be interrupted during a transistion */
    boolean                         isSpiHwBug_b;                                               /* SPI HW bug present */
    boolean                         SetDutyBusy_b;                /* Set duty cycle API busy                          */
    boolean                         SetPeriodBusy_b;              /* Set period API busy                              */
} rba_IoExtL9959_Device_tst;

/* Summary of multicore protection for rba_IoExtL9959_Diag_tst variables. If usage is changed rework is needed.
 * +----------------------------+-------------+------------------------------------------------------------------------+
 * | Variablename               | Protection  | Reason/ Usage                                                          |
 * +----------------------------+-------------+------------------------------------------------------------------------+
 * | ErrorPhase_au16            | LockCommon  | asynchronous APIs and time scheduled                                   |
 * | TestedPhase_au8            | LockCommon  | asynchronous APIs and time scheduled                                   |
 * | cntrCurrRed_u8             | not needed  | used in only one function ...EvalDia                                   |
 * | TestPulseFlags_u8          | LockCommon  | asynchronous APIs and time scheduled                                   |
 * +----------------------------+-------------+------------------------------------------------------------------------+
 */

typedef struct
{
    uint16  ErrorFlags_u16;         /* Long period: Error during differnet phases                                     */
    uint8   TestedFlags_u8;         /* new tested flags concept                                                       */
    uint8   cntrCurrRed_u8;         /* time counter for current reduction occurences for OT plausbilisation           */
    uint8   TestPulseFlags_u8;      /* Test pulse state no state machine just info                                    */
} rba_IoExtL9959_Diag_tst;

/* Summary of multicore protection for rba_IoExtL9959_DiagOL_tst variables. If usage is changed rework is needed.
 * +----------------------------+-------------+------------------------------------------------------------------------+
 * | Variablename               | Protection  | Reason/ Usage                                                          |
 * +----------------------------+-------------+------------------------------------------------------------------------+
 * | cntrSwOffTask_u16          | LockCommon/ | scheduled in different time tasks 2ms and 10ms                         |
 * |                            | IntSusp     |                                                                        |
 * | nrMaxSwOffTask_u16         | LockCommon/ | scheduled in different time tasks 2ms and 10ms                         |
 * |                            | IntSusp     |                                                                        |
 * | isSwOffTaskCounterEnabled_b| LockCommon/ | scheduled in different time tasks 2ms and 10ms                         |
 * |                            | IntSusp     |                                                                        |
 * | hasSwOffErrorDetected_b    | LockCommon  | asynchronous APIs                                                      |
 * | hasSwOffPermError_b        | not needed  | asynchronous APIs and time scheduled                                   |
 * +----------------------------+-------------+------------------------------------------------------------------------+
 */
typedef struct
{
    uint16  cntrSwOffTask_u16;
    uint16  nrMaxSwOffTask_u16;
    boolean isSwOffTaskCounterEnabled_b;
    boolean hasSwOffErrorDetected_b;          /* Error detected during switch off. Check type error                   */
    boolean hasSwOffPermError_b;              /* Permanent error. ENDISR not allowed anymore. Switch on by ASW needed */
} rba_IoExtL9959_DiagOL_tst;

/* Summary of multicore protection for rba_IoExtL9959_PwmData_tst variables. If usage is changed rework is needed.
 * +----------------------------+-------------+------------------------------------------------------------------------+
 * | Variablename               | Protection  | Reason/ Usage                                                          |
 * +----------------------------+-------------+------------------------------------------------------------------------+
 * | tiPeriod_u32               | LockCommon  | asynchronous API                                                       |
 * | ratDuty_s16                | LockCommon  | asynchronous API                                                       |
 * +----------------------------+-------------+------------------------------------------------------------------------+
*/
typedef struct
{
    uint32 tiPeriod_u32;                                                      /* Requested period duration in us      */
    sint16 ratDuty_s16;                                                       /* Duty cycle: 7FFF..0     100%...0     */
                                                                              /* 8000..FFFF -100%..-0,066% = (1/2^15)%*/
} rba_IoExtL9959_PwmData_tst;

typedef struct
{
    uint8   cntrComError_u8;
    boolean isComErrorHealing_b;

} rba_IoExtL9959_DiagAlive_tst;

typedef struct
{
    uint8   regDia1_u8;
    uint8   regDia2_u8;
    uint8   regStatcon_u8;
    boolean isDia1MirrorValid_b;
    boolean isDia2MirrorValid_b;
    boolean isStatconMirrorValid_b;
    boolean slewSupport_b;
    boolean stSlewRateSet_b;
} rba_IoExtL9959_SpiMirror_tst;

typedef struct
{
    uint32 dataTestPulseResult_u32;
    uint16 regDia1_u16;
} rba_IoExtL9959_TestPulse_tst;

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_VAR_CLEARED_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H
extern   rba_IoExtL9959_PwmData_tst      rba_IoExtL9959_PwmData_ast[RBA_IOEXTL9959_MAX_DEVICES];
extern   rba_IoExtL9959_Device_tst       rba_IoExtL9959_Device_ast[RBA_IOEXTL9959_MAX_DEVICES];
extern   rba_IoExtL9959_Diag_tst         rba_IoExtL9959_Diag_ast[RBA_IOEXTL9959_MAX_DEVICES];
extern   rba_IoExtL9959_DiagOL_tst       rba_IoExtL9959_DiagOL_ast[RBA_IOEXTL9959_MAX_DEVICES];
extern   rba_IoExtL9959_DiagAlive_tst    rba_IoExtL9959_DiagAlive_ast[RBA_IOEXTL9959_MAX_DEVICES];
extern   rba_IoExtL9959_TestPulse_tst    rba_IoExtL9959_TestPulse_ast[RBA_IOEXTL9959_MAX_DEVICES];
extern   rba_IoExtL9959_SpiMirror_tst    rba_IoExtL9959_SpiMirror_ast[RBA_IOEXTL9959_MAX_DEVICES];
# define  RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H

# define  RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H
extern const rba_IoExtL9959_PbConfig_tst  rba_IoExtL9959_ConfigSets_acst[RBA_IOEXTL9959_NUM_DATASETS];
# define  RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H

# define  RBA_IOEXTL9959_START_SEC_VAR_CLEARED_8BIT
# include RBA_IOEXTL9959_MEMMAP_H
extern   uint8 rba_IoExtL9959_idxTestPulsePrio[RBA_IOEXTL9959_MAXNUM_HBRSIGS];
extern   uint8 rba_IoExtL9959_idxEndisrPrio[RBA_IOEXTL9959_MAXNUM_HBRSIGS];
extern   uint8 rba_IoExtL9959_idxDevTestPulse_u8;
extern   uint8 rba_IoExtL9959_idxDevOLSwOff_u8;
# define  RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_8BIT
# include RBA_IOEXTL9959_MEMMAP_H

# define  RBA_IOEXTL9959_START_SEC_VAR_CLEARED_BOOLEAN
# include RBA_IOEXTL9959_MEMMAP_H
extern   boolean rba_IoExtL9959_isTimerEngaged_b;
extern   boolean rba_IoExtL9959_isTimerEngaged_OL_b;
# define  RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_BOOLEAN
# include RBA_IOEXTL9959_MEMMAP_H

# define  RBA_IOEXTL9959_START_SEC_CONST_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H
extern const rba_IoExtL9959_Spi_tst rba_IoExtL9959_Spi_pcst;
# define  RBA_IOEXTL9959_STOP_SEC_CONST_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H

# define  RBA_IOEXTL9959_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H
extern const rba_IoExtL9959_PbConfig_tst* rba_IoExtL9959_Prv_PbConfig_pcst;
# define  RBA_IOEXTL9959_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H

/* Internal prototypes                                                                                                */
# define  RBA_IOEXTL9959_START_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H
extern void           rba_IoExtL9959_IniTxHandler(Spi_SequenceType idxSeq_uo);
extern void           rba_IoExtL9959_EvalDia(uint32 idxDev_u32);
extern void           rba_IoExtL9959_MonReset(uint32 idxDev_u32);
extern void           rba_IoExtL9959_Tstpls_Analysis(uint32 idxDev_u32);

/* Prototypes of Dummy APIs                                                                                           */
extern Std_ReturnType rba_IoExtL9959_ENotOk(void);

/* Prototypes of control API                                                                                          */
extern Std_ReturnType rba_IoExtL9959_SwitchOn    (rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 stMode_u8);
extern Std_ReturnType rba_IoExtL9959_SwitchOff   (rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 stMode_u8);
extern Std_ReturnType rba_IoExtL9959_SetDutyCycle(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                                      sint16 ratDuty_s16,
                                                                     boolean isImmediate_b);
extern Std_ReturnType rba_IoExtL9959_SetPeriod   (rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                                      uint32 tiPeriod_u32,
                                                                     boolean isImmediate_b);
extern Std_ReturnType rba_IoExtL9959_GetStatus   (rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 *stSignal_pu8);
extern Std_ReturnType rba_IoExtL9959_GetHbrDisDirStatus(rba_IoSigHbr_idSignal_tu16     idSignal_u16,
                                                        rba_IoSigHbr_stHbrDisable_ten *stHbrDisable_pen,
                                                        rba_IoSigHbr_stHbrSigDir_ten  *stHbrDirection_pen );

/* Prototypes of diagnostic APIs                                                                                      */
# if (RBA_IOEXTL9959_CFG_DIAG_API == STD_ON)
extern Std_ReturnType rba_IoExtL9959_GetDiagInfo        (rba_IoDiagHbr_idSignal_tu16 idSignal_u16,
                                                         rba_IoDiagHbr_DeviceDiagMode_ten stDiagMode_en,
                                                         uint32 *stDiagInfo_pu32);
extern Std_ReturnType rba_IoExtL9959_ReqTstPulse        (rba_IoDiagHbr_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoExtL9959_ReqSwtOffMode_Diag (rba_IoDiagHbr_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoExtL9959_StSwtOffModeDiag   (rba_IoDiagHbr_idSignal_tu16 idSignal_u16,
                                                         uint8 *stModeSwOffTest_pu8);
# endif

/* Prototypes of PVMT APIs                                                                                            */
# if (RBA_IOEXTL9959_CFG_PVMT_API == STD_ON)
extern Std_ReturnType rba_IoExtL9959_GetPvmtStatus  (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                                     rba_IoSigPwr_PvmtSigStatus_ten *stSignal_pen);
extern Std_ReturnType rba_IoExtL9959_GetPvmtOperMode(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                                     rba_IoSigPwr_PvmtOperMode_ten *stOperMode_pen);
extern Std_ReturnType rba_IoExtL9959_SetPvmtOperMode(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                                     rba_IoSigPwr_PvmtOperMode_ten stOperMode_en);
extern Std_ReturnType rba_IoExtL9959_StartMonMode   (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8);
extern Std_ReturnType rba_IoExtL9959_StopMonMode    (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8);
extern Std_ReturnType rba_IoExtL9959_ReqUpdate      (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8);
extern Std_ReturnType rba_IoExtL9959_GetAbeStatus   (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,boolean *isActive_pb);
# endif
# define  RBA_IOEXTL9959_STOP_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H

# define  RBA_IOEXTL9959_START_SEC_CODE_FAST
# include RBA_IOEXTL9959_MEMMAP_H
extern Std_ReturnType rba_IoExtL9959_GetQueueEntry(uint32 idxDev_u32, rba_IoExtL9959_Event_ten* Event_pen);
extern Std_ReturnType rba_IoExtL9959_SetQueueEntry(uint32 idxDev_u32, rba_IoExtL9959_Event_ten Event_en);
extern void           rba_IoExtL9959_StateMachine(uint32 idxDev_u32);
extern void           rba_IoExtL9959_Tstpls_End(uint32 idxDev_u32);
extern void           rba_IoExtL9959_Tstpls_Exe(void);
extern void           rba_IoExtL9959_Tstpls_ToglDis(void);
extern void           rba_IoExtL9959_OL_ToglDis(void);
extern void           rba_IoExtL9959_RestorePwm(uint32 idxDev_u32);
extern void           rba_IoExtL9959_ReadDia_SpiSeqCallBack(uint32 idxDev_u32);
extern void           rba_IoExtL9959_MonWrStatconBug_SpiSeqCallBack(uint32 idxDev_u32);
# define  RBA_IOEXTL9959_STOP_SEC_CODE_FAST
# include RBA_IOEXTL9959_MEMMAP_H
# endif

#endif


