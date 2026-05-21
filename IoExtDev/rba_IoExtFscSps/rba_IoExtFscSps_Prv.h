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

#ifndef RBA_IOEXTFSCSPS_PRV_H
#define RBA_IOEXTFSCSPS_PRV_H
/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "rba_IoExtFscSps.h"
#include "rba_IoExtFscSps_Cfg_SchM.h"

/*
 ***********************************************************************************************************************
 * Type definitions
 ***********************************************************************************************************************
 */

// Enumeration for the driver status
typedef enum
{
    RBA_IOEXTFSCSPS_STATE_POWER_ON      = 0, // State after power on
    RBA_IOEXTFSCSPS_STATE_INIT          = 1, // State after init
    RBA_IOEXTFSCSPS_STATE_INIEND        = 2, // State after iniend - driver is ready to run
    RBA_IOEXTFSCSPS_STATE_RUNNING       = 3, // State after after first call of the schedulled process
    RBA_IOEXTFSCSPS_STATE_RUNNING_ERROR = 4  // State after after first call of the schedulled process but error
} rba_IoExtFscSps_State_ten;

/*------------------------------------------------------------------------------------------------*/
/* Postbuild container                                                                            */
/*------------------------------------------------------------------------------------------------*/
typedef struct
{
    const rba_IoExtFscSps_DioFix_tst    * const Dio_cpcast;
    const rba_IoExtFscSps_PwmFix_tst    * const Pwm_cpcast;
    const rba_IoExtFscSps_DevFix_tst    * const Dev_cpcast;
    const rba_IoExtFscSps_GetVarFix_tst * const GetVar_cpcast;
    uint16                                      maxidxDio_u16;
    uint16                                      maxidxPwm_u16;
    uint16                                      maxidxDev_u16;
    uint16                                      maxidxGetVar_u16;
} rba_IoExtFscSps_PbFix_tst;


/*
 ***********************************************************************************************************************
 * Global variables
 ***********************************************************************************************************************
 */

#define  RBA_IOEXTFSCSPS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"
// Post build configuration data sets
extern const rba_IoExtFscSps_PbFix_tst   rba_IoExtFscSps_Pb_cast[];
#define  RBA_IOEXTFSCSPS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"

#define RBA_IOEXTFSCSPS_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"
// Post build pointer
extern const rba_IoExtFscSps_PbFix_tst * rba_IoExtFscSps_PbPtr_pcst;
#define RBA_IOEXTFSCSPS_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"

#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
extern Std_ReturnType rba_IoExtFscSps_DioSet_ViaBIT( rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                                     rba_IoSigDio_stSignal_ten  stSignal_en
                                                   );
extern Std_ReturnType rba_IoExtFscSps_DioSet_ViaDIO( rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                                     rba_IoSigDio_stSignal_ten  stSignal_en
                                                   );
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
extern Std_ReturnType rba_IoExtFscSps_PwmSetPeriodAndDuty_ViaPWM          (rba_IoSigPwm_idSignal_tu16    idSignal_u16,
                                                                           rba_IoSigPwm_tiPeriod_tu32    tiPeriod_u32,
                                                                           rba_IoSigPwm_ratDuty_tu16     ratDuty_u16);
extern Std_ReturnType rba_IoExtFscSps_PwmSetPeriodAndDutyImmediate_ViaPWM (rba_IoSigPwm_idSignal_tu16    idSignal_u16,
                                                                           rba_IoSigPwm_tiPeriod_tu32    tiPeriod_u32,
                                                                           rba_IoSigPwm_ratDuty_tu16     ratDuty_u16);
extern Std_ReturnType rba_IoExtFscSps_PwmSetDuty_ViaPWM                   (rba_IoSigPwm_idSignal_tu16    idSignal_u16,
                                                                           rba_IoSigPwm_ratDuty_tu16     ratDuty_u16);
extern Std_ReturnType rba_IoExtFscSps_PwmSetDutyImmediate_ViaPWM          (rba_IoSigPwm_idSignal_tu16    idSignal_u16,
                                                                           rba_IoSigPwm_ratDuty_tu16     ratDuty_u16);
extern Std_ReturnType rba_IoExtFscSps_PwmDisableNotification_ViaPWM       (rba_IoSigPwm_idSignal_tu16    idSignal_u16);
extern Std_ReturnType rba_IoExtFscSps_PwmEnableNotification_ViaPWM        (rba_IoSigPwm_idSignal_tu16    idSignal_u16,
                                                                           Pwm_EdgeNotificationType      Notification_en);
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/*********************************************************************************************************************
 *
 *
 *            GETVAR curr
 *            |
 *            |   PWM-diag current
 *            |   | PWM- diag testpulse
 *            |   | | PWM-diag get
 *            |   | | | PWM-disable notification
 *            |   | | | | PWM-enable notification
 *            |   | | | | | PWM-switch off
 *            |   | | | | | | PWM-set duty immediate
 *            |   | | | | | | | PWM-set duty
 *            |   | | | | | | | | PWM-set period and duty immediate
 *            |   | | | | | | | | | PWM-set period and duty
 *            |   | | | | | | | | | | PWM-get
 *            |   | | | | | | | | | | |
 *            |   | | | | | | | | | | |   DIO diag current
 *            |   | | | | | | | | | | |   | DIO diag testpulse
 *            |   | | | | | | | | | | |   | | DIO diag get
 *            |   | | | | | | | | | | |   | | | DIO-setdir
 *            |   | | | | | | | | | | |   | | | | DIO-switch-off
 *            |   | | | | | | | | | | |   | | | | | DIO-set
 *            |   | | | | | | | | | | |   | | | | | | DIO-get
 *            |   | | | | | | | | | | |   | | | | | | |
 *            |   | | | | | | | | | | |   | | | | | | |   RD-Stat-Reg(eval)
 *            |   | | | | | | | | | | |   | | | | | | |   | RD-Stat-Reg(during proc)
 *            |   | | | | | | | | | | |   | | | | | | |   | | WR-Ctrl-Reg (rval)
 *            |   | | | | | | | | | | |   | | | | | | |   | | | WR-Ctrl-Reg(during proc)
 *            |   | | | | | | | | | | |   | | | | | | |   | | | | Proc
 *            |   | | | | | | | | | | |   | | | | | | |   | | | | | IniEnd
 *            |   | | | | | | | | | | |   | | | | | | |   | | | | | | Init
 *            |   | | | | | | | | | | |   | | | | | | |   | | | | | | |
 *            V   V V V V V V V V V V V   V V V V V V V   V V V V V V V
 *     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *     |0|0|0| |x| | | | | | | | | | | |x| | | | | | | |0| | | | | | | |
 *     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *     |       |       |       |       |       |       |       |       |
 *     3130292827262524..          ..1615...        ..8 7 6 5 4 3 2 1 0
 *
 *********************************************************************************************************************
 */
#define RBA_IOEXTFSCSPS_START_SEC_VAR_CLEARED_32
#include "rba_IoExtFscSps_MemMap.h"
extern       uint32                                    rba_IoExtFscSps_Error_u32;
#define RBA_IOEXTFSCSPS_STOP_SEC_VAR_CLEARED_32
#include "rba_IoExtFscSps_MemMap.h"


#define RBA_IOEXTFSCSPS_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"
extern       rba_IoExtFscSps_State_ten                 rba_IoExtFscSps_State_en;
#define RBA_IOEXTFSCSPS_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"


/* -------------------------------------------------------------------------------------- */
/*  DIAGNOSIS CONTENT                                                                     */
/*       1 = diag data                                                                    */
/*     | |             | CHECKPATTERN  |            PAYLOAD            |                  */
/*     +-V-+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+                  */
/*     | 1 |   |   |   | 0 | 1 | 0 | 1 |OFF|FIN|OL |SCC|SCH|OL |SCC|SCH| buffStatReg_u16  */
/*     +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+                  */
/*     |   |<--stage-->|               |   |   |  tested   |  error    |                  */
/*     |   |   index   |               |                               |                  */
/*                                                                                        */
/* -------------------------------------------------------------------------------------- */
/* CURRENT CONTENT                                                                        */
/*       0 = sense data                                                                   */
/*     | |             | CHECKPATTERN  |            PAYLOAD            |                  */
/*     +-V-+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+                  */
/*     | 0 |   |   |   | 0 | 1 | 0 | 1 |   |   |   |   |   |   |   |   | buffStatReg_u16  */
/*     +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+                  */
/*     |   |<--Sense-->|               |<------------ADC result ------>|                  */
/*     |   |   index   |               |                                                  */
/*                                                                                        */
/* -------------------------------------------------------------------------------------- */
#define      RBA_IOEXTFSCSPS_STATUS_TYP_MSK            (0x8000u)
#define      RBA_IOEXTFSCSPS_STATUS_TYP_DIAG           RBA_IOEXTFSCSPS_STATUS_TYP_MSK
#define      RBA_IOEXTFSCSPS_STATUS_TYP_CURRENT        (0u)

#define      RBA_IOEXTFSCSPS_STATUS_IDX_MSK            (0x7000u)
#define      RBA_IOEXTFSCSPS_STATUS_IDX_POS            (12u)

#define      RBA_IOEXTFSCSPS_STATUS_CHECK_MSK          (0x0F00u)
#define      RBA_IOEXTFSCSPS_STATUS_CHECK_VAL          (0x0500u)

#define      RBA_IOEXTFSCSPS_STATUS_PAYLOAD_MSK        (0x00FFu)



/* -------------------------------------------------------------------------------------- */
/* Device errors                                                                          */
/*                                                                                        */
/*     +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+                  */
/*     | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |COM|SPI|                  */
/*     +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+                  */
/*                                                                                        */
/* no NEW flag required because the error bits are a live copy                            */
/* -------------------------------------------------------------------------------------- */
#define      RBA_IOEXTFSCSPS_DEV_DIAG_SPI_POS      (0u)
#define      RBA_IOEXTFSCSPS_DEV_DIAG_COM_POS      (1u)

#define      RBA_IOEXTFSCSPS_DEV_DIAG_SPI_MSK      (0x0001u)
#define      RBA_IOEXTFSCSPS_DEV_DIAG_COM_MSK      (0x0002u)
/* generated inverted bitmask - required to avoid MISRA warnings in code by using the ~ for invertion */
#define      RBA_IOEXTFSCSPS_DEV_DIAG_SPI_MSK_INV  (0xFFFEu)
#define      RBA_IOEXTFSCSPS_DEV_DIAG_COM_MSK_INV  (0xFFFDu)

/* -------------------------------------------------------------------------------------- */
/* Stage errors                                                                           */
/*     +---+---+---+---#---+---+---+---#---+---+---+---#---+---+---+---#                  */
/*     |NEW| 0 | 0 | 0 | 0 | 0 | 0 | 0 |OFF|FIN|OL |SCC|SCH|OL |SCC|SCH| DiagVal_u16      */
/*     +---+---+---+---#---+---+---+---#---+---+---+---#---+---+---+---#                  */
/*                                     |   |   |  tested   |   error   |                  */
/*                                                                                        */
/* -------------------------------------------------------------------------------------- */
#define      RBA_IOEXTFSCSPS_DIAG_ERR_SCH_POS      (0u)
#define      RBA_IOEXTFSCSPS_DIAG_ERR_SCC_POS      (1u)
#define      RBA_IOEXTFSCSPS_DIAG_ERR_OL_POS       (2u)
#define      RBA_IOEXTFSCSPS_DIAG_TST_SCH_POS      (3u)
#define      RBA_IOEXTFSCSPS_DIAG_TST_SCC_POS      (4u)
#define      RBA_IOEXTFSCSPS_DIAG_TST_OL_POS       (5u)
#define      RBA_IOEXTFSCSPS_DIAG_FIN_POS          (6u)
#define      RBA_IOEXTFSCSPS_DIAG_OFF_POS          (7u)
#define      RBA_IOEXTFSCSPS_DIAG_NEW_POS          (15u)

#define      RBA_IOEXTFSCSPS_DIAG_NEW_MSK          (0x8000u)
/* -------------------------------------------------------------------------------------- */
/*                                                                                        */
/*     +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+                  */
/*     |NEW| 0 | 0 | 0 | 0 | 0 | 0 | 0 |   |   |   |   |   |   |   |   | internal         */
/*     +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+                  */
/*                                     |<------------ADC result ------>|                  */
/*                                                                                        */
/* -------------------------------------------------------------------------------------- */
#define      RBA_IOEXTFSCSPS_CURR_RES_POS          (0u)
#define      RBA_IOEXTFSCSPS_CURR_NEW_POS          (15u)
#define      RBA_IOEXTFSCSPS_CURR_NEW_MSK          (0x8000u)

/* -------------------------------------------------------------------------------------- */
/*      updated since last call                                                           */
/*      | testimpulse since last call                                                     */
/*      | | 0 testimpulse running                                                         */
/*      | | : 0 testimpulse requested                                                     */
/*      | | : : 0 diag running(for tst verify)                                            */
/*      | | : : : 0 diag requested (for tst verify)                                       */
/*      | | : : : :                                                                       */
/*      | | : : : :   locked                                                              */
/*      | | : : : :   |     0 INFO central chip error flag                                */
/*      | | : : : :   |     : 0 INFO central chip overtemp. flag                          */
/*      | | : : : :   |     : :     SPI error (content error)                             */
/*      | | : : : :   |     : :     | COM error (communication error)                     */
/*      | | : : : :   |     : :     | |                                                   */
/*      | | : : : :   |     : :     | |     ## SCL only if part of HS-LS combination ##   */
/*      | | : : : :   |     : :     | |     ## SCL short circuit over load           ##   */
/*      | | : : : :   |     : :     | |     SCL tested flag                               */
/*      | | : : : :   |     : :     | |     | SCL error                                   */
/*      | | : : : :   |     : :     | |     | |                                           */
/*      | | : : : :   |     : :     | |     | | OL tested flag                            */
/*      | | : : : :   |     : :     | |     | | | 0 (OT tested flag)                      */
/*      | | : : : :   |     : :     | |     | | | | SCG tested flag                       */
/*      | | : : : :   |     : :     | |     | | | | | SCB tested flag                     */
/*      | | : : : :   |     : :     | |     | | | | | |         OL error                  */
/*      | | : : : :   |     : :     | |     | | | | | |         | 0 (OT error)            */
/*      | | : : : :   |     : :     | |     | | | | | |         | | SCG error             */
/*      | | : : : :   |     : :     | |     | | | | | |         | | | SCB error           */
/*      | | : : : :   |     : :     | |     | | | | | |         | | | |                   */
/*      V V V V V V   V     V V     V V     V V V V V V         V V V V                   */
/*     +=+=+-+-+-+-+-+=+-+-+-+-+-+-+-+-+-+-+-+-+=+-+=+=+-+-+-+-+=+-+=+=+                  */
/*     | | |0|0|0|0|0| |0|0|0|0|0|0| | |0|0|0|0| |0| | |0|0|0|0| |0| | |                  */
/*     +=+=+-+-+-+-+-+=+-+-+-+-+-+-+-+-+-+-+-+-+=+-+=+=+-+-+-+-+=+-+=+=+                  */
/*     |       |       |       |       |       |       |       |       |                  */
/* -------------------------------------------------------------------------------------- */
#define      RBA_IOEXTFSCSPS_DIAGPS_ERR_SCB_POS    (0u)
#define      RBA_IOEXTFSCSPS_DIAGPS_ERR_SCG_POS    (1u)
#define      RBA_IOEXTFSCSPS_DIAGPS_ERR_OL_POS     (3u)
#define      RBA_IOEXTFSCSPS_DIAGPS_TF_SCB_POS     (8u)
#define      RBA_IOEXTFSCSPS_DIAGPS_TF_SCG_POS     (9u)
#define      RBA_IOEXTFSCSPS_DIAGPS_TF_OL_POS      (11u)
// SCL short circuit over load is only possible f the stage is part of a HS-LS combination
#define      RBA_IOEXTFSCSPS_DIAGPS_ERR_SCL_POS    (12u)
#define      RBA_IOEXTFSCSPS_DIAGPS_TF_SCL_POS     (13u)
#define      RBA_IOEXTFSCSPS_DIAGPS_COM_POS        (16u)
#define      RBA_IOEXTFSCSPS_DIAGPS_SPI_POS        (17u)
#define      RBA_IOEXTFSCSPS_DIAGPS_OFF_POS        (24u)
#define      RBA_IOEXTFSCSPS_DIAGPS_TST_FIN_POS    (30u)
#define      RBA_IOEXTFSCSPS_DIAGPS_NEW_POS        (31u)

/*
 ***************************************************************************************************
 * rba_IoExtFscSps_SetCommonError
 *
 * Set the given bit position under interrupt suspend
 * call the DET   -> extern FUNC(Std_ReturnType, DET_CODE) Det_ReportError(uint16 ModuleId,
 *                                                                         uint8 InstanceId,
 *                                                                         uint8 ApiId,
 *                                                                         uint8 ErrorId);
 * \param           ApiId_u8    api id where the error occurs
 * \param           ErrId_u8    err id of the error
 *
 * \return          void
 *
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_IoExtFscSps_SetCommonError( uint8 ApiId_u8, uint8 ErrId_u8 )
{
    /* Set the given bit position under interrupt suspend */
    SchM_Enter_rba_IoExtFscSps_Error();
    rba_IoExtFscSps_Error_u32 |= (uint32)(1 << ErrId_u8);
    SchM_Exit_rba_IoExtFscSps_Error();

    #if ( RBA_IOEXTFSCSRV_CFG_DEV_ERROR_DETECT == STD_ON )
    /* call the DET */
    /* return code is not evaluated because the interface return always E_OK */
    (void) Det_ReportError( RBA_IOEXTFSCSPS_MODULE_ID,
                            RBA_IOEXTFSCSPS_INSTANCE_ID,
                            ApiId_u8,
                            ErrId_u8 );
    #endif
}

// Include protection
#endif
