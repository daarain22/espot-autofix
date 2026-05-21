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
 *! \rba_comp rba_IoDiagPwr
 *! @{
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPwr.h"

#if( RBA_IODIAGPWR_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagPwr_Prv.h"

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPWR_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H
/* Pointer to the selected PostBuild ConfigSet */
P2CONST( rba_IoDiagPwr_xPbConfig_tst, AUTOMATIC, RBA_IODIAGPWR_APPL_CONST ) rba_IoDiagPwr_Prv_PbConfig_pcst;
#define  RBA_IODIAGPWR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H

#define  RBA_IODIAGPWR_START_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H

/**
 * @brief Process which should be called every 100 ms; it performs the diagnosis execution for all main relay signals
 * @return void
 */
FUNC( void, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_DiagMrlyProc( void )
{
    uint32 diagInfo_u32;
    uint16_least idSignal_qu16;
    uint16 idxSignalConfig_u16;

    /* check post build configuration first */
    if ( NULL_PTR == rba_IoDiagPwr_Prv_PbConfig_pcst )
    {
        RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_DIAGMRLYPROC, RBA_IODIAGPWR_E_PARAM_CONFIG )
    }
    else
    {
        /* do Mrly diagnosis */
        for ( idSignal_qu16 = 0; idSignal_qu16 < RBA_IODIAGPWR_NUM_SIGNALS_MRLY; idSignal_qu16++ )
        {
            idxSignalConfig_u16 = rba_IoDiagPwr_Prv_PbConfig_pcst->mrlySignalConfig_cpcau16[ idSignal_qu16 ];
            if (( TRUE == rba_IoDiagPwr_IsSignalIdValid( idxSignalConfig_u16 ))
                && (( rba_IoDiagPwr_DiagSignalConfigMrly_cast[ idxSignalConfig_u16 ].stCfgStFlgs_cu8
                      & RBA_IODIAGPWR_CONF_RTE_PORT ) == 0u ))
            {
                /*
                 *     it is a configured signal
                 * AND no Rte port is generated
                 * => perform Mrly diagnosis
                 */
                /* first request a test pulse */
                (void)rba_IoDiagPwr_ExeTstPls( (uint16)idSignal_qu16, RBA_IODIAGPWR_SIGTYPE_MRLY );
                /* then call diagnosis function */
                (void)rba_IoDiagPwr_Prv_ExeElecDiagMrly( (uint16)idSignal_qu16, &diagInfo_u32 );
            }
        }
   }
}

/**
 * @brief Process which should be called every 10 ms; it performs the diagnosis execution for all voltage supply
 *        signals
 * @return void
 */
FUNC( void, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_DiagVltSplyProc( void )
{
    uint32 diagInfo_u32;
    uint16_least idSignal_qu16;
    uint16 idxSignalConfig_u16;

    /* check post build configuration first */
    if ( NULL_PTR == rba_IoDiagPwr_Prv_PbConfig_pcst )
    {
        RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_DIAGVLTSPLYPROC, RBA_IODIAGPWR_E_PARAM_CONFIG )
    }
    else
    {
        /* do VltSply diagnosis */
        for ( idSignal_qu16 = 0; idSignal_qu16 < RBA_IODIAGPWR_NUM_SIGNALS_VLTSPLY; idSignal_qu16++ )
        {
            idxSignalConfig_u16 = rba_IoDiagPwr_Prv_PbConfig_pcst->vltSplySignalConfig_cpcau16[ idSignal_qu16 ];
            if (( TRUE == rba_IoDiagPwr_IsSignalIdValid( idxSignalConfig_u16 ))
                && (( rba_IoDiagPwr_DiagSignalConfigVltSply_cast[ idxSignalConfig_u16 ].stCfgStFlgs_cu8
                      & RBA_IODIAGPWR_CONF_RTE_PORT ) == 0u ))
            {
                /*
                 *     it is a configured signal
                 * AND no Rte port is generated
                 * => perform Vltsply diagnosis
                 */
                /* call diagnosis function */
                (void)rba_IoDiagPwr_Prv_ExeElecDiagVltSply( (uint16)idSignal_qu16, &diagInfo_u32 );
            }
        }
    }
}

#define  RBA_IODIAGPWR_STOP_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H

#endif /* RBA_IODIAGPWR_CFG_MODULE_ACTIVE */


/*
*! @}
*/
