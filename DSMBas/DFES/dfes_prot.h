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

#ifndef _DFES_PROT_H
#define _DFES_PROT_H

/*
 *********************************************************************
 * \moduldescription
 *          Interface header file for DFES
 * \scope   Internal
 *********************************************************************
 */
/* included for system constan definition */
#include "dfes_dat.h"

/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - fault code memory (fcm): prototypes, definitions and access macros
 *
 * \scope       INT
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define DFC_UNUSED 0u   /* no DFC available */

/* conversion scan frequency (20ms) to time trigger (200ms)  */
#define DFES_TRG_TIME_RATIO     (10u)

/**
 define for not valid fcm and link index (works as NULL Pointer)
 */
#define IDX_NOT_VALID  0xFFu

/*  defined bit masks for feed back of EEP block reading events/states */
#define DFES_READBLKST_INIT     0x00u
#define DFES_READBLKST_RECLEAR  0x01u
#define DFES_READBLKST_NOCLEAR  0x02u
#define DFES_READBLKST_DEMCLEAR 0x04u
#define DFES_READBLKST_NOACCES  0x08u
#define DFES_READBLKST_PRGCHG   0x10u
#define DFES_READBLKST_SUCCESS  0x20u
#define DFES_READBLKST_2ECUCHG  0x40u
#define DFES_READBLKST_NOREAD   0x80u

/**************************************************************************************************/
/**************************** Definition of the order buffer **************************************/
/**************************************************************************************************/

/* possible results at DFES report and input trigger to data state
 * numbering is important */
#define DFES_RPRT_NO            0u
#define DFES_RPRT_DATACFMD      1u
#define DFES_RPRT_CRTSUSFRZ     2u
#define DFES_RPRT_DLTSUSFRZ     3u
#define DFES_RPRT_PASSED        4u
#define DFES_RPRT_SHADOW        5u
#define DFES_RPRT_FAILED        6u

/* the data state machine table does not need DFES_RPRT_NO
 * so it has DFES_RPRT_DATACFMD trigger at position 0 */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_CNV_RPRT_TO_DATA_TRIG(rprtTrig) ((rprtTrig)-1u)
#define DFES_DATA_NR_TRIGGER        6u


/** Layout of DFES_stOrdImdt:

15 14 13 12 11 10 9 8 7 6 5 4 3 2 1 0
|  |  |  |  |  |  | | | | | | | | |  \_ current interval: LDF, last result
|  |  |  |  |  |  | | | | | | | |  \___ current interval: failed result; does not require TST
|  |  |  |  |  |  | | | | | | |  \_____ current interval: passed result; requires TST
|  |  |  |  |  |  | | | | | |  \_______ current interval: shadow requested
|  |  |  |  |  |  | | | | |  \_________ preTransition interval: LDF, last result
|  |  |  |  |  |  | | | |  \___________ preTransition interval: failed result
|  |  |  |  |  |  | | |  \_____________ preTransition interval: passed result
|  |  |  |  |  |  | |  \_______________ preTransition interval: shadow requested
|  |  |  |  |  |  |  \_________________ transition: splits interval into preTransition and current
|  |  |  |  |  |   \___________________ initialization -  a new entry is requested
|  |  |  |  |   \______________________ centrally controlled clear request via DFES_stClearOrder [currently not used]
|  |  |  |   \_________________________ individual clear request
|  |  |   \____________________________ restore PDTC entry (set together with initialization flag)
|  |   \_______________________________ UNUSED
|   \__________________________________ UNUSED
 \_____________________________________ UNUSED
*/

#define DFES_ORD_CURR_INTL_POS          0u
#define DFES_ORD_PRETRAN_INTL_POS       4u
#define DFES_ORD_CURR2PRETRAN_OFFSET    (DFES_ORD_PRETRAN_INTL_POS - DFES_ORD_CURR_INTL_POS)

/* length is same for both intervals */
#define DFES_ORD_INTL_LEN           4u
#define DFES_ORD_INTL_EMPTY_VAL     (0x00)

/* mask for current interval */
#define DFES_ORD_INTL_RSLT_MSK      ((1u << DFES_ORD_INTL_LEN) - 1)

/* relative bits inside interval buffer
 * LDF - Last Debounced Fault state i.e. current error state */
#define DFES_ORD_INTL_LDF_POS       0u
#define DFES_ORD_INTL_LDF_MSK       \
        (1u << (DFES_ORD_INTL_LDF_POS))
/* DFC failed during (logical) sampling interval - cumulated over interval */
#define DFES_ORD_INTL_FAILD_POS     1u
#define DFES_ORD_INTL_FAILD_MSK     \
        (1u << (DFES_ORD_INTL_FAILD_POS))

/* DFC passed during (logical) sampling interval - cumulated over interval */
#define DFES_ORD_INTL_PASSD_POS     2u
#define DFES_ORD_INTL_PASSD_MSK     \
        (1u << (DFES_ORD_INTL_PASSD_POS))

/* DFC requested shadow entry during sampling interval - cumulated over interval */
#define DFES_ORD_INTL_SHDW_POS      3u
#define DFES_ORD_INTL_SHDW_MSK      \
        (1u << (DFES_ORD_INTL_SHDW_POS))

/*  the following bits 4..7 store the same information as 0..3 */

/* absolute bits */
/* bit indicating a transition (clear, cycle initialization...) */
#define DFES_ORD_TRAN_POS           8u
#define DFES_ORD_TRAN_MSK           \
        (1u << (DFES_ORD_TRAN_POS))

/* bit indicating a new entry (not a new cycle!) */
#define DFES_ORD_INIT_POS           9u
#define DFES_ORD_INIT_MSK           \
        (1u << (DFES_ORD_INIT_POS))

/* indicates a global clear request [currently only the global clear state & TRANS is used] */
#define DFES_ORD_CLR_CTRCLD_POS     10u
#define DFES_ORD_CLR_CTRCLD_MSK     \
        (1u << (DFES_ORD_CLR_CTRCLD_POS))

/* indicates a DFC specific clear request [reported via API] */
#define DFES_ORD_CLR_IND_POS        11u
#define DFES_ORD_CLR_IND_MSK        \
        (1u << (DFES_ORD_CLR_IND_POS))

/* stores a "restore PDTC entry from EEP" request; only used in power-up initializations
 * such that the order decoupling is not essential, but logical placed here...  */
#define DFES_ORD_RST_PDTC_POS       12u
#define DFES_ORD_RST_PDTC_MSK        \
        (1u << (DFES_ORD_RST_PDTC_POS))


#define DFES_ORD_INIT_VAL   (0x0000 | DFES_ORD_INIT_MSK)


/** Layout of DFES_stDataImdt, DFES_stDataImdtTrans:

8 7 6 5 4 3 2 1 0
| | | | | | |  \_ |
| | | | | |  \___ | data state 5 bit
| | | | |  \_____ |
| | | |  \_______ |
| | |  \_________ |
| | |
| |  \___________ | unused
|  \_____________ |
 \_______________ |
*/

#define DFES_DATA_POS          0u
#define DFES_DATA_LEN          5u
#define DFES_DATA_NR_STATES    22u

/* naming rule for environment data state machine
 * DFES_ST_DATA_state (state ~ corresponds to entry state)
 * ACTSEQ_job (job ~ action sequence for handler)
 */
#define DFES_ST_DATA_ERASED                     0u
/* 0x00 encodes erased data content e.g. at service state with legal history
 * but NOT the empty entry state! */
#define DFES_ST_DATA_ERASED_ACTSEQ_FRZ_ENV      1u
#define DFES_ST_DATA_FRZONLY                    2u
#define DFES_ST_DATA_FRZONLY_ACTSEQ_FRZ_ENV     3u
#define DFES_ST_DATA_SHADOW                     4u
#define DFES_ST_DATA_SHADOW_ACTSEQ_FRZ_ENV      5u
#define DFES_ST_DATA_SHADOWFRZ                  6u
#define DFES_ST_DATA_SHADOWFRZ_ACTSEQ_FRZ_ENV   7u
#define DFES_ST_DATA_SHADOWOK                   8u
#define DFES_ST_DATA_SHADOWOK_ACTSEQ_FRZ_ENV    9u
#define DFES_ST_DATA_SHADOWOKFRZ                10u
#define DFES_ST_DATA_SHADOWOKFRZ_ACTSEQ_FRZ_ENV 11u
/* data states above contribute to DFES_entrySt
 * data states below are overlaid by DFES_entrySt
 */
#define DFES_ST_DATA_OKENTRY                    12u
#define DFES_ST_DATA_OKENTRY_ACTSEQ_LCK         13u
#define DFES_ST_DATA_OKENTRY_ACTSEQ_LCK_ENV_LCK 14u
#define DFES_ST_DATA_OKENTRY_ACTSEQ_FRZ_ENV_LCK 15u
#define DFES_ST_DATA_OKENTRY_ACTSEQ_ENV_LCK     16u
#define DFES_ST_DATA_ERROR                      17u
#define DFES_ST_DATA_ERROR_ACTSEQ_LCK           18u
#define DFES_ST_DATA_ERROR_ACTSEQ_LCK_ENV_LCK   19u
#define DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK   20u
#define DFES_ST_DATA_ERROR_ACTSEQ_ENV_LCK       21u

/* init state of data machine */
#define DFES_ST_DATA_INIT_VAL       DFES_ST_DATA_ERASED

/* start state for alternative machine during transition */
#define DFES_ST_DATA_ALTV_STRT_VAL  DFES_ST_DATA_ERASED

/* bitcoded action triggers associated to some states */
#define DFES_DATA_ACTN_NONE     0x00
#define DFES_DATA_ACTN_LCKSTRT  0x01
#define DFES_DATA_ACTN_CPTRFRZ  0x02
#define DFES_DATA_ACTN_CPTRENV  0x04
#define DFES_DATA_ACTN_LCKEND   0x08


/**************************************************************************************************/
/******************* MDG1 entry priority **********************************************************/
/**************************************************************************************************/
/* dynamic priority layout */
/* Layout entry priority DFES_prioEntryImdt[]:

7 6 5 4 3 2 1 0
| | | | | | |  \_ reserved for priority penalty -1 (*)
| | | | | |  \___ \
| | | | |  \_____  \  ID - sorted according priority
| | | |  \_______  /
| | |  \_________ /
| |  \___________ unused
|  \_____________ | dynamic state priority mask OBD
 \_______________ | dynamic state priority mask PDTC


 (*) priority penalty -1 due to not initialized DFES_idxSequence[] (new not scanned entries have low priority!)
     Offset between priority levels must be at least 2, the first class priority level must be > 2
     (2 -1(penalty) =1 which is equal to DFES_PRIO_ENTRY_ERASED)
     Verbal conversion of tester visibility/priority "DFES_TstVisAndPrio" must start with >2
*/
/* values and prio masks for dynamic state priority part inside DFES_prioEntryImdt[] */
#define DFES_PRIO_CLS_MSK               (0x3F)  /* (0b00111111) static class priority part*/

#define DFES_PRIO_ENTRYST_SERVICE       (0x00)  /* (0b00000000) */
#define DFES_PRIO_ENTRYST_SERVICE_MSK   (DFES_PRIO_CLS_MSK | DFES_PRIO_ENTRYST_SERVICE)
/* clsPrio supporting dynamic state prio SERVICE has an offset of 0 in DFES_TstVisAndPrio computation */

#define DFES_PRIO_ENTRYST_OBD           (0x40)  /* (0b01000000) */
#define DFES_PRIO_ENTRYST_OBD_MSK       (DFES_PRIO_CLS_MSK | DFES_PRIO_ENTRYST_OBD)
#define DFES_PRIO_ENTRYST_PDTC          (0x80)  /* (0b10000000) */
#define DFES_PRIO_ENTRYST_PDTC_MSK      (DFES_PRIO_CLS_MSK | DFES_PRIO_ENTRYST_PDTC)
/* clsPrio supporting dynamic state prio OBD and PDTC has an offset of 192 (= 64+128) in DFES_TstVisAndPrio computation
 * ServiceHigh_MaxPrio supports dynamic state prio of OBD and PDTC to compete with those OBD entries
 * but must not illuminate MIL or become PDTC because it is not OBD tester visible */

/* absolute priority values for empty and erased entries */
#define DFES_PRIO_ENTRY_EMTPY   (0)
#define DFES_PRIO_ENTRY_ERASED  (1)


/******************************************************************************************************/
/**************** check state machine DFES_chkSt[]*****************************************************/
/* Mdg1 DFES_chkSt replaces Mx17 DFES_stChk functional; support of DFES_stChk is only legacy to Mx17! */

/** Layout of DFES_chkSt:

15 14 13 12 11 10 9 8 7 6 5 4 3 2 1 0
|  |  |  |  |  |  | | | | | | | | |  \_ current LDF (this operation cycle, all inputs)
|  |  |  |  |  |  | | | | | | | |  \___ failed this operation cycle
|  |  |  |  |  |  | | | | | | |  \_____ passed this operation cycle
|  |  |  |  |  |  | | | | | |  \_______ last reported LDF (ignores ResetAtIni, removed by clear)

|  |  |  |  |  |  | | | | |  \_________ failed this driving cycle
|  |  |  |  |  |  | | | |  \___________ passed this driving cycle
|  |  |  |  |  |  | | |  \_____________ failed during previous driving cycle
|  |  |  |  |  |  | |  \_______________ passed during previous driving cycle


|  |  |  |  |  |  |  \_________________ similar conditions reached this driving cycle
|  |  |  |  |  |   \___________________ FLC MIL counted this driving cycle
|  |  |  |  |   \______________________ FLC SVS counted this driving cycle
|  |  |  |   \_________________________ UNUSED

|  |  |   \____________________________ UNUSED
|  |   \_______________________________ UNUSED
|   \__________________________________ UNUSED
 \_____________________________________ DLC initialized in this cycle (don't decrement)
*/

/* new checkstate layout reuses bit masks from order definition (see DFES_stOrdImdt above)
 * (for speed up since bit fields can be shifted/cleared...)
 * Therefore checks about different bit positions added
 */

/* last accepted LDF (end of last reported interval) */
#define DFES_CYC_CURLDF_POS     0u
#define DFES_CYC_CURLDF_MSK     \
        (1u << (DFES_CYC_CURLDF_POS))

#if (DFES_ORD_INTL_LDF_POS != DFES_CYC_CURLDF_POS)
    #error >>>> current interval and checkstate bitpositions do not match!
#endif

/* any failed report during current operation cycle */
#define DFES_CYC_OPFAILD_POS    1u
#define DFES_CYC_OPFAILD_MSK    \
        (1u << (DFES_CYC_OPFAILD_POS))

#if (DFES_ORD_INTL_FAILD_POS != DFES_CYC_OPFAILD_POS)
    #error >>>> current interval and checkstate bitpositions do not match!
#endif

/* any passed reports during current operation cycle */
#define DFES_CYC_OPPASSD_POS    2u
#define DFES_CYC_OPPASSD_MSK    \
        (1u << (DFES_CYC_OPPASSD_POS))

#if (DFES_ORD_INTL_PASSD_POS != DFES_CYC_OPPASSD_POS)
    #error >>>> current interval and checkstate bitpositions do not match!
#endif

/* last reported LDF (ignores ResetAtIni, removed by clear) */
#define DFES_CYC_LSTREPLDF_POS     3u
#define DFES_CYC_LSTREPLDF_MSK     \
        (1u << (DFES_CYC_LSTREPLDF_POS))


/* shift distance from key-on cycle to driving cycle result collection */
#define DFES_CYC_OP2DRV_DIF      (3u)

/* any failed report during current driving cycle */
#define DFES_CYC_DRVFAILD_MSK   ((DFES_CYC_OPFAILD_MSK) << DFES_CYC_OP2DRV_DIF)
/* any passed reports during current key-on cycle */
#define DFES_CYC_DRVPASSD_MSK   ((DFES_CYC_OPPASSD_MSK) << DFES_CYC_OP2DRV_DIF)

/* shift distance from current driving cycle to previous driving cycle result */
#define DFES_CYC_CURDRV2LSTDRV_DIF   (2u)

/* shift distance from current key-on cycle to previous driving cycle */
#define DFES_CYC_CUROP2LSTDRV_DIF    (5u)

/* any failed report during previous driving cycle */
#define DFES_CYC_LSTDRVFAILD_MSK    ((DFES_CYC_OPFAILD_MSK) << DFES_CYC_CUROP2LSTDRV_DIF)
/* any passed reports during previous driving cycle */
#define DFES_CYC_LSTDRVPASSD_MSK    ((DFES_CYC_OPPASSD_MSK) << DFES_CYC_CUROP2LSTDRV_DIF)

/* similar conditions reached this driving cycle */
#define DFES_CYC_SIMCND_POS     8u
#define DFES_CYC_SIMCND_MSK     \
        (1u << (DFES_CYC_SIMCND_POS))

/* FLC MIL counted this driving cycle */
#define DFES_CYC_FLCMILCNT_POS     9u
#define DFES_CYC_FLCMILCNT_MSK     \
        (1u << (DFES_CYC_FLCMILCNT_POS))

/* FLC SVS counted this driving cycle */
#define DFES_CYC_FLCSVSCNT_POS     10u
#define DFES_CYC_FLCSVSCNT_MSK     \
        (1u << (DFES_CYC_FLCSVSCNT_POS))

/* DLC initialized this driving cycle (not to be decremented in this cycle) */
#define DFES_CYC_DLCINIT_POS       15u
#define DFES_CYC_DLCINIT_MSK       \
        (1u << (DFES_CYC_DLCINIT_POS))


/**************************************************************************************************/
/**************** check state machine DFES_stChk[]*************************************************/
/* DFES_stChk support is only legacy to Mx17! */

/** Layout of check state:

7 6 5 4 3 2 1 0
| | | | | | |  \_ |
| | | | | |  \___ | 4 Bit status variable for state machine
| | | | |  \_____ |
| | | |  \_______ |
| | |  \_________ | similar condition for HLC trigger come true
| |  \___________ | increment frequency counter
|  \_____________ | NVRAM bit for order buffer "Freeze frame stored"
 \_______________ | NVRAM bit for order buffer "Environment stored"
*/

/* state definitions */
#define DFES_ST_CHECK_OK_INI       0x00u
#define DFES_ST_CHECK_OK           0x01u
#define DFES_ST_CHECK_OK_HEALED    0x02u
#define DFES_ST_CHECK_OK_SET       0x03u

#define DFES_ST_CHECK_ERR_INI      0x04u
#define DFES_ST_CHECK_ERR          0x05u
#define DFES_ST_CHECK_ERR_DEB      0x06u
#define DFES_ST_CHECK_ERR_SET      0x07u

#define DFES_ST_CHECK_MAXNUM       0x07u
#define DFES_ST_CHECK_MSK          0x0Fu
#define DFES_ST_CHECK_POS          0x00u
#define DFES_ST_CHECK_LEN          0x04u


/**************************************************************************************************/
/**************** Counter state machines                        ***********************************/
/* Mdg1 does not use DFES_stCounters, support is only legacy to Mx17! */

/* states for the count state, used for both OBD and Manufacturer specific                        */
#define DFES_CNT_NONE                 0u
#define DFES_CNT_HLC_TRG              1u
#define DFES_CNT_HLC_ELAP             2u
#define DFES_CNT_FLC_CNT              3u
#define DFES_CNT_FLC_TIME             4u
#define DFES_CNT_HLC_TIME             5u
#define DFES_CNT_FULL_ST              7u

/* Position of states within the counter states byte */

/* OBD counters 3 bit */
#define DFES_ST_CNT_OBD_POS           0u
#define DFES_ST_CNT_OBD_LEN           3u

/* Manufacturer counters 3 bit */
#define DFES_ST_CNT_MANU_POS          4u
#define DFES_ST_CNT_MANU_LEN          3u

/* bit handling - EVENT-counting */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_FLCMIL_COUNTED(idx)    ((DFES_stCounters[idx] & DFES_CNT_FULL_ST) == DFES_CNT_FLC_CNT)
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_FLCSVS_COUNTED(idx)    (((DFES_stCounters[idx] >> DFES_ST_CNT_MANU_POS) & DFES_CNT_FULL_ST) == DFES_CNT_FLC_CNT)
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_FLCMIL_CT_DONE(idx)    ((DFES_stCounters[idx] & (~DFES_CNT_FULL_ST)) | DFES_CNT_FLC_CNT)
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_FLCSVS_CT_DONE(idx)    ((DFES_stCounters[idx] & (~(DFES_CNT_FULL_ST << DFES_ST_CNT_MANU_POS))) | (DFES_CNT_FLC_CNT << DFES_ST_CNT_MANU_POS))


/**************************************************************************************************/
/******************* MDG1 entry states definition DFES_entrySt[] **********************************/
/**************************************************************************************************/
/* DFES_entrySt[] values - matches verbal conversion in ASAP  */
#define DFES_ENTRYST_EMPTY      (0x00u)
#define DFES_ENTRYST_ERASED     (0x01u)
#define DFES_ENTRYST_PE_NON     (0x02u)
#define DFES_ENTRYST_PE_QLF     (0x03u)
#define DFES_ENTRYST_PE_OK      (0x04u)
#define DFES_ENTRYST_FRZONLY    (0x05u)
#define DFES_ENTRYST_P_FRZ_NON  (0x06u)
#define DFES_ENTRYST_P_FRZ_QLF  (0x07u)
#define DFES_ENTRYST_P_FRZ_OK   (0x08u)
#define DFES_ENTRYST_SHADOW     (0x09u)
#define DFES_ENTRYST_P_SHW_NON  (0x0Au)
#define DFES_ENTRYST_P_SHW_QLF  (0x0Bu)
#define DFES_ENTRYST_P_SHW_OK   (0x0Cu)
#define DFES_ENTRYST_SERVICE    (0x0Du)
#define DFES_ENTRYST_P_SERV_OK  (0x0Eu)
#define DFES_ENTRYST_SRV_SHW    (0x0Fu)
#define DFES_ENTRYST_PS_SHW_OK  (0x10u)
#define DFES_ENTRYST_SRV_FRZ    (0x11u)
#define DFES_ENTRYST_PS_FRZ_OK  (0x12u)
#define DFES_ENTRYST_PENDING    (0x13u)
#define DFES_ENTRYST_PP_NON     (0x14u)
#define DFES_ENTRYST_PP_QLF     (0x15u)
#define DFES_ENTRYST_PP_OK      (0x16u)
#define DFES_ENTRYST_C_MILON    (0x17u)
#define DFES_ENTRYST_PS_CONF    (0x18u)
#define DFES_ENTRYST_C_MHEAL    (0x19u)
#define DFES_ENTRYST_PS_HEAL    (0x1Au)
#define DFES_ENTRYST_C_PEND     (0x1Bu)
#define DFES_ENTRYST_C_MILOF    (0x1Cu)

/* entry encoding: OBD visibility (except service $0A) according entry state (independent from Cls)
 * used as comparison value (x < DFES_ENTRY_IS_ACTIVE)  - service states only */
#define DFES_ENTRY_IS_ACTIVE    (DFES_ENTRYST_PENDING)

#define DFES_ENTRYST_MAXNUM       29u // is equal to (0x1Cu)
#define DFES_ENTRYST_MSK          0x1Fu
#define DFES_ENTRYST_POS          0x00u
#define DFES_ENTRYST_LEN          0x05u

/* Dfes entry specific bits based on uint8 bases */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_SET_ENTRYST_PDTC_STRD(idxEntry) ((DFES_entryStPdtcStrd[((idxEntry) >> 3u)]) |= (uint8)(1 << ((idxEntry) & 0x7u)))
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_CLR_ENTRYST_PDTC_STRD(idxEntry) ((DFES_entryStPdtcStrd[((idxEntry) >> 3u)]) &=  (uint8)(~((uint)(1 << ((idxEntry) & 0x7u)))))
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_GET_ENTRYST_PDTC_STRD(idxEntry) (((DFES_entryStPdtcStrd[((idxEntry) >> 3u)]) >> ((idxEntry) & 0x7u)) & 0x01)


/* Property encoding of MDG1 entry states
 * collection of different, mostly bit encoded state properties merged in one table.
 * all bit masks / bitfields must not share common bits ...
 *
 *
 Layout of state properties DFES_stMacEntryPpty[]:

15 14 13 12 11 10 9 8 7 6 5 4 3 2 1 0
|  |  |  |  |  |  | | | | | | | | |  \_= \
|  |  |  |  |  |  | | | | | | | |  \___= /       DFES_DLC_FIELD_PROP_MSK       delete counter type per state
|  |  |  |  |  |  | | | | | | |  \_____ = 0x0004 DFES_DLC_DECR_PROP_MSK        execute DLC decrement
|  |  |  |  |  |  | | | | | |  \_______= \

|  |  |  |  |  |  | | | | |  \_________= /       DFES_VIS_FIELD_PROP_MSK       encoding for idxSequence reset ?? currently not used!
|  |  |  |  |  |  | | | |  \___________ = 0x0020 DFES_PROPENCODE_OBD_VIS_MSK   state in service 03 or 07 visible
|  |  |  |  |  |  | | |  \_____________ = 0x0040 DFES_PROPENCODE_LAMP_CNT_MSK  FLC*, HLC* valid (entering needs initialization)?? currently not used!
|  |  |  |  |  |  | |  \_______________ = UNUSED

|  |  |  |  |  |  |  \_________________ = 0x0100 DFES_PDTC_PROP_MSK            set if entry state PDTC visible (service 0A)
|  |  |  |  |  |   \___________________ = 0x0200 DFES_PDTC_QLF_PROP_MSK        set if minimum ration condition missing (PDTC erasing)
|  |  |  |  |   \______________________ = 0x0400 DFES_PENDING_MILOFF_PROP_MSK  set if entry state is a pending state with MIL off (used for common mil debouncing)
|  |  |  |   \_________________________ = UNUSED

|  |  |   \____________________________ = 0x1000 \
|  |   \_______________________________ = 0x2000  \                            (PDTC erase property of DFC)
|   \__________________________________ = 0x4000  / DFC_PDTC_PROP_FIELD        encoding in EEP buffer of PDTCs
 \_____________________________________ = 0x8000 /

 *
 * */

/*
 ***************************************************************************************************
 * Masks to extract information from the PDTC block
 *
 * The EEPROM PDTC block layout is as follows
 *
 * 15 14 13 12  11..0
 * |  |  |  |   |   \____
 * |  |  |  |    \_______  PDTC DFC index (Bit0 to Bit 11 i.e. 12 bits)

 * |  |  |   \___________  indicator for most recent driving cycle without a fault
 * |  |   \______________  indicator for minimum ratio driving cycle reached (qualified cycle)
 * |   \_________________  unused (previously in Mx17: Indicator that this entry is stored in EEPROM)
 *  \____________________  used for temporary marking in EEP shadow (entry already handled/found)
 *                          not used in stored EEP block
 *
 *
 ***************************************************************************************************
 */
#define DFES_PDTC_DFC_INDEX_MSK          0x0FFFu
#define DFES_PDTC_MOST_RECENT_OK_DC_MSK  0x1000u
#define DFES_PDTC_MINIMUM_RATIO_DC_MSK   0x2000u
#define DFES_PDTC_TEMPOR_MARKED_MSK      0x8000u

/**
 define to mark empty locations in the EEPROM block. Give the highest possible DFC index to empty
 entries. This marker is used to distinguish between call made from Re-init and from init (with
 canceled postdrive)
 */
#define DFC_EMPTY_PDTC_MARKER   0x0FFFu
#define DFC_PDTC_PROP_FIELD     0xF000u

/* creates DFES storing format for EEP (encoding PDTC format from entry stateDFES_entrySt[])   */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_EEPBUFFRMT(idxEntry)   (DFES_numDFC[idxEntry] | (DFES_stMacEntryPpty[DFES_entrySt[idxEntry]] & DFC_PDTC_PROP_FIELD))

/* Mark states which are pending MIL off states */
/* (Currently used for common MIL debouncing */
#define DFES_PENDING_MILOFF_PROP_MSK   (0x0400u)
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_IS_PENDING_MILOFF_ENTRY_ST(entrySt) ((uint16)(DFES_stMacEntryPpty[entrySt] & DFES_PENDING_MILOFF_PROP_MSK) > 0u)

#define DFES_PDTC_QLF_PROP_MSK      (0x0200u)
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_NEEDS_QLF_ST(entrySt)  (((uint16)(DFES_stMacEntryPpty[entrySt] & DFES_PDTC_QLF_PROP_MSK) > 0u))

#define DFES_PDTC_PROP_MSK          (0x0100u)
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_IS_PDTC_ENTRY_ST(entrySt)  ((uint16)(DFES_stMacEntryPpty[entrySt] & DFES_PDTC_PROP_MSK) > 0u)

/* returns true if entry is in state confirmed (service 03 visible) */
#define DFES_CONFIRMED_PROP_MSK     (0x0040u)
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_IS_CONF_ENTRY_ST(entrySt)   (((uint16)(DFES_stMacEntryPpty[entrySt] & DFES_CONFIRMED_PROP_MSK) > 0u))

/* Mark state which are OBD service 07 or 03 visible
 * Leaving service 3 || 7 visibility causes "downgrade" i.e. new data requests can be executed, since the
 * entry is no longer OBD tester visible (which would freeze the data)
 */
#define DFES_PROPENCODE_OBD_VIS_MSK     (0x0020u)
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_IS_OBD_3_7_VIS_ST(entrySt) ((uint16)(DFES_stMacEntryPpty[entrySt] & DFES_PROPENCODE_OBD_VIS_MSK) > 0u)

/* A more detailed assignment of OBD visibility levels is retained in property table but currently not used.
 * All usecases are mapped to OBD service 03, 07 visibility with DFES_PROPENCODE_OBD_VIS_MSK:
 *
 *  The following #defines can be deleted - if the usage in the [excel generated] property is also deleted!
*/
#define DFES_VIS_FIELD_PROP_MSK             (0x0018u)
#define DFES_ENCODE_VIS_SERV_NO_VAL         (0x0000u)
#define DFES_ENCODE_VIS_SERVICE_VAL         (0x0000u)
#define DFES_ENCODE_VIS_SERV_0A_VAL         (0x0008u)
#define DFES_ENCODE_VIS_SERV_07_VAL         (0x0010u)
#define DFES_ENCODE_VIS_SERV_03_VAL         (0x0018u)


/* Mark states with active DLC counter */
#define DFES_DLC_DECR_PROP_MSK              (0x0004u)
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_DLC_DECR_ST(entrySt)              (((uint16)(DFES_stMacEntryPpty[entrySt] & DFES_DLC_DECR_PROP_MSK) > 0u))

/* which DLC counter type is decremented in this state? reuse original encoding
 *   {DEL_TRIG_NONE | DEL_TRIG_CUST | DEL_TRIG_PEN | DEL_TRIG_OBD | DEL_IMMEDIATE}
 *    - bit 0 .. 2 are used for DLC trigger type
 * selection macros for relevant trigger type
 * stored in  DFES_stMacEntryPpty[] - accessed via
 * DFES_GET_DLC_ENTRYTYPE_ST(EntrySt)  */
#define DEL_TRIG_NONE           (0x0000)
#define DEL_TRIG_CUST           (0x0001)
#define DEL_TRIG_PEN            (0x0002)
#define DEL_TRIG_OBD            (0x0003)
#define DFES_DLC_FIELD_PROP_MSK (0x0003)
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_GET_DLC_ENTRYTYPE_ST(entrySt) ((uint16)(DFES_stMacEntryPpty[entrySt] & DFES_DLC_FIELD_PROP_MSK))


/* access macros for state transitions:  */

/* return closest entry state without PDTC property  */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_CLRPDTC_STATE(curEntrySt)        (DFES_stMacEntry2NoPdtc[curEntrySt])

/* return closest PDTC state from entered state     */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_NXTPDTC_STATE(curEntrySt)        (DFES_stMacEntry2Pdtc[curEntrySt])

/* next state if FLC == 0 */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_ENTRY_TRANS_CONF(curEntrySt)     (DFES_stMacEntry2Cfmd[curEntrySt])

/* next state if faulty (independent from trigger) */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_ENTRY_TRANS_PEND(curEntrySt)     (DFES_stMacEntry2Dfct[curEntrySt])

/* next state if HLC == 0*/
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_ENTRY_TRANS_MOFF(curEntrySt)     (DFES_stMacEntry2MilOff[curEntrySt])

/* next state if healed (including trigger and similar conditions)
 * should be functional already handled by DFES_ENTRY_TRANS_MOFF() !  */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_ENTRY_TRANS_HEAL(curEntrySt)     (DFES_stMacEntry2Heal[curEntrySt])

/* next state if healed (excluding trigger and similar conditions) - for PDTC */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_ENTRY_TRANS_HPDTC(curEntrySt)    (DFES_stMacEntry2HealPdtc[curEntrySt])

/* next state if DLC == 0  (special case: confirmed-pending --> pending) */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_ENTRY_SELF_ERASED(curEntrySt)    (DFES_stMacEntry2SelfErased[curEntrySt])

/* next state if tester delete requested (ClearAllAndInit clears directly!) */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_ENTRY_TSTR_ERASED(curEntrySt)    (DFES_stMacEntry2TstrErased[curEntrySt])

/* PDTC qualification transition - in case of qualified DCY */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_ENTRY_PDTC_QUALIF(curEntrySt)    (DFES_stMacEntry2PdtcQualify[curEntrySt])

/* PDTC qualification transition - in case of ok-tested DCY
 * compare to  DFES_ENTRY_TRANS_HPDTC()  macro - same table used  */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_ENTRY_PDTC_OKTST(curEntrySt)     (DFES_stMacEntry2HealPdtc[curEntrySt])

/* based on data state the entry could get erased (merge of data state) */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_ENTRY_DAT_ERASED(curEntrySt)     (DFES_stMacEntry2DatErased[curEntrySt])

/* based on data state the entry should be in shadow state (merge of data state) */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_ENTRY_DAT_SHADOW(curEntrySt)     (DFES_stMacEntry2DatShw[curEntrySt])

/* based on data state the entry should be in freezeframe state (merge of data state) */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_ENTRY_DAT_FRZFRM(curEntrySt)     (DFES_stMacEntry2DatFrz[curEntrySt])


/**************************************************************************************************/
/*******************   entry states definition DFES_stEntry[]  ************************************/
/* Mdg1 DFES_entrySt replaces Mx17 DFES_stEntry support is only legacy to Mx17! */
/* Layout of entry state:

7 6 5 4 3 2 1 0
| | | | | | |  \_ |
| | | | | |  \___ | 4 Bit status variable for entry state machine
| | | | |  \_____ |
| | | |  \_______ |
| | | |
| | |  \_________ | DFES_ST_ENTRY_DELAYED_DEL  [Entry is marked as delayed delete],
| | |                                            no longer supported - always 0
| | \____________ | DFES_ST_ENTRY_PDTC         Entry marked as Permanent DTC, special OBD handling
| |                                            with a high priority
|  \_____________ | DFES_ST_ENTRY_PDTC_STRD    Entry is marked as Permanent DTC and stored in ENVRAM
|                                              successfully
 \_______________ | SVS status
*/
/* state definitions */
#define DFES_ST_ENTRY_PRIV_EMPTY      0u    /* unused empty entry                                 */
#define DFES_ST_ENTRY_PRIV_HISTORY    1u    /* entry deleted, but not overwritten up to now       */
#define DFES_ST_ENTRY_PRIV_TEMP       2u    /* entry only initialized by scan process             */
#define DFES_ST_ENTRY_PRIV_ALLOC_FRZ  3u    /* entry contains only freeze frame up to now         */
#define DFES_ST_ENTRY_MAN_ERR         4u    /* Error manufacturer specific                        */
#define DFES_ST_ENTRY_MAN_OK_DEB      5u    /* Ok manufacturer specific debounced                 */
#define DFES_ST_ENTRY_MAN_ERR_DEB     6u    /* Error manufacturer specific debounced              */
#define DFES_ST_ENTRY_MAN_ERR_LEG     7u    /* Error manufacturer specific with legal history     */
#define DFES_ST_ENTRY_MAN_OK_LEG      8u    /* Ok manufacturer specific with legal history        */
#define DFES_ST_ENTRY_MAN_OK          9u    /* Ok manufacturer specific never complete debounced  */
#define DFES_ST_ENTRY_LEG_PEN        10u    /* Legacy pending error                               */
#define DFES_ST_ENTRY_LEG_CONF       11u    /* Legacy confirmed error                             */
#define DFES_ST_ENTRY_LEG_CONF_PEN   12u    /* Legacy reconfirmation of aging error               */
#define DFES_ST_ENTRY_LEG_CONF_HEAL  13u    /* Legacy healing confirmed error                     */
#define DFES_ST_ENTRY_LEG_CONF_AGE   14u    /* Legacy confirmed error aging                       */

#define DFES_ST_ENTRY_MAXNUM       14u
#define DFES_ST_ENTRY_MSK          0x0Fu
#define DFES_ST_ENTRY_POS          0x00u
#define DFES_ST_ENTRY_LEN          0x04u

/* Entry is marked as delayed delete, special delete handling to confirm delete request
   by one healing event (functional replaced by PDTC - legacy only)
   bit/mask  0x10u currently not used*/

/* Entry is marked as Permanent DTC, fault entry is commanding MIL On */
#define DFES_ST_ENTRY_PDTC         0x20u
/* Entry is marked as Permanent DTC and stored in ENVRAM successfully */
#define DFES_ST_ENTRY_PDTC_STRD    0x40u

/* one bit of entry state byte is used as 1 bit svs state machine */
#define DFES_ST_ENTRY_SVS_POS      7u

/* Entry is marked as Permanent DTC, MIL On and stored in ENVRAM successfully */
#define DFES_ST_ENTRY_PDTC_MILON_STRD    0x60u


/**************************************************************************************************/
/**************** delete of DFES                          *****************************************/
/**************************************************************************************************/

/* bit coding at DFES_RdBuf.LstClrOrdEEPDltCnt_u8 : */
#define DFES_EEP_WR_CNT_MSK         (0x03u) /* 2 bit counter */
#define DFES_CLR_ALL_BIT_MSK        (0x04u)
#define DFES_CLR_ALLINI_BIT_MSK     (0x08u)

/* order buffer empty state */
#define DFES_CLEAR_IDLE  0u
/* clear all visible */
#define DFES_CLEAR_ALL   0xFFFFu
/* clear by DFC list */
#define DFES_CLEAR_LIST  0xFFFEu
/* clear all and initialize error memory */
#define DFES_CLEAR_ALL_INIT 0xFFFDu
/* clear by DFC list and DTCGroup */
#define DFES_CLEAR_LIST_DTCGROUP  0xFFFCu
/* clear by DFC list and DTCOrigin */
#define DFES_CLEAR_LIST_DTCORIGIN  0xFFFBu

/**************************************************************************************************/
/**************** Bit mask to clear DFES_OutState         *****************************************/
/**************************************************************************************************/

/* Filter for DFES_OutTester[] to hide OBD relevance for filtered entries             */
#define NON_OBDVISIBLE      (~( DFES_ST_DIA_OUT_OBDPENDING      \
                               |DFES_ST_DIA_OUT_OBD_LOW         \
                               |DFES_ST_DIA_OUT_OBD_HIGH        \
                               |DFES_ST_DIA_OUT_OBD_HIGHPLUS ))
/* mask for extended filtering - still visible via service (invisible for scan tool)  */
#define EXTD_FLTR_SRVC      (DFES_TCSORT_MSK)

/**************************************************************************************************/
/**************** Encoding of clearROETrig (DFES_HandleClearReq) **********************************/
/**************************************************************************************************/
/* This output value of DFES_HandleClearReq shall control the ROE triggering at the end of        */
/* scan order for fcm-clear related ROEs.                                                         */
/* 7 6 5 4 3 2 1 0
   | | | | | | | \_  DFC of the entry was cleared (the entry might still be present)
   | | | | | | \___  Entry was cleared (this always includes the DFC clear)
   | | | | | \_____  \
   | | | | \_______  |
   | | | \_________  | Not used currently
   | | \___________  |
   | \_____________  |
   \_______________  /
*/
#define DFES_CLEAR_ROE_DFC_POS    0u
#define DFES_CLEAR_ROE_DFC_MSK    (1u << (DFES_CLEAR_ROE_DFC_POS))

#define DFES_CLEAR_ROE_ENTRY_POS  1u
#define DFES_CLEAR_ROE_ENTRY_MSK  (1u << (DFES_CLEAR_ROE_ENTRY_POS))


/**************************************************************************************************/
/**************** priority and visibility calibration Bits*****************************************/
/**************************************************************************************************/
/* Bits located within DFES_GetPrio
 * These bits are no longer used since the priority calibration does not contain
 * the visibility encoding but only IDs in a range - the values must be computed
 * from the ID by using a table ...

#define DFES_CAL_PRIO_HI_LO            0x02
#define DFES_CAL_PRIO_HIPLUS           0x04
#define DFES_CAL_PRIO_SERVICE          0x08
#define DFES_CAL_PRIO_OBD              0x10

   Position of the ID field is defined by the following #defines
 */
#define DFES_CAL_PRIO_HI_LO_POS        1
#define DFES_CAL_PRIO_RELEVANT_LEN     4


/**************************************************************************************************/
/**************** DFES status control settings ****************************************************/
/**************************************************************************************************/
/* Layout of control settings DFES_stCtlSetting:

7 6 5 4 3 2 1 0
| | | | | | |  \_ error memory locked due to diagnostic service $85 ControlDTCSetting
| | | | | |  \___ locked during NVRAM storage in postdrive
| | | | |  \_____
| | | |  \_______
| | |  \_________
| |  \___________
|  \_____________
 \_______________
*/


/* variable DFES_stCtlSetting */
#define DFES_CTLSET_TESTER_POS      0u
#define DFES_CTLSET_NVRAM_POS       1u


/* variable DFES_stDTCRecUpdt */
#define DFES_DTC_REC_UPDT_POS 0u

/**************************************************************************************************/
/**************** DFES aging counter  *************************************************************/
/**************************************************************************************************/
/* counter increment types */
#define DFES_AGING_COUNTER_TDCWOE  1u   /* tested driving cycles without error */
#define DFES_AGING_COUNTER_DELTRG  2u   /* delete counter increment            */

/**************************************************************************************************/
/**************** DFES Failure Record counter  ****************************************************/
/**************************************************************************************************/
/* Maximum counter value */
#define DFES_FAIL_REC_CNTR_MAX  0xFFu

/**************************************************************************************************/
/************ similar conditions support  ********************************************************/
/**************************************************************************************************/
/* signal and byte positions of similar conditions within freeze frame
-> DFES_xAsgnFrzFrSig_CA and DFES_FrzFrVal */
/* for runtime optimised access it is necessary to fix the position of the PIDs 04h,05h and 0Ch in
   the freeze frame */
#define DFES_POS_FF_PID04   0u   /* PID 04 calculated load value      (1 byte) */
#define DFES_POS_FF_PID05   1u   /* PID 05 engine coolant temperature (1 byte) */
#define DFES_POS_FF_PID0C   2u   /* PID 0C engine speed               (2 byte) */
#define DFES_POS_FF_PID9F   3u   /* PID 0F Fuel System Percentage Use (8 byte) */
#define DFES_VAL_FF_PID9F   4u   /* PID 0F fuel system percentage use position */
#define DFES_PID9F_ARR_SIZE 9u   /*size of the array used for computation of PID9F*/
/* for the calculation of threshold values for PID 9F and for runtime optimization*/
#define DFES_POS_PID9Fh_1   1u
#define DFES_POS_PID9Fh_2   2u
#define DFES_POS_PID9Fh_3   3u
#define DFES_POS_PID9Fh_4   4u
#define DFES_POS_PID9Fh_5   5u
#define DFES_POS_PID9Fh_6   6u
#define DFES_POS_PID9Fh_7   7u
#define DFES_POS_PID9Fh_8   8u

#define DFES_POS_FF_PID03_A   3u   /* PID 03 Status of Lambda control ByteA */
#define DFES_POS_FF_PID03_B   4u   /* PID 03 Status of Lambda control ByteB */
/**************************************************************************************************/
/************ internal monitoring support  ********************************************************/
/**************************************************************************************************/

/*
 all event id are declared here
 Since bit wise filtering is possible the encoding is essential
 the naming convention:
    DFES_<event_name>_<object_name>_<parameter_encoding>

 any change must leads to changes in verbal conversion formula -> pavast
 dfes_pavast includes the matching verbal conversion
 the leading nibble is used for categories.

*/
/* events concerning DFES entry assignment */
#define DFES_DBLENTRY_DFC_LINE        0x0101u /* another entry with same DFC number is present */
#define DFES_MISMEM_DFC_LINE          0x0102u /* missing MEM flag in DFC state */
#define DFES_MEMNOENTR_DFC_LINE       0x0104u /* MEM flag set although no entry exists */

/* events concerning calibration changes */
#define DFES_MXLMPCNT_DFC_LINE        0x0201u /* HLC or FLC exceeds calibration, entry removed */
#define DFES_MXDELCNTS_DFC_LINE       0x0202u /* service DLC exceeds calibration, entry removed */
#define DFES_MXDELCNTP_DFC_LINE       0x0204u /* pending DLC exceeds calibration, entry removed */
#define DFES_MXDELCNTO_DFC_LINE       0x0208u /* debounced DLC exceeds calibration, entry removed */

/* events concerning LDF state */
#define DFES_DEFMISLDFORD_DFC_LINE    0x0401u /* mismatch DFC_st.LDF versus DFES_stOrdImdt.LDF */
#define DFES_DEBOKMISS_DFC_STATE      0x0402u /* LDF set although FL<8 and DL==0 */
#define DFES_DEBDEFMISS_DFC_STATE     0x0404u /* LDF not set although FL>=8 and DL==15 */
#define DFES_RETRYENTRY_DFC_STATE     0x0408u /* entry missing although DFC is defect */

/* events concerning EEP interfaces state */
#define DFES_EEPBUF_OVF               0x0801u /* EEP write request was rejected due to request queue overflow */
#define DFES_EEPRD_FAIL               0x0802u /* EEP block read during initialization failed   */
#define DFES_EEPRD_NOSUCSS            0x0803u /* EEP block read during initialization no success   */

/* events concerning order processing */
#define DFES_ORD_EMPTPRIO             0x1001u /* priority of empty entry too high   */
#define DFES_SCANORD_OVERRUN          0x1002u /* scanning too slow for 200ms time trigger */

/* events concerning configuration problems detection */
#define DSM_MISSING_FID_DIUMPR        0x2001u /* FID number not IUMPR relevant */

/* DTR events */
#define DTR_INVALID_LIMIT             0x4001u /* only one limit provided, which is physical
                                                 senseless so maybe service $05 values      */
/* multicore collisions */
/*                                    0x8001u  is free for use */
#define DSM_ROLLBACK_LIMIT            0x8002u /* DSM dropped a report event due to rollback limit */
/* counting of active inhibit updates  */
#define DSM_INHACT_NEG                0x8011u /* attempt counting inhibit active count below 0 (negative) */
#define DSM_INHACT_OVR                0x8012u /* new inhibit active counter not empty (still used) */

/*
 MISRA problem! - force using function to do the type conversion?
 */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFES_MON(A,B,C)       DFES_MonitoringEntry((uint16) (A), (uint16) (B), (uint16) (C)  )


/*
 ***************************************************************************************************
 * Bit Masks for DTC information
 ***************************************************************************************************
 */

/* test failed */
#define DSM_ST_TF_MSK \
        (1u << (DSM_ST_CHECKMEM_TF_POS))

/* test failed this monitoring cycle */
#define DSM_ST_TFTMC_MSK \
        (1u << (DSM_ST_CHECKMEM_TFTMC_POS))

/* pending DTC */
#define DSM_ST_PDTC_MSK \
        (1u << (DSM_ST_CHECKMEM_PDTC_POS))

/* confirmed DTC */
#define DSM_ST_CDTC_MSK \
        (1u << (DSM_ST_CHECKMEM_CDTC_POS))

/* test not completed since last clear  */
#define DSM_ST_TNCSLC_MSK \
        (1u << (DSM_ST_CHECKMEM_TNCSLC_POS))

/* test failed since last clear */
#define DSM_ST_TFSLC_MSK \
        (1u << (DSM_ST_CHECKMEM_TFSLC_POS))

/* test not completed this monitoring cycle */
#define DSM_ST_TNCTMC_MSK \
        (1u << (DSM_ST_CHECKMEM_TNCTMC_POS))

/* warningIndicatorRequested */
#define DSM_ST_WIR_MSK \
        (1u << (DSM_ST_CHECKMEM_WIR_POS))

/* test Not Passed Since Current PowerUp */
#define DSM_ST_TNPSCPU_MSK \
        (1u << (DSM_ST_CHECKMEM_TNPSCPU_POS))

/* test Not Passed Since DTC Cleared */
#define DSM_ST_TNPSDTCC_MSK \
        (1u << (DSM_ST_CHECKMEM_TNPSDTCC_POS))



/* Masks for the passing parameter of DINH_UdtDFESInh() */
/* Entry is currently in stable state MIL debounced according DFES_stEntry[] (no healing included )*/
#define DFES_STINH_ENTRY_DEBOUNCED_MSK  0x01u
/* Entry is currently in state "faulty" according DFES_stChk[] */
#define DFES_STINH_CHK_FLT_MSK          0x02u
/* same information is encoded in DINH_UdtDFESInh() - decoded by DINH (defined by DINH) */


/**************************************************************************************************/
/**************************************** doFlcCnt ************************************************/
/**************************************************************************************************/
/* Layout of doFlcCnt:

7 6 5 4 3 2 1 0
| | | | | | |  \_ Do FLC MIL counting
| | | | | |  \___ DO FLC SVS counting
| | | | |  \_____
| | | |  \_______
| | |  \_________
| |  \___________
|  \_____________
 \_______________
*/

/* Masks for performing the FLC counting(MIL/SVS) */
#define DFES_CNT_MIL_MSK                0x01u
#define DFES_CNT_SVS_MSK                0x02u


/**************************************************************************************************/
/************ Access macros for variables  ********************************************************/
/**************************************************************************************************/

/**
 Access macro for fault check number
 */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define numChk(idx)      (DFES_numDFC[idx])


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/* handshake between unlocked and locked parts of DFES reporting */
typedef struct
{
    uint16 keepOrdMsk; // to update DFES_stOrdImdt, derived from stResTrig
    uint16 setOrdMsk;  // to update DFES_stOrdImdt, derived from stResTrig
    uint8 stResTrig;   // to push data state
    uint8 newEntryPrio;
    uint8 idxSuggEntry;// search dfc's entry without lock to speed up search within lock
    bool  allwNewEntry;
} DFES_stPrepRprtType;


/* handshake between TCSORT(cooperative central actor) copy request
 * and DFES_Proc_Data copy processing */
typedef struct
{
    uint16 srcDfc;
    uint16 tarDfc;
    uint8  srcEntry;
    uint8  tarEntry;
    /* lock free serialization protocol using request and acknowledge counters,
     * supports one producing and another consuming actor */
    uint8  reqCntr;
    uint8  ackCntr;
} DFES_stCopyFrzDataType;


/* handshake between DFES_Proc_Data similar condition environment data sampling
 * and evaluation at cooperative central actor */
typedef struct
{
    uint16  engineSpeedP0C;
    #if DFES_ACTVSIMRCDNPID03_SC == 1
    uint8 lamdaControlP03A;
    uint8 lamdaControlP03B;
    #endif
    uint8   loadCondP04;
    uint8   coolTempP05;
	#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
	uint8   fuelSysP9F[DFES_PID9F_ARR_SIZE];
	#endif
} DFES_dataEnvSimrCdnType;
/* Could we rely on atomic read / write of DFES_DataEnvSimrCdnType because it is 32 bit?
 * -->No we cannot! Debugger analysis has shown:
 * One instruction writes (uint16 engineSpeedP0C)
 * Another instruction writes (uint8 loadCondP04 +  uint8 coolTempP05)
 * We do not want to replace the struct by a manually assembled uint32 variable.
 * We could remove the lock and accept that
 * (uint16 engineSpeedP0C) and (uint8 loadCondP04 +  uint8 coolTempP05) differ by one sampling interval */
#define DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_START() DSM_LCK_START()
#define DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_END() DSM_LCK_END()


/* Type definition for the DTC type */
typedef const uint16 * DTC_Type;

/*
 ***************************************************************************************************
 * configuration constant Prototypes
 ***************************************************************************************************
 */
 __PRAGMA_USE__dsm__1_5ms__constant__x16__START
extern const uint16 DFES_numSizeEnvBlks;
extern const uint16 DFES_numSumTotFrzFrRAM;
__PRAGMA_USE__dsm__1_5ms__constant__x16__END

 __PRAGMA_USE__dsm__1_5ms__constant__x8__START
extern const uint8 DFES_numEntries;
extern const uint8 DFES_numSizeFrzFr;
extern const uint8 DFES_numSizeExtdFrzFr;
extern const uint8 DFES_numSizeEnv;
extern const uint8 DFES_numEnvBlk;
extern const uint8 DFES_numSizeEnvRAM;
extern const uint8 DFES_numSizeFrzFrRAM;
extern const uint8 DFES_numSizeExtdFrzFrRAM;
__PRAGMA_USE__dsm__1_5ms__constant__x8__END

__PRAGMA_USE__dsm__1_5ms__constant__arr8__START
extern const uint8 DFES_xStPrio[];
extern const uint8 DFES_stMacData[];
__PRAGMA_USE__dsm__1_5ms__constant__arr8__END

__PRAGMA_USE__dsm__50ms_1s__constant__arr8__START
extern const uint8 DFES_stMacEntry2NoPdtc[];
extern const uint8 DFES_stMacEntry2Pdtc[];
extern const uint8 DFES_stMacEntry2Cfmd[];
extern const uint8 DFES_stMacEntry2Dfct[];
extern const uint8 DFES_stMacEntry2MilOff[];
extern const uint8 DFES_stMacEntry2Heal[];
extern const uint8 DFES_stMacEntry2HealPdtc[];
extern const uint8 DFES_stMacEntry2SelfErased[];
extern const uint8 DFES_stMacEntry2TstrErased[];
extern const uint8 DFES_stMacEntry2PdtcQualify[];
extern const uint8 DFES_stMacEntry2DatErased[];
extern const uint8 DFES_stMacEntry2DatShw[];
extern const uint8 DFES_stMacEntry2DatFrz[];

extern const uint8 DFES_cnvDataStToAct[];

extern const uint8 DFES_PrioToVis[];
__PRAGMA_USE__dsm__50ms_1s__constant__arr8__END

__PRAGMA_USE__dsm__50ms_1s__constant__arr16__START
extern const uint16 DFES_stMacEntryPpty[];
extern const uint16 DSM_StateToDiaOut[];
__PRAGMA_USE__dsm__50ms_1s__constant__arr16__END


/*
 ***************************************************************************************************
 * Variable Prototypes
 ***************************************************************************************************
 */

/*************************************************************************************************
 * immediate updated DFES order data, naming convention DFES_*Imdt
 * access is always lock protected, all elements build one consistent group
 *************************************************************************************************
 */
MEMLAY_USE_ENVRAM(extern uint16, DFES_numDFCImdt[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_prioEntryImdt[]);
MEMLAY_USE_ENVRAM(extern uint16, DFES_stOrdImdt[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_stDataImdt[]);
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
extern uint8 DFES_stDataImdtTrans[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END


__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
extern uint8 DFES_stCtlSetting;
extern uint8 DFES_stDTCRecUpdt;
extern uint8 DFES_stDTCStorage;
extern uint8 DFES_ctEntryUsed;

__PRAGMA_USE__dsm__1_5ms__RAM__x8__END


MEMLAY_USE_PROTRAM(extern uint16, DFES_stClearOrder);
MEMLAY_USE_PROTRAM(extern uint16, DFES_mskClrClsVis);
MEMLAY_USE_PROTRAM(extern uint16, DFES_mskClrStVis);
MEMLAY_USE_PROTRAM(extern uint16, DFES_ClrDFCList[]);
MEMLAY_USE_PROTRAM(extern uint8,  DFES_ClrListCnt);


/*************************************************************************************************
 * serial updated DFES data
 * the order processing at DSM data actor accesses those data
 *************************************************************************************************
 */
MEMLAY_USE_ENVRAM(extern uint8,  DFES_ctFrq[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_FrzFrVal[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_EnvBlock[]);


/*************************************************************************************************
 * serial updated DFES data
 * the order processing at DSM central actor accesses those data
 *************************************************************************************************
 */
MEMLAY_USE_ENVRAM(extern uint16, DFES_chkSt[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_entrySt[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_stChk[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_stCounters[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_ctDef[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_ctOk[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_ctManuDef[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_ctManuOk[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_ctDel[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_ctFail[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_ctPass[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_ctNoTst[]);
MEMLAY_USE_ENVRAM(extern uint16, DFES_numDFCAck[]);
MEMLAY_USE_ENVRAM(extern uint8,  DFES_stInh[]);

MEMLAY_USE_PROTRAM(extern uint8, DFES_entryStPdtcStrd[]);

__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
extern uint8  DFES_OutLamps[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
extern uint16  DFES_StateVisibility[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
extern uint8 DFES_ctPDTC;
extern uint8 DFES_xAsgnEnvAllDataSize;
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END


MEMLAY_USE_ENVRAM (extern uint8,  DFES_idxSequence[]);
MEMLAY_USE_ENVRAM (extern uint8,  DFES_faultSeq[]);

MEMLAY_USE_ENVRAM(extern uint8,  DFES_ctAging[]);

MEMLAY_USE_ENVRAM(extern uint8 , DFES_MonPtr);
MEMLAY_USE_ENVRAM(extern uint16, DFES_MonEvnt[]);
MEMLAY_USE_ENVRAM(extern uint16, DFES_MonObjt[]);
MEMLAY_USE_ENVRAM(extern uint16, DFES_MonParm[]);

MEMLAY_USE_PROTRAM (extern bool, DSM_stProtdRamVld);

/* Support of delete demand via diagnostic interface */
MEMLAY_USE_ENVRAM(extern uint8, DFES_ENVRAMDltCnt);

/* DAMOS bit / bitbase handling is not used because some bits are written from multiple rasters
 * during 10ms ReInit, by calls of SYC etc */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
extern bool  DFES_fcmTimeTrg;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
extern bool DFES_PDTCStore;    /* PDTC storage indication bit from the Postdrive handling   */
extern bool DFES_stPrgEvt;     /* indication bit for programming event */
extern bool DFES_stECUExch;    /* indication bit for ECU exchange */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END


/* Support for extended filtering  */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
extern uint8 DFES_stExtdFltr;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
extern uint8 DFES_stFltr[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END


__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* biggest member of struct decides the pragma */
extern DFES_dataEnvSimrCdnType DFES_dataEnvSimrCdn;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END

/*
 ***************************************************************************************************
 * DGS Extern Function Declaration
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
extern void Ext_ActivateDsmClearTask(void);
extern bool Ext_StatusDSMClearActive(void);
__PRAGMA_USE__CODE__dsm__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_Proc_Ini( void );

void DFES_ReInit(void);

void DFES_Proc_Orders(void);

uint DFES_GetInvDelCnt(uint idxFES);

uint DFES_ConvChkNum2Idx( uint numCheck );

void DFES_CopyIntEntryToStEntryType2( uint      idxDFES
                                     , DFES_stEntryType2 * stEntry);

void DFES_MonitoringEntry (uint16 EventId, uint16 ObjId, uint16 Param);
void DFES_DltDemMnmt(void);
void DFES_StrDltCnt(void);


uint DFES_GetEnv(    uint8  *adBuffer
                           ,const uint16 *adSigNumbers
                           ,uint valSizeSig
                           ,uint valSizeRAM);
uint DFES_GetEnvDid( uint8   *adBuffer
                           ,const uint16 *adDidNumbers
                           ,uint valSizeDid
                           ,uint valSizeRAM);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFES_ScanOutState( void );
uint DFES_GetOutState (uint idxFES);
uint Get_TesterOutState(uint numClass, uint stEntry);
void DFES_IniOutState(void);
bool DFES_GetNxtInhbRlv(uint16* idxLine, uint16* idxDFC, uint32* stInh);
void DFES_HandleInhOnChng(uint8 idxLine);
void DFES_100ms( void );
void DFES_AuxBackgroundProc(void);
void DFES_MonitorDFES( void );
void DFES_MonitorDFC( void );

void DFES_ActvClrTsk(void);
bool DFES_IsClrTskActv(void);
bool DFES_DFCClrListEntry(uint numDFC);

void DFES_ClrAgingCtr(uint idxFES);
void DFES_IncAgingCtr(uint idxFES);
uint8 DFES_GetAgingCtr(uint idxFES);

__PRAGMA_USE__CODE__dsm__LowSpeed__END


__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_ExtdFlt_Proc(void);
DTC_Type DFES_GetDTC(uint table);

uint DFES_GetSvcEnvDatLen( uint16 const  SigIdAr[]
                           , uint        idxLookUp
                           , uint        length);

uint DFES_GetSvcEnvDatLenDid(uint16 const   DidAr[],
                             uint           idxLookUp,
                             uint           length);

uint8 DFES_GetPrioDfcEntrySt(uint16 numCheck, uint8 stEntry);

void DFES_Proc_Data(void);
bool DFES_IsObdFrzFrmAvl(uint8 idxEntry);
bool DFES_IsPndDataAct(uint8 currStData);
uint8 DFES_GetEntryStFromData(uint8 currStData, uint8 curEntrySt);
void DFES_SetCopyFrzDataReq(uint8 srcEntry, uint16 srcDfc, uint8 tarEntry, uint16 tarDfc);

bool DFES_IsSimrCnd(uint8 idxEntry);

void DFES_ScanOrder(uint8 idxEntry, uint8 stTimeTrg, uint8 stCenInit);

void DFES_UpdtEntryDiagRes(  uint8  idxEntry,
                             uint8  stTimeTrg,
                             uint8  prevStEntry,
                             uint16 curDfcId,
                             uint16 curOrder);

void DFES_PdtcWrite(void);
void DFES_PdtcRead(void);

void DFES_SetTimeAllEntriesReq(void);
void DFES_SetScanAllEntriesReq(void);
bool DFES_IsScanAllEntriesReqFinshd(void);

uint8 DFES_InitSyncEntrySt(uint8  idxEntry,
                           uint8  curDataReqSt,
                           uint16 curDfcId,
                           uint16 curOrder);
void DFES_InitNewEntry(uint8 idxEntry, uint16 numDfc);

void DFES_InitDlc(uint8 idxEntry, uint8 numClass);

uint8 DFES_GetMx17stChk(uint8 idxEntry);
uint8 DFES_GetMx17stEntry(uint8 idxEntry);


/* internal functions dealing with sequence numbers (preserving event sequence)
 * handling  DFES_idxSequence[] and optional DFES_faultSeq[]                   */
void DFES_SeqInsertNew  (uint8* seqArray, uint8 idxEntry);
void DFES_SeqInvalidate (uint8* seqArray, uint8 idxEntry);
void DFES_SeqTryCompress(uint8* seqArray, uint8 idxEntry);
void DFES_SeqMonMax     (uint8* seqArray);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


__PRAGMA_USE__CODE__dsm__HighSpeed__START
void DFES_ClearDfcSerialized(uint16 numDfc);
__PRAGMA_USE__CODE__dsm__HighSpeed__END

#endif
