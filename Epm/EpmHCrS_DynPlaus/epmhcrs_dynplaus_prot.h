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

#ifndef _EPMHCRS_DYNPLAUS_PROT_H
#define _EPMHCRS_DYNPLAUS_PROT_H



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define SET_MSK                              2

#define DPLL_CTRL_1_PIT_MSK                 (1<<RBA_REG_GTM_DPLL_CTRL_1_PIT_POS)               // 4

#define ATOM_AGC_GLB_CTRL_HOST_TRIG_MSK     (1<<RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_HOST_TRIG_POS)  // 0
#define ATOM_AGC_GLB_CTRL_UPEN_CTRL0_EN_MSK (2<<RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL0_POS) // 16
#define ATOMx_CHy_IRQ_NOTIFY_CCU0TC_MSK     (1<<RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC_POS)   // 0
#define ATOMx_CHy_IRQ_EN_CCU0TC_MSK         (1<<RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_POS)// 0



#define ATOM_TIMEOUT_CTRL_MSK               (1   <<RBA_REG_GTM_ATOMx_CHy_CTRL_MODE_POS)     |      \
                                            (0   <<RBA_REG_GTM_ATOMx_CHy_CTRL_TB12_SEL_POS) |      \
                                            (0   <<RBA_REG_GTM_ATOMx_CHy_CTRL_ARU_EN_POS)   |      \
                                            (0x08<<RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)      |      \
                                            (0   <<RBA_REG_GTM_ATOMx_CHy_CTRL_CMP_CTRL_POS) |      \
                                            (0   <<RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS)       |      \
                                            (0   <<RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS)  |      \
                                            (0   <<RBA_REG_GTM_ATOMx_CHy_CTRL_WR_REQ_POS)   |      \
                                            (0   <<RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0_POS) |      \
                                            (1   <<RBA_REG_GTM_ATOMx_CHy_CTRL_TRIGOUT_POS)  |      \
                                            (0   <<RBA_REG_GTM_ATOMx_CHy_CTRL_SLA_POS)      |      \
                                            (0   <<RBA_REG_GTM_ATOMx_CHy_CTRL_OSM_POS)      |      \
                                            (0   <<RBA_REG_GTM_ATOMx_CHy_CTRL_ABM_POS)
                                                    //  0x01001081

#define FAC_DPLL_PVT_RES_REV                 1024

#define MTI_IRQ_EN_MSK                      (1<<RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ_POS)

// define Error report numbers
#define NOT_INITIALISED_TOUT_ATOM           1
#define TIMAXLATENCY                        20000



/*
 ***************************************************************************************************
 *  Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 *  Variables
 ***************************************************************************************************
 */

extern rba_Reg_GTM_Atom_Channel_tst* EpmHCrS_DynPlaus_AtomChan;


/*
 ***************************************************************************************************
 *  Prototypes
 ***************************************************************************************************
 */

//services from epmhcrs_dynplaus
extern void EpmHCrS_DynPlausInin(void);
extern void EpmHCrS_SetStatToutIntrpt (void);
extern void EpmHCrS_SetTiTout(uint32 tiOffsTout);

/* _EPMHCRS_DYNPLAUS_PROT_H */
#endif
