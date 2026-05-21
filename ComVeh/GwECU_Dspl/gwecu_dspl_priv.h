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

#ifndef _GWECU_DSPL_PRIV_H
#define _GWECU_DSPL_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component GwECU_Gw1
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


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */


static inline void GWECU_Dspl_DsplBCM1_02_inl(void) __attribute__ ((always_inline)); /* Hood open status info to ASW */
static inline void GWECU_Dspl_DsplDrvDoor_inl(void) __attribute__ ((always_inline));  /* Driver door contact status info to ASW */
static inline void GWECU_Dspl_DsplWiper_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, DSM_FIdType FIdAux) __attribute__ ((always_inline));
static inline void GWECU_Dspl_DsplSleepCrntSens_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef) __attribute__ ((always_inline)); /* Fabriksmodus status info to ASW */
static inline void GWECU_Dspl_DsplDrvDoorAct_inl(void) __attribute__ ((always_inline));  /* Driver door contact status info to ASW */
static inline void GWECU_Dspl_DsplDoorLckDrv_inl(void) __attribute__ ((always_inline)); /* Driver door lock status info to ASW */
static inline void GWECU_Dspl_DsplDoorFrtPasgr_inl(void) __attribute__ ((always_inline)); /* front passenger door open or close status to ASW */
static inline void GWECU_Dspl_DsplDoorRrLeft_inl(void) __attribute__ ((always_inline)); /* front passenger door open or close status to ASW */
static inline void GWECU_Dspl_DsplDoorRrRht_inl(void) __attribute__ ((always_inline));  /* front passenger door open or close status to ASW */
static inline void GWECU_Dspl_DsplTransptMode_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef) __attribute__ ((always_inline)); /* Transportmode info to ASW */
static inline void GWECU_Dspl_DsplDirInd_inl(void) __attribute__ ((always_inline)); /* Index left and right info to ASW */
static void GWECU_Dspl_DsplHoodNoDeb(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);  /* Pragma function for updating Hood open/close status to ASW */
static inline void GWECU_Dspl_TnkFlpOpn_inl(void) __attribute__ ((always_inline)); /* Tank flap status info to ASW */
static inline void GWECU_Dspl_FlTnkReq_inl(void) __attribute__ ((always_inline)); /* Fuel tank request info to ASW */

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
static inline void GWECU_Dspl_DsplRoofOpn_inl(void) __attribute__ ((always_inline)); /* Roof open info to ASW */
#endif

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _GWECU_DSPL_PRIV_H */
