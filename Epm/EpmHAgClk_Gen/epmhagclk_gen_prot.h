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
 *    Administrative Information (automatically filled in by [N]estor)   *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Repository:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *************************************************************************
 *
 * $FDEF______:$
 *
 *************************************************************************
 * Points to be taken into consideration when/if the H-file is modified:
 *
 * $LinkTo____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef  _EPMHAGCLK_GEN_PROT_H
#define  _EPMHAGCLK_GEN_PROT_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "epmhagclk_gen_dat.h"


/* Define-Constants                                                     */
/* ================                                                     */

/*{constant_definition...}*/

/* Macros Local To This Module                                          */
/* ===========================                                          */

#define EPMHCRS_NUM_MICROTICK               EpmHAgClk_numAgTicksPerInc

#define EPM_SYSTIME                         MCU_RB_TICKS_PER_US_U32 / 10UL    /* System clock in ns               */
#define EPM_SETPCM1                         (EPM_SYSTIME * 800) / 1000UL      /* set pcm1 after 800 clock cycles  */

#define TASI_IRQ_EN_MSK                     (1<<RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ_POS)
#define TISI_IRQ_EN_MSK                     (1<<RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ_POS)
#define MTI_IRQ_EN_MSK                      (1<<RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ_POS)
#define TE0_IRQ_EN_MSK                      (1<<RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ_POS)
#define ATOMx_CHy_IRQ_NOTIFY_CCU0TC_MSK     (1<<RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC_POS)
#define ATOMx_CHy_IRQ_NOTIFY_CCU1TC_MSK     (1<<RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU1TC_POS)
#define ATOMx_CHy_IRQ_EN_CCU0TC_MSK         (1<<RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_POS)
#define ATOMx_CHy_IRQ_EN_CCU1TC_MSK         (1<<RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_POS)


#define DPLL_APT_2C_MSK                     0x3FF
#define PD_MSK                              0x1FFF
#define NT_POS                              16
#define NT_MSK                              (7 << NT_POS)

#define MAXFREQUENCY                        0
#define ZEROFREQUENCY                       0x7FFFFFFF

/* Number of microticks to be considered for the gap before GAPFOUND                        */
#define EPMHCRS_NUM_MISSINGMICROTICK        (EpmHCrS_numIncGapMiss * EPMHCRS_NUM_MICROTICK)
// define Error report numbers
#define NOT_INITIALISED_DPLLCOR_ATOM        0


typedef struct
{
    sint16              phiCor;
    bool                swtCor;
} EpmHAgClk_TAACor_t;



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


extern EpmHAgClk_TAACor_t            EpmHAgClk_TAACor_s[EPMHCRS_NUMINCMAX];
extern rba_Reg_GTM_Atom_Channel_tst* EpmHAgClk_dPllCor_PtrAtomChan;    // Pointer to ATOM channel
extern uint32                        EpmHAgClk_idxAdtOffs;             // Ram2b offset



/* Global Prototypes                                                    */
/* =================                                                    */

extern void     EpmHAgClk_Gen_Init (void);
extern void     EpmHAgClk_Gen_RstSynT (void);
extern void     EpmHAgClk_Gen_SetProfPtr (sint16 apt2c);
extern sint32   EpmHAgClk_Gen_GetTicks(sint16 ctAPTPos);
extern void     EpmHAgClk_Gen_AddSubAgTicks (sint32 nrAgTicks);
extern void     EpmHAgClk_Gen_SetTiPerBkupMode(sint32 tiPer);
extern void     EpmHAgClk_Gen_SetnrTthIAP (uint16 nrTth);
extern void     EpmHAgClk_Gen_SetAgClkMode (uint8 numModSel);
extern uint8    EpmHAgClk_Gen_GetAgClkMode (void);
extern void     EpmHAgClk_Gen_SetAgClkState (bool state);
extern uint8    EpmHAgClk_Gen_GetAgClkState (void);
extern void     EpmHAgClk_Gen_AgClkCorrn (sint16 numGap);
extern void     EpmHAgClk_Gen_SetTAABuf(const sint8* phiIncCorBuf, sint numIncCorBuf, sint idxIncCorBuf);
extern void     EpmHAgClk_Gen_SetTAABufHiRes(const sint16* phiIncCorBuf, sint numIncCorBuf,
                                                                         sint idxIncCorBuf);


#endif
