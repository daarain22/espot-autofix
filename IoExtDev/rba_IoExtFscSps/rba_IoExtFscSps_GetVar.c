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

#ifdef RBA_IOEXTFSCSPS_ACTIVE
/*
 ***********************************************************************************************************************
 * Code
 ***********************************************************************************************************************
 */

#if ( RBA_IOEXTFSCSPS_NUMIDX_ADC > 0 )
/**
 *****************************************************************************************************
 * \brief   rba_IoExtFscSps_GetVarPar - get variable which is a parameter
 *
 *          The only possible action up to now is a read of a current value.
 *          Depending on the GetVar id the corresponding sub function is called
 *          ( only rba_IoExtFscSps_GetVarCurr possible )
 *
 * \param [in]  idGetVar_u16 - index of GetVar signal
 *        [out] xCurr_ps32   - pointer to result data buffer
 *
 * \return  Std_ReturnType
 ******************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
Std_ReturnType rba_IoExtFscSps_GetVarPar( uint16    idGetVar_u16 ,
                                          sint32  * xCurr_ps32
                                        )
{
    const rba_IoExtFscSps_GetVarFix_tst  * GetVar_pcst;
    Std_ReturnType                         staExec_en = E_NOT_OK;
    /*------------------------------------------------------------------------------------------- */

    /* Make sure we are initialized */
    if( RBA_IOEXTFSCSPS_STATE_INIEND <= rba_IoExtFscSps_State_en )
    {
        /* Make sure we get valid input parameter */
        if(    ( rba_IoExtFscSps_PbPtr_pcst->GetVar_cpcast    != NULL_PTR     )
            && ( rba_IoExtFscSps_PbPtr_pcst->maxidxGetVar_u16 >= idGetVar_u16 )
            && ( xCurr_ps32 != NULL_PTR )
          )
        {
            /* setup pointer to GetVar control structures */
            GetVar_pcst = &rba_IoExtFscSps_PbPtr_pcst->GetVar_cpcast[idGetVar_u16];

            /* Make sure the GetVar index is valid for this config set */
            if( NULL_PTR != GetVar_pcst->getVar_cfp )
            {
                /* execute GetVar depending on the configured GetVar type */
                staExec_en = GetVar_pcst->getVar_cfp(idGetVar_u16, xCurr_ps32);
            }
        }
    }
    /* -------------------------------------------------------------------------------------------------- */
    /* error during interface execution - set internal error bit                                          */
    /* - GetVar cannot be executed                                                                        */
    /* - input parameter id is not supported in this config set                                           */
    /* - input parameter id is out of range                                                               */
    /* - interface called before driver is ready                                                          */
    /* -------------------------------------------------------------------------------------------------- */
    if ( E_OK != staExec_en )
    {
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_GETVAR,
                                        RBA_IOEXTFSCSPS_ERROR_GETVAR_POS);
    }

    return(staExec_en);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"


/**
 *********************************************************************************************************************
 * \brief       rba_IoExtFscSps_GetVarCurr
 *
 *              return current(ma) of the selected sense. The current is a snapshot value.
 *              Depending on the configuration it can be the current over more than on stage.
 *
 *
 * \param [in]  idGetVar_u16 - index of GetVar signal
 *        [out] xCurr_ps32   - pointer to result data buffer
 *
 * \return      Std_ReturnType
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
Std_ReturnType rba_IoExtFscSps_GetVarCurr( uint16    idGetVar_u16 ,
                                           sint32  * xCurr_ps32
                                          )
{
    /* no check of postbuild pointer required because it is already done in rba_IoExtFscSps_GetVarPar */
    /* no check of signal id         required because it is already done in rba_IoExtFscSps_GetVarPar */
    const rba_IoExtFscSps_GetVarFix_tst  * const GetVar_pcst = &rba_IoExtFscSps_PbPtr_pcst->GetVar_cpcast[idGetVar_u16];
    const rba_IoExtFscSps_DevFix_tst     * const Dev_pcst    = &rba_IoExtFscSps_PbPtr_pcst->Dev_cpcast[GetVar_pcst->idxDev_cu8];
    const rba_IoExtFscSps_AdcFix_tst     * const Adc_pcst    = &Dev_pcst->Adc_cpcast[GetVar_pcst->idxSense_cu8];
          rba_IoExtFscSps_AdcVar_tst     *       Adc_pst     = &Dev_pcst->Adc_cpast[GetVar_pcst->idxSense_cu8];
          uint16                                 xAdc_u16;

    /* -------------------------------------------------------------------------------------- */
    /* get the current value and clear the new indication afterwards                          */
    /* -------------------------------------------------------------------------------------- */
    SchM_Enter_rba_IoExtFscSps_Curr();
    xAdc_u16          =  Adc_pst->Adc_u16;                        // get raw ADC value - with new flag
    Adc_pst->Adc_u16 &= (uint16)~RBA_IOEXTFSCSPS_CURR_NEW_MSK;    // clear only new flag - internal usage
    SchM_Exit_rba_IoExtFscSps_Curr();

    /* -------------------------------------------------------------------------------------- */
    /* calculate milliampere out of the Dac8 value                                            */
    /* -------------------------------------------------------------------------------------- */
    *xCurr_ps32 = rba_IoExtFscSrv_Dac8Val2MilliAmpere( (uint8)(0xffu & xAdc_u16), // Dac8Val
                                                       Adc_pcst->milliOhm_u16,    // milliOhm
                                                       Adc_pcst->milliGain_u16    // milliGain
                                                     );
    return ( E_OK );
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

//#if ( RBA_IOEXTFSCSPS_NUMIDX_ADC > 0 )
#endif
//#ifdef RBA_IOEXTFSCSPS_ACTIVE
#endif
