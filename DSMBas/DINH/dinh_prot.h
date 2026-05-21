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

#ifndef _DINH_PROT_H
#define _DINH_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - Inhibit handler: prototypes and definitions
 *
 * \scope           INTERN
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* Mask for encoding the DFC state in an inhibit friendly way (for each possible limit one bit)   */
#define  DINH_INITMASK      0x00037EFEuL
#define  DINH_NOLDFMASK     0xFFFC9381uL
#define  DINH_NOMFLMASK     0xFFFDBDABuL
#define  DINH_NOTSTMASK     0xFFFF9F67uL
#define  DINH_NOTST_ORMASK  0x00000160uL
#define  DINH_FL0_ORMASK    0x00000800uL
#define  DINH_DA_ORMASK     0x00000C00uL

/* Mask to identify which of the DFC inhibit limits are meant to be locked for the whole trip
   Set the bit corresponding to the inhibit limit for which the Trip condition is necessary */
#define  DINH_INHTRIPMASK   0x00036000uL




/* Access to the application data with same assembly as needed for subtraction */
/* parameter is the index within the inhibit array/defect levels. */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_GetInhLimits(idx)  (DINH_adLim[(idx)] )


/*
                             DINH_stFId.FId_xyz
      15          14         13        12 .............................2      1       0
 +-----------+------------+------------+--------------------------------------------------+
 |           |            |            |                                                  |
 | UnChanged | Next Trip  | Trip       | Inhibit count (Inverted/down counter)            |
 |  flag     | permission | permission | Encoding such that the MSB of the inhibit count  |
 |(Not dirty)| flag       | flag       | indicates the inhibit state of the FId           |
 |           |            |            | (excluding Trip condition)                       |
 +-----------+------------+------------+--------------------------------------------------+
       |          |          |                              |
       |          |          |                              \___________________ DINH_CTINHSRC_MSK
       |          |          |
       |          |          \__________________________________________________ DINH_TRIPPRM_MSK
       |          |
       |          \_____________________________________________________________ DINH_NXTTRIPPRM_MSK
       |
       \________________________________________________________________________ DINH_MON_UNCHG_MSK

*/
/* Bit positions in the FID status DINH_stFId */
#define DINH_CTINHSRC_POS      0u
#define DINH_CTINHSRC_LEN      13u
#define DINH_CTINHSRCPRM_POS   12u
#define DINH_TRIPPRM_POS       13u
#define DINH_NXTTRIPPRM_POS    14u
#define DINH_MON_UNCHG_POS     15u


#define DINH_CTINHSRC_MSK      ((uint16)((((uint16)(1uL << (DINH_CTINHSRC_LEN))) - 1u) << (DINH_CTINHSRC_POS)))
#define DINH_CTINHSRCPRM_MSK   ((uint16)(1uL << DINH_CTINHSRCPRM_POS))
#define DINH_TRIPPRM_MSK       ((uint16)(1uL << DINH_TRIPPRM_POS))
#define DINH_NXTTRIPPRM_MSK    ((uint16)(1uL << DINH_NXTTRIPPRM_POS))
#define DINH_MON_UNCHG_MSK     ((uint16)(1uL << DINH_MON_UNCHG_POS))

/*
  The inhibit counter is implemented as down counter (--> counter decrements when a new inhibit
  becomes active and increments when an active inhibit reason vanishes) in order to get an
  encoding on the MSB of the inhibit counter (Bit12) to directly indicate the permission state of
  the FId (Without considering the trip conditions) and also to maintain the same polarity as the
  trip bits.

  Actual number of inhibit sources = 4096 - (DINH_stFId[].Bit12 to Bit 0)
    _________________________________________________________________________________________
   |  Actual Number of Inhibit Sources  |  Internal value(Bit12-0)    |  Bit12   |Permission |
   |_____________________________________________________________________________|___________|
   |      +4096                         |    xxx0 0000 0000 0000b     |     0    |  Locked   |
   |      +4095                         |    xxx0 0000 0000 0001b     |     0    |  Locked   |
   |      +3                            |    xxx0 1111 1111 1101b     |     0    |  Locked   |
   |      +2                            |    xxx0 1111 1111 1110b     |     0    |  Locked   |
   |      +1                            |    xxx0 1111 1111 1111b     |     0    |  Locked   |
   |       0                            |    xxx1 0000 0000 0000b     |     1    |  Released |
   |      -1                            |    xxx1 0000 0000 0001b     |     1    |  Released |
   |      -4094                         |    xxx1 1111 1111 1110b     |     1    |  Released |
   |      -4095                         |    xxx1 1111 1111 1111b     |     1    |  Released |
   |____________________________________|_____________________________|__________|___________|

*/

/* Macro to increment the inhibit counter value in physical terms (--> Decrement internally due to encoding )
 * The range check must be done by the user before calling the macro  */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_IncInhCt(stFId)    ((stFId)--)

/* Macro to decrement the inhibit counter value in physical terms (--> Increment internally due to encoding )
 * The range check must be done by the user before calling the macro  */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_DecInhCt(stFId)    ((stFId)++)

/* Value for release bit and inhibit counter = Physical 0 */
#define DINH_CTINHSRC_OFFSET   0x1000u

/* Maximum number of active(positive) inhibit sources that can be counted = 4096 = 0x0000 */
#define DINH_MAX_INHSRC        0x0000u

/* Minimum number of active(negative --> vanished) inhibit sources that can be counted = -4095 */
#define DINH_MIN_INHSRC        0x1FFFu

/* #define to give the observer value during Inhibited trip condition */
#define INHIBITED_TRIP         0xFFFFu

/* set Service 7 visibility, FId is assigned to a DFC which is visible on OBD GSTT */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_SetFIdSrv7Visibility(FctId) ((DINH_FIdSrv7Vis[((FctId) >> 4u)]) |= (uint16)(1uL << ((FctId) & 0xFu)))

/* get Service 7 visibility */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_GetFIdSrv7Visibility(FctId) (((DINH_FIdSrv7Vis[((FctId) >> 4u)]) >> ((FctId) & 0xFu)) & 0x01u)

/* Clear one whole word in the FId Service 7 visibility array */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_ClrFIdSrv7VisWord(idx)    (DINH_FIdSrv7Vis[(idx)] = 0)

/* set Service 7 visibility, DSQ is associated to a DFC which is visible on OBD GSTT */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_SetDSQSrv7Visibility(DSQId) ((DINH_DSQSrv7Vis[(((DSQId) - DSM_ctCfgDFCMax) >> 4u)]) |= (uint16)(1uL << (((DSQId) - DSM_ctCfgDFCMax) & 0xFu)))

/* get Service 7 visibility */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_GetDSQSrv7Visibility(DSQId) (((DINH_DSQSrv7Vis[(((DSQId) - DSM_ctCfgDFCMax) >> 4u)]) >> (((DSQId) - DSM_ctCfgDFCMax) & 0xFu)) & 0x01u)

/* Clear one whole word in the DSQ Service 7 visibility array */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_ClrDSQSrv7VisWord(idx)    (DINH_DSQSrv7Vis[(idx)] = 0)



/* set the InhibitFoundByMonitoring bit for an FId --> An active inhibit reason found during the
   inhibit monitoring run/scan */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_SetInhByMon(FctId) ((DINH_InhMonScan[((FctId) >> 4u)]) |= (uint16)(1uL << ((FctId) & 0xFu)))

/* clear InhibitFoundByMonitoring */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_ClrInhByMon(FctId) ((DINH_InhMonScan[((FctId) >> 4u)]) &=  (uint16)(~((uint16)(1uL << ((FctId) & 0xFu)))))

/* get InhibitFoundByMonitoring */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_GetInhByMon(FctId) (((DINH_InhMonScan[((FctId) >> 4u)]) >> ((FctId) & 0xFu)) & 0x01u)

/* Clear one whole word in the InhibitFoundByMonitoring array */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DINH_ClrInhByMonWord(idx)    (DINH_InhMonScan[(idx)] = 0)


/*******************************************************************
 * Masks for use with DINH_UdtDFESInh()
 ******************************************************************/
/* Entry state of the DFES entry is Debounced */
#define DINH_STDFES_ENTRY_DEBOUNCED_MSK            0x01u
/* check state of the DFES entry is faulty */
#define DINH_STDFES_CHK_FLT_MSK                    0x02u

/* The DFES state of the entry is such that the MILOn inhibit limit is active */
#define DINH_INHLIM_MILON_ACTV_MSK   (DINH_STDFES_ENTRY_DEBOUNCED_MSK | DINH_STDFES_CHK_FLT_MSK)


/*******************************************************************
 * Defines for the DINH reinit state machine
 *******************************************************************/
/* Clear of service $07 info and reset of next trip bits */
#define DINH_ST_TRAN_PART1           0u
/* Copying of next trip bits to "this" trip bits */
#define DINH_ST_TRAN_PART2           1u

/********* definitions of verbal conversions (as long as no data specification tool is available)*/

/* DINH_LimDFCVerb verbal conversion for DFC limits */
#define InhLimit_DFC_No_Inhibit         0u
#define InhLimit_Def50_Deb100           1u
#define InhLimit_Def100_Deb100          2u
#define InhLimit_Def50_Deb100_Tst       3u
#define InhLimit_Def100_Deb100_Tst      4u
#define InhLimit_Def50_Deb100_or_NTst   5u
#define InhLimit_Def100_Deb100_or_NTst  6u
#define InhLimit_Tested                 7u
#define InhLimit_NotTested              8u
#define InhLimit_Def100_Deb0            9u
#define InhLimit_Def50_Deb0             10u
#define InhLimit_Def25_Deb0             11u
#define InhLimit_Def0_Deb0              12u
#define InhLimit_Def50_Deb100_Tst_Trip  13u
#define InhLimit_Def100_Deb100_Tst_Trip 14u
#define InhLimit_Def50_Deb100_MILOn     15u
#define InhLimit_Def50_Deb100_Trip      16u
#define InhLimit_Def100_Deb100_Trip     17u

/* DINH_LimDSQVerb "verbal" conversions for signal quality limits */
#define InhLimit_Quality_0         0x0u
#define InhLimit_Quality_1         0x1u
#define InhLimit_Quality_2         0x2u
#define InhLimit_Quality_3         0x3u
#define InhLimit_Quality_4         0x4u
#define InhLimit_Quality_5         0x5u
#define InhLimit_Quality_6         0x6u
#define InhLimit_Quality_7         0x7u
#define InhLimit_Quality_8         0x8u
#define InhLimit_Quality_9         0x9u
#define InhLimit_Quality_10        0xAu
#define InhLimit_Quality_11        0xBu
#define InhLimit_Quality_12        0xCu
#define InhLimit_Quality_13        0xDu
#define InhLimit_Quality_14        0xEu
#define InhLimit_Quality_15        0xFu
#define InhLimit_DSQ_No_Inhibit    0x10u

/* number of counters, which count currently active inhibit updates
 * (implementing a kind of virtual lock from changing the inhibit source state
 *  until the potential "changed" flag is set in the FId state)
 *
 *  No change is expected - the number must be less than 255                */
#define DINH_RUNCNTUPDS     (4u)

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variable Prototypes
 ***************************************************************************************************
 */

/* Fid status array */
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
extern uint16 DINH_stFId[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

/* inhibit pointers = start index for each check/quality */
__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
extern const uint16 DINH_numOffset[];
/* provided DSQs: Array with provided DSQs for all FIds */
extern const uint16 DINH_numPrvdDSQ[];
/* provided DSQs: Array with start index for each FId */
extern const uint16 DINH_idxOfsPrvdDSQ[];
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END

/* highest Fid number + 1 */
__PRAGMA_USE__dsm__1_5ms__constant__x16__START
extern const uint16 DSM_ctCfgFIdMax;
__PRAGMA_USE__dsm__1_5ms__constant__x16__END
/* Array with number of inhibit source  => will be replaced later by measurement points */
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
extern uint16 DINH_xWhy[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* Monitoring counter */
extern uint16   DINH_ctMonCorr;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
extern uint16 DINH_InhMonScan[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
extern uint16 DINH_FIdSrv7Vis[];
extern uint16 DINH_DSQSrv7Vis[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* Indicating the DFC/DSQ ID that is already scanned by monitoring */
extern uint16 DINH_numInhSrcScnd;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END

__PRAGMA_USE__dsm__50ms_1s__RAM__x1__START
/* indicating the (first) completed calculation of mode7 visibility */
extern bool DINH_stMod7VisyCmpl;
__PRAGMA_USE__dsm__50ms_1s__RAM__x1__END

/*
 ***************************************************************************************************
 * Prototypes for future application parameters
 ***************************************************************************************************
 */

__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
/**
 prototype Pointer to inhibit matrix link part
 */
extern const uint16 * DINH_adFId ;

/**
 prototype Pointer to inhibit matrix limit part
 */
extern const uint8 * DINH_adLim ;

/* index to current "number of active inhibit updates" counter */
extern uint8 DINH_ptrCurrFidUpds;
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
extern uint16 DINH_cntrRunngFidUpds[DINH_RUNCNTUPDS];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
extern uint8  DINH_idxCurrFidUpds;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END




__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DINH_UdtDFCInh
    (
        uint16  idxCheck       /* Reference for Check or signal quality                            */
      , uint32  stCheckOld     /* old status word of check                                         */
      , uint32  stCheckNew     /* new status word of check                                         */
      , bool    ScndByMon      /* Is the DFC already  scanned by DINH Monitoring                   */
      , bool    IsNxtTrip      /* Has the DFC done its trip transition                         */
    );

void DINH_UdtDSQInh(  uint16 idxDSQ         /* Reference for signal quality                        */
                    , uint8  stQualityNew   /* new status word of check                            */
                    , uint8  stQualityOld   /* old status word of check                            */
                    , bool   ScndByMon      /* Is the DSQ already  scanned by DINH Monitoring      */
    );

void DINH_UdtDFESInh
    (
        uint16  idxCheck       /* Reference for Check or signal quality                            */
      , uint32  stCheckOld     /* old status word of check                                         */
      , uint32  stCheckNew     /* new status word of check                                         */
    );

uint32 DINH_EncodeInhibDFCState(uint32 dfc_state);

void DINH_Proc_Ini(void);
bool DINH_TranFct(uint8 stMode);


void DINH_MonInh_Proc(void);


void DINH_MonInhReset(void);


void DINH_SetCalPt(void);

void DINH_Meas_Proc(void);

void DINH_DecFidUpds(uint8 locCntIdx);
void DINH_SetFidUpdIntl( void);
bool DINH_IsFidUpdIntlFinshd( void);


void DINH_UpdtSrv7Vis(void);
void DINH_ClrSrv7Info(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif
