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
 
 
 
#ifndef _APP_SELSIG_INL_H
#define _APP_SELSIG_INL_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__vehdev__10ms__RAM__x32__START    /* Start Macro for resource optimisation          */

 /* Static state for healing Ramp */
 static sint32 stRmpAPP;

__PRAGMA_USE__vehdev__10ms__RAM__x32__END      /* End  Macro for resource optimisation           */

__PRAGMA_USE__vehdev__10ms__RAM__x16__START     /* Start Macro for resource optimisation         */

 /* Static raw voltage to calculate gradient */
 static sint16 uRawOld;
 /* Static state for healing Ramp direction */
 static sint16 stRmpAPPDir;

__PRAGMA_USE__vehdev__10ms__RAM__x16__END       /* End  Macro for resource optimisation          */

__PRAGMA_USE__vehdev__10ms__RAM__x8__START     /* Start Macro for resource optimisation          */

 /* Static state for irreversible defect in APP */
 static bool   stAPPDefIrev;
 /* Static state for temporary error to detect edge */
 static bool   stTempErrOld;
 /* Static state for healing Ramp active */
 static bool   stRmpActv;

__PRAGMA_USE__vehdev__10ms__RAM__x8__END       /* End  Macro for resource optimisation           */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */


 LOCAL_INLINE sint16 APP_SelectSig(sint16 uRaw1, sint16 uRaw2, uint8* stSigSrc)
    {
    /* Local signal value APP2 in range of APP1 */
    sint16 uRaw2dbl;
    /* Local value for raw voltage APP-signal */
    sint16 uRaw;
    /* Local state limphome mode */
    bool stLimp;
    /* Local state APP1 not final defect */
    bool stAPP1Ok;
    /* Local state APP2 not final defect */
    bool stAPP2Ok;
    /* Local state plausibility APP1/APP2 not final defect */
    bool stAPPSyncOk;
    /* Local state temporary defect of APP */
    bool stTempErr;
    /* Local state informing the Use of APP1 */
    bool stUseAPP1;
    /* Local state informing the Use of Master Signal */
    bool stMstAPP1;

    /* Calculating Sensor 2 Signal in Resolution of Signal 1*/
    uRaw2dbl  = SrvB_MulDiv16( uRaw2,  (sint32) APP_dRawSigFac_C, FACT_RES_REV);

    /* ---------- Calculation of signal source ---------- */

    /* initialize local state of signal source */
    *stSigSrc = 0;

    /* Collecting errorinformation from DSM */

    stAPP1Ok    = (DSM_GetDscPermission(FId_APP1FinalDef) != FALSE);
    stAPP2Ok    = (DSM_GetDscPermission(FId_APP2FinalDef) != FALSE);
    stAPPSyncOk = (DSM_GetDscPermission(FId_APPSyncDef) != FALSE);

    /* Check for irreversible error */
    if (stAPPDefIrev == FALSE)
        {
        /* Check for Sync and SRC High in both signals */
        /* MISRA RULE 33 VIOLATION: Function calls around operator doesnt affect functionality */
        stAPPDefIrev =( (stAPPSyncOk == FALSE) &&
                        (DSM_GetDscPermission(FId_APP1SRCHigh) == FALSE) &&
                        (DSM_GetDscPermission(FId_APP2SRCHigh) == FALSE) );
        }
    else
        {
        /* else stAPPDefIrev already set */
        }

    /* Use substitute value if both APPs are defect
       or irreversible error is active
       or monitoring has detected limpmode */
    if ( ((stAPP1Ok == FALSE) && (stAPP2Ok == FALSE)) ||
         (stAPPDefIrev != FALSE) ||
         (MoFAPP_stLimpMsg != FALSE) )
        {
        SrvB_SetBit(*stSigSrc, APPDEF_BP);
        }

    /* Use APP1 if APP2 is defect */
    if ( (stAPP1Ok != FALSE) && (stAPP2Ok == FALSE))
        {
        SrvB_SetBit(*stSigSrc, APP1_BP);
        }
    /* Use APP2 if APP1 is defect */
    if ( (stAPP1Ok == FALSE) && (stAPP2Ok != FALSE))
        {
        SrvB_SetBit(*stSigSrc, APP2_BP);
        }

    /* Limphomemode if something is not ok */
    /* !(A && B && C) is equal to (!A || !B || !C) like description in docu */
    stLimp = ((stAPP1Ok && stAPP2Ok && stAPPSyncOk) == FALSE);

    if (stLimp != FALSE) /* There is an error in APP */
        {
        /* Set limphome bit */
        SrvB_SetBit(*stSigSrc, APPLIMP_BP);
        }

    /* ---------- Selecting Signal ---------- */

    /* Getting state of temporary errors */
    /* MISRA RULE 33 VIOLATION: Function calls around operator doesnt affect functionality */   
    stTempErr = ( ((DSM_GetDscPermission(FId_APP1ProvDef) == FALSE)    && (stAPP1Ok != FALSE)) ||
                  ((DSM_GetDscPermission(FId_APP2ProvDef) == FALSE)    && (stAPP2Ok != FALSE)) ||
                  ((DSM_GetDscPermission(FId_APPSyncProvDef) == FALSE) && (stAPPSyncOk != FALSE)) );

    APP_stTempErr_mp = stTempErr;
 
    /*Master APP1 Selection */

    if(((SrvB_GetBit(*stSigSrc, APPLIMP_BP) == FALSE) || 
        (SrvB_GetBit(*stSigSrc, APP1_BP) != FALSE))   &&
        (APP_stMstMinSel != FALSE))
    {
        stMstAPP1 = TRUE;
    }
    else
    {
        stMstAPP1 = FALSE;
    }

    APP_stMstAPP1 = stMstAPP1;

    stUseAPP1 = ((SrvB_GetBit(*stSigSrc,APP1_BP) != FALSE) || stMstAPP1);
    APP_stUseAPP1_mp = stUseAPP1;

    /* Check for different signal source */
    if (SrvB_GetBit(*stSigSrc,APPDEF_BP) != FALSE)
        {
        uRaw = APP_uAPPDef_C;
        }
    else if (stUseAPP1 != FALSE)
        {
        uRaw = uRaw1;
        }
    else if (SrvB_GetBit(*stSigSrc,APP2_BP) != FALSE)
        {
        uRaw = uRaw2dbl;
        }
    else
        {
        /* uRaw is Min of both signals */
        uRaw = SrvB_Min_S16( uRaw1, SrvB_Add16(uRaw2dbl, APP_uRaw2Offset_C));
        }


    /* Detecting falling edge of temporary error state to activate healingramp*/
    if ( (stTempErrOld != FALSE) && (stTempErr == FALSE) )
        {
        stRmpActv = TRUE;
        }
    /* Stop Ramp if endvalue is reached */
    if (uRaw <= uRawOld)
        {
        stRmpActv = FALSE;
        }

    /* if APP is temporary defect */
    if(stTempErr != FALSE)
        {
        /* Freeze APP voltage output */
        uRaw = uRawOld;
        }

    /* Use Ramp output while ramp is active */
    if (stRmpActv != FALSE)
        {
        uRaw =  (sint16) SrvX_Ramp( uRaw, &stRmpAPP, &stRmpAPPDir, &APP_duLimErr, DT);
        }
    else
        {
        /* Reset rampstate to actual value */
        SrvX_RampSetState(&stRmpAPP, uRaw);
        }

    /* Keep state of temporary errors for detection of falling edge */
    stTempErrOld = stTempErr;
    /* Keep voltage output for deactivating ramp */
    uRawOld = uRaw;

    return uRaw;
    }

#endif
