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
 * Global variables
 ***********************************************************************************************************************
 */

#define RBA_IOEXTFSCSPS_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"
const rba_IoExtFscSps_PbFix_tst * rba_IoExtFscSps_PbPtr_pcst;
#define RBA_IOEXTFSCSPS_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"

#define RBA_IOEXTFSCSPS_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"
rba_IoExtFscSps_State_ten rba_IoExtFscSps_State_en = RBA_IOEXTFSCSPS_STATE_POWER_ON;
#define RBA_IOEXTFSCSPS_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"

#define RBA_IOEXTFSCSPS_START_SEC_VAR_INIT_32
#include "rba_IoExtFscSps_MemMap.h"
uint32  rba_IoExtFscSps_Error_u32 = 0;
#define RBA_IOEXTFSCSPS_STOP_SEC_VAR_INIT_32
#include "rba_IoExtFscSps_MemMap.h"

/*
 ***********************************************************************************************************************
 * Code
 ***********************************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief rba_IoExtFscSps_Init - Select post build configuration pointer
 *
 * \ingroup grp_Proc_Init
 *
 * \param [in] PBidx_cpu32
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
void rba_IoExtFscSps_Init(const rba_IoExtFscSps_ConfigType * const idxPbConfig_cpcu32)
{
    uint16                             i;                    // loop counter
    Std_ReturnType                     staExec_en = E_NOT_OK;
    /* -------------------------------------------------------------------------------------------------- */

    /* Make sure we are called after power on */
    if (  ( RBA_IOEXTFSCSPS_STATE_POWER_ON == rba_IoExtFscSps_State_en )
        &&( NULL_PTR                       != idxPbConfig_cpcu32 )
       )
    {
        /* Check if given PB variant is valid */
        if ( RBA_IOEXTFSCSPS_NUMIDX_PB > *idxPbConfig_cpcu32 )
        {
            /* setup configuration set pointer */
            rba_IoExtFscSps_PbPtr_pcst = &rba_IoExtFscSps_Pb_cast[*idxPbConfig_cpcu32];

            #if ( RBA_IOEXTFSCSPS_NUMIDX_DIO > 0 )
                /*------------------------------------------------------------------------------------------- */
                /* copy the DIO ini values from FLASH to RAM                                                  */
                /*------------------------------------------------------------------------------------------- */
                for (i = 0; i <= rba_IoExtFscSps_PbPtr_pcst->maxidxDio_u16; i++)
                {
                    /* source pointer */
                    const rba_IoExtFscSps_DioFix_tst * Dio_pcst = &rba_IoExtFscSps_PbPtr_pcst->Dio_cpcast[i];
                    /* destination  pointer  */
                    rba_IoExtFscSps_DioVar_tst * Dio_pst        = &rba_IoExtFscSps_Dio_ast[i];

                    /* copy action */
                    Dio_pst->stSignal_en = Dio_pcst->stIniVal_en;
                }
            //#if ( RBA_IOEXTFSCSPS_NUMIDX_DIO > 0 )
            #endif

            #if ( RBA_IOEXTFSCSPS_NUMIDX_PWM > 0 )
            /*------------------------------------------------------------------------------------------- */
            /* copy the PWM initram values from FLASH to RAM                                              */
            /*------------------------------------------------------------------------------------------- */
            for (i = 0; i <= rba_IoExtFscSps_PbPtr_pcst->maxidxPwm_u16; i++)
            {
                /* source pointer */
                const rba_IoExtFscSps_PwmFix_tst * Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[i];
                /* destination  pointer  */
                rba_IoExtFscSps_PwmVar_tst * Pwm_pst        = &rba_IoExtFscSps_Pwm_ast[i];

                /* copy action */
                Pwm_pst->tiPeriod_tu32 = Pwm_pcst->tiPeriod_tu32;
                Pwm_pst->ratDuty_tu16  = Pwm_pcst->ratDuty_tu16;
            }
            //#if ( RBA_IOEXTFSCSPS_NUMIDX_PWM > 0 )
            #endif

            /* set init finished indication */
            rba_IoExtFscSps_State_en = RBA_IOEXTFSCSPS_STATE_INIT;

            staExec_en = E_OK;
        }
    }

    if ( E_OK != staExec_en )
    {
        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - selected configuration set not known                                                             */
        /* - interface called not after power on                                                              */
        /* -------------------------------------------------------------------------------------------------- */
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_INIT,
                                        RBA_IOEXTFSCSPS_ERROR_INIT_POS);
    }

}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 **********************************************************************************************************************
 * \brief   rba_IoExtFscSps_MoInitCheck - check if given pointer is currently active post build set
 *
 * \param   idxPB_cpcu8     Pointer referring to a post-build config set.
 *
 * \return  E_OK            Post-build config set identified by the input pointer is identical to the active config set.
 *          E_NOT_OK        Post-build config set identified by the input pointer is not identical to the active config set
 *                          or is a NULL_PTR.
 **********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
Std_ReturnType rba_IoExtFscSps_MoInitCheck( const rba_IoExtFscSps_ConfigType* idxPB_cpcu8 )
{
    Std_ReturnType staExec_en = E_NOT_OK;

    if(   ( NULL_PTR                   != idxPB_cpcu8)
       && ( rba_IoExtFscSps_PbPtr_pcst == &rba_IoExtFscSps_Pb_cast[*idxPB_cpcu8] )
      )
    {
        /* Post-build config set identified by the input pointer is identical to the active config set */
        staExec_en = E_OK;
    }

    if ( E_OK != staExec_en )
    {
        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* -------------------------------------------------------------------------------------------------- */
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_MOINITCHECK,
                                        RBA_IOEXTFSCSPS_ERROR_MOINITCHECK_POS);
    }

    return staExec_en;
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"



//#ifdef RBA_IOEXTFSCSPS_ACTIVE
#endif
