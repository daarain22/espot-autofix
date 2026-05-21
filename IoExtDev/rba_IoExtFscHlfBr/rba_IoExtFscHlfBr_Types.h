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

#ifndef RBA_IOEXTFSCHLFBR_TYPES_H
#define RBA_IOEXTFSCHLFBR_TYPES_H


/* Type used for post-build initialization using EcuM                                                                 */
typedef uint32 rba_IoExtFscHlfBr_ConfigType;

typedef struct
{
    void                              (* xDiagCbk_pfct)(void); /* Pointer to diagnosis callback wrapper               */
    void                              (* xActCbk_pfct)(void);  /* Pointer to actuation callback wrapper               */
    const uint32                         ratDutyCorr_cu32;     /* Pwm correction factor due to driver dead time       */
    const rba_IoExtFscSrv_MethodId_ten   idDiagMethod_en;      /* rba_IoExtFscSrv method id for diagnosis info        */
    const rba_IoExtFscSrv_MethodId_ten   idCtrlMethod_en;      /* rba_IoExtFscSrv method id for control register      */
    const rba_IoSigPwm_idSignal_tu16     idHlfBrIn_cu16;       /* rba_IoMcuPwm signal id for half bridge input pin    */
    const rba_IoSigPwm_idSignal_tu16     idHlfBrDH_cu16;       /* rba_IoMcuPwm signal id for half bridge disable pin  */
    const uint16                         ratDutyInitIn_cu16;   /* Initial duty cycle of input pin pwm                 */
    const uint16                         ratDutyInitDH_cu16;   /* Initial duty cycle of disable pin pwm               */
    const uint16                         xAdrOffsDiag_cu16;    /* rba_IoExtFscSrv address offset for diagnosis info   */
    const uint16                         xAdrOffsCtrl_cu16;    /* rba_IoExtFscSrv address offset for control register */
} rba_IoExtFscHlfBr_xHalfBridge_tst;

typedef struct
{
    const uint32                                      tiPeriodInit_cu32;    /* Initial period of pwm signals          */
    const uint32                                      tiTstPlsActive_cu32;  /* Test pulse active duration             */
    const uint32                                      tiTstPlsIdle_cu32;    /* Test pulse idle duration               */
    const uint16                                      idxHalfBridge_cu16;   /* Pointer to array of half bridge info   */
    const uint8                                       nrHalfBridge_cu8;     /* Number of half bridges                 */
} rba_IoExtFscHlfBr_xHlfBrSignal_tst;

/* Type used for internal configuration structure of a post-build configuration set                                   */
typedef struct
{
    const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSignalInfo_cpcast;
    const rba_IoExtFscHlfBr_xHalfBridge_tst * const  xHalfBridge_cpcast;    /* Pointer to array of half bridge info   */
    const uint16 * const xPbIdxSignal_cpcau16;
    const uint16 nrHlfBrSignal_cu16;
} rba_IoExtFscHlfBr_PbConfig_tst;

#endif /* RBA_IOEXTFSCHLFBR_TYPES_H */

