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

#ifndef _DSPLECU_DSPL_PRIV_H
#define _DSPLECU_DSPL_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component DsplECU_Dspl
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
#define DSPL_LMLG_DFLVAL      0xFFFFFFFFul

#define DSPL_TITIME_NOTAVAIL  0x00
#define DSPL_TITIME_DFLVAL    0xFF

/*
 ***************************************************************************************************
 * Function prototypes
 ***************************************************************************************************
 */
/* Date and Time Information to ASW */
static void DsplECU_Dspl_DsplDate(DSM_DFCType DFCTO, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef);

/* Mileage Information to ASW */
static void DsplECU_Dspl_DsplMlg(DSM_DFCType DFCTO, DSM_FIdType FIdDefTmp,
                          DSM_FIdType FIdDef, sint32 Com_MlgInfo);

/* Oil level exceeded threshold Information to ASW */
static inline void DsplECU_Dspl_OilWrnThresOfsExs_inl(void);

/* Fuel quantity in tank information to ASW */
static void DsplECU_Dspl_DsplFlTnkQnt(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);

/* Fuel tank warning information to ASW */
static inline void DsplECU_Dspl_DsplFlTnkWarn_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);

/* Vehicle velocity information to ASW */
static void DsplECU_Dspl_DsplVehV(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);

/* Unit of displayed velocity Information to ASW */
static void DsplECU_Dspl_DsplVelInMiles(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);

/* Unit of displayed velocity Information to ASW */
static void DsplECU_Dspl_DsplVelInMilesDrv(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);

/* Unit of displayed velocity Information to ASW */
static void DsplECU_Dspl_DsplVelInMilesMFA(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);

/* CrCtl highline display supported Information to ASW */
static inline void DsplECU_Dspl_DsplHiLine_inl(void);

/* Standing time information to ASW */
static void DsplECU_Dspl_T15Off(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);

/* Wheel circumference to ASW */
static void DsplECU_Dspl_WhlCirc(void);

/* Mileage display information */
static inline void DsplECU_Dspl_MlgDsplUn_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);

/* indication error in ACC */
static void DsplECU_Dspl_DsplACCDsplErr(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif

 /* _DSPLECU_DSPL_PRIV_H */
