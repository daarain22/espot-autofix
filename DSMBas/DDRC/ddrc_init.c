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


/**
 ***************************************************************************************************
 * \moduledescription
 *             DSM - predebouncing of fault checks: function switch.
 *
 * \scope      API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"           /* Project definitions                                            */
#include "ddrc_inf.h"           /* Interface header                                               */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

__PRAGMA_USE__dsm__50ms_1s__RAM__x16__START
uint16 DSM_xTabVersion;  /* buffer for the table version, only used as measurement point */
__PRAGMA_USE__dsm__50ms_1s__RAM__x16__END


/**
 ***************************************************************************************************
 * init DDRC debounce states and timers
 *
 * If multiple cycle debouncing feature is enabled, this function furthermore
 * reads the DDRC counters of multiple cycle debounced DFCs from ENVRAM and copies them to the
 * RAM counters. In case of invalid ENVRAM, it writes the current RAM counters to ENVRAM.
 *
 * ATTENTION:
 *   Must run after DFC initialisation!!!
 *
 * \param           void
 * \return          void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DSM_DRCInit(void)
{
    uint16 idx; /* loop control variable     */

    #if ((DSM_CONF_DEB_MUL_DRIVING_CYCLES > 0) && (DDRC_CT_MULCYCL_DEB_TOT > 0))
    /* only required for multiple cycle debouncing */

    /* Get validity status of ENVRAM results */
    uint8 stEnvram = Eep_EnvRamInvld;

    /* init the pointer to disable mask      */
    DFC_DisblMskPtrInit();
    #endif

    /* init the pointer to calibration       */
    DDRC_Proc();

    for(idx = 0; idx < DSM_ctCfgPreDebEvntSmMax; idx++)
    {
        uint32 stBuf;   /* local copy of DDRC status  */
        uint8  stDFC;   /* DFC status byte            */
        uint8  stLst;   /* last debounced fault state */
        uint8  stTst;   /* tested state               */

        /* Get status of current DFC in local variable to prevent */
        /* multiple read from global variable later               */
        stDFC = (uint8)DFC_st[idx];

        /*  Get previous debounce and tested status */
        stLst = (((stDFC & DSM_ST_CHECK_INT_LDF_MSK) > 0u) ? 1u : 0u);
        stTst = (((stDFC & DSM_ST_CHECK_INT_TST_MSK) > 0u) ? 1u : 0u);

        if(idx < (uint) DSM_ctCfgPreDebEvntUDMax)
        {
            /* 32 bit Ram access */

            /* set all timer bits in the debounce ram = timer inactive */
            stBuf = DSM_CHECK_DEB_TI_MAX;

            /* if previous state was debounced fault */
            if(stLst > 0u)
            {
                /* set last state fault */
                SetDebLastRes(stBuf);
            }

            /* if DFC was tested */
            if (stTst > 0u)
            {
                /* set tested flag */
                SetDebTst(stBuf);
            }

            #if ((DSM_CONF_DEB_MUL_DRIVING_CYCLES > 0) && (DDRC_CT_MULCYCL_DEB > 0))
            /* only required for enabled multiple cycle debouncing */

            /* if DFC is not static disabled */
            if (!((DFC_GetCtlDisableMsk(idx) & (uint32)DSM_SetZDisblMsk) > 0u))
            {
                /* Get index of DFC in ENVRAM structure */
                uint16 idxEnvram = DFC_GetDebEnvramIdx(idx);

                /* if multiple debouncing for this DFC is enabled */
                if (idxEnvram != DSM_NO_MULCYCLE_DEB)
                {
                    /* Copy envram ram to debounce ram          */
                    /* for the following conditions             */
                    /* - DFC's ResetOnInit not set              */
                    /* - If envram storage did happen correctly */
                    /*   in last driving cycle                  */
                    if ((DFC_GetCtlResOnInit(idx) == 0) && (stEnvram == 0u))
                    {
                        /* restore old value from the last driving cycle clearing tested flag */
                        stBuf = DSM_ctPreDebEnvram[idxEnvram];
                        ClrDebTst(stBuf);

                        #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                        /* Check if the Unconfirmed This KeyOn-Cycle flag needs to be set already */
                        if (/* Debounce counter is running */
                            (GetDebTi(stBuf) != DSM_CHECK_DEB_TI_MAX)
                            /* AND */
                            &&
                            (
                                /* Debouncing from OK to fault (LAST_RES = 0 and TST_ACT = 0) */
                                ((stBuf & DSM_CHECK_DEB_LAST_RES_TEST_ACT_MSK) == 0u)
                                /* OR */
                                ||
                                /* Tested debouncing while fault (LAST_RES = 1 and TST_ACT = 1) */
                                ((stBuf & DSM_CHECK_DEB_LAST_RES_TEST_ACT_MSK) == DSM_CHECK_DEB_LAST_RES_TEST_ACT_MSK)
                            )
                           )
                        {
                            /* Is Unconfirmed Limit reached? */
                            if (DFC_IsUncfmdLimReachd(stBuf, idx))
                            {
                                /* Set Unconfirmed This KeyOn-Cycle flag */
                                DFC_setStUnCfmdThisKeyOnCyc(idx);
                            }
                        }
                        #endif
                    }
                    else
                    {
                        /* reset envram to current ram status this is different        */
                        /* to Mx17 behaviour setting always to DSM_CHECK_DEBSM_TI_MAX! */
                        DSM_ctPreDebEnvram[idxEnvram] = stBuf;
                    }
                }
            }
            #endif

            /* Write local copy of DDRC status back to global variable */
            ctPreDeb(idx) = stBuf;
        }
        else
        {
            /* 16 bit Ram access */

            /* set all timer bits in the debounce ram = timer inactive */
            stBuf = (uint32) DSM_CHECK_DEBSM_TI_MAX;

            /* if previous state was debounced fault */
            if(stLst > 0u)
            {
                /* set last state fault */
                SetDebSmLastRes(stBuf);
            }

            /* if DFC was tested */
            if (stTst > 0u)
            {
                /* set tested flag */
                SetDebSmTst(stBuf);
            }

            #if ((DSM_CONF_DEB_MUL_DRIVING_CYCLES > 0) && (DDRC_CT_MULCYCL_DEBSM > 0))
            /* only required for enabled multiple cycle debouncing */

            /* if DFC is not static disabled */
            if (!((DFC_GetCtlDisableMsk(idx) & (uint32)DSM_SetZDisblMsk) > 0u))
            {
                /* Get index of DFC in ENVRAM structure */
                uint16 idxEnvram = DFC_GetDebEnvramIdx(idx);

                /* if multiple debouncing for this DFC is enabled */
                if (idxEnvram != DSM_NO_MULCYCLE_DEB)
                {
                    /* Copy envram ram to debounce ram          */
                    /* for the following conditions             */
                    /* - DFC's ResetOnInit not set              */
                    /* - If envram storage did happen correctly */
                    /*   in last driving cycle                  */
                    if ((DFC_GetCtlResOnInit(idx) == 0) && (stEnvram == 0u))
                    {
                        /* restore old value from the last driving cycle clearing tested flag */
                        stBuf = DSM_ctPreDebSmEnvram[idxEnvram];
                        ClrDebSmTst(stBuf);

                        #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                        /* Check if the Unconfirmed This KeyOn-Cycle flag needs to be set already */
                        if (/* Debounce counter is running */
                            (GetDebSmTi(stBuf) != DSM_CHECK_DEBSM_TI_MAX)
                            /* AND */
                            &&
                            (
                                /* Debouncing from OK to fault (LAST_RES = 0 and TST_ACT = 0) */
                                ((stBuf & DSM_CHECK_DEBSM_LAST_RES_TEST_ACT_MSK) == 0u)
                                /* OR */
                                ||
                                /* Tested debouncing while fault (LAST_RES = 1 and TST_ACT = 1) */
                                ((stBuf & DSM_CHECK_DEBSM_LAST_RES_TEST_ACT_MSK) == DSM_CHECK_DEBSM_LAST_RES_TEST_ACT_MSK)
                            )
                           )
                        {
                            /* Is Unconfirmed Limit reached? */
                            if (DFC_IsUncfmdLimReachd(stBuf, idx))
                            {
                                /* Set Unconfirmed This KeyOn-Cycle flag */
                                DFC_setStUnCfmdThisKeyOnCyc(idx);
                            }
                        }
                        #endif
                    }
                    else
                    {
                        /* reset envram to current ram status this is different        */
                        /* to Mx17 behaviour setting always to DSM_CHECK_DEBSM_TI_MAX! */
                        DSM_ctPreDebSmEnvram[idxEnvram] = (uint16)stBuf;
                    }
                }
            }
            #endif

            /* Write local copy of DDRC status back to global variable */
            ctPreDebSmall(idx) = (uint16) stBuf;
        }
    }

#if (DDRC_CT_ARDEB > 0)
    for(idx = 0; idx < DDRC_CT_ARDEB; idx++)
    {
        DDRC_stLstRprtEve[idx] = DEM_EVENT_STATUS_INVALIDREPORT;
    }
#endif

    /* copy generated signature to variable */
    DSM_xTabVersion = DSM_TABLE_CRC;
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END

/**
 ***************************************************************************************************
 * This function is used to update the debounce envram with the current debounce ram values.
 * This function is called during postdrive
 *
 *
 * \param           void
 * \return          void
 ***************************************************************************************************
 */

#if ((DSM_CONF_DEB_MUL_DRIVING_CYCLES > 0) && (DDRC_CT_MULCYCL_DEB_TOT > 0))
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DSM_DebEnvRamWrite(void)
{
    uint16  idxDfc;
    uint32  stBuf;


    /* Loop over all DFCs with debouncing */
    for(idxDfc = 1; idxDfc < ((uint) DSM_ctCfgPreDebEvntSmMax); idxDfc++)
    {
        uint16 idxEnvram = DFC_GetDebEnvramIdx(idxDfc);

        if (idxEnvram != DSM_NO_MULCYCLE_DEB)
        {
            if (idxDfc < (uint) DSM_ctCfgPreDebEvntUDMax)
            {
                #if (DDRC_CT_MULCYCL_DEB > 0)
                stBuf = ctPreDeb(idxDfc);
                ClrDebTst(stBuf);
                DSM_ctPreDebEnvram[idxEnvram] = stBuf;
                #else
                ;
                #endif
            }
            else if (idxDfc < (uint)DSM_ctCfgPreDebEvntSmMax)
            {
                #if (DDRC_CT_MULCYCL_DEBSM > 0)
                stBuf = ctPreDebSmall(idxDfc);
                ClrDebSmTst(stBuf);
                DSM_ctPreDebSmEnvram[idxEnvram] = (uint16) stBuf;
                #else
                ;
                #endif
            }
            else
            {
                ;
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
#endif

