/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOSIGIFADAPT_FSC_H
#define RBA_IOSIGIFADAPT_FSC_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigIfAdapt.h"
#include "rba_IoSigIfAdapt_Cfg_Fsc.h"

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------
//=====================================================================================================================
#if ( defined(RBA_IOSIGFSC_INJS_MAX_NR_SIGNALS) && (RBA_IOSIGFSC_INJS_MAX_NR_SIGNALS > 0) )
typedef rba_IoExtFscInjS_xDatasetPhys_tst FscInjS_xDatasetPhys_t;
#endif

#if ( defined(RBA_IOSIGFSC_QCV_MAX_NR_SIGNALS) && (RBA_IOSIGFSC_QCV_MAX_NR_SIGNALS > 0) )
typedef rba_IoExtFscQcv_DSetNormalPhys_tst FscQcv_DSetNormalPhys_t;
typedef rba_IoExtFscQcv_DSetRecapPhys_tst FscQcv_DSetRecapPhys_t;
#endif


//=====================================================================================================================
enum Fsc_diagBitMasks_en
{
    /*---------------------------------------------------------------------------------------------------------*/
    FSC_ST_FLTSCGNDLS    =  RBA_IOSIGFSC_DIAG_FLT_SCGNDLS,    /* Fault: Short circuit to ground on low-side    */
    FSC_ST_FLTSCGNDHS    =  RBA_IOSIGFSC_DIAG_FLT_SCGNDHS,    /* Fault: Short circuit to ground on high-side   */
    FSC_ST_FLTUBOOST     =  RBA_IOSIGFSC_DIAG_FLT_UBOOST,     /* Fault: DCDC Boost voltage monitoring          */
    FSC_ST_FLTSCGNDBANK  =  RBA_IOSIGFSC_DIAG_FLT_SCGNDBANK,  /* Fault: No pin-pointing for SC to GND on bank  */
    FSC_ST_FLTSCHSLS     =  RBA_IOSIGFSC_DIAG_FLT_SCHSLS,     /* Fault: Short circuit over load                */

    FSC_ST_FLTSCBATLS    =  RBA_IOSIGFSC_DIAG_FLT_SCBATLS,    /* Fault: Short circuit to battery on low-side   */
    FSC_ST_FLTSCBATHS    =  RBA_IOSIGFSC_DIAG_FLT_SCBATHS,    /* Fault: Short circuit to battery on high-side  */
    FSC_ST_FLTSCBATBANK  =  RBA_IOSIGFSC_DIAG_FLT_SCBATBANK,  /* Fault: No pin-pointing for SC to BAT on bank  */
    FSC_ST_FLTOL         =  RBA_IOSIGFSC_DIAG_FLT_OL,         /* Fault: Open load                              */

    FSC_ST_FLTPREDIAG    =  RBA_IOSIGFSC_DIAG_FLT_PREDIAG,    /* Fault: Pre diagnosis                          */
    FSC_ST_FLTAUTODIAG   =  RBA_IOSIGFSC_DIAG_FLT_AUTODIAG,   /* Fault: Auto diagnosis                         */
    FSC_ST_FLTBOOSTGRAD  =  RBA_IOSIGFSC_DIAG_FLT_BOOSTGRAD,  /* Fault: Boost gradient too steep               */
    FSC_ST_FLTDCDC       =  RBA_IOSIGFSC_DIAG_FLT_DCDC,       /* Fault: DCDC over current                      */

    FSC_ST_FLTBOOSTTOUT  =  RBA_IOSIGFSC_DIAG_FLT_BOOSTTOUT,  /* Fault: Boost time-out                         */
    FSC_ST_FLTSPIREQ     =  RBA_IOSIGFSC_DIAG_FLT_SPIREQ,     /* Fault: SPI request rejected                   */
    FSC_ST_FLTSPITX      =  RBA_IOSIGFSC_DIAG_FLT_SPITX,      /* Fault: SPI transmission failed                */

    /*---------------------------------------------------------------------------------------------------------*/
    FSC_ST_TSTDSCGNDLS   =  RBA_IOSIGFSC_DIAG_TSTD_SCGNDLS,   /* Tested: Short circuit to ground on low-side   */
    FSC_ST_TSTDSCGNDHS   =  RBA_IOSIGFSC_DIAG_TSTD_SCGNDHS,   /* Tested: Short circuit to ground on high-side  */
    FSC_ST_TSTDUBOOST    =  RBA_IOSIGFSC_DIAG_TSTD_UBOOST,    /* Tested: DCDC Boost voltage monitoring         */
    FSC_ST_TSTDSCGNDBANK =  RBA_IOSIGFSC_DIAG_TSTD_SCGNDBANK, /* Tested: No pin-pointing for SC to GND on bank */
    FSC_ST_TSTDSCHSLS    =  RBA_IOSIGFSC_DIAG_TSTD_SCHSLS,    /* Tested: Short circuit over load               */

    FSC_ST_TSTDSCBATLS   =  RBA_IOSIGFSC_DIAG_TSTD_SCBATLS,   /* Tested: Short circuit to battery on low-side  */
    FSC_ST_TSTDSCBATHS   =  RBA_IOSIGFSC_DIAG_TSTD_SCBATHS,   /* Tested: Short circuit to battery on high-side */
    FSC_ST_TSTDSCBATBANK =  RBA_IOSIGFSC_DIAG_TSTD_SCBATBANK, /* Tested: No pin-pointing for SC to BAT on bank */
    FSC_ST_TSTDOL        =  RBA_IOSIGFSC_DIAG_TSTD_OL,        /* Tested: Open load                             */

    FSC_ST_TSTDPREDIAG   =  RBA_IOSIGFSC_DIAG_TSTD_PREDIAG,   /* Tested: Pre diagnosis                         */
    FSC_ST_TSTDAUTODIAG  =  RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG,  /* Tested: Auto diagnosis                        */
    FSC_ST_TSTDBOOSTGRAD =  RBA_IOSIGFSC_DIAG_TSTD_BOOSTGRAD, /* Tested: Boost gradient too steep              */
    FSC_ST_TSTDDCDC      =  RBA_IOSIGFSC_DIAG_TSTD_DCDC,      /* Tested: DCDC over current                     */

    FSC_ST_TSTDBOOSTTOUT =  RBA_IOSIGFSC_DIAG_TSTD_BOOSTTOUT  /* Tested: Boost time-out                        */
};


enum Fsc_commonErrors_en
{
#if ( defined(RBA_IOSIGFSC_INJS_MAX_NR_SIGNALS) && (RBA_IOSIGFSC_INJS_MAX_NR_SIGNALS > 0) )
/* FscInjS common errors */
    FSCINJS_POS_CE_SPIINIT      =  RBA_IOEXTFSCINJS_POS_CE_SPIINIT,
    FSCINJS_POS_CE_SPIREQ       =  RBA_IOEXTFSCINJS_POS_CE_SPIREQ,
    FSCINJS_POS_CE_SPITX        =  RBA_IOEXTFSCINJS_POS_CE_SPITX,
    FSCINJS_POS_CE_VALDIFF      =  RBA_IOEXTFSCINJS_POS_CE_VALDIFF,
#endif

#if ( defined(RBA_IOSIGFSC_QCV_MAX_NR_SIGNALS) && (RBA_IOSIGFSC_QCV_MAX_NR_SIGNALS > 0) )
/* FscQcv common errors */
    FSCQCV_POS_CE_SPIINIT       =  RBA_IOEXTFSCQCV_POS_CE_SPIINIT,
    FSCQCV_POS_CE_SPIREQ        =  RBA_IOEXTFSCQCV_POS_CE_SPIREQ,
    FSCQCV_POS_CE_SPITX         =  RBA_IOEXTFSCQCV_POS_CE_SPITX,
    FSCQCV_POS_CE_VALDIFF       =  RBA_IOEXTFSCQCV_POS_CE_VALDIFF,
#endif

    FSC_NO_COMMON_ERRORS_DEFINED_FOR_ADAPTER /* don't remove! */
};


//=====================================================================================================================
LOCAL_INLINE uint32  Fsc_CmplxGetDiagFunc( Fsc_Signal_t xSignal_en );
LOCAL_INLINE uint32  Fsc_CmplxGetConfigFunc( Fsc_Signal_t xSignal_en );

LOCAL_INLINE boolean Fsc_CmplxInitVar( Fsc_Signal_t xSignal_en, sint32 xInitVal_s32 );
LOCAL_INLINE boolean Fsc_CmplxSetVar( Fsc_Signal_t xSignal_en, sint32 xSetVal_s32 );
LOCAL_INLINE boolean Fsc_CmplxGetVar( Fsc_Signal_t xSignal_en, sint32* xVal_ps32 );
LOCAL_INLINE boolean Fsc_CmplxInitDSet( Fsc_Signal_t xSignal_en, void* xDataSource_pv );
LOCAL_INLINE boolean Fsc_CmplxSetDSet( Fsc_Signal_t xSignal_en, void* xDataSource_pv );
LOCAL_INLINE boolean Fsc_CmplxGetDSet( Fsc_Signal_t xSignal_en, void* xDataDest_pv );

LOCAL_INLINE uint32  Fsc_CmplxGetDiag( Fsc_Signal_t xSignal_en );
LOCAL_INLINE uint32  Fsc_CmplxGetConfig( Fsc_Signal_t xSignal_en );


//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
/*!
 * \brief MEDC17 legacy API for ...........
 *
 * \param [in] Identifies for the correct routing
 *
 * \retval TRUE     successfully
 * \retval FALSE    not possible
 */

LOCAL_INLINE uint32  Fsc_CmplxGetDiagFunc( Fsc_Signal_t xSignal_en )
{
    uint32 DiagInfo_u32 = 0;
    Std_ReturnType retval_uo = rba_IoSigFsc_CmplxGetDiag( (rba_IoSigFsc_Signal_ten) xSignal_en, &DiagInfo_u32 );
    return((E_OK != retval_uo) ? 0x00 : DiagInfo_u32);
}

/*!
 * \brief MEDC17 legacy API for ...........
 *
 * \param [in] Identifies for the correct routing
 *
 * \retval TRUE     successfully
 * \retval FALSE    not possible
 */

LOCAL_INLINE uint32  Fsc_CmplxGetConfigFunc( Fsc_Signal_t xSignal_en )
{
    sint32 ConfigInfo_s32 = 0;
    Std_ReturnType retval_uo = rba_IoSigFsc_CmplxGetConfig( (rba_IoSigFsc_Signal_ten) xSignal_en, &ConfigInfo_s32 );
    return((E_OK != retval_uo) ? 0x00 : (uint32)ConfigInfo_s32);
}


//---------------------------------------------------------------------------------------------------------------------
//.....................................................................................................................
LOCAL_INLINE boolean Fsc_CmplxInitVar( Fsc_Signal_t xSignal_en, sint32 xInitVal_s32 )
{
    Std_ReturnType retval_uo = rba_IoSigFsc_CmplxInitVar( (rba_IoSigFsc_Signal_ten) xSignal_en, xInitVal_s32 );
    return((E_OK != retval_uo) ? FALSE : TRUE);
}

LOCAL_INLINE boolean Fsc_CmplxSetVar( Fsc_Signal_t xSignal_en, sint32 xSetVal_s32 )
{
    Std_ReturnType retval_uo = rba_IoSigFsc_CmplxSetVar( (rba_IoSigFsc_Signal_ten) xSignal_en, xSetVal_s32 );
    return((E_OK != retval_uo) ? FALSE : TRUE);
}

LOCAL_INLINE boolean Fsc_CmplxGetVar( Fsc_Signal_t xSignal_en, sint32* xVal_ps32 )
{
    Std_ReturnType retval_uo = rba_IoSigFsc_CmplxGetVar( (rba_IoSigFsc_Signal_ten) xSignal_en, xVal_ps32 );
    return((E_OK != retval_uo) ? FALSE : TRUE);
}

//.....................................................................................................................
LOCAL_INLINE boolean Fsc_CmplxInitDSet( Fsc_Signal_t xSignal_en, void* xDataSource_pv )
{
    Std_ReturnType retval_uo = rba_IoSigFsc_CmplxInitDSet( (rba_IoSigFsc_Signal_ten) xSignal_en, xDataSource_pv );
    return((E_OK != retval_uo) ? FALSE : TRUE);
}

LOCAL_INLINE boolean Fsc_CmplxSetDSet( Fsc_Signal_t xSignal_en, void* xDataSource_pv )
{
    Std_ReturnType retval_uo = rba_IoSigFsc_CmplxSetDSet( (rba_IoSigFsc_Signal_ten) xSignal_en, xDataSource_pv );
    return((E_OK != retval_uo) ? FALSE : TRUE);
}

LOCAL_INLINE boolean Fsc_CmplxGetDSet( Fsc_Signal_t xSignal_en, void* xDataDest_pv )
{
    Std_ReturnType retval_uo = rba_IoSigFsc_CmplxGetDSet( (rba_IoSigFsc_Signal_ten) xSignal_en, xDataDest_pv );
    return((E_OK != retval_uo) ? FALSE : TRUE);
}

//.....................................................................................................................
LOCAL_INLINE uint32  Fsc_CmplxGetDiag( Fsc_Signal_t xSignal_en )
{
    uint32 diagInfo_u32 = 0;
    Std_ReturnType retval_uo = rba_IoSigFsc_CmplxGetDiag( (rba_IoSigFsc_Signal_ten) xSignal_en, &diagInfo_u32);
    return((E_OK != retval_uo) ? 0x00 : diagInfo_u32);
}


//.....................................................................................................................
LOCAL_INLINE uint32  Fsc_CmplxGetConfig( Fsc_Signal_t xSignal_en )
{
    sint32 configInfo_s32 = 0;
    Std_ReturnType retval_uo = rba_IoSigFsc_CmplxGetConfig( (rba_IoSigFsc_Signal_ten) xSignal_en, &configInfo_s32);
    return((E_OK != retval_uo) ? 0x00 : (uint32)configInfo_s32);
}

#endif

//! @}
