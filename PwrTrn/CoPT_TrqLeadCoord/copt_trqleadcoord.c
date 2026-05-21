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
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "srvx.h"
#include "copt_msg.h"
#include "copt_trqleadcoord_dat.h"

/*
 ***************************************************************************************************
 * Library functions with inline/no-inline implementation (always include the code)
 ***************************************************************************************************
 */

#include "copt_trqleadcoord_inl.h"

/* start of system constant check */
#ifndef CMBTYP_SY
  #error '>>>> CMBTYP_SY not defined!'
#endif

#ifndef ACTTRQCO_SY
  #error '>>>> ACTTRQCO_SY not defined!'
#endif

#ifndef TCSOVRDSTSCINC_SY
  #error '>>>> TCSOVRDSTSCINC_SY not defined!'
#endif

#ifndef DCSOVRDSTRAPRT_SY
  #error '>>>> DCSOVRDSTRAPRT_SY not defined!'
#endif

#ifndef DCSOVRDSTSCDEC_SY
  #error '>>>> DCSOVRDSTSCDEC_SY not defined!'
#endif

#ifndef  DFFTLPRTOVRDSTSCINC_SY
  #error '>>>>  DFFTLPRTOVRDSTSCINC_SY not defined!'
#endif

#ifndef ENGOPMODE_SY
  #error '>>>> ENGOPMODE_SY not defined!'
#endif

/* end of system constant check */


/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * private Type definitions
 ***************************************************************************************************
 */

 /*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

void CoPT_TrqLeadCoord_Proc(void);
void CoPT_TrqLeadCoord_Proc_Ini(void);

/*
 ***************************************************************************************************
 * local Variables
 ***************************************************************************************************
 */

#if (CMBTYP_SY == CMBTYP_DS)

__PRAGMA_USE__pt__10ms__RAM__x32__START
    static sint32   CoPT_TrqCurrCoord_RampState;
__PRAGMA_USE__pt__10ms__RAM__x32__END

__PRAGMA_USE__pt__10ms__RAM__x16__START
    static sint16   CoPT_TrqCurrCoord_RampDir;
__PRAGMA_USE__pt__10ms__RAM__x16__END

__PRAGMA_USE__pt__10ms__RAM__x32__START
    static sint32   CoPT_tiDebTraCurrIntv;
__PRAGMA_USE__pt__10ms__RAM__x32__END

#endif

__PRAGMA_USE__pt__10ms__RAM__x32__START
static sint32   CoPT_TrqLeadCoord_RampState;
__PRAGMA_USE__pt__10ms__RAM__x32__END

__PRAGMA_USE__pt__10ms__RAM__x16__START
static sint16   CoPT_TrqLeadCoord_RampDir;
__PRAGMA_USE__pt__10ms__RAM__x16__END

__PRAGMA_USE__pt__10ms__RAM__x32__START
static sint32   CoPT_tiDebTraLeadIntv;
__PRAGMA_USE__pt__10ms__RAM__x32__END

/**
 ***************************************************************************************************
 * Description :  Initialization function for CoPT_TrqLeadCoord_Proc
 *
 * Input messages:   -
 *
 * Output messages:
 *
 *
 ***************************************************************************************************
 */
void CoPT_TrqLeadCoord_Proc_Ini(void)
{
    CoPT_TrqLeadCoord_Init_inl();
}

/**
 ***************************************************************************************************
 *
 * File:            copt_trqleadcoord.c
 *
 * Source:          (SF/P-PT1) Israel
 *
 * Description:     Coordination of lead transmission torque intervention
 *
 * Input messages:  CoVeh_trqLead
 *                  PT_rTrq
 *                  PT_trqLos
 *                  PT_trqTraPrt
 *                  Tra_trqLeadMax
 *                  Tra_trqLeadMin
 *                  VehMot_trqLeadPOp
 *                  VehMot_trqLeadTCS
 *                  VehMot_trqDCS
 *                  VehMot_trqPrtDfftl
 *
 * Output messages: CoPT_trqCurr
 *                  CoPT_trqLead
                    CoPT_trqLeadTCSClth
 *                  CoPT_trqLeadPOp
 *
 * Remarks:
 *
 * Exceptions:
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__pt__NormalSpeed__START
void CoPT_TrqLeadCoord_Proc(void)
{
    /* locals */
#if (CMBTYP_SY == CMBTYP_DS)

    sint16  trqCurrDecMin;
    sint16  trqCurrIncMax;
    bool    stCurrDebIn;
    bool    stCurrDebOut;

#endif

    sint16  trqLeadClth;
    sint16  trqDCSClth;
    sint16  trqPrtDfftlClth;
    sint16  trqDecIntv;
    sint16  trqLeadDecMin;
    sint16  trqIncIntv;
    sint16  trqLeadIncMax;
    sint16  trqPrtIntv;
    bool    stLeadDebIn;
    bool    stLeadDebOut;
#if(ACTTRQCO_SY > 0)
    bool    bTraIncIntvActvLead;
    bool    bTraDecIntvActvLead;
    bool    bTraPrtIntvActvLead;
#endif


    /* instrument at the beginning of process */

/***************************************************************************************************
    Begin of "Torque Conversion"
***************************************************************************************************/
    /* torque conversion from transmission output torque into clutch torque */

    trqLeadClth = SrvB_Add16(SrvB_MulDiv32(CoVeh_trqLead, NORM_TRQ2TRQPRPHIGH, PT_rTrq), PT_trqLos);
    CoPT_trqLeadClth_mp = trqLeadClth;

    if (TCSOVRDSTSCINC_SY == TCS_OVRDS_TSCINC)
    {
        CoPT_trqLeadTCSClth = SrvB_Add16(SrvB_MulDiv32(VehMot_trqLeadTCS, NORM_TRQ2TRQPRPHIGH,
        PT_rTrq), PT_trqLos);
    }

    if ((DCSOVRDSTRAPRT_SY == DCS_OVRDS_TRAPRT)||(DCSOVRDSTSCDEC_SY == DCS_OVRDS_TSCDEC))
    {
        trqDCSClth = SrvB_Add16(SrvB_MulDiv32(VehMot_trqDCS, NORM_TRQ2TRQPRPHIGH, PT_rTrq), PT_trqLos);
    }

    if (DFFTLPRTOVRDSTSCINC_SY || DFFTLPRT_OVRDS_TSCINC)
    {
        trqPrtDfftlClth = SrvB_Add16(SrvB_MulDiv32(VehMot_trqPrtDfftl, NORM_TRQ2TRQPRPHIGH, PT_rTrq),
         PT_trqLos);
    }

    /* torque conversion of VehMot_trqLeadPOp moved to "TraIncIntv" */

/***************************************************************************************************
    End of "Torque Conversion"
***************************************************************************************************/


/***************************************************************************************************
    Begin of "Torque Coordination"
***************************************************************************************************/
    /*----------------------------------------------------------------------------------------------
    Begin of "TraDecIntv"
    ----------------------------------------------------------------------------------------------*/
    if (DCSOVRDSTSCDEC_SY == DCS_OVRDS_TSCDEC)
    {
        trqDecIntv = SrvB_Max_S16((sint16)Tra_trqLeadMax, trqDCSClth);
    }
    else
    /* MISRA RULE 52 VIOLATION: */
    {
        trqDecIntv = Tra_trqLeadMax;
    }

    /* Begin of "Torque Lead Intervention"   */
    stLeadDebIn = (uint8)(trqDecIntv < trqLeadClth);

    /* Begin of "Lead_Intv_Debounce" */
    /* MISRA RULE 42 VIOLATION: */
    stLeadDebOut =(uint8) SrvX_TrnOnDly(stLeadDebIn, &CoPT_tiDebTraLeadIntv, CoPT_tiDebLead_C, DT);
    /* End of "Lead_Intv_Debounce"          */
    /* Init of Ramp */
    if (!stLeadDebOut)
    {
        SrvX_RampSetState(&CoPT_TrqLeadCoord_RampState, trqLeadClth);
        /* Set RampDir to End, to stop teh last finished ramping */
        CoPT_TrqLeadCoord_RampDir=RAMP_END;
    }
    /* End of Init of Ramp */
    if (stLeadDebIn)
    {
        if (!stLeadDebOut)
        {
            trqLeadDecMin = trqLeadClth;
        }
        else
        {
            trqLeadDecMin = SrvB_Min_S16(trqDecIntv, trqLeadClth);
            trqLeadDecMin = (sint16)SrvX_Ramp(trqLeadDecMin, &CoPT_TrqLeadCoord_RampState,
            &CoPT_TrqLeadCoord_RampDir, &CoPT_dtrqLeadCorP, DT);
        }
    }
    else
    {
        trqLeadDecMin = trqDecIntv;
    }
    trqLeadDecMin = SrvB_Min_S16(trqLeadDecMin, trqLeadClth);
    /* End of "Torque Lead Intervention" */

    /* Begin of DS-specific Curr-path calculation*/
#if (CMBTYP_SY == CMBTYP_DS)

        /* Begin of "Torque Curr Intervention"   */
        stCurrDebIn = (uint8)(trqDecIntv < trqLeadClth);

        /* Begin of "Curr_Intv_Debounce"            */
        /* MISRA RULE 42 VIOLATION: */
        stCurrDebOut = (uint8)SrvX_TrnOnDly(stLeadDebIn, &CoPT_tiDebTraCurrIntv, CoPT_tiDebCurr_C, DT);
        /* End of "Curr_Intv_Debounce"*/
        /* Init of Ramp */
        if (!stCurrDebOut)
        {
            SrvX_RampSetState(&CoPT_TrqCurrCoord_RampState, trqLeadClth);
            /* Set RampDir to End, to stop the last finished ramping */
            CoPT_TrqCurrCoord_RampDir=RAMP_END;
        }
        /* End of Init of Ramp */
        if (stCurrDebIn)
        {
            if (!stCurrDebOut)
            {
                trqCurrDecMin = trqLeadClth;
            }
            else
            {
                trqCurrDecMin = SrvB_Min_S16(trqDecIntv, trqLeadClth);
                trqCurrDecMin = (sint16)SrvX_Ramp(trqCurrDecMin, &CoPT_TrqCurrCoord_RampState,
                &CoPT_TrqCurrCoord_RampDir, &CoPT_dtrqCurrCorP, DT);
            }
        }
        else
        {
            trqCurrDecMin = trqDecIntv;
        }
        trqCurrDecMin = SrvB_Min_S16(trqCurrDecMin, trqLeadClth);
        /* End of "Torque Curr Intervention" */
        CoPT_trqCurrDecMin_mp = trqCurrDecMin;

#endif
    /* End of DS-specific Curr-path calculation*/

    /*----------------------------------------------------------------------------------------------
    End of "TraDecIntv"
    ----------------------------------------------------------------------------------------------*/

    CoPT_trqLeadDecMin_mp = trqLeadDecMin;

    /*----------------------------------------------------------------------------------------------
    Begin of "TraIncIntv"
    ----------------------------------------------------------------------------------------------*/
    /*  coordination of increasing torque intervention from transmission
        Tra_trqDesMin = Increasing transmission intervention      */
    if ((TCSOVRDSTSCINC_SY == TCS_OVRDS_TSCINC)||(DFFTLPRTOVRDSTSCINC_SY == DFFTLPRT_OVRDS_TSCINC))
    {
        if ((TCSOVRDSTSCINC_SY == TCS_OVRDS_TSCINC)&&(DFFTLPRTOVRDSTSCINC_SY ==
        DFFTLPRT_OVRDS_TSCINC))
        {
            trqIncIntv = SrvB_Min_S16((sint16)CoPT_trqLeadTCSClth, trqPrtDfftlClth);
            trqIncIntv = SrvB_Min_S16((sint16)Tra_trqLeadMin, trqIncIntv);
        }
        else
        /* MISRA RULE 52 VIOLATION: */
        {
            if (DFFTLPRTOVRDSTSCINC_SY == DFFTLPRT_OVRDS_TSCINC)
            {
                trqIncIntv = SrvB_Min_S16((sint16)Tra_trqLeadMin, trqPrtDfftlClth);
            }
            else
            {
                trqIncIntv = SrvB_Min_S16((sint16)Tra_trqLeadMin, (sint16)CoPT_trqLeadTCSClth);
            }
        }
    }
    else
    /* MISRA RULE 52 VIOLATION: */
    {
        trqIncIntv = Tra_trqLeadMin;
    }

    trqLeadIncMax = SrvB_Max_S16(trqLeadDecMin, trqIncIntv);
#if (CMBTYP_SY == CMBTYP_DS)

        trqCurrIncMax = SrvB_Max_S16(trqCurrDecMin, trqIncIntv);

#endif

#if (ENGOPMODE_SY > 0)

        CoPT_trqLeadPOpMax = SrvB_Max_S16(SrvB_Add16(SrvB_MulDiv32(VehMot_trqLeadPOp, NORM_TRQ2TRQPRPHIGH, PT_rTrq),
         PT_trqLos), trqIncIntv);

#endif

    /*----------------------------------------------------------------------------------------------
    End of "TraIncIntv"
    ----------------------------------------------------------------------------------------------*/

    CoPT_trqLeadIncMax_mp = trqLeadIncMax;


    /*----------------------------------------------------------------------------------------------
    Begin of "TraPrtIntv"
    ----------------------------------------------------------------------------------------------*/
    if (DCSOVRDSTRAPRT_SY == DCS_OVRDS_TRAPRT)
    {
        trqPrtIntv = SrvB_Max_S16((sint16)PT_trqTraPrt, trqDCSClth);
    }
    else
    /* MISRA RULE 52 VIOLATION: */
    {
        trqPrtIntv = PT_trqTraPrt;
    }
    CoPT_trqLead = SrvB_Min_S16(trqLeadIncMax, trqPrtIntv);
    /*----------------------------------------------------------------------------------------------
    End of "TraPrtIntv"
    ----------------------------------------------------------------------------------------------*/



#if (CMBTYP_SY == CMBTYP_DS)

        CoPT_trqCurr = SrvB_Min_S16(trqCurrIncMax, trqPrtIntv);

#endif
    /* MISRA RULE 52 VIOLATION: This warning cannot be removed as both are system constants */
#if (ENGOPMODE_SY > 0)

        CoPT_trqLeadPOp = CoPT_trqLeadPOpMax;
#endif

    /*----------------------------------------------------------------------------------------------
    Begin of "Intervention State"
    ----------------------------------------------------------------------------------------------*/
#if(ACTTRQCO_SY > 0)

    if(CoPT_trqLead > trqLeadClth)
    {
        bTraIncIntvActvLead = (uint8)TRUE;
        bTraDecIntvActvLead = (uint8)FALSE;
    }
    else
    {
        bTraIncIntvActvLead = (uint8)FALSE;
        bTraDecIntvActvLead = (uint8)TRUE;
    }

    if(bTraDecIntvActvLead)
    {
        if(trqLeadDecMin < trqLeadClth)
        {
            bTraDecIntvActvLead = (uint8)TRUE;
        }
        else
        {
            bTraDecIntvActvLead = (uint8)FALSE;
        }
    }

    PUT_CoPT_bTraShftActvLead(bTraIncIntvActvLead || bTraDecIntvActvLead);
    /* MISRA RULE 52 VIOLATION: */
    if(CoPT_trqLead < trqLeadIncMax)
    {
        bTraPrtIntvActvLead = (uint8)TRUE;
    }
    else
    {
        bTraPrtIntvActvLead = (uint8)FALSE;
    }

    PUT_CoPT_bTraPrtActvLead(bTraPrtIntvActvLead);

#endif
    /*----------------------------------------------------------------------------------------------
    End of "Intervention State"
    ----------------------------------------------------------------------------------------------*/
    /* Inline function */
    CoPT_TrqLeadCoord_AddLeadPaths_inl ();



/***************************************************************************************************
    End of "Torque Coordination"
***************************************************************************************************/

    /* instrument at the end of process */
}
__PRAGMA_USE__CODE__pt__NormalSpeed__END
