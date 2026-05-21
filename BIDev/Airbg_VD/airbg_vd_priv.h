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

#ifndef _AIRBG_VD_PRIV_H                                /* protect multiple includes              */
#define _AIRBG_VD_PRIV_H                                /* obsolete when consolidation is ready   */

/**
 ***************************************************************************************************
 * \compdesc
 *                      Inline header file for atomic component Airbg_VD
 *
 * \scope
 ***************************************************************************************************
 */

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
#define PLACE_EEP_ORDER 0x00
#define WAIT_EEP_ORDER  0x01
#define NORMAL_DRIVE    0x02
/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Internal Macros
 ***************************************************************************************************
 */
/* Variant Global defines for VD */
#define Airbg_DeclInt_VDVar_m                                                                    \
__PRAGMA_USE__vehdev__20ms__RAM__s32__START                                                      \
static SrvX_DebounceState_t stEngStopRecg;     /* Debounce struct for Airbag crash status     */ \
static SrvX_DebounceParam_t tiDebEngStopRecg;  /* Debounce time parameter                     */ \
static sint32 tiCrCtlDisblDebOk;               /* Value for SrvX_TrnOffDly                    */ \
__PRAGMA_USE__vehdev__20ms__RAM__s32__END                                                        \
__PRAGMA_USE__vehdev__20ms__RAM__x16__START                                                      \
static uint16 s_stAirbEepOrdAbortCnt_u16;           /* EEP status-aborted order counter       */ \
static uint16 s_stEepOrdAbortCntFCM_u16;          	/* EEP status-aborted order counter       */ \
__PRAGMA_USE__vehdev__20ms__RAM__x16__END                                                        \
__PRAGMA_USE__vehdev__20ms__RAM__x8__START                                                       \
static uint8 s_stAirbEepSt_u8;                    	/* EEP status-write state machine         */ \
static uint8 s_stAirbEepStFcm_u8;                   /* EEP status-write state machine         */ \
static uint8 s_stAirbEepOrd_u8;                    	/* EEP status-write order machine         */ \
static uint8 s_stAirbEepOrdFcm_u8;                 	/* EEP status-write order machine         */ \
static uint8 s_stAirbCrashInfoEep;           /* Sure-crash detected status read-from/written-to EEPROM*/ \
static uint8 s_stAirbFcmRprtEep;             /* FCM reporting status read-from/written-to EEPROM      */ \
static bool  s_stAirbEngZrDetn;                        /* Standing engine status                      */ \
static bool  s_stAirbEngZrDetnOld;                     /* Standing engine status in the previous call */ \
static bool  s_stAirbCrashInfo;                        /* Sure-crash detected status                  */ \
static bool  s_stAirbEngStrtDet;	/*Status of engine start detected atleast once in current driving cycle  */\
static bool  s_stAirbFcmRprt;                       /* Status to report FCM                    */ \
__PRAGMA_USE__vehdev__20ms__RAM__x8__END

#if(HEVTYP_SY > 0 )
/* Variant local defines for VD */
#define Airbg_DeclLoc_VDVar_m                                                                      \
uint8 stAirbgCom;            /* Local Variable to store the COM message read through DD         */ \
bool  stFCO;                 /* Local Variable to store the Fuel Cut Off Status                 */ \
bool  stEngStop;             /* Engine stop status detection                                    */ \
bool  stEngStrtMin;          /* status of engine speed falling below the minimum threshold      */ \
bool  stEngStrtMax;          /* status of engine speed exceeding the maximum start threshold    */ \
bool  stCrshRst;             /* status to reset the crash                                       */ \
bool  stCrCtl;               /* status used for DFC_AIrbgCrCtlDisbl                             */ \
bool  stHybridCanAllowed;    /* status used for DFC_AirbgCrshHybrid                             */ 

#else

/* Variant local defines for VD */
#define Airbg_DeclLoc_VDVar_m                                                                      \
uint8 stAirbgCom;            /* Local Variable to store the COM message read through DD         */ \
bool  stFCO;                 /* Local Variable to store the Fuel Cut Off Status                 */ \
bool  stEngStop;             /* Engine stop status detection                                    */ \
bool  stEngStrtMin;          /* status of engine speed falling below the minimum threshold      */ \
bool  stEngStrtMax;          /* status of engine speed exceeding the maximum start threshold    */ \
bool  stCrshRst;             /* status to reset the crash                                       */ \
bool  stCrCtl;               /* status used for DFC_AIrbgCrCtlDisbl                             */

#endif


/* Variant macro for Error Monitoring  */
#define Airbg_VDErrMon                                                                             \
                                                                                                   \
/* Engine speed below minimum threshold */                                                         \
stEngStrtMin = (bool)(Epm_nEng <= Airbg_nEngThresStrtMin_C);                                       \
/* Engine speed above maximum starting threshold */                                                \
stEngStrtMax = (bool)(Epm_nEng >  Airbg_nEngThresStrtMax_C);                                       \
                                                                                                   \
/* assign the debounce parameters */                                                               \
SrvX_DebounceSetparam(&tiDebEngStopRecg, 0x00, Airbg_tiEngStopRecg_C);                             \
/* Engine speed should continously stay below a minimum threshold for standing engine detection */ \
stEngStop = SrvX_Debounce( stEngStrtMin, &stEngStopRecg, &tiDebEngStopRecg, DT);                   \
/* Update the standing engine status into a measurement point */                                   \
Airbg_stEngStopRecg_mp = stEngStop;                                                                \
                                                                                                   \
/* Check if engine had started atleast once in the driving cycle */                                \
if ((stEngStrtMax != FALSE) && (s_stAirbEngStrtDet == FALSE))                                            \
{                                                                                                  \
    /* The status is never reset in the current driving cycle */                                   \
    s_stAirbEngStrtDet = TRUE;                                                                           \
    /* Update the engine start detected status in to a measuring point */                          \
    Airbg_stEngStrtDet_mp = s_stAirbEngStrtDet;                                                          \
}                                                                                                  \
/* Detection of standing engine condition */                                                       \
if ((stEngStop != FALSE) ||                                                                        \
    ((stEngStrtMin != FALSE) && (s_stAirbEngStrtDet != FALSE))                                           \
   )                                                                                               \
{                                                                                                  \
    /* Standing engine is now detected */                                                          \
    s_stAirbEngZrDetn = TRUE;                                                                             \
}                                                                                                  \
/* If engine speed is more than the starting threshold, reset the standing engine status */        \
if (stEngStrtMax != FALSE)                                                                         \
{                                                                                                  \
    /* Engine is no more standing */                                                               \
    s_stAirbEngZrDetn = FALSE;                                                                            \
}                                                                                                  \
/* Update the measurement point */                                                                 \
Airbg_stEngZrDet_mp = s_stAirbEngZrDetn;                                                                  \
                                                                                                   \
/* Write the standing engine status into the EEPROM- mirror */                                     \
(void)Eep_WriteRam(EEP_AIRBG_STENGZRDET_U8, &s_stAirbEngZrDetn);                                          \
                                                                                                   \
/* debounce falling edge */                                                                        \
stCrCtl = (bool)SrvX_TrnOffDly(SrvB_GetBit( stAirbg, AIRBG_CRCTL_DISBL ),                          \
                         &tiCrCtlDisblDebOk,                                                       \
                         SrvB_Mul32(Airbg_tiCrCtlDisblDebOk_C,TIME_DT_10MS),                       \
                         DT);                                                                      \
stCrCtl = stCrCtl || SrvB_GetBit( stAirbg, AIRBG_CRCTL_DISBL );                                    \
                                                                                                   \
/* Check if no frame errors are present */                                                         \
if(DSM_GetDscPermission(FId_AirbgFrmErr))                                                          \
{                                                                                                  \
/*************************************************************************************************/\
/*             Fuel Cut off logic is active if actuator test is Active/Inactive                  */\
/*************************************************************************************************/\
    /* set the reset condition evaluation for Fuel cutoff */                                       \
    stCrshRst = ( ((s_stAirbEngZrDetnOld != FALSE) && (s_stAirbEngZrDetn == FALSE))                              \
                  && (Com_stCrshIntsty < Airbg_stCrshIntstyFCO_C)                                  \
                );                                                                                 \
    /* Update the measurement point */                                                             \
    Airbg_stCrshRst_mp = stCrshRst;                                                                \
                                                                                                   \
    /* If sure-crash detected in the present driving cycle or in the previous driving cycle */     \
    if(stCrshDet != FALSE)                                                                         \
    {                                                                                              \
        /* set a fuel cutoff request bit */                                                        \
        s_stAirbCrashInfo = TRUE;                                                                         \
    }                                                                                              \
    if(stCrshRst != FALSE)                                                                         \
    {                                                                                              \
        /* reset a fuel cutoff request bit */                                                      \
        s_stAirbCrashInfo = FALSE;                                                                        \
    }                                                                                              \
                                                                                                   \
    /* Update the EEP only if there is a change */                                                 \
    if (s_stAirbCrashInfoEep != s_stAirbCrashInfo)                                                               \
    {                                                                                              \
        s_stAirbCrashInfoEep = s_stAirbCrashInfo;                                                                \
        s_stAirbEepSt_u8 = PLACE_EEP_ORDER;                                                           \
    }                                                                                              \
                                                                                                   \
    /**************************************************************************************/       \
    /* State machine to write a block to EEP                                               */      \
    /************************************************************************************* */      \
                                                                                                   \
        switch (s_stAirbEepSt_u8)                                                                     \
        {                                                                                          \
                                                                                                   \
            case PLACE_EEP_ORDER: /* Place a write order by calling Eep_write one time      */     \
            {                                                                                      \
                if(s_stAirbEepOrdAbortCnt_u16 <= Airbg_dEEPOrdAbrtCntMax_C)                               \
                {                                                                                  \
                    stRetEep_u8 = Eep_Write(EEP_AIRBG_STCRSHINFO_U8,                               \
                                            &s_stAirbCrashInfoEep,                                        \
                                            &s_stAirbEepOrd_u8);                                       \
                                                                                                   \
                    /* Check if this order is accepted by interpreting        */                   \
                    /* return value of Eep_Write                              */                   \
                                                                                                   \
                    if (stRetEep_u8 == EEP_WRITE_I_ACCEPTED)                                       \
                    {                                                                              \
                        s_stAirbEepSt_u8 = WAIT_EEP_ORDER;                                            \
                    }                                                                              \
                }                                                                                  \
                else                                                                               \
                {                                                                                  \
                    /* If A internal error occurs, and the order is aborted for more than */       \
                    /* calibratable attempt stop placing the order */                              \
                    s_stAirbEepSt_u8 = NORMAL_DRIVE;                                                  \
                }                                                                                  \
            }                                                                                      \
            break;                                                                                 \
                                                                                                   \
                                                                                                   \
            case WAIT_EEP_ORDER:  /* Wait until order was proceeded successfully by         */     \
            {                     /* checking order status information                      */     \
                                                                                                   \
                if (s_stAirbEepOrd_u8 != EEP_ORDSTAT_I_PENDING)                                        \
                {                                                                                  \
                     if((s_stAirbEepOrd_u8 == EEP_ORDSTAT_I_SUCCEEDED))                                \
                     {                                                                             \
                         s_stAirbEepSt_u8 = NORMAL_DRIVE;                                             \
                         s_stAirbEepOrdAbortCnt_u16 = 0;                                                  \
                     }                                                                             \
                     else                                                                          \
                     {                                                                             \
                         /* If A internal error occurs, the order is aborted */                    \
                         /* So increment the aborted attempts counter */                           \
                         if((s_stAirbEepOrd_u8 == EEP_ORDSTAT_E_ABORTED))                              \
                         {                                                                         \
                             s_stAirbEepOrdAbortCnt_u16++;                                                \
                         }                                                                         \
                         /* Error handling ***                             */                      \
                         /* Try again until it works */                                            \
                         s_stAirbEepSt_u8 = PLACE_EEP_ORDER;                                          \
                     }                                                                             \
                }                                                                                  \
            }                                                                                      \
            break;                                                                                 \
                                                                                                   \
                                                                                                   \
            case NORMAL_DRIVE:                                                                     \
            default:                                                                               \
            break;                                                                                 \
        }                                                                                          \
                                                                                                   \
    stFCO = (bool)( (s_stAirbCrashInfo) &&                                                                \
              ( ((Com_stCrshIntsty < Airbg_stCrshIntstyFCO_C) &&                                   \
                 (s_stAirbEngZrDetn != FALSE) &&                                                          \
                 (Epm_nEng > Airbg_nEngThresMin_C)) == FALSE                                       \
              )                                                                                    \
            );                                                                                     \
                                                                                                   \
    /* The Fuel Cut Off Enable Condition is reported to DSM through the DFC, DFC_AirbgFCO */       \
    /*depending on the Flag stFCO status and a FCM entry has to be made by the DSM */              \
    (void)DSM_DebRepCheck(DFC_AirbgFCO                                                             \
                   ,( (stFCO != FALSE) ? DSM_FAULT_PERCENT_100                                     \
                   :DSM_FAULT_PERCENT_00)                                                          \
                   ,0                                                                              \
                   ,(uint32)DT                                                                     \
                   );                                                                              \
                                                                                                   \
/*************************************************************************************************/\
/*                              End of Fuel Cutoff request Logic                                 */\
/*************************************************************************************************/\
/*************************************************************************************************/\
/*                              Fault Code Memory Entry                                          */\
/*************************************************************************************************/\
  /* Make a Fault Code Memory Entry if Actuator test is not active and if a Sure crash             \
     was detected */                                                                               \
                                                                                                   \
    if (stCrshDet != FALSE)            \
    {                                                                                              \
        s_stAirbFcmRprt = TRUE;                                                                           \
    }                                                                                              \
    /* Reset the FCM entry */                                                                      \
    if(stCrshRst != FALSE)                                                                         \
    {                                                                                              \
        /* reset a fuel cutoff request bit */                                                      \
        s_stAirbFcmRprt = FALSE;                                                                          \
    }                                                                                              \
                                                                                                   \
    /* Update the EEP only if there is a change */                                                 \
    if (s_stAirbFcmRprtEep != s_stAirbFcmRprt)                                                                   \
    {                                                                                              \
        s_stAirbFcmRprtEep = s_stAirbFcmRprt;                                                                    \
        s_stAirbEepStFcm_u8 = PLACE_EEP_ORDER;                                                        \
    }                                                                                              \
                                                                                                   \
    /**************************************************************************************/       \
    /* State machine to write a block to EEP                                               */      \
    /************************************************************************************* */      \
                                                                                                   \
        switch (s_stAirbEepStFcm_u8)                                                                  \
        {                                                                                          \
                                                                                                   \
            case PLACE_EEP_ORDER: /* Place a write order by calling Eep_write one time      */     \
            {                                                                                      \
                if(s_stEepOrdAbortCntFCM_u16 <= Airbg_dEEPOrdAbrtCntMax_C)                            \
                {                                                                                  \
                    stRetEepFCM_u8 = Eep_Write(EEP_AIRBG_STFCMREP_U8,                              \
                                              &s_stAirbFcmRprtEep,                                        \
                                              &s_stAirbEepOrdFcm_u8);                                  \
                                                                                                   \
                    /* Check if this order is accepted by interpreting        */                   \
                    /* return value of Eep_Write                              */                   \
                                                                                                   \
                    if (stRetEepFCM_u8 == EEP_WRITE_I_ACCEPTED)                                    \
                    {                                                                              \
                        s_stAirbEepStFcm_u8 = WAIT_EEP_ORDER;                                         \
                    }                                                                              \
                }                                                                                  \
                else                                                                               \
                {                                                                                  \
                    /* If A internal error occurs, and the order is aborted for more than */       \
                    /* calibratable attempt stop placing the order */                              \
                    s_stAirbEepStFcm_u8 = NORMAL_DRIVE;                                               \
                }                                                                                  \
            }                                                                                      \
            break;                                                                                 \
                                                                                                   \
                                                                                                   \
            case WAIT_EEP_ORDER:  /* Wait until order was proceeded successfully by         */     \
            {                     /* checking order status information                      */     \
                                                                                                   \
                if (s_stAirbEepOrdFcm_u8 != EEP_ORDSTAT_I_PENDING)                                     \
                {                                                                                  \
                     if((s_stAirbEepOrdFcm_u8 == EEP_ORDSTAT_I_SUCCEEDED))                             \
                     {                                                                             \
                         s_stAirbEepStFcm_u8 = NORMAL_DRIVE;                                          \
                         s_stEepOrdAbortCntFCM_u16 = 0;                                               \
                     }                                                                             \
                     else                                                                          \
                     {                                                                             \
                         /* If A internal error occurs, the order is aborted */                    \
                         /* So increment the aborted attempts counter */                           \
                         if((s_stAirbEepOrdFcm_u8 == EEP_ORDSTAT_E_ABORTED))                           \
                         {                                                                         \
                             s_stEepOrdAbortCntFCM_u16++;                                             \
                         }                                                                         \
                         /* Error handling ***                             */                      \
                         /* Try again until it works */                                            \
                         s_stAirbEepStFcm_u8 = PLACE_EEP_ORDER;                                       \
                     }                                                                             \
                }                                                                                  \
            }                                                                                      \
            break;                                                                                 \
                                                                                                   \
                                                                                                   \
            case NORMAL_DRIVE:                                                                     \
            default:                                                                               \
            break;                                                                                 \
        }                                                                                          \
                                                                                                   \
    /* Make FCM entry if Actuator test is not active and if a Sure crash was detected */           \
    (void)DSM_DebRepCheck(DFC_Airbg                                                                \
                   ,( (s_stAirbFcmRprt != FALSE) ? DSM_FAULT_PERCENT_100                                  \
                   :DSM_FAULT_PERCENT_00)                                                          \
                   ,0                                                                              \
                   ,(uint32)DT                                                                     \
                   );                                                                              \
                                                                                                   \
/*************************************************************************************************/\
/*                              End of Fault Code Memory Entry                                   */\
/*************************************************************************************************/\
                                                                                                   \
}                                                                                                  \
else                                                                                               \
{   ;                                                                                              \
    /* debounce feature canceled */                                                                \
    /* Reset the debouncing in case of frame errors */                                             \
    /* DSM_ResetDebounce(DFC_AirbgFCO);             */                                             \
    /* DSM_ResetDebounce(DFC_AirbgCrCtlDisbl);      */                                             \
    /* DSM_ResetDebounce(DFC_Airbg);                */                                             \
}                                                                                                  \
                                                                                                   \
/* Update the static variable */                                                                   \
s_stAirbEngZrDetnOld = s_stAirbEngZrDetn;

/* compiler switch to select Hybrid electrical vehicle */
#if(HEVTYP_SY > 0 )
/* Macro for Electric Motor Shutoff Request */
#define Airbg_VCrshHybridDisblMon                                                                  \
/* Check if no frame errors are present */                                                         \
if(DSM_GetDscPermission(FId_AirbgFrmErr) || DSM_GetDscPermission(FId_AirbgFrm2Err) )               \
{                                                                                                  \
/*************************************************************************************************/\
/*                              Electric Motor Shutoff Request - only for Hybrid vehicles        */\
/*************************************************************************************************/\
                                                                                                   \
    if(DSM_GetDscPermission(FId_AirbgFrmErr))                                                      \
    {                                                                                              \
        /* Debounce the crash-suspect information for cruise control shutoff */                    \
        stAirbgCrshIntsty = (bool)SrvX_Debounce( (bool)(Com_stCrshIntsty >= Airbg_stCrshIntstyElM_C)\
                                               , &stAirbgCrshIntstyDisbl                           \
                                               , &Airbg_HybridDisblDeb                             \
                                               , DT                                                \
                                               );                                                  \
        stHybridCanAllowed = FALSE;                                                                \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        /* Reset the crash-suspect information for cruise control shutoff */                       \
        stAirbgCrshIntsty = FALSE ;                                                                \
        /* The debounce timer is reset but the debounced state is frozen*/                         \
        SrvX_DebounceInit(&stAirbgCrshIntstyDisbl, stAirbgCrshIntstyDisbl.XOld, stAirbgCrshIntstyDisbl.XOld );\
        stHybridCanAllowed = TRUE;                                                                 \
    }                                                                                              \
                                                                                                   \
                                                                                                   \
    if(DSM_GetDscPermission(FId_AirbgFrm2Err))                                                     \
    {                                                                                              \
        /* Debounce the crash-suspect information for cruise control shutoff */                    \
        EmgcyShOffCrash = (bool)SrvX_Debounce( (bool)(HVBatt_bErrEmgcyShOffCrash)                  \
                                             , &EmgcyShOffCrashDisbl                               \
                                             , &Airbg_HybridDisblDeb                               \
                                             , DT                                                  \
                                             );                                                    \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        /* Reset the crash-suspect information for cruise control shutoff */                       \
        EmgcyShOffCrash = FALSE ;                                                                  \
        /* The debounce timer is reset but the debounced state is frozen*/                         \
        SrvX_DebounceInit(&EmgcyShOffCrashDisbl, EmgcyShOffCrashDisbl.XOld, EmgcyShOffCrashDisbl.XOld );\
    }                                                                                              \
    if (stHybridCanAllowed == FALSE)                                                               \
    {                                                                                              \
        stAirbgCrshIntsty = stAirbgCrshIntsty;                                                     \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        stAirbgCrshIntsty = EmgcyShOffCrash;                                                       \
    } 	\
	Airbg_flgAirbgCrshHyb = stAirbgCrshIntsty;												   \
    /* The Electrical motor shutoff request is reported to DSM through the DFC, DFC_AirbgCrashElM*/\
    /*depending on the Flag stAirbgCrashElM */                                                     \
    (void)DSM_DebRepCheck(DFC_AirbgCrshHybrid                                                      \
                   ,( (stAirbgCrshIntsty != FALSE) ? DSM_FAULT_PERCENT_100                         \
                   :DSM_FAULT_PERCENT_00)                                                          \
                   ,0                                                                              \
                   ,(uint32)DT                                                                     \
                   );                                                                              \
/*************************************************************************************************/\
/*                              End of Electric Motor Shutoff Logic                              */\
/*************************************************************************************************/\
}                                                                                                  \
else                                                                                               \
{                                                                                                  \
    /* The debounce timer is reset but the debounced state is frozen*/                             \
    SrvX_DebounceInit(&stAirbgCrshIntstyDisbl, stAirbgCrshIntstyDisbl.XOld, stAirbgCrshIntstyDisbl.XOld );\
    SrvX_DebounceInit(&EmgcyShOffCrashDisbl, EmgcyShOffCrashDisbl.XOld, EmgcyShOffCrashDisbl.XOld );\
    DSM_ResetDebounce(DFC_AirbgCrshHybrid);                                                        \
}

#endif

/*************************************************************************************************/
/*                              HV electric off based on crash                                   */
/*************************************************************************************************/
#if(HEVTYP_SY > 0 )
/* Macro for HV-system off */
#define Airbg_DeactvHVMon                                                                          \
if(DSM_GetDscPermission(FId_AirbgChrshHVFrm))                                                          \
{                                                                                                  \
    Airbg_flgAirbgDeactvHV = (Com_stCrashDeactvHV == Airbg_stCrashDeactvnHV_C) || (Com_stCrashDeactvHV == Airbg_stCrashDeactvnloHV_C);\
	(void)DSM_DebRepCheck(DFC_AirbgDeactvHV                                                        \
                   ,(((Com_stCrashDeactvHV == Airbg_stCrashDeactvnHV_C) || (Com_stCrashDeactvHV == Airbg_stCrashDeactvnloHV_C)) ? DSM_FAULT_PERCENT_100:DSM_FAULT_PERCENT_00)      \
                   ,0                                                                              \
                   ,(uint32)DT                                                                     \
                   );                                                                              \
}                                                                                                  \
else                                                                                               \
{                                                                                                  \
    DSM_ResetDebounce(DFC_AirbgDeactvHV);                                                          \
}
#endif

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

#endif                                                  /* _AIRBG_VD_PRIV_H                       */
