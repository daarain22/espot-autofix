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


/*
 ***************************************************************************************************
 * Auxiliary Background functions and check routine
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "dfes_inf.h"
#include "dem.h"    /* to call Dem_ClearDTC() */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Background process for regular polling of unexpected state and their correction.
 *
 * - check consistency of DFES against DFC and inside DFES
 * - check for Programming Event (clear on re-programming of ECU)
 * - repeat clear if incomplete storing after last clear
 * - detect 2 ECU swap [in 2 ECU systems]
 *
 * \param      none
 * \return     void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFES_AuxBackgroundProc(void)
{
    __PRAGMA_USE__dsm__20ms__InitRAM__x8__START
    static uint8 DFES_ctAuxBack; /* counter for dispatcher */
    __PRAGMA_USE__dsm__20ms__InitRAM__x8__END

    /* no checks during DSM system state transitions (clear and re-init) */
    if (DSMAUX_stTranGlbJob == DSM_TRAN_IDLE)
    {
        /* Increment counter, handle overflow via the default case in switch.
           At first, we handle reactions after start (like reprogramming event).
           We handle conditional parts as fall through case (MISRA excuse is necessary...)
        */
        DFES_ctAuxBack ++;

        switch(DFES_ctAuxBack)
        {
            case 1:
            {
                /* Repeat clear requests after power fail
                 * independent from current engine state,
                 * execution is expected before engine start: */
                if( (DFES_stRepClrDtcOriginAftPwrFail & DEM_ORIGIN_PRIMARY) > 0)
                {
                    Dem_ReturnClearDTCType stReturn;
                    stReturn = Dem_ClearDTC( DEM_DTC_GROUP_ALL_DTCS,
                                             DEM_DTC_FORMAT_UDS,
                                             DEM_DTC_ORIGIN_PRIMARY_MEMORY);
                    if (stReturn == DEM_CLEAR_OK)
                    {
                        /* the request has been successfully repeated, remove it */
                        DFES_stRepClrDtcOriginAftPwrFail &= (uint8) ~((uint8)DEM_ORIGIN_PRIMARY);
                    }
                }
                else if( (DFES_stRepClrDtcOriginAftPwrFail & DEM_ORIGIN_SECONDARY) > 0)
                {
                    Dem_ReturnClearDTCType stReturn;
                    stReturn = Dem_ClearDTC( DEM_DTC_GROUP_ALL_DTCS,
                                             DEM_DTC_FORMAT_UDS,
                                             DEM_DTC_ORIGIN_SECONDARY_MEMORY);
                    if (stReturn == DEM_CLEAR_OK)
                    {
                        /* the request has been successfully repeated, remove it */
                        DFES_stRepClrDtcOriginAftPwrFail &= (uint8) ~((uint8)DEM_ORIGIN_SECONDARY);
                    }
                }
                else
                {
                    if(DFES_stRepClrAftPwrFail)
                    /* repeat the last clear request after primary/secondary clear requests */
                    {
                        if((DFES_RdBuf.LstClrOrdEEPDltCnt_u8 & DFES_CLR_ALLINI_BIT_MSK)== DFES_CLR_ALLINI_BIT_MSK)
                        {
                            if(DFES_ClrAllAndInit(DFES_CLR_USE_EOL_ONLY))
                            {
                                DFES_stRepClrAftPwrFail = FALSE;    /* reset request */
                            }
                        }
                        else if((DFES_RdBuf.LstClrOrdEEPDltCnt_u8 & DFES_CLR_ALL_BIT_MSK) == DFES_CLR_ALL_BIT_MSK)
                        {
                            if(DFES_VisClr(DFES_RdBuf.LstVisibleClsMsk_u16, DFES_RdBuf.LstVisibleStMsk_u16))
                            {
                                DFES_stRepClrAftPwrFail = FALSE;    /* reset request */
                            }
                        }
                        else
                        {
                            ;
                        }
                    }
                    else
                    {
                        ;
                    }
                }
            }
            break;

            case 2:
            {
                if (DFES_stPrgEvt != FALSE)
                {
                    uint stSuccess;

                    stSuccess = 0u;

                    /* 1st) reserve DFES_stClearOrder */
                    DSM_LCK_START();
                    if(DFES_stClearOrder == (uint16)DFES_CLEAR_IDLE)
                    {
                        DFES_stClearOrder = DFES_CLEAR_ALL_INIT;
                        stSuccess = 1u;
                    }
                    DSM_LCK_END();

                    if (stSuccess)
                    {
                        /* 2nd) add transition request */
                        DSMAUX_AddTranReq(DSM_TRAN_CLEAR);
                        /* NOTE: DFES_stPrgEvt did not activate OS_DSM_Clear_Task in Mx17, but does now in MDG1.
                         * DSMAUX_Clear_Proc() will process the clearing including DIUMPR_Clear() via DIUMPR_Init
                         *
                         * This clearing is activated independent from engine state
                         * If engine starts immediately clearing during running engine possible
                         * [This is not expected but not explicitly prevented.]
                         * */

                        /* trigger clearing only once per cycle - erases request state after requesting */
                        DFES_stPrgEvt = FALSE;
                    }
                }
            }
            break;

            case 3:
            #if (DSM2SG_EXCH_SC > 0)
            /* check for ECU exchange */
            {
                if (DFES_stECUExch != FALSE)
                {
                    uint stSuccess;

                    stSuccess = 0u;

                    /* 1st) reserve DFES_stClearOrder */
                    DSM_LCK_START();
                    if(DFES_stClearOrder == (uint16)DFES_CLEAR_IDLE)
                    {
                        DFES_stClearOrder = DFES_CLEAR_ALL_INIT;
                        stSuccess = 1u;
                    }
                    DSM_LCK_END();

                    if (stSuccess)
                    {
                        /* 2nd) add transition request */
                        DSMAUX_AddTranReq(DSM_TRAN_CLEAR);

                        /* DSMAUX_Clear_Proc() will process the clearing */

                        /* full reset of DIUMPR */
                        DIUMPR_Clear();

                        /* trigger only once per cycle */
                        DFES_stECUExch = FALSE;
                    }
                }
            }
            #endif
            break;

            case 4:
            DFES_MonitorDFES();
            break;

            case 5:
            DFES_MonitorDFC();
            break;

            case 6:
            #if (DSM_CONF_SUP_DFES_VIS_OBSV > 0)
            /* observer for the class visibility of a DFES entry */
            DFES_VisObsv();
            #endif
			break;

            default:
            DFES_ctAuxBack = 0;
            break;
        }
    }
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
