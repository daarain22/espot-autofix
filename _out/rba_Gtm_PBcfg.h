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

#ifndef RBA_GTM_PBCFG_H
#define RBA_GTM_PBCFG_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* list of all configured Tim signals */
typedef enum
{
    rba_Gtm_Tim_E_F_EPMCRSSENSADD,
    rba_Gtm_Tim_E_F_FETH,
    rba_Gtm_Tim_E_F_HFM1,
    rba_Gtm_Tim_E_P_KWDG1,
    rba_Gtm_Tim_E_P_NWGE,
    rba_Gtm_Tim_Fsc0_PinInt,
    rba_Gtm_Tim_GbxNPos_I_P,
    rba_Gtm_Tim_Gpta_GetTog,
    rba_Gtm_Tim_KnDet_Tim_WA,
    rba_Gtm_Tim_RST5_IN_GTM,
    rba_Gtm_Tim_rba_IoExtCj135_HtrCtrl,
    RBA_GTM_NUM_TIMIDS_E,
    RBA_GTM_TIM_INVALID_E
} rba_Gtm_TimId_ten;


#define  RBA_GTM_TIM_E_F_EPMCRSSENSADD_CONF
#define  RBA_GTM_TIM_E_F_FETH_CONF
#define  RBA_GTM_TIM_E_F_HFM1_CONF
#define  RBA_GTM_TIM_E_P_KWDG1_CONF
#define  RBA_GTM_TIM_E_P_NWGE_CONF
#define  RBA_GTM_TIM_FSC0_PININT_CONF
#define  RBA_GTM_TIM_GBXNPOS_I_P_CONF
#define  RBA_GTM_TIM_GPTA_GETTOG_CONF
#define  RBA_GTM_TIM_KNDET_TIM_WA_CONF
#define  RBA_GTM_TIM_RST5_IN_GTM_CONF
#define  RBA_GTM_TIM_RBA_IOEXTCJ135_HTRCTRL_CONF


/* list of all configured Tom signals */
typedef enum
{
    rba_Gtm_Tom_Fan0_O_P,
    rba_Gtm_Tom_IoExtLibTom,
    rba_Gtm_Tom_KPE_O_P,
    rba_Gtm_Tom_P_TEV,
    rba_Gtm_Tom_PortPhaIntkB1,
    rba_Gtm_Tom_ThrVlv_O_T_B1,
    rba_Gtm_Tom_TrbCh_O_T_B1,
    rba_Gtm_Tom_rba_IoExtCj135_Clock,
    RBA_GTM_NUM_TOMIDS_E,
    RBA_GTM_TOM_INVALID_E
} rba_Gtm_TomId_ten;


#define RBA_GTM_TOM_FAN0_O_P_CONF
#define RBA_GTM_TOM_IOEXTLIBTOM_CONF
#define RBA_GTM_TOM_KPE_O_P_CONF
#define RBA_GTM_TOM_P_TEV_CONF
#define RBA_GTM_TOM_PORTPHAINTKB1_CONF
#define RBA_GTM_TOM_THRVLV_O_T_B1_CONF
#define RBA_GTM_TOM_TRBCH_O_T_B1_CONF
#define RBA_GTM_TOM_RBA_IOEXTCJ135_CLOCK_CONF


/* list of all configured Atom signals */
typedef enum
{
    rba_Gtm_Atom_Adc_Trigger_Background,
    rba_Gtm_Atom_EngSpd_O_P,
    rba_Gtm_Atom_EpmHCrS_TimeOut,
    rba_Gtm_Atom_EpmHCrS_dPllCor,
    rba_Gtm_Atom_IgnH_Chl00,
    rba_Gtm_Atom_IgnH_Chl01,
    rba_Gtm_Atom_IgnH_Chl02,
    rba_Gtm_Atom_IgnH_Chl03,
    rba_Gtm_Atom_InjHGdi_Chl00,
    rba_Gtm_Atom_InjHGdi_Chl01,
    rba_Gtm_Atom_InjHGdi_Chl02,
    rba_Gtm_Atom_InjHGdi_Chl03,
    rba_Gtm_Atom_KnDet_MeasWinCtl_Chl0,
    rba_Gtm_Atom_KnDet_MeasWinCtl_Chl1,
    rba_Gtm_Atom_MfH_Msv0Chl0,
    rba_Gtm_Atom_MfH_Msv0Chl1,
    rba_Gtm_Atom_rba_IoExtCj135_HtrCtrl0,
    RBA_GTM_NUM_ATOMIDS_E,
    RBA_GTM_ATOM_INVALID_E
} rba_Gtm_AtomId_ten;


#define RBA_GTM_ATOM_ADC_TRIGGER_BACKGROUND_CONF
#define RBA_GTM_ATOM_ENGSPD_O_P_CONF
#define RBA_GTM_ATOM_EPMHCRS_TIMEOUT_CONF
#define RBA_GTM_ATOM_EPMHCRS_DPLLCOR_CONF
#define RBA_GTM_ATOM_IGNH_CHL00_CONF
#define RBA_GTM_ATOM_IGNH_CHL01_CONF
#define RBA_GTM_ATOM_IGNH_CHL02_CONF
#define RBA_GTM_ATOM_IGNH_CHL03_CONF
#define RBA_GTM_ATOM_INJHGDI_CHL00_CONF
#define RBA_GTM_ATOM_INJHGDI_CHL01_CONF
#define RBA_GTM_ATOM_INJHGDI_CHL02_CONF
#define RBA_GTM_ATOM_INJHGDI_CHL03_CONF
#define RBA_GTM_ATOM_KNDET_MEASWINCTL_CHL0_CONF
#define RBA_GTM_ATOM_KNDET_MEASWINCTL_CHL1_CONF
#define RBA_GTM_ATOM_MFH_MSV0CHL0_CONF
#define RBA_GTM_ATOM_MFH_MSV0CHL1_CONF
#define RBA_GTM_ATOM_RBA_IOEXTCJ135_HTRCTRL0_CONF


/* list of all configured Mcs channels */
typedef enum
{
    rba_Gtm_Mcs_Gpta_TogEval,
    rba_Gtm_Mcs_IgnH_Chl00,
    rba_Gtm_Mcs_IgnH_Chl01,
    rba_Gtm_Mcs_IgnH_Chl02,
    rba_Gtm_Mcs_IgnH_Chl03,
    rba_Gtm_Mcs_InjHGdi_Chl00,
    rba_Gtm_Mcs_InjHGdi_Chl01,
    rba_Gtm_Mcs_InjHGdi_Chl02,
    rba_Gtm_Mcs_InjHGdi_Chl03,
    rba_Gtm_Mcs_KnDet_MeasWinCtl_Chl0,
    rba_Gtm_Mcs_KnDet_MeasWinCtl_Chl1,
    rba_Gtm_Mcs_MfH_Msv0Chl0,
    rba_Gtm_Mcs_MfH_Msv0Chl1,
    rba_Gtm_Mcs_rba_IoExtCj135_HtrCtrl0,
    RBA_GTM_NUM_MCSIDS_E,
    RBA_GTM_MCS_INVALID_E
} rba_Gtm_McsId_ten;

#define RBA_GTM_NUM_MCSIDS 14


#define RBA_GTM_MCS_CHAN_GPTA_TOGEVAL_CONF
#define RBA_GTM_MCS_CHAN_IGNH_CHL00_CONF
#define RBA_GTM_MCS_CHAN_IGNH_CHL01_CONF
#define RBA_GTM_MCS_CHAN_IGNH_CHL02_CONF
#define RBA_GTM_MCS_CHAN_IGNH_CHL03_CONF
#define RBA_GTM_MCS_CHAN_INJHGDI_CHL00_CONF
#define RBA_GTM_MCS_CHAN_INJHGDI_CHL01_CONF
#define RBA_GTM_MCS_CHAN_INJHGDI_CHL02_CONF
#define RBA_GTM_MCS_CHAN_INJHGDI_CHL03_CONF
#define RBA_GTM_MCS_CHAN_KNDET_MEASWINCTL_CHL0_CONF
#define RBA_GTM_MCS_CHAN_KNDET_MEASWINCTL_CHL1_CONF
#define RBA_GTM_MCS_CHAN_MFH_MSV0CHL0_CONF
#define RBA_GTM_MCS_CHAN_MFH_MSV0CHL1_CONF
#define RBA_GTM_MCS_CHAN_RBA_IOEXTCJ135_HTRCTRL0_CONF
#define RBA_GTM_MCS_FUNC_SYNCPWMMCS_CONF 1
#define RBA_GTM_MCS_FUNC_CDSHDG_GTMLIB_OUTPUT_CONF 12
#define RBA_GTM_MCS_FUNC_GPTA_TOGEVAL_FUNC_CONF 1


/* list of all configured Brc channels */
typedef enum
{
    rba_Gtm_Brc_rba_IoExtCj135_HtrCtrlBrc,
    RBA_GTM_NUM_BRCIDS_E,
    RBA_GTM_BRC_INVALID_E
} rba_Gtm_BrcId_ten;


#define RBA_GTM_BRC_RBA_IOEXTCJ135_HTRCTRLBRC_CONF


/* list of all configured Brc output/destination IDs  */
typedef enum
{
    rba_Gtm_BrcOut_rba_IoExtCj135_HtrCtrl0,
    RBA_GTM_NUM_BRCOUTIDS_E,
    RBA_GTM_BRCOUT_INVALID_E
} rba_Gtm_BrcOutId_ten;


#define RBA_GTM_BRCOUT_RBA_IOEXTCJ135_HTRCTRL0_CONF


/* list of all configured Fifo channels */
typedef enum
{
    RBA_GTM_NUM_FIFOIDS_E,
    RBA_GTM_FIFO_INVALID_E
} rba_Gtm_FifoId_ten;

#define RBA_GTM_NUM_FIFOIDS 0





/* list of all configured Cmp channels */
typedef enum
{
    RBA_GTM_NUM_CMPIDS_E,
    RBA_GTM_CMP_INVALID_E
} rba_Gtm_CmpId_ten;


#define RBA_GTM_NUM_CMPIDS 0



/* list of all configured Spe channels */
typedef enum
{
    RBA_GTM_NUM_SPEIDS_E,
    RBA_GTM_SPE_INVALID_E
} rba_Gtm_SpeId_ten;


#define RBA_GTM_NUM_SPEIDS 0



/* list of all configured post build variants */
typedef enum
{
    rba_Gtm_Config_4Cyl_E,
    RBA_GTM_NUM_PB_VRNT_E
} rba_Gtm_ConfigType;


/* redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1 */
#define rba_Gtm_Config rba_Gtm_Config_4Cyl 



// variable/constant external declarations
#define RBA_GTM_START_SEC_CONST_ENUM
#include "rba_Gtm_MemMap.h"
extern rba_Gtm_ConfigType const rba_Gtm_Config_4Cyl;

#define RBA_GTM_STOP_SEC_CONST_ENUM
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
/* TIM register access interfaces */
extern Std_ReturnType rba_Gtm_GetTimIdx (rba_Gtm_TimId_ten const idChan_cen,
                                         uint8*            const ptrUnitVal_cpu8,
                                         uint8*            const ptrChVal_cpu8);
extern Std_ReturnType rba_Gtm_GetTimModNum (rba_Gtm_TimId_ten   const idChan_cen,
                                            uint8*              const ptrIdxVal_cpu8);
extern Std_ReturnType rba_Gtm_GetTimChanNum(rba_Gtm_TimId_ten   const idChan_cen,
                                            uint8*              const ptrIdxVal_cpu8);
extern Std_ReturnType rba_Gtm_GetTimChBaseAdr(rba_Gtm_TimId_ten             const idCh_cen,
                                              rba_Reg_GTM_Tim_Channel_tst** const xReg_cppst);
extern Std_ReturnType rba_Gtm_SetTimReg    (rba_Gtm_TimId_ten   const idChan_cen,
                                            rba_Gtm_TimRegs_ten const idReg_cen,
                                            uint32              const regVal_cu32);
extern Std_ReturnType rba_Gtm_GetTimReg    (rba_Gtm_TimId_ten   const idChan_cen,
                                            rba_Gtm_TimRegs_ten const idReg_cen,
                                            uint32*             const ptrRegValue_cpu32);
extern Std_ReturnType rba_Gtm_ResetTimChan (rba_Gtm_TimId_ten   const idChan_cen);
extern Std_ReturnType rba_Gtm_GetTimAruAdr (rba_Gtm_TimId_ten const idChan_cen,
                                            uint16*           const ptrVar_cpu16);

/* TOM register access interfaces */
extern Std_ReturnType rba_Gtm_GetTomIdx (rba_Gtm_TomId_ten const idChan_cen,
                                         uint8*            const ptrUnitVal_cpu8,
                                         uint8*            const ptrChVal_cpu8);
extern Std_ReturnType rba_Gtm_GetTomModNum   (rba_Gtm_TomId_ten   const idChan_cen,
                                              uint8*              const ptrIdxVal_cpu8);
extern Std_ReturnType rba_Gtm_GetTomChanNum  (rba_Gtm_TomId_ten   const idChan_cen,
                                              uint8*              const ptrIdxVal_cpu8);
extern Std_ReturnType rba_Gtm_GetTomTgcNum   (rba_Gtm_TomId_ten   const idChan_cen,
                                              uint8*              const ptrTgcIdx_cpu8);
extern Std_ReturnType rba_Gtm_GetTomChBaseAdr(rba_Gtm_TomId_ten             const idCh_cen,
                                              rba_Reg_GTM_Tom_Channel_tst** const xReg_cppst);
extern Std_ReturnType rba_Gtm_SetTomReg      (rba_Gtm_TomId_ten   const idChan_cen,
                                              rba_Gtm_TomRegs_ten const idReg_cen,
                                              uint32              const regVal_cu32);
extern Std_ReturnType rba_Gtm_GetTomReg      (rba_Gtm_TomId_ten   const idChan_cen,
                                              rba_Gtm_TomRegs_ten const idReg_cen,
                                              uint32*             const ptrRegValue_cu32);
extern Std_ReturnType rba_Gtm_SetTomOutenStat(rba_Gtm_TomId_ten   const idChan_cen,
                                              uint8               const regVal_cu8);
extern Std_ReturnType rba_Gtm_GetTomOutenStat(rba_Gtm_TomId_ten   const idChan_cen,
                                              uint8*              const ptrRegVal_cpu8);
extern Std_ReturnType rba_Gtm_SetTomEndisStat(rba_Gtm_TomId_ten   const idChan_cen,
                                              uint8               const regVal_cu8);
extern Std_ReturnType rba_Gtm_SetTomUpenCtrl (rba_Gtm_TomId_ten   const idChan_cen,
                                              uint8               const regVal_cu8);
extern Std_ReturnType rba_Gtm_SetTomFupdCtrl (rba_Gtm_TomId_ten   const idChan_cen,
                                              uint8               const regVal_cu8);
extern Std_ReturnType rba_Gtm_ResetTomChan   (rba_Gtm_TomId_ten   const idChan_cen);

/* ATOM register access interfaces */
extern Std_ReturnType rba_Gtm_GetAtomIdx (rba_Gtm_AtomId_ten const idChan_cen,
                                          uint8*             const ptrUnitVal_cpu8,
                                          uint8*             const ptrChVal_cpu8);
extern Std_ReturnType rba_Gtm_GetAtomModNum   (rba_Gtm_AtomId_ten   const idChan_cen,
                                               uint8*               const ptrIdxVal_cpu8);
extern Std_ReturnType rba_Gtm_GetAtomChanNum  (rba_Gtm_AtomId_ten   const idChan_cen,
                                               uint8*               const ptrIdxVal_cpu8);
extern Std_ReturnType rba_Gtm_GetAtomChBaseAdr(rba_Gtm_AtomId_ten             const idCh_cen,
                                               rba_Reg_GTM_Atom_Channel_tst** const xReg_cppst);
extern Std_ReturnType rba_Gtm_SetAtomOutenStat(rba_Gtm_AtomId_ten   const idChan_cen,
                                               uint8                const regVal_cu8);
extern Std_ReturnType rba_Gtm_GetAtomOutenStat(rba_Gtm_AtomId_ten   const idChan_cen,
                                               uint8*               const ptrRegVal_cpu8);
extern Std_ReturnType rba_Gtm_SetAtomEndisStat(rba_Gtm_AtomId_ten   const idChan_cen,
                                               uint8                const regVal_cu8);
extern Std_ReturnType rba_Gtm_SetAtomUpenCtrl (rba_Gtm_AtomId_ten   const idChan_cen,
                                               uint8                const regVal_cu8);
extern Std_ReturnType rba_Gtm_SetAtomFupdCtrl (rba_Gtm_AtomId_ten   const idChan_cen,
                                               uint8                const regVal_cu8);
extern Std_ReturnType rba_Gtm_SetAtomReg      (rba_Gtm_AtomId_ten   const idChan_cen,
                                               rba_Gtm_AtomRegs_ten const idReg_cen,
                                               uint32               const regVal_cu32);
extern Std_ReturnType rba_Gtm_GetAtomReg      (rba_Gtm_AtomId_ten   const idChan_cen,
                                               rba_Gtm_AtomRegs_ten const idReg_cen,
                                               uint32*              const ptrRegValue_cu32);
extern Std_ReturnType rba_Gtm_ResetAtomChan   (rba_Gtm_AtomId_ten   const idChan_cen);
extern Std_ReturnType rba_Gtm_GetAtomAruAdr   (rba_Gtm_AtomId_ten const idChan_cen,
                                               uint16*            const ptrVar_cu16);

/* MCS user interfaces */
extern Std_ReturnType rba_Gtm_GetMcsIdx       (rba_Gtm_McsId_ten const idChan_cen,
                                               uint8*            const ptrUnitVal_cpu8,
                                               uint8*            const ptrChVal_cpu8);
extern Std_ReturnType rba_Gtm_GetMcsModNum    (rba_Gtm_McsId_ten const idChan_cen,
                                               uint8*            const ptrIdxVal_cpu8);
extern Std_ReturnType rba_Gtm_GetMcsChanNum   (rba_Gtm_McsId_ten const idChan_cen,
                                               uint8*            const ptrIdxVal_cpu8);
extern Std_ReturnType rba_Gtm_EnableMcsCh     (rba_Gtm_McsId_ten const idChan_cen);
extern Std_ReturnType rba_Gtm_DisableMcsCh    (rba_Gtm_McsId_ten const idChan_cen);
extern Std_ReturnType rba_Gtm_ResetMcsCh      (rba_Gtm_McsId_ten const idChan_cen);
extern Std_ReturnType rba_Gtm_GetPtrToMcsVars (rba_Gtm_McsId_ten const idChan_cen,
                                               void**            const ptrVar_cppv);
extern Std_ReturnType rba_Gtm_GetMcsChVarOffs (rba_Gtm_McsId_ten const idChan_cen,
                                               volatile uint32 * const ptrVal_cpvu32);
extern Std_ReturnType rba_Gtm_GetPtrToMcsChArrs (rba_Gtm_McsId_ten const idChan_cen,
                                                 uint32            const offsArr_u32,
                                                 uint32**          const ptrArr_cppu32);

/* FIFO user interfaces */
extern Std_ReturnType rba_Gtm_GetFifoIdx (rba_Gtm_FifoId_ten const idChan_cen,
                                          uint8*             const ptrFifo_cpu8,
                                          uint8*             const ptrCh_cpu8);

/* CMP user interfaces */
extern Std_ReturnType rba_Gtm_EnableCmpCh  (rba_Gtm_CmpId_ten xCmpId_en);
extern Std_ReturnType rba_Gtm_DisableCmpCh (rba_Gtm_CmpId_ten xCmpId_en);
extern Std_ReturnType rba_Gtm_ClearCmpIrq  (rba_Gtm_CmpId_ten xCmpId_en);
extern Std_ReturnType rba_Gtm_EnableCmpIrq (rba_Gtm_CmpId_ten xCmpId_en);
extern Std_ReturnType rba_Gtm_DisableCmpIrq(rba_Gtm_CmpId_ten xCmpId_en);
extern Std_ReturnType rba_Gtm_CheckCmpCh   (rba_Gtm_CmpId_ten xCmpId_en,
                                            boolean* const    ptrRslt_cpb);

/* SPE user interfaces */
extern Std_ReturnType rba_Gtm_GetSpeMod (rba_Gtm_SpeId_ten const idChan_cen,
                                         uint8*            const ptrModule_cpu8);

/* DTM user interfaces */
extern Std_ReturnType rba_Gtm_GetAtomDtmIdx(rba_Gtm_AtomId_ten const idChan_cen,
                                            uint8*             const ptrDtmIdx_cpu8,
                                            uint8*             const ptrChIdx_cpu8);
extern Std_ReturnType rba_Gtm_GetDtmTomIdx (rba_Gtm_TomId_ten  const idChan_cen,
                                            uint8*             const ptrDtmIdx_cpu8,
                                            uint8*             const ptrChIdx_cpu8);

#define RBA_GTM_STOP_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
#define RBA_GTM_START_SEC_CODE_SLOW
#include "rba_Gtm_MemMap.h"
extern void rba_Gtm_Init (rba_Gtm_ConfigType const * const argPbVar_cpc);
#define RBA_GTM_STOP_SEC_CODE_SLOW
#include "rba_Gtm_MemMap.h"

/* RBA_GTM_PBCFG_H */
#endif
