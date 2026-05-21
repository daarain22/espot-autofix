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

#ifndef _DIUMPR_PRIV_H                                 /* protect multiple includes              */
#define _DIUMPR_PRIV_H

/**
 ***************************************************************************************************
 * \moduledescription
 * Diagnostic In Use Monitor Performance Ratio
 *
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

#define DIUMPR_BYTSIZECLB    (((DIUMPR_NUMRATCLB - 1u) >> 4u) + 1u)
#define DIUMPR_BYTSIZECFG    (((DIUMPR_NUMRATCFG - 1u) >> 4u) + 1u)

/* Macros used for Final flag */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DIUMPR_GetNumCmplClb(idxRat)  (((DIUMPR_stNumCmplClb[((idxRat) >> 4u)]) >> ((idxRat) & 0xFu)) & 0x01u)

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DIUMPR_GetNumCmplCfg(idxRat)  (((DIUMPR_stNumCmplCfg[((idxRat) >> 4u)]) >> ((idxRat) & 0xFu)) & 0x01u)

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DIUMPR_GetPhyActvnClb(idxRat)  (((DIUMPR_stPhyActvnClb[((idxRat) >> 4u)]) >> ((idxRat) & 0xFu)) & 0x01u)

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DIUMPR_GetPhyActvnCfg(idxRat)  (((DIUMPR_stPhyActvnCfg[((idxRat) >> 4u)]) >> ((idxRat) & 0xFu)) & 0x01u)

/*
 ***************************************************************************************************
 * variables
 ***************************************************************************************************
 */
__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
extern const uint16   DIUMPR_idxRID2FID[];
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END

MEMLAY_USE_ENVRAM(extern uint16, DIUMPR_ctNum[]);
MEMLAY_USE_ENVRAM(extern uint16, DIUMPR_ctDenom[]);
MEMLAY_USE_ENVRAM(extern uint16, DIUMPR_ctGenDenom);
MEMLAY_USE_ENVRAM(extern uint16, DIUMPR_ctIgn);
MEMLAY_USE_ENVRAM(extern uint16, DIUMPR_ctIgnFuEng);

__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
extern       uint32   DIUMPR_stEnaDenom;
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
extern       uint16   DIUMPR_tiVehSpdCum;
extern       uint16   DIUMPR_tiVehSpdCumPDTC;
extern       uint16   DIUMPR_tiEngLdCum;
extern       uint16   DIUMPR_tiEngLdCumPDTC;
extern       uint16   DIUMPR_tiEngOpCum;
extern       uint16   DIUMPR_tiEngOpCumPDTC;
extern       uint16   DIUMPR_tiIdl;
extern       uint16   DIUMPR_tiIdlPDTC;
extern       uint16   DIUMPR_tiEngStrtCum;
extern       uint16   DIUMPR_tiEvapDenEngStrtDelay;
extern       uint16   DIUMPR_tiCldStrtDenEngStrtDelay;
extern       uint16   DIUMPR_tiFuEngOpCum;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
extern       uint8    DIUMPR_stScanRatios;
extern       uint8    DIUMPR_stEvapMon;
extern       uint8    DIUMPR_stCldStrtMon;
extern       uint8    DIUMPR_stEvapMonCmpl;
extern       uint8    DIUMPR_stCldStrtMonCmpl;
extern       uint8    DIUMPR_tiFuEngIgn;
extern       bool    DIUMPR_stPDTCDrvgCycOld;
extern       bool    DIUMPR_stGenDenomInhOld;
extern       bool    DIUMPR_stEnaDenomOld;
extern       bool    DIUMPR_stEvapDenCmplInh;
extern       bool    DIUMPR_stEvapDenCmplOld;
extern       bool    DIUMPR_stEvapDenCmplInhOld;
extern       bool    DIUMPR_stCldStrtDenCmplInh;
extern       bool    DIUMPR_stCldStrtDenCmplOld;
extern       bool    DIUMPR_stCldStrtDenCmplInhOld;
extern bool DIUMPR_stEvapDen;
extern bool DIUMPR_stCldStrtDen;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
extern       uint8    DIUMPR_state[];
extern       uint8    DIUMPR_tiSigActv[];
extern       uint8    DIUMPR_tiContActv[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
extern       uint16   DIUMPR_rValRatMin[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
extern       uint8    DIUMPR_numIndGrp[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
extern       uint16   DIUMPR_rMBGrp[];
extern       uint16   DIUMPR_ctNumMBGrp[];
extern       uint16   DIUMPR_ctDenomMBGrp[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
extern       uint8    DIUMPR_St[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END

__PRAGMA_USE__dsm__50ms_1s__RAM__x32__START
extern       sint32   DIUMPR_lRef10m;
__PRAGMA_USE__dsm__50ms_1s__RAM__x32__END
MEMLAY_USE_ENVRAM(extern uint16, DIUMPR_Num[]);
MEMLAY_USE_ENVRAM(extern uint16, DIUMPR_Den[]);
MEMLAY_USE_ENVRAM(extern sint32, DIUMPR_500MDlRef);
MEMLAY_USE_ENVRAM(extern uint8,  DIUMPR_st500MD[]);
MEMLAY_USE_ENVRAM(extern uint8,  DIUMPR_state500MD[]);
MEMLAY_USE_ENVRAM(extern uint32, DIUMPR_dstSnceDIUMPRRstInt);    /* Internal Counter DIUMPR_dstSnceDIUMPRRst */
MEMLAY_USE_ENVRAM(extern uint16, DIUMPR_stNumCmplClb[]);
MEMLAY_USE_ENVRAM(extern uint16, DIUMPR_stNumCmplCfg[]);
MEMLAY_USE_ENVRAM(extern uint16, DIUMPR_stPhyActvnClb[]);
MEMLAY_USE_ENVRAM(extern uint16, DIUMPR_stPhyActvnCfg[]);
/* _DIUMPR_PRIV_H                                                                                */
#endif
