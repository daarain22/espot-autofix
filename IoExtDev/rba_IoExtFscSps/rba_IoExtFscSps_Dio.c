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
/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "rba_IoExtFscSps_Prv.h"

#ifdef RBA_IOEXTFSCSPS_GENERAL_DIO_STD_ON

#if ( (defined RBA_IOEXTFSCSPS_ACTIVE) && ( RBA_IOEXTFSCSPS_NUMIDX_DIO > 0 ) )
/*
 ***********************************************************************************************************************
 * local Function prototypes
 ***********************************************************************************************************************
 */
#define RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_DioGet      (rba_IoSigDio_idSignal_tu16    idSignal_u16,
                                                   rba_IoSigDio_stSignal_ten  *  stSignal_pen);
static Std_ReturnType rba_IoExtFscSps_DioSet      (rba_IoSigDio_idSignal_tu16    idSignal_u16,
                                                   rba_IoSigDio_stSignal_ten     stSignal_en);
static Std_ReturnType rba_IoExtFscSps_DioSwitchOff(rba_IoSigDio_idSignal_tu16    idSignal_u16);
static Std_ReturnType rba_IoExtFscSps_DioSetDir   (rba_IoSigDio_idSignal_tu16    idSignal_u16,
                                                   rba_IoSigDio_stDirection_ten  stDirection_en);
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

 /*
 ***********************************************************************************************************************
 * Constants
 ***********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"
const rba_IoSigDio_DeviceInterface_tst rba_IoExtFscSps_DioInterface_cst =
{
    &rba_IoExtFscSps_DioGet,
    &rba_IoExtFscSps_DioSet,
    &rba_IoExtFscSps_DioSwitchOff,
    &rba_IoExtFscSps_DioSetDir
};
#define  RBA_IOEXTFSCSPS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"

/*
 ***********************************************************************************************************************
 * Code
 ***********************************************************************************************************************
 */

/**
 **************************************************************************************************************
 * \brief   rba_IoExtFscSps_DioGet - interface not supported
 *
 * \param   rba_IoSigDio_idSignal_tu16   idSignal_u16,
 * \param   rba_IoSigDio_stSignal_ten   *stSignal_en,
 *
 * \return  Std_ReturnType --> return always E_NOT_OK
 ***************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
/* MR12 RULE 8.13 VIOLATION: interface is defined and must not be changed */
static Std_ReturnType rba_IoExtFscSps_DioGet(  rba_IoSigDio_idSignal_tu16    idSignal_u16,
                                               rba_IoSigDio_stSignal_ten   * stSignal_pen
                                            )
{
    /*------------------------------------------------------------------------------------------- */
    rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_DIOGET,
                                    RBA_IOEXTFSCSPS_ERROR_DIOGET_POS);
    (void) idSignal_u16;
    (void) stSignal_pen;
    return(E_NOT_OK);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 *****************************************************************************************************
 * \brief   rba_IoExtFscSps_DioSet - set the Stage to the given value
 *
 *          The output state of the Stage will be changed according the given Parameter
 *          In case of a running test pulse the signal change will be done immediate after the Testpulse.
 *
 * \param   rba_IoSigDio_idSignal_tu16 idSignal_cu16 (e.g.: rba_IoExtFscSpsConf_rba_IoExtFscSps_SignalDio_<signalname> )
 * \param   rba_IoSigDio_stSignal_ten  stSignal_cen  (e.g.: rba_IoSigDio_stActive_e , rba_IoSigDio_stIdle_e )
 *
 * \return  Std_ReturnType
 ******************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_DioSet( rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                              rba_IoSigDio_stSignal_ten  stSignal_en
                                            )
{
    const rba_IoExtFscSps_DioFix_tst  * Dio_pcst;
    Std_ReturnType                      staExec_en = E_NOT_OK;
    /*------------------------------------------------------------------------------------------- */

    /* Make sure we are initialized */
    if( RBA_IOEXTFSCSPS_STATE_INIEND <= rba_IoExtFscSps_State_en )
    {
        /* Make sure we get valid input parameter */
        if(    ( rba_IoExtFscSps_PbPtr_pcst->Dio_cpcast    != NULL_PTR )
            && ( rba_IoExtFscSps_PbPtr_pcst->maxidxDio_u16 >= idSignal_u16 )
          )
        {
            /* setup pointer to dio control structures */
            Dio_pcst = &rba_IoExtFscSps_PbPtr_pcst->Dio_cpcast[idSignal_u16];

            /* Make sure the dio index is valid for this config set */
            if( NULL_PTR != Dio_pcst->dioSet_cfp )
            {
                /* update signal depending on the configured control type (BIT or PIN) */
                staExec_en = Dio_pcst->dioSet_cfp(idSignal_u16, stSignal_en);
            }
        }
    }
    /* -------------------------------------------------------------------------------------------------- */
    /* error during interface execution - set internal error bit                                          */
    /* - dio cannot be set                                                                                */
    /* - input parameter id is not supported in this config set                                           */
    /* - input parameter id is out of range                                                               */
    /* - interface called before driver is ready                                                          */
    /* -------------------------------------------------------------------------------------------------- */
    if ( E_OK != staExec_en )
    {
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_DIOSET,
                                        RBA_IOEXTFSCSPS_ERROR_DIOSET_POS);
    }

    return(staExec_en);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 **********************************************************************************************************
 * \brief   rba_IoExtFscSps_DioSetDir - interface not supported for this device
 *
 * \param   rba_IoSigDio_idSignal_tu16      idSignal_u16,
 * \param   rba_IoSigDio_stDirection_ten    stDirection_en,
 *
 * \return  Std_ReturnType --> return always E_NOT_OK
 ***********************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_DioSetDir( rba_IoSigDio_idSignal_tu16    idSignal_u16,
                                                 rba_IoSigDio_stDirection_ten  stDirection_en)
{
    rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_DIOSETDIR,
                                    RBA_IOEXTFSCSPS_ERROR_DIOSETDIR_POS);

    (void) idSignal_u16;
    (void) stDirection_en;
    return(E_NOT_OK);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 **************************************************************************************************************
 * \brief   rba_IoExtFscSps_DioSwitchOff - bring the stage in a secure state
 *                                         by set them to the idle state (no current at the output)
 *
 *          The output state of the Stage will be changed to idle state
 *          In case of a running test pulse the switch off will overrule the test pulse and abort them
 *          - assumtion 0 =idle, other = active
 *
 * \param   rba_IoSigDio_idSignal_tu16 idSignal_cu16 (e.g.: rba_IoExtFscSpsConf_rba_IoExtFscSps_SignalDio_<signalname> )
 *
 * \return  Std_ReturnType
 ****************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_DioSwitchOff( rba_IoSigDio_idSignal_tu16 idSignal_u16 )
{
    Std_ReturnType  staExec_en = E_NOT_OK; // needed in case of error to see the bit
    /*------------------------------------------------------------------------------------------- */

    /* route the command to normal DioSet with Signal level Idle */
    staExec_en = rba_IoExtFscSps_DioSet( idSignal_u16, rba_IoSigDio_stIdle_e );

    /* -------------------------------------------------------------------------------------------------- */
    /* error during interface execution - set internal error bit                                          */
    /* - dio cannot be set to idle level                                                                  */
    /* -------------------------------------------------------------------------------------------------- */
    if ( E_OK != staExec_en )
    {
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_DIOSWITCHOFF,
                                        RBA_IOEXTFSCSPS_ERROR_DIOSWITCHOFF_POS);
    }

    return(staExec_en);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

//#if ( (defined RBA_IOEXTFSCSPS_ACTIVE) &&(  RBA_IOEXTFSCSPS_NUMIDX_DIO > 0 ) )
#else

#define  RBA_IOEXTFSCSPS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"
const rba_IoSigDio_DeviceInterface_tst rba_IoExtFscSps_DioInterface_cst =
{
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
};
#define  RBA_IOEXTFSCSPS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"

//#if ( (defined RBA_IOEXTFSCSPS_ACTIVE) &&(  RBA_IOEXTFSCSPS_NUMIDX_DIO > 0 ) )
#endif

//#ifdef RBA_IOEXTFSCSPS_GENERAL_DIO_STD_ON
#endif
