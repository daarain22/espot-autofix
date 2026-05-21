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

#ifndef _CLTH_VD_VAR_PRIV_H
#define _CLTH_VD_VAR_PRIV_H

/**********************************************************************************************/
/*                                                                                            */
/* INTERNAL MACROS:                                                                           */
/*                                                                                            */
/**********************************************************************************************/

    /* Variant Global defines for VD */
    #define Clth_DeclInt_VD_m                                                                      \
    static uint8 Clth_stIntOldDebVal;   /* Old Internal debounced Clutch sensor value */           \
    static bool flgERT15VDOld;     /* old value for T15_st edgerising   */                         \
    static bool flgERTstPrfmVDOld;  /* old value for Clth_stTstPrfm edgerising */                  \
    static bool flgFFClthNplOpn;   /* value of RSFF for DFC_ClthNplOpn  */                         \
    static bool flgFFClthNplClsd;  /* value of RSFF for DFC_ClthNplClsd */                         \
    static bool flgTstPrfmER;       /* TRUE: rising edge of Clth_stTstPrfm found */                \
    static bool flgT15VDER;         /* TRUE: rising edge of T15_st found */                        \
                                                                                                   \
    /* for calculating Clth_stTstPrfm */                                                           \
    static bool flgERT15TstPrfmRstOld;  /* old value for T15_st edgerising */                      \
    static bool flgERTstPrfmRstOld;                                                                \
    static bool flgFFTstPrfmRst;                                                                   \

    /* Variant local defines for VD */
    #define Clth_DeclLocal_VD_m                                                                    \
    static SrvB_SWTmrS16 DebTmrOpn;         /* timer to detect if clutch is always open */         \
    static SrvB_SWTmrS16 DebTmrClsd;        /* timer to detect if clutch is always open */         \
    static sint32 DebTmrEPBNpl;             /* timer to detect EPB error */                        \
    static bool stClthChng ;                /* Flag to indicate first signal change in Clutch */   \
                                                                                                   \
    static bool stSigOK;           /* Flag to indicate a change from error state to signal */      \
                                   /* state to avoid a debounce error */                           \
    static bool stTmrOpnStart;     /* local variable to show the status of the timer */            \
    static bool stTmrClsdStart;    /* local variable to show the status of the timer */            \
                                                                                                   \
    static bool flgRstNplOpnErrAllwd;  /* TRUE: reset of DFC_ClthNplOpn is allowed */              \
    static bool flgRstNplClsdErrAllwd; /* TRUE: reset of DFC_ClthNplClsd is allowed */             \
                                                                                                   \
    bool  stNplErr = FALSE;        /* Status of Npl Error                          */              \
    bool  stNplErrDeb = FALSE;     /* Debounced Npl Error                          */              \
    bool  stLastOpn = FALSE;       /* local state of last cycle: clutch is open    */              \
    bool  stOpn = FALSE;           /* local state: clutch is open                  */              \
    bool  stDIO = FALSE;           /* local state: clutch from DIO is open  */                     \
    bool  bDiaEna;                 /* Status of Clutch diagnosis activation */                     \
    bool  flgNplOpn;               /* TRUE: NPLOpn error is found and debounced */                 \
    bool  flgNplClsd;              /* TRUE: NPLClsd error is found and debounced */                \
                                                                                                   \
    /* Clutch diagnosis is activated only if Battery voltage is above 6V */                        \
    bDiaEna = (bool)(BattU_u > CLTH_UDIAMIN);                                                      \
    Clth_bDiaEna = bDiaEna;                                                                        \

    /* Variant Initialisation for VD */
    #define Clth_VDVarInit                                                                         \
        Clth_stIntOldDebVal = stClth;                                                              \
        stNPLTested = FALSE;                                                                       \
        /* if Live value is selected */                                                            \
        if(Clth_swtLiveValInit_C)                                                                  \
        {                                                                                          \
            stDSQ = DSM_QUAL_MEAS;                                                                 \
            /* Output the actual clutch status */                                                  \
            Clth_st = stClth;                                                                      \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            stDSQ = DSM_QUAL_DEFAULT;                                                              \
            /* if there an Error, Output the Default Value  */                                     \
            Clth_st = Clth_stDflVal_C ;                                                            \
        }                                                                                          \
                                                                                                   \
        /* reset the edgerising for T15_st */                                                      \
        flgERT15VDOld = FALSE;                                                                     \
        /* reset the edgerising for Clth_stTstPrfm */                                              \
        flgERTstPrfmVDOld = FALSE;                                                                 \
        /* set rsflipflop for DFC_ClthNplOpn to last debounced fault status of DFC_ClthNplOpn */   \
        stDFCClthT15 = DSM_GetCheckStatus(DFC_ClthNplOpn);                                         \
        flgFFClthNplOpn = DSM_GetSFCErD(stDFCClthT15);                                             \
        /* set rsflipflop for DFC_ClthNplClsd to last debounced fault status of DFC_ClthNplClsd */ \
        stDFCClthT15 = DSM_GetCheckStatus(DFC_ClthNplClsd);                                        \
        flgFFClthNplClsd = DSM_GetSFCErD(stDFCClthT15);                                            \
                                                                                                   \
        /* for calculating Clth_stTstPrfm */                                                       \
        flgERT15TstPrfmRstOld = FALSE;                                                             \
        flgERTstPrfmRstOld = FALSE;                                                                \
        flgFFTstPrfmRst=FALSE;                                                                     \


    /* Variant macro for Error Monitoring  */
   #define Clth_VDErrMon                                                                           \
        /* read internal clutch state of last cycle: clutch is open */                             \
        stLastOpn = SrvB_GetBit(Clth_stIntOldDebVal, CLTH_ST_OPN_BP);                              \
                                                                                                   \
        /* read internal clutch state of current cycle: clutch is open */                          \
        stOpn = SrvB_GetBit(stClth, CLTH_ST_OPN_BP);                                               \
                                                                                                   \
        /* read Bit from DIO */                                                                    \
        stDIO = SrvB_GetBit(stClth, CLTH_ST_DIO_BP);                                               \
                                                                                                   \
        /* clutch status change is detected                               */                       \
        if( ( (!stClthChng) && (stLastOpn == stOpn) ) == FALSE)                                    \
        {                                                                                          \
            /* to avoid a debounce error when changing from error state to signal state */         \
            if (stSigOK != FALSE)                                                                  \
            {                                                                                      \
                /* set the flag for the first clutch change */                                     \
                stClthChng = TRUE;                                                                 \
            }                                                                                      \
        }                                                                                          \
                                                                                                   \
        switch(Clth_swtSig)                                                                        \
        {                                                                                          \
            /* Signal is read from DIO HWE */                                                      \
            case CONNECT_DIO:                                                                      \
            /* Signal comes over EPB */                                                            \
            case CONNECT_EPB:                                                                      \
            {                                                                                      \
                /* plausibility check between clutch from DIO and EPB is only necessary if */      \
                /* EPB is selected                                                         */      \
                if ((Clth_swtSig == CONNECT_EPB) && (bDiaEna != FALSE))                            \
                {                                                                                  \
                    if (stSigOK != FALSE)                                                          \
                    {                                                                              \
                        if ( SrvB_GetBit(Clth_stDiag, CLTH_STDIAG_EPB_BP) != FALSE )               \
                        {                                                                          \
                            /* Set Npl Error */                                                    \
                            stNplErr = (bool)(( (!stDIO)                                           \
                                       && (Com_rClthPos > Clth_rEPBThresClth_C)                    \
                                       && (Clth_stEPBSigVld != FALSE) )                            \
                                       ||                                                          \
                                       (  (stDIO)                                                  \
                                       && (Com_rClthPos < Clth_rEPBThresNoPrsd_C)                  \
                                       && (Clth_stEPBSigVld != FALSE) ));                          \
                        }                                                                          \
                        else                                                                       \
                        {                                                                          \
                            /* No Npl error is detected */                                         \
                            stNplErr = FALSE;                                                      \
                        }                                                                          \
                                                                                                   \
                        if (SrvX_TrnOnDly(stNplErr, &DebTmrEPBNpl, (SrvB_Mul32(Clth_tiPlausEPB_C,  \
                                                                                    10000)), DT))  \
                        {                                                                          \
                            stNplErrDeb = TRUE;                                                    \
                        }                                                                          \
                                                                                                   \
                        /* Report the NPL Error */                                                 \
                        if(stNplErrDeb != FALSE)                                                   \
                        {                                                                          \
                            (void) DSM_DebRepCheck(DFC_ClthEPBNpl                                  \
                                              ,DSM_CHECK_RESULT_DEF                                \
                                              ,0                                                   \
                                              ,(uint32)DT);                                        \
                                                                                                   \
                                                                                                 \
                        }                                                                          \
                        else                                                                       \
                        {                                                                          \
                            /* Heal NPL Error */                                                   \
                            if((Clth_stTstPrfm != FALSE))                                          \
                            {                                                                      \
                                (void) DSM_DebRepCheck(DFC_ClthEPBNpl                              \
                                                  ,DSM_CHECK_RESULT_OK                             \
                                                  ,0                                               \
                                                  ,(uint32)DT);                                    \
                            }                                                                      \
                        }                                                                          \
                    }                                                                              \
                                                                                                   \
                }                                                                                  \
                                                                                                   \
                /* error monitioring to detect NPL errors */                                       \
                if ((DSM_GetDscPermission(FId_ClthEPBPlaus) != FALSE) && (bDiaEna != FALSE))       \
                {                                                                                  \
                    /* detect rising edge of T15_st */                                             \
                    flgT15VDER = SrvB_EdgeRising((bool)(T15_st != FALSE), &flgERT15VDOld);         \
                    if(flgT15VDER != FALSE)                                                        \
                    {                                                                              \
                        flgRstNplOpnErrAllwd = TRUE;                                               \
                        flgRstNplClsdErrAllwd = TRUE;                                              \
                    }                                                                              \
                    else                                                                           \
                    {   /* do nothing */                                                           \
                    }                                                                              \
                    /* detect rising edge fo Clth_stTstsPrfm */                                    \
                    flgTstPrfmER = SrvB_EdgeRising((bool)(Clth_stTstPrfm != FALSE),                \
                                       &flgERTstPrfmVDOld);                                        \
                                                                                                   \
                    /* if a gear change is detected */                                             \
                    if (Tra_numGear != Clth_stLastGear)                                            \
                    {                                                                              \
                        /* if clutch is open then start the open timer */                          \
                        if (stOpn != FALSE)                                                        \
                        {                                                                          \
                            stTmrOpnStart = TRUE;                                                  \
                        }                                                                          \
                        /* if clutch is closed then start the closed timer*/                       \
                        else                                                                       \
                        {                                                                          \
                            stTmrClsdStart = TRUE;                                                 \
                        }                                                                          \
                    }                                                                              \
                                                                                                   \
                    /* timer can start when velocity and engine speed are in range */              \
                    if (   (stTmrOpnStart != FALSE)                                                \
                        && (VehV_v   < Clth_vPlausOpnMax_C)                                        \
                        && (VehV_v   > Clth_vPlausOpnMin_C)                                        \
                        && (Epm_nEng > Clth_nPlausOpn_C) )                                         \
                    {                                                                              \
                        /* if timer is running - Hint: returns FALSE if it runs */                 \
                        if (SrvB_TestSWTmrS16(&DebTmrOpn) == FALSE)                                \
                        {                                                                          \
                            /* if timer is running for the time Clth_tiGearShftOpn_C */            \
                            if (SrvB_DiffSWTmrS16(&DebTmrOpn) >= Clth_tiGearShftOpn_C)             \
                            {                                                                      \
                                /* stop timer to prevent overflow */                               \
                                SrvB_StopSWTmrS16(&DebTmrOpn);                                     \
                                /* increase counter for debouncing DFC_ClthNplOpn */               \
                                SrvB_Counter8(&Clth_ctNplOpn);                                     \
                                                                                                   \
                                /* reset Marker */                                                 \
                                stTmrOpnStart = FALSE;                                             \
                            }                                                                      \
                        }                                                                          \
                        /* else (timer is not running to detect gear change) */                    \
                        else                                                                       \
                        {                                                                          \
                            /* start timer to detect gear change */                                \
                            SrvB_StartSWTmrS16(&DebTmrOpn);                                        \
                        }                                                                          \
                    }                                                                              \
                    /* else (test is not enabled to detect valid gear change) */                   \
                    else                                                                           \
                    {                                                                              \
                        /* stop timer */                                                           \
                        SrvB_StopSWTmrS16(&DebTmrOpn);                                             \
                                                                                                   \
                        /* reset Marker */                                                         \
                        stTmrOpnStart = FALSE;                                                     \
                    }                                                                              \
                                                                                                   \
                                                                                                   \
                    /* timer can start when velocity and engine speed are in range */              \
                    if (   (stTmrClsdStart != FALSE)                                               \
                        && (VehV_v   > Clth_vPlausClsd_C)                                          \
                        && (Epm_nEng > Clth_nPlausClsd_C) )                                        \
                    {                                                                              \
                        /* if timer is running - Hint: returns FALSE if it runs */                 \
                        if (SrvB_TestSWTmrS16(&DebTmrClsd) == FALSE)                               \
                        {                                                                          \
                            /* if timer is running for the time Clth_tiGearShftClsd_C */           \
                            if (SrvB_DiffSWTmrS16(&DebTmrClsd) >= Clth_tiGearShftClsd_C)           \
                            {                                                                      \
                                /* stop timer to prevent overflow */                               \
                                SrvB_StopSWTmrS16(&DebTmrClsd);                                    \
                                /* increase counter for debouncing DFC_ClthNplClsd */              \
                                SrvB_Counter8(&Clth_ctNplClsd);                                    \
                                                                                                   \
                                /* reset marker for timer */                                       \
                                stTmrClsdStart = FALSE;                                            \
                            }                                                                      \
                        }                                                                          \
                        /* else (timer is not running to detect gear change) */                    \
                        else                                                                       \
                        {                                                                          \
                            /* start timer to detect gear change */                                \
                            SrvB_StartSWTmrS16(&DebTmrClsd);                                       \
                        }                                                                          \
                    }                                                                              \
                    /* else (test is not enabled to detect valid gear change) */                   \
                    else                                                                           \
                    {                                                                              \
                        /* stop timer */                                                           \
                        SrvB_StopSWTmrS16(&DebTmrClsd);                                            \
                                                                                                   \
                        /* reset marker for timer */                                               \
                        stTmrClsdStart = FALSE;                                                    \
                    }                                                                              \
                    /* if a negative signal change is detected the error can heal */               \
                    if ( ((stLastOpn != FALSE) && (stOpn == FALSE)) || (flgT15VDER != FALSE) )     \
                    {                                                                              \
                        /* reset counter for debouncing DFC_ClthNplOpn */                          \
                        Clth_ctNplOpn = 0;                                                         \
                        /* reset Marker */                                                         \
                        stTmrOpnStart = FALSE;                                                     \
                    }                                                                              \
                                                                                                   \
                    /* if a positive signal change is detected the error can heal */               \
                    if ( ((stLastOpn == FALSE) && (stOpn != FALSE)) || (flgT15VDER != FALSE) )     \
                    {                                                                              \
                        /* reset counter for debouncing DFC_ClthNplClsd */                         \
                        Clth_ctNplClsd = 0;                                                        \
                                                                                                   \
                        /* reset marker for timer */                                               \
                        stTmrClsdStart = FALSE;                                                    \
                    }                                                                              \
                                                                                                   \
                    /* evaluate error / healing conditions for NplOpn and NplClsd */               \
                    /* check whether NplOpn error counter > threshold */                           \
                    flgNplOpn = (bool)(Clth_ctNplOpn > Clth_ctNplOpnLim_C);                        \
                    if(flgNplOpn != FALSE)                                                         \
                    {                                                                              \
                        /* healing not allowed till next t15 reset */                              \
                        flgRstNplOpnErrAllwd = FALSE;                                              \
                    }                                                                              \
                                                                                                   \
                    /* edgerising of Clth_stTstPrfm -> heal error if allowed */                    \
                    /* TODO: clt_VDAutostart and Clth_DD: check ' nach Klemme 15 reset!! */        \
                    if((SrvB_RSFF((bool)(flgTstPrfmER && flgRstNplOpnErrAllwd),                    \
                           (bool)(flgNplOpn),                                                      \
                           &flgFFClthNplOpn)) != FALSE)                                            \
                    {                                                                              \
                        /* report NplOpn error */                                                  \
                        (void) DSM_DebRepCheck( DFC_ClthNplOpn                                     \
                                              , DSM_CHECK_RESULT_DEF                               \
                                              , 0                                                  \
                                              , (uint32)DT);                                       \
                    }                                                                              \
                    else                                                                           \
                    {                                                                              \
                        /* report no NplOpn error */                                               \
                        (void) DSM_DebRepCheck( DFC_ClthNplOpn                                     \
                                              , DSM_CHECK_RESULT_OK                                \
                                              , 0                                                  \
                                              , (uint32)DT);                                       \
                    }                                                                              \
                    /* check whether NplClsd error counter > threshold */                          \
                    flgNplClsd = (bool)(Clth_ctNplClsd > Clth_ctNplClsdLim_C);                     \
                    if(flgNplClsd != FALSE)                                                        \
                    {                                                                              \
                        /* healing not allowed till next t15 reset */                              \
                        flgRstNplClsdErrAllwd = FALSE;                                             \
                    }                                                                              \
                    /* edgerising of Clth_stTstPrfm -> heal error if allowed */                    \
                    /* TODO: clt_VDAutostart and Clth_DD: check ' nach Klemme 15 reset!! */        \
                    if((SrvB_RSFF((bool)(flgTstPrfmER && flgRstNplClsdErrAllwd),                   \
                           (bool)(flgNplClsd),                                                     \
                           &flgFFClthNplClsd)) != FALSE)                                           \
                    {                                                                              \
                        /* report NplOpn error */                                                  \
                        (void) DSM_DebRepCheck( DFC_ClthNplClsd                                    \
                                              , DSM_CHECK_RESULT_DEF                               \
                                              , 0                                                  \
                                              , (uint32)DT);                                       \
                    }                                                                              \
                    else                                                                           \
                    {                                                                              \
                        /* report no NplOpn error */                                               \
                        (void) DSM_DebRepCheck( DFC_ClthNplClsd                                    \
                                              , DSM_CHECK_RESULT_OK                                \
                                              , 0                                                  \
                                              , (uint32)DT);                                       \
                    }                                                                              \
                }																				   \
				else																			   \												
				{																				   \
					/*stop timers  */															   \
					SrvB_StopSWTmrS16(&DebTmrOpn);												   \
					SrvB_StopSWTmrS16(&DebTmrClsd);										           \
				}                                                                                  \
                /* update the last gear value */                                                   \
                Clth_stLastGear = Tra_numGear;                                                     \
                break;                                                                             \
            }         /* Signal comes over CAN */                                                  \
            case CONNECT_CAN:                                                                      \
            /* Signal comes over Park / Neutral position from Gearbox */                           \
            case CONNECT_PN:                                                                       \
            /* default path, if none of the other position matches */                              \
            default:                                                                               \
            {                                                                                      \
                /* No errors are checked */                                                        \
                break;                                                                             \
            }                                                                                      \
        }                                                                                          \


    /* Variant macro for updating message clutch status */
    #define Clth_VDVar                                                                             \
                                                                                                   \
        /* depending on the switch Clth_swtSig the corresponding FId has to be enabled */          \
        if (   ( (Clth_swtSig == CONNECT_DIO) && (DSM_GetDscPermission(FId_Clth)    != FALSE) )    \
            || ( (Clth_swtSig == CONNECT_PN ) && (DSM_GetDscPermission(FId_ClthCAN) != FALSE)      \
                                           && (DSM_GetDscPermission(FId_ClthSigErr) != FALSE) )    \                                                 
            || ( (Clth_swtSig == CONNECT_CAN) && (DSM_GetDscPermission(FId_ClthCAN) != FALSE)      \
                                           && (DSM_GetDscPermission(FId_ClthSigErr) != FALSE) )    \                                                                                                  
            || ( (Clth_swtSig == CONNECT_EPB) && (DSM_GetDscPermission(FId_Clth)    != FALSE) )    \
           )                                                                                       \
        {                                                                                          \
            /* there is no error in the clutch signal */                                           \
            stSigOK = TRUE;                                                                        \
                                                                                                   \
            /* if there is a change in clutch status */                                            \
            if(stClthChng != FALSE)                                                                \
            {                                                                                      \
                /* Output the actual clutch status */                                              \
                Clth_st = stClth;                                                                  \
                stDSQ = DSM_QUAL_ALL_OK;                                                           \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                /* if no clutch status change is detected and default value is selected */         \
                if (Clth_swtLiveValInit_C == FALSE)                                                \
                {                                                                                  \
                    Clth_st = Clth_stDflVal_C;                                                     \
                    stDSQ   = DSM_QUAL_DEFAULT;                                                    \
                }                                                                                  \
                /* if no clutch status change is detected and live value is selected */            \
                else                                                                               \
                {                                                                                  \
                    Clth_st = stClth;                                                              \
                    stDSQ   = DSM_QUAL_MEAS;                                                       \
                }                                                                                  \
                                                                                                   \
            }                                                                                      \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            /* if there is an Error the Default Value is sent to the output */                     \
            Clth_st = Clth_stDflVal_C ;                                                            \
            stDSQ = DSM_QUAL_DEFAULT;                                                              \
            /* indicates that there was an error during the last period (for debouncing) */        \
            stSigOK = FALSE;                                                                       \
        }                                                                                          \
                                                                                                   \
        /* store internal clutch state of last cycle: clutch is open */                            \
        Clth_stIntOldDebVal = stClth;                                                              \


#endif                                                  /* _CLTH_VD_VAR_PRIV_H                    */
