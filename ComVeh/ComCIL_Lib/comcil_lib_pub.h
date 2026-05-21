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

#ifndef _COMCLIL_LIB_H
#define _COMCLIL_LIB_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      Header file for ComCIL library functions
 *
 * \scope
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "dsm.h"
#include "frm.h"
#include "can.h"


/*
 ***************************************************************************************************
 * Prototypes for Library Functions
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START
sint16 ComCIL_TransCANTRQ2TRQ( sint16 trqVal_s16,
                               const uint8 dCalcMode_u8,
                               const uint16 trqMax_u16,
                               const sint16 trqUnFltLtd_s16,
                               const sint16 trqCnvInr_s16,
                               const sint16 trqLos_s16,
                               const sint16 rTrq_s16,
                               const sint16 rTrqDfftl_s16 );

sint32 ComCIL_TransCANTRQ2TRQHIGH( sint16 trqVal_s16,
                                   const uint8  dCalcMode_u8,
                                   const uint16 trqMax_u16,
                                   const sint16 trqUnFltLtd_s16,
                                   const sint16 trqCnvInr_s16,
                                   const sint16 trqLos_s16,
                                   const sint16 rTrq_s16,
                                   const sint16 rTrqDffl_s16 );

uint8 ComCIL_RepSignalQuality(uint8 FrmBitIdx_u8,
                              bool stTDiagStart_b,
                              const DSM_FIdType *FIdFrz_ps,
                              const DSM_FIdType *FIdDfl_ps,
                              const DSM_DSQType *DSQ_ps,
                              bool stSigErr_b,
                              const DSM_DFCType *DFCErrPat_ps );

uint8 ComCIL_RepSignalQualityEx(uint8 FrmBitIdx_u8,
                                bool stTDiagStart_b,
                                bool  stFIdFrz,
                                bool  stFIdDfl,
                                const DSM_DSQType *DSQ_ps,
                                bool stSigErr_b,
                                const DSM_DFCType *DFCErrPat_ps );

uint8 ComCIL_SetSignalQual( uint8 swtDef_u8,
                            const DSM_FIdType *FIdFrz_ps,
                            const DSM_FIdType *FIdDfl_ps,
                            const DSM_DSQType *DSQ_ps,
                            bool stErrPat_b,
                            const DSM_DFCType *DFCErrPat_ps );

uint8 ComCIL_SetSignalQual2( uint8 swtDef_u8,
                             bool  stFIdFrz,
                             bool  stFIdDfl,
                             const DSM_DSQType *DSQ_ps,
                             bool stErrPat_b,
                             const DSM_DFCType *DFCErrPat_ps );

bool ComCIL_IsFrmReceived(uint8 bitpos_u8);
uint8 ComCIL_IsRxFrmHdlValid(uint8 bitIdx_u8);
uint8 ComCIL_IsTxFrmHdlValid(uint8 bitIdx_u8);
bool ComCIL_EnableDisableRxFrame(uint8 *stFrmEna_pu8, uint8 bitIdx_u8, bool stEna_b);
bool ComCIL_EnableDisableTxFrame(uint8 *stFrmEna_pu8, uint8 bitIdx_u8, bool stEna_b);
void ComCIL_DisblErrCheck(uint8 frmhdl_u8);
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

static inline bool ComCIL_GetFrmEna(const uint8 *stFrmEna, uint8 bitpos_u8);
static inline void ComCIL_SetFrmEna(uint8 *stFrmEna_pu8, uint8 bitpos_u8, bool stEna_b);
static inline bool ComCIL_IsFrmEnaMskZero(const uint8 *stFrmEna_pu8, uint8 arraylen_u8);
void ComCIL_SetTstFlag(const DSM_DFCType *dfcname);
bool ComCIL_GetFrmRxOnce(uint8 FrmBitIdx_u8);


/*
 ***************************************************************************************************
 * Macros
 ***************************************************************************************************
 */

/* macro to check if selected CAN version equals CAN version configured */
#ifndef COM_STCANVEROPT_ENA
#define COM_CANVER_SEL(stCANVer)        ( SrvB_GetBit(Com_stCANVer, (stCANVer)) )
#else
#define COM_CANVER_SEL(stCANVer)        ( COM_STCANVER == stCANVer )
#endif





/*
 ***************************************************************************************************
 * modes for TRQ calculation library functions
 ***************************************************************************************************
 */
enum
{
    /* modes for calculation of received torque over CAN into inner, clutch or wheel torque */
                                               /* INPUT TORQUE:    | OUTPUT  TORQUE:        */
    COMCIL_REL2INR = 0,                        /* relative inner   | absolute inner         */
    COMCIL_REL2CLTH,                           /* relative inner   | clutch-input           */
    COMCIL_REL2WHL,                            /* relative inner   | wheel torque           */
    COMCIL_INR2CLTH,                           /* absolute inner   | clutch-input           */
    COMCIL_INR2WHL,                            /* absolute torque  | wheel torque           */

    /* modes for calculation of received torque over CAN into high resolution wheel torque  */
                                               /* INPUT TORQUE:    | OUTPUT  TORQUE:        */
    COMCIL_REL2WHLHIGH,                        /* relative inner   | high res. wheel torque */
    COMCIL_INR2WHLHIGH                         /* absolute torque  | high res. wheel torque */
};


/*
 ***************************************************************************************************
 * values to set DSQ depending on CAN error status
 ***************************************************************************************************
 */
enum
{
    COMCIL_SWTDEF_PREMFROZEN = 0,              /* set DSQ to DSM_QUAL_PREMFROZEN on temporary */
                                               /* CAN error */
    COMCIL_SWTDEF_DEFAULT                      /* set DSQ to DSM_QUAL_DEFAULT on temporary    */
                                               /* CAN error */
};


/*
 ***************************************************************************************************
 * retrun values for ComCIL_IsRxFrmHdlValid/ComCIL_IsTxFrmHdlValid
 ***************************************************************************************************
 */
enum
{
    COMCIL_FRMHDL_VALID = 0,
    COMCIL_FRMHDL_INVALID,
    COMCIL_FRMHDL_NOCANBUF,
};

/*
 ***************************************************************************************************
 * define to set DSQ on init value
 ***************************************************************************************************
 */
#define COMCIL_QUAL_OK          DSM_QUAL_ALL_OK
#define COMCIL_QUAL_INIT        DSM_QUAL_1
#define COMCIL_QUAL_PREMFROZEN  DSM_QUAL_PREMFROZEN
#define COMCIL_QUAL_DEFAULT     DSM_QUAL_DEFAULT


#endif /* #define _COMCLIL_LIB_H */
