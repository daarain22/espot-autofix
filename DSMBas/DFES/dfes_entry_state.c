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
 *              DSM - fault code memory (fcm) State machine for entry status
 *
 * \scope       INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"           /* Project definitions                                            */
#include "dfes_inf.h"


/*
 *************************************************************************************************
 * Constants
 *************************************************************************************************
 */

/**
 ***************************************************************************************************
 Definition of the entry state machine as tables with constant definitions
 */

/* Priority depending on value of DFES_entrySt[], dynamic priority of entry.
 * Implemented 4 state priorities. The static class priority reduces the dynamic priority via bit masking
 *   NONE - (empty / erased)
 *   DFES_PRIO_ENTRYST_SERVICE_MSK    non OBD visible
 *   DFES_PRIO_ENTRYST_OBD_MSK        OBD Visible
 *   DFES_PRIO_ENTRYST_PDTC_MSK       PDTC (no displacement is allowed)
 * */
__PRAGMA_USE__dsm__1_5ms__constant__arr8__START
const uint8 DFES_xStPrio[DFES_ENTRYST_MAXNUM] =
{
        /* DFES_ENTRYST_EMPTY        */
          (0x00u),                        /* XSTPRIO */
        /* DFES_ENTRYST_ERASED       */
          (0x00u),                        /* XSTPRIO */
        /* DFES_ENTRYST_PE_NON       */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_PE_QLF       */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_PE_OK        */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_FRZONLY      */
          DFES_PRIO_ENTRYST_SERVICE_MSK,  /* XSTPRIO */
        /* DFES_ENTRYST_P_FRZ_NON    */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_P_FRZ_QLF    */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_P_FRZ_OK     */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_SHADOW       */
          DFES_PRIO_ENTRYST_SERVICE_MSK,  /* XSTPRIO */
        /* DFES_ENTRYST_P_SHW_NON    */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_P_SHW_QLF    */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_P_SHW_OK     */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_SERVICE      */
          DFES_PRIO_ENTRYST_SERVICE_MSK,  /* XSTPRIO */
        /* DFES_ENTRYST_P_SERV_OK    */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_SRV_SHW      */
          DFES_PRIO_ENTRYST_SERVICE_MSK,  /* XSTPRIO */
        /* DFES_ENTRYST_PS_SHW_OK    */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_SRV_FRZ      */
          DFES_PRIO_ENTRYST_SERVICE_MSK,  /* XSTPRIO */
        /* DFES_ENTRYST_PS_FRZ_OK    */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_PENDING      */
          DFES_PRIO_ENTRYST_OBD_MSK,      /* XSTPRIO */
        /* DFES_ENTRYST_PP_NON       */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_PP_QLF       */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_PP_OK        */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_C_MILON      */
          DFES_PRIO_ENTRYST_OBD_MSK,      /* XSTPRIO */
        /* DFES_ENTRYST_PS_CONF      */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_C_MHEAL      */
          DFES_PRIO_ENTRYST_OBD_MSK,      /* XSTPRIO */
        /* DFES_ENTRYST_PS_HEAL      */
          DFES_PRIO_ENTRYST_PDTC_MSK,     /* XSTPRIO */
        /* DFES_ENTRYST_C_PEND       */
          DFES_PRIO_ENTRYST_OBD_MSK,      /* XSTPRIO */
        /* DFES_ENTRYST_C_MILOF      */
          DFES_PRIO_ENTRYST_OBD_MSK       /* XSTPRIO */
};
__PRAGMA_USE__dsm__1_5ms__constant__arr8__END



__PRAGMA_USE__dsm__50ms_1s__constant__arr8__START
/* constants - pre-compiled data */

/* state transition executed when PDTC property must be cleared
   (restoring PDTC from EEP replace DFES contents ...)
   access macro : DFES_CLRPDTC_STATE(oldState)
   Used in      : DFES_CreatPdtcFromBlk()
 */
const uint8 DFES_stMacEntry2NoPdtc[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_EMPTY,    /* == DFES_ENTRYST_EMPTY     */
        DFES_ENTRYST_ERASED,   /* == DFES_ENTRYST_ERASED    */
        DFES_ENTRYST_ERASED,   /* <- DFES_ENTRYST_PE_NON    */
        DFES_ENTRYST_ERASED,   /* <- DFES_ENTRYST_PE_QLF    */
        DFES_ENTRYST_ERASED,   /* <- DFES_ENTRYST_PE_OK     */
        DFES_ENTRYST_FRZONLY,  /* == DFES_ENTRYST_FRZONLY   */
        DFES_ENTRYST_FRZONLY,  /* <- DFES_ENTRYST_P_FRZ_NON */
        DFES_ENTRYST_FRZONLY,  /* <- DFES_ENTRYST_P_FRZ_QLF */
        DFES_ENTRYST_FRZONLY,  /* <- DFES_ENTRYST_P_FRZ_OK  */
        DFES_ENTRYST_SHADOW,   /* == DFES_ENTRYST_SHADOW    */
        DFES_ENTRYST_SHADOW,   /* <- DFES_ENTRYST_P_SHW_NON */
        DFES_ENTRYST_SHADOW,   /* <- DFES_ENTRYST_P_SHW_QLF */
        DFES_ENTRYST_SHADOW,   /* <- DFES_ENTRYST_P_SHW_OK  */
        DFES_ENTRYST_SERVICE,  /* == DFES_ENTRYST_SERVICE   */
        DFES_ENTRYST_SERVICE,  /* <- DFES_ENTRYST_P_SERV_OK */
        DFES_ENTRYST_SRV_SHW,  /* == DFES_ENTRYST_SRV_SHW   */
        DFES_ENTRYST_SRV_SHW,  /* <- DFES_ENTRYST_PS_SHW_OK */
        DFES_ENTRYST_SRV_FRZ,  /* == DFES_ENTRYST_SRV_FRZ   */
        DFES_ENTRYST_SRV_FRZ,  /* <- DFES_ENTRYST_PS_FRZ_OK */
        DFES_ENTRYST_PENDING,  /* == DFES_ENTRYST_PENDING   */
        DFES_ENTRYST_PENDING,  /* <- DFES_ENTRYST_PP_NON    */
        DFES_ENTRYST_PENDING,  /* <- DFES_ENTRYST_PP_QLF    */
        DFES_ENTRYST_PENDING,  /* <- DFES_ENTRYST_PP_OK     */
        DFES_ENTRYST_C_MILON,  /* == DFES_ENTRYST_C_MILON   */
        DFES_ENTRYST_C_MILON,  /* <- DFES_ENTRYST_PS_CONF   */
        DFES_ENTRYST_C_MHEAL,  /* == DFES_ENTRYST_C_MHEAL   */
        DFES_ENTRYST_C_MHEAL,  /* <- DFES_ENTRYST_PS_HEAL   */
        DFES_ENTRYST_C_PEND,   /* == DFES_ENTRYST_C_PEND    */
        DFES_ENTRYST_C_MILOF   /* == DFES_ENTRYST_C_MILOF   */
};

/* state transition executed when PDTC property must be added
   (restoring PDTC from EEP keeping the existing entry  ...)
   access macro : DFES_NXTPDTC_STATE(oldState)
   Used in      : DFES_CreatPdtcFromBlk()
   Note         : some transitions here change OBD visibility e.g. ENTRYST_C_PEND, ENTRYST_C_MILOF --> ENTRYST_PE_NON
                  only none PDTC states enter this table
 */
const uint8 DFES_stMacEntry2Pdtc[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_PE_NON,     /* <- DFES_ENTRYST_EMPTY       */
        DFES_ENTRYST_PE_NON,     /* <- DFES_ENTRYST_ERASED      */
        DFES_ENTRYST_PE_NON,     /* == DFES_ENTRYST_PE_NON      */
        DFES_ENTRYST_PE_NON,     /* <- DFES_ENTRYST_PE_QLF      */
        DFES_ENTRYST_PE_NON,     /* <- DFES_ENTRYST_PE_OK       */
        DFES_ENTRYST_P_FRZ_NON,  /* <- DFES_ENTRYST_FRZONLY     */
        DFES_ENTRYST_P_FRZ_NON,  /* == DFES_ENTRYST_P_FRZ_NON   */
        DFES_ENTRYST_P_FRZ_NON,  /* <- DFES_ENTRYST_P_FRZ_QLF   */
        DFES_ENTRYST_P_FRZ_NON,  /* <- DFES_ENTRYST_P_FRZ_OK    */
        DFES_ENTRYST_P_SHW_NON,  /* <- DFES_ENTRYST_SHADOW      */
        DFES_ENTRYST_P_SHW_NON,  /* == DFES_ENTRYST_P_SHW_NON   */
        DFES_ENTRYST_P_SHW_NON,  /* <- DFES_ENTRYST_P_SHW_QLF   */
        DFES_ENTRYST_P_SHW_NON,  /* <- DFES_ENTRYST_P_SHW_OK    */
        DFES_ENTRYST_PE_NON,     /* <- DFES_ENTRYST_SERVICE     */
        DFES_ENTRYST_PE_NON,     /* <- DFES_ENTRYST_P_SERV_OK   */
        DFES_ENTRYST_P_SHW_NON,  /* <- DFES_ENTRYST_SRV_SHW     */
        DFES_ENTRYST_P_SHW_NON,  /* <- DFES_ENTRYST_PS_SHW_OK   */
        DFES_ENTRYST_P_FRZ_NON,  /* <- DFES_ENTRYST_SRV_FRZ     */
        DFES_ENTRYST_P_FRZ_NON,  /* <- DFES_ENTRYST_PS_FRZ_OK   */
        DFES_ENTRYST_PP_NON,     /* <- DFES_ENTRYST_PENDING     */
        DFES_ENTRYST_PP_NON,     /* == DFES_ENTRYST_PP_NON      */
        DFES_ENTRYST_PP_QLF,     /* == DFES_ENTRYST_PP_QLF      */
        DFES_ENTRYST_PP_OK,      /* == DFES_ENTRYST_PP_OK       */
        DFES_ENTRYST_PS_CONF,    /* <- DFES_ENTRYST_C_MILON     */
        DFES_ENTRYST_PS_CONF,    /* == DFES_ENTRYST_PS_CONF     */
        DFES_ENTRYST_PS_HEAL,    /* <- DFES_ENTRYST_C_MHEAL     */
        DFES_ENTRYST_PS_HEAL,    /* == DFES_ENTRYST_PS_HEAL     */
        DFES_ENTRYST_PP_NON,     /* <- DFES_ENTRYST_C_PEND      */
        DFES_ENTRYST_PE_NON      /* <- DFES_ENTRYST_C_MILOF     */
};

/* state transition executed when FLC == 0  (reached or again ...)
   (restoring PDTC from EEP keeping the existing entry  ...)
   access macro : DFES_ENTRY_TRANS_CONF(oldState)
   Used in      : DFES_OrdHandleTimeTrigger()  and
                  DFES_OrdFlcMilCounting()
 */
const uint8 DFES_stMacEntry2Cfmd[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_C_MILON,  /* <- DFES_ENTRYST_EMPTY     */
        DFES_ENTRYST_C_MILON,  /* <- DFES_ENTRYST_ERASED    */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_PE_NON    */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_PE_QLF    */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_PE_OK     */
        DFES_ENTRYST_C_MILON,  /* <- DFES_ENTRYST_FRZONLY   */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_P_FRZ_NON */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_P_FRZ_QLF */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_P_FRZ_OK  */
        DFES_ENTRYST_C_MILON,  /* <- DFES_ENTRYST_SHADOW    */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_P_SHW_NON */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_P_SHW_QLF */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_P_SHW_OK  */
        DFES_ENTRYST_C_MILON,  /* <- DFES_ENTRYST_SERVICE   */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_P_SERV_OK */
        DFES_ENTRYST_C_MILON,  /* <- DFES_ENTRYST_SRV_SHW   */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_PS_SHW_OK */
        DFES_ENTRYST_C_MILON,  /* <- DFES_ENTRYST_SRV_FRZ   */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_PS_FRZ_OK */
        DFES_ENTRYST_C_MILON,  /* <- DFES_ENTRYST_PENDING   */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_PP_NON    */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_PP_QLF    */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_PP_OK     */
        DFES_ENTRYST_C_MILON,  /* == DFES_ENTRYST_C_MILON   */
        DFES_ENTRYST_PS_CONF,  /* == DFES_ENTRYST_PS_CONF   */
        DFES_ENTRYST_C_MILON,  /* <- DFES_ENTRYST_C_MHEAL   */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_PS_HEAL   */
        DFES_ENTRYST_C_MILON,  /* <- DFES_ENTRYST_C_PEND    */
        DFES_ENTRYST_C_MILON   /* <- DFES_ENTRYST_C_MILOF   */
};

/* state transition executed when fault detected  (at least entering pending ...)
   access macro : DFES_ENTRY_TRANS_PEND(oldState)
   Used in      : DFES_OrdHandleTimeTrigger()  and
                  DFES_OrdFlcMilCounting()
 */
const uint8 DFES_stMacEntry2Dfct[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_PENDING,  /* <- DFES_ENTRYST_EMPTY     */
        DFES_ENTRYST_PENDING,  /* <- DFES_ENTRYST_ERASED    */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_PE_NON    */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_PE_QLF    */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_PE_OK     */
        DFES_ENTRYST_PENDING,  /* <- DFES_ENTRYST_FRZONLY   */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_P_FRZ_NON */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_P_FRZ_QLF */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_P_FRZ_OK  */
        DFES_ENTRYST_PENDING,  /* <- DFES_ENTRYST_SHADOW    */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_P_SHW_NON */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_P_SHW_QLF */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_P_SHW_OK  */
        DFES_ENTRYST_PENDING,  /* <- DFES_ENTRYST_SERVICE   */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_P_SERV_OK */
        DFES_ENTRYST_PENDING,  /* <- DFES_ENTRYST_SRV_SHW   */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_PS_SHW_OK */
        DFES_ENTRYST_PENDING,  /* <- DFES_ENTRYST_SRV_FRZ   */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_PS_FRZ_OK */
        DFES_ENTRYST_PENDING,  /* == DFES_ENTRYST_PENDING   */
        DFES_ENTRYST_PP_NON,   /* == DFES_ENTRYST_PP_NON    */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_PP_QLF    */
        DFES_ENTRYST_PP_NON,   /* <- DFES_ENTRYST_PP_OK     */
        DFES_ENTRYST_C_MILON,  /* == DFES_ENTRYST_C_MILON   */
        DFES_ENTRYST_PS_CONF,  /* == DFES_ENTRYST_PS_CONF   */
        DFES_ENTRYST_C_MILON,  /* <- DFES_ENTRYST_C_MHEAL   */
        DFES_ENTRYST_PS_CONF,  /* <- DFES_ENTRYST_PS_HEAL   */
        DFES_ENTRYST_C_PEND,   /* == DFES_ENTRYST_C_PEND    */
        DFES_ENTRYST_C_PEND    /* <- DFES_ENTRYST_C_MILOF   */
};

/* state transition executed when HLC == 0  (reached or again ...)
   access macro : DFES_ENTRY_TRANS_MOFF(oldState)
   Used in      : DFES_OrdHandleTimeTrigger()  and
                  DFES_OrdHlcCounting()
 */
const uint8 DFES_stMacEntry2MilOff[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_EMPTY,      /* == DFES_ENTRYST_EMPTY       */
        DFES_ENTRYST_ERASED,     /* == DFES_ENTRYST_ERASED      */
        DFES_ENTRYST_PE_NON,     /* == DFES_ENTRYST_PE_NON      */
        DFES_ENTRYST_PE_QLF,     /* == DFES_ENTRYST_PE_QLF      */
        DFES_ENTRYST_PE_OK,      /* == DFES_ENTRYST_PE_OK       */
        DFES_ENTRYST_FRZONLY,    /* == DFES_ENTRYST_FRZONLY     */
        DFES_ENTRYST_P_FRZ_NON,  /* == DFES_ENTRYST_P_FRZ_NON   */
        DFES_ENTRYST_P_FRZ_QLF,  /* == DFES_ENTRYST_P_FRZ_QLF   */
        DFES_ENTRYST_P_FRZ_OK,   /* == DFES_ENTRYST_P_FRZ_OK    */
        DFES_ENTRYST_SHADOW,     /* == DFES_ENTRYST_SHADOW      */
        DFES_ENTRYST_P_SHW_NON,  /* == DFES_ENTRYST_P_SHW_NON   */
        DFES_ENTRYST_P_SHW_QLF,  /* == DFES_ENTRYST_P_SHW_QLF   */
        DFES_ENTRYST_P_SHW_OK,   /* == DFES_ENTRYST_P_SHW_OK    */
        DFES_ENTRYST_SERVICE,    /* == DFES_ENTRYST_SERVICE     */
        DFES_ENTRYST_P_SERV_OK,  /* == DFES_ENTRYST_P_SERV_OK   */
        DFES_ENTRYST_SRV_SHW,    /* == DFES_ENTRYST_SRV_SHW     */
        DFES_ENTRYST_PS_SHW_OK,  /* == DFES_ENTRYST_PS_SHW_OK   */
        DFES_ENTRYST_SRV_FRZ,    /* == DFES_ENTRYST_SRV_FRZ     */
        DFES_ENTRYST_PS_FRZ_OK,  /* == DFES_ENTRYST_PS_FRZ_OK   */
        DFES_ENTRYST_PENDING,    /* == DFES_ENTRYST_PENDING     */
        DFES_ENTRYST_PP_NON,     /* == DFES_ENTRYST_PP_NON      */
        DFES_ENTRYST_PP_QLF,     /* == DFES_ENTRYST_PP_QLF      */
        DFES_ENTRYST_PP_OK,      /* == DFES_ENTRYST_PP_OK       */
        DFES_ENTRYST_C_PEND,     /* <- DFES_ENTRYST_C_MILON     */
        DFES_ENTRYST_C_PEND,     /* <- DFES_ENTRYST_PS_CONF     */
        DFES_ENTRYST_C_MILOF,    /* <- DFES_ENTRYST_C_MHEAL     */
        DFES_ENTRYST_C_MILOF,    /* <- DFES_ENTRYST_PS_HEAL     */
        DFES_ENTRYST_C_PEND,     /* == DFES_ENTRYST_C_PEND      */
        DFES_ENTRYST_C_MILOF     /* == DFES_ENTRYST_C_MILOF     */
};
/* state transition executed when HLC counts
   access macro : DFES_ENTRY_TRANS_HEAL(oldState)
   Used :  in DFES_OrdHlcCounting()
           competing/prioritized between
           DFES_ENTRY_TRANS_HPDTC()  - PDTC healing conditions [without trigger/similar cond]
           and
           DFES_ENTRY_TRANS_MOFF()   - HLC == 0 condition [MIL Off - or again off ...]
 */
const uint8 DFES_stMacEntry2Heal[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_EMPTY,      /* == DFES_ENTRYST_EMPTY       */
        DFES_ENTRYST_ERASED,     /* == DFES_ENTRYST_ERASED      */
        DFES_ENTRYST_PE_NON,     /* == DFES_ENTRYST_PE_NON      */
        DFES_ENTRYST_PE_QLF,     /* == DFES_ENTRYST_PE_QLF      */
        DFES_ENTRYST_PE_OK,      /* == DFES_ENTRYST_PE_OK       */
        DFES_ENTRYST_FRZONLY,    /* == DFES_ENTRYST_FRZONLY     */
        DFES_ENTRYST_P_FRZ_NON,  /* == DFES_ENTRYST_P_FRZ_NON   */
        DFES_ENTRYST_P_FRZ_QLF,  /* == DFES_ENTRYST_P_FRZ_QLF   */
        DFES_ENTRYST_P_FRZ_OK,   /* == DFES_ENTRYST_P_FRZ_OK    */
        DFES_ENTRYST_SHADOW,     /* == DFES_ENTRYST_SHADOW      */
        DFES_ENTRYST_P_SHW_NON,  /* == DFES_ENTRYST_P_SHW_NON   */
        DFES_ENTRYST_P_SHW_QLF,  /* == DFES_ENTRYST_P_SHW_QLF   */
        DFES_ENTRYST_P_SHW_OK,   /* == DFES_ENTRYST_P_SHW_OK    */
        DFES_ENTRYST_SERVICE,    /* == DFES_ENTRYST_SERVICE     */
        DFES_ENTRYST_P_SERV_OK,  /* == DFES_ENTRYST_P_SERV_OK   */
        DFES_ENTRYST_SRV_SHW,    /* == DFES_ENTRYST_SRV_SHW     */
        DFES_ENTRYST_PS_SHW_OK,  /* == DFES_ENTRYST_PS_SHW_OK   */
        DFES_ENTRYST_SRV_FRZ,    /* == DFES_ENTRYST_SRV_FRZ     */
        DFES_ENTRYST_PS_FRZ_OK,  /* == DFES_ENTRYST_PS_FRZ_OK   */
        DFES_ENTRYST_SERVICE,    /* <- DFES_ENTRYST_PENDING     */
        DFES_ENTRYST_P_SERV_OK,  /* <- DFES_ENTRYST_PP_NON      */
        DFES_ENTRYST_SERVICE,    /* <- DFES_ENTRYST_PP_QLF      */
        DFES_ENTRYST_P_SERV_OK,  /* <- DFES_ENTRYST_PP_OK       */
        DFES_ENTRYST_C_MHEAL,    /* <- DFES_ENTRYST_C_MILON     */
        DFES_ENTRYST_PS_HEAL,    /* <- DFES_ENTRYST_PS_CONF     */
        DFES_ENTRYST_C_MHEAL,    /* == DFES_ENTRYST_C_MHEAL     */
        DFES_ENTRYST_PS_HEAL,    /* == DFES_ENTRYST_PS_HEAL     */
        DFES_ENTRYST_C_MILOF,    /* <- DFES_ENTRYST_C_PEND      */
        DFES_ENTRYST_C_MILOF     /* == DFES_ENTRYST_C_MILOF     */
};

/* state transition executed when tester requests erasing
   (PDTC property is preserved - ClearAll&Init does not used this table ...)
   access macro : DFES_ENTRY_TSTR_ERASED(oldState)
   Used in      : DFES_HandleClearReq()
 */
const uint8 DFES_stMacEntry2TstrErased[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_EMPTY,   /* == DFES_ENTRYST_EMPTY    */
        DFES_ENTRYST_ERASED,  /* == DFES_ENTRYST_ERASED   */
        DFES_ENTRYST_PE_NON,  /* == DFES_ENTRYST_PE_NON   */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_PE_QLF   */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_PE_OK    */
        DFES_ENTRYST_ERASED,  /* <- DFES_ENTRYST_FRZONLY  */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_P_FRZ_NON */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_P_FRZ_QLF */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_P_FRZ_OK */
        DFES_ENTRYST_ERASED,  /* <- DFES_ENTRYST_SHADOW   */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_P_SHW_NON */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_P_SHW_QLF */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_P_SHW_OK */
        DFES_ENTRYST_ERASED,  /* <- DFES_ENTRYST_SERVICE  */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_P_SERV_OK */
        DFES_ENTRYST_ERASED,  /* <- DFES_ENTRYST_SRV_SHW  */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_PS_SHW_OK */
        DFES_ENTRYST_ERASED,  /* <- DFES_ENTRYST_SRV_FRZ  */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_PS_FRZ_OK */
        DFES_ENTRYST_ERASED,  /* <- DFES_ENTRYST_PENDING  */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_PP_NON   */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_PP_QLF   */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_PP_OK    */
        DFES_ENTRYST_ERASED,  /* <- DFES_ENTRYST_C_MILON  */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_PS_CONF  */
        DFES_ENTRYST_ERASED,  /* <- DFES_ENTRYST_C_MHEAL  */
        DFES_ENTRYST_PE_NON,  /* <- DFES_ENTRYST_PS_HEAL  */
        DFES_ENTRYST_ERASED,  /* <- DFES_ENTRYST_C_PEND   */
        DFES_ENTRYST_ERASED   /* <- DFES_ENTRYST_C_MILOF  */
};

/* state transition executed when Ok cycle (without trigger and sim. cond.) reached
   (clearing PDTC entries - at least adding "Ok" property ...)
   access macro : DFES_ENTRY_TRANS_HPDTC(oldState)
   Used in      : DFES_OrdHlcCounting()
   Note: replaces former DFES_stMacEntry2PdtcOkTest too
 */
const uint8 DFES_stMacEntry2HealPdtc[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_EMPTY,      /* == DFES_ENTRYST_EMPTY       */
        DFES_ENTRYST_ERASED,     /* == DFES_ENTRYST_ERASED      */
        DFES_ENTRYST_PE_OK,      /* <- DFES_ENTRYST_PE_NON      */
        DFES_ENTRYST_ERASED,     /* <- DFES_ENTRYST_PE_QLF      */
        DFES_ENTRYST_PE_OK,      /* == DFES_ENTRYST_PE_OK       */
        DFES_ENTRYST_ERASED,     /* <- DFES_ENTRYST_FRZONLY     */
        DFES_ENTRYST_PE_OK,      /* <- DFES_ENTRYST_P_FRZ_NON   */
        DFES_ENTRYST_ERASED,     /* <- DFES_ENTRYST_P_FRZ_QLF   */
        DFES_ENTRYST_PE_OK,      /* <- DFES_ENTRYST_P_FRZ_OK    */
        DFES_ENTRYST_ERASED,     /* <- DFES_ENTRYST_SHADOW      */
        DFES_ENTRYST_PE_OK,      /* <- DFES_ENTRYST_P_SHW_NON   */
        DFES_ENTRYST_ERASED,     /* <- DFES_ENTRYST_P_SHW_QLF   */
        DFES_ENTRYST_PE_OK,      /* <- DFES_ENTRYST_P_SHW_OK    */
        DFES_ENTRYST_SERVICE,    /* == DFES_ENTRYST_SERVICE     */
        DFES_ENTRYST_P_SERV_OK,  /* == DFES_ENTRYST_P_SERV_OK   */
        DFES_ENTRYST_SERVICE,    /* <- DFES_ENTRYST_SRV_SHW     */
        DFES_ENTRYST_P_SERV_OK,  /* <- DFES_ENTRYST_PS_SHW_OK   */
        DFES_ENTRYST_SERVICE,    /* <- DFES_ENTRYST_SRV_FRZ     */
        DFES_ENTRYST_P_SERV_OK,  /* <- DFES_ENTRYST_PS_FRZ_OK   */
        DFES_ENTRYST_PENDING,    /* == DFES_ENTRYST_PENDING     */
        DFES_ENTRYST_PP_OK,      /* <- DFES_ENTRYST_PP_NON      */
        DFES_ENTRYST_PENDING,    /* <- DFES_ENTRYST_PP_QLF      */
        DFES_ENTRYST_PP_OK,      /* == DFES_ENTRYST_PP_OK       */
        DFES_ENTRYST_C_MILON,    /* == DFES_ENTRYST_C_MILON     */
        DFES_ENTRYST_PS_CONF,    /* == DFES_ENTRYST_PS_CONF     */
        DFES_ENTRYST_C_MHEAL,    /* == DFES_ENTRYST_C_MHEAL     */
        DFES_ENTRYST_PS_HEAL,    /* == DFES_ENTRYST_PS_HEAL     */
        DFES_ENTRYST_C_PEND,     /* == DFES_ENTRYST_C_PEND      */
        DFES_ENTRYST_C_MILOF     /* == DFES_ENTRYST_C_MILOF     */
};

/* state transition executed when DLC == 0  (reached or again ...)
   (restoring PDTC from EEP keeping the existing entry  ...)
   access macro : DFES_ENTRY_SELF_ERASED(oldState)
   Used in      : DFES_HandleDlc()
 */
const uint8 DFES_stMacEntry2SelfErased[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_EMPTY,      /* == DFES_ENTRYST_EMPTY       */
        DFES_ENTRYST_ERASED,     /* == DFES_ENTRYST_ERASED      */
        DFES_ENTRYST_PE_NON,     /* == DFES_ENTRYST_PE_NON      */
        DFES_ENTRYST_PE_QLF,     /* == DFES_ENTRYST_PE_QLF      */
        DFES_ENTRYST_PE_OK,      /* == DFES_ENTRYST_PE_OK       */
        DFES_ENTRYST_FRZONLY,    /* == DFES_ENTRYST_FRZONLY     */
        DFES_ENTRYST_P_FRZ_NON,  /* == DFES_ENTRYST_P_FRZ_NON   */
        DFES_ENTRYST_P_FRZ_QLF,  /* == DFES_ENTRYST_P_FRZ_QLF   */
        DFES_ENTRYST_P_FRZ_OK,   /* == DFES_ENTRYST_P_FRZ_OK    */
        DFES_ENTRYST_ERASED,     /* <- DFES_ENTRYST_SHADOW      */
        DFES_ENTRYST_PE_NON,     /* <- DFES_ENTRYST_P_SHW_NON   */
        DFES_ENTRYST_PE_QLF,     /* <- DFES_ENTRYST_P_SHW_QLF   */
        DFES_ENTRYST_PE_OK,      /* <- DFES_ENTRYST_P_SHW_OK    */
        DFES_ENTRYST_ERASED,     /* <- DFES_ENTRYST_SERVICE     */
        DFES_ENTRYST_PE_OK,      /* <- DFES_ENTRYST_P_SERV_OK   */
        DFES_ENTRYST_SHADOW,     /* <- DFES_ENTRYST_SRV_SHW     */
        DFES_ENTRYST_P_SHW_OK,   /* <- DFES_ENTRYST_PS_SHW_OK   */
        DFES_ENTRYST_FRZONLY,    /* <- DFES_ENTRYST_SRV_FRZ     */
        DFES_ENTRYST_P_FRZ_OK,   /* <- DFES_ENTRYST_PS_FRZ_OK   */
        DFES_ENTRYST_ERASED,     /* <- DFES_ENTRYST_PENDING     */
        DFES_ENTRYST_PE_NON,     /* <- DFES_ENTRYST_PP_NON      */
        DFES_ENTRYST_PE_QLF,     /* <- DFES_ENTRYST_PP_QLF      */
        DFES_ENTRYST_PE_OK,      /* <- DFES_ENTRYST_PP_OK       */
        DFES_ENTRYST_C_MILON,    /* == DFES_ENTRYST_C_MILON     */
        DFES_ENTRYST_PS_CONF,    /* == DFES_ENTRYST_PS_CONF     */
        DFES_ENTRYST_C_MHEAL,    /* == DFES_ENTRYST_C_MHEAL     */
        DFES_ENTRYST_PS_HEAL,    /* == DFES_ENTRYST_PS_HEAL     */
        DFES_ENTRYST_PENDING,    /* <- DFES_ENTRYST_C_PEND      */
        DFES_ENTRYST_ERASED      /* <- DFES_ENTRYST_C_MILOF     */
};

/* state transition executed when qualified cycle for PDTCs occurred
   (restoring PDTC from EEP keeping the existing entry  ...)
   access macro : DFES_ENTRY_PDTC_QUALIF(oldState)
   Used in      : DFES_CreatPdtcFromBlk() and
                  DFES_PdtcWrite()
 */
const uint8 DFES_stMacEntry2PdtcQualify[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_EMPTY,      /* == DFES_ENTRYST_EMPTY       */
        DFES_ENTRYST_ERASED,     /* == DFES_ENTRYST_ERASED      */
        DFES_ENTRYST_PE_QLF,     /* <- DFES_ENTRYST_PE_NON      */
        DFES_ENTRYST_PE_QLF,     /* == DFES_ENTRYST_PE_QLF      */
        DFES_ENTRYST_ERASED,     /* <- DFES_ENTRYST_PE_OK       */
        DFES_ENTRYST_FRZONLY,    /* == DFES_ENTRYST_FRZONLY     */
        DFES_ENTRYST_P_FRZ_QLF,  /* <- DFES_ENTRYST_P_FRZ_NON   */
        DFES_ENTRYST_P_FRZ_QLF,  /* == DFES_ENTRYST_P_FRZ_QLF   */
        DFES_ENTRYST_FRZONLY,    /* <- DFES_ENTRYST_P_FRZ_OK    */
        DFES_ENTRYST_SHADOW,     /* == DFES_ENTRYST_SHADOW      */
        DFES_ENTRYST_P_SHW_QLF,  /* <- DFES_ENTRYST_P_SHW_NON   */
        DFES_ENTRYST_P_SHW_QLF,  /* == DFES_ENTRYST_P_SHW_QLF   */
        DFES_ENTRYST_SHADOW,     /* <- DFES_ENTRYST_P_SHW_OK    */
        DFES_ENTRYST_SERVICE,    /* == DFES_ENTRYST_SERVICE     */
        DFES_ENTRYST_SERVICE,    /* <- DFES_ENTRYST_P_SERV_OK   */
        DFES_ENTRYST_SRV_SHW,    /* == DFES_ENTRYST_SRV_SHW     */
        DFES_ENTRYST_SRV_SHW,    /* <- DFES_ENTRYST_PS_SHW_OK   */
        DFES_ENTRYST_SRV_FRZ,    /* == DFES_ENTRYST_SRV_FRZ     */
        DFES_ENTRYST_SRV_FRZ,    /* <- DFES_ENTRYST_PS_FRZ_OK   */
        DFES_ENTRYST_PENDING,    /* == DFES_ENTRYST_PENDING     */
        DFES_ENTRYST_PP_QLF,     /* <- DFES_ENTRYST_PP_NON      */
        DFES_ENTRYST_PP_QLF,     /* == DFES_ENTRYST_PP_QLF      */
        DFES_ENTRYST_PENDING,    /* <- DFES_ENTRYST_PP_OK       */
        DFES_ENTRYST_C_MILON,    /* == DFES_ENTRYST_C_MILON     */
        DFES_ENTRYST_PS_CONF,    /* == DFES_ENTRYST_PS_CONF     */
        DFES_ENTRYST_C_MHEAL,    /* == DFES_ENTRYST_C_MHEAL     */
        DFES_ENTRYST_PS_HEAL,    /* == DFES_ENTRYST_PS_HEAL     */
        DFES_ENTRYST_C_PEND,     /* == DFES_ENTRYST_C_PEND      */
        DFES_ENTRYST_C_MILOF     /* == DFES_ENTRYST_C_MILOF     */
};

/* state transition executed when Ok state for PDTCs occurred
   (restoring PDTC from EEP keeping the existing entry  ...)
   access macro : DFES_ENTRY_PDTC_OKTST(oldState)
   Used in      : DFES_CreatPdtcFromBlk()

 */

/* state transition if data state is in "erased"  */
const uint8 DFES_stMacEntry2DatErased[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_EMPTY,      /* == DFES_ENTRYST_EMPTY       */
        DFES_ENTRYST_ERASED,     /* == DFES_ENTRYST_ERASED      */
        DFES_ENTRYST_PE_NON,     /* == DFES_ENTRYST_PE_NON      */
        DFES_ENTRYST_PE_QLF,     /* == DFES_ENTRYST_PE_QLF      */
        DFES_ENTRYST_PE_OK,      /* == DFES_ENTRYST_PE_OK       */
        DFES_ENTRYST_ERASED,     /* <- DFES_ENTRYST_FRZONLY     */
        DFES_ENTRYST_PE_NON,     /* <- DFES_ENTRYST_P_FRZ_NON   */
        DFES_ENTRYST_PE_QLF,     /* <- DFES_ENTRYST_P_FRZ_QLF   */
        DFES_ENTRYST_PE_OK,      /* <- DFES_ENTRYST_P_FRZ_OK    */
        DFES_ENTRYST_ERASED,     /* <- DFES_ENTRYST_SHADOW      */
        DFES_ENTRYST_PE_NON,     /* <- DFES_ENTRYST_P_SHW_NON   */
        DFES_ENTRYST_PE_QLF,     /* <- DFES_ENTRYST_P_SHW_QLF   */
        DFES_ENTRYST_PE_OK,      /* <- DFES_ENTRYST_P_SHW_OK    */
        DFES_ENTRYST_SERVICE,    /* == DFES_ENTRYST_SERVICE     */
        DFES_ENTRYST_P_SERV_OK,  /* == DFES_ENTRYST_P_SERV_OK   */
        DFES_ENTRYST_SERVICE,    /* <- DFES_ENTRYST_SRV_SHW     */
        DFES_ENTRYST_P_SERV_OK,  /* <- DFES_ENTRYST_PS_SHW_OK   */
        DFES_ENTRYST_SERVICE,    /* <- DFES_ENTRYST_SRV_FRZ     */
        DFES_ENTRYST_P_SERV_OK,  /* <- DFES_ENTRYST_PS_FRZ_OK   */
        DFES_ENTRYST_PENDING,    /* == DFES_ENTRYST_PENDING     */
        DFES_ENTRYST_PP_NON,     /* == DFES_ENTRYST_PP_NON      */
        DFES_ENTRYST_PP_QLF,     /* == DFES_ENTRYST_PP_QLF      */
        DFES_ENTRYST_PP_OK,      /* == DFES_ENTRYST_PP_OK       */
        DFES_ENTRYST_C_MILON,    /* == DFES_ENTRYST_C_MILON     */
        DFES_ENTRYST_PS_CONF,    /* == DFES_ENTRYST_PS_CONF     */
        DFES_ENTRYST_C_MHEAL,    /* == DFES_ENTRYST_C_MHEAL     */
        DFES_ENTRYST_PS_HEAL,    /* == DFES_ENTRYST_PS_HEAL     */
        DFES_ENTRYST_C_PEND,     /* == DFES_ENTRYST_C_PEND      */
        DFES_ENTRYST_C_MILOF     /* == DFES_ENTRYST_C_MILOF     */
};

/* state transition if data state is in "Shadow"  */
const uint8 DFES_stMacEntry2DatShw[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_SHADOW,     /* <- DFES_ENTRYST_EMPTY       */
        DFES_ENTRYST_SHADOW,     /* <- DFES_ENTRYST_ERASED      */
        DFES_ENTRYST_P_SHW_NON,  /* <- DFES_ENTRYST_PE_NON      */
        DFES_ENTRYST_P_SHW_QLF,  /* <- DFES_ENTRYST_PE_QLF      */
        DFES_ENTRYST_P_SHW_OK,   /* <- DFES_ENTRYST_PE_OK       */
        DFES_ENTRYST_SHADOW,     /* <- DFES_ENTRYST_FRZONLY     */
        DFES_ENTRYST_P_SHW_NON,  /* <- DFES_ENTRYST_P_FRZ_NON   */
        DFES_ENTRYST_P_SHW_QLF,  /* <- DFES_ENTRYST_P_FRZ_QLF   */
        DFES_ENTRYST_P_SHW_OK,   /* <- DFES_ENTRYST_P_FRZ_OK    */
        DFES_ENTRYST_SHADOW,     /* == DFES_ENTRYST_SHADOW      */
        DFES_ENTRYST_P_SHW_NON,  /* == DFES_ENTRYST_P_SHW_NON   */
        DFES_ENTRYST_P_SHW_QLF,  /* == DFES_ENTRYST_P_SHW_QLF   */
        DFES_ENTRYST_P_SHW_OK,   /* == DFES_ENTRYST_P_SHW_OK    */
        DFES_ENTRYST_SRV_SHW,    /* <- DFES_ENTRYST_SERVICE     */
        DFES_ENTRYST_PS_SHW_OK,  /* <- DFES_ENTRYST_P_SERV_OK   */
        DFES_ENTRYST_SRV_SHW,    /* == DFES_ENTRYST_SRV_SHW     */
        DFES_ENTRYST_PS_SHW_OK,  /* == DFES_ENTRYST_PS_SHW_OK   */
        DFES_ENTRYST_SRV_SHW,    /* <- DFES_ENTRYST_SRV_FRZ     */
        DFES_ENTRYST_PS_SHW_OK,  /* <- DFES_ENTRYST_PS_FRZ_OK   */
        DFES_ENTRYST_PENDING,    /* == DFES_ENTRYST_PENDING     */
        DFES_ENTRYST_PP_NON,     /* == DFES_ENTRYST_PP_NON      */
        DFES_ENTRYST_PP_QLF,     /* == DFES_ENTRYST_PP_QLF      */
        DFES_ENTRYST_PP_OK,      /* == DFES_ENTRYST_PP_OK       */
        DFES_ENTRYST_C_MILON,    /* == DFES_ENTRYST_C_MILON     */
        DFES_ENTRYST_PS_CONF,    /* == DFES_ENTRYST_PS_CONF     */
        DFES_ENTRYST_C_MHEAL,    /* == DFES_ENTRYST_C_MHEAL     */
        DFES_ENTRYST_PS_HEAL,    /* == DFES_ENTRYST_PS_HEAL     */
        DFES_ENTRYST_C_PEND,     /* == DFES_ENTRYST_C_PEND      */
        DFES_ENTRYST_C_MILOF     /* == DFES_ENTRYST_C_MILOF     */
};

/* state transition if data state is in "FrzFrm"  */
const uint8 DFES_stMacEntry2DatFrz[DFES_ENTRYST_MAXNUM] =
{
        DFES_ENTRYST_FRZONLY,    /* <- DFES_ENTRYST_EMPTY       */
        DFES_ENTRYST_FRZONLY,    /* <- DFES_ENTRYST_ERASED      */
        DFES_ENTRYST_P_FRZ_NON,  /* <- DFES_ENTRYST_PE_NON      */
        DFES_ENTRYST_P_FRZ_QLF,  /* <- DFES_ENTRYST_PE_QLF      */
        DFES_ENTRYST_P_FRZ_OK,   /* <- DFES_ENTRYST_PE_OK       */
        DFES_ENTRYST_FRZONLY,    /* == DFES_ENTRYST_FRZONLY     */
        DFES_ENTRYST_P_FRZ_NON,  /* == DFES_ENTRYST_P_FRZ_NON   */
        DFES_ENTRYST_P_FRZ_QLF,  /* == DFES_ENTRYST_P_FRZ_QLF   */
        DFES_ENTRYST_P_FRZ_OK,   /* == DFES_ENTRYST_P_FRZ_OK    */
        DFES_ENTRYST_FRZONLY,    /* <- DFES_ENTRYST_SHADOW      */
        DFES_ENTRYST_P_FRZ_NON,  /* <- DFES_ENTRYST_P_SHW_NON   */
        DFES_ENTRYST_P_FRZ_QLF,  /* <- DFES_ENTRYST_P_SHW_QLF   */
        DFES_ENTRYST_P_FRZ_OK,   /* <- DFES_ENTRYST_P_SHW_OK    */
        DFES_ENTRYST_SRV_FRZ,    /* <- DFES_ENTRYST_SERVICE     */
        DFES_ENTRYST_PS_FRZ_OK,  /* <- DFES_ENTRYST_P_SERV_OK   */
        DFES_ENTRYST_SRV_FRZ,    /* <- DFES_ENTRYST_SRV_SHW     */
        DFES_ENTRYST_PS_FRZ_OK,  /* <- DFES_ENTRYST_PS_SHW_OK   */
        DFES_ENTRYST_SRV_FRZ,    /* == DFES_ENTRYST_SRV_FRZ     */
        DFES_ENTRYST_PS_FRZ_OK,  /* == DFES_ENTRYST_PS_FRZ_OK   */
        DFES_ENTRYST_PENDING,    /* == DFES_ENTRYST_PENDING     */
        DFES_ENTRYST_PP_NON,     /* == DFES_ENTRYST_PP_NON      */
        DFES_ENTRYST_PP_QLF,     /* == DFES_ENTRYST_PP_QLF      */
        DFES_ENTRYST_PP_OK,      /* == DFES_ENTRYST_PP_OK       */
        DFES_ENTRYST_C_MILON,    /* == DFES_ENTRYST_C_MILON     */
        DFES_ENTRYST_PS_CONF,    /* == DFES_ENTRYST_PS_CONF     */
        DFES_ENTRYST_C_MHEAL,    /* == DFES_ENTRYST_C_MHEAL     */
        DFES_ENTRYST_PS_HEAL,    /* == DFES_ENTRYST_PS_HEAL     */
        DFES_ENTRYST_C_PEND,     /* == DFES_ENTRYST_C_PEND      */
        DFES_ENTRYST_C_MILOF     /* == DFES_ENTRYST_C_MILOF     */
};


static const uint8 DFES_mdg1EntrySt2Mx17StEntry[DFES_ENTRYST_MAXNUM] =
{
        /* DFES_ENTRYST_EMPTY        */
          DFES_ST_ENTRY_PRIV_EMPTY    |  /* OldState */
          0u,                            /* PDTC     */
        /* DFES_ENTRYST_ERASED       */
          DFES_ST_ENTRY_PRIV_HISTORY  |  /* OldState */
          0u,                            /* PDTC     */
        /* DFES_ENTRYST_PE_NON       */
          DFES_ST_ENTRY_PRIV_HISTORY  |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_PE_QLF       */
          DFES_ST_ENTRY_PRIV_HISTORY  |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_PE_OK        */
          DFES_ST_ENTRY_PRIV_HISTORY  |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_FRZONLY      */
          DFES_ST_ENTRY_PRIV_ALLOC_FRZ|  /* OldState */
          0u,                            /* PDTC     */
        /* DFES_ENTRYST_P_FRZ_NON    */
          DFES_ST_ENTRY_PRIV_ALLOC_FRZ|  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_P_FRZ_QLF    */
          DFES_ST_ENTRY_PRIV_ALLOC_FRZ|  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_P_FRZ_OK     */
          DFES_ST_ENTRY_PRIV_ALLOC_FRZ|  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_SHADOW       */
          DFES_ST_ENTRY_MAN_ERR       |  /* OldState */
          0u,                            /* PDTC     */
        /* DFES_ENTRYST_P_SHW_NON    */
          DFES_ST_ENTRY_MAN_ERR       |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_P_SHW_QLF    */
          DFES_ST_ENTRY_MAN_ERR       |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_P_SHW_OK     */
          DFES_ST_ENTRY_MAN_ERR       |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_SERVICE      */
          DFES_ST_ENTRY_MAN_OK_LEG    |  /* OldState */
          0u,                            /* PDTC     */
        /* DFES_ENTRYST_P_SERV_OK    */
          DFES_ST_ENTRY_MAN_OK_LEG    |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_SRV_SHW      */
          DFES_ST_ENTRY_MAN_OK_LEG    |  /* OldState */
          0u,                            /* PDTC     */
        /* DFES_ENTRYST_PS_SHW_OK    */
          DFES_ST_ENTRY_MAN_OK_LEG    |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_SRV_FRZ      */
          DFES_ST_ENTRY_MAN_OK_LEG    |  /* OldState */
          0u,                            /* PDTC     */
        /* DFES_ENTRYST_PS_FRZ_OK    */
          DFES_ST_ENTRY_MAN_OK_LEG    |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_PENDING      */
          DFES_ST_ENTRY_LEG_PEN       |  /* OldState */
          0u,                            /* PDTC     */
        /* DFES_ENTRYST_PP_NON       */
          DFES_ST_ENTRY_LEG_PEN       |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_PP_QLF       */
          DFES_ST_ENTRY_LEG_PEN       |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_PP_OK        */
          DFES_ST_ENTRY_LEG_PEN       |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_C_MILON      */
          DFES_ST_ENTRY_LEG_CONF      |  /* OldState */
          0u,                            /* PDTC     */
        /* DFES_ENTRYST_PS_CONF      */
          DFES_ST_ENTRY_LEG_CONF      |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_C_MHEAL      */
          DFES_ST_ENTRY_LEG_CONF_HEAL |  /* OldState */
          0u,                            /* PDTC     */
        /* DFES_ENTRYST_PS_HEAL      */
          DFES_ST_ENTRY_LEG_CONF_HEAL |  /* OldState */
          DFES_ST_ENTRY_PDTC,            /* PDTC     */
        /* DFES_ENTRYST_C_PEND       */
          DFES_ST_ENTRY_LEG_CONF_PEN  |  /* OldState */
          0u,                            /* PDTC     */
        /* DFES_ENTRYST_C_MILOF      */
          DFES_ST_ENTRY_LEG_CONF_AGE  |  /* OldState */
          0u                             /* PDTC     */
};
__PRAGMA_USE__dsm__50ms_1s__constant__arr8__END

__PRAGMA_USE__dsm__50ms_1s__constant__arr16__START
/* contains encoded property per entry
 *  Entry       Counting?   PDTC_Encode?  */
const uint16 DFES_stMacEntryPpty[DFES_ENTRYST_MAXNUM] =
{
        /* DFES_ENTRYST_EMPTY        */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          0u                             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_NONE,                    /* DelCntType           */
        /* DFES_ENTRYST_ERASED       */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          0u                             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_NONE,                    /* DelCntType           */
        /* DFES_ENTRYST_PE_NON       */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          DFES_PDTC_QLF_PROP_MSK         |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_NONE,                    /* DelCntType           */
        /* DFES_ENTRYST_PE_QLF       */
          DFES_PDTC_MINIMUM_RATIO_DC_MSK |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_NONE,                    /* DelCntType           */
        /* DFES_ENTRYST_PE_OK        */
          DFES_PDTC_MOST_RECENT_OK_DC_MSK|  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          DFES_PDTC_QLF_PROP_MSK         |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_NONE,                    /* DelCntType           */
        /* DFES_ENTRYST_FRZONLY      */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          0u                             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_NONE,                    /* DelCntType           */
        /* DFES_ENTRYST_P_FRZ_NON    */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          DFES_PDTC_QLF_PROP_MSK         |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_NONE,                    /* DelCntType           */
        /* DFES_ENTRYST_P_FRZ_QLF    */
          DFES_PDTC_MINIMUM_RATIO_DC_MSK |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_NONE,                    /* DelCntType           */
        /* DFES_ENTRYST_P_FRZ_OK     */
          DFES_PDTC_MOST_RECENT_OK_DC_MSK|  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          DFES_PDTC_QLF_PROP_MSK         |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_NONE,                    /* DelCntType           */
        /* DFES_ENTRYST_SHADOW       */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          0u                             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_CUST,                    /* DelCntType           */
        /* DFES_ENTRYST_P_SHW_NON    */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          DFES_PDTC_QLF_PROP_MSK         |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_CUST,                    /* DelCntType           */
        /* DFES_ENTRYST_P_SHW_QLF    */
          DFES_PDTC_MINIMUM_RATIO_DC_MSK |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_CUST,                    /* DelCntType           */
        /* DFES_ENTRYST_P_SHW_OK     */
          DFES_PDTC_MOST_RECENT_OK_DC_MSK|  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          DFES_PDTC_QLF_PROP_MSK         |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_CUST,                    /* DelCntType           */
        /* DFES_ENTRYST_SERVICE      */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          0u                             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_CUST,                    /* DelCntType           */
        /* DFES_ENTRYST_P_SERV_OK    */
          DFES_PDTC_MOST_RECENT_OK_DC_MSK|  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          DFES_PDTC_QLF_PROP_MSK         |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_CUST,                    /* DelCntType           */
        /* DFES_ENTRYST_SRV_SHW      */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          0u                             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_CUST,                    /* DelCntType           */
        /* DFES_ENTRYST_PS_SHW_OK    */
          DFES_PDTC_MOST_RECENT_OK_DC_MSK|  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          DFES_PDTC_QLF_PROP_MSK         |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_CUST,                    /* DelCntType           */
        /* DFES_ENTRYST_SRV_FRZ      */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          0u                             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_CUST,                    /* DelCntType           */
        /* DFES_ENTRYST_PS_FRZ_OK    */
          DFES_PDTC_MOST_RECENT_OK_DC_MSK|  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          DFES_PDTC_QLF_PROP_MSK         |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          0u                             |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_CUST,                    /* DelCntType           */
        /* DFES_ENTRYST_PENDING      */
          0u                             |  /* PDTC_EEP_FRMT        */
          DFES_PENDING_MILOFF_PROP_MSK   |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          0u                             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          DFES_PROPENCODE_OBD_VIS_MSK    |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_07_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_PEN,                     /* DelCntType           */
        /* DFES_ENTRYST_PP_NON       */
          0u                             |  /* PDTC_EEP_FRMT        */
          DFES_PENDING_MILOFF_PROP_MSK   |  /* IsPendingMilOffEntry */
          DFES_PDTC_QLF_PROP_MSK         |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          DFES_PROPENCODE_OBD_VIS_MSK    |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_07_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_PEN,                     /* DelCntType           */
        /* DFES_ENTRYST_PP_QLF       */
          DFES_PDTC_MINIMUM_RATIO_DC_MSK |  /* PDTC_EEP_FRMT        */
          DFES_PENDING_MILOFF_PROP_MSK   |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          DFES_PROPENCODE_OBD_VIS_MSK    |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_07_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_PEN,                     /* DelCntType           */
        /* DFES_ENTRYST_PP_OK        */
          DFES_PDTC_MOST_RECENT_OK_DC_MSK|  /* PDTC_EEP_FRMT        */
          DFES_PENDING_MILOFF_PROP_MSK   |  /* IsPendingMilOffEntry */
          DFES_PDTC_QLF_PROP_MSK         |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          0u                             |  /* Confirmed            */
          DFES_PROPENCODE_OBD_VIS_MSK    |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_07_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_PEN,                     /* DelCntType           */
        /* DFES_ENTRYST_C_MILON      */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          0u                             |  /* IsPDTC               */
          DFES_CONFIRMED_PROP_MSK        |  /* Confirmed            */
          DFES_PROPENCODE_OBD_VIS_MSK    |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_03_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_OBD,                     /* DelCntType           */
        /* DFES_ENTRYST_PS_CONF      */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          DFES_CONFIRMED_PROP_MSK        |  /* Confirmed            */
          DFES_PROPENCODE_OBD_VIS_MSK    |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_03_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_OBD,                     /* DelCntType           */
        /* DFES_ENTRYST_C_MHEAL      */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          0u                             |  /* IsPDTC               */
          DFES_CONFIRMED_PROP_MSK        |  /* Confirmed            */
          DFES_PROPENCODE_OBD_VIS_MSK    |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_03_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_OBD,                     /* DelCntType           */
        /* DFES_ENTRYST_PS_HEAL      */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          DFES_PDTC_PROP_MSK             |  /* IsPDTC               */
          DFES_CONFIRMED_PROP_MSK        |  /* Confirmed            */
          DFES_PROPENCODE_OBD_VIS_MSK    |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_03_VAL    |  /* EnterOBD             */
          0u                             |  /* DoDlcDecr            */
          DEL_TRIG_OBD,                     /* DelCntType           */
        /* DFES_ENTRYST_C_PEND       */
          0u                             |  /* PDTC_EEP_FRMT        */
          DFES_PENDING_MILOFF_PROP_MSK   |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          0u                             |  /* IsPDTC               */
          DFES_CONFIRMED_PROP_MSK        |  /* Confirmed            */
          DFES_PROPENCODE_OBD_VIS_MSK    |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_NO_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_OBD,                     /* DelCntType           */
        /* DFES_ENTRYST_C_MILOF      */
          0u                             |  /* PDTC_EEP_FRMT        */
          0u                             |  /* IsPendingMilOffEntry */
          0u                             |  /* Qualif               */
          0u                             |  /* IsPDTC               */
          DFES_CONFIRMED_PROP_MSK        |  /* Confirmed            */
          DFES_PROPENCODE_OBD_VIS_MSK    |  /* IsOBD                */
          DFES_ENCODE_VIS_SERV_03_VAL    |  /* EnterOBD             */
          DFES_DLC_DECR_PROP_MSK         |  /* DoDlcDecr            */
          DEL_TRIG_OBD                      /* DelCntType           */
};
__PRAGMA_USE__dsm__50ms_1s__constant__arr16__END


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */


#if (DSM_CONF_SUP_AGING_COUNTER == DFES_AGING_COUNTER_DELTRG)
/**
 ***************************************************************************************************
 * Returns the inverse delete counter. Number of cycles which decremented the delete counter
 *
 * The delete counter is initialized with the application value and counts to zero.
 * This function return the difference between the current and the start value.
 *
 * \param          idxFES = index of DFES entry to check
 * \return         inverse delete counter
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_GetInvDelCnt(uint idxFES)
{
    uint stEntry;           /* buffer for entry status                                            */
    uint xMode;             /* buffer for delete counter handling mode                            */
    uint numCheck;          /* buffer for check number of line to process                         */
    uint numClass;          /* buffer for class number                                            */
    sint retval;            /* return value                                                       */

    /* Fetch fault check number */
    numCheck = DFES_numDFC[idxFES];

    /* initialize return value */
    retval = 0;

    if (numCheck > 0u)
    {
        /* fetch assigned class of DFC */
        numClass = DFES_GetFltCls(numCheck);

        /* get entry status of line */
        stEntry = (uint) DFES_entrySt[idxFES];

        /* handle counter based on entry state */
        xMode = DFES_GET_DLC_ENTRYTYPE_ST(stEntry);   /* convert state to mode  */

        switch (xMode)
        {
            case DEL_TRIG_CUST:
            retval = DFES_GetDelCyclesCust(numClass) - DFES_ctDel[idxFES];
            break;

            case DEL_TRIG_PEN:
            retval = DFES_GetDelCyclesPend(numClass) - DFES_ctDel[idxFES];
            break;

            case DEL_TRIG_OBD:
            retval = DFES_GetDelCyclesValid(numClass) - DFES_ctDel[idxFES];
            break;

            default:
            /* do nothing at the moment */
            break;
        }

        /* check sign of retval, suppress negative values */
        if (retval < 0)
        {
            retval = 0;
        }
    }

    return ((uint)retval);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/**
 ***************************************************************************************************
 * DFES_GetMx17stEntry() returns Mx17 entryState corresponding to Mdg1 entryState
 *
 * \param   entryStMdg1; new MDG1 entrySt format
 * \param   idxDFES; to query SVS debouncing and numDfc (which must be available)
 *
 * \return  corresponding Mx17 DFES_stEntry representation
 * \seealso
 * \usedresources DFES_ctManuDef[], DFES_ctManuOk[], DFES_stChk[]
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DFES_GetMx17stEntry(uint8 idxEntry)
{
    uint8 entryStMdg1;
    uint8 mx17stEntry;
    uint8 mx17stEntryPart;

    entryStMdg1 = DFES_entrySt[idxEntry];

    /* state machine part and DFES_ST_ENTRY_PDTC bit */
    mx17stEntry = DFES_mdg1EntrySt2Mx17StEntry[entryStMdg1];

    /* Mx17 DFES_ST_ENTRY_MAN_OK can be derived from DFES_stDataImdt */
    mx17stEntryPart = SrvB_GetBitFieldU8(mx17stEntry,
                                      DFES_ST_ENTRY_POS,
                                      DFES_ST_ENTRY_LEN);
    if (mx17stEntryPart == DFES_ST_ENTRY_MAN_ERR)
    {
        /* MDG1 shadow entry state does not differ MAN_ERR / MAN_OK,
         * MDG1 shadow default mapping to Mx17 is MAN_ERR.
         * DFES_stDataImdt: DFES_ST_DATA_SHADOWOK* overwrites it with MAN_OK.
         */
        switch (DFES_stDataImdt[idxEntry])
        {

            case DFES_ST_DATA_SHADOWOK:
            case DFES_ST_DATA_SHADOWOK_ACTSEQ_FRZ_ENV:
            case DFES_ST_DATA_SHADOWOKFRZ:
            case DFES_ST_DATA_SHADOWOKFRZ_ACTSEQ_FRZ_ENV:
            {
                mx17stEntryPart = DFES_ST_ENTRY_MAN_OK;
                SrvB_PutBitFieldU8(&mx17stEntry,
                                   DFES_ST_ENTRY_POS,
                                   DFES_ST_ENTRY_LEN,
                                   mx17stEntryPart);
                break;
            }
            default:
            {
                break;
            }
        }
    }

    /* additional status bits:
     * DFES_ST_ENTRY_DELAYED_DEL is no longer supported so it is fixed to 0
     *  */

#if (DFES_PDTC_SY > 0)
    /* Stored PDTC flag without PDTC attribute of entry should not happen,
     * but we recheck it for robustness.
     */
    if(  (DFES_IS_PDTC_ENTRY_ST(entryStMdg1))
       &&(DFES_GET_ENTRYST_PDTC_STRD(idxEntry) > 0)
    )
    {
        mx17stEntry |= DFES_ST_ENTRY_PDTC_STRD;
    }
#endif

    /* query SVS status */
    if(  (DFES_ctManuDef[idxEntry] == 0u)
       &&(DFES_ctManuOk[idxEntry] == 0u)
    )
    {
        /* If at least one ctManu* has 0 as calibration value, this branch can be reached.
         * LDF decides about SVS status.
         *  */
        if ((DFES_chkSt[idxEntry] & DFES_CYC_CURLDF_MSK) > 0u)
        {
            SrvB_SetBitU8(&mx17stEntry, DFES_ST_ENTRY_SVS_POS);
        }
        else
        {
            SrvB_ClrBitU8(&mx17stEntry, DFES_ST_ENTRY_SVS_POS);
        }
    }
    else if (DFES_ctManuDef[idxEntry] == 0u)
    {
        SrvB_SetBitU8(&mx17stEntry, DFES_ST_ENTRY_SVS_POS);
    }
    else if (DFES_ctManuOk[idxEntry] == 0u)
    {
        SrvB_ClrBitU8(&mx17stEntry, DFES_ST_ENTRY_SVS_POS);
    }
    else
    {
        /* invalid branch because initialization starts with DFES_ctManuOk=0,
         * clear SVS status for robustness only */
        SrvB_ClrBitU8(&mx17stEntry, DFES_ST_ENTRY_SVS_POS);
    }

    return(mx17stEntry);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
