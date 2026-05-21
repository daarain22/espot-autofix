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
 *              DSM - predebouncing of fault checks: query of debounce status of predebounced
 *                    fault check.
 *
 * \scope       API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"       /* Project definitions                                                */
#include "ddrc_inf.h"

#ifndef DDRC_DTRFRZINFHEALDEB_SY
  #error >>>> 'DDRC_DTRFRZINFHEALDEB_SY' undefined!
#endif

/*
 ***************************************************************************************************
 * local function prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
sint8 DSM_GetDebFaultDetCntFromDfcSt(DSM_SFCInt_t stDfc);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 *  Get the status of a predebounced fault whithout changing the status.
 *
 *  This function generates the same return value as the
 *  debounced report, but without doing any changes, reports or debouncing.
 *
 *  This function can not be used for checks with Mode NO_DEBOUNCE/NATIVE !!!
 *
 * \param            CName = Name of fault check = reference constant of DSM_DFCType
 * \return           debounce state (Bit0 = preliminary defect, Bit1 = finally defect,
 *                                   Bit2 = preliminary healed, Bit 3 = tested)
 *                   return '0' for checks with Mode NO_DEBOUNCE/NATIVE
 * \seealso          DSM-API Description
 * \usedresources    timer value for debouncing of the check
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_GetDebStatus(DSM_DFCType CName)    /* Reference for Check                                */
{
    uint32  stLocal;    /* local buffer for the static ram value                                  */
    uint    stFault;    /* local buffer for the debounced digital fault state                     */
    uint    stTst;      /* local buffer for the tested state                                      */
    uint    stTstDeb;   /* local buffer for tested debouncing active                              */
    uint    stTimer;    /* local buffer for timer active status                                   */
    uint    numCheck;   /* local buffer for the check number                                      */
    uint    stReturn;   /* local buffer for assembling of return value                            */

    numCheck = CName.id;
    stReturn = 0u;      /* init return value with default */

    /* check if DDRC method is used for requested DFC */
    if(numCheck < (uint)DSM_ctCfgPreDebEvntSmMax)
    {
        /* first extract information from static ram dependend on ram size (16 or 32 bit) */
        if(numCheck < (uint)DSM_ctCfgPreDebEvntUDMax)
        {
            /* 32 bit Ram access */

            /* get a copy of the 32 bit static Ram */
            stLocal = ctPreDeb(numCheck);

            /* Get the last debounced Result from Ram time/status value */
            stFault = (uint) GetDebLastRes(stLocal);

            /* Check if timer is active */
            stTimer = ((DSM_CHECK_DEB_TI_MAX != GetDebTi(stLocal)) ? 1u : 0u);

            /* check if tested debouncing is active */
            stTstDeb = (uint) GetDebTstAct(stLocal);

            /* Get the tested state */
            stTst = (uint) GetDebTst(stLocal);
        }
        else
        {
            /* 16 bit Ram access */

            /* get a copy of the 16 bit static Ram */
            stLocal = ctPreDebSmall(numCheck);

            /* Get the last debounced Result from Ram time/status value */
            stFault = GetDebSmLastRes((uint)stLocal);

            /* Check if timer is active */
            stTimer = ((DSM_CHECK_DEBSM_TI_MAX != GetDebSmTi((uint)stLocal)) ? 1u : 0u);

            /* check if tested debouncing is active */
            stTstDeb = GetDebSmTstAct((uint)stLocal);

            /* Get the tested state */
            stTst = GetDebSmTst((uint)stLocal);
        }

        /* now assemble the return value */
        if(    (stTstDeb == 0u)
            && (stTimer  >  0u)
          )
        {
            /* timer is active for debouncing */
            if(stFault > 0u)
            {
                /* Healing debouncing , set return value */
                stReturn = DSM_ST_DEB_PRELIM_HEAL_MSK;
            }
            else
            {
                /* defect debouncing, set return value */
                stReturn = DSM_ST_DEB_PRELIM_DEF_MSK;
            }
        }
        else if(stFault > 0u)
        {
            /* finally defect, no debouncing active */
            stReturn = DSM_ST_DEB_DEFECT_MSK;
        }
        else
        {
            /* Misra rule satisfaction!, default is handled in front of if, elseif construction */
            ;
        }

        /* merge the tested status */
        if(stTst > 0u)
        {
            /* test already finished */
            stReturn |= DSM_ST_DEB_TST_MSK;
        }

        /* DTR update bit is not supported within return of DSM_GetDebStatus()
        because freeze DTR after 1st fault report with infinite heal debounce
        for (DDRC_DTRFRZINFHEALDEB_SY > 0) cannot be supported,
        due to missing rising edge of debounced fault */

    }

    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 *  Calculate FaultDetetectionCounter from dfc state, returned value range
 *  {-128, -64, 0, 64, 127}
 *
 *
 * \param            stDfc
 * \return           sint8 FaultDetectionCounter representation of DFC_st
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
sint8 DSM_GetDebFaultDetCntFromDfcSt(DSM_SFCInt_t stDfc)
{
    sint8 stReturn;

    stReturn = 0;

    /* Check if Debouncing is active */
    if ((stDfc & DSM_ST_CHECK_INT_DA_MSK) > 0u)
    {
        /* Debouncing is active */

        if ((stDfc & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
        {
            /* LDF is set => heading to OK debounced */
            stReturn = -64;
        }
        else
        {
            /* LDF is not set => heading to fault debounced */
            stReturn = +64;
        }
    }
    else
    {
        /* Debouncing is not active */

        if ((stDfc & DSM_ST_CHECK_INT_TST_MSK) > 0u)
        {
            /* TST is set */

            if ((stDfc & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
            {
                /* LDF is set => Fault debounced */
                stReturn = 127;
            }
            else
            {
                /* LDF is not set => OK debounced */
                stReturn = -128;
            }
        }
        /* No else path in case of TST is not set is required */
        /* stReturn shall return 0 in this case and stReturn */
        /* is initialzed with 0 already */
    }
    return (stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Get the status of a predebounced fault in UDS FaultDetectionCounter presentation.
 *
 * +127 failed                    ___              _
 *      preFailed                /   \          __/
 * 0    no result this cycle ___/     \        /
 *      prePassed                      \     _/
 * -128 Passed                          \___/
 *
 *  For checks with Mode NO_DEBOUNCE/NATIVE, the return values correspond to the following table
 *      DA   LDF  TST   Result
 *       0    0    0        0
 *       0    0    1     -128
 *       0    1    0        0
 *       0    1    1     +127
 *       1    0    0      +64
 *       1    0    1      +64
 *       1    1    0      -64
 *       1    1    1      -64
 *
 * \param            CName = Name of fault check = reference constant of DSM_DFCType
 * \return           FaultDetectionCounter for UDS
 * \seealso
 * \usedresources    timer value for debouncing of the check
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
sint8 DSM_GetDebFaultDetCnt(DSM_DFCType CName)
{
    uint32  stLocal;    /* local buffer for the static ram value                                  */
    uint32  ctDeb;      /* buffer debounce counter value */
    uint32  ctLimit;    /* buffer debounce counter limit */
    uint32  ctLimitOk;  /* buffer debounce counter limit */
    uint32  ctLimitDef; /* buffer debounce counter limit */
    uint    stFault;    /* local buffer for the debounced digital fault state                     */
    uint    stTst;      /* local buffer for the tested state                                      */
    uint    stTstDeb;   /* local buffer for tested debouncing active                              */
    uint    stTimer;    /* local buffer for timer active status                                   */
    uint    numCheck;   /* local buffer for the check number                                      */
    uint    ctInt;      /* internal counter value, scaled to 64                                   */
    sint8   stReturn;   /* local buffer for assembling of return value                            */

    numCheck = CName.id;
    stReturn = 0;      /* init return value with default */

    /* check if DDRC method is used for requested DFC */
    if (numCheck < (uint)DSM_ctCfgPreDebEvntSmMax)
    {
        /* first extract information from static ram dependend on ram size (16 or 32 bit) */
        if(numCheck < (uint)DSM_ctCfgPreDebEvntUDMax)
        {
            /* 32 bit Ram access */

            /* get a copy of the 32 bit static Ram */
            stLocal = ctPreDeb(numCheck);

            /* Get the last debounced Result from Ram time/status value */
            stFault = (uint) GetDebLastRes(stLocal);

            /* Get counter part into temporary variable */
            ctDeb = GetDebTi(stLocal);

            ctLimitOk  = GetDebToOk(numCheck);
            ctLimitDef = GetDebToDef(numCheck);

            if(  (numCheck < DSM_ctCfgPreDebTiMax)
                ||( (numCheck >= DSM_ctCfgPreDebEvntMax) && (numCheck < DSM_ctCfgPreDebTiUDMax))
               )
            {
                /* limit conversion for time debouncings */
                ctLimitOk  = DSMDRC_CnvCal2Res(ctLimitOk);
                ctLimitDef = DSMDRC_CnvCal2Res(ctLimitDef);
            }

            /* Check if timer is active */
            stTimer = ((DSM_CHECK_DEB_TI_MAX != GetDebTi(stLocal)) ? 1u : 0u);

            /* check if tested debouncing is active */
            stTstDeb = (uint) GetDebTstAct(stLocal);

            /* Get the tested state */
            stTst = (uint) GetDebTst(stLocal);
        }
        else
        {
            /* 16 bit Ram access */

            /* get a copy of the 16 bit static Ram */
            stLocal = ctPreDebSmall(numCheck);

            /* Get the last debounced Result from Ram time/status value */
            stFault = GetDebSmLastRes((uint)stLocal);

            /* Get counter part into temporary variable */
            ctDeb = GetDebSmTi((uint)stLocal);

            ctLimitOk  = GetDebToOk(numCheck);
            ctLimitDef = GetDebToDef(numCheck);

            if(  (numCheck < DSM_ctCfgPreDebTiUDSmMax)
                ||( (numCheck >= DSM_ctCfgPreDebEvntUDSmMax) && (numCheck < DSM_ctCfgPreDebTiSmMax))
               )
            {
                /* limit conversion for time debouncings */
                ctLimitOk  = DSMDRC_CnvCal2SmRes(ctLimitOk);
                ctLimitDef = DSMDRC_CnvCal2SmRes(ctLimitDef);
            }

            /* Check if timer is active */
            stTimer = ((DSM_CHECK_DEBSM_TI_MAX != GetDebSmTi((uint)stLocal)) ? 1u : 0u);

            /* check if tested debouncing is active */
            stTstDeb = GetDebSmTstAct((uint)stLocal);

            /* Get the tested state */
            stTst = GetDebSmTst((uint)stLocal);
        }


        if (stTst == 0u)
        {
            /* no debounced result is up to now available this cycle */
            if (stTimer == 0u)
            {
                /* counter is inactiv since start of cycle */
                stReturn = 0;

            }
            else
            {
                /* first debouncing this cycle starting from FDC = 0 */
                if (stTstDeb == 0u)
                {
                    /* debounce direction is opposite to last state */
                    if (stFault == 0u)
                    {
                        /* scale preFault 1 .. +126 */
                        ctLimit = ctLimitDef;

                        /* avoid division by zero and scale up to avoid rounding problems */
                        if (ctLimit < 1u)
                        {
                            ctLimit = 1;
                        }
                        if (ctLimit < 16u)
                        {
                            ctLimit <<= 4u;
                            ctDeb   <<= 4u;
                        }

                        /* ctDeb can be multiplied by 8 because 3 MSBs are free,
                           with div of ctLimit by 16 the resulting resolution is based on 128 */
                        ctLimit = (ctLimit >> 4u);
                        ctInt = (uint)((ctDeb <<3u ) / ctLimit);
                        ctInt = (uint)SrvB_RangeLimiter_U32((uint32)ctInt,1u,126u);

                        stReturn = (sint8)ctInt;

                    }
                    else
                    {
                        /* scale prePassed  -1 .. -127 */
                        ctLimit = ctLimitOk;

                        /* avoid division by zero and scale up to avoid rounding problems */
                        if (ctLimit < 1u)
                        {
                            ctLimit = 1;
                        }
                        if (ctLimit < 16u)
                        {
                            ctLimit <<= 4u;
                            ctDeb   <<= 4u;
                        }

                        /* ctDeb can be multiplied by 8 because 3 MSBs are free,
                           with div of ctLimit by 16 the resulting resolution is based on 128 */
                        ctLimit = (ctLimit >> 4u);
                        ctInt = (uint)((ctDeb <<3u ) / ctLimit );
                        ctInt = (uint)SrvB_RangeLimiter_U32((uint32)ctInt,1u,127u);

                        stReturn =  - (sint8)ctInt ;
                    }
                }
                else
                {
                    /* verification of last state via tested debouncing */
                    if (stFault == 0u)
                    {
                        /* scale prePassed -1 .. -127 */
                        /* only defect limit is used for tested debouncing */
                        ctLimit = ctLimitDef;

                        /* avoid division by zero and scale up to avoid rounding problems */
                        if (ctLimit < 1u)
                        {
                            ctLimit = 1;
                        }
                        if (ctLimit < 16u)
                        {
                            ctLimit <<= 4u;
                            ctDeb   <<= 4u;
                        }

                        /* ctDeb can be multiplied by 8 because 3 MSBs are free,
                           with div of ctLimit by 16 the resulting resolution is based on 128 */
                        ctLimit = (ctLimit >> 4u);
                        ctInt = (uint)((ctDeb <<3u ) / ctLimit);
                        ctInt = (uint)SrvB_RangeLimiter_U32((uint32)ctInt,1u,127u);

                        stReturn = - (sint8)ctInt ;
                    }
                    else
                    {
                        /* scale preFault 1 .. +126 */
                        ctLimit = ctLimitDef;

                        /* avoid division by zero and scale up to avoid rounding problems */
                        if (ctLimit < 1u)
                        {
                            ctLimit = 1;
                        }
                        if (ctLimit < 16u)
                        {
                            ctLimit <<= 4u;
                            ctDeb   <<= 4u;
                        }

                        /* ctDeb can be multiplied by 8 because 3 MSBs are free,
                           with div of ctLimit by 16 the resulting resolution is based on 128 */
                        ctLimit = (ctLimit >> 4u);
                        ctInt = (uint)((ctDeb <<3u ) / ctLimit);
                        ctInt = (uint)SrvB_RangeLimiter_U32((uint32)ctInt,1u,126u);

                        stReturn = (sint8)ctInt;
                    }

                }
            }
        }
        else
        {
            /* debounced result is available this cycle */
            if (stTimer == 0u)
            {
                /* counter is inactiv return last debounced state */
                if (stFault == 0u)
                {
                    /* passed debounced OK */
                    stReturn = -128;
                }
                else
                {
                    /* debounced fault */
                    stReturn = 127;
                }

            }
            else
            {
                /* debouncing is active */
                /* tested is already set so it is no testing debouncing,
                   direction is opposite to last state */
                if (stFault == 0u)
                {
                    /* scale preFault 1 .. +126, because fault causes FDC to >0  */
                    ctLimit = ctLimitDef;

                    /* avoid division by zero and scale up to avoid rounding problems */
                    if (ctLimit < 1u)
                    {
                        ctLimit = 1;
                    }
                    if (ctLimit < 16u)
                    {
                        ctLimit <<= 4u;
                        ctDeb   <<= 4u;
                    }

                    /* ctDeb can be multiplied by 8 because 3 MSBs are free,
                       with div of ctLimit by 16 the resulting resolution is based on 128 */
                    ctLimit = (ctLimit >> 4u);
                    ctInt = (uint)((ctDeb <<3u ) / ctLimit);
                    ctInt = (uint)SrvB_RangeLimiter_U32((uint32)ctInt,1u,126u);

                    stReturn = (sint8)ctInt;
                }
                else
                {
                    /* scale prePassed +126 .. -127 */
                    ctLimit = ctLimitOk;

                    /* avoid division by zero and scale up to avoid rounding problems */
                    if (ctLimit < 1u)
                    {
                        ctLimit = 1;
                    }
                    if (ctLimit < 32u)
                    {
                        ctLimit <<= 5u;
                        ctDeb   <<= 5u;
                    }

                    /* ctDeb can be multiplied by 8 because 3 MSBs are free,
                       with div of ctLimit by 32 the resulting resolution is based on 256 */
                    ctLimit = (ctLimit >> 5u);
                    ctInt = (uint)((ctDeb <<3u ) / ctLimit);
                    ctInt = (uint)SrvB_RangeLimiter_U32((uint32)ctInt,1u,253u);

                    stReturn = (sint8)((sint16)126 - (sint16)ctInt);
                }
            }

        }
    }
    else if (  (numCheck < (uint)DSM_ctCfgPreDebNoDebMax)
             ||(numCheck >= DSM_ctCfgPreDebArMonInternalMax) )
    {
        /* DFC has debounce method NO_DEBOUNCE or NATIVE */

        /* Check for validity of DFC number to prevent invaldid array access */
        if (numCheck < DSM_ctCfgDFCMax)
        {
            /* single DFC_st read, assumed atomic */
            DSM_SFCInt_t stDfc = DFC_st[numCheck];
            stReturn = DSM_GetDebFaultDetCntFromDfcSt(stDfc);
        }
    }
#if (DDRC_CT_ARDEB > 0)
    else if (numCheck < (uint)DSM_ctCfgPreDebArCtrBaseClassMax)
    {
        /* AR debounce method */
        /* due to calibration approach we cannot reuse Dem_DebCalculateFaultDetectionCounter() */
        Dem_DebGetLimits funcPoint;
        const void* paramSet;
        /* sint16_least is required to avoid compiler warning at call of funcPointer_GetLimits */
        sint16_least minThreshold;
        sint16_least maxThreshold;
        sint16 debounceCounter;
        uint16 idxParamSet;
        uint16 idxDfcArDeb;
        uint8  idxDebMethod;

        /* unused default initialisation */
        idxDebMethod = 0;
        idxParamSet  = 0;
        paramSet = NULL_PTR;

        if (numCheck < DSM_ctCfgPreDebArTimeMax)
        {
#if (DDRC_CT_ARTIME_DEB > 0)
            idxDebMethod = DEM_DEBMETH_IDX_ARTIME;
            idxParamSet  = ((uint16)numCheck - DSM_ctCfgPreDebNoDebMax);
            paramSet     = &DDRC_DebArTime;
#endif
            ;
        }
#if (DDRC_CT_ARCOUNTER_DEB > 0)
        else if (numCheck < DSM_ctCfgPreDebArCounterMax)
        {
            idxDebMethod = DEM_DEBMETH_IDX_ARCOUNTER;
            idxParamSet  = ((uint16)numCheck - DSM_ctCfgPreDebArTimeMax);
            paramSet     = &DDRC_DebArCounter;
        }
#endif
#if (DDRC_CT_ARCTRBASECLASS_DEB > 0)
        else if (numCheck < DSM_ctCfgPreDebArCtrBaseClassMax)
        {
            idxDebMethod = DEM_DEBMETH_IDX_ARCTRBASECLASS;
            idxParamSet  = DSM_idxCalibArCtrBaseClass[(numCheck - DSM_ctCfgPreDebArCounterMax)];
            paramSet     = &DDRC_DebArCtrBase;
        }
#endif
        else
        {
            ;
        }

        idxDfcArDeb     = ((uint16)numCheck - DSM_ctCfgPreDebNoDebMax);
        debounceCounter = DDRC_ctArDebLvl[idxDfcArDeb];

        /* retrieve debounce limits */
        funcPoint = Dem_Cfg_DebClasses[idxDebMethod].funcPointer_GetLimits;
        (*funcPoint) (paramSet, idxParamSet, &minThreshold, &maxThreshold);

        if (debounceCounter > 0)
        {
            stReturn =  (sint8) (((sint32)debounceCounter * DEM_DEB_DEBLEVEL_MAXTHRESHOLD) / (maxThreshold));
        }
        else if (debounceCounter < 0)
        {
            stReturn =  (sint8) (((sint32)debounceCounter * DEM_DEB_DEBLEVEL_MINTHRESHOLD) / (minThreshold));
        }
        else
        {
            stReturn = 0;
        }
    }
#endif
#if (DDRC_CT_ARMONINTERNAL_DEB > 0)
    else /*if (numCheck < (uint)DSM_ctCfgPreDebArMonInternalMax) This if condition is always TRUE*/
    {
        /* AR callback */
        uint16 idxDfcArDeb;
        sint8  debounceCounter;

        debounceCounter = 0;    /* init value */
        idxDfcArDeb  = ((uint16)numCheck - DSM_ctCfgPreDebArCtrBaseClassMax);
        if (DDRC_GetFdcArMonIntEvtFunc[idxDfcArDeb] == NULL_PTR)
        {
            debounceCounter = DSM_GetDebFaultDetCntFromDfcSt(DFC_st[numCheck]);
        }
        else
        {
            (DDRC_GetFdcArMonIntEvtFunc[idxDfcArDeb])(&debounceCounter);
        }
        stReturn = (sint8) debounceCounter;
    }
#else
    else
    {
        ; /* should not happen, unknown debounce category */
    }
#endif
    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
