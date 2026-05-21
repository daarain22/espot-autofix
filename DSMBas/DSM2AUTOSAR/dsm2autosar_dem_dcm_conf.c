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
#include "common.h"                       /* Project definitions                                */
#include "dsm2autosar_dem_inf.h"            /* Own module interface header                        */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#ifndef DSM2AUTOSAR_SECFCM_SC
    #error >>>> 'DSM2AUTOSAR_SECFCM_SC' undefined!
#endif

#if (DSM2AUTOSAR_SECFCM_SC > 0)
    #if (DSM2AUTOSAR_SECFCM_SC != 1)
        #error >>>> If secondary memory is supported, currently only 'DSM2AUTOSAR_SECFCM_SC = 1' supported!
    #endif
#endif

#ifndef DSM2AUTOSAR_ASWPF_SC
    #error >>>> 'DSM2AUTOSAR_ASWPF_SC' undefined!
#endif


/*
 *************************************************************************************************
 * Variables
 *************************************************************************************************
 */

/* additional bit array for DTCFilter flags
 * DCM user protocol serializes the access, locking is not necessary */

#define DEM_START_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"
static uint16 DFC_stFilter[DSM_NUM_DFC_ADD_BITS];
#define DEM_STOP_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"

/* array to memorize entries to be deleted but already with erased status
 * (e.g. for self healing entries); index parallel to DFES_numDFC[] */
#if (DSM2AUTOSAR_SECFCM_SC > 0)

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint16, Dem_event_m2d[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

#endif

/**
 ***************************************************************************************************
 * Returns the DGS-DSM debounce method used by a DFC.
 * This function is reentrant.
 *
 * \param   numDfc      - ID of the DFC
 * \return  debounce method of the DFC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint getDebMode(uint numDfc)
{
    uint debMode;       /* return value */
    if (numDfc < DSM_ctCfgPreDebTiMax)
    {
        /* Debounce method "Time in row" */
        debMode = TIME_IN_ROW;
    }
    else if (numDfc < DSM_ctCfgPreDebEvntMax)
    {
        /* Debounce method "Event in row" */
        debMode = EVENT_IN_ROW;
    }
    else if (numDfc < DSM_ctCfgPreDebTiUDMax)
    {
        /* Debounce method "Time up/down" */
        debMode = TIME_UP_DOWN;
    }
    else if (numDfc < DSM_ctCfgPreDebEvntUDMax)
    {
        /* Debounce method "Event up/down" */
        debMode = EVENT_UP_DOWN;
    }
    else if (numDfc < DSM_ctCfgPreDebTiUDSmMax)
    {
        /* Debounce method ""Time up/down small"" */
        debMode = TIME_UP_DOWN_SMALL;
    }
    else if (numDfc < DSM_ctCfgPreDebEvntUDSmMax)
    {
        /* Debounce method "Event up/down small" */
        debMode = EVENT_UP_DOWN_SMALL;
    }
    else if (numDfc < DSM_ctCfgPreDebTiSmMax)
    {
        /* Debounce method "Time in row small" */
        debMode = TIME_IN_ROW_SMALL;
    }
    else if(numDfc < DSM_ctCfgPreDebEvntSmMax)
    {
        /* Debounce method "Event in row small" */
        debMode = EVENT_IN_ROW_SMALL;
    }
    else
    {
        /* no debounce  or native  - how to distinguish? */
        debMode = NO_DEBOUNCE;
    }
    return debMode;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return the DGS-DSM DFC datatype corresponding to a Dem event ID (only the part corresponding to
 * the sequential number, after omitting the nibble corresponding to debounce mode encoding)
 * This function is reentrant.
 *
 * \param   Dem event ID (excluding the part the encodes the debounce method)
 * \return  corresponding DSM-DFC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
DSM_DFCType numEvent2DfcType(uint numEvent)
{
    DSM_DFCType dfc;

    /* Copy into dfc structure */
    dfc.id      = (uint16) numEvent;
    dfc.debmode = (uint16) getDebMode(numEvent);

    return dfc;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
/**
 ***************************************************************************************************
 * Return the DGS-DSM DFC datatype corresponding to a Dem event ID (only the part corresponding to
 * the sequential number, after omitting the nibble corresponding to debounce mode encoding)
 * This function is reentrant.
 *
 * \param   Dem event ID (excluding the part the encodes the debounce method)
 * \return  corresponding DSM-DFC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (0) /* currently not necessary */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_EventIdType numEvent2EventIdType(uint numEvent)
{
    Dem_EventIdType eventId;

    /* ! must be same eventId algorithm as in configuration process ! */
    eventId = (numEvent | ( (getDebMode(numEvent)) << 12 ) );

    return eventId;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif

 /*
 ***************************************************************************************************
 * configuration interface of dsm2autosar
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Return event of DTC
 *
 * mapping from dtc to event, requires a search loop over all DFCs,
 * as long as there is no mapping structure from dtc to event.
 *
 * \param   dtc
 * \return  internal event
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint getEventOfDTC (uint32 dtc, uint8 DTCFormat)
{
    const uint16 * DFES_ptrDTC;     /* Pointer to the DTC table  */
    uint32  dtcEvent;
    uint    loopEvent;

    if (DEM_DTC_FORMAT_UDS == DTCFormat)
    {
        DFES_ptrDTC = DFES_GetDTC(DFES_DTC_TAB_CUST);
    }
    else
    {
        DFES_ptrDTC = DFES_GetDTC(DFES_DTC_TAB_CARB);
    }

    for (loopEvent = FIRST_VALID_EVENT; loopEvent < LAST_INVALID_EVENT; loopEvent++)
    {
        /* do not call getDTCOfEvent() or Dem_GetDTCOfEvent() to save runtime */

        dtcEvent = (uint32)DFES_ptrDTC[loopEvent];

        /* byte order is specified by Dem277
           for OBD
           byte3    byte2       byte1       byte0
           unused   highByte    lowByte     unused
        */
        dtcEvent = dtcEvent << 8;

        if (DEM_DTC_FORMAT_UDS == DTCFormat)
        {
            /* for non OBD
               byte3    byte2       byte1           byte0
               unused   highByte    MiddleByte      lowByte
             */
            uint dtcType;
            dtcType = DFES_GetDFCTyp(loopEvent);
            dtcEvent = dtcEvent | (uint32)dtcType;
        }

        if (dtcEvent == dtc)
        {
            return(loopEvent);
        }
    }

    /* dtc has not been found !!! --> Det ? */
    return(INVALID_EVENT);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Return DFESEntry of DTC (not found = IDX_NOT_VALID)
 *
 * Because getEventOfDTC() requires too much runtime at DGS, the reduced search in DFES
 * is also supported e.g. for Dem_GetFreezeFrameDataByDTC(), Dem_GetExtendedDataRecordByDTC()
 *
 *
 * \param   dtc
 * \param   DTCOriginMsk either DEM_ORIGIN_PRIMARY or DEM_ORIGIN_MIRROR or DEM_ORIGIN_SECONDARY
 *          but bit combination is not supported
 * \param   StrtIdx the search begins with it
 * \return  idxFES or IDX_NOT_VALID
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint getDFESEntryOfDTC (uint32 dtc, uint8 DTCOriginMsk, uint8 StrtIdx, uint8 DTCFormat)
{
    const uint16 * DFES_ptrDTC;     /* Pointer to the DTC table  */
    uint32 dtcEntry = 0xFF000000;
    uint idxEntry;
    uint numDFC;
    uint8 statusEntry;
    #if (DSM2AUTOSAR_SECFCM_SC > 0)
    bool tempSecFCM;
    #endif

    if (DEM_DTC_FORMAT_UDS == DTCFormat)
    {
        DFES_ptrDTC = DFES_GetDTC(DFES_DTC_TAB_CUST);
    }
    else
    {
        DFES_ptrDTC = DFES_GetDTC(DFES_DTC_TAB_CARB);
    }

    /* search corresponding DFES entry */
    for(idxEntry = StrtIdx; idxEntry < (uint) DFES_numEntries  ; idxEntry++)
    {
        /* do not call getDTCOfEvent() or Dem_GetDTCOfEvent() to save runtime */

        /* The data consistency for information spread across different variables can be ensured using
         * lock in both read and write accesses. But since the write operation in DFES does away with
         * the lock, using locks only for reading makes no sense. Besides, the next statements
         * (eg: IsEntrySecFCM) also read information from DFES. So, multiple access to same information
         * source makes it impossible to ensure data consistency. */
        statusEntry = DFES_stEntry[idxEntry];
        numDFC = DFES_numDFC[idxEntry];

        /* Mask other bits which are not relevant for entry state */
        statusEntry = SrvB_GetBitFieldU8(statusEntry, DFES_ST_ENTRY_POS, DFES_ST_ENTRY_LEN);

#if (DSM2AUTOSAR_SECFCM_SC > 0)
        /* The function IsEntrySecFCM also accesses DFES data internally. This can result in possible
         * data inconsistencies due to multiple reads on the same data which can not be avoided */
        tempSecFCM = IsEntrySecFCM(idxEntry);
#endif
        /* search condition derived from DTCOriginMsk */
        if(  (   (DTCOriginMsk == DEM_ORIGIN_PRIMARY)
              && (statusEntry >= DFES_ST_ENTRY_MAN_ERR)
#if (DSM2AUTOSAR_SECFCM_SC > 0)
              &&(tempSecFCM == 0 )
#endif
              )
           || (   (DTCOriginMsk == DEM_ORIGIN_MIRROR)
               && (statusEntry == DFES_ST_ENTRY_PRIV_HISTORY))

#if (DSM2AUTOSAR_SECFCM_SC > 0)
           || (   (DTCOriginMsk == DEM_ORIGIN_SECONDARY)
               && (tempSecFCM > 0 ))
#endif
           )

        {
            dtcEntry = (uint32)DFES_ptrDTC[numDFC];

            /* byte order is specified by Dem277
               for OBD
               byte3    byte2       byte1       byte0
               unused   highByte    lowByte     unusded
            */
            dtcEntry = dtcEntry << 8;

            if (DEM_DTC_FORMAT_UDS == DTCFormat)
            {
                /* for non OBD
                   byte3    byte2       byte1           byte0
                   unused   highByte    MiddleByte      lowByte
                 */
                uint dtcType;
                dtcType = DFES_GetDFCTyp(numDFC);
                dtcEntry = dtcEntry | (uint32)dtcType;
            }

            if (dtcEntry == dtc)
            {
                return(idxEntry);
            }
        }
    }

    return(IDX_NOT_VALID);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

#if (DSM2AUTOSAR_DCMIF_SC == 1)
/**
 ***************************************************************************************************
 * Return DFESEntry of DTC (not found = IDX_NOT_VALID)
 *
 * Because getEventOfDTC() requires too much runtime at DGS, the reduced search in DFES
 * is also supported e.g. for Dem_GetFreezeFrameDataByDTC(), Dem_GetExtendedDataRecordByDTC()
 *
 *
 * \param   dtc
 * \param   DTCOriginMsk
 * \param   StrtIdx the search begins with it
 * \return  idxFES or IDX_NOT_VALID
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint getEntryIdxOfDTC (uint32 dtc, uint8 DTCOriginMsk, uint8 StrtIdx, uint8 DTCFormat)
{
    const uint16 * DFES_ptrDTC;     /* Pointer to the DTC table  */
    uint32 dtcEntry = 0xFF000000;
    uint idxEntry;
    uint numDFC;
    uint8 statusEntry;
    uint8 idxSeq;       /* Variable to hold sequence of entry          */
    uint8 tempidxEntry; /* variable to hold index of entry temporarily */

    /* Assign default values to local variables */
    idxSeq = 0;
    tempidxEntry = IDX_NOT_VALID;
    /* No need to check for DTC origin as it is made sure that origin is primary */
    PARAM_UNUSED(DTCOriginMsk);

    if (DEM_DTC_FORMAT_UDS == DTCFormat)
    {
        DFES_ptrDTC = DFES_GetDTC(DFES_DTC_TAB_CUST);
    }
    else
    {
        DFES_ptrDTC = DFES_GetDTC(DFES_DTC_TAB_CARB);
    }

    /* search corresponding DFES entry */
    for(idxEntry = StrtIdx; idxEntry < (uint) DFES_numEntries  ; idxEntry++)
    {
        /* do not call getDTCOfEvent() or Dem_GetDTCOfEvent() to save runtime */

        /* The data consistency for information spread across different variables can be ensured using
         * lock in both read and write accesses. But since the write operation in DFES does away with
         * the lock, using locks only for reading makes no sense. Besides, the next statements
         * also read information from DFES. So, multiple access to same information
         * source makes it impossible to ensure data consistency. */
        statusEntry = DFES_stEntry[idxEntry];
        numDFC = DFES_numDFC[idxEntry];

        /* Mask other bits which are not relevant for entry state */
        statusEntry = SrvB_GetBitFieldU8(statusEntry, DFES_ST_ENTRY_POS, DFES_ST_ENTRY_LEN);

        /* Process entry only if it active or self erased        */
        /* Non self erased entries processing is prvented using  */
        /* aged DTC status and it is accessed through API        */
        if((statusEntry >= DFES_ST_ENTRY_MAN_ERR)
            || ((statusEntry == DFES_ST_ENTRY_PRIV_HISTORY)
            && (DFESObsvr_IsAgedDTC((uint8)idxEntry) != FALSE)))
        {
            dtcEntry = (uint32)DFES_ptrDTC[numDFC];

            /* byte order is specified by Dem277
               for OBD
               byte3    byte2       byte1       byte0
               unused   highByte    lowByte     unusded
            */
            dtcEntry = dtcEntry << 8;

            if (DEM_DTC_FORMAT_UDS == DTCFormat)
            {
                /* for non OBD
                   byte3    byte2       byte1           byte0
                   unused   highByte    MiddleByte      lowByte
                 */
                uint dtcType;
                dtcType = DFES_GetDFCTyp(numDFC);
                dtcEntry = dtcEntry | (uint32)dtcType;
            }

            if (dtcEntry == dtc)
            {
                /* Check is entry active? */
                if (statusEntry >= DFES_ST_ENTRY_MAN_ERR)
                {
                    /* Active entry found, return it */
                    return(idxEntry);
                }
                /* Sequence index is checked to find latest entry */
                else if (DFES_idxSequence[idxEntry] >= idxSeq)
                {
                    /* Copy index sequence of latest entry */
                    idxSeq = DFES_idxSequence[idxEntry];
                    /* Take temporary copy of index        */
                    tempidxEntry = (uint8)idxEntry;
                }
                else
                {
                    /* do nothing */
                }
            }
        }
    }

    /* return if the entry is not found */
    /* Invalid will be returned if the index is not found */
    /* if latest aged DTC is found, return that */
    return(tempidxEntry);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif

/**
 ***************************************************************************************************
 * Return DTC of event
 *
 * mapping from event to dtc, should be used for Dem_GetDTCOfEvent, too.
 *
 * \param   event
 * \return  dtc
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint32 getDTCOfEvent (uint event, uint8 DTCFormat)
{
    const uint16 * DFES_ptrDTC;     /* Pointer to the DTC table  */
    uint32 dtc;
    uint dtcType = 0;

    /* Dem_GetDTCOfEvent() must not have a different implementation  */

    if (DEM_DTC_FORMAT_UDS == DTCFormat)
    {
        DFES_ptrDTC = DFES_GetDTC(DFES_DTC_TAB_CUST);
    }
    else
    {
        DFES_ptrDTC = DFES_GetDTC(DFES_DTC_TAB_CARB);
    }

    dtc = (uint32)DFES_ptrDTC[event];

    /* byte order is specified by Dem277
       for OBD
       byte3    byte2       byte1       byte0
       unused   highByte    lowByte     unused
    */
    dtc = dtc << 8;

    if (DEM_DTC_FORMAT_UDS == DTCFormat)
    {
        /* for non OBD
           byte3    byte2       byte1           byte0
           unused   highByte    MiddleByte      lowByte        */

        dtcType = DFES_GetDFCTyp(event);
        dtc = dtc | (uint32)dtcType;
    }

    return(dtc);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return DTCGroup of event in internal bit mask format (each bit one group)
 *
 * return the configured DTCGroup of event.
 *
 * \param   event
 * \return  dtc
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint getDTCGroupMskOfEvent (uint event)
{
#if (DSMCONF_SUPGLBDTCGROUP == 1)
    PARAM_UNUSED(event);
    return (DFC_DtcGroup_C);
#else
    return ( (&(DFC_DtcGroup.DFC_Unused_C))[event] );
#endif
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return DTCStatus according ISO 14229
 *
 * the internal instance of DFES is the event, the event has status
 * information according ISO 14229 DTCStatus
 *
 * \param   event
 * \return  DTCStatus of event
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint8 getDTCStatusOfEvent (uint event)
{
#if (DEM_ENV_CONFIG == DEM_ENV_CONFIG_DGS)
    uint   stDFC;                                      /* Copy of DSM internal DFC Status byte    */
    uint   stMem;                                      /* Flag to indicate FCM entry existence    */
    uint   idx;                                        /* Index in the DFES memory                */
    uint   stEntry;                                    /* Entry status                            */
    uint   stCheck;                                    /* State machine Check                     */
    uint8  dtcSt;

    /* Initialization */
    dtcSt = 0;
    idx = IDX_NOT_VALID;
    stEntry = DFES_ST_ENTRY_PRIV_EMPTY;
    stCheck = DFES_ST_CHECK_OK_INI;

    DSM_LCK_START();
    /* (stDFC + stMem) consistency is necessary */
    stDFC = DFC_st[event];
    stMem   = DFC_GetStMem(event);
    DSM_LCK_END();

    /* Check for Pending or Confirmed DTC only if it exists for this DFC in DFES memory           */
    if(stMem > 0u)
    {
        idx = DFES_ConvChkNum2Idx(event);             /* Get FCM index for given fault number    */

        if ( idx != IDX_NOT_VALID)                     /* Check only if the index is a Valid one  */
        {
            /* reduce to status for entry state */
            stEntry = (uint) SrvB_GetBitFieldU8(DFES_stEntry[idx],
                                                DFES_ST_ENTRY_POS,
                                                DFES_ST_ENTRY_LEN);

            /* reduce to status for fault check state */
            stCheck = DFES_stChk[idx] & DFES_ST_CHECK_MSK;


            /* entry state must exceed DFES_ST_ENTRY_PRIV_ALLOC_FRZ */
            if (stEntry <= DFES_ST_ENTRY_PRIV_ALLOC_FRZ)
            {
                idx = IDX_NOT_VALID;                   /* set idx to invalid to reject entry      */
            }
        }
    }

    if(idx != IDX_NOT_VALID)                           /* Check only if the index is a Valid one  */
    {
        /* Bit 1 :  test failed in this operating cycle */
        if( ( (stCheck == DFES_ST_CHECK_OK_HEALED) ||
              (stCheck == DFES_ST_CHECK_ERR_DEB)   )  &&
            ((stDFC & DSM_ST_CHECK_INT_TST_MSK) > 0u) )
        {
            dtcSt |= DEM_STEVENT_TFTMC_MSK;
        }

        /* Bit 2 :  pending DTC  */
        /* Pending is reported if fault in Pending or Confirmed or in Confirmed Pending state */
        if( (stEntry == DFES_ST_ENTRY_LEG_PEN) ||
            (stEntry == DFES_ST_ENTRY_LEG_CONF)||
            (stEntry == DFES_ST_ENTRY_LEG_CONF_PEN))
        {
            dtcSt |= DEM_STEVENT_PDTC_MSK;
        }

        /* Bit 3 :  confirmed DTC */
        /* Confirmed DTC is set if the fault is in Confirmed or Confirmed
           Pending or Confirmed Healing or Confirmed and aging            */
        if( (stEntry == DFES_ST_ENTRY_LEG_CONF)||
            (stEntry == DFES_ST_ENTRY_LEG_CONF_PEN)||
            (stEntry == DFES_ST_ENTRY_LEG_CONF_HEAL)||
            (stEntry == DFES_ST_ENTRY_LEG_CONF_AGE))
        {
            dtcSt |= DEM_STEVENT_CDTC_MSK;
        }

        /* Bit 7 : DTCWarningLampCalibrationStatus - Error  entries illuminating the MIL lamp */
        /* MIL and SVS are considered (blinking and continous) */
        if(((uint)DFES_OutLamps[idx] & ( DFES_ST_LAMP_OUT_MIL
                                       | DFES_ST_LAMP_OUT_MIL_BLINK
                                       | DFES_ST_LAMP_OUT_SVS
                                       | DFES_ST_LAMP_OUT_SVS_BLINK) ) > 0u)
        {
            /* Set status 'bit 7 : warningIndicatorRequested' */
            dtcSt |= DEM_STEVENT_WIR_MSK;
        }
    }
    else /* No Error entry exists in memory  or Error pre-empted by high prior. errors or Class 0 */
    {
        /* Bit 1 :  test failed in this operating cycle
           Full support not possible without a DFES entry when the fault heals after
           having been confirmed earlier in the cycle */
        if( (stDFC & (DSM_ST_CHECK_INT_TST_MSK | DSM_ST_CHECK_INT_LDF_MSK))
                  == (DSM_ST_CHECK_INT_TST_MSK | DSM_ST_CHECK_INT_LDF_MSK) )
        {
            dtcSt |= DEM_STEVENT_TFTMC_MSK; /* Set Bit 1 */
        }
    }

    /* Bit 0 : test failed bit implemented as per Autosar definistion */
    if ((stDFC & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
    {
        dtcSt |= DEM_STEVENT_TF_MSK;
    }

    /* Bit 4 : test not completed since last clear */
    /* Check Test Since Clear or Fault Since Clear */
    if( (stDFC & (DSM_ST_CHECK_INT_TSC_MSK | DSM_ST_CHECK_INT_FSC_MSK)) == 0u)
    {
        /* Set status bit 4 : test not completed since last clear */
        dtcSt |= DEM_STEVENT_TNCSLC_MSK;
    }

    /* Bit 5 : test failed since last clear */
    if((stDFC & DSM_ST_CHECK_INT_FSC_MSK) > 0u )
    {
        /* Set status 'bit 5 : test failed since last clear' */
        dtcSt |= DEM_STEVENT_TFSLC_MSK;
    }

    /* Bit 6 : test not completed this operating cycle */
    /* Check for Tested Flag */
    if((stDFC & DSM_ST_CHECK_INT_TST_MSK) == 0u )
    {
        /* Set status 'bit 6 : test not completed this monitoring cycle' */
        dtcSt |= DEM_STEVENT_TNCTMC_MSK;
    }

    return (dtcSt);

#else
    PARAM_UNUSED(event);

    return (0);
#endif


}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return DTCSeverity from configuration
 *
 * the internal instance of DFES is the event
 *
 * \param   event
 * \return  DTCSeverity
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint8 getDTCSeverityOfEvent (uint event)
{
#if (DSMCONF_SUPGLBDTCSEVERITY == 1)
    PARAM_UNUSED(event);
    return (DFC_DtcSeverity_C);
#else
    return ( (&(DFC_DtcSeverity.DFC_Unused_C))[event] );
#endif
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return DTC FunctionalUnit from configuration
 *
 * the internal instance of DFES is the event
 *
 * \param   event
 * \return  value of fault detection counter
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint8 getDTCFuncUnitOfEvent (uint event)
{
#if (DSMCONF_SUPGLBDTCFUNCUNIT == 1)
    PARAM_UNUSED(event);
    return (DFC_DtcFuncUnit_C);
#else
    return ( (&(DFC_DtcFuncUnit.DFC_Unused_C))[event] );
#endif
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Mark a particular event as result for filter output
 * The function is not reentrant. But no lock necessary for updating DFC_stFilter[] since it is
 * updated by a single actor Dem_DTCFilterProc (via setDTCFilterMark() and clrAllDTCFilterMarks())
 *
 * \param   dtc
 * \return  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void setDTCFilterMark (uint event)
{
    /* one bit per event - Read-Update-Write sequence done without lock since the access to
     * DFC_stFilter[] is assumed to be serialized always */
    (DFC_stFilter[((event) >> 4u)]) |= (uint16)(1 << ((event) & 0xFu));
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return whether event has been marked for output of filter request
 * No need to access DFC_stFilter[] under lock since this function is called by a single actor
 * getNextFilteredEvent() and only when the writing actor is not running.
 *
 * \param   dtc
 * \return  TRUE if event matches to last filter request
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool getDTCFilterMark (uint event)
{
    /* one bit per event */
    return ((bool)((((DFC_stFilter[((event) >> 4u)]) >> ((event) & 0x0Fu)) & 0x01u) > 0u));
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Clear all filter marks at start of the new request.
 * No lock necessary for updating DFC_stFilter[] since it is updated by a single actor Dem_DTCFilterProc
 * (via setDTCFilterMark() and clrAllDTCFilterMarks())
 * \param   void
 * \return
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void clrAllDTCFilterMarks (void)
{
    /* clear all bits */
    uint idx;

    for (idx = 0; idx < DSM_NUM_DFC_ADD_BITS; idx++ )
    {
        DFC_stFilter[(idx)] = 0;
    }
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Clear task container of Dem
 *
 * necessary because AUTOSAR OS does not support _fcmclr task
 *
 * \param
 * \param
 * \return
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void Dem_Clear(void)
{
    /* clear task runs at DGS so only AUTOSAR stuff for DGS here */

    /* starts all necessary clear processes */
    /* reset PIDs */

    /* TODO clear ESPhev DTC states */

    /* TODO DemInitMonitorForEvent, status change callbacks in AR */

    /* clear task runs at DGS */
    //DFES_Clear(); /* clear DFES entries and DFC_st, must be last in FMHOBD */
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return OBD PID $01, OBD complete status since last clear
 *
 * \param
 * \return  Std_ReturnType
 * \retval  *PID01value
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_DcmReadDataOfPID01 (
                            uint8* PID01value)
{
    uint32         xPId1;
    Std_ReturnType retVal;


    retVal = E_OK;

    /* Assuming single read of DSMRdy_xPId1to be atomic */
    xPId1 = DSMRdy_xPId1;

    /* DSMRdy_xPId1 is a 4 byte value, byte A is MSB at array pos[0] */
    *PID01value       = (uint8)((xPId1 >> 24) & 0xFF);
    /* MISRA RULE 17.4 VIOLATION: pointer arithmetic because of AUTOSAR interface */
    *(PID01value + (1 * sizeof(*PID01value))) = (uint8)((xPId1 >> 16) & 0xFF);
    /* MISRA RULE 17.4 VIOLATION: pointer arithmetic because of AUTOSAR interface */
    *(PID01value + (2 * sizeof(*PID01value))) = (uint8)((xPId1 >> 8) & 0xFF);
    /* MISRA RULE 17.4 VIOLATION: pointer arithmetic because of AUTOSAR interface */
    *(PID01value + (3 * sizeof(*PID01value))) = (uint8)((xPId1 >> 0) & 0xFF);

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return OBD PID $21, km with MIL on
 *
 * \param
 * \return  Std_ReturnType
 * \retval  *PID21value
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_DcmReadDataOfPID21 (
                            uint8* PID21value)
{
    Std_ReturnType retVal;
    uint32 valBuf;

    retVal = E_OK;

    /* DSMDur_ctPID21h is a 4 byte value but PID $21 is only 2 bytes,
    use DGS Signals for uint16 conversion,
    byte A is MSB at array pos[0] */
    valBuf = Signals_Get((Signals_Num_t)SIGNALS_PID21h, SIGNALS_NORM_DIA);
    *PID21value       = (uint8)((valBuf >> 8) & 0xFF);
    /* MISRA RULE 17.4 VIOLATION: pointer arithmetic because of AUTOSAR interface */
    *(PID21value + (1 * sizeof(*PID21value))) = (uint8)((valBuf >> 0) & 0xFF);

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return OBD PID $30, number of WarmUpCycles since last clear
 *
 * \param
 * \return  Std_ReturnType
 * \retval  *PID30value
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_DcmReadDataOfPID30 (
                            uint8* PID30value)
{
    Std_ReturnType retVal;

    retVal = E_OK;

    /* Single read of DSMAUX_ctWUC assumed to be atomic */
    *PID30value = DSMAUX_ctWUC;

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return OBD PID $31, km since last fault clear
 *
 * \param
 * \return  Std_ReturnType
 * \retval  *PID31value
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_DcmReadDataOfPID31 (
                            uint8* PID31value)
{
    Std_ReturnType retVal;
    uint32 valBuf;

    retVal = E_OK;

    /* DSMDur_ctPID31h is a 4 byte value but PID $31 ist only 2 bytes,
    use DGS Signals for uint16 conversion,
    byte A is MSB at array pos[0] */
    valBuf = Signals_Get((Signals_Num_t)SIGNALS_PID31h, SIGNALS_NORM_DIA);
    *PID31value       = (uint8)((valBuf >> 8) & 0xFF);
    /* MISRA RULE 17.4 VIOLATION: pointer arithmetic because of AUTOSAR interface */
    *(PID31value + (1 * sizeof(*PID31value))) = (uint8)((valBuf >> 0) & 0xFF);

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return OBD PID $41, OBD complete status this monitoring cycle
 *
 * \param
 * \return  Std_ReturnType
 * \retval  *PID41value
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_DcmReadDataOfPID41 (
                            uint8* PID41value)
{
#if (DSMRDY_SUPPID41_SY > 0)
    uint32          xPId41;
#endif
    Std_ReturnType  retVal;

    retVal = E_OK;

#if (DSMRDY_SUPPID41_SY > 0)
    /* Take a copy of PID$41. assuming atomic read --> no lock used */
    xPId41 = DSMRdy_xPId41;

    /* DSMRdy_xPId41 is a 4 byte value, byte A is MSB at array pos[0] */
    *PID41value       = (uint8)((xPId41 >> 24) & 0xFF);
    /* MISRA RULE 17.4 VIOLATION: pointer arithmetic because of AUTOSAR interface */
    *(PID41value + (1 * sizeof(*PID41value))) = (uint8)((xPId41 >> 16) & 0xFF);
    /* MISRA RULE 17.4 VIOLATION: pointer arithmetic because of AUTOSAR interface */
    *(PID41value + (2 * sizeof(*PID41value))) = (uint8)((xPId41 >> 8) & 0xFF);
    /* MISRA RULE 17.4 VIOLATION: pointer arithmetic because of AUTOSAR interface */
    *(PID41value + (3 * sizeof(*PID41value))) = (uint8)((xPId41 >> 0) & 0xFF);

#else
    *PID41value = *PID41value;  /* to avoid MISRA warning */
    retVal = E_NOT_OK;
#endif
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return OBD PID $4D, time with MIL on
 *
 * \param
 * \return  Std_ReturnType
 * \retval  *PID4Dvalue
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_DcmReadDataOfPID4D (
                            uint8* PID4Dvalue)
{
    Std_ReturnType retVal;
#if (DSMDUR_SUPPID4D_SC > 0)
    uint32 valBuf;
#endif

    retVal = E_OK;

#if (DSMDUR_SUPPID4D_SC > 0)
    /* byte A is MSB at array pos[0] */
    valBuf = Signals_Get((Signals_Num_t)SIGNALS_PID4Dh, SIGNALS_NORM_DIA);
    *PID4Dvalue       = (uint8)((valBuf >> 8) & 0xFF);
    /* MISRA RULE 17.4 VIOLATION: pointer arithmetic because of AUTOSAR interface */
    *(PID4Dvalue + (1 * sizeof(*PID4Dvalue))) = (uint8)((valBuf >> 0) & 0xFF);
#else
    *PID4Dvalue = *PID4Dvalue; /* to avoid MISRA warning */
    retVal = E_NOT_OK;
#endif

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return OBD PID $4E, time since last fault clear
 *
 * \param
 * \return  Std_ReturnType
 * \retval  *PID4Evalue
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_DcmReadDataOfPID4E (
                            uint8* PID4Evalue)
{
    Std_ReturnType retVal;
#if (DSMDUR_SUPPID4E_SC > 0)
    uint32 valBuf;
#endif

    retVal = E_OK;

#if (DSMDUR_SUPPID4E_SC > 0)

    /* byte A is MSB at array pos[0] */
    valBuf = Signals_Get((Signals_Num_t)SIGNALS_PID4Eh, SIGNALS_NORM_DIA);
    *PID4Evalue       = (uint8)((valBuf >> 8) & 0xFF);
/* MISRA RULE 17.4 VIOLATION: pointer arithmetic because of AUTOSAR interface */
    *(PID4Evalue + (1 * sizeof(*PID4Evalue))) = (uint8)((valBuf >> 0) & 0xFF);
#else
    *PID4Evalue = *PID4Evalue;  /* To avoid MISRA warning */
    retVal = E_NOT_OK;
#endif

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return OBD PID $1C, certified OBD requirements
 *
 * \param
 * \return  Std_ReturnType
 * \retval  *PID1Cvalue
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_DcmReadDataOfPID1C (
                            uint8* PID1Cvalue)
{
    Std_ReturnType retVal;

    *PID1Cvalue = *PID1Cvalue;  /* To avoid MISRA warning */
    retVal = E_NOT_OK;

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * To fill visibility buffer for secondary memory according to the visibility criteria
 * the result is not sorted
 *
 *
 * \param   ptVis  = pointer to visibility buffer
 * \return  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (DSM2AUTOSAR_SECFCM_SC > 0)
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void setVisOfDTCSecFCM ( DFES_VisType* ptVis )
{
    uint event;
    uint idxEntry;

    ptVis->count = 0;

    /* Search for all entries */
    for(idxEntry = 0; idxEntry < (uint) DFES_numEntries  ; idxEntry++)
    {
        event = DFES_numDFC[idxEntry];
        if ((event >= FIRST_VALID_EVENT) && (event < LAST_INVALID_EVENT))
        {
            if( IsEntrySecFCM ( idxEntry) > 0 )

            {
                ptVis->buffer[ptVis->count] = (uint8) idxEntry;
                ptVis->count++;
            }
        }
        else
        {
            ;
            /* invalid or deleted DFCs */
        }

    }

}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif


/**
 ***************************************************************************************************
 * To check if an entry meets the necessary condition of secondary memory
 *
 *
 * \param   idxEntry = index of entry
 * \return  true if the entry is visible as secondary memory
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (DSM2AUTOSAR_SECFCM_SC > 0)
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool IsEntrySecFCM (uint idxEntry)
{
    bool retVal = FALSE;

#if (DSM2AUTOSAR_SECFCM_SC ==1 )
    DFES_stEntryType2 stDFESEntry;
    uint event;
    uint8 stEntry;

    /* the interface DFES_VisSet() cannot be applied efficiently with the given
        conditions listed below; additional info for each FES entry is needed */

    if(idxEntry < (uint) DFES_numEntries)               /* valid index                                   */
    {
        event = DFES_numDFC[idxEntry];

        if (event != INVALID_EVENT)
        {
            /* fetch status of this entry */
            DFES_CopyIntEntryToStEntryType2(idxEntry, &stDFESEntry);

            stEntry = (stDFESEntry.stEntry & 0x0F);

            if ((stEntry == (uint8) DFES_ST_ENTRY_MAN_ERR)
                    /* Entries under debouncing */
                    ||
                    ((((stEntry == (uint8) DFES_ST_ENTRY_PRIV_HISTORY)
                            &&
                            (stDFESEntry.ctDel == 0))           /* Entries erased per self healing */
                          ||
                       (IsEventSecFCM(event) == TRUE))          /* Entries's class visibility calibrated as ServiceLow or DOBD relevant */
                      && (Dem_event_m2d[idxEntry] !=event))     /* --> Single read of Dem_event_m2d assumed atomic */
                                                                /*Secondary entries excluding "tester delete requested" events*/
            )
#endif
            {
                retVal = TRUE;
            }
        }
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif


/**
 ***************************************************************************************************
 * To check if an event meets the class condition of secondary memory, independent of its
 * existence in DFES entry
 *
 * \param   event
 * \return  true if the event is potentially visible as secondary memory
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (DSM2AUTOSAR_SECFCM_SC > 0)
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool IsEventSecFCM (uint event)
{
    bool retVal = FALSE;
    uint prioCls;    /* priority of the DFC class */

    if (event != INVALID_EVENT)
    {
        prioCls = SrvB_GetBitFieldU8(DFES_GetPrio(DFES_GetFltCls(event))
                    , DFES_CAL_PRIO_HI_LO_POS       /* start with bit 3 */
                    , DFES_CAL_PRIO_RELEVANT_LEN);

        if ( (DFES_PrioToVis[prioCls] == DFES_VIS_CLS_SERVICE_LOW )
                /* Entries's class visibility calibrated as ServiceLow  */
#if (DSM_DOBD_SC > 0)
                ||
                (IsEventDOBD(event))
                /* Entries storing a DOBD event */
#endif
            )
        {
            retVal = TRUE;
        }
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif

/**
 ***************************************************************************************************
 * To check if an entry is Active, irrespective of whether its secondary or Primary
 * Active means associated MEM-flag and "something" is stored (PDTC, shadow ...)
 *
 * \param   entry
 * \return  true if the entry is active
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (DSM2AUTOSAR_SECFCM_SC > 0)
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool IsEntryActive (uint idxEntry)
{
    bool retVal = FALSE;

    if(idxEntry < (uint) DFES_numEntries)               /* valid index                                   */
    {
        if( DFES_entrySt[idxEntry] > DFES_ENTRYST_ERASED )
         /* entry having an active state*/
        {
            retVal = TRUE;
        }
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif


/**
 ***************************************************************************************************
 * To check if an event is a DOBD DTC
 *
 * \param   event
 * \return  true if the event is a DOBD DTC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (DSM2AUTOSAR_SECFCM_SC > 0)
#if (DSM_DOBD_SC > 0)
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool IsEventDOBD (uint event)
{
    bool retVal = FALSE;

    if (event != INVALID_EVENT)
    {
        if (DFES_FltPara_DOBD( DFES_GetFltCls(event) ) > 0u)
        {
            retVal = TRUE;
        }
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif
#endif

/**
 ***************************************************************************************************
 * To filter DTC matching the filter criteria
 *
 * \param       ptVis = pointer to the decentral visibility buffer
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if(DSM2AUTOSAR_DCMIF_SC == 1)
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void Dem_Filter(DFES_VisType *ptVis)
{
    uint8 idx;           		/* loop index 		   */
    DFES_VisType temp_filter;	/* Temporary structure */

    /* Initialise local variables */
    temp_filter.count = 0;

    for(idx = 0; idx < ptVis->count; idx++)
    {
        /* Check for DTC to be filtered */
        if(isDTCfiltered(DFES_numDFC[ptVis->buffer[idx]]) == FALSE)
        {
            /* Update filtered values in temporary structure */
            temp_filter.buffer[temp_filter.count] = ptVis->buffer[idx];
            temp_filter.count++;
        }
    }
    /* Copy back to required structure */
    *ptVis = temp_filter;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif

/**
 ***************************************************************************************************
 * To check for any DTC matching the filter criteria
 *
 * \param       event = event to be checked for the filter criteria
 * \return      TRUE  = Event matching filter criteria
 *              FALSE =  Event not matching filter criteria
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if((DSM2AUTOSAR_DCMIF_SC == 0) || (DSM2AUTOSAR_DCMIF_SC == 1))
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool isDTCfiltered(uint16 event)
{
    uint8 prioCls;    /* priority of the DFC class */
    bool fltMatch = FALSE;
    prioCls = SrvB_GetBitFieldU8(DFES_GetPrio(DFES_GetFltCls((uint)event))
                 , DFES_CAL_PRIO_HI_LO_POS       /* start bit pos */
                 , DFES_CAL_PRIO_RELEVANT_LEN);

    /* Exclude the events which are assigned to
       fault class 0
       or which are statically disabled
       or which is tester invisible
       or UDS.DTC = 0 (if DSM2AUTOSAR_DCMIF_SC == 1)
    */
    if((DFES_GetFltCls((uint)event) == 0)
       ||(DFES_PrioToVis[prioCls] == DFES_VIS_CLS_INVISIBLE)
       ||(SrvB_GetBitU32_B(((uint32)DFC_GetCtlDisableMsk((uint)event))
              ,DFC_DISBL_MSK_DFC_UNUSED_POS))
#if(DSM2AUTOSAR_DCMIF_SC == 1)
        ||(getDTCOfEvent((uint)event,(uint8)DEM_DTC_FORMAT_UDS) == 0)
#endif
      )
    {
        fltMatch = TRUE;
    }
    return (fltMatch);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif
