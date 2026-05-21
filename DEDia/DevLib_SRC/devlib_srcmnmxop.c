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
 * $History___: 
 * 
 * 
 * $ 
 * 
 ************************************************************************* 
 </RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"                         /* Common header for the project                      */
#include "devlib_src_inf.h"                 /* interface/imports header                           */

/**************************************************************************************************/
/* Function Name        : DevLib_SRCMnMxOp()                                                      */
/* Function description : Device library to perform SRC-Min, SRC-Max and Transformation           */
/*                          --                                                                    */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                        uRaw                 Raw input in voltage                               */
/*                        FId_SRC              Fid to inhibit SRC opetation                       */
/*                        DFC_SRCMin           Fault Code for SRC Min                             */
/*                        DFC_SRCMax           Fault Code for SRC Max                             */
/*                        DFC_SRCOpn           Fault Code for SRC Open                            */
/*                        ptrSRC               Pointer to SRC data structure                      */
/*                             -uMin_C         Threshold for SRC-Min detection                    */
/*                             -uMax_C         Threshold for SRC-Max detection                    */
/*                             -uOpn_C         Threshold for SRC-Opn detection                    */
/*                        Tansf_CUR            Transformation curve for Raw -> Phy                */
/*                        T0                   Sampling time                                      */
/* Return value         : Name                 Description                                        */
/*                        Physical value                                                          */
/**************************************************************************************************/
sint16 DevLib_SRCMnMxOp(sint16 uRaw
                   ,DSM_DFCType DFC_SRCMin
                   ,DSM_DFCType DFC_SRCMax
                   ,DSM_DFCType DFC_SRCOpn
                   ,const DevLib_SRCDataMnMxOp* ptrSRCData
                   ,const SrvX_CurveS16_t Transf_CUR
                   ,sint32 T0)
{
    sint16 tmp_misra; /* Temporary local variable used to eliminate MISRA warning */

    /* perform the SRC_Min error check and error debouncing */
    /* MISRA RULE 43 VIOLATION: In DSM DT is defined as uint32 it should be used as sint32
    as per guidelines - sint32 in recommended in DE and Return value is not required */
    tmp_misra = (sint16)DSM_DebRepCheck(DFC_SRCMin
                    ,((uRaw < ptrSRCData->uMin_C) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                    ,0
                    ,T0);

    /* perform the SRC_Open error check and error debouncing */
    /* MISRA RULE 43 VIOLATION: In DSM DT is defined as uint32 it should be used as sint32
    as per guidelines - sint32 in recommended in DE and Return value is not required */
    tmp_misra = (sint16)DSM_DebRepCheck( DFC_SRCOpn
                    ,((((uRaw > ptrSRCData->uOpn_C)!=FALSE)&&((uRaw <= ptrSRCData->uMax_C)!=FALSE))
                     ?DSM_CHECK_RESULT_DEF
                     :DSM_CHECK_RESULT_OK)
                    ,0
                    ,T0);

    /* perform the SRC_Max error check and error debouncing */
    /* MISRA RULE 43 VIOLATION: In DSM DT is defined as uint32 it should be used as sint32
    as per guidelines - sint32 in recommended in DE and Return value is not required */
    tmp_misra = (sint16)DSM_DebRepCheck(DFC_SRCMax
                    ,((uRaw > ptrSRCData->uMax_C) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                    ,0
                    ,T0);

    /* This function is called to avoid the MISRA warning that the local variable is
    never used. This function does nothing. */
    PARAM_UNUSED(tmp_misra);

    /* transformation electrical -> physical value */
    return SrvX_IpoCurveS16((sint32) uRaw, Transf_CUR);
}
