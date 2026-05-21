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
**********************************************************************************************************************
*! \rba_comp rba_IoDiagAdapt
*! @{
**********************************************************************************************************************
*/

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagAdapt_Pmd.h"
#include "rba_IoDiagAdapt_Pmd_Cfg.h"
#include "rba_IoDiagAdapt_Prv.h"
/* include for access to post build pointer */
#include "rba_IoDiagPs_Prv.h"


#if( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )


#define RBA_IODIAGADAPT_START_SEC_CODE
#include RBA_IODIAGADAPT_MEMMAP_H
/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
/**
 ***************************************************************************************************
 * Pmd_GetErr - Adapt the result code of the Dio_GetErrorInfo() / Pwmout_GetErrorInfo() which is unit32
 *              to the 16 bit value.
 *
 * \param           uint16  idxSignal_u16 Pmd signal index
 * \return          bit16   diagnostic information in Pmd bitmask format
 *
 * Mx17 Pmd format:
 *
 *  +--------------------------------updated since last call (content of return value changed since last call)
 *  | +------------------------------testimpulse finished
 *  | | +----------------------------testimpulse running | diag running | diag requested
 *  | | | +--------------------------testimpulse requested
 *  | | | | +------------------------Testedflag OL
 *  | | | | | +----------------------Testedflag OT
 *  | | | | | | +--------------------Testedflag SCG
 *  | | | | | | | +------------------Testedflag SCB
 *  | | | | | | | | +----------------Error      SPI error
 *  | | | | | | | | | +--------------Error      COM error
 *  | | | | | | | | | | +------------Error      short circuit to ground
 *  | | | | | | | | | | | +----------Error      open load
 *  | | | | | | | | | | | | +--------Error      open load | overtemperature
 *  | | | | | | | | | | | | | +------Error      short circuit to bat | overtemperature
 *  | | | | | | | | | | | | | | +----Error      short circuit to bat | overtemperature | overload
 *  | | | | | | | | | | | | | | | +--Error      short circuit to bat
 *  V V V V V V V V V V V V V V V V
 * +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * | | | | | | | | | | | | | | | | | uint16 (typedef in Mx17 bit16)
 * +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *
*/
FUNC(uint16, RBA_IODIAGADAPT_CODE) Pmd_GetErr( uint16 idSignal_u16 )
{
    /* value 0 means
     * - no tested flags set -> error information is not valid
     * - new flag cleared -> no new information in this error information
     * With this value the caller will take no actions
     */
    uint16 stReturn_u16  = 0;

#if( RBA_IODIAGADAPT_PMD_SIGNAL_COUNT > 0 )
    uint32 stError_u32 = 0;

    /*
     * Deactivate Diagnosis - only GetErrorInfo will be called
     * THEN call diagnosis function - will call correct GetErrorInfo of device
     */
    Std_ReturnType retTmp1_u8 = rba_IoDiagPs_CfgSigDiagDisbl( Pmd_SignalInfo_cast[ idSignal_u16 ].signalId_u16,
                                                              Pmd_SignalInfo_cast[ idSignal_u16 ].signalType_u8,
                                                              TRUE );
    Std_ReturnType retTmp2_u8 = rba_IoDiagPs_ExeElecDiag( Pmd_SignalInfo_cast[ idSignal_u16 ].signalId_u16,
                                                          Pmd_SignalInfo_cast[ idSignal_u16 ].signalType_u8,
                                                          &stError_u32 );

    if ( rba_IoDiagPs_Prv_PbConfig_pcst != NULL_PTR )
    {
        /* check idxSignal_u16 range */
        if ( idSignal_u16 < RBA_IODIAGADAPT_PMD_SIGNAL_COUNT )
        {
            /* signal index ok */
            if (( E_OK == retTmp1_u8 ) && ( E_OK == retTmp2_u8 ))
            {
                /* Convert into legacy return */
                stReturn_u16 = rba_IoDiagAdapt_ConvertNewDiagInfoMask2PmdMask( stError_u32 );
            }
            else
            {
                /* something before went wrong - call Det */
                RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_PMD_GE, RBA_IODIAGADAPT_E_PARAM_INTERNAL )
            }
        }
        else
        {
            /* idSignal_u16 out of range */
            RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_PMD_GE, RBA_IODIAGADAPT_E_PARAM_INVLDSIGIDX )
        }
    }
    else
    {
        /* no post build config set selected */
        RBA_IODIAGADAPT_DET_REPORTERROR(RBA_IODIAGADAPT_SERVICE_ID_PMD_GE, RBA_IODIAGADAPT_E_PARAM_NOINIT)
    }
#else
    /* no functionality - no signals configured, variables not used */
    (void) idSignal_u16;
#endif

    return stReturn_u16;
}


/**
 * \brief Request a test pulse
 *
 * \param idSignal_u16 index of a Pmd signal
 * \return 0x00 if test pulse request was accepted, 0x03 otherwise
 *
 * Pmd_TstImp - Adapt the result code of the Dio_TstImp() / Pwmout_TstImp() which is uint32
 *              to the 8 bit value of out PMD function.
 *              Bit position must be adapted
 */
FUNC(uint8, RBA_IODIAGADAPT_CODE) Pmd_TstImp( uint16 idSignal_u16 )
{
    /* init stReturn_u8 with value for test pulse not possible */
    uint8 stReturn_u8 = RBA_IODIAGADAPT_PMD_TSTIMP_ERROR;

#if( RBA_IODIAGADAPT_PMD_SIGNAL_COUNT > 0 )
    if ( rba_IoDiagPs_Prv_PbConfig_pcst != NULL_PTR )
    {
        /* check idxSignal_u16 range */
        if ( idSignal_u16 < RBA_IODIAGADAPT_PMD_SIGNAL_COUNT )
        {
            /* signal index ok */
            if ( E_OK == rba_IoDiagPs_ExeTstPls( Pmd_SignalInfo_cast[ idSignal_u16 ].signalId_u16,
                                                 Pmd_SignalInfo_cast[ idSignal_u16 ].signalType_u8 ))
            {
                /* test pulse could be started - return ok */
                stReturn_u8 = RBA_IODIAGADAPT_PMD_TSTIMP_OK;
            }
            else
            {
                /* something before went wrong - call Det */
                RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_PMD_TI,
                                                 RBA_IODIAGADAPT_E_PARAM_INTERNAL )
            }
        }
        else
        {
            /* idSignal_u16 out of range */
            RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_PMD_TI,
                                             RBA_IODIAGADAPT_E_PARAM_INVLDSIGIDX )
        }
    }
    else
    {
        /* no post build config set selected */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_PMD_TI,
                                         RBA_IODIAGADAPT_E_PARAM_NOINIT )
    }
#else
    /* no functionality - no signals configured, variables not used */
    (void) idSignal_u16;
#endif

    return stReturn_u8;
}


/**
 ***************************************************************************************************
 * Pmd_ClearErr - Clear the error information of the selected power stage
 *
 * \param   idxSignal_u16  Output signal of the selected power stage to be cleared
 * \return  void
 ***************************************************************************************************
 */
FUNC(void, RBA_IODIAGADAPT_CODE) Pmd_ClearErr( uint16 idSignal_u16 )
{
#if( RBA_IODIAGADAPT_PMD_SIGNAL_COUNT > 0 )
    uint32 stError_u32 = 0;

    /*
     * Deactivate Diagnosis - only GetErrorInfo will be called
     * THEN call diagnosis function - will call correct GetErrorInfo of device
     */
    Std_ReturnType retTmp1_u8 = rba_IoDiagPs_CfgSigDiagDisbl( Pmd_SignalInfo_cast[ idSignal_u16 ].signalId_u16,
                                                              Pmd_SignalInfo_cast[ idSignal_u16 ].signalType_u8,
                                                              TRUE );
    Std_ReturnType retTmp2_u8 = rba_IoDiagPs_ExeElecDiag( Pmd_SignalInfo_cast[ idSignal_u16 ].signalId_u16,
                                                          Pmd_SignalInfo_cast[ idSignal_u16 ].signalType_u8,
                                                          &stError_u32 );

    if ( rba_IoDiagPs_Prv_PbConfig_pcst != NULL_PTR )
    {
        /* check idxSignal_u16 range */
        if ( idSignal_u16 < RBA_IODIAGADAPT_PMD_SIGNAL_COUNT )
        {
            /* signal index ok */
            if (( E_OK != retTmp1_u8 ) || ( E_OK != retTmp2_u8 ))
            {
                /* something before went wrong - call Det */
                RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_PMD_CE,
                                                 RBA_IODIAGADAPT_E_PARAM_INTERNAL )
            }
        }
        else
        {
            /* idxSignal_u16 out of range */
            RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_PMD_CE,
                                             RBA_IODIAGADAPT_E_PARAM_INVLDSIGIDX )
        }
    }
    else
    {
        /* no post build config set selected */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_PMD_CE,
                                         RBA_IODIAGADAPT_E_PARAM_NOINIT )
    }
#else
    /* no functionality - no signals configured, variables not used */
    (void) idSignal_u16;
#endif
}


/**
 ***************************************************************************************************
 * Pmd_ClrErrTrace - function which clears the error information of all signals by reading the
 *                   the error information and dismiss the result
 *
 * \param            void
 * \return           void
 ***************************************************************************************************
 */
FUNC(void, RBA_IODIAGADAPT_CODE) Pmd_ClrErrTrace( void )
{
#if( RBA_IODIAGADAPT_PMD_SIGNAL_COUNT > 0 )
    uint16 idSignal_u16;
    uint32 stError_u32 = 0;
    Std_ReturnType retTmp1_u8;
    Std_ReturnType retTmp2_u8;

    if ( rba_IoDiagPs_Prv_PbConfig_pcst != NULL_PTR )
    {
        /* loop through all PMD signals */
        for ( idSignal_u16 = 0; idSignal_u16 < RBA_IODIAGADAPT_PMD_SIGNAL_COUNT; ++idSignal_u16 )
        {
            /*
             * Deactivate Diagnosis - only GetErrorInfo will be called
             * THEN call diagnosis function - will call correct GetErrorInfo of device
             */
            retTmp1_u8 = rba_IoDiagPs_CfgSigDiagDisbl( Pmd_SignalInfo_cast[ idSignal_u16 ].signalId_u16,
                                                       Pmd_SignalInfo_cast[ idSignal_u16 ].signalType_u8,
                                                       TRUE );
            retTmp2_u8 = rba_IoDiagPs_ExeElecDiag( Pmd_SignalInfo_cast[ idSignal_u16 ].signalId_u16,
                                                   Pmd_SignalInfo_cast[ idSignal_u16 ].signalType_u8,
                                                   &stError_u32 );
            if (( E_OK != retTmp1_u8 ) || ( E_OK != retTmp2_u8 ))
            {
                /* something before went wrong - call Det */
                RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_PMD_CET,
                                                 RBA_IODIAGADAPT_E_PARAM_INTERNAL )
            }
        }
    }
    else
    {
        /* no post build config set selected */
        RBA_IODIAGADAPT_DET_REPORTERROR(RBA_IODIAGADAPT_SERVICE_ID_PMD_CET,
                                        RBA_IODIAGADAPT_E_PARAM_NOINIT)
    }
#else
    /* no functionality - no signals configured */
#endif
}


#define RBA_IODIAGADAPT_STOP_SEC_CODE
#include RBA_IODIAGADAPT_MEMMAP_H


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */


/*
*! @}
*/
