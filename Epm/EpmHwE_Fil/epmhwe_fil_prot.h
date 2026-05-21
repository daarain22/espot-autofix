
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
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

#ifndef _EPMHWE_FIL_PROT_H
#define _EPMHWE_FIL_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 *  public interface of EPM Hardware Encapsulation
 *
 * \scope
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define EPMHWE_FIL_INI_MASK       (0x01UL << RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CNT_FRQ_POS)|             \
                                  (0UL << RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_RE_POS)    |             \
                                  (0UL << RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_FE_POS)


#define EPMHWE_FIL_TIM_ENA_MSK             (1UL << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_POS) 

#define TIMx_CHy_IRQ_NOTIFY_GLITCH_MSK     (1UL<<RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET_POS)      

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

typedef struct
{
    uint32    tiGlitchFallEdge;   // Filter time for falling edge
    uint32    tiGlitchRisngEdge;  // Filter time for rising edge
    bool      stFilModFallEdge;   // Filter mode for falling edge
    bool      stFilModRisngEdge;  // Filter mode for rising edge FALSE: Immediate propagation mode
                                  // TRUE: Individual de-glitch mode
}EpmHwE_CfgTIM_t;

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

extern EpmHwE_CfgTIM_t EpmHwE_CfgTIM[EPM_MAX_ID]; 

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

extern void EpmHwE_FilIni(Epm_SigId_t arg_idxFil);
extern void EpmHwE_FilSetMod(Epm_SigId_t arg_idxFil, bool arg_stRisngEdge, bool arg_stFilMod);
extern void EpmHwE_FilSetTiFE(Epm_SigId_t arg_idxFil, sint32 arg_tiFil);
extern void EpmHwE_FilSetTiRE(Epm_SigId_t arg_idxFil, sint32 arg_tiFil);
extern void EpmHwE_FilIniGlbStruct(void);
extern uint32 EpmHwE_FilGetTiDlyFE(Epm_SigId_t arg_idxFil);
extern uint32 EpmHwE_FilGetTiDlyRE(Epm_SigId_t arg_idxFil);


/* _EPMHWE_FIL_PROT_H */
#endif
