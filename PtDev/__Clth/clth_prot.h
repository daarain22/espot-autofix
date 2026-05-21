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







#ifndef _CLTH_PROT_H
#define _CLTH_PROT_H

/*
 ***************************************************************************************************
 * defines, type defs, enums, inlines, macros ...
 ***************************************************************************************************
 */
     /* Defines for selecting signal source  */
    #define CONNECT_DIO 0              /* Signal source is DIO HWE                                */
    #define CONNECT_CAN 1              /* Signal source is CAN                                    */
    #define CONNECT_PN  2              /* Signal source is Park/Neutral position from Gear module */
    #define CONNECT_EPB 3              /* Signal source is EPB                                    */




    /**********************************************************************************************/
    /* This Macro performs the following actions                                                  */
    /*     -- Initialises the raw and debounced Clutch values                                     */
    /**********************************************************************************************/

    #define Clth_DDInit_st                                                                         \
                                                                                                   \
        DSM_SFCType stDFCClthT15;                                                                  \
                                                                                                   \
        /* Initialise the switch status for Clth switch signal */                                  \
        /* Initialise the status for Activation of Diagnosis */                                    \
        if(BasSvrAppl_swtCodElecPrkBrk)                                                            \
        {                                                                                          \
            Clth_swtSig = Clth_swtSigEPB_C;                                                        \
            Clth_stDiag = Clth_swtDiagEPB_C;                                                       \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            Clth_swtSig = Clth_swtSig_C;                                                           \
            Clth_stDiag = Clth_stDiag_C;                                                           \
        }                                                                                          \
                                                                                                   \
        /* initialise raw and internal debounced Values */                                         \
        Clth_stRaw = 0 ;                                                                           \
                                                                                                   \
        switch(Clth_swtSig)                                                                        \
        {                                                                                          \
            /* Signal is read from DIO HWE */                                                      \
            /* or Signal comes over EPB */                                                         \
            case CONNECT_DIO:                                                                      \
            case CONNECT_EPB:                                                                      \
            {                                                                                      \
                /* DIO specific part */                                                            \
                if ( Clth_swtSig == CONNECT_DIO )                                                  \
                {                                                                                  \
                /* Setting tested status of DFC_ClthEPBSensErr */                                  \
                DSM_RepCheck( DFC_ClthEPBSensErr,                                                  \
                              DSM_FAULT_PERCENT_00,                                                \
                              DSM_TST_READY,                                                       \
                              DSM_DEBOUNCE_PERCENT_00,                                             \
                              0 );                                                                 \
                }                                                                                  \
                /* Setting tested status of DFC_ClthSig */                                         \
                DSM_RepCheck( DFC_ClthSig,                                                         \
                              DSM_FAULT_PERCENT_00,                                                \
                              DSM_TST_READY,                                                       \
                              DSM_DEBOUNCE_PERCENT_00,                                             \
                              0 );                                                                 \
                /* Setting tested status of DFC_ClthErr */                                         \
                DSM_RepCheck( DFC_ClthErr,                                                         \
                              DSM_FAULT_PERCENT_00,                                                \
                              DSM_TST_READY,                                                       \
                              DSM_DEBOUNCE_PERCENT_00,                                             \
                              0 );                                                                 \
                                                                                                   \
                /* read clutch Value */                                                            \
                stClth = Dio_Get(Clth_I_D);                                                        \
                                                                                                   \
                /* Initialise debounce state */                                                    \
                SrvX_DebounceInit(&Clth_DebState, stClth, stClth );                                \
                                                                                                   \
                Clth_stIntDebVal = stClth;                                                         \
                                                                                                   \
                /* reset state of edge rising of T15_st */                                         \
                flgERT15DDOld=FALSE;                                                               \
                /* reset state of edge rising of Clth_stTstPrfm */                                 \
                flgERTstPrfmDDOld=FALSE;                                                           \
                /* set rsflipflop for DFC_ClthEPBSensErr to last debounced fault status of DFC_ClthEPBSensErr */ \
                stDFCClthT15 = DSM_GetCheckStatus(DFC_ClthEPBSensErr);                             \
                flgFFClthEPBSensErr = DSM_GetSFCErD(stDFCClthT15);                                 \
                                                                                                   \
                break;                                                                             \
            }                                                                                      \
                                                                                                   \
            /* Signal comes over CAN */                                                            \
            case CONNECT_CAN:                                                                      \
            {                                                                                      \
                /* Setting tested status of DFC_ClthEPBSensErr */                                  \
                DSM_RepCheck( DFC_ClthEPBSensErr,                                                  \
                              DSM_FAULT_PERCENT_00,                                                \
                              DSM_TST_READY,                                                       \
                              DSM_DEBOUNCE_PERCENT_00,                                             \
                              0 );                                                                 \
                break;                                                                             \
            }                                                                                      \
            /* Signal comes over Park / Neutral position from Gearbox */                           \
            case CONNECT_PN:                                                                       \
            {                                                                                      \
                /* Setting tested status of DFC_ClthEPBSensErr */                                  \
                DSM_RepCheck( DFC_ClthEPBSensErr,                                                  \
                              DSM_FAULT_PERCENT_00,                                                \
                              DSM_TST_READY,                                                       \
                              DSM_DEBOUNCE_PERCENT_00,                                             \
                              0 );                                                                 \
                                                                                                   \
                /* Setting tested status of DFC_ClthSig */                                         \
                DSM_RepCheck( DFC_ClthSig,                                                         \
                              DSM_FAULT_PERCENT_00,                                                \
                              DSM_TST_READY,                                                       \
                              DSM_DEBOUNCE_PERCENT_00,                                             \
                              0 );                                                                 \
                /* Setting tested status of DFC_ClthErr */                                         \
                DSM_RepCheck( DFC_ClthErr,                                                         \
                              DSM_FAULT_PERCENT_00,                                                \
                              DSM_TST_READY,                                                       \
                              DSM_DEBOUNCE_PERCENT_00,                                             \
                             0 );                                                                  \
                break;                                                                             \
            }                                                                                      \
            /* if none of the cases corresponds to the value of the signal */                      \
            default:                                                                               \
            {                                                                                      \
                break;                                                                             \
            }                                                                                      \
        }                                                                                          \



#endif                                                  /* _CLTH_PROT_H                        */
