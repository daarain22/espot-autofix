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

/*!
 * \rba_comp rba_IoSigIfAdapt
 *  @{
 */

/*****************************************************************************************************************/
/* Includes                                                                                                      */
/*****************************************************************************************************************/

#include "rba_IoSigIfAdapt_PwmIn.h"

#include "Bfx.h"
#if (!defined(BFX_AR_RELEASE_MAJOR_VERSION) ||                                                                        \
             (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(BFX_AR_RELEASE_MINOR_VERSION) ||                                                                        \
             (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Mfx.h"
#if (!defined(MFX_AR_RELEASE_MAJOR_VERSION) ||                                                                        \
             (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MFX_AR_RELEASE_MINOR_VERSION) ||                                                                        \
             (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Efx.h"
#if (!defined(EFX_AR_RELEASE_MAJOR_VERSION) ||                                                                        \
             (EFX_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(EFX_AR_RELEASE_MINOR_VERSION) ||                                                                        \
             (EFX_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Mcu.h"
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) ||                                                                        \
             (MCU_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) ||                                                                        \
             (MCU_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif


/*****************************************************************************************************************/
/* Defines/Macros                                                                                                */
/*****************************************************************************************************************/

#define  RBA_IOSIGIFADAPT_ICUMOK_NOSYNC_IDX                 (0u)
#define  RBA_IOSIGIFADAPT_ICUMOK_TOUT_IDX                   (1u)
#define  RBA_IOSIGIFADAPT_ICUMOK_SCANOK_IDX                 (2u)
#define  RBA_IOSIGIFADAPT_ICUMOK_NOSCAN_IDX                 (3u)


/* Maximum number of ticks, hard coded because MOK functionality always run on clock2                            */
#define RBA_IOSIGIFADAPT_ICUMOK_MAX_TICKS                   (0xFFFFFFu)

#define rba_IoSigIfAdapt_CalcDiff24(tim1, tim2)             (((tim1) - (tim2)) & 0x00FFFFFFuL)

#if (RBA_IOSIGIFADAPT_ICUMOK_CFG_ACTIVE == STD_ON)

#include "rba_IoSigIfAdapt_Cfg_SchM.h"

/*****************************************************************************************************************/
/* Code                                                                                                          */
/*****************************************************************************************************************/

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H


/**
 ***************************************************************************************************
 * \brief   rba_IoSigIfAdapt_IcuMok_GetMok - Get MOK signal:
 *                - evaluate buffer containing captured the timestamp of each signal edge
 *                - detection of timeout, bad signal and out of sync
 *                - handling of different MOK signal types
 *
 * \param [in]      idxSig_u16      The signal name / id which is specified at configuration time
 * \param [in]      dCalib_cpcst      Pointer to calibration data provided by the user
 * \param [out]     xResult_cpst      Pointer to result structure provided by the user
 *                                  Will be updated with result (Period, high time, error information)
 *
 * \retval          E_OK            No error occured
 * \retval          E_NOT_OK        Error occured, e.g. function called with invalid parameters
 ***************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_IcuMok_GetMok(
        uint16 idxSig_u16,
        CONSTP2CONST(rba_IoSigIfAdapt_IcuMok_Calib_tst, AUTOMATIC, RBA_IOSIGIFADAPT_APPL_CONST) dCalib_cpcst,
        CONSTP2VAR(rba_IoSigIfAdapt_IcuMok_Result_tst, AUTOMATIC, RBA_IOSIGIFADAPT_APPL_DATA) xResult_cpst
    )
{
#if (RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK > 0)
    /* Variables without initialization                                                                          */
    uint8 idxLatest_u8;
    sint8 idxArr1_s8;
    sint8 idxArr2_s8;
    uint16 idxArr0_u16;
    uint32 tiOpstStmp_au32[RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE];
    uint32 tiMokStmp_au32[RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE];
    uint32 tiNoSyncStmp_au32[RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE];
    uint32 cntrUpdt_u32;
    rba_IoSigIfAdapt_IcuMok_Sig_t xSig_ps;

    /* Vaiables with initialization                                                                              */
    boolean swtScanOk_b = FALSE;
    uint8 pinState_u8 = 0;
    uint8_least cntrScan_qu8 = 0;
    Std_ReturnType retVal_u8 = E_OK;

    if(idxSig_u16 < ((uint16) RBA_IOSIGIFADAPT_ICUMOK_SIGNAL_MAX))
    {

        /* Get pointer to configuration array                                                                    */
        xSig_ps = &rba_IoSigIfAdapt_IcuMok_CfgData_cast[idxSig_u16];

        /* Read and store the state of the port pin; erase stSignal                                              */
        /* Note: In MEDC17 the direct pin level was read - now the internal state is read because port           */
        /*       configuration does not allow a Icu and Dio signal on one pin                                    */
        (void) rba_IoSigIcu_GetChannelLevel(xSig_ps->numIcuSig_u16, &pinState_u8);
        Bfx_ShiftBitLt_u8u8(&pinState_u8, RBA_IOSIGIFADAPT_ICUMOK_PINSTATE_POS);
        xResult_cpst->stSignal_u8 = pinState_u8;

        /* Switch evaluation method based on the different selectable MOK types                                  */
        switch(xSig_ps->xBuffXt_pst->swtMokType_en)
        {
            /* Buffer scan for signal configured as OPS+T                                                        */
            case RBA_IOSIGIFADAPT_ICUMOK_OPST:
            {
                uint32 tiPer_u32;
                uint32 tiPls_u32;

                /* Check status of service routine, check number of received edges                               */
                if((xSig_ps->xBuffXt_pst->stMokCbk_en != RBA_IOSIGIFADAPT_ICUMOK_CBK_RUN) ||
                   (xSig_ps->xBuffXt_pst->tiEdgeStmp_au32[RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u] >
                    RBA_IOSIGIFADAPT_ICUMOK_MAX_TICKS))
                {
                    /* OPST is not synchronised yet                                                              */
                    Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_OUTOFSYNC_POS);

                    /* Check for timeout                                                                         */
                    /* MR12 RULE 10.8 VIOLATION: Cast and normation necessary to match Mx17 behaviour            */
                    if(Mfx_Abs_s32_u32((sint32)(Mcu_Rb_GetSysTicks() - xSig_ps->xBuffXt_pst->tiSysStmp_u32)) >
                                                MCU_RB_US_TO_TICKS(dCalib_cpcst->tiTimeoutSig_C))
                    {
                        /* Set timeout flag                                                                      */
                        Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_TIMEOUT_POS);
                    }

                    xSig_ps->xBuffXt_pst->cntrDbg_au8[RBA_IOSIGIFADAPT_ICUMOK_NOSYNC_IDX]++;
                }

                /* Check for timeout after dCalib_cpcst.tiTimeoutSig_C                                           */
                /* Calculate absolute difference to consider meanwhile buffer updates                            */
                /* In this case the substraction result may get negative                                         */
                /* MR12 RULE 10.8 VIOLATION: Cast and normation necessary to match Mx17 behaviour                */
                else if(Mfx_Abs_s32_u32((sint32)(Mcu_Rb_GetSysTicks() - xSig_ps->xBuffXt_pst->tiSysStmp_u32)) >
                                                 MCU_RB_US_TO_TICKS(dCalib_cpcst->tiTimeoutSig_C))
                {
                    /* No recent OPS+T signal edge received, set timeout flag re-initialise ISR                  */
                    /* hope for new signal edges                                                                 */
                    Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_TIMEOUT_POS);

                    /* Call disable and enable function, this will restart statemachine                          */
                    (void) rba_IoSigIfAdapt_IcuMok_Disable(idxSig_u16);
                    (void) rba_IoSigIfAdapt_IcuMok_Enable(idxSig_u16, RBA_IOSIGIFADAPT_ICUMOK_OPST);

                    xSig_ps->xBuffXt_pst->cntrDbg_au8[RBA_IOSIGIFADAPT_ICUMOK_TOUT_IDX]++;
                }
                /* No error, evaluate signal                                                                     */
                else
                {
                    uint32 tiDistMin_u32;
                    uint32 tiDistMax_u32;
                    uint8_least i_qu8 = 0;

                    /* Lock interrupts to avoid buffer update while copying                                      */
                    SchM_Enter_rba_IoSigIfAdapt_CopyBuffer();

                    do
                    {
                        tiOpstStmp_au32[i_qu8] = xSig_ps->xBuffXt_pst->tiEdgeStmp_au32[i_qu8];
                        i_qu8++;
                    }
                    while(i_qu8 < (RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE));

                    /* Get current edge counter and array index (-> starting point for frame scan)               */
                    (void) rba_IoSigIcu_GetTimestampIndex(xSig_ps->numIcuSig_u16, &idxArr0_u16);

                    /* Unlock interrupts, work on local buffer copy                                              */
                    SchM_Exit_rba_IoSigIfAdapt_CopyBuffer();

                    if(idxArr0_u16 == 0)
                    {
                        idxArr0_u16 = RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u;
                    }
                    else
                    {
                        idxArr0_u16--;
                    }

                    /* Calculate minimum and maximum deviation of first cycle based on calib data                */
                    /* MR12 RULE 10.8 VIOLATION: Cast and normation necessary to match Mx17 behaviour            */
                    /* IGNORE RULE 4119, 4395: Cast and normation necessary to match Mx17 behaviour              */
                    tiDistMin_u32 = (uint32)((float32)dCalib_cpcst->tiTimeoutPer_C * RBA_IOSIGIFADAPT_ICUMOK_OPST_PERMIN_US_F);
                    /* MR12 RULE 10.8 VIOLATION: Cast and normation necessary to match Mx17 behaviour            */
                    /* IGNORE RULE 4119, 4395: Cast and normation necessary to match Mx17 behaviour              */
                    tiDistMax_u32 = (uint32)((float32)dCalib_cpcst->tiTimeoutPer_C * RBA_IOSIGIFADAPT_ICUMOK_OPST_PERMAX_US_F);

                    /* Scan array beginning with next even array index number (0=>2, 1=>2, 2=>4, 3=>4, ...)      */
                    Bfx_ShiftBitRt_u16u8(&idxArr0_u16, 1u); /* Remove LSB                                        */
                    Bfx_ShiftBitLt_u16u8(&idxArr0_u16, 1u); /* Remove LSB                                        */
                    idxArr1_s8 = (sint8)idxArr0_u16 + 2;
                    idxArr2_s8 = idxArr1_s8 + 2;

                    /* Start scanning                                                                            */
                    /* Maximum number of loops is three:                                                         */
                    /* - whole buffer size is 12                                                                 */
                    /* - frame length is seven signal timestamps in total                                        */
                    do
                    {
                        uint32 tiDist_u32;
                        uint32 tiTmp_u32;

                        /* Search through array for the significant OPS+T marker:                                */
                        /* The first cycle perios is ~ 1 ms                                                      */

                        /* Wrapp arrays if index exeeds buffer size                                              */
                        if(idxArr1_s8 >= (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE)
                        {
                            idxArr1_s8 -= (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE;
                        }
                        if(idxArr2_s8 >= (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE)
                        {
                            idxArr2_s8 -= (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE;
                        }

                        /* Calculate distance between two rising edges                                           */
                        tiDist_u32 = rba_IoSigIfAdapt_CalcDiff24(tiOpstStmp_au32[idxArr2_s8],
                                                                 tiOpstStmp_au32[idxArr1_s8]);

                        (void) rba_IoSigIcu_TicksToUs(xSig_ps->numIcuSig_u16, tiDist_u32, &tiTmp_u32);
                        if(Efx_IntervalClosed_u32_u8(tiDistMin_u32,
                                                     tiTmp_u32,
                                                     tiDistMax_u32))
                        {
                            /* Initial cycle period found, exit scan loop and do the calculation                 */
                            /* idxArr1_s8 and idxArr2_s8 are used for pulse timing calculation below             */
                            swtScanOk_b = TRUE;
                            break;
                        }
                        else
                        {
                            /* Raise scan counters, overflow adaption if array size is reached                   */
                            /* is done at start of loop                                                          */
                            idxArr1_s8 += 2;
                            idxArr2_s8 += 2;
                        }
                        cntrScan_qu8++;
                    }
                    while(cntrScan_qu8 < 3u);

                    /* Check if scan was successful                                                              */
                    if(swtScanOk_b != FALSE)
                    {
                        uint8_least j_qu8;
                        for(j_qu8 = 0u; j_qu8 < 3u; j_qu8++)
                        {
                            /* Calculate pulse / period duration pair                                            */
                            tiPer_u32 = rba_IoSigIfAdapt_CalcDiff24(tiOpstStmp_au32[idxArr2_s8],
                                                                    tiOpstStmp_au32[idxArr1_s8]);
                            tiPls_u32 = rba_IoSigIfAdapt_CalcDiff24(tiOpstStmp_au32[idxArr1_s8 + 1],
                                                                    tiOpstStmp_au32[idxArr1_s8]);

                            /* Insert calculated values into return array at corresponding position              */

                            (void) rba_IoSigIcu_TicksToUs(xSig_ps->numIcuSig_u16,
                                                          tiPer_u32, &xResult_cpst->tiPeriod_u32[j_qu8]);
                            (void) rba_IoSigIcu_TicksToUs(xSig_ps->numIcuSig_u16,
                                                          tiPls_u32, &xResult_cpst->tiHigh_u32[j_qu8]);

                            /* Raise array counters (limit to array size)                                        */
                            idxArr1_s8 += 2;
                            idxArr2_s8 += 2;

                            /* Wrapp arrays if index exeeds buffer size                                          */
                            if(idxArr1_s8 >= (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE)
                            {
                                idxArr1_s8 -= (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE;
                            }
                            if(idxArr2_s8 >= (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE)
                            {
                                idxArr2_s8 -= (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE;
                            }
                        }

                        /* Set new data flag always if a valid frame has been found                              */
                        Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_NEWDATA_POS);

                        xSig_ps->xBuffXt_pst->cntrDbg_au8[RBA_IOSIGIFADAPT_ICUMOK_SCANOK_IDX]++;
                    }
                    else
                    {
                        /* No valid OPS+T data found inside buffer                                               */
                        Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_BADSIGNAL_POS);

                        xSig_ps->xBuffXt_pst->cntrDbg_au8[RBA_IOSIGIFADAPT_ICUMOK_NOSCAN_IDX]++;
                    }
                }
                /* Return number of received edges                                                               */
                xResult_cpst->ctSequence_u8 = (uint8)(xSig_ps->xBuffXt_pst->cntrUpdt_u32);
            }
            break;

            /* Buffer scan for signal configured as MOK/OENS or QLT                                              */
            case RBA_IOSIGIFADAPT_ICUMOK_OENS:
            case RBA_IOSIGIFADAPT_ICUMOK_OENSDGNS:
            case RBA_IOSIGIFADAPT_ICUMOK_QLT:
            {
                uint32 tiPer_u32;
                uint32 tiPls_u32;

                /* Store update counter local for later use                                                      */
                cntrUpdt_u32 = xSig_ps->xBuffXt_pst->cntrUpdt_u32;

                /* Check status of service routine, check number of received edges                               */
                if((xSig_ps->xBuffXt_pst->stMokCbk_en != RBA_IOSIGIFADAPT_ICUMOK_CBK_RUN) ||
                   (xSig_ps->xBuffXt_pst->tiEdgeStmp_au32[RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u] >
                    RBA_IOSIGIFADAPT_ICUMOK_MAX_TICKS))
                {
                    /* MOK is not synchronised yet                                                               */
                    Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_OUTOFSYNC_POS);
                    Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_TIMEOUT_POS);

                    /* Special handling for Hella sensor begin                                                   */
                    if(xSig_ps->xBuffXt_pst->swtMokType_en == RBA_IOSIGIFADAPT_ICUMOK_OENSDGNS)
                    {
                        Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_WAITING_POS);
                    }
                    /* Special handling for Hella sensor end                                                     */

                    xSig_ps->xBuffXt_pst->cntrDbg_au8[RBA_IOSIGIFADAPT_ICUMOK_NOSYNC_IDX]++;
                }
                /* Check for timeout after dCalib_cpcst.tiTimeoutSig_C                                           */
                /* Calculate absolute difference to consider meanwhile buffer updates                            */
                /* In this case the substraction result may get negative                                         */
                /* MR12 RULE 10.8 VIOLATION: Cast and normation necessary to match Mx17 behaviour                */
                else if(Mfx_Abs_s32_u32((sint32)(Mcu_Rb_GetSysTicks() - xSig_ps->xBuffXt_pst->tiSysStmp_u32)) >
                                                 MCU_RB_MS_TO_TICKS(dCalib_cpcst->tiTimeoutSig_C))
                {
                    /* No recent OPS+T signal edge received                                                      */
                    /* Set timoeut flag, re-initialise MOK_CBK and hope for new signal edges                     */
                    Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_TIMEOUT_POS);

                    /* Disable sensor to reenable it later => restart                                            */
                    (void) rba_IoSigIfAdapt_IcuMok_Disable(idxSig_u16);

                    /* Special handling for Hella sensor begin                                                   */
                    /* Call ini function, this will restart MOK CBK                                              */
                    if(xSig_ps->xBuffXt_pst->swtMokType_en == RBA_IOSIGIFADAPT_ICUMOK_OENSDGNS)
                    {
                        (void) rba_IoSigIfAdapt_IcuMok_Enable(idxSig_u16, RBA_IOSIGIFADAPT_ICUMOK_OENSDGNS);
                    }
                    /* Call ini function, this will restart MOK CBK                                              */
                    else if(xSig_ps->xBuffXt_pst->swtMokType_en == RBA_IOSIGIFADAPT_ICUMOK_QLT)
                    {
                        (void) rba_IoSigIfAdapt_IcuMok_Enable(idxSig_u16, RBA_IOSIGIFADAPT_ICUMOK_QLT);
                    }
                    /* Special handling for Hella sensor end                                                     */
                    else
                    {
                        (void) rba_IoSigIfAdapt_IcuMok_Enable(idxSig_u16, RBA_IOSIGIFADAPT_ICUMOK_OENS);
                    }

                    xSig_ps->xBuffXt_pst->cntrDbg_au8[RBA_IOSIGIFADAPT_ICUMOK_TOUT_IDX]++;
                }
                else
                {
                    uint8_least i_qu8 = 0;

                    /* Lock interrupts to avoid buffer update while copying                                      */
                    SchM_Enter_rba_IoSigIfAdapt_CopyBuffer();

                    do
                    {
                        tiMokStmp_au32[i_qu8] = xSig_ps->xBuffXt_pst->tiEdgeStmp_au32[i_qu8];
                        i_qu8++;
                    }
                    while ( i_qu8 < (RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE));

                    /* Get array index (starting point for frame scan                                            */
                    (void) rba_IoSigIcu_GetTimestampIndex(xSig_ps->numIcuSig_u16, &idxArr0_u16);

                    /* Unlock interrupts, work on local copy of buffer                                           */
                    SchM_Exit_rba_IoSigIfAdapt_CopyBuffer();

                    if(idxArr0_u16 == 0)
                    {
                        idxArr0_u16 = RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u;
                    }
                    else
                    {
                        idxArr0_u16--;
                    }

                    idxLatest_u8 = (uint8)idxArr0_u16;

                    /* Scan array begining with previous arra index number (0=>0, 1=>0, 2=>2, 3=>2, ...)         */
                    Bfx_ShiftBitRt_u16u8(&idxArr0_u16, 1u); /* Remove LSB                                        */
                    Bfx_ShiftBitLt_u16u8(&idxArr0_u16, 1u); /* Remove LSB                                        */
                    idxArr2_s8 = (sint8)idxArr0_u16;
                    idxArr1_s8 = idxArr2_s8 - 2;

                    /* Start scanning, scan backwars for pause                                                   */
                    /* Maximum number of loops is three as:                                                      */
                    /* - whole buffer size is 12                                                                 */
                    /* - frame lenght is seven signal timestamps in total                                        */

                    cntrScan_qu8 = 0;
                    do
                    {
                        uint32 tiDist_u32;
                        uint32 tiTmp_u32;
                        /* Search through array for the significant OENS marker:                                 */
                        /* The first cycle perios is ~ 1 ms                                                      */

                        /* Take care of array size                                                               */
                        if(idxArr1_s8 < 0)
                        {
                            idxArr1_s8 += (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE;
                        }
                        if(idxArr2_s8 < 0)
                        {
                            idxArr2_s8 += (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE;
                        }

                        /* Calculate distance between two rising edges                                           */
                        tiDist_u32 = rba_IoSigIfAdapt_CalcDiff24(tiMokStmp_au32[idxArr2_s8],
                                                                        tiMokStmp_au32[idxArr1_s8]);

                        /* Special handling for Hella sensor begin                                               */
                        if(xSig_ps->xBuffXt_pst->swtMokType_en == RBA_IOSIGIFADAPT_ICUMOK_OENSDGNS)
                        {
                            /* Check if it is the SCWE signal!                                                   */
                            /* If so, I have to fail the scanning! (Imlementation as in MEDC17)                  */

                            uint32 deltaHigh_u32;
                            uint32 deltaLow_u32;
                            uint8  idxLatestLocal_u8;

                            uint32 tInitMin_u32;
                            uint32 tInitMax_u32;
                            uint32 tErrMin_u32;
                            uint32 tErrMax_u32;

                            /* Important: idxLatest_u8 must not be modified by this stuff here!                  */
                            idxLatestLocal_u8 = idxLatest_u8;

                            /* Find a complete low + high period:                                                */
                            /* => Scan for the newest falling edge (end of high period)                          */
                            /*    falling edge => odd index                                                      */
                            if((idxLatestLocal_u8 & 0x01u) == 0x00u)
                            {
                                /* The newest index is even (rising edge) => decrement!                          */
                                if(idxLatestLocal_u8 == 0)
                                {
                                    idxLatestLocal_u8 = RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u;
                                }
                                else
                                {
                                    idxLatestLocal_u8--;
                                }
                            }

                            /* Calculate the time when the wave was high                                         */
                            deltaHigh_u32 = tiMokStmp_au32[idxLatestLocal_u8]; /* Falling edge                   */
                            if(idxLatestLocal_u8 == 0)
                            {
                                idxLatestLocal_u8 = RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u;
                            }
                            else
                            {
                                idxLatestLocal_u8--;
                            }
                            deltaHigh_u32 = rba_IoSigIfAdapt_CalcDiff24(deltaHigh_u32,
                                                                        tiMokStmp_au32[idxLatestLocal_u8]);

                            /* Calculate the time when the wave was low                                          */
                            deltaLow_u32 = tiMokStmp_au32[idxLatestLocal_u8]; /* Rising edge                     */
                            if(idxLatestLocal_u8 == 0)
                            {
                                idxLatestLocal_u8 = RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u;
                            }
                            else
                            {
                                idxLatestLocal_u8--;
                            }
                            deltaLow_u32 = rba_IoSigIfAdapt_CalcDiff24(deltaLow_u32,
                                                                       tiMokStmp_au32[idxLatestLocal_u8]);

                            (void) rba_IoSigIcu_UsToTicks(xSig_ps->numIcuSig_u16, rba_IoSigIfAdapt_IcuMok_Cfg_TinitMin_cu32, &tInitMin_u32);
                            (void) rba_IoSigIcu_UsToTicks(xSig_ps->numIcuSig_u16, rba_IoSigIfAdapt_IcuMok_Cfg_TinitMax_cu32, &tInitMax_u32);
                            (void) rba_IoSigIcu_UsToTicks(xSig_ps->numIcuSig_u16, rba_IoSigIfAdapt_IcuMok_Cfg_TerrMin_cu32, &tErrMin_u32);
                            (void) rba_IoSigIcu_UsToTicks(xSig_ps->numIcuSig_u16, rba_IoSigIfAdapt_IcuMok_Cfg_TerrMax_cu32, &tErrMax_u32);
                            /* Check if the high period matches with diagnosis waveforms:                        */
                            if((deltaHigh_u32 >= tErrMin_u32) &&
                               (deltaHigh_u32 <= tErrMax_u32) &&
                               (deltaLow_u32 >= tInitMin_u32) &&
                               (deltaLow_u32 <= tInitMax_u32))
                            {
                                /* Valid "Sensor checksum & watchdog error" signal found => break scan           */
                                swtScanOk_b = FALSE;
                                break;
                            }
                        }
                        /* Special handling for Hella sensor end                                                 */

                        /* Match condition: (1st/2nd cycle period) <= (cycle period) <= (frame length)           */
                        (void) rba_IoSigIcu_TicksToUs(xSig_ps->numIcuSig_u16, tiDist_u32, &tiTmp_u32);
                        /* Note: Multiplication with 1000 is for conversion from milliseconds to microseconds    */
                        if(Efx_IntervalClosed_u32_u8(Mfx_Mul_u32u32_u32(dCalib_cpcst->tiTimeoutPer_C, 1000uL),
                                                     tiTmp_u32,
                                                     Mfx_Mul_u32u32_u32(dCalib_cpcst->tiTimeoutSig_C, 1000uL)) != FALSE)
                        {
                            /* Initial cycle period found, exit scan loop and do the calculation                 */
                            /* idxArr1_s8 and idxArr2_s8 are used for pulse timing calculation below             */
                            swtScanOk_b = TRUE;
                            /* MISRA RULE 14.6 VIOLATION: Second break for Hella MOK means easier implementation */
                            /* MR12 RULE 15.4 VIOLATION: Second break for Hella MOK means easier implementation  */
                            break;
                        }
                        else
                        {
                            /* Decrement scan counters, overflow adaption if array size is reached               */
                            /* is done at start of loop                                                          */
                            idxArr1_s8 -= 2;
                            idxArr2_s8 -= 2;
                        }
                        cntrScan_qu8++;
                    }
                    while(cntrScan_qu8 < 3u);

                    /* Check if scan was successful                                                              */
                    if(swtScanOk_b != FALSE)
                    {
                        /* Calculate pulse and period durations and fill return array                            */
                        uint8_least j_qu8;
                        uint32 tiTmpPer_u32;

                        j_qu8 = 3;
                        do
                        {
                            j_qu8--;
                            /* Calculate pulse / perido duration pair                                            */
                            tiPer_u32 = rba_IoSigIfAdapt_CalcDiff24(tiMokStmp_au32[idxArr2_s8],
                                                                           tiMokStmp_au32[idxArr1_s8]);
                            tiPls_u32 = rba_IoSigIfAdapt_CalcDiff24(tiMokStmp_au32[idxArr1_s8 +1 ],
                                                                           tiMokStmp_au32[idxArr1_s8]);

                            /* Enter calculated values into return array at matching positon                     */
                            (void) rba_IoSigIcu_TicksToUs(xSig_ps->numIcuSig_u16,
                                                          tiPer_u32, &xResult_cpst->tiPeriod_u32[j_qu8]);
                            (void) rba_IoSigIcu_TicksToUs(xSig_ps->numIcuSig_u16,
                                                          tiPls_u32, &xResult_cpst->tiHigh_u32[j_qu8]);

                            /* Decrement array counters                                                          */
                            idxArr1_s8 -= 2;
                            idxArr2_s8 -= 2;

                            /* Take care of array size                                                           */
                            if(idxArr1_s8 < 0)
                            {
                                idxArr1_s8 += (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE;
                            }
                            if(idxArr2_s8 < 0)
                            {
                                idxArr2_s8 += (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE;
                            }
                        }
                        while (j_qu8 > 0u);
                        /* Signal checks legacy from old MOK implementation                                      */
                        /* On error, set bad signal flag, check first cycle period                               */
                        /* Note: Multiplication with 1000 is for conversion from milliseconds to microseconds    */
                        (void) rba_IoSigIcu_UsToTicks(xSig_ps->numIcuSig_u16,
                                                      Mfx_Mul_u32u32_u32(dCalib_cpcst->tiTimeoutPer_C, 1000uL),
                                                      &tiTmpPer_u32);


                        if((xResult_cpst->tiPeriod_u32[0] > tiTmpPer_u32) ||
                           (xResult_cpst->tiPeriod_u32[1] > tiTmpPer_u32) ||
                           ((xResult_cpst->tiPeriod_u32[0] + xResult_cpst->tiPeriod_u32[1] +
                            /* MR12 RULE 13.5 VIOLATION: Side effects okay here, one frame violation is enough   */
                             xResult_cpst->tiPeriod_u32[2]) > Mfx_Mul_u32u32_u32(dCalib_cpcst->tiTimeoutSig_C, 1000uL)))
                        {
                            /* Violation of frame format                                                         */
                            Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_BADSIGNAL_POS);
                        }

                        xSig_ps->xBuffXt_pst->cntrDbg_au8[RBA_IOSIGIFADAPT_ICUMOK_SCANOK_IDX]++;
                    }
                    else
                    {
                        /* Special handling for Hella sensor begin                                               */
                        if(xSig_ps->xBuffXt_pst->swtMokType_en == RBA_IOSIGIFADAPT_ICUMOK_OENSDGNS)
                        {
                            /* Detect special diagnosis waveforms of the Hella MOK                               */
                            /* There are:                                                                        */
                            /* - "Sensor Temperature Plausibility Error":                                        */
                            /* low:  RBA_IOSIGIFADAPT_ICUMOK_CFG_TERR                                            */
                            /* high: RBA_IOSIGIFADAPT_ICUMOK_CFG_TEER                                            */
                            /* - "Sensor Checksum & Watchdog Error":                                             */
                            /* low:  RBA_IOSIGIFADAPT_ICUMOK_CFG_TINIT                                           */
                            /* high: RBA_IOSIGIFADAPT_ICUMOK_CFG_TEER                                            */

                            uint32 deltaHigh_u32;
                            uint32 deltaLow_u32;

                            uint32 tInitMin_u32;
                            uint32 tInitMax_u32;
                            uint32 tErrMin_u32;
                            uint32 tErrMax_u32;

                            /* Find complete low + high period:                                                  */
                            /* => scan for the newest falling edge (end of high period)                          */
                            /* Falling edge => odd index                                                         */
                            if((idxLatest_u8 & 0x01u) == 0x00u)
                            {
                                /* The newest index is even (rising edge) => decrement!                          */
                                if(idxLatest_u8 == 0u)
                                {
                                    idxLatest_u8 = RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u;
                                }
                                else
                                {
                                    idxLatest_u8--;
                                }
                            }

                            /* Calculate the time when the wave was high                                         */
                            deltaHigh_u32 = tiMokStmp_au32[idxLatest_u8]; /* Falling edge                        */
                            if(idxLatest_u8 == 0u)
                            {
                                idxLatest_u8 = RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u;
                            }
                            else
                            {
                                idxLatest_u8--;
                            }
                            deltaHigh_u32 = rba_IoSigIfAdapt_CalcDiff24(deltaHigh_u32,
                                                                        tiMokStmp_au32[idxLatest_u8]);

                            /* Calculate the time when the wave was low                                          */
                            deltaLow_u32 = tiMokStmp_au32[idxLatest_u8]; /* Rising edge                          */
                            if(idxLatest_u8 == 0u)
                            {
                                idxLatest_u8 = RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u;
                            }
                            else
                            {
                                idxLatest_u8--;
                            }
                            deltaLow_u32 = rba_IoSigIfAdapt_CalcDiff24(deltaLow_u32,
                                                                       tiMokStmp_au32[idxLatest_u8]);

                            (void) rba_IoSigIcu_UsToTicks(xSig_ps->numIcuSig_u16, rba_IoSigIfAdapt_IcuMok_Cfg_TinitMin_cu32, &tInitMin_u32);
                            (void) rba_IoSigIcu_UsToTicks(xSig_ps->numIcuSig_u16, rba_IoSigIfAdapt_IcuMok_Cfg_TinitMax_cu32, &tInitMax_u32);
                            (void) rba_IoSigIcu_UsToTicks(xSig_ps->numIcuSig_u16, rba_IoSigIfAdapt_IcuMok_Cfg_TerrMin_cu32, &tErrMin_u32);
                            (void) rba_IoSigIcu_UsToTicks(xSig_ps->numIcuSig_u16, rba_IoSigIfAdapt_IcuMok_Cfg_TerrMax_cu32, &tErrMax_u32);

                            /* Check if the high period matches with  diagnosis waveforms                        */
                            if((deltaHigh_u32 >= tErrMin_u32) &&
                               (deltaHigh_u32 <= tErrMax_u32))
                            {
                                /* The high period has matched                                                   */
                                /* => now diffenciate the waveforms                                              */
                                if((deltaLow_u32 >= tErrMin_u32) &&
                                   (deltaLow_u32 <= tErrMax_u32))
                                {
                                    /* Valid "Sensor temperature plausibility error" signal                      */
                                    Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_STPE_POS);
                                }
                                else if((deltaLow_u32 >= tInitMin_u32) &&
                                        (deltaLow_u32 <= tInitMax_u32))
                                {
                                    /* Valid "Sensor checksum & watchdog error" signal                           */
                                    Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_SCWE_POS);
                                }
                                else
                                {
                                    /* High period is ok, but low period unknown => bad signal!                  */
                                    Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_BADSIGNAL_POS);

                                    xSig_ps->xBuffXt_pst->cntrDbg_au8[RBA_IOSIGIFADAPT_ICUMOK_NOSCAN_IDX]++;
                                }
                            }
                            else
                            {
                                /* Nothing found => wait                                                         */
                                Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_WAITING_POS);

                                xSig_ps->xBuffXt_pst->cntrDbg_au8[RBA_IOSIGIFADAPT_ICUMOK_NOSCAN_IDX]++;
                            }
                        }
                        /* Special handling for Hella sensor end                                                 */
                        else
                        {
                            /* MOK is not synchronized                                                           */
                            Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_OUTOFSYNC_POS);
                            Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_TIMEOUT_POS);

                            xSig_ps->xBuffXt_pst->cntrDbg_au8[RBA_IOSIGIFADAPT_ICUMOK_NOSCAN_IDX]++;
                        }
                    }
                }

                /* Calculate number of received MOK frames based on cntUpdt_u32                                  */
                /* Do not consider cntrUpdt_u32 overflow as it takes > 22 years @ 6 counts/sec to overflow       */
                if(cntrUpdt_u32 >= RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE)
                {
                    uint32 xDiv_u32;

                    /* Divide (cntUpdt_u32 - 6) by 6 to get number of received frames                            */
                    xDiv_u32 = Mfx_Div_u32u32_u32((cntrUpdt_u32 - 6u), 6u);
                    /* Use result of division as frame counter, cast to uint8                                    */
                    xResult_cpst->ctSequence_u8 = (uint8) xDiv_u32;

                    /* Check if a new sequence has been received                                                 */
                    if(xResult_cpst->ctSequence_u8 != xSig_ps->xBuffXt_pst->cntrSeqTmp_u8)
                    {
                        /* Set new data flag based on rest of integer division                                   */
                        Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_NEWDATA_POS);
                        /* Update temporary sequence counter                                                     */
                        xSig_ps->xBuffXt_pst->cntrSeqTmp_u8 = xResult_cpst->ctSequence_u8;
                    }
                }
                else
                {
                    xResult_cpst->ctSequence_u8 = 0;
                }
            }
            break;

            /* Simple edge detection to return most recent pulse/periods                                         */
            case RBA_IOSIGIFADAPT_ICUMOK_NOSYNC:
            {
                uint32 tiPer_u32;
                uint32 tiPls_u32;

                sint8_least j_qs8 = 0;

                /* Lock interrupts to avoid buffer update while copying                                          */
                SchM_Enter_rba_IoSigIfAdapt_CopyBuffer();

                /* Check status of service routine, check number of received edges                               */
                /* Return recent six edges even if buffer is not yet completly filled                            */
                (void) rba_IoSigIcu_GetTimestampIndex(xSig_ps->numIcuSig_u16, &idxArr0_u16);

                do
                {
                    tiNoSyncStmp_au32[j_qs8] = xSig_ps->xBuffXt_pst->tiEdgeStmp_au32[j_qs8];
                    j_qs8++;
                }
                while(j_qs8 < ((sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE));

                /* Unlock interrupts, work on local buffer copy                                                  */
                SchM_Exit_rba_IoSigIfAdapt_CopyBuffer();

                if(idxArr0_u16 == 0u)
                {
                    idxArr0_u16 = RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u;
                }
                else
                {
                    idxArr0_u16--;
                }

                if((xSig_ps->xBuffXt_pst->stMokCbk_en == RBA_IOSIGIFADAPT_ICUMOK_CBK_RUN) ||
                   ((xSig_ps->xBuffXt_pst->tiEdgeStmp_au32[RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u] < RBA_IOSIGIFADAPT_ICUMOK_MAX_TICKS) &&
                   (idxArr0_u16 >= 5u)))
                {
                    /* Scan array beginning with previous even array index number (0=>0, 1=>0, 2=>2, 3=>2, ...)  */
                    Bfx_ShiftBitRt_u16u8(&idxArr0_u16, 1u); /* Remove LSB                                        */
                    Bfx_ShiftBitLt_u16u8(&idxArr0_u16, 1u); /* Remove LSB                                        */
                    idxArr2_s8 = (sint8) idxArr0_u16;
                    idxArr1_s8 = idxArr2_s8 - 2;

                    /* Take care of array size                                                                   */
                    if(idxArr1_s8 < 0)
                    {
                        idxArr1_s8 += (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE;
                    }

                    /* Return the most recent three pulse / period times                                         */
                    for(j_qs8 = 2; j_qs8 >= 0 ; j_qs8--)
                    {
                        /* Calculate pulse / period duration pair                                                */
                        tiPer_u32 = rba_IoSigIfAdapt_CalcDiff24(tiNoSyncStmp_au32[idxArr2_s8],
                                                                tiNoSyncStmp_au32[idxArr1_s8]);
                        tiPls_u32 = rba_IoSigIfAdapt_CalcDiff24(tiNoSyncStmp_au32[idxArr1_s8 + 1],
                                                                tiNoSyncStmp_au32[idxArr1_s8]);

                        /* Enter calculated values into return array at matching position                        */
                        (void) rba_IoSigIcu_TicksToUs(xSig_ps->numIcuSig_u16, tiPer_u32, &xResult_cpst->tiPeriod_u32[j_qs8]);
                        (void) rba_IoSigIcu_TicksToUs(xSig_ps->numIcuSig_u16, tiPls_u32, &xResult_cpst->tiHigh_u32[j_qs8]);

                        /* Decrement array counters                                                              */
                        idxArr1_s8 -= 2;
                        idxArr2_s8 -= 2;

                        /* Take care of array size                                                               */
                        if(idxArr1_s8 < 0)
                        {
                            idxArr1_s8 += (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE;
                        }
                        if(idxArr2_s8 < 0)
                        {
                            idxArr2_s8 += (sint8) RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE;
                        }
                    }
                }
                else
                {
                    /* MOK is not synchronized yet                                                               */
                    Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_OUTOFSYNC_POS);
                    Bfx_SetBit_u8u8(&xResult_cpst->stSignal_u8, RBA_IOSIGIFADAPT_ICUMOK_TIMEOUT_POS);
                }

                /* Return number of received edges                                                               */
                xResult_cpst->ctSequence_u8 = (uint8) xSig_ps->xBuffXt_pst->cntrUpdt_u32;
            }
            break;

            default:
            {
                retVal_u8 = E_NOT_OK;
            }
            break;
        }
    }
    else
    {
        retVal_u8 = E_NOT_OK;
    }

    return retVal_u8;
#else /* RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK */
    (void) idxSig_u16;
    (void) dCalib_cpcst;
    (void) xResult_cpst;

    return E_NOT_OK;
#endif /* RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK */
}

/**
 ***************************************************************************************************
 * \brief   rba_IoSigIfAdapt_IcuMok_Cbk - Callback which is called at each signal edge:
 *                - change capture condition (falling - rising)
 *                - store system timestamp for timeout detection
 *
 * \param [in]      idxSig_u16      The signal name / id which is specified at configuration time
 *
 * \return          void
 ***************************************************************************************************
 */
 FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_IcuMok_Cbk(uint16 idxSig_u16)
{
#if (RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK > 0)
    rba_IoSigIfAdapt_IcuMok_Sig_t xSig_ps;
    uint32 tiStmp_u32;
    uint16 idxArr0_u16;

    /* Get pointer to configuration array                                                                    */
    xSig_ps = &rba_IoSigIfAdapt_IcuMok_CfgData_cast[idxSig_u16];

    /* Get system timestamp                                                                                  */
    tiStmp_u32 = Mcu_Rb_GetSysTicks();

    /* State machine                                                                                         */
    switch(xSig_ps->xBuffXt_pst->stMokCbk_en)
    {
        case RBA_IOSIGIFADAPT_ICUMOK_CBK_INI:
        {
            /* Store current system timestamp to buffer                                                      */
            xSig_ps->xBuffXt_pst->tiSysStmp_u32 = tiStmp_u32;

            /* Rise and store update counter                                                                 */
            xSig_ps->xBuffXt_pst->cntrUpdt_u32++;

            if (RBA_IOSIGIFADAPT_ICUMOK_QLT == xSig_ps->xBuffXt_pst->swtMokType_en)
            {
                (void) rba_IoSigIcu_SetActivationCondition(xSig_ps->numIcuSig_u16, (uint8) ICU_RISING_EDGE);
            }
            else
            {
                (void) rba_IoSigIcu_SetActivationCondition(xSig_ps->numIcuSig_u16, (uint8) ICU_FALLING_EDGE);
            }

            /* Next state is normal operation                                                                */
            xSig_ps->xBuffXt_pst->stMokCbk_en = RBA_IOSIGIFADAPT_ICUMOK_CBK_RUN;
        }
        break;
        case RBA_IOSIGIFADAPT_ICUMOK_CBK_RUN:
        {
            /* Change activation condition depending on index of buffer to avoid shift of a rising edge      */
            /* to a odd index.                                                                               */
            (void) rba_IoSigIcu_GetTimestampIndex(xSig_ps->numIcuSig_u16, &idxArr0_u16);
            if(idxArr0_u16 == 0u)
            {
                idxArr0_u16 = RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u;
            }
            else
            {
                idxArr0_u16--;
            }

            if((idxArr0_u16 & 0x01u) == 0u)
            {
                /* Current edge was rising, next edge is a falling edge                                      */
                if (RBA_IOSIGIFADAPT_ICUMOK_QLT == xSig_ps->xBuffXt_pst->swtMokType_en)
                {
                    (void) rba_IoSigIcu_SetActivationCondition(xSig_ps->numIcuSig_u16, (uint8) ICU_RISING_EDGE);
                }
                else
                {
                    (void) rba_IoSigIcu_SetActivationCondition(xSig_ps->numIcuSig_u16, (uint8) ICU_FALLING_EDGE);
                }
            }
            else
            {
                /* Current edge was falling, next edge is a rising edge                                      */
                if (RBA_IOSIGIFADAPT_ICUMOK_QLT == xSig_ps->xBuffXt_pst->swtMokType_en)
                {
                    (void) rba_IoSigIcu_SetActivationCondition(xSig_ps->numIcuSig_u16, (uint8) ICU_FALLING_EDGE);
                }
                else
                {
                    (void) rba_IoSigIcu_SetActivationCondition(xSig_ps->numIcuSig_u16, (uint8) ICU_RISING_EDGE);
                }
            }

            /* Enter current system timestamp to buffer                                                      */
            xSig_ps->xBuffXt_pst->tiSysStmp_u32 = tiStmp_u32;

            /* Rise and store update counter                                                                 */
            xSig_ps->xBuffXt_pst->cntrUpdt_u32++;
        }
        break;

        /* State can not be reached, because after channel is disabled the callback function                 */
        /* is not called anymore                                                                             */
        case RBA_IOSIGIFADAPT_ICUMOK_CBK_DISBL:
        default:
        break;
    }
#else /* RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK */
    (void) idxSig_u16;
#endif /* RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK */
}

/**
 ***************************************************************************************************
 * \brief   rba_IoSigIfAdapt_IcuMok_Enable - Enable storage of timestamps for requested signal:
 *                - activate icu notification
 *                - set icu activation condition
 *                - start icu channel in timestamp mode
 *
 * \param [in]      idxSig_u16      The signal name / id which is specified at configuration time
 * \param [in]      swtMokType_en   The type of MOK signal which should be used for this signal name
 *
 * \retval          E_OK        No error occured
 * \retval          E_NOT_OK    Error occured, e.g. function called with invalid parameters
 ***************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_IcuMok_Enable(uint16 idxSig_u16, rba_IoSigIfAdapt_IcuMok_Type_ten swtMokType_en)
{
#if (RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK > 0)
    rba_IoSigIfAdapt_IcuMok_Sig_t xSig_ps;
    Std_ReturnType retVal_u8 = E_OK;

    if(idxSig_u16 < ((uint16) RBA_IOSIGIFADAPT_ICUMOK_SIGNAL_MAX))
    {
        /* Get pointer to configuration array                                                                */
        xSig_ps = &rba_IoSigIfAdapt_IcuMok_CfgData_cast[idxSig_u16];

        /* Set MOK type                                                                                      */
        if(swtMokType_en < RBA_IOSIGIFADAPT_ICUMOK_TYPE_MAX)
        {
            xSig_ps->xBuffXt_pst->swtMokType_en = swtMokType_en;
        }
        else
        {
            xSig_ps->xBuffXt_pst->swtMokType_en = RBA_IOSIGIFADAPT_ICUMOK_ZERO;
        }

        /* Initialize state machine                                                                          */
        xSig_ps->xBuffXt_pst->stMokCbk_en = RBA_IOSIGIFADAPT_ICUMOK_CBK_INI;

        /* Mark array entries as invalid                                                                     */
        xSig_ps->xBuffXt_pst->tiEdgeStmp_au32[RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE - 1u] = 0x0F000000;

        /* Enable ICU channel                                                                                */
        (void) rba_IoSigIcu_EnableNotification(xSig_ps->numIcuSig_u16);
        if (RBA_IOSIGIFADAPT_ICUMOK_QLT == xSig_ps->xBuffXt_pst->swtMokType_en)
        {
            (void) rba_IoSigIcu_SetActivationCondition(xSig_ps->numIcuSig_u16, (uint8) ICU_FALLING_EDGE);
        }
        else
        {
            (void) rba_IoSigIcu_SetActivationCondition(xSig_ps->numIcuSig_u16, (uint8) ICU_RISING_EDGE);
        }
        (void) rba_IoSigIcu_StartTimestamp(xSig_ps->numIcuSig_u16, xSig_ps->xBuffXt_pst->tiEdgeStmp_au32,
                                           RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE, 1u);
    }
    else
    {
        retVal_u8 = E_NOT_OK;
    }

    return retVal_u8;
#else /* RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK */
    (void) idxSig_u16;
    (void) swtMokType_en;

    return E_NOT_OK;
#endif /* RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK */
}

/**
 ***************************************************************************************************
 * \brief   rba_IoSigIfAdapt_IcuMok_Disable - Disable storage of timestamps for requested signal:
 *                - deactivate icu notification
 *                - stop icu channel
 *
 * \param [in]      idxSig_u16      The signal name / id which is specified at configuration time
 *
 * \retval          E_OK        No error occured
 * \retval          E_NOT_OK    Error occured, e.g. function called with invalid parameters
 ***************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_IcuMok_Disable(uint16 idxSig_u16)
{
#if (RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK > 0)
    rba_IoSigIfAdapt_IcuMok_Sig_t xSig_ps;
    Std_ReturnType retVal_u8 = E_OK;

    if(idxSig_u16 < ((uint16) RBA_IOSIGIFADAPT_ICUMOK_SIGNAL_MAX))
    {
        /* Get pointer to configuration array                                                                */
        xSig_ps = &rba_IoSigIfAdapt_IcuMok_CfgData_cast[idxSig_u16];

        /* Disable ICU channel                                                                               */
        (void) rba_IoSigIcu_DisableNotification(xSig_ps->numIcuSig_u16);
        (void) rba_IoSigIcu_StopTimestamp(xSig_ps->numIcuSig_u16);

        xSig_ps->xBuffXt_pst->stMokCbk_en = RBA_IOSIGIFADAPT_ICUMOK_CBK_DISBL;
    }
    else
    {
        retVal_u8 = E_NOT_OK;
    }

    return retVal_u8;
#else /* RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK */
    (void) idxSig_u16;

    return E_NOT_OK;
#endif /* RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK */
}

/**
 ***************************************************************************************************
 * \brief   rba_IoSigIfAdapt_IcuMok_Cfg - Configure MOK mode for requested signal:
 *
 * \param [in]      idxSig_u16      The signal name / id which is specified at configuration time
 * \param [in]      swtMokType_en   The type of MOK signal which should be used for this signal name
 *
 * \retval          E_OK        No error occured
 * \retval          E_NOT_OK    Error occured, e.g. function called with invalid parameters
 ***************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_IcuMok_Cfg(uint16 idxSig_u16, rba_IoSigIfAdapt_IcuMok_Type_ten swtMokType_en)
{
#if (RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK > 0)
    rba_IoSigIfAdapt_IcuMok_Sig_t xSig_ps;
    Std_ReturnType retVal_u8 = E_OK;

    if(idxSig_u16 < ((uint16) RBA_IOSIGIFADAPT_ICUMOK_SIGNAL_MAX))
    {
        /* Get pointer to configuration array                                                                */
        xSig_ps = &rba_IoSigIfAdapt_IcuMok_CfgData_cast[idxSig_u16];

        /* Set type of MOK, check for valid parameter                                                        */
        if(swtMokType_en < RBA_IOSIGIFADAPT_ICUMOK_TYPE_MAX)
        {
            xSig_ps->xBuffXt_pst->swtMokType_en = swtMokType_en;
        }
        else
        {
            xSig_ps->xBuffXt_pst->swtMokType_en = RBA_IOSIGIFADAPT_ICUMOK_ZERO;
        }
    }
    else
    {
        retVal_u8 = E_NOT_OK;
    }

    return retVal_u8;
#else /* RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK */
    (void) idxSig_u16;
    (void) swtMokType_en;

    return E_NOT_OK;
#endif /* RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK */
}

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif /* RBA_IOSIGIFADAPT_ICUMOK_CFG_ACTIVE */

/*! @} */
