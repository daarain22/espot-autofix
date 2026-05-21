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
  *    Administrative Information (automatically filled in by [N]estor)   *
  *************************************************************************
  *
  * $Filename__:$
  *
  * $Author____:$
  *
  * $Function__:$
  *
  *************************************************************************
  * $Repository:$
  * $User______:$
  * $Date______:$
  * $Class_____:$
  * $Name______:$
  * $Variant___:$
  * $Revision__:$
  * $Type______:$
  * $State_____:$
  *************************************************************************
  *
  * $FDEF______:$
  *
  *************************************************************************
  * Points to be taken into consideration when/if the C-module is modified:
  *
  * $LinkTo____:$
  *
  *************************************************************************
  * List Of Changes
  *
  * $History$
  *
  *************************************************************************
 </RBHead>*/
/* Include Headerfiles                                                                                       */
/* ===================                                                                                       */

/* include   Filename                 description                                                            */
#include "common.h"
#include "epmerr_trace_inf.h"

/* Declarations and Defines */

/* ******************************************************************************* */
/*                             Module Internal Definitions                         */
/* ******************************************************************************* */
/* Define-Constants                                                                */
/* ================                                                                */

/* due to missing configuration feature of NvM some other kind of flexibility has to be established.              */
/* check for system constants (and unsupported system conditions)                                                 */
#ifndef EPMERR_NRERRINFOARY_SC
    #error >>>> 'EPMERR_NRERRINFOARY_SC' not defined!
#elif (EPMERR_NRERRINFOARY_SC < 1) || (EPMERR_NRERRINFOARY_SC > 3)
    #error >>>> 'EPMERR_NRERRINFOARY_SC' is out of range 1..3!
#endif

/* #define         <constant>              <value>   */
/* Macros Local To This Module                                                     */
/* ===========================                                                     */

/* #define         <macro>                 <meaning> */
/* Local Module RAM-Definitions (attribute static)                                 */
/* ===============================================                                 */
/* Definition of variables only local to this module. That is, not to              */
/* be exported to other modules and not relevant for calibration.                  */

/* static  <data type>             <name>;           */


/* Local Prototypes (attribute static)                                             */
/* ===================================                                             */
/* Declarations (Prototypes) of functions, only used in this module                */

/* static  <data type>             <name>  (<data type> <parameter>,...); */
/* ******************************************************************************* */
/*                                   Global Definitions                            */
/* ******************************************************************************* */
/* Exported RAM-Definitions                                                        */
/* ========================                                                        */
/* Definition of variables to be exported to other modules but not                 */
/* relevant for application                                                        */


/* <data type>             <name>; */
/* typedefs Local To This Module                                                   */
/* ===========================                                                     */
/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

/* NvM-Ram Mirror of Epm error administration field */
/*MISRA RULE 8.8 VIOLATION: Variable included in NvM with external declaration  (storage of tested and error info)*/
RBA_MEMLAY_USE_PROTRAM(EpmErr_stErrCntrl_t, EpmErr_ErrCntrlFldNvMRamBlk_st);

/* NvM-Ram Mirror of Epm error information field */
/*MISRA RULE 8.8 VIOLATION: Variable included in NvM with external declaration  (storage of tested and error info)*/
RBA_MEMLAY_USE_PROTRAM(EpmErr_stErrInfo_t, EpmErr_stErrInfoFldNvMRamBlk_au32[EPMERR_NRERRINFOARY]);

/* NvM-Rom of Epm error information in case of reading error for the NvM-Ram block                                */
/* EPMERR_ERRCLASS_DUMMY for error class is used to indicate init-values                                          */
/*MISRA RULE 8.8 VIOLATION: Variable included in NvM with external declaration  (storage of tested and error info)*/

#if (EPMERR_NRERRINFOARY_SC == 1)
const EpmErr_stErrInfo_t EpmErr_stErrInfoFldNvMRomBlk_cst[EPMERR_NRERRINFOARY] = \
                                           { \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}  \
                                           };
#endif

#if (EPMERR_NRERRINFOARY_SC == 2)
const EpmErr_stErrInfo_t EpmErr_stErrInfoFldNvMRomBlk_cst[EPMERR_NRERRINFOARY] = \
                                           { \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}  \
                                           };                                                                                
#endif

#if (EPMERR_NRERRINFOARY_SC == 3)
const EpmErr_stErrInfo_t EpmErr_stErrInfoFldNvMRomBlk_cst[EPMERR_NRERRINFOARY] = \
                                           { \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}, \
                                             {EMPTY_ID,EPMERR_ERRCLASS_DUMMY,EPMERR_ERRCLASS_DUMMY,0,0,0,0,0,0,0,0}  \
                                           };                                                                                 
#endif

/**
 ***************************************************************************************************
 *
 * EpmErr_Trace_Proc_Ini - error trace initialisation process
 *
 * This Function is called during the initialisation of the ECU by EcuMDriverInitOne
 *
 * It gets the stored values from the NvM;
 * If it is not possible to read out the values some default values are taken and an report
 * entry is done in the error information buffer.
 * all entries are marked with "NOT valid" that means the error handler is not reacting
 * on values from the previous driving cycle.
 *
 *
 * parameter:    -
 *
 * return:       -
 *
 ***************************************************************************************************
*/
void EpmErr_Trace_Proc_Ini(void)
{
    /* local Definitions */
    /* variables for NvM-Handling                                                                           */
    Std_ReturnType         retValue_u8;          /* service return value for NvM-handling  request accepted */

    NvM_RequestResultType  NvMRequestResult_u8;  /* service return value for NvM-handling status of a       */
                                                 /* request e.g. "request pending"                          */

    /* local used temporary variables                                                                       */
                uint16   i;                            /* index for loops                                   */
    EpmErr_stErrInfo_t  *stErrInfoFld;                 /* local pointer to current information structure    */

    /* Power on or reset - read values from memory                                                          */

    /*
     * current stored values of the NvM-storage are copied to the error handler information data buffer.
     * In addition all entries are marked as "NOT valid".
     * There is no error reaction related to errors coming from the previous driving cycle
     */

    if (Epm_Reset_RSTDetected_u32 != EPM_RESET_RSTPATTERN)
    {
        /* marker in protected RAM is reset -> error tracer values no longer valid and have to be copied by NvM       */
        /* read error handler administration buffer; can only be called after Memstack Init                           */
        retValue_u8 = NvM_ReadBlock(NvMConf_NvMBlockDescriptor_EpmErr_stErrCntrlNvMBlk, \
                                    &EpmErr_ErrCntrlFldNvMRamBlk_st);

        if (retValue_u8 != E_OK)
        {
            /* Order was not accepted */
            ;
        }
        else
        {
            do
            {
                /* Call the NvM main function and get its status */
                NvM_MainFunction();

                /* Call main functions of the underlying SW components */
                MemIf_Rb_MainFunction();

                /* get status */
                /* MISRA RULE 16.10 VIOLATION: return value is not required in this use case */
                NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_EpmErr_stErrCntrlNvMBlk, &NvMRequestResult_u8);
            }
            while (NvMRequestResult_u8 == NVM_REQ_PENDING);

            /* Success of order is not relevant, Ram will be initialized if not successful and updated in Shutdown    */
            /* before writing                                                                                         */
        }

        /* read error handler information buffer; can only be called after Memstack Init                              */
        retValue_u8 = NvM_ReadBlock(NvMConf_NvMBlockDescriptor_EpmErr_stErrInfoNvMBlk, \
                                    &EpmErr_stErrInfoFldNvMRamBlk_au32);

        if (retValue_u8 != E_OK)
        {
            /* Order was not accepted; default values of ROM-Block EpmErr_stErrInfoFldNvMRomBlk_cst are used          */
            ;
        }
        else
        {
            do
            {
                /* Call the NvM main function and get its status */
                NvM_MainFunction();

                /* Call main functions of the underlying SW components */
                MemIf_Rb_MainFunction();

                /* get status */
                /* MISRA RULE 16.10 VIOLATION: return value is not required in this use case */
                NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_EpmErr_stErrInfoNvMBlk, &NvMRequestResult_u8);
            }
            while (NvMRequestResult_u8 == NVM_REQ_PENDING);

            /* Success of order is not relevant, Ram will be initialized if not successful
             * and updated in Shutdown before writing
             */
        }

        /* set marker to "power on reset detected"; for each other reset in this driving cycle the values             */
        /* EpmErr_ErrCntrlFldNvMRamBlk_st and EpmErr_stErrInfoFldNvMRamBlk_au32 located in the protected RAM are used */
        Epm_Reset_RSTDetected_u32 = EPM_RESET_RSTPATTERN;
    }
    else
    {
        /* marker in protected RAM is still valid ->  nothing to do */
    }

    /* Init Values and Messages                                                                                       */
    /* write next free entry counter from control buffer to INCA-label                                                */
    EpmErr_ctErrInfoAryFree = EpmErr_ErrCntrlFldNvMRamBlk_st.numNxtFreeEntry_u8;

    for (i = 0; i < EPMERR_NRERRINFOARY; i++)
    {
        /* get pointer to error information array element */
        stErrInfoFld = &EpmErr_stErrInfoFldNvMRamBlk_au32[i];

        /* mark entry in error information buffer as invalid;  */
        /* values are kept but  no error reaction is triggered */
        SrvB_ClrBitU8(&(stErrInfoFld->stStsByte_u8), EPMERR_INFOENTRYVLD_POS);

        /* copy values to INCA-labels */
        EpmErr_TraceModId[i]         = (uint8)(stErrInfoFld->numModuleId_u8); /* copy Module-Id to INCA-label        */
        EpmErr_TraceErrClass[i]      = stErrInfoFld->numErrClass_s32;         /* copy Error-class to INCA-label      */
        EpmErr_TraceErrId[i]         = stErrInfoFld->numErrId_u8;             /* copy Error-Id to INCA-label         */
        EpmErr_TraceTimeStamp[i]     = stErrInfoFld->tiErrorOccurence_u32;    /* copy timestamp to INCA-label        */
        EpmErr_TraceCoreId[i]        = stErrInfoFld->numCoreId_u32;           /* copy Core-Id to INCA-label          */
        EpmErr_TraceErrInfo1[i]      = stErrInfoFld->AddInfo1_u32;            /* copy add. Info part 1 to INCA-label */
        EpmErr_TraceErrInfo2[i]      = stErrInfoFld->AddInfo2_u32;            /* copy add. Info part 2 to INCA-label */
        EpmErr_TraceErrInfo3[i]      = stErrInfoFld->AddInfo3_u32;            /* copy add. Info part 3 to INCA-label */
        EpmErr_TraceErrInfo4[i]      = stErrInfoFld->AddInfo4_u32;            /* copy add. Info part 4 to INCA-label */
        EpmErr_TraceStatus[i]        = stErrInfoFld->stStsByte_u8;            /* copy status Info to INCA-label      */
        EpmErr_TraceErrorReaction[i] = stErrInfoFld->stErrReac_s32;           /* copy error reaction to INCA-label   */
    }
}

/**
 ***************************************************************************************************
 *
 *  EpmErr_TraceErrRprt - error trace report function
 *
 *  This function can be called by each Epm-module to report detected errors. It gets the
 *  next free entry in the information buffer and is writing the values.
 *  the function is reentrant and is using the spin-lock to access common used RAM-areas.
 *
 *
 *  parameter:   Module_Id    - Module id of error reporting module
 *               Error_class  - error class defining the error reaction
 *               Error_number - error number; unique number to define the error
 *               AddInfo_ptr  - pointer to structure with additional error
 *                              information (e.g. timestamps)
 *
 *  return:      -
 *
 *
 ***************************************************************************************************
*/
void EpmErr_TraceErrRprt(Epm_ModId_t              Module_Id,
                         EpmErr_ErrClass_t        Error_class,
                         uint8                    Error_number,
                         const EpmErr_AddInfo_t   *AddInfo_ptr)
{
    /* define local variables                                                                                */
    Std_ReturnType       RetValNvM;              /* return value for NvM-handling                            */
    EpmErr_stErrInfo_t  *stErrInfoFld;           /* local pointer to current used information structure      */

    uint32  numErrorOccurenceTicks = 0;          /* time stamp on which the current reported error occurs    */
    uint32  tiErrorOccurence       = 0;          /* time stamp on which the current reported error occurs    */
    uint8   numNxtFreeEntry;                     /* local counter value for available array entries          */

    /* get time stamp of error occurrence based on TIM4; */
    numErrorOccurenceTicks = Mcu_Rb_GetSysTimePart(TIM4);
    tiErrorOccurence       = MCU_RB_TIM4TICKS_TO_MS(numErrorOccurenceTicks);

    /* set common spin lock to guarantee a proper writing of the error handler buffer structure */
    /* Lock all cores; disable interrupts                                                       */
	
	/* NMN3KOR : Common lock is required here to maintain Data consistency of EpmErr_stErrInfoFldNvMRamBlk_au32*/
    rba_BswSrv_GetLockCommon();

    /* get index to next free entry in error information buffer */
    numNxtFreeEntry = EpmErr_ErrCntrlFldNvMRamBlk_st.numNxtFreeEntry_u8;

    /* get pointer to next free entry */
    stErrInfoFld = &EpmErr_stErrInfoFldNvMRamBlk_au32[numNxtFreeEntry];

    /* entry is used as a new one -> reset all status information */
    stErrInfoFld->stStsByte_u8 =0;

    /* mark entry in error information buffer as used; is no longer available for other service calls */
    SrvB_SetBitU8(&(stErrInfoFld->stStsByte_u8), EPMERR_INFOENTRYUSD_POS);

    if (numNxtFreeEntry < (EPMERR_NRERRINFOARY-1))
    {
        /* get next free entry of information buffer */
        EpmErr_ErrCntrlFldNvMRamBlk_st.numNxtFreeEntry_u8++;
    }
    else
    {
        /* last element of information buffer is already used; due to  */
        /* ring buffer design overwrite the first element and indicate */
        /* the overflow                                                */
        EpmErr_ErrCntrlFldNvMRamBlk_st.numNxtFreeEntry_u8 = 0;
        SrvB_SetBitU8(&(EpmErr_ErrCntrlFldNvMRamBlk_st.stStsByte_u8), EPMERR_CNTRLOVFFLG_POS);
    }

    /* write next free entry counter from control buffer to INCA-label */
    EpmErr_ctErrInfoAryFree = EpmErr_ErrCntrlFldNvMRamBlk_st.numNxtFreeEntry_u8;

    /* set evaluation request flag */
    SrvB_SetBitU8(&(EpmErr_ErrCntrlFldNvMRamBlk_st.stStsByte_u8), EPMERR_CNTRLEVLNREQD_POS);

    /* Unlock all cores; enable interrupts                                                                            */
    rba_BswSrv_ReleaseLockCommon();

    /* copy error data to buffer */
    /* copy Module-Id to Epm_ErrHndlr_stErrInfoFld[] */
    stErrInfoFld->numModuleId_u8 = Module_Id;

    /* copy error class to Epm_ErrHndlr_stErrInfoFld[] */
    stErrInfoFld->numErrClass_s32 = Error_class;

    /* copy error number to Epm_ErrHndlr_stErrInfoFld[] */
    stErrInfoFld->numErrId_u8 = Error_number;

    /* put error occurrence time to Epm_ErrHndlr_stErrInfoFld[] */
    stErrInfoFld->tiErrorOccurence_u32 = tiErrorOccurence;

    /* get core ID the service is running on and put it to Epm_ErrHndlr_stErrInfoFld[] */
    stErrInfoFld->numCoreId_u32 = rba_BswSrv_GetPhysCore();

    if (AddInfo_ptr != NULL_PTR)
    {
        /* copy the additional error information to the error information buffer */
        stErrInfoFld->AddInfo1_u32 = AddInfo_ptr->AddInfo1_u32;
        stErrInfoFld->AddInfo2_u32 = AddInfo_ptr->AddInfo2_u32;
        stErrInfoFld->AddInfo3_u32 = AddInfo_ptr->AddInfo3_u32;
        stErrInfoFld->AddInfo4_u32 = AddInfo_ptr->AddInfo4_u32;
        /* additional error information is available and copied to error information buffer */
        SrvB_SetBitU8(&(stErrInfoFld->stStsByte_u8), EPMERR_INFOADDINFOVLD_POS);
    }
    else
    {
        /* no additional error information available - > do nothing */
    }

    /* handle error reaction information                                                    */
    /* reset status about triggered error reaction                                          */
    stErrInfoFld->stErrReac_s32 = EPMERR_ERRCLASS_DUMMY;

    /* evaluate the reported error class                                                    */
    switch (Error_class)
    {
        case EPMERR_RPRT_E:
        {
            /* error reaction "report" is requested (can be done immediately)               */
            /* set error reaction done bit                                                  */
            SrvB_SetBitU8(&(stErrInfoFld->stStsByte_u8), EPMERR_ERRREACTN_DONE_POS);

            /* set error reaction to "report"                                               */
            stErrInfoFld->stErrReac_s32 = EPMERR_RPRT_E;
        }
        break;

        case EPMERR_RESYNC_E:
        {
            /* error reaction "resync" is requested                                         */
            /* is evaluated n- respectively t-synchronous with separate scheduled processes */
            /* set error reaction request bit                                               */
            SrvB_SetBitU8(&(stErrInfoFld->stStsByte_u8), EPMERR_ERRREACTN_REQD_POS);

            /* set error reaction to "RESYNC"                                               */
            stErrInfoFld->stErrReac_s32 = EPMERR_RESYNC_E;
        }
        break;

        default:
        {
            /* should never been reached -> therefore error reaction "resync" is requested  */
            /* is evaluated n- respectively t-synchronous with separate scheduled processes */
            /* set error reaction request bit                                               */
            SrvB_SetBitU8(&(stErrInfoFld->stStsByte_u8), EPMERR_ERRREACTN_REQD_POS);

            /* set error reaction to "INTERNAL ERROR"                                       */
            stErrInfoFld->stErrReac_s32 = EPMERR_INTERR_E;
        }
        break;
    }

    /* entry in error information is completed and can be used for error handler actions */
    SrvB_SetBitU8(&(stErrInfoFld->stStsByte_u8), EPMERR_INFOENTRYVLD_POS);

    /* Mark NvM-blocks as changed */
    RetValNvM = NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_EpmErr_stErrCntrlNvMBlk, TRUE);
    RetValNvM = NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_EpmErr_stErrInfoNvMBlk, TRUE);

    /* copy values to INCA-labels */
    EpmErr_TraceModId[numNxtFreeEntry]         = stErrInfoFld->numModuleId_u8;       /* copy Module-Id to INCA-label      */
    EpmErr_TraceErrClass[numNxtFreeEntry]      = stErrInfoFld->numErrClass_s32;      /* copy Error-class to INCA-label    */
    EpmErr_TraceErrId[numNxtFreeEntry]         = stErrInfoFld->numErrId_u8;          /* copy Error-Id to INCA-label       */
    EpmErr_TraceTimeStamp[numNxtFreeEntry]     = stErrInfoFld->tiErrorOccurence_u32; /* copy timestamp to INCA-label      */
    EpmErr_TraceCoreId[numNxtFreeEntry]        = stErrInfoFld->numCoreId_u32;        /* copy Core-Id to INCA-label        */
    EpmErr_TraceErrInfo1[numNxtFreeEntry]      = stErrInfoFld->AddInfo1_u32;         /* copy Info part 1 to INCA-label    */
    EpmErr_TraceErrInfo2[numNxtFreeEntry]      = stErrInfoFld->AddInfo2_u32;         /* copy Info part 2 to INCA-label    */
    EpmErr_TraceErrInfo3[numNxtFreeEntry]      = stErrInfoFld->AddInfo3_u32;         /* copy Info part 3 to INCA-label    */
    EpmErr_TraceErrInfo4[numNxtFreeEntry]      = stErrInfoFld->AddInfo4_u32;         /* copy Info part 4 to INCA-label    */
    EpmErr_TraceStatus[numNxtFreeEntry]        = stErrInfoFld->stStsByte_u8;         /* copy status Info to INCA-label    */
    EpmErr_TraceErrorReaction[numNxtFreeEntry] = stErrInfoFld->stErrReac_s32;        /* copy error reaction to INCA-label */
}

/**
 ***************************************************************************************************
 *
 *  EpmErr_DSM_Clear - error module fault code memory clearance function
 *
 *  If there is an intervention by the tester ("Tester Clear") the OS_DSM_Clear_Task
 *  is running and activates the inserted process EpmErr_DSM_Clear.
 *  The process initializes the error handler diagnostic system in case of fault code
 *  memory clearance. The information data will be set to "NOT valid".
 *
 *
 *  parameter:    -
 *
 *  return:       -
 *
 ***************************************************************************************************
 */
void EpmErr_DSM_Clear(void)
{
    /* define local variables                                                                     */
    uint16              i;                   /* loop-counter                                      */
    EpmErr_stErrInfo_t  *stErrInfoFld;       /* local pointer to current used info structure      */
    Std_ReturnType      RetValNvM;           /* return value for NvM-handling                     */

    /* set common spin lock to guarantee a proper writing of the error handler buffer structure   */
    /* Lock all cores; disable interrupts                                                         */
    
	/* NMN3KOR : Common lock is needed to maintain the data consistency of  EpmErr_stErrInfoFldNvMRamBlk_au32	*/
    
	rba_BswSrv_GetLockCommon();

    for (i = 0; i < EPMERR_NRERRINFOARY; i++)
    {
        /* get pointer to error information array element */
        stErrInfoFld = &EpmErr_stErrInfoFldNvMRamBlk_au32[i];

        /* mark entry in error information buffer as invalid;  */
        /* values are kept but  no error reaction is triggered */
        SrvB_ClrBitU8(&(stErrInfoFld->stStsByte_u8), EPMERR_INFOENTRYVLD_POS);
    }

    /* Mark NvM-blocks as changed */
    RetValNvM = NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_EpmErr_stErrInfoNvMBlk, TRUE);

    /* Unlock all cores; enable interrupts */
    rba_BswSrv_ReleaseLockCommon();
}
