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
 *              DSM - predebouncing of fault checks: function switch.
 *
 * \scope       API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"     /* Project definitions */
#include "ddrc_inf.h"   /* Interface header */

/* TODO nicer solutions for those includes due to enable check at DDRC_Proc_ArDebMainFunction */
#include "dsm2autosar_dem_types.h"
#include "dsm2autosar_dem_prot.h"       /* Dem_disableEventStatusUpdateGroup */
#include "dsm2autosar_dem_dcm_conf.h"   /* getDTCGroupMskOfEvent() */


/**
 ***************************************************************************************************
 * Debounced fault check report interface for AR debounce methods
 *
 * This function debounces the test result and
 * reports the new fault state informations to the DSM,
 * via the native interface. For the real debounce functionality
 * subroutines are called depending on the assigned debounce method
 *
 * \param            CName = Name of fault check = reference constant of DSM_DFCType
 * \param            stResult = AR diagnosis result {DEM_EVENT_STATUS_[PRE]PASSED\FAILED}
 *
 * \return           void
 *
 ****************************************************************************************************
 */
void DSM_ArDebRepCheck(
        DSM_DFCType CName
       ,Dem_EventStatusType stResult
)
{
#if (DDRC_CT_ARDEB > 0)
    Dem_DebFilter funcPoint;
    const void* paramSet;
    uint32 myCnt;
#endif
    uint16 numDfc;
#if (DDRC_CT_ARDEB > 0)
    uint16 idxDfcArDeb;
    uint16 idxParamSet;
    uint8  idxDebMethod;
    bool   stUpdt;
#endif

    /* parameter is unused in some configurations */
    PARAM_UNUSED(stResult);

#if (DDRC_CT_ARDEB > 0)
    /* unused default initialisation */
    idxDebMethod = DEM_DEBMETH_IDX_MONINTERNAL;
    idxParamSet  = 0;
    paramSet = NULL_PTR;
#endif

    numDfc = CName.id;

    if ((numDfc < DSM_ctCfgPreDebNoDebMax) || (numDfc >= DSM_ctCfgPreDebArCtrBaseClassMax))
    {
        /* Dfc uses original DGS DDRC debounce method, nothing to do here */
        ;
    }
    else
    {
        if (numDfc < DSM_ctCfgPreDebArTimeMax)
        {
#if (DDRC_CT_ARTIME_DEB > 0)
            idxDebMethod = DEM_DEBMETH_IDX_ARTIME;
            idxParamSet  = (numDfc - DSM_ctCfgPreDebNoDebMax);
            paramSet     = &DDRC_DebArTime;
#endif
            ;
        }
#if (DDRC_CT_ARCOUNTER_DEB > 0)
        else if (numDfc < DSM_ctCfgPreDebArCounterMax)
        {
            idxDebMethod = DEM_DEBMETH_IDX_ARCOUNTER;
            idxParamSet  = (numDfc - DSM_ctCfgPreDebArTimeMax);
            paramSet     = &DDRC_DebArCounter;
        }
#endif
#if (DDRC_CT_ARCTRBASECLASS_DEB > 0)
        else if (numDfc < DSM_ctCfgPreDebArCtrBaseClassMax)
        {
            idxDebMethod = DEM_DEBMETH_IDX_ARCTRBASECLASS;
            idxParamSet  = DSM_idxCalibArCtrBaseClass[(numDfc - DSM_ctCfgPreDebArCounterMax)];
            paramSet     = &DDRC_DebArCtrBase;
        }
#endif
        else
        {
            /* Dfc uses ArMonInternal, nothing to do */
            ;
        }
    }

#if (DDRC_CT_ARDEB > 0)
    if (numDfc >= DSM_ctCfgPreDebNoDebMax)
    {
    idxDfcArDeb  = (numDfc - DSM_ctCfgPreDebNoDebMax);
    funcPoint = Dem_Cfg_DebClasses[idxDebMethod].funcPointer_Filter;

    if (funcPoint != NULL_PTR)
    {
        myCnt = 0;
        stUpdt = FALSE;
        while (stUpdt == FALSE)
        {
            sint16 ctDebLvlOld;
            sint16 ctDebLvlNew;
            Dem_EventStatusType stLstRprtEveOld;
            Dem_EventStatusType stLstRprtEveNew;
            Dem_DebouncedActionType stReturn;

            ctDebLvlOld = DDRC_ctArDebLvl[idxDfcArDeb];
            ctDebLvlNew = ctDebLvlOld;
            stLstRprtEveOld = DDRC_stLstRprtEve[idxDfcArDeb];
            stLstRprtEveNew = stLstRprtEveOld;

            stReturn = (*funcPoint) ((Dem_EventIdType)idxDfcArDeb, &stResult, paramSet, idxParamSet, &ctDebLvlNew, &stLstRprtEveNew);
            /* DDRC does not use Dem_DebouncedActionType stReturn,
             * because there are no corresponding features  */
            PARAM_UNUSED(stReturn);

            stUpdt = DSM_ArDebPassDfcRprt(
                    CName,
                    ctDebLvlOld,
                    ctDebLvlNew,
                    stResult,
                    stLstRprtEveOld,
                    stLstRprtEveNew);

            if (stUpdt == FALSE)
            {
                DFC_CntCllsn(&DFC_nrCllsnReport, &myCnt, (uint16)CName.id);

                if (myCnt > DFC_REPORT_ROLLBACK_LIMIT)
                {
                    /* drop the event by leaving the loop */
                    stUpdt = TRUE;
                    DFES_MON(DSM_ROLLBACK_LIMIT, CName.id, 0);
                    }
                }
            }
        }
    }
#endif
}


/**
 ***************************************************************************************************
 * Reset predebouncing of check, for AR debounce methods. Check if a native update of DFC_st is
 * necessary.
 *
 * \param            CName = Name of fault check = reference constant of DSM_DFCType
 *
 * \return           void
 *
 ****************************************************************************************************
 */
void DSM_ArDebResetDebounce(
        DSM_DFCType CName
)
{
#if (DDRC_CT_ARDEB > 0)
    uint32 stClbDisblMsk;
    uint16 numDfc;


    numDfc = CName.id;
    stClbDisblMsk = DFC_GetCtlDisableMsk(numDfc);

    if ( /* ignore reports from static unused dfcs completely */
		(!SrvB_GetBitU32_B(stClbDisblMsk,DFC_DISBL_MSK_DFC_UNUSED_POS))
        &&(numDfc < (uint16) DSM_ctCfgPreDebArCtrBaseClassMax)
        &&(numDfc >= (uint16) DSM_ctCfgPreDebNoDebMax)
       )
    {
        uint32 myCnt;
        uint16 idxDfcArDeb;
        bool   stUpdt;

        idxDfcArDeb  = (numDfc - DSM_ctCfgPreDebNoDebMax);
        myCnt = 0;
        stUpdt = FALSE;
        while (stUpdt == FALSE)
        {
            sint16 ctDebLvlOld;
            sint16 ctDebLvlNew;
            Dem_EventStatusType stLstRprtEveOld;
            Dem_EventStatusType stLstRprtEveNew;
            Std_ReturnType stReturn;

            ctDebLvlOld = DDRC_ctArDebLvl[idxDfcArDeb];
            ctDebLvlNew = ctDebLvlOld;
            stLstRprtEveOld = DDRC_stLstRprtEve[idxDfcArDeb];
            stLstRprtEveNew = stLstRprtEveOld;

            /* check for reset of ArDebounceMethods */
            if(Dem_IsEvtDebBehaviorReset(idxDfcArDeb))
            {
                stReturn = Dem_ResetEventDebounceStatusInt(idxDfcArDeb, DEM_DEBOUNCE_STATUS_RESET, &ctDebLvlNew, &stLstRprtEveNew);
            }
            else
            {
                stReturn = Dem_ResetEventDebounceStatusInt(idxDfcArDeb, DEM_DEBOUNCE_STATUS_FREEZE, &ctDebLvlNew, &stLstRprtEveNew);
            }
            PARAM_UNUSED(stReturn);

            stUpdt = DSM_ArDebPassDfcRprt(
                    CName,
                    ctDebLvlOld,
                    ctDebLvlNew,
                    /* stLstRprtEveNew represents the current stResult with DEM_EVENT_STATUS_INVALIDREPORT */
                    stLstRprtEveNew,
                    stLstRprtEveOld,
                    stLstRprtEveNew);

            if (stUpdt == FALSE)
            {
                DFC_CntCllsn(&DFC_nrCllsnReport, &myCnt, (uint16)CName.id);

                if (myCnt > DFC_REPORT_ROLLBACK_LIMIT)
                {
                    /* drop the event by leaving the loop */
                    stUpdt = TRUE;
                    DFES_MON(DSM_ROLLBACK_LIMIT, CName.id, 0);
                }
            }
        }
    }
#else
    PARAM_UNUSED(CName.id);
#endif
}


void DDRC_Proc_ArDebMainFunction_10ms(void)
{
#if (DDRC_CT_ARTIME_DEB > 0)
    Dem_DebCyclic funcPoint;
    const void* paramSet;
    uint32 myCnt;
    uint16 numDfc;
    uint8  idxDebMethod;
    bool   stUpdt;


    idxDebMethod = DEM_DEBMETH_IDX_ARTIME;
    funcPoint = Dem_Cfg_DebClasses[idxDebMethod].funcPointer_Cyclic;
    paramSet  = &DDRC_DebArTime;;

    /* loop all ArTime Dfcs, continous reports */
    for (numDfc = DSM_ctCfgPreDebNoDebMax; (numDfc < DSM_ctCfgPreDebArTimeMax); numDfc++)
    {
        DSM_DFCType CName;

        /* ArTime debounced dfc */
        CName.id        = numDfc;
        CName.debmode   = NO_DEBOUNCE;

        if(
             ((Dem_disableEventStatusUpdateGroup & getDTCGroupMskOfEvent(numDfc)) > 0u)
           ||((DSM_GetDFCDisblSt(numDfc) & (DSM_ST_DFC_DYN_DISBL_MSK|DSM_ST_DFC_STAT_DISBL_MSK)) > 0u)
        )
        {
            DSM_ArDebResetDebounce(CName);
        }
        else
        {

            uint16 idxDfcArDeb;
            uint16 idxParamSet;

            idxDfcArDeb  = (numDfc - DSM_ctCfgPreDebNoDebMax);
            idxParamSet  = (numDfc - DSM_ctCfgPreDebNoDebMax);

            myCnt = 0;
            stUpdt = FALSE;
            while (stUpdt == FALSE)
            {
                sint16 ctDebLvlOld;
                sint16 ctDebLvlNew;
                Dem_EventStatusType stLstRprtEveOld;
                Dem_EventStatusType stLstRprtEveNew;

                ctDebLvlOld = DDRC_ctArDebLvl[idxDfcArDeb];
                ctDebLvlNew = ctDebLvlOld;
                stLstRprtEveOld = DDRC_stLstRprtEve[idxDfcArDeb];
                stLstRprtEveNew = stLstRprtEveOld;

                /* Dem_DebArTime_Cyclic() evaluates EnableConditions/disable mask and EnabledByDtcSetting */
                (*funcPoint) ((Dem_EventIdType)idxDfcArDeb, paramSet, idxParamSet, &ctDebLvlNew, &stLstRprtEveNew);

                /* There are continous passed / failed reports after debouncing has elapsed */
                stUpdt = DSM_ArDebPassDfcRprt(
                        CName,
                        ctDebLvlOld,
                        ctDebLvlNew,
                        /* the original CDG interface does not return an updated Dem_EventStatusType with Dem_DebCyclic
                         * so we reuse stLstRprtEveNew of TryAndRollback */
                        stLstRprtEveNew,
                        stLstRprtEveOld,
                        stLstRprtEveNew);

                if (stUpdt == FALSE)
                {
                    DFC_CntCllsn(&DFC_nrCllsnReport, &myCnt, (uint16)CName.id);

                    if (myCnt > DFC_REPORT_ROLLBACK_LIMIT)
                    {
                        /* drop the event by leaving the loop */
                        stUpdt = TRUE;
                        DFES_MON(DSM_ROLLBACK_LIMIT, CName.id, 0);
                    }
                }
            }
        }
    }
#endif
}


/**
 ***************************************************************************************************
 * Pass the debounce progress of AR debounce method, to DFC native interface.
 *
 * This function debounces the test result and
 * reports the new fault state informations to the DSM,
 * via the native interface. For the real debounce functionallity
 * subroutines are called depending on the assigned debounce method
 *
 * \param   CName = Name of fault check = reference constant of DSM_DFCType
 * \param   ctDebLvlOld = debounce level at start of update for TryAndRollback
 * \param   ctDebLvlNew = resulting debounce level to update via TryAndRollback
 * \param   stResult    = current debounced result
 * \param   stLstRprtEveOld = last reported event at start of update for TryAndRollback
 * \param   stLstRprtEveNew = resulting last reported to update via TryAndRollback,
 *                            stLstRprtEveNew is redundant to stResult
 *                            but doubled for conformity of TryAndRollback implementation
 *
 * \return  bool for TryAndRollback
 *
 ****************************************************************************************************
 */
bool DSM_ArDebPassDfcRprt(
        DSM_DFCType CName,
        sint16 ctDebLvlOld,
        sint16 ctDebLvlNew,
        Dem_EventStatusType stResult,
        Dem_EventStatusType stLstRprtEveOld,
        Dem_EventStatusType stLstRprtEveNew
)
{
    uint   stDsmResult;     /* parameter for DSM_RepCheck */
    uint   stDsmTst;        /* parameter for DSM_RepCheck */
    uint   stDsmDeb;        /* parameter for DSM_RepCheck */
    uint16 numDfc;

    bool stDoDfcReport;
    bool stUpdt;

    numDfc = CName.id;

    /* unused default initialisation */
    stDoDfcReport = FALSE;
    stDsmResult = DSM_FAULT_PERCENT_00;
    stDsmDeb    = DSM_DEBOUNCE_PERCENT_00;
    stDsmTst    = DSM_TST_NOT_READY;

    stUpdt = FALSE;

    if (stResult == DEM_EVENT_STATUS_PASSED)
    {
        /* full debounced heal */
        stDsmResult = DSM_FAULT_PERCENT_00;
        stDsmDeb    = DSM_DEBOUNCE_PERCENT_00;
        stDsmTst    = DSM_TST_READY;
        stDoDfcReport  = TRUE;
    }
    else if (stResult == DEM_EVENT_STATUS_FAILED)
    {
        /*  full debounced fault */
        stDsmResult = DSM_FAULT_PERCENT_100;
        stDsmDeb    = DSM_DEBOUNCE_PERCENT_100;
        stDsmTst    = DSM_TST_READY;
        stDoDfcReport  = TRUE;
    }
    else if (stResult == DEM_EVENT_STATUS_INVALIDREPORT)
    {
        /* reset debounce use case */
        bool stLdf;

        stLdf = (bool)((((DFC_st[numDfc]) & DSM_ST_CHECK_INT_LDF_MSK) > 0u) ? TRUE : FALSE);

        if (stLdf)
        {
            stDsmResult = DSM_FAULT_PERCENT_100;
            stDsmDeb    = DSM_DEBOUNCE_PERCENT_100;

        }
        else
        {
            stDsmResult = DSM_FAULT_PERCENT_00;
            stDsmDeb    = DSM_DEBOUNCE_PERCENT_00;
        }

        stDoDfcReport  = TRUE;
        /* falling edge at tested state is handled within DSM_RepCheck() */
        stDsmTst    = DSM_TST_NOT_READY;
    }
    else
    {
        /* pass intermediate results, even for tested debouncing */
        bool stLdf;

        stLdf = (bool)((((DFC_st[numDfc]) & DSM_ST_CHECK_INT_LDF_MSK) > 0u) ? TRUE : FALSE);

        if(  (!(stLdf) && (stResult == DEM_EVENT_STATUS_PREFAILED))
           ||( (stLdf) && (stResult == DEM_EVENT_STATUS_PREPASSED))
        )
        {
        /* change of mind debouncing */
            sint8 fltDetCtr;

            fltDetCtr = DSM_GetDebFaultDetCnt(CName);

            if (stResult == DEM_EVENT_STATUS_PREPASSED)
            {
                stDsmResult = DSM_FAULT_PERCENT_00;
                stDsmDeb    = DSM_DEBOUNCE_PERCENT_100;
                if (fltDetCtr < 0)
                {
                    sint16 stDebTmp;
                    /* scale the negative fltDetCtr progress from (-1..-128) to (15..0) */
                    stDebTmp = ((sint16)fltDetCtr * (sint16)DSM_ST_CHECK_ST_DEB_MAX) / (sint16)DEM_DEB_DEBLEVEL_MINTHRESHOLD;
                    /* stDebTmp is positive now */
                    stDsmDeb = (uint)DSM_ST_CHECK_ST_DEB_MAX - (uint)stDebTmp;
                }
            }
            else /*if (stResult == DEM_EVENT_STATUS_PREFAILED) This if condition is always TRUE*/
            {
                stDsmResult = DSM_FAULT_PERCENT_100;
                stDsmDeb    = DSM_DEBOUNCE_PERCENT_00;
                if (fltDetCtr > 0)
                {
                    sint16 stDebTmp;
                    /* scale the positive fltDetCtr progress from (1..127) to (0..15) */
                    stDebTmp = ((sint16)fltDetCtr * (sint16)DSM_ST_CHECK_ST_DEB_MAX) / (sint16)DEM_DEB_DEBLEVEL_MAXTHRESHOLD;
                    stDsmDeb = (uint)stDebTmp;
                }
            }            
        }
        else
        {
        /* tested debouncing */
            if (stResult == DEM_EVENT_STATUS_PREPASSED)
            {
                stDsmResult = DSM_FAULT_PERCENT_00;
                stDsmDeb    = DSM_DEBOUNCE_PERCENT_00;
            }
            else if (stResult == DEM_EVENT_STATUS_PREFAILED)
            {
                stDsmResult = DSM_FAULT_PERCENT_100;
                stDsmDeb    = DSM_DEBOUNCE_PERCENT_100;
            }
            else
            {
                ;
            }
        }

        /* falling edge at tested state is handled within DSM_RepCheck() */
        stDsmTst    = DSM_TST_NOT_READY;
        stDoDfcReport  = TRUE;
    }

    if (stDoDfcReport)
    {
        stUpdt = DSM_RepCheckInt
            (
                CName,
                stDsmResult,
                stDsmTst,
                stDsmDeb,
                0u,
                TRUE,
                (uint32)ctDebLvlOld,
                (uint32)ctDebLvlNew,
                stLstRprtEveOld,
                stLstRprtEveNew
            );
    }
    else
    {
        /* even tested debouncing is handled via DSM_RepCheckInt(),
         * there is currently no use case for stDoDfcReport == FALSE */
        /* update only the ArDebounce level and status but not Dfc status during tested debouncing */
        uint16 idxDfcArDeb;

        idxDfcArDeb  = (numDfc - DSM_ctCfgPreDebNoDebMax);

        DSM_LCK_START();
        if(  (DDRC_ctArDebLvl[idxDfcArDeb]   == ctDebLvlOld)
           &&(DDRC_stLstRprtEve[idxDfcArDeb] == stLstRprtEveOld)
        )
        {
            DDRC_ctArDebLvl[idxDfcArDeb]   = ctDebLvlNew;
            DDRC_stLstRprtEve[idxDfcArDeb] = stLstRprtEveNew;
            stUpdt = TRUE;
        }
        DSM_LCK_END();
    }

    return (stUpdt);
}


__PRAGMA_USE__CODE__dsm__NormalSpeed__END
