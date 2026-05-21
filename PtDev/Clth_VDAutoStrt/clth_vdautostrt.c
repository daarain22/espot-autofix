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

#define _CLTH_VDAUTOSTRT_C      /*Used by own header to determine that it is included by its owner*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
*/

#include "common.h"

#include "clth_vdautostrt_priv.h"
#include "clth_vdautostrt_inf.h"          /* Interface header for the Device */

#define TIME_SEC_USEC 10000

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#if (GBXPTPS_SY > 0)
static sint32 tiNPosActvPsDebOff;  /* */
static sint32 tiDlyNPosTstOn;  /* Delay timer used for validity check */
static sint32 tiDlyNPosTstOff; /* Delay timer used for validity check */
static sint32 tiDlyOpnPT;      /* Delay timer used for test impulse */
static sint32 tiDlyNPosErr;    /* Delay timer used for error detection */
static bool   bNPosTstRlsOld;
static bool   bRSFFOn;
static bool   bRSFFOff;
static bool   bOpnPTDiaEnd;
#endif

/**************************************************************************************************/
/* Function Name        : Clth_VDAutoStrt_Proc_IniEnd()                                           */
/* Function description : This process performs the following actions                             */
/*                          -- Initialises the values to the messages in AutoStrt Functionality   */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                                                                                                */
/* Return value         : Name                 Description                                        */
/*                        Clth_st.4              Clth Autostrt value                              */
/**************************************************************************************************/
void Clth_VDAutostrt_Proc_IniEnd(void)
{
    /* Declaration of local variable */
    bool temp_masterECU;     /* variable for deactivation of SW for Master/Slave ECU */

#if (TRA_INTERLOCK_SY == 1)
    uint16 tmpMisra;
    tmpMisra = FALSE;

#endif

    /* Initialisation of local variable */
    temp_masterECU = FALSE;


#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#if (STRTSWTECU_SY == 1)

    if (MSSTRT_SY == HESrv_stMSid)
    {
        #if (TRA_INTERLOCK_SY == 1)
        /*set all the DFC's to tested state */
        tmpMisra = (uint16) DSM_DebRepCheck(DFC_ClthPNSigNpl
                                            ,DSM_FAULT_PERCENT_00
                                            ,(DSM_ATTR_NON_AUTO | DSM_ATTR_TESTED)
                                            ,(uint32)DT
                                            );
        tmpMisra = (uint16) DSM_DebRepCheck(DFC_ClthPNSigLoc
                                            ,DSM_FAULT_PERCENT_00
                                            ,(DSM_ATTR_NON_AUTO | DSM_ATTR_TESTED)
                                            ,(uint32)DT
                                            );
        tmpMisra = (uint16) DSM_DebRepCheck(DFC_ClthMax
                                            ,DSM_FAULT_PERCENT_00
                                            ,(DSM_ATTR_NON_AUTO | DSM_ATTR_TESTED)
                                            ,(uint32)DT
                                            );
        tmpMisra = (uint16) DSM_DebRepCheck(DFC_ClthMin
                                            ,DSM_FAULT_PERCENT_00
                                            ,(DSM_ATTR_NON_AUTO | DSM_ATTR_TESTED)
                                            ,(uint32)DT
                                            );

        #if (GBXPTPS_SY > 0)

        tmpMisra = (uint16) DSM_DebRepCheck(DFC_ClthNPosErr
                                            ,DSM_FAULT_PERCENT_00
                                            ,(DSM_ATTR_NON_AUTO | DSM_ATTR_TESTED)
                                            ,(uint32)DT
                                            );
        #endif
        #endif
    }
    else
    {
        temp_masterECU = (uint8)TRUE;
    } /* end if */
#else
     temp_masterECU = (uint8)TRUE;
#endif
#else
     temp_masterECU = (uint8)TRUE;
#endif
if(temp_masterECU)
{
#if (TRA_INTERLOCK_SY == 1)


    /*Reading the value of the error counter from the EEPROM*/
    tmpMisra = Eep_ReadRam(EEP_CLTHAUTOSTRT_CTSTRT_U8, &Clth_ctStrt);

    PARAM_UNUSED(tmpMisra);

    Clth_VDAutoStrt_Ini();

    /* Initialise the Auto start enable condition status */
	PUT_Clth_bStmLck(Clth_VDAutoStrtErrMon_Ini());
    Clth_bAutoStrtEnaCond = Clth_bStmLck;

    /* If Manual Transmission is selected - then tested flags of AT related DFCs are to be set*/
    if ( PT_stTraType == GEARBX_TYPE_MT)
    {
        tmpMisra =(uint16) DSM_DebRepCheck( DFC_ClthPNSigNpl
                                          ,DSM_FAULT_PERCENT_00
                                          ,(DSM_ATTR_NON_AUTO | DSM_ATTR_TESTED)
                                          ,(uint32)DT
                                          );

        tmpMisra = (uint16) DSM_DebRepCheck( DFC_ClthPNSigLoc
                                           ,DSM_FAULT_PERCENT_00
                                           ,(DSM_ATTR_NON_AUTO | DSM_ATTR_TESTED)
                                           ,(uint32)DT
                                           );
    }

    /*If AT is selected then tested flags of MT related DFCs are to be set*/
    else
    {
        tmpMisra = (uint16) DSM_DebRepCheck( DFC_ClthMax
                                            ,DSM_FAULT_PERCENT_00
                                            ,(DSM_ATTR_NON_AUTO | DSM_ATTR_TESTED)
                                            ,(uint32)DT
                                           );
        tmpMisra = (uint16) DSM_DebRepCheck( DFC_ClthMin
                                            ,DSM_FAULT_PERCENT_00
                                            ,(DSM_ATTR_NON_AUTO | DSM_ATTR_TESTED)
                                            ,(uint32)DT
                                           );
    }

#endif

#if (GBXPTPS_SY > 0)
    tiNPosActvPsDebOff = MAXSINT32;
#endif
}
else
{
    ;/* do nothing */
}
}


/**************************************************************************************************/
/* Function Name        : ClthAutoStrt_VD_Proc()                                                  */
/* Function description : This process performs the following actions                             */
/*                          -- Outputs the Clth Autostrt Release signal                           */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                                                                                                */
/* Return value         : Name                 Description                                        */
/*                       Clth_st.4              Clth Autostrt value                               */
/**************************************************************************************************/

void Clth_VDAutostrt_Proc(void)
{
    /* Declaration of local variable */
    uint8 temp_masterECU;     /* variable for deactivation of SW for Master/Slave ECU */
    /* Initialisation of local variable */
    temp_masterECU = FALSE;


#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#if (STRTSWTECU_SY == 1)

    uint16 tmpMisra;
    tmpMisra = FALSE;

    if (MSSTRT_SY == HESrv_stMSid)
    {
        #if (TRA_INTERLOCK_SY == 1)
        /*set all the DFC's to tested state */
        tmpMisra = (uint16) DSM_DebRepCheck(DFC_ClthPNSigNpl
                                            ,DSM_FAULT_PERCENT_00
                                            ,DSM_ATTR_TESTED
                                            ,(uint32)DT
                                            );
        tmpMisra = (uint16) DSM_DebRepCheck(DFC_ClthPNSigLoc
                                            ,DSM_FAULT_PERCENT_00
                                            ,DSM_ATTR_TESTED
                                            ,(uint32)DT
                                            );
        tmpMisra = (uint16) DSM_DebRepCheck(DFC_ClthMax
                                            ,DSM_FAULT_PERCENT_00
                                            ,DSM_ATTR_TESTED
                                            ,(uint32)DT
                                            );
        tmpMisra = (uint16) DSM_DebRepCheck(DFC_ClthMin
                                            ,DSM_FAULT_PERCENT_00
                                            ,DSM_ATTR_TESTED
                                            ,(uint32)DT
                                            );
        #if (GBXPTPS_SY > 0)
        tmpMisra = (uint16) DSM_DebRepCheck(DFC_ClthNPosErr
                                            ,DSM_FAULT_PERCENT_00
                                            ,DSM_ATTR_TESTED
                                            ,(uint32)DT
                                            );
        #endif
        #endif
    }
    else
    {
        temp_masterECU = (uint8)TRUE;
    } /* end if */
#else
     temp_masterECU = (uint8)TRUE;
#endif
#else
     temp_masterECU = (uint8)TRUE;
#endif
if(temp_masterECU)
{
#if (TRA_INTERLOCK_SY == 1)
    uint8 stVal;
    bool  bStmLck;

#if (GBXPTPS_SY > 0)

    bool  tmp_b1;
    bool  tmp_b2;
    bool  tmp_b3;
    bool  tmp_b4;
    bool  tmp_b5;
    bool  tmp_b6;

#endif
    bool  bNPosActvPs = FALSE;

    /*Obtain the enable condition from the Stm functionality*/
    bStmLck = Clth_VDGetAutoStrtEnaCond();

    PUT_Clth_bStmLck(bStmLck);

    #if (GBXPTPS_SY > 0)


        bNPosActvPs = (bool)SrvX_TrnOffDly(Gbx_stNPosActvPs, &tiNPosActvPsDebOff,
                                    (SrvB_Mul32(Clth_tiNPosActvPsDeb_C,NORM_TIME_MS_US)), DT);

    #endif

    PUT_Clth_bNPosEnaCond(GET_Clth_bStmLck && bNPosActvPs);

    PUT_Clth_bAutoStrtEnaCond(GET_Clth_bStmLck && (!bNPosActvPs));

    /* Obtain the value of clutch pedal signal if MT is selected */
    /* or the  P/N status if AT is selected                      */
    stVal = Clth_VDAutoStrtGet_st();

    /* Diagnosis Function */
    Clth_VDAutoStrt_st(stVal, (uint8)Clth_bAutoStrtEnaCond);

    /* Interface for StrtCtl_StA */
    PUT_Clth_bAutoStrtRls(SrvB_GetBit(Clth_st,CLTH_ST_AUTOSTRT_BP) || GET_Clth_bNPosEnaCond);

    /*PT ACTVN*/
	 Clth_flgAutStrtPhd=(!Clth_bAutoStrtRls) && (Clth_bMnlStrtRls);
	 Clth_flgPtOpen=(Clth_bAutoStrtRls) || (Clth_bMnlStrtRls);
	 
    /* Diagnosis for Neutral Gear Sensor Signal */

#if (GBXPTPS_SY > 0)

    tmp_b1 = SrvB_EdgeRising((bool)(DSM_GetDscPermission(FId_ClthNPosTst) == FALSE), &bNPosTstRlsOld);

    tmp_b2 = (bool)SrvX_TrnOnDly(Clth_bNPosEnaCond, &tiDlyNPosTstOn, (SrvB_Mul32(Clth_tiNPosTst_C,TIME_SEC_USEC)), DT);

    tmp_b3 = (bool)SrvX_TrnOnDly(((!Clth_bStmLck) && (!Gbx_stNPosActvPs)), &tiDlyNPosTstOff, (SrvB_Mul32(Clth_tiNPosTst_C,TIME_SEC_USEC)), DT);
    /* MISRA RULE 12.4, 13.1 VIOLATION: */
    Clth_bNPosTst = SrvB_RSFF(tmp_b1, tmp_b2, &bRSFFOn) && SrvB_RSFF(tmp_b1, tmp_b3, &bRSFFOff);

    /* the test was done successful */
    if (Clth_bNPosTst != FALSE)
    {
        (void)DSM_DebRepCheck( DFC_ClthNPosErr
                              ,DSM_FAULT_PERCENT_00
                              ,0
                              ,(uint32)DT
                             );
    }

    /* Error Detection */
    tmp_b6 = (!Clth_bStmLck) && Gbx_stNPosActvPs && (DSM_GetDscPermission(FId_ClthOpnPT) != FALSE);
    /* MISRA RULE 13.1 VIOLATION: */
    if (SrvX_TrnOnDly(tmp_b6, &tiDlyNPosErr, (SrvB_Mul32(Clth_tiNPosErr_C,TIME_SEC_USEC)), DT) != FALSE)
    {
        (void)DSM_DebRepCheck( DFC_ClthNPosErr
                              ,DSM_FAULT_PERCENT_100
                              ,0
                              ,(uint32)DT
                             );
    }

    /* Test Impulse */
    tmp_b4 = (bool)( (DSM_GetDscPermission(FId_ClthOpnPT) != FALSE) &&
               (Epm_nEng > Clth_nEngNPos_C) &&
               (VehV_v > Clth_vVehNPos_C) &&
               (!SrvB_GetBit(Clth_st,CLTH_ST_OPN_BP)) &&
               (!bOpnPTDiaEnd));

    tmp_b5 = (bool)SrvX_TrnOnDly(tmp_b4, &tiDlyOpnPT, (SrvB_Mul32(Clth_tiNPosDia_C,TIME_SEC_USEC)), DT);

    if (tmp_b5)
    {
        bOpnPTDiaEnd = TRUE;
    }
    Clth_bOpnPTDiaEnd_mp = bOpnPTDiaEnd;

    Clth_bRlsOpnPTDia = tmp_b4 && (!tmp_b5);
    /* End of Test Impulse */

    #endif

#endif
}
else
{
  ;  /*do nothing */
}
}
