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

#ifndef _DEVLIB_SRC_PUB_H
#define _DEVLIB_SRC_PUB_H


/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */
typedef struct
{
    sint16 uMin_C;          /* Threshold for SRC -Min detection */
    sint16 uMax_C;          /* Threshold for SRC -Max detection */
} DevLib_SRCDataMnMx;

typedef struct
{
    sint16 SRC_uMin;          /* Threshold for SRC -Min detection */
    sint16 SRC_uMax;          /* Threshold for SRC -Max detection */
} DevLib_SRCDataMnMx_STR;

typedef struct
{
    sint16 uMin_C;          /* Threshold for SRC -Min detection */
    sint16 uMax_C;          /* Threshold for SRC -Max detection */
    sint16 uOpn_C;          /* Threshold for SRC -Open detection */
} DevLib_SRCDataMnMxOp;

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__devlib__HighSpeed__START
sint16 DevLib_SRCMnMx( sint16 uRaw
                      ,DSM_DFCType DFC_SRCMin
                      ,DSM_DFCType DFC_SRCMax
                      ,const DevLib_SRCDataMnMx* ptrSRCData
                      ,const SrvX_CurveS16_t Transf_CUR
                      ,sint32 T0);

sint16 DevLib_SRCMnMxOp( sint16 uRaw
                        ,DSM_DFCType DFC_SRCMin
                        ,DSM_DFCType DFC_SRCMax
                        ,DSM_DFCType DFC_SRCOpn
                        ,const DevLib_SRCDataMnMxOp* ptrSRCData
                        ,const SrvX_CurveS16_t Transf_CUR
                        ,sint32 T0);
__PRAGMA_USE__CODE__devlib__HighSpeed__END

#endif
