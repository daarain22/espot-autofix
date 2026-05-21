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
#include "common.h"                     /* Project definitions                                  */
#include "dsm2autosar_dem_inf.h"        /* Own interface header                                 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#ifndef DSM2AUTOSAR_SECFCM_SC
    #error >>>> 'DSM2AUTOSAR_SECFCM_SC' undefined!
#endif

#ifndef DSM2AUTOSAR_DCMIF_SC
    #error >>>> 'DSM2AUTOSAR_DCMIF_SC' undefined!
#endif

#ifndef DSM_DOBD_SC
    #error >>>> 'DSM_DOBD_SC' undefined!
#endif

#if (DSM_DOBD_SC ==1)
#if (DSM2AUTOSAR_SECFCM_SC == 0)
  #error >>>> Supporting DOBD requires 'DSM2AUTOSAR_SECFCM_SC' > 0!
#endif
#endif

#ifdef DFES_VIS_BUF_SY
#if (DFES_VIS_BUF_SY == 0)
  #error >>>> This dsm2autosar implementation requires 'DFES_VIS_BUF_SY' > 0!
#endif
#endif

#ifndef DSMBAS_CENSUPPDTR_SC
    #error >>>> 'DSMBAS_CENSUPPDTR_SC' undefined!
#endif

#ifndef DSMBAS_PNDRPRTMOD2_SC
    #error >>>> 'DSMBAS_PNDRPRTMOD2_SC' undefined!
#endif
/* invalid values must not intersect with valid values */
#define DEM_DTC_ORIGIN_INVALID                          (0xFF)
#define DEM_DTC_FORMAT_INVALID                          (0xFF)

/* DFES_FrzFr and each DFES_EnvBlock are returned as UDS snapshot record */
#define DEM_SNAPSHOT_RECS_ENTRY                         (1 + DFES_numEnvBlk)

#if (DFES_CNF_NUM_FRZFR_DID == 0)
  #define DFES_CNF_NUM_FRZFR_ELM                        (DFES_CNF_NUM_FRZFR_SIG)
#else
  #define DFES_CNF_NUM_FRZFR_ELM                        (DFES_CNF_NUM_FRZFR_DID)
#endif

#if (DFES_CNF_NUM_ENV_DID == 0)
  #define DFES_CNF_NUM_ENV_ELM                          (DFES_CNF_NUM_ENV_SIG)
  #define DFES_CNF_NUM_CMNENV_ELM                       (DFES_NUM_COMMON_ENV_SIGNALS)
#else
  #define DFES_CNF_NUM_ENV_ELM                          (DFES_CNF_NUM_ENV_DID)
  #define DFES_CNF_NUM_CMNENV_ELM                       (DFES_NUM_COMMON_ENV_DID)
#endif

#define DEM_SIGNAL_DATA_ELEMENT                         (1)
#define DEM_DID_DATA_ELEMENT                            (2)

#define DEM_I15031_PID01_MSK                            (0x80000000u)
#define DEM_I15031_PID02_MSK                            (0x40000000u)

#if (DSM2AUTOSAR_SECFCM_SC > 0)
#define DEM_TYPE_OF_ORIGIN_SUPPORTED                    (  DEM_ORIGIN_PRIMARY                      \
                                                         | DEM_ORIGIN_MIRROR                       \
                                                         | DEM_ORIGIN_PERMANENT                    \
                                                         | DEM_ORIGIN_SECONDARY                    \
                                                        )
#else
#define DEM_TYPE_OF_ORIGIN_SUPPORTED                    (  DEM_ORIGIN_PRIMARY                      \
                                                         | DEM_ORIGIN_MIRROR                       \
                                                         | DEM_ORIGIN_PERMANENT                    \
                                                        )
#endif

/* Maximum size for Rec30 data                                                                    */
/* Max size for each line = sample time(2 bytes) +delay time(2 bytes) + number of samples(1 byte) */
/*                          + max size for all sample data(number of sample *4)                   */
/* Max size = max size for each line * number of lines                                            */
#if (DSM2AUTOSAR_DCMIF_SC == 1)
    #define DEM_REC30_MAX_SIZE                            (((ROTBUF_NUM_SAMPLES * 4) + 7)            \
                                                          * (DFESOBSVR_NUM_REC30_ROTBUF_LINES))
#endif
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
 #if DSM2AUTOSAR_MAXEXTDDATARECORD > 0
const uint8 DEM_EXTDDATARECORD[DSM2AUTOSAR_MAXEXTDDATARECORD][2];

const uint8 DEM_EXTDDATARECORD[DSM2AUTOSAR_MAXEXTDDATARECORD][2] =
{
#if (DSM2AUTOSAR_DCMIF_SC == 1)
#ifdef DEM_FDC10
        {DEM_FDC10, DEM_FDC10_SIZE},
#endif
#ifdef DEM_FDC12
        {DEM_FDC12, DEM_FDC12_SIZE},
#endif
#ifdef DEM_SI30
        {DEM_SI30, DEM_SI30_SIZE},
#endif
#ifdef DEM_OCC1
        {DEM_OCC1, DEM_OCC1_SIZE},
#endif
#ifdef DEM_OCC2
        {DEM_OCC2, DEM_OCC2_SIZE},
#endif
#ifdef DEM_OCC3
        {DEM_OCC3, DEM_OCC3_SIZE},
#endif
#ifdef DEM_OCC4
        {DEM_OCC4, DEM_OCC4_SIZE},
#endif
#ifdef DEM_OCC5
        {DEM_OCC5, DEM_OCC5_SIZE},
#endif
#ifdef DEM_OCC6
        {DEM_OCC6, DEM_OCC6_SIZE},
#endif
#ifdef DEM_OCC7
        {DEM_OCC7, DEM_OCC7_SIZE},
#endif
#ifdef DEM_TS20
        {DEM_TS20, DEM_TS20_SIZE},
#endif
#ifdef DEM_TS21
        {DEM_TS21, DEM_TS21_SIZE},
#endif
#else
#ifdef DEM_OVFLIND
        {DEM_OVFLIND, DEM_OVFLIND_SIZE},                /* (record number, record size) */
#endif
#ifdef DEM_OCCCTR
        {DEM_OCCCTR, DEM_OCCCTR_SIZE},
#endif
#ifdef DEM_AGINGCTR
        {DEM_AGINGCTR, DEM_AGINGCTR_SIZE},
#endif
#endif
};
#endif

/* loop variable for asynchron filter processing */
#define DEM_START_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"
uint16 Dem_DTCFltProcIdx;
/* counter for result */
uint16 Dem_DTCFltProcCnt;

/* loop variable to output filter result */
uint16 Dem_DTCFltRsltIdx;    /* DTCFilter */

uint16  Dem_DTCFltRecRsltIdx; /* DTCFilterForRecords */
#define DEM_STOP_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"


#define DEM_START_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"

/* filter criteria from Dem_SetDTCFilter request, external linkage to allow INCA visibility */
Dem_DTCStatusMaskType        Dem_DTCFltStatusMask;
Dem_DTCKindType              Dem_DTCFltKind;
Dem_DTCFormatType            Dem_DTCFltFormat;
Dem_DTCOriginType            Dem_DTCFltOrigin;
Dem_FilterWithSeverityType   Dem_DTCFltWithSeverity;
Dem_DTCSeverityType          Dem_DTCFltSeverity;
Dem_FilterForFDCType         Dem_DTCFltForFDC;
Dem_DTCFormatType            Dem_DTCFltRecFormat;

/* status of Dem_SetDTCFilter request, external linkage to allow INCA visibility */
uint8 Dem_DTCFltSt;
#define DEM_STOP_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"


#define DEM_START_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"
/* result buffer for filtered DFES entries */
static DFES_VisType Dem_DFESvisBufDTCFlt;   /* DTCFilter */

/* Visibility filter shared between Dem_GetNextFilteredRecord() and Dem_SetFreezeFrameRecordFilter().
 * Thus, no special handling for data consistency is necessary as long as Dcm is a single actor */
static DFES_VisType Dem_DFESvisBufDTCFltRec;/* DTCFilterForRecords */
/*Total number of filtered records-shared between Dem_GetNextFilteredRecord() and Dem_SetFreezeFrameRecordFilter()*/
static uint16 Dem_numDTCFltRec;

#define DEM_STOP_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"

/* disable/enable conditions for reporting interface */
/* DTCGroups are bit encoded */
#define DEM_START_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"
uint8 Dem_disableEventStatusUpdateGroup;

/* flag to request clearing of the filter output which is stored in DFC_stFilter[] */
static bool Dem_stReqClrFlt;

/* marker to co-ordinate filter status update between Dem_DTCFilterProc() and DEM_setDTCFilter()
 * without any racing and without long locking sequences */
static uint8 Dem_stCoorrFlt;
#define DEM_STOP_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"

/*
 ***************************************************************************************************
 * local support functions
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Check value range of Dem_DTCKindType
 *
 * \param   checkValue value to check
 * \return  true if valid value of Dem_DTCKindType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool isDemDTCKindType(Dem_DTCKindType checkValue)
{
    bool retVal;


    switch (checkValue)
    {
        case DEM_DTC_KIND_ALL_DTCS:
        case DEM_DTC_KIND_EMISSION_REL_DTCS:
        retVal = TRUE;
        break;

        default:
        retVal = FALSE;
        break;
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Check value range of Dem_DTCFormatType
 *
 * \param   checkValue value to check
 * \return  true if valid value of Dem_DTCFormatType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool isDemDTCFormatType(Dem_DTCFormatType checkValue)
{
    bool retVal;

    switch (checkValue)
    {
        case DEM_DTC_FORMAT_OBD:
        case DEM_DTC_FORMAT_UDS:
        retVal = TRUE;
        break;

        default:
        retVal = FALSE;
        break;
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Check value range of Dem_DTCGroupType
 *
 * \param   checkValue value to check
 * \return  true if valid value of Dem_DTCGroupType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool isDemDTCGroupType(Dem_DTCGroupType checkValue)
{
    bool retVal;

    switch (checkValue)
    {
        case DEM_DTC_GROUP_EMISSION_REL_DTCS:
        case DEM_DTC_GROUP_POWERTRAIN_DTCS:
        case DEM_DTC_GROUP_CHASSIS_DTCS:
        case DEM_DTC_GROUP_BODY_DTCS:
        case DEM_DTC_GROUP_NETWORK_COM_DTCS:
        case DEM_DTC_GROUP_ALL_DTCS:
        retVal = TRUE;
        break;

        default:
        retVal = FALSE;
        break;
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * check value range of Dem_DTCOriginType
 *
 * \param   checkValue value to check
 * \return  true if valid value of Dem_DTCOriginType
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool isDemDTCOriginType(Dem_DTCOriginType checkValue)
{
    bool retVal;


    switch (checkValue)
    {
#if((DEM_TYPE_OF_ORIGIN_SUPPORTED & DEM_ORIGIN_PRIMARY) > 0u)
        case DEM_DTC_ORIGIN_PRIMARY_MEMORY:
        retVal = TRUE;
        break;
#endif
#if((DEM_TYPE_OF_ORIGIN_SUPPORTED & DEM_ORIGIN_SECONDARY) > 0u)
        case DEM_DTC_ORIGIN_SECONDARY_MEMORY:
        retVal = TRUE;
        break;
#endif
#if((DEM_TYPE_OF_ORIGIN_SUPPORTED & DEM_ORIGIN_MIRROR) > 0u)
        case DEM_DTC_ORIGIN_MIRROR_MEMORY:
        retVal = TRUE;
        break;
#endif
#if((DEM_TYPE_OF_ORIGIN_SUPPORTED & DEM_ORIGIN_PERMANENT) > 0u)
        case DEM_DTC_ORIGIN_PERMANENT_MEMORY:
        retVal = TRUE;
        break;
#endif
        default:
        retVal = FALSE;
        break;

    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * check value range of Dem_FilterWithSeverityType
 *
 * \param   checkValue value to check
 * \return  true if valid value of Dem_FilterWithSeverityType
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool isDemFilterWithSeverityType(Dem_FilterWithSeverityType checkValue)
{
    bool retVal;


    switch (checkValue)
    {

        case DEM_FILTER_WITH_SEVERITY_YES:
        case DEM_FILTER_WITH_SEVERITY_NO:
        retVal = TRUE;
        break;

        default:
        retVal = FALSE;
        break;
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * check value range of Dem_DTCSeverityType
 *
 * \param   checkValue value to check
 * \return  true if valid value of Dem_DTCSeverityType
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool isDemDTCSeverityType(Dem_DTCSeverityType checkValue)
{
    bool retVal;


    /* check if value consists only of valid bits */
    if(((uint)(checkValue &
                ~(  (uint)DEM_SEVERITY_NO_SEVERITY
                  | (uint)DEM_SEVERITY_MAINTENANCE_ONLY
                  | (uint)DEM_SEVERITY_CHECK_AT_NEXT_HALT
                  | (uint)DEM_SEVERITY_CHECK_IMMEDIATELY
                 ) ) > 0u ))
    {
        retVal = FALSE;
    }
    else
    {
        retVal = TRUE;
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * check value range of Dem_FilterForFDCType
 *
 * \param   checkValue value to check
 * \return  true if valid value of Dem_FilterForFDCType
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool isDemFilterForFDCType(Dem_FilterForFDCType checkValue)
{
    bool retVal;

    switch (checkValue)
    {

        case DEM_FILTER_FOR_FDC_YES:
        case DEM_FILTER_FOR_FDC_NO:
        retVal = TRUE;
        break;

        default:
        retVal = FALSE;
        break;
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Conversion from AUTOSAR value format to bit coded format
 *
 * for internal usage DTCGroup is bit coded.
 * This allows selective disable/enable of more than one group.
 *
 * \param   autosarValue AUTOSAR format of DTCGroupType
 * \return  uint8 bit coded DEM internal format
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint8 getDTCGroupMsk(Dem_DTCGroupType autosarValue)
{
    uint8 retVal;


    switch (autosarValue)
    {
        case DEM_DTC_GROUP_ALL_DTCS:
        retVal= DEM_DTC_GROUP_ALL_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_EMISSION_REL_DTCS:
        retVal= DEM_DTC_GROUP_EMISSION_REL_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_POWERTRAIN_DTCS:
        retVal= DEM_DTC_GROUP_POWERTRAIN_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_CHASSIS_DTCS:
        retVal= DEM_DTC_GROUP_CHASSIS_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_BODY_DTCS:
        retVal= DEM_DTC_GROUP_BODY_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_NETWORK_COM_DTCS:
        retVal= DEM_DTC_GROUP_NETWORK_COM_DTCS_MSK;
        break;

        default:
        retVal= DEM_DTC_GROUP_NONE_DTCS_MSK;
        break;
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Check if DTC matches UDS DTC filter criteria
 *
 *
 * \param event
 * \return TRUE is DFC matches
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool isDTCFilterMatching(uint event)
{
    Dem_DTCStatusMaskType   cpy_DTCFltStatusMask;
    sint8                   faultDetCnt;   /* fault detection counter value of event */
    bool                    fltMatch;      /* flag if filter still matches */

    fltMatch = TRUE;

    /* Take a copy to ensure data consistency - Single read assumed atomic */
    cpy_DTCFltStatusMask = Dem_DTCFltStatusMask;

    if (  (cpy_DTCFltStatusMask != 0x00)
        &&(((getDTCStatusOfEvent(event)) & cpy_DTCFltStatusMask) == 0u))
    {
        fltMatch = FALSE;
        return (fltMatch);
    }

    if (Dem_DTCFltKind == DEM_DTC_KIND_EMISSION_REL_DTCS)
    {
        /* dtc is identical to event = dfc */
        /* DFES_GetOBDRelevance() regards special usecase DFES_Cls=0 */
        if (DFES_GetOBDRelevance(event) == FALSE)
        {
            fltMatch = FALSE;
            return (fltMatch);
        }
    }
#if((DSM2AUTOSAR_DCMIF_SC == 0) || (DSM2AUTOSAR_DCMIF_SC == 1))
    if (Dem_DTCFltOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
    {
        if(isDTCfiltered((uint16)event) != FALSE)
        {
            fltMatch = FALSE;
            return (fltMatch);
        }
    }
#elif (DSM2AUTOSAR_DCMIF_SC == 2)
#if (DSM2AUTOSAR_SECFCM_SC > 0)
    if (Dem_DTCFltOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
    {

        if(cpy_DTCFltStatusMask == 0x00)
        {
            uint prioCls;    /* priority of the DFC class */

            prioCls = SrvB_GetBitFieldU8(DFES_GetPrio(DFES_GetFltCls(event))
                         , DFES_CAL_PRIO_HI_LO_POS       /* start bit pos */
                         , DFES_CAL_PRIO_RELEVANT_LEN);
            /* Status Mask = 0 and DTC Origin = primary mem:  => filter for Service $19 $0A reportSupportedDTCs
               Exclude the events which are assigned to
               fault class 0
               or have class prio <= Service_Low (static secondary memory condition)
               or which are statically disabled
               or which are classified as a DOBD
               Note : static secondary mem cond. not identical to the ones used in IsEntrySecFCM()
            */

            if(  (DFES_GetFltCls(event) == 0)
               ||(DFES_PrioToVis[prioCls] == DFES_VIS_CLS_SERVICE_LOW)
               ||(DFES_PrioToVis[prioCls] == DFES_VIS_CLS_INVISIBLE)
               ||SrvB_GetBit(((uint32)DFC_GetCtlDisableMsk(event))
                      ,DFC_DISBL_MSK_DFC_UNUSED_POS)
#if (DSM_DOBD_SC > 0)
               ||(IsEventDOBD(event))
#endif
              )
            {
                fltMatch = FALSE;
                return (fltMatch);
            }
        }
        else
        {
            /* exclude secondary memory DTC, independent of whether DTC is already stored in DFES or not */
            uint32 DTC;
            uint idxEntry;
            DTC = getDTCOfEvent(event, (uint8)DEM_DTC_FORMAT_UDS);
            idxEntry = getDFESEntryOfDTC(DTC, DEM_ORIGIN_SECONDARY, 0, (uint8)DEM_DTC_FORMAT_UDS);
            if( (IsEventSecFCM(event) != FALSE ) || (idxEntry != IDX_NOT_VALID)   )
            {
                fltMatch = FALSE;
                return (fltMatch);
            }
        }
    }
#endif
#endif
    if (Dem_DTCFltWithSeverity != DEM_FILTER_WITH_SEVERITY_NO)
    {
        /* add the severity of DTC to ESPhev configuration(Diamant),
        DGS DFES_Cls */
        if ( (getDTCSeverityOfEvent(event) & Dem_DTCFltSeverity) == 0u )
        {
            fltMatch = FALSE;
            return (fltMatch);
        }
    }

    if (Dem_DTCFltForFDC != DEM_FILTER_FOR_FDC_NO)
    {
        faultDetCnt = DSM_GetDebFaultDetCnt(numEvent2DfcType(event));
        /* filter for DTC with a Fault Detection Counter value between >0 and <127 */
        if (  (faultDetCnt < (sint8) 1)
            ||(faultDetCnt > (sint8) 126) /* full debounced = 127 is excluded */
            )
        {
            fltMatch = FALSE;
            return (fltMatch);
        }
    }

    /* multiple returns to speed up */
    return (fltMatch);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Read next event matching to filter criteria
 *
 * Use this function if furhter event based information is required because
 * Dem_GetNextFilteredDTC and DTC2Event mapping is too inefficient then.
 * This function shares the global counter with Dem_GetNextFilteredDTCxxx functions.
 * Depending on filter, loop all events or only DFES entries.
 *
 * \param
 * \return  Dem_ReturnGetNextFilteredDTCType, DEM_FILTERED_PENDING is no more allowed with AR402!
 * \retval  *event requested event
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetNextFilteredDTCType getNextFilteredEvent(
                            uint* event
                            )
{
    Dem_ReturnGetNextFilteredDTCType retVal;

    retVal= DEM_FILTERED_OK;

    switch (Dem_DTCFltSt)
    {
        case DEM_DTCFLT_IDLE :
        {
            /* no filter has been set before! */
            /* Det? */
            retVal = DEM_FILTERED_NO_MATCHING_DTC;
            break;
        }

        case DEM_DTCFLT_UDS_ENTRIES_PENDING :
        case DEM_DTCFLT_UDS_DTCS_PENDING :
        {
            retVal = DEM_FILTERED_PENDING;
            break;
        }

        case DEM_DTCFLT_UDS_ENTRIES_RSLT :
        {
            /* loop Dem_DFESvisBufDTCFlt but ignore removed entries */
            bool validEntryFound;

            validEntryFound = FALSE;

            while (  (Dem_DTCFltRsltIdx < Dem_DFESvisBufDTCFlt.count)
                   &&(validEntryFound == FALSE))
            {
                if ( Dem_DFESvisBufDTCFlt.buffer[Dem_DTCFltRsltIdx] == IDX_NOT_VALID )
                {
                    /* increment index only, find below outside if and else statement */
                }
                else
                {
                    *event = DFES_numDFC[Dem_DFESvisBufDTCFlt.buffer[Dem_DTCFltRsltIdx]];
                    validEntryFound = TRUE;
                }

                Dem_DTCFltRsltIdx++;
            }

            if  (Dem_DTCFltRsltIdx >= Dem_DFESvisBufDTCFlt.count)
            {
                /* no more results */
                Dem_DTCFltSt = DEM_DTCFLT_IDLE;

                if (validEntryFound == FALSE)
                {
                    retVal = DEM_FILTERED_NO_MATCHING_DTC;
                }
                /* else returns DEM_FILTERED_OK */
            }

            break;
        }

        case DEM_DTCFLT_OBD_ENTRIES_RSLT :
        {
            /* loop Dem_DFESvisBufDTCFlt */
            if (Dem_DTCFltRsltIdx < Dem_DFESvisBufDTCFlt.count)
            {
                *event = DFES_numDFC[Dem_DFESvisBufDTCFlt.buffer[Dem_DTCFltRsltIdx]];
                Dem_DTCFltRsltIdx++;
            }
            else
            {
                /* no more results */
                Dem_DTCFltSt = DEM_DTCFLT_IDLE;
                retVal = DEM_FILTERED_NO_MATCHING_DTC;
            }

            break;
        }

        case DEM_DTCFLT_UDS_DTCS_RSLT :
        {
            /* loop all DTCs and report marked ones */
            bool dtcFound;

            dtcFound = FALSE;
            while (  (Dem_DTCFltRsltIdx < LAST_INVALID_EVENT)
                   &&(dtcFound == FALSE))
            {
                if ( getDTCFilterMark(Dem_DTCFltRsltIdx) == FALSE )
                {
                    /* increment index only, find below outside if and else statement */
                }
                else
                {
                    *event = Dem_DTCFltRsltIdx;
                    dtcFound = TRUE;
                }
                Dem_DTCFltRsltIdx++;
            }

            if  (Dem_DTCFltRsltIdx >= LAST_INVALID_EVENT)
            {
                /* no more results */
                Dem_DTCFltSt = DEM_DTCFLT_IDLE;

                if (dtcFound == FALSE)
                {
                    retVal = DEM_FILTERED_NO_MATCHING_DTC;
                }
                /* else returns DEM_FILTERED_OK */
            }

            break;
        }
        default :
        {
            /* must not happen */
            /* Det? */
            retVal = DEM_FILTERED_NO_MATCHING_DTC;
            break;
        }
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Process complex UDS DTC filter criteria,
 * depending on Dem_DTCFltSt either all DTCs/DFCs or the prefiltered DFES entries
 * in Dem_DFESvisBufDTCFlt are filtered.
 *
 * \param
 * \return
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void Dem_DTCFilterProc(void)
{
    uint            idxEnd;
    uint            event;                  /* buffer for DFC number */
    DFES_VisType    cpyDFESvisBufDTCFlt;    /* copy of Dem_DFESvisBufDTCFlt */
    uint16          cpyDTCFltProcIdx;       /* copy of Dem_DTCFltProcIdx */
    uint16          cpyDTCFltProcCnt;       /* copy of Dem_DTCFltProcCnt */
    uint8           cpyDTCFltSt;            /* copy of Dem_DTCFltSt */
    bool            stUpdt;                 /* flag to remember if anything was changed */

    /* take local copies of the necessary global variables so that processing can be done
     * privately, without worrying about racing with Dem_SetDTCFilter() */
    cpyDFESvisBufDTCFlt = Dem_DFESvisBufDTCFlt;
    cpyDTCFltProcIdx    = Dem_DTCFltProcIdx;
    cpyDTCFltProcCnt    = Dem_DTCFltProcCnt;
    cpyDTCFltSt         = Dem_DTCFltSt;

    stUpdt = FALSE;

    if(cpyDTCFltSt == DEM_DTCFLT_UDS_DTCS_PENDING)
    {
        if(Dem_stReqClrFlt == FALSE)
        {
            idxEnd = cpyDTCFltProcIdx + DEM_DTCFLT_PROC_DTCS_PER_CYCLE;

            if (idxEnd > LAST_INVALID_EVENT)
            {
                idxEnd = LAST_INVALID_EVENT;
            }

            for ( ; cpyDTCFltProcIdx < idxEnd; cpyDTCFltProcIdx++)
            {
                if (isDTCFilterMatching(cpyDTCFltProcIdx) != FALSE)
                {
                    /* mark DTC for filter output */
                    setDTCFilterMark(cpyDTCFltProcIdx);

                    /* increment result counter */
                    cpyDTCFltProcCnt++;
                }
            }

            if (idxEnd >= LAST_INVALID_EVENT)
            {
                cpyDTCFltSt = DEM_DTCFLT_UDS_DTCS_RSLT;

                /* init for next filter request is DEM_setDTCFilter() */
            }

            stUpdt = TRUE;
        }
        else
        {
            /* clear the filtered states */
            clrAllDTCFilterMarks();

            /* reset the request state. No lock necessary since any new reset request is
             * as good as merging to the existing reset request */
            Dem_stReqClrFlt = FALSE;
        }
    }
    else if(cpyDTCFltSt == DEM_DTCFLT_UDS_ENTRIES_PENDING)
    {
        idxEnd = cpyDTCFltProcIdx + DEM_DTCFLT_PROC_ENTRIES_PER_CYCLE;

        if (idxEnd > cpyDFESvisBufDTCFlt.count)
        {
            idxEnd = cpyDFESvisBufDTCFlt.count;
        }

        for ( ; cpyDTCFltProcIdx < idxEnd; cpyDTCFltProcIdx++)
        {
            event = DFES_numDFC[cpyDFESvisBufDTCFlt.buffer[cpyDTCFltProcIdx]];

            if (isDTCFilterMatching(event) != FALSE)
            {
                /* increment result counter */
                cpyDTCFltProcCnt++;
            }
            else
            {
                /* mark entry as invalid instead of DFES_VisDelEntry() which confuses loop */
                cpyDFESvisBufDTCFlt.buffer[cpyDTCFltProcIdx] = IDX_NOT_VALID;
            }
        }

        if (idxEnd >= cpyDFESvisBufDTCFlt.count)
        {
            cpyDTCFltSt = DEM_DTCFLT_UDS_ENTRIES_RSLT;

            /* init for next filter request is DEM_setDTCFilter() */
        }

        stUpdt = TRUE;
    }
    else
    {
        /* no asynchronous filter processing active */
        ;
    }

    DSM_LCK_START();

    /* if the filter setting is assured to be unchanged so far */
    if(Dem_stCoorrFlt == DEM_SETDTCFLT_IDLE)
    {
        /* Only if something was changed, an update is needed */
        if(stUpdt != FALSE)
        {
            /* now update the modified values to actual variables under lock */
            Dem_DFESvisBufDTCFlt = cpyDFESvisBufDTCFlt;
            Dem_DTCFltProcIdx    = cpyDTCFltProcIdx;
            Dem_DTCFltProcCnt    = cpyDTCFltProcCnt;
            Dem_DTCFltSt         = cpyDTCFltSt;
        }
    }
    else if(Dem_stCoorrFlt == DEM_SETDTCFLT_EXIT)
    {
        /* filter setting might have changed, so simply exit so that the update is done based
         * on the new filter criterion in the next run of the process */
        Dem_stCoorrFlt = DEM_SETDTCFLT_IDLE;
    }
    else
    {
        /* Dem_stCoorrFlt is equal to DEM_SETDTCFLT_ENTER which means Dem_SetDTCFilter() is currently
         * still executing. So, simply get out of here to give some privacy to it by not disturbing it */
    }

    DSM_LCK_END();
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Evaluate the calibrated environment data elements which are either Signals or DIDs
 * break at first element overriding allocated storage memory
 * the output loop will ignore size zero elements later
 *
 * \param   adEnvDataCalib = pointer to the calibration array
 * \param   numDataElem = number of data elements in calibration array
 * \param   valSizeByte = allocated byte size environment data storage
 * \param   typeDataElem = either Signals or DIDs
 * \return  number of elements from start of calibration array, which fit into memory,
            contains size zero elements. To control the loop writting the data output later.
 * \retval  numValidDataElem = number of valid data elements for output, without size zero elements
 * \retval  numUsedByte = number of bytes used by data elements valid for output
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint Dem_EvalEnvDataCalibration(
                            const uint16 * adEnvDataCalib,
                            uint numDataElem,
                            uint valSizeByte,
                            uint typeDataElem,
                            uint * numValidDataElem,
                            uint * numUsedByte
                            )
{
    uint idxRam;
    uint idxDataElem;
    uint cntValidElem;
    uint cntUsedByte;

    idxRam          = 0;
    idxDataElem     = 0;
    cntValidElem    = 0;
    cntUsedByte     = 0;

    while(   (idxRam < valSizeByte)
           &&(idxDataElem < numDataElem))
    {
        uint32 numLngth;
        uint validElem;
        uint16 numElem;


        validElem = 0;
        numLngth  = 0;

        numElem = adEnvDataCalib[idxDataElem];

        if (typeDataElem == DEM_SIGNAL_DATA_ELEMENT)
        {
            /* Get length of signal, not available signals have a length of 0 */
            numLngth = (uint32)Signals_GetSigLngth((Signals_Num_t)numElem, SIGNALS_NORM_DIA);
            numLngth = numLngth >> 3;   /* divide by 8 to get number of bytes */
        }
#if ((DFES_CNF_NUM_FRZFR_DID > 0) || (DFES_CNF_NUM_ENV_DID > 0) || (DSM2AUTOSAR_DCMIF_SC == 1))
        else if (typeDataElem == DEM_DID_DATA_ELEMENT)
        {
            Dcm_DIDIndexType_tst idxDid;
            if(E_OK == Dcm_GetIndexOfDID(numElem, &idxDid))  /* Get index of DID */
            {
                if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numElem)) /* Get size of DID */
                {
                }
                else
                {
                    /* Initialize to 0 again since this usecase is not clearly specified in the documentation
                     * of Dcm_GetLengthOfDIDIndex() */
                    numLngth = 0;
                }
            }
        }
        else
        {
            /* not supported parameter */
        }
#endif

        if (numLngth > 0u)
        {
            validElem = 1;
        }

        if((idxRam + numLngth) <=  valSizeByte)
        {
            idxRam += (uint)numLngth;
            cntUsedByte = idxRam;
            if (validElem > 0u)
            {
                cntValidElem++;
            }
            idxDataElem++;          /* select next calibrated value */
        }
        else
        {
            idxRam = 0xFFFF;        /* break the loop */
        }
    }

    *numValidDataElem = cntValidElem;
    *numUsedByte = cntUsedByte;

    return (idxDataElem);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Evaluate the calibrated environment data elements which are either Signals or DIDs
 * and calculate a single suppPid for service $02 (read freeze frame data). The support information
 * can be evaluated only when the freeze frame is stored as DIDs. If the freeze frame is in terms
 * of signals, then the supported PID information cannot be computed as the mechanism of mapping
 * signal numbers to PIDs is internal to DiaBas currently.
 *
 * \param   suppPid is a multiple of 0x20
 * \return  value for suppPid
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint32 Dem_EvalPidSupp(uint8 suppPid)
{
    uint32 suppPidValue = 0u;

#if (DFES_CNF_NUM_FRZFR_DID > 0)
    const uint16* adEnvDataCalib = DFES_adAsgnFrzFrDid;
    uint32 pidMsk;
    uint   limitParam;
    uint   ctBytes; /* information not used */
    uint   ctElm;   /* information not used */
    uint16 idxDataElem = 0u;
    uint16 frzFrPid;

    /* evaluate FrzFr calibration */
    limitParam = Dem_EvalEnvDataCalibration(
                    DFES_adAsgnFrzFrDid,
                    DFES_CNF_NUM_FRZFR_ELM,
                    DFES_CNF_NUM_FRZFR_BYTES,
                    DEM_DID_DATA_ELEMENT,
                    &ctElm,
                    &ctBytes
                    );

    /* loop FrzFr calibration */
    for (idxDataElem = 0u; idxDataElem < limitParam; idxDataElem++)
    {
        Dcm_DIDIndexType_tst  idxDid;
        uint32  numLngth;


        frzFrPid = adEnvDataCalib[idxDataElem];
        numLngth = 0u;

        if(E_OK == Dcm_GetIndexOfDID(frzFrPid, &idxDid))  /* Get index of DID */
        {
            if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, frzFrPid)) /* Get size of DID */
            {
            }
            else
            {
                numLngth = 0u;
            }
        }
        else
        {
            numLngth = 0u;
        }


        /* translate didNumber into pidNumber */
        if ( (numLngth > 0u) && (frzFrPid >= 0xF400) && (frzFrPid <= 0xF4FF) )
        {
            frzFrPid &= 0xFF;

            if (frzFrPid > (uint16)suppPid)
            {
                if (frzFrPid < (suppPid + 0x20))
                {
                    /* set support bit for frzFrPid */

                    /* Find PID bit position in 32 bit.
                       Incase of PID ranges like $00, $20..
                       this would be evaluated to zero, but this cannot happen */
                    pidMsk = frzFrPid % 0x20;

                    /* Convert bit position to mask of this PID */
                    pidMsk = (1u << (32u - pidMsk));

                    suppPidValue |= pidMsk;
                }
                else
                {
                    /* set support information for next cluster */
                    /* this is also set by frzFrPid = suppPid + 0x20 */

                    suppPidValue |= 0x01;
                }
            }
        }
    }


    /***********************************************************/
    /* Handling of special PID $01 and $02                     */
    /***********************************************************/
    if (suppPid == 0x00)
    {
        /* set PID02 at Service2 support */
        suppPidValue |= DEM_I15031_PID02_MSK;

        /* clear PID01 at Service 2 support */
        suppPidValue &= (~(DEM_I15031_PID01_MSK));
    }
#else
    PARAM_UNUSED(suppPid);
#endif /* DFES_CNF_NUM_FRZFR_DID > 0 */

    return (suppPidValue);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/*
 ***************************************************************************************************
 *** AUTOSAR API
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * returns AUTOSAR Version Info
 *
 * \param   void
 * \return  void
 * \retval  *Std_VersionInfoType filles with vendor, module, major, minor, patch version
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if(DSM2AUTOSAR_DEMVERSIONINFOAPI > 0)
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void Dem_GetVersionInfo (Std_VersionInfoType *versioninfo)
{
    versioninfo->vendorID = DEM_VENDOR_ID;
    versioninfo->moduleID = DEM_MODULE_ID;
    /* versioninfo->instanceID = 0; */  /* struct element instanceID exists only at AR31 */
    versioninfo->sw_major_version = DEM_SW_MAJOR_VERSION;
    versioninfo->sw_minor_version = DEM_SW_MINOR_VERSION;
    versioninfo->sw_patch_version = DEM_SW_PATCH_VERSION;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif


/**
 ***************************************************************************************************
 * return overflow status
 *
 * not yet supported
 *
 * \param   DTCOrigin
 * \return  Std_ReturnType
 * \retval  *boolean overflow status
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetEventMemoryOverflow(
                            Dem_DTCOriginType DTCOrigin,
                            boolean* OverflowIndication
)
{
    Std_ReturnType retVal;


    PARAM_UNUSED(DTCOrigin);
    retVal = E_NOT_OK;

    if (DFES_stOutstate > 0)
    {
        if (DFES_ctEntry < DFES_numEntries)
        {
            /* not all entries occupied */
            *OverflowIndication = FALSE;
        }
        else
        {
            /* all entries occupied points to overflow,
             * however it is not checked if more entries are required */
            *OverflowIndication = TRUE;
        }
        retVal = E_OK;
    }

    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * set suppression state (suppress external reporting) for DTC
 *
 * not yet supported
 *
 * \param   DTC
 * \param   DTCFormat
 * \param   SuppressionStatus
 * \return  Std_ReturnType
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_SetDTCSuppression(
        uint32 DTC,
        Dem_DTCFormatType DTCFormat,
        boolean SuppressionStatus
)
{
    PARAM_UNUSED(DTC);
    PARAM_UNUSED(DTCFormat);
    PARAM_UNUSED(SuppressionStatus);

    return (E_NOT_OK);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Set global filter criteria
 *
 * Filter result is stored globally, reset index for Dem_GetNextFilteredDTC.
 * Dem_DTCStatusMaskType is an internal datatype representing uint8 from AUTOSAR specification.
 *
 * \param   DTCStatusMask filter on DTCStatus (DSM_GetCheckMemStatus + CC DTC)
 * \param   DTCKind filter (DFES_xClsPrio)
 * \param   DTCOrigin filter on DTCOrigin
 * \param   FilterWithSeverity filter on severity
 * \param   DTCSeverityMask filter on severity
 * \return  Dem_ReturnSetFilterType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnSetFilterType Dem_SetDTCFilter(
                            Dem_DTCStatusMaskType       DTCStatusMask,
                            Dem_DTCKindType             DTCKind,
                            Dem_DTCFormatType           DTCFormat,
                            Dem_DTCOriginType           DTCOrigin,
                            Dem_FilterWithSeverityType  FilterWithSeverity,
                            Dem_DTCSeverityType         DTCSeverityMask,
                            Dem_FilterForFDCType        FilterForFaultDetectionCounter)
{
    Dem_ReturnSetFilterType retVal;
    uint8 obdReq;

    retVal = DEM_FILTER_ACCEPTED;
    obdReq = 0x00;

    /* formal checks on parameters */
    if (isDemDTCKindType(DTCKind) == FALSE)
    {
        retVal = DEM_WRONG_FILTER;
    }
    if (isDemDTCFormatType(DTCFormat) == FALSE)
    {
        retVal = DEM_WRONG_FILTER;  // should return sth. like DEM_WRONG_FORMAT,
                                    // but not yet defined in the AR4.0.3
    }
    if (isDemDTCOriginType(DTCOrigin) == FALSE)
    {
        retVal = DEM_WRONG_FILTER;
    }
    if (isDemFilterWithSeverityType(FilterWithSeverity) == FALSE)
    {
        retVal = DEM_WRONG_FILTER;
    }

    if (isDemDTCSeverityType(DTCSeverityMask) == FALSE)
    {
        retVal = DEM_WRONG_FILTER;
    }
    if (isDemFilterForFDCType(FilterForFaultDetectionCounter) == FALSE)
    {
        retVal = DEM_WRONG_FILTER;
    }
#if (DSM2AUTOSAR_SECFCM_SC > 0)
    if ( (DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY) && (DTCStatusMask != 0x00) )
    {
        retVal = DEM_WRONG_FILTER;
    }
#endif

    /* last request is not yet processed, this is a regular Dcm usecase
    if(Dem_DTCFltSt != DEM_DTCFLT_IDLE) */

    if (retVal == DEM_FILTER_ACCEPTED)
    {
        DSM_LCK_START();
        /* Update marker to indicate that Dem_DTCFilterProc() should not do any update until this function
         * is finished */
        Dem_stCoorrFlt = DEM_SETDTCFLT_ENTER;
        DSM_LCK_END();

        /* check for OBD Srv usecases */
        if (  (DTCKind == DEM_DTC_KIND_EMISSION_REL_DTCS)
            &&(DTCFormat == DEM_DTC_FORMAT_OBD)
            &&(FilterWithSeverity == DEM_FILTER_WITH_SEVERITY_NO)
            &&(FilterForFaultDetectionCounter == DEM_FILTER_FOR_FDC_NO))
        {
            if (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
            {
                if (DTCStatusMask == DEM_ISO_ST_PEN_MSK)
                {
                    /* OBD Srv $07 pending DTCs request */
                    obdReq = 0x07;
                    DFES_VisSet (&Dem_DFESvisBufDTCFlt, DFES_VIS_CLS_OBD, DFES_VIS_ST_SERVICE07, DFES_VIS_FLT_ALL);
                    DFES_VisSortHistOld2New(&Dem_DFESvisBufDTCFlt);

                    /* init result output */
                    Dem_DTCFltSt = DEM_DTCFLT_OBD_ENTRIES_RSLT;
                    Dem_DTCFltRsltIdx = 0u;
                    Dem_DTCFltProcCnt = Dem_DFESvisBufDTCFlt.count;
                    /* no asynchron filtering is necessary,
                    set Dem_DTCFltProcIdx only for measurement */
                    Dem_DTCFltProcIdx = Dem_DTCFltProcCnt;

                }
                else if (DTCStatusMask == DEM_ISO_ST_COF_MSK)
                {
                    /* OBD Srv $03 confirmed DTCs request */
                    obdReq = 0x03;
                    DFES_VisSet (&Dem_DFESvisBufDTCFlt, DFES_VIS_CLS_OBD, DFES_VIS_ST_SERVICE03, DFES_VIS_FLT_ALL);
                    DFES_VisSortHistOld2New(&Dem_DFESvisBufDTCFlt);

                    /* init result output */
                    Dem_DTCFltSt = DEM_DTCFLT_OBD_ENTRIES_RSLT;
                    Dem_DTCFltRsltIdx = 0u;
                    Dem_DTCFltProcCnt = Dem_DFESvisBufDTCFlt.count;
                    /* no asynchron filtering is necessary,
                    set Dem_DTCFltProcIdx only for measurement */
                    Dem_DTCFltProcIdx = Dem_DTCFltProcCnt;

                }
                else
                {
                    /* no OBD request */
                    ;
                }
            }
            else if (  (DTCOrigin == DEM_DTC_ORIGIN_PERMANENT_MEMORY)
                     &&(DTCStatusMask == 0x00))
            {
                /* OBD Srv $0A permanent DTCs request */
                obdReq = 0x0A;
                DFES_VisSet (&Dem_DFESvisBufDTCFlt, DFES_VIS_CLS_OBD, DFES_VIS_ST_PDTC, DFES_VIS_FLT_ALL);
                DFES_VisSortHistOld2New(&Dem_DFESvisBufDTCFlt);

                /* init result output */
                Dem_DTCFltSt = DEM_DTCFLT_OBD_ENTRIES_RSLT;
                Dem_DTCFltRsltIdx = 0u;
                Dem_DTCFltProcCnt = Dem_DFESvisBufDTCFlt.count;
                /* no asynchron filtering is necessary,
                set Dem_DTCFltProcIdx only for measurement */
                Dem_DTCFltProcIdx = Dem_DTCFltProcCnt;

            }
            else
            {
                /* no OBD request */
                ;
            }
        }

        if (obdReq == 0x00)
        {
            /* process UDS usecases if this was no OBD usecase*/
            if (  (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
                &&(DTCStatusMask != 0x00)
                &&((DTCStatusMask & (~(DEM_ISO_ST_PEN_MSK | DEM_ISO_ST_COF_MSK)))== 0))
            {
                /* DTCStatus consists only of pending AND/OR confirmed
                do restriction to DFES entries */
                if (DTCStatusMask == (DEM_ISO_ST_PEN_MSK | DEM_ISO_ST_COF_MSK))
                {
                    DFES_VisSet (&Dem_DFESvisBufDTCFlt,
#if (DSM2AUTOSAR_SECFCM_SC > 0)
                            /* service low is exluded */
                                    (DFES_VIS_CLS_SERVICE_HIGH | DFES_VIS_CLS_OBD),
#else
                                    DFES_VIS_CLS_ALL,
#endif
                                    (DFES_VIS_ST_SERVICE07|DFES_VIS_ST_SERVICE03),
                                    DFES_VIS_FLT_ALL);
                }
                else if (DTCStatusMask == DEM_ISO_ST_PEN_MSK)
                {
                    DFES_VisSet (&Dem_DFESvisBufDTCFlt,
#if (DSM2AUTOSAR_SECFCM_SC > 0)
                            /* service low is exluded */
                                    (DFES_VIS_CLS_SERVICE_HIGH | DFES_VIS_CLS_OBD),
#else
                                    DFES_VIS_CLS_ALL,
#endif
                                    DFES_VIS_ST_SERVICE07,
                                    DFES_VIS_FLT_ALL);
                }
                else if (DTCStatusMask == DEM_ISO_ST_COF_MSK)
                {
                    DFES_VisSet (&Dem_DFESvisBufDTCFlt,
#if (DSM2AUTOSAR_SECFCM_SC > 0)
                            /* service low is exluded */
                                    (DFES_VIS_CLS_SERVICE_HIGH | DFES_VIS_CLS_OBD),
#else
                                    DFES_VIS_CLS_ALL,
#endif
                                    DFES_VIS_ST_SERVICE03,
                                    DFES_VIS_FLT_ALL);
                }
                else
                {
                    ; /* must not happen Det? */
                }
                DFES_VisSortHistOld2New(&Dem_DFESvisBufDTCFlt);

                /* trigger asynchron filter processing of entries */
                Dem_DTCFltSt = DEM_DTCFLT_UDS_ENTRIES_PENDING;
                Dem_DTCFltProcIdx = 0u;

            }
#if (DSM2AUTOSAR_DCMIF_SC == 2)
            else if (  (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
                     &&(DTCStatusMask == (DEM_ISO_ST_PEN_MSK | DEM_ISO_ST_COF_MSK | DEM_ISO_ST_FSC_MSK)) )
            {
                /* DTCStatusMask 0x2C is a special request addressing entries of
                 * ObdSrv07, ObdSrv03 and Service_History (healed from ObdSrv07)
                 * There will be no further filtering at isDTCFilterMatching() due to DTCStatusMask
                 * because FailedSinceClear is definitively set for those entries.
                 */
                DFES_VisSet (&Dem_DFESvisBufDTCFlt,
#if (DSM2AUTOSAR_SECFCM_SC > 0)
                                /* service low is excluded */
                                (DFES_VIS_CLS_SERVICE_HIGH | DFES_VIS_CLS_OBD),
#else
                                DFES_VIS_CLS_ALL,
#endif
                                (DFES_VIS_ST_SERVICE07|DFES_VIS_ST_SERVICE03|DFES_VIS_ST_SERVICE_HISTORY),
                                DFES_VIS_FLT_ALL);
                DFES_VisSortHistOld2New(&Dem_DFESvisBufDTCFlt);

                /* trigger asynchron filter processing of entries */
                Dem_DTCFltSt = DEM_DTCFLT_UDS_ENTRIES_PENDING;
                Dem_DTCFltProcIdx = 0u;
            }
#endif
            else if (DTCOrigin == DEM_DTC_ORIGIN_PERMANENT_MEMORY)
            {
                /* permanent means restriction to DFES entries */
                DFES_VisSet (&Dem_DFESvisBufDTCFlt, DFES_VIS_CLS_OBD, DFES_VIS_ST_PDTC, DFES_VIS_FLT_ALL);
                DFES_VisSortHistOld2New(&Dem_DFESvisBufDTCFlt);

                /* trigger asynchron filter processing of entries */
                Dem_DTCFltSt = DEM_DTCFLT_UDS_ENTRIES_PENDING;
                Dem_DTCFltProcIdx = 0u;

            }
            else if (DTCOrigin == DEM_DTC_ORIGIN_MIRROR_MEMORY)
            {
                /* mirror means restriction to DFES entries */
                DFES_VisSet (&Dem_DFESvisBufDTCFlt, DFES_VIS_CLS_ALL, DFES_VIS_ST_DELETED, DFES_VIS_FLT_ALL);
                DFES_VisSortHistOld2New(&Dem_DFESvisBufDTCFlt);

                /* trigger asynchron filter processing of entries */
                Dem_DTCFltSt = DEM_DTCFLT_UDS_ENTRIES_PENDING;
                Dem_DTCFltProcIdx = 0u;
            }
#if (DSM2AUTOSAR_SECFCM_SC > 0)
            else if (DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY)
            {
                /* secondary means restriction to DFES entries */
                setVisOfDTCSecFCM (&Dem_DFESvisBufDTCFlt);
                DFES_VisSortHistOld2New(&Dem_DFESvisBufDTCFlt);

                /* trigger asynchron filter processing of entries */
                Dem_DTCFltSt = DEM_DTCFLT_UDS_ENTRIES_PENDING;
                Dem_DTCFltProcIdx = 0u;
            }
#endif
            else
            {
                /* (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
                    && (  ( (DTCStatusMask != 0000 xx00)
#if (DSM2AUTOSAR_DCMIF_SC == 2)
                               && (DTCStatusMask != 0x2C )
#endif
                           )   ||(DTCStatusMask == 0x00)
                       )
                */

                /* each DTC must be filtered by DTCSTatus - so set request to clear the currently
                 *  filtered events so that it can start from scratch based on the new filter
                 *  criterion. The actual clearing happens inside Dem_DTCFilterProc() */
                Dem_stReqClrFlt = TRUE;

                /* trigger asynchron filter processing of all DTCs */
                Dem_DTCFltSt = DEM_DTCFLT_UDS_DTCS_PENDING;
                /* filter all events except DFC_Unused */
                Dem_DTCFltProcIdx = FIRST_VALID_EVENT;
            }

            /* store filter criteria for asynchron processing */
            Dem_DTCFltStatusMask = DTCStatusMask;
            Dem_DTCFltKind = DTCKind;
            Dem_DTCFltFormat = DTCFormat;
            Dem_DTCFltOrigin = DTCOrigin;
            Dem_DTCFltWithSeverity = FilterWithSeverity;
            Dem_DTCFltSeverity = DTCSeverityMask;
            Dem_DTCFltForFDC = FilterForFaultDetectionCounter;

            /* init asynchron filtering */
            Dem_DTCFltProcCnt = 0u;

            /* init result output with 1st entry / 1st valid event */
            Dem_DTCFltRsltIdx = Dem_DTCFltProcIdx;
        }

        DSM_LCK_START();
        /* Update marker to indicate that this function has reached its end and now Dem_DTCFilterProc()
         * is free to start afresh based on the updated filter */
        Dem_stCoorrFlt = DEM_SETDTCFLT_EXIT;
        DSM_LCK_END();
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Prepare output of UDS snapshot records and return absolute number
 *
 * DFES_FrzFr (without DFES_ExtdFrzFr)
 * and additional records supported for each entry are counted
 * envblocks are supported (DSM2AUTOSAR_DCMIF_SC != 1)
 * Rec20,Rec30 and Rec40 are supported (DSM2AUTOSAR_DCMIF_SC == 1)
 *
 * \param
 * \return  Dem_ReturnSetFilterType
 * \retval  *NumberOfFilteredRecords
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnSetFilterType Dem_SetFreezeFrameRecordFilter(
                            Dem_DTCFormatType DTCFormat,
                            uint16* NumberOfFilteredRecords)
{
    Dem_ReturnSetFilterType retVal;
    uint8 idxFES;
    uint ctLoop;

    retVal = DEM_FILTER_ACCEPTED;
    Dem_numDTCFltRec = 0;

    if (isDemDTCFormatType(DTCFormat) == FALSE)
    {
        retVal = DEM_WRONG_FILTER;
        /* should return WRONG_DTCFORMAT but not yet defined in the AR4.0.3 */
        return retVal;
    }

    /* last request is not yet processed, this is a regular Dcm usecase
    if (Dem_DFESvisBufDTCFltRec.count > Dem_DTCFltRecRsltIdx +1) */

    /* restriction is to DEM_DTC_ORIGIN_PRIMARY by (Dem210) so
       filter DFES for OBD and service DFES entries with freezeframe data without
       deleted, shadow, erased PDTC entries */
    DFES_VisSet (&Dem_DFESvisBufDTCFltRec, DFES_VIS_CLS_ALL,
        (DFES_VIS_ST_SERVICE07|DFES_VIS_ST_SERVICE03|DFES_VIS_ST_SERVICE_HISTORY),
        DFES_VIS_FLT_NO);

#if (DSM2AUTOSAR_DCMIF_SC == 1)
    Dem_Filter(&Dem_DFESvisBufDTCFltRec);
#endif

    /* apply chronological order, however order is unspecified by AUTOSAR */
    DFES_VisSortHistOld2New(&Dem_DFESvisBufDTCFltRec);

    /* Each fault entry in DFES may have different number of stored records; therefore loop over all
     * elements in the buffer to find and calculate the total number of filtered records.
     */
    for(ctLoop = 0; ctLoop < (uint)Dem_DFESvisBufDTCFltRec.count; ctLoop++)
    {
        idxFES = Dem_DFESvisBufDTCFltRec.buffer[ctLoop];
#if (DSM2AUTOSAR_DCMIF_SC == 1)
        /* Is REC30 available for the entry? */
        if(DFESObsvr_IsRec30Exist(idxFES) != FALSE)
        {
            Dem_numDTCFltRec++;
        }
        /* Is REC40 available for the entry? */
        if(DFESObsvr_IsRec40Exist(idxFES) != FALSE)
        {
            Dem_numDTCFltRec++;
        }
        /* REC20 and Freeze frame data are supported for all entries */
        Dem_numDTCFltRec += 2;
#else
        /* Total number of snapshot records for an entry = No. of stored Env blocks + 1(for DFES_FrzFr)*/
        Dem_numDTCFltRec = Dem_numDTCFltRec + (SrvB_Min_U8(DFES_ctFrq[idxFES], DFES_numEnvBlk)) + 1;
#endif
    }

    *NumberOfFilteredRecords = Dem_numDTCFltRec;

    Dem_DTCFltRecRsltIdx = 0u;

    /* store DTC format for asynchron processing */
    Dem_DTCFltRecFormat = DTCFormat;

    return (retVal);

}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Read status of DTC
 *
 *
 * \param   DTC
 * \param   DTCOrigin
 * \return  Dem_ReturnGetStatusOfDTCType
 * \retval  *DTCStatus
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetStatusOfDTCType Dem_GetStatusOfDTC(
                            uint32              DTC,
                            Dem_DTCKindType     DTCKind,
                            Dem_DTCOriginType   DTCOrigin,
                            uint8*              DTCStatus)
{
    Dem_ReturnGetStatusOfDTCType retVal;
    uint idxFES;
    uint event;

    retVal = DEM_STATUS_WRONG_DTC;
    PARAM_UNUSED(DTCKind);

    /* formal checks on parameters */

    if (isDemDTCOriginType(DTCOrigin) == FALSE)
    {
        retVal = DEM_STATUS_WRONG_DTCORIGIN;
        return retVal;
    }

    /* check whether DTC matches to DTCOrigin.
    PRIMARY is fullfilled for all DTCs, PERMANENT and MIRROR might restrict existing
    fault entry with appropriate state, DCM uses PRIMARY and MIRROR */
    if (  (DTCOrigin != DEM_DTC_ORIGIN_PRIMARY_MEMORY)
        &&(DTCOrigin != DEM_DTC_ORIGIN_MIRROR_MEMORY)
#if (DSM2AUTOSAR_SECFCM_SC > 0)
        &&(DTCOrigin != DEM_DTC_ORIGIN_SECONDARY_MEMORY)
#endif
    )
    {
        retVal = DEM_STATUS_WRONG_DTCORIGIN;
        /* Det ? */
        return retVal;
    }


    /* apply DTCOrigin filter */
    if (DTCOrigin == DEM_DTC_ORIGIN_MIRROR_MEMORY)
    {
        idxFES = getDFESEntryOfDTC(DTC, DEM_ORIGIN_MIRROR, 0, (uint8)DEM_DTC_FORMAT_UDS);
        if((idxFES != IDX_NOT_VALID)
#if((DSM2AUTOSAR_DCMIF_SC == 0) || (DSM2AUTOSAR_DCMIF_SC == 1))
        && (isDTCfiltered(DFES_numDFC[idxFES]) == FALSE)
#endif
        )
        {
            *DTCStatus = getDTCStatusOfEvent(DFES_numDFC[idxFES]);
            retVal = DEM_STATUS_OK;
        }
    }
    else if (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
    {
        event = getEventOfDTC(DTC, (uint8)DEM_DTC_FORMAT_UDS);
        if (event != INVALID_EVENT)
        {
#if((DSM2AUTOSAR_DCMIF_SC == 0) || (DSM2AUTOSAR_DCMIF_SC == 1))
            if(isDTCfiltered((uint16)event) == FALSE)
#endif
            {
                *DTCStatus = getDTCStatusOfEvent(event);
                retVal = DEM_STATUS_OK;
#if (DSM2AUTOSAR_SECFCM_SC > 0)
                /* exclude secondary memory DTC, independent of whether DTC is already stored in DFES or not */
                idxFES = getDFESEntryOfDTC(DTC, DEM_ORIGIN_SECONDARY, 0, (uint8)DEM_DTC_FORMAT_UDS);
                if( (IsEventSecFCM(event) != FALSE ) || (idxFES != IDX_NOT_VALID)   )
                {
                    retVal = DEM_STATUS_WRONG_DTC;
                }
#endif
            }
        }
        else
        {
            retVal = DEM_STATUS_WRONG_DTC;
        }
    }
#if (DSM2AUTOSAR_SECFCM_SC > 0)
    else if (DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY)
    {
        idxFES = getDFESEntryOfDTC(DTC, DEM_ORIGIN_SECONDARY, 0, (uint8)DEM_DTC_FORMAT_UDS);
        if(idxFES != IDX_NOT_VALID)
        {
#if((DSM2AUTOSAR_DCMIF_SC == 0) || (DSM2AUTOSAR_DCMIF_SC == 1))
           if(isDTCfiltered(DFES_numDFC[idxFES]) == FALSE)
#endif
            {
                *DTCStatus = getDTCStatusOfEvent(DFES_numDFC[idxFES]);
                retVal = DEM_STATUS_OK;
            }
        }
        else
        {
            retVal = DEM_STATUS_WRONG_DTC;
        }
    }
#endif
    else
    {
        retVal = DEM_STATUS_WRONG_DTCORIGIN;
        /* Det ? */
        return retVal;
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Read supported bits of DTCstatus
 *
 * \param   void
 * \return  Std_ReturnType
 * \retval  *DTCStatusMask
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetDTCStatusAvailabilityMask(
                            uint8* DTCStatusMask)
{
    Std_ReturnType retVal;

    retVal = E_OK;

    *DTCStatusMask = DEM_DTC_STATUS_AVAILABILITY_MSK;

    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return number of DTCs matching to filter criteria
 *
 * If DTCFilter is still in asycnhron processing pending will be returned
 *
 * \param   void
 * \return  Dem_ReturnGetNumberOfFilteredDTCType
 * \retval  *NumberOfFilteredDTC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetNumberOfFilteredDTCType Dem_GetNumberOfFilteredDTC(
                            uint16* NumberOfFilteredDTC)
{
    Dem_ReturnGetNumberOfFilteredDTCType retVal;

    retVal = DEM_NUMBER_FAILED;

    switch (Dem_DTCFltSt)
    {
        case DEM_DTCFLT_IDLE :
        {
            /* no filter has been set before! */
            /* Det? */
            retVal = DEM_NUMBER_FAILED;
            break;
        }

        case DEM_DTCFLT_UDS_ENTRIES_PENDING :
        case DEM_DTCFLT_UDS_DTCS_PENDING :
        {
            retVal = DEM_NUMBER_PENDING;
            break;
        }

        case DEM_DTCFLT_UDS_ENTRIES_RSLT :
        case DEM_DTCFLT_OBD_ENTRIES_RSLT :
        case DEM_DTCFLT_UDS_DTCS_RSLT :
        {
            *NumberOfFilteredDTC = Dem_DTCFltProcCnt;
            retVal = DEM_NUMBER_OK;
            break;
        }

        default :
        {
            /* must not happen */
            /* Det? */
            break;
        }
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Read DTCs matching to filter
 *
 * Function works incremental so a global counter is necessary.
 * Depending on filter, loop all events or only DFES entries.
 *
 * \param
 * \return  Dem_ReturnGetNextFilteredDTCType
 * \retval  *DTC requested DTC
 * \retval  *DTCStatus status of requested DTC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetNextFilteredDTCType Dem_GetNextFilteredDTC(
                            uint32* DTC,
                            uint8*  DTCStatus)
{

    Dem_ReturnGetNextFilteredDTCType retVal;
    uint event;

    *DTC = 0u;
    *DTCStatus = 0x00;

    /* result loops of NextFilteresDTC, NextFilteredDTCAndFDC,
    NextFilteredDTCandSeverity are linked */
    retVal = getNextFilteredEvent(&event);

    if (retVal == DEM_FILTERED_OK)
    {
        *DTC = getDTCOfEvent(event, (uint8)Dem_DTCFltFormat);
        *DTCStatus = getDTCStatusOfEvent(event);
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Read DTC with special event timing
 *
 * Only possible for DTC/events stored in DFES.
 *
 * \param   DTCRequest kind of request
 * \param   DTCKind ALL or EMISSION_REL
 * \return  Dem_ReturnGetDTCByOccurrenceTimeType
 * \retval  *DTC requested DTC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetDTCByOccurrenceTimeType Dem_GetDTCByOccurrenceTime(
                            Dem_DTCRequestType  DTCRequest,
                            Dem_DTCKindType     DTCKind,
                            uint32*             DTC)
{

    Dem_ReturnGetDTCByOccurrenceTimeType retVal;

    retVal = DEM_OCCURR_FAILED;
    *DTC = 0u; /* required if no DTC found Dem221 */

    /* formal checks on parameters */
    if (isDemDTCKindType(DTCKind) == FALSE)
    {
        retVal = DEM_OCCURR_WRONG_DTCKIND;
        return retVal;
    }

    /* check whether DTC matches to DTCKind, DCM calls only with
    DTC_KIND_ALL */
    if (DTCKind != DEM_DTC_KIND_ALL_DTCS)
    {
        retVal = DEM_OCCURR_WRONG_DTCKIND;
        /* Det ? */
        return retVal;
    }

    switch (DTCRequest)
    {
        case DEM_FIRST_FAILED_DTC:
        {
            if (DFES_ISOFrstFailDFC != DFC_UNUSED)
            {
                *DTC = getDTCOfEvent(DFES_ISOFrstFailDFC, (uint8)DEM_DTC_FORMAT_UDS);
                retVal = DEM_OCCURR_OK;
            }
            break;
        }

        case DEM_FIRST_DET_CONFIRMED_DTC:
        {
            if (DFES_ISOFrstCnfDFC != DFC_UNUSED)
            {
                *DTC = getDTCOfEvent(DFES_ISOFrstCnfDFC, (uint8)DEM_DTC_FORMAT_UDS);
                retVal = DEM_OCCURR_OK;
            }
            break;
        }

        case DEM_MOST_RECENT_FAILED_DTC:
        {
            if (DFES_ISORcntFailDFC != DFC_UNUSED)
            {
                *DTC = getDTCOfEvent(DFES_ISORcntFailDFC, (uint8)DEM_DTC_FORMAT_UDS);
                retVal = DEM_OCCURR_OK;
            }
            break;
        }

        case DEM_MOST_REC_DET_CONFIRMED_DTC:
        {
            if (DFES_ISORcntCnfDFC != DFC_UNUSED)
            {
                *DTC = getDTCOfEvent(DFES_ISORcntCnfDFC, (uint8)DEM_DTC_FORMAT_UDS);
                retVal = DEM_OCCURR_OK;
            }
            break;
        }

        default :
        {
            /* must not happen */
            /* Det? */
            break;
        }
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return the filtered freeze frame records
 *
 * DFES_FrzFr (without DFES_ExtdFrzFr)
 * and additional records supported for each entry are returned.
 * envblocks are supported (DSM2AUTOSAR_DCMIF_SC != 1)
 * Rec20,Rec30 and Rec40 are supported (DSM2AUTOSAR_DCMIF_SC == 1)
 * if there is no configurated number per snapshot record,
 * they are ordered chronological.
 *
 * \param
 * \return  Dem_ReturnGetNextFilteredDTCType
 * \retval
 * \retval  *DTC
 * \retval  *RecordNumber with relative addressing (changed to relative addressing with AR402)
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetNextFilteredDTCType Dem_GetNextFilteredRecord(
                            uint32* DTC,
                            uint8*  RecordNumber)
{
    Dem_ReturnGetNextFilteredDTCType retVal;
    uint event;
    uint8 idxFES;
#if(DSM2AUTOSAR_DCMIF_SC != 1)
    uint8 numRecord;
#endif
    static uint8 bufferIdx;
    static uint8 recordIdx;

    retVal = DEM_FILTERED_NO_MATCHING_DTC;
    if (Dem_DTCFltRecRsltIdx == 0)
    {/* Initialisation condition for static variables,Dem_DTCFltRecRsltIdx = 0 implies
        there is a new request to read filtered records */
        bufferIdx = 0;
        recordIdx = 0;
    }
    if (Dem_DTCFltRecRsltIdx < Dem_numDTCFltRec)
    {
        /* Get the DFES Idx from the filtered(as per visibility) buffer */
        idxFES = Dem_DFESvisBufDTCFltRec.buffer[bufferIdx];
#if(DSM2AUTOSAR_DCMIF_SC != 1)
        /* Calculate the total number of snapshot records for an entry = No. of stored Env blocks + 1(for DFES_FrzFr)*/
        numRecord = SrvB_Min_U8(DFES_ctFrq[idxFES], DFES_numEnvBlk) + 1 ;
#endif
        event = DFES_numDFC[idxFES];
        *DTC = getDTCOfEvent(event, (uint8)Dem_DTCFltRecFormat);
        *RecordNumber =  recordIdx;
#if(DSM2AUTOSAR_DCMIF_SC == 1)
        /* Support of REC20 information not yet sent */
        if(recordIdx == 0u)
        {
            /* REC20 supported for all DFES entries */
            recordIdx = (uint8)DEM_REC20;
        }
        /* Support of REC30 information not yet sent and REC30 for this entry exist */
        else if((recordIdx == (uint8)DEM_REC20) && (DFESObsvr_IsRec30Exist(idxFES) != FALSE))
        {
            /* REC30 supported, send it to output */
            recordIdx = (uint8)DEM_REC30;
        }
        /* Support of REC40 information not yet sent and REC40 for this entry exist */
        else if(((recordIdx == (uint8)DEM_REC20) || (recordIdx == (uint8)DEM_REC30)) && (DFESObsvr_IsRec40Exist(idxFES) != FALSE))
        {
            /* REC40 supported, send it to output */
            recordIdx = (uint8)DEM_REC40;
        }
        else
        {
            /* reset the record index and increment buffer index to the next element in filter buffer*/
            recordIdx = 0;
            bufferIdx++;
        }
#else
        recordIdx++;

        if (recordIdx == numRecord)
        {
            /* reset the record index and increment buffer index to the next element in filter buffer*/
            recordIdx = 0;
            bufferIdx++;
        }
#endif
        retVal = DEM_FILTERED_OK;

        Dem_DTCFltRecRsltIdx++;

    }
    else
    {
        ;
        /* negative return value is default */
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Read DTCs and FaultDebounceCounter matching to filter
 *
 * Function works incremental so a global counter is necessary.
 * Depending on filter, loop all events or only DFES entries.
 *
 * \param
 * \return  Dem_ReturnGetNextFilteredDTCType
 * \retval  *DTC requested DTC
 * \retval  *DTCFaultDetectionCounter debounce counter of DTC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetNextFilteredDTCType Dem_GetNextFilteredDTCAndFDC(
                            uint32* DTC,
                            sint8*  DTCFaultDetectionCounter)
{
    Dem_ReturnGetNextFilteredDTCType retVal;
    uint event;

    /* result loops of NextFilteresDTC, NextFilteredDTCAndFDC,
    NextFilteredDTCandSeverity are linked */
    retVal = getNextFilteredEvent(&event);

    if (retVal == DEM_FILTERED_OK)
    {
        *DTC = getDTCOfEvent(event, (uint8)Dem_DTCFltFormat);
        *DTCFaultDetectionCounter = DSM_GetDebFaultDetCnt(numEvent2DfcType(event));
    }
    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Read DTCs and DTCSeverity matching to filter
 *
 * Function works incremental so a global counter is necessary.
 * Depending on filter, loop all events or only DFES entries.
 *
 * \param
 * \return  Dem_ReturnGetNextFilteredDTCType
 * \retval  *DTC requested DTC
 * \retval  *DTCStatus status of requested DTC
 * \retval  *DTCSeverity configuration attribute of requested DTC
 * \retval  *DTCFunctionalUnit configuration attribute of requested DTC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetNextFilteredDTCType Dem_GetNextFilteredDTCAndSeverity(
                            uint32*                 DTC,
                            uint8*                  DTCStatus,
                            Dem_DTCSeverityType*    DTCSeverity,
                            uint8*                  DTCFunctionalUnit)
{
    Dem_ReturnGetNextFilteredDTCType retVal;
    uint event;

    /* result loops of NextFilteresDTC, NextFilteredDTCAndFDC,
    NextFilteredDTCandSeverity are linked */
    retVal = getNextFilteredEvent(&event);

    if (retVal == DEM_FILTERED_OK)
    {
        *DTC = getDTCOfEvent(event, (uint8)Dem_DTCFltFormat);
        *DTCStatus = getDTCStatusOfEvent(event);
        *DTCSeverity = getDTCSeverityOfEvent(event);
        *DTCFunctionalUnit = getDTCFuncUnitOfEvent(event);
    }

    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Read configurated DTC format
 *
 *
 * \param
 * \return  uint8, using values defined by AR
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_DTCTranslationFormatType Dem_GetTranslationType(void)
{
    return (DEM_DTC_TRANSLATION_USED);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Read DTCSeverity of DTC
 *
 *
 * \param   DTC
 * \return  Dem_ReturnGetSeverityOfDTCType
 * \retval  *DTCSeverity configuration attribute of requested DTC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetSeverityOfDTCType Dem_GetSeverityOfDTC(
                            uint32                  DTC,
                            Dem_DTCSeverityType*    DTCSeverity)
{
    Dem_ReturnGetSeverityOfDTCType retVal;
    uint event;

    event = getEventOfDTC(DTC, (uint8)DEM_DTC_FORMAT_UDS);

    if (event != INVALID_EVENT)
    {
        *DTCSeverity = getDTCSeverityOfEvent(event);
        retVal = DEM_GET_SEVERITYOFDTC_OK;
    }
    else
    {
        retVal = DEM_GET_SEVERITYOFDTC_WRONG_DTC;
    }


    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Read DTCFunctionalUnit of DTC
 *
 *
 * \param   DTC
 * \return  Dem_ReturnGetFunctionalUnitOfDTCType
 * \retval  *DTCFunctionalUnit configuration attribute of requested DTC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetFunctionalUnitOfDTCType Dem_GetFunctionalUnitOfDTC(
                            uint32 DTC,
                            uint8* DTCFunctionalUnit)
{
    Dem_ReturnGetFunctionalUnitOfDTCType retVal;
    uint event;

    event = getEventOfDTC(DTC, (uint8)DEM_DTC_FORMAT_UDS);

    if (event != INVALID_EVENT)
    {
        *DTCFunctionalUnit = getDTCFuncUnitOfEvent(event);
        retVal = DEM_GET_SEVERITYOFDTC_OK;
    }
    else
    {
        retVal = DEM_GET_SEVERITYOFDTC_WRONG_DTC;
    }


    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/*******************************/
/* Access to environment data */
/*******************************/


/**
 ***************************************************************************************************
 * Disable update of environment data, in order to prevent environment data from
 * changing while reading.
 *
 * Function signature is as defined in AR403. But the logic is still as per AR402 at the moment.
 *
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
Dem_ReturnDisableDTCRecordUpdateType Dem_DisableDTCRecordUpdate(
                            uint32 DTC,
                            Dem_DTCOriginType DTCOrigin)
{
    Dem_ReturnDisableDTCRecordUpdateType retVal;

    /* The input arguments are currently unused since only the function signature is changed to
     * comply with AR4.0.3 but the algorithm/functionality is still as per AR4.0.2 */
    PARAM_UNUSED(DTC);
    PARAM_UNUSED(DTCOrigin);

    /* Initialize with ALL OK (since no check on sanity of input arguments is done currently */
    retVal = DEM_DISABLE_DTCRECUP_OK;

    /* new feature in DFES for AUTOSAR */
    if(DFES_ctlSetting(DFES_CTLSET_DISABLE_DTC_REC_UPDT, 0) == 0u)
    {
        /* Something went wrong, disabling not possible at the moment */
        retVal = DEM_DISABLE_DTCRECUP_PENDING;
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Enable update of environment data
 *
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
Std_ReturnType Dem_EnableDTCRecordUpdate(void)
{
    Std_ReturnType retVal;

    retVal = E_OK;

    if(DFES_ctlSetting(DFES_CTLSET_ENABLE_DTC_REC_UPDT, 0) == 0u)
    {
       retVal = E_NOT_OK;
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Map FreezeFrame access APIs to one internal function
 *
 *
 * \param   idxFES index number of DFES entry
 * \param   RecordNumber
 * \param   ReportTotalRecord or single DataId
 * \param   ReportDTCSnapshotRecordNumber add DTCSnapshotRecordNumber according ISO14229
 * \param   ReportDTCSnapshotRecordNumberOfIdentifiers add DTCSnapshotRecordNumberOfIdentifiers according ISO14229
 * \param   ReportDataIdentifiers add DataIdentifiers according ISO14229
 * \param   DataId only relevant for ReportTotalRecord=FALSE
 * \return  Dem_RetGetDfesIntDatTyp
                DEM_DFESINTDAT_OK           (0x00)  all ok
                DEM_DFESINTDAT_ENTRY        (0x01)  entry not found
                DEM_DFESINTDAT_BUFSIZE      (0x02)  bufsize too small
                DEM_DFESINTDAT_RECORD       (0x03)  wrong RecordNumber
                DEM_DFESINTDAT_RECORD_EMPTY (0x04)  Record number is valid, but not yet stored
 * \retval  *DestBuffer target buffer
 * \retval  *BufSize IN:    available size in target buffer
 *                   OUT:   used size of target buffer
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_RetGetDfesIntDatTyp getDFESEntryFreezeFrameDataInternal(
                            uint idxFES,
                            uint8 RecordNumber,
                            boolean ReportTotalRecord,
                            boolean ReportDTCSnapshotRecordNumber,
                            boolean ReportDTCSnapshotRecordNumberOfIdentifiers,
                            boolean ReportDataIdentifiers,
                            uint16  DataId,
                            uint8*  DestBuffer,
                            uint16* BufSize)
{
    Dem_RetGetDfesIntDatTyp  retVal;


    retVal = DEM_DFESINTDAT_OK;

    /*** !access to DFES entry needs in fact protection against preemption! ***/
    /* but DFES visibility does no protection, either */
    /* solution could be inside implementation of Dem_DisableDTCRecordUpdate() */
    if(idxFES != IDX_NOT_VALID)
    {
      uint32  numLngth;
      uint32  numLngthRef;/* pure data size in bytes */
      uint    idxBuf;     /* index in return buffer */
      uint    idxParam;   /* index of signal calibration parameter */
      uint    idxByte;    /* byte index for signal data values */
      uint    limitParam;
      uint    ctBytes;
      uint    ctElm;
      uint16  destBufAvl; /* bytes left in target Buffer */
      uint16  numElm;     /* buffer for data element number  */



      destBufAvl  = *BufSize;
      idxBuf      = 0u;
      idxByte     = 0u;

      if (ReportDTCSnapshotRecordNumber != FALSE)
      {
          if (destBufAvl >= 1)
          {
              /* DTCSnapshotRecordNumber */
              /* MISRA RULE 12.13 VIOLATION: postincrement operator increases readability */
              DestBuffer[idxBuf++] = RecordNumber;

              destBufAvl -= 1;
          }
          else
          {
              /* buffer to small */
              retVal = DEM_DFESINTDAT_BUFSIZE;
              return retVal;
          }
      }

      if (RecordNumber == 0x00)
      {
        /* DFES_FrzFr */
#if (DFES_CNF_NUM_FRZFR_DID == 0)
        uint32  valSigBuf;  /* buffer for assembling the value */
#else
        Dcm_DIDIndexType_tst  idxDid;
#endif

        /* evaluate FrzFr calibration */
        limitParam = Dem_EvalEnvDataCalibration(
#if (DFES_CNF_NUM_FRZFR_DID == 0)
                                DFES_adAsgnFrzFrSig,
#else
                                DFES_adAsgnFrzFrDid,
#endif
                                DFES_CNF_NUM_FRZFR_ELM,
                                DFES_CNF_NUM_FRZFR_BYTES,
#if (DFES_CNF_NUM_FRZFR_DID == 0)
                                DEM_SIGNAL_DATA_ELEMENT,
#else
                                DEM_DID_DATA_ELEMENT,
#endif
                                &ctElm,
                                &ctBytes
                                );

        if (ReportDTCSnapshotRecordNumberOfIdentifiers != FALSE)
        {
            if (destBufAvl >= 1)
            {
                /* DTCSnapshotRecordNumberOfIdentifiers */
                /* MISRA RULE 12.13 VIOLATION: postincrement operator increases readability */
                DestBuffer[idxBuf++] = (uint8)ctElm;

                destBufAvl -= 1;
            }
            else
            {
                /* buffer to small */
                retVal = DEM_DFESINTDAT_BUFSIZE;
                return retVal;
            }
        }

        if (ReportTotalRecord != FALSE)
        {
            /* check required buffer for total record, check single element request later */
            if (ReportDataIdentifiers != FALSE)
            {
                /* considering dataIdentifiers (2 byte each) and snapshotData  */
                if ( destBufAvl < (ctBytes + (ctElm * 2)) )
                {
                    /* buffer to small */
                    retVal = DEM_DFESINTDAT_BUFSIZE;
                    return retVal;
                }
            }
            else
            {
                /* considering snapshotData  */
                if ( destBufAvl < ctBytes  )
                {
                    /* buffer to small */
                    retVal = DEM_DFESINTDAT_BUFSIZE;
                    return retVal;
                }
            }
        }

        for (idxParam=0u; idxParam < limitParam; idxParam++)
        {

#if (DFES_CNF_NUM_FRZFR_DID == 0)
            numElm   = DFES_adAsgnFrzFrSig[idxParam]; /* signal number from calibration */

            /* get length of signal, not available signals, have a length of 0 */
            numLngth = (uint32)Signals_GetSigLngth((Signals_Num_t)numElm, SIGNALS_NORM_DIA);
            numLngth = numLngth >> 3; /* divide by 8 to get number of bytes       */
#else
            numElm   = DFES_adAsgnFrzFrDid[idxParam]; /* DID number from calibration */

            if(E_OK == Dcm_GetIndexOfDID(numElm, &idxDid))  /* Get index of DID */
            {
                if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numElm)) /* Get size of DID */
                {
                }
                else
                {
                    numLngth = 0u;
                }
            }
            else
            {
                numLngth = 0u;
            }
#endif
            numLngthRef = numLngth;

            /* read all or single data element but skip empty elements */
            if ( ((ReportTotalRecord != FALSE) || (numElm == DataId)) && (numLngth > 0u))
            {
                if (ReportDataIdentifiers != FALSE)
                {
                    numLngth += 2;
                }

                /* check if there is space for data in target buffer */
                if (numLngth <= destBufAvl)
                {
                    if (ReportDataIdentifiers != FALSE)
                    {
                        /* copy dataIdentifier to buffer */

                        /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                        DestBuffer[idxBuf++] = (uint8) ((numElm & 0xFF00)>> 0x08); /* DID_HB */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                        DestBuffer[idxBuf++] = (uint8) (numElm);    /* DID_LB */

                        destBufAvl -= 2;
                    }
#if (DFES_CNF_NUM_FRZFR_DID == 0)
                    /* Fetch value from Signal. Value must be copied byte by byte
                     * because it may start on an odd adress or have an odd length */
                    valSigBuf = 0;
                    numLngth = numLngthRef;

                    while(numLngth > 0u)
                    {
                        valSigBuf |= ((uint)(DFES_FrzFrVal[((idxFES * (uint)DFES_numSumTotFrzFrRAM)
                                                         + idxByte )]) <<
                                                         ((uint32)(numLngthRef - numLngth) << 3u));
                        idxByte ++;
                        numLngth --;
                    }

                    /* Fill buffer with Snapshot data, highBytes first */
                    for(numLngth = numLngthRef; numLngth > 0u; numLngth--)
                    {
                        /* MISRA RULE 47 VIOLATION: Conversion is required here. */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                        DestBuffer[idxBuf++] =
                                        (uint8)( ( valSigBuf >> (0x08 * (numLngth-1)) ) & 0xFF );
                    }
#else
                    numLngth = numLngthRef;
                    for(; 0 < numLngth; numLngth--)
                    {
                        DestBuffer[idxBuf] =
                        DFES_FrzFrVal[(idxFES * (uint)DFES_numSumTotFrzFrRAM)
                                                           + idxByte];
                        idxBuf++;
                        idxByte++;
                    }
#endif
                    destBufAvl -= (uint16)numLngthRef;
                }
                else
                {
                    /* end for loop Det? */
                    /* provided buffer is to small */
                    retVal = DEM_DFESINTDAT_BUFSIZE;
                    return retVal;
                }
            }
            else
            {
                /* current data value is not requested, move only idxByte position */
                idxByte += (uint)numLngthRef;
            }
        }
        /* return the number of written bytes, value is zero if no data element found */
        *BufSize = (uint16)idxBuf;

      }
#if(DSM2AUTOSAR_DCMIF_SC == 1)
      else if (RecordNumber == DEM_REC20)
      {
            const uint16 * adAvlElm;                       /* pointer to start of DID list                                               */
            uint   ctElmCmnRec20;                          /* variable to hold total number of valid DIDs configured in common array     */
            uint   ctBytesCmnRec20;                        /* variable to hold total bytes required by DIDs configured in common array   */
            uint   ctElmRec20;                             /* variable to hold total number of DIDs configured for an event              */
            uint   ctBytesRec20;                           /* variable to hold total bytes required by DIDs configured for an event      */
            uint16 numCheck;                               /* variable to hold name of DFC                                               */
            uint8  limitParamRec20;                        /* variable to hold total number of DIDs configured in event specific array   */
            uint8  limitParamCmnRec20;                     /* variable to hold total number of DIDs configured in common array           */
            uint8  rec20Data[DFESOBSVR_NUM_REC20_BYTES];   /* Local array to get REC20 data                                              */
            Dcm_DIDIndexType_tst  idxDid;

            /* Get the DFC in requested index */
            numCheck = DFES_numDFC[idxFES];

            /* Common part of REC20 */
            /* Get the start address of DID of common DID calibration array */
            adAvlElm = DFESOBSVR_REC20_CMN_DID;

            /* Get the total valid elements, total bytes required */
            /* No data is lost due to type casting since          */
            /* DFESOBSVR_NUM_REC20_CMN_DID is restricted to 255   */
            limitParamCmnRec20 = (uint8)Dem_EvalEnvDataCalibration(
                                        adAvlElm,
                                        DFESOBSVR_NUM_REC20_CMN_DID,
                                        DFESOBSVR_NUM_REC20_BYTES,
                                        DEM_DID_DATA_ELEMENT,
                                        &ctElmCmnRec20,
                                        &ctBytesCmnRec20
                                        );

            /* Event specific part of REC20 */
            /* Get the start address of DID of event specific DID calibration array */
            adAvlElm = DFESOBSVR_REC20_DID;
            adAvlElm = adAvlElm + (SrvB_Mul_U32U32_U32((uint32)numCheck,DFESOBSVR_NUM_REC20_DID));

            /* Get the total valid elements, total bytes required */
            /* No data is lost due to type casting since          */
            /* DFESOBSVR_NUM_REC20_DID is restricted to 255       */
            limitParamRec20 = (uint8)Dem_EvalEnvDataCalibration(
                                        adAvlElm,
                                        DFESOBSVR_NUM_REC20_DID,
                                        (uint)(DFESOBSVR_NUM_REC20_BYTES - ctBytesCmnRec20),
                                        DEM_DID_DATA_ELEMENT,
                                        &ctElmRec20,
                                        &ctBytesRec20
                                        );

            /* Total valid elements and total bytes required  */
            /* Common part + Event specific part              */
            ctElmRec20 += ctElmCmnRec20;
            ctBytesRec20 += ctBytesCmnRec20;

            /* Is DTCSnapshotRecordNumberOfIdentifiers requested? */
            if (ReportDTCSnapshotRecordNumberOfIdentifiers != FALSE)
            {
                if (destBufAvl >= 1)
                {
                    /* DTCSnapshotRecordNumberOfIdentifiers */
                    /* MISRA RULE 12.13 VIOLATION: postincrement operator increases readability */
                    DestBuffer[idxBuf++] = (uint8)ctElmRec20;

                    destBufAvl -= 1;
                }
                else
                {
                    /* buffer too small */
                    retVal = DEM_DFESINTDAT_BUFSIZE;
                    return retVal;
                }
            }

            /* Is TotalRecord requested? */
            if (ReportTotalRecord != FALSE)
            {
                /* check required buffer for total record, check single element request later */
                if (ReportDataIdentifiers != FALSE)
                {
                    /* considering dataIdentifiers (2 byte each) and snapshotData  */
                    if ( destBufAvl < (ctBytesRec20 + (ctElmRec20 * 2)) )
                    {
                        /* buffer to small */
                        retVal = DEM_DFESINTDAT_BUFSIZE;
                        return retVal;
                    }
                }
                else
                {
                    /* considering snapshotData  */
                    if ( destBufAvl < ctBytesRec20  )
                    {
                        /* buffer too small */
                        retVal = DEM_DFESINTDAT_BUFSIZE;
                        return retVal;
                    }
                }
            }

            /* Get the REC20 data                                               */
            /* No data loss due to type cast as idxFES is restricted to 63      */
            /* and DFESOBSVR_NUM_REC20_BYTES(ctBytesRec20) is restricted to 255 */
            /* Return value is not considered as we are sure that REC20         */
            /* is available for all DFES entries                                */
            (void)DFESObsvr_GetRecData(RecordNumber,&rec20Data[0],(uint8)ctBytesRec20,(uint8)idxFES);

            /* Common part of REC20 */
            /* Get the start address of DID of common DID calibration array */
            adAvlElm = DFESOBSVR_REC20_CMN_DID;

            for (idxParam = 0u; idxParam < limitParamCmnRec20; idxParam++)
            {
                /* Element number from calibration */
                numElm = adAvlElm[idxParam];
                numLngth = 0u;

                /* Get index of DID */
                if(E_OK == Dcm_GetIndexOfDID(numElm, &idxDid))
                {
                    /* Get size of DID */
                    if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numElm))
                    {
                        /* Size of DID available */
                    }
                    else
                    {
                        numLngth = 0u;
                    }
                }

                /* Store the exact size of DID */
                numLngthRef = numLngth;

                /* Read all or single data element but skip empty elements */
                if ( ((ReportTotalRecord != FALSE) || (numElm == DataId)) && (numLngth > 0u))
                {
                    if (ReportDataIdentifiers != FALSE)
                    {
                        numLngth += 2;
                    }

                    /* check if there is space for data in target buffer */
                    if (numLngth <= destBufAvl)
                    {
                        if (ReportDataIdentifiers != FALSE)
                        {
                            /* copy dataIdentifier to buffer */
                            /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                            DestBuffer[idxBuf++] = (uint8) ((numElm & 0xFF00)>> 0x08); /* DID_HB  */
                            /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                            DestBuffer[idxBuf++] = (uint8) (numElm);    /* DID_LB */

                            destBufAvl -= 2;
                        }

                        /* Store the value corresponding to DID stored above */
                        numLngth = numLngthRef;
                        for(; 0 < numLngth; numLngth--)
                        {
                            /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                            DestBuffer[idxBuf++] = rec20Data[idxByte++];
                        }

                        /* Update the available space of destination buffer */
                        destBufAvl -= (uint16)numLngthRef;
                    }
                    else
                    {
                        /* end for loop Det? */
                        /* provided buffer is to small */
                        retVal = DEM_DFESINTDAT_BUFSIZE;
                        return retVal;
                    }
                }
                else
                {
                    /* current data value is not requested, move only idxByte position */
                    idxByte += (uint)numLngthRef;
                }
            }

            /* Event specific part of REC20                                         */
            /* Get the start address of DID of event specific DID calibration array */
            adAvlElm = DFESOBSVR_REC20_DID;
            adAvlElm = adAvlElm + (SrvB_Mul_U32U32_U32((uint32)numCheck,DFESOBSVR_NUM_REC20_DID));

            for (idxParam=0u; idxParam < limitParamRec20; idxParam++)
            {
                /* Element number from calibration */
                numElm = adAvlElm[idxParam];
                numLngth = 0u;

                /* Get index of DID */
                if(E_OK == Dcm_GetIndexOfDID(numElm, &idxDid))
                {
                    /* Get size of DID */
                    if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numElm))
                    {
                        /* Size of DID available */
                    }
                    else
                    {
                        numLngth = 0u;
                    }
                }

                /* Store the exact size of DID */
                numLngthRef = numLngth;

                /* Read all or single data element but skip empty elements */
                if ( ((ReportTotalRecord != FALSE) || (numElm == DataId)) && (numLngth > 0u))
                {
                    if (ReportDataIdentifiers != FALSE)
                    {
                        numLngth += 2;
                    }

                    /* check if there is space for data in target buffer */
                    if (numLngth <= destBufAvl)
                    {
                        if (ReportDataIdentifiers != FALSE)
                        {
                            /* copy dataIdentifier to buffer */
                            /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                            DestBuffer[idxBuf++] = (uint8) ((numElm & 0xFF00)>> 0x08); /* DID_HB  */
                            /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                            DestBuffer[idxBuf++] = (uint8) (numElm);    /* DID_LB */

                            destBufAvl -= 2;
                        }

                        /* Store the value corresponding to DID stored above */
                        numLngth = numLngthRef;
                        for(; 0 < numLngth; numLngth--)
                        {
                            /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                            DestBuffer[idxBuf++] = rec20Data[idxByte++];
                        }

                        /* Update the available space of destination buffer */
                        destBufAvl -= (uint16)numLngthRef;
                    }
                    else
                    {
                        /* end for loop Det? */
                        /* provided buffer is to small */
                        retVal = DEM_DFESINTDAT_BUFSIZE;
                        return retVal;
                    }
                }
                else
                {
                    /* current data value is not requested, move only idxByte position */
                    idxByte += (uint)numLngthRef;
                }
            }

            /* return the number of written bytes, value is zero if no data element found */
            *BufSize = (uint16)idxBuf;
      }
      /* REC30 requested */
      else if (RecordNumber == DEM_REC30)
      {
        uint16 ctBytesRec30;                  /* Size of REC30                    */
        uint8  rec30Data[DEM_REC30_MAX_SIZE]; /* Local array to hold REC30 data   */
        uint8  numValidLines;                 /* Number of valid lines calibrated */


        /* Assign default value to local variables */
        ctBytesRec30 = 0;
        numValidLines = 0;

        /* Get REC30 data                                                    */
        /* Size required will be returned                                    */
        /* Zero(0) will be returned if REC30 is not available for this entry */
        ctBytesRec30 = DFESObsvr_GetRec30Data((uint8)idxFES,&rec30Data[0],&numValidLines);

        /* REC30 is available for this entry */
        if(ctBytesRec30 > 0)
        {
            if (destBufAvl >= 1)
            {
                /* DTCSnapshotRecordNumberOfIdentifiers */
                /* MISRA RULE 12.13 VIOLATION: postincrement operator increases readability */
                DestBuffer[idxBuf++] = (uint8)numValidLines;

                destBufAvl -= 1;
            }
            else
            {
                /* buffer too small */
                retVal = DEM_DFESINTDAT_BUFSIZE;
                return retVal;
            }

            /* considering dataIdentifiers (2 byte each) and snapshotData  */
            if ( destBufAvl < ctBytesRec30)
            {
                /* buffer to small */
                retVal = DEM_DFESINTDAT_BUFSIZE;
                return retVal;
            }
            else
            {
                for (idxParam = 0u; idxParam < ctBytesRec30; idxParam++)
                {
                    /* Copy REC30 value */
                    /* MISRA RULE 12.13 VIOLATION: postincrement operator increases readability */
                    DestBuffer[idxBuf++] = rec30Data[idxParam];
                }
            }

            /* return the number of written bytes, value is zero if no data element found */
            *BufSize = (uint16)idxBuf;
        }
        else
        {
            /* REC30 is not available for this DTC */
            *BufSize = 0;
             retVal = DEM_DFESINTDAT_RECORD_EMPTY;
             return retVal;
        }
      }
      /* REC40 requested */
      else if (RecordNumber == DEM_REC40)
      {
            const uint16 * adAvlElm;                       /* pointer to start of DID list                                             */
            uint   ctElmCmnRec40;                          /* variable to hold total number of valid DIDs configured in common array   */
            uint   ctBytesCmnRec40;                        /* variable to hold total bytes required by DIDs configured in common array */
            uint   ctElmRec40;                             /* variable to hold total number of DIDs configured for an event            */
            uint   ctBytesRec40;                           /* variable to hold total bytes required by DIDs configured for an event    */
            uint16 numCheck;                               /* variable to hold name of DFC                                             */
            uint8  limitParamCmnRec40;                     /* variable to hold total number of DIDs configured in common array         */
            uint8  limitParamRec40;                        /* variable to hold total number of DIDs configured in event specific array */
            uint8  rec40Data[DFESOBSVR_NUM_REC40_BYTES];   /* Local array to get REC40 data                                            */
            bool   stRec40Exist;                           /* REC40 existance status                                                   */
            bool   stRec40Stored;                          /* REC40 value copied status                                                */
            Dcm_DIDIndexType_tst  idxDid;

            stRec40Exist = FALSE;
            stRec40Stored = FALSE;
            /* Get the DFC in requested index */
            numCheck = DFES_numDFC[idxFES];

            /* Is REC40 exists for the requested entry */
            stRec40Exist = DFESObsvr_IsRec40Exist((uint8)idxFES);

            /* Is REC40 exists? */
            if(stRec40Exist != FALSE)
            {
                /* Common part of REC40 */
                /* Get the start address of DID of common DID calibration array */
                adAvlElm = DFESOBSVR_REC40_CMN_DID;

                /* Get the total valid elements, total bytes required */
                /* No data is lost due to type casting since          */
                /* DFESOBSVR_NUM_REC40_CMN_DID is restricted to 255   */
                limitParamCmnRec40 = (uint8)Dem_EvalEnvDataCalibration(
                                            adAvlElm,
                                            DFESOBSVR_NUM_REC40_CMN_DID,
                                            DFESOBSVR_NUM_REC40_BYTES,
                                            DEM_DID_DATA_ELEMENT,
                                            &ctElmCmnRec40,
                                            &ctBytesCmnRec40
                                            );

                /* Event specific part of REC40                                         */
                /* Get the start address of DID of event specific DID calibration array */
                adAvlElm = DFESOBSVR_REC40_DID;
                adAvlElm = adAvlElm + (SrvB_Mul_U32U32_U32((uint32)numCheck,DFESOBSVR_NUM_REC40_DID));

                /* Get the total valid elements, total bytes required */
                /* No data is lost due to type casting since          */
                /* DFESOBSVR_NUM_REC40_DID is restricted to 255       */
                limitParamRec40 = (uint8)Dem_EvalEnvDataCalibration(
                                            adAvlElm,
                                            DFESOBSVR_NUM_REC40_DID,
                                            (uint)(DFESOBSVR_NUM_REC40_BYTES - ctBytesCmnRec40),
                                            DEM_DID_DATA_ELEMENT,
                                            &ctElmRec40,
                                            &ctBytesRec40
                                            );

                /* Total valid elements and total bytes required  */
                /* Common part + Event specific part              */
                ctElmRec40 += ctElmCmnRec40;
                ctBytesRec40 += ctBytesCmnRec40;

                /* Is DTCSnapshotRecordNumberOfIdentifiers requested? */
                if (ReportDTCSnapshotRecordNumberOfIdentifiers != FALSE)
                {
                    if (destBufAvl >= 1)
                    {
                        /* DTCSnapshotRecordNumberOfIdentifiers */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator increases readability */
                        DestBuffer[idxBuf++] = (uint8)ctElmRec40;

                        destBufAvl -= 1;
                    }
                    else
                    {
                        /* buffer too small */
                        retVal = DEM_DFESINTDAT_BUFSIZE;
                        return retVal;
                    }
                }

                /* Is TotalRecord requested? */
                if (ReportTotalRecord != FALSE)
                {
                    /* check required buffer for total record, check single element request later */
                    if (ReportDataIdentifiers != FALSE)
                    {
                        /* considering dataIdentifiers (2 byte each) and snapshotData  */
                        if ( destBufAvl < (ctBytesRec40 + (ctElmRec40 * 2)) )
                        {
                            /* buffer to small */
                            retVal = DEM_DFESINTDAT_BUFSIZE;
                            return retVal;
                        }
                    }
                    else
                    {
                        /* considering snapshotData  */
                        if ( destBufAvl < ctBytesRec40  )
                        {
                            /* buffer too small */
                            retVal = DEM_DFESINTDAT_BUFSIZE;
                            return retVal;
                        }
                    }
                }

                /* Get the REC40 data                                               */
                /* No data loss due to type cast as idxFES is restricted to 63      */
                /* and DFESOBSVR_NUM_REC40_BYTES(ctBytesRec40) is restricted to 255 */
                stRec40Stored = DFESObsvr_GetRecData(RecordNumber,&rec40Data[0],(uint8)ctBytesRec40,(uint8)idxFES);

                /* REC40 data available/copied to array provided */
                if(stRec40Stored != FALSE)
                {
                    /* Common part of REC40                                         */
                    /* Get the start address of DID of common DID calibration array */
                    adAvlElm = DFESOBSVR_REC40_CMN_DID;

                    for (idxParam = 0u; idxParam < limitParamCmnRec40; idxParam++)
                    {
                        /* Element number from calibration */
                        numElm = adAvlElm[idxParam];
                        numLngth = 0u;

                        /* Get index of DID */
                        if(E_OK == Dcm_GetIndexOfDID(numElm, &idxDid))
                        {
                            /* Get size of DID */
                            if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numElm))
                            {
                                /* Size of DID available */
                            }
                            else
                            {
                                numLngth = 0u;
                            }
                        }

                        /* Store the exact size of DID */
                        numLngthRef = numLngth;

                        /* read all or single data element but skip empty elements */
                        if ( ((ReportTotalRecord != FALSE) || (numElm == DataId)) && (numLngth > 0u))
                        {
                            if (ReportDataIdentifiers != FALSE)
                            {
                                numLngth += 2;
                            }

                            /* check if there is space for data in target buffer */
                            if (numLngth <= destBufAvl)
                            {
                                if (ReportDataIdentifiers != FALSE)
                                {
                                    /* copy dataIdentifier to buffer */
                                    /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                                    DestBuffer[idxBuf++] = (uint8) ((numElm & 0xFF00)>> 0x08); /* DID_HB */
                                    /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                                    DestBuffer[idxBuf++] = (uint8) (numElm);    /* DID_LB */

                                    destBufAvl -= 2;
                                }

                                /* Store the value corresponding to DID stored above */
                                numLngth = numLngthRef;
                                for(; 0 < numLngth; numLngth--)
                                {
                                    /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                                    DestBuffer[idxBuf++] = rec40Data[idxByte++];
                                }

                                /* Update the available space of destination buffer */
                                destBufAvl -= (uint16)numLngthRef;
                            }
                            else
                            {
                                /* end for loop Det? */
                                /* provided buffer is to small */
                                retVal = DEM_DFESINTDAT_BUFSIZE;
                                return retVal;
                            }
                        }
                        else
                        {
                            /* current data value is not requested, move only idxByte position */
                            idxByte += (uint)numLngthRef;
                        }
                    }

                    /* Event specific part of REC40                                         */
                    /* Get the start address of DID of event specific DID calibration array */
                    adAvlElm = DFESOBSVR_REC40_DID;
                    adAvlElm = adAvlElm + (SrvB_Mul_U32U32_U32((uint32)numCheck,DFESOBSVR_NUM_REC40_DID));

                    for (idxParam=0u; idxParam < limitParamRec40; idxParam++)
                    {
                        /* Element number from calibration */
                        numElm = adAvlElm[idxParam];
                        numLngth = 0u;

                        /* Get index of DID */
                        if(E_OK == Dcm_GetIndexOfDID(numElm, &idxDid))
                        {
                            /* Get size of DID */
                            if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numElm))
                            {
                                /* Size of DID available */
                            }
                            else
                            {
                                numLngth = 0u;
                            }
                        }

                        /* Store the exact size of DID */
                        numLngthRef = numLngth;

                        /* Read all or single data element but skip empty elements */
                        if ( ((ReportTotalRecord != FALSE) || (numElm == DataId)) && (numLngth > 0u))
                        {
                            if (ReportDataIdentifiers != FALSE)
                            {
                                numLngth += 2;
                            }

                            /* check if there is space for data in target buffer */
                            if (numLngth <= destBufAvl)
                            {
                                if (ReportDataIdentifiers != FALSE)
                                {
                                    /* copy dataIdentifier to buffer */
                                    /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                                    DestBuffer[idxBuf++] = (uint8) ((numElm & 0xFF00)>> 0x08); /* DID_HB  */
                                    /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                                    DestBuffer[idxBuf++] = (uint8) (numElm);    /* DID_LB */

                                    destBufAvl -= 2;
                                }

                                /* Store the value corresponding to DID stored above */
                                numLngth = numLngthRef;
                                for(; 0 < numLngth; numLngth--)
                                {
                                    /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                                    DestBuffer[idxBuf++] = rec40Data[idxByte++];
                                }

                                /* Update the available space of destination buffer */
                                destBufAvl -= (uint16)numLngthRef;
                            }
                            else
                            {
                                /* end for loop Det? */
                                /* provided buffer is to small */
                                retVal = DEM_DFESINTDAT_BUFSIZE;
                                return retVal;
                            }
                        }
                        else
                        {
                            /* current data value is not requested, move only idxByte position */
                            idxByte += (uint)numLngthRef;
                        }
                    }

                    /* return the number of written bytes, value is zero if no data element found */
                    *BufSize = (uint16)idxBuf;
                }
                else
                {
                    /* Entry was existing, but now over written by some other entry */
                    *BufSize = 0;
                     retVal = DEM_DFESINTDAT_RECORD_EMPTY;
                     return retVal;
                }
            }
            else
            {
                /* Entry exists, but REC40 data is not available */
                *BufSize = 0;
                 retVal = DEM_DFESINTDAT_RECORD_EMPTY;
                 return retVal;
            }
      }
#endif
      else
      {
#if(DSM2AUTOSAR_DCMIF_SC != 1)
        /* DFES_EnvBlock */

        const uint16 * adAvlElm; /* pointer to start of signal list */
        uint     numCheck;
        uint     idxStrt;   /* start index for environment block */
#if (DFES_CNF_NUM_ENV_DID == 0)
        uint32  valSigBuf;  /* buffer for assembling the value */
#else
        Dcm_DIDIndexType_tst  idxDid;
#endif

#if (DFES_CNF_NUM_CMNENV_ELM > 0)
        uint limitParamCmnEnv;
        uint ctElmCmnEnv;
        uint ctBytesCmnEnv;
#endif

#if(DSM2AUTOSAR_DCMIF_SC == 2)
        uint16 dtco;          /* Variable to hold value of SAE code   */
#endif
        if (RecordNumber == 0xFF)
        {
            /* means latest record */
            RecordNumber = (uint8)SrvB_Min_U32((uint32)DFES_ctFrq[idxFES], (uint32)DFES_numEnvBlk);
        }
        if (RecordNumber > DFES_numEnvBlk)
        {
             retVal = DEM_DFESINTDAT_RECORD; /* should be checked by caller */
             return retVal;
        }
        if (RecordNumber > (uint)DFES_ctFrq[idxFES])
        {
        /* RecordNumber is available but it not yet used, return empty buffer according to ISO */
            *BufSize = 0;
             retVal = DEM_DFESINTDAT_RECORD_EMPTY;
             return retVal;
        }

#if (DFES_CNF_NUM_CMNENV_ELM > 0)
        /* evaluate common env calibration */
 #if (DFES_NUM_COMMON_ENV_DID == 0)
        adAvlElm = &DFES_xAsgnEnvAllSetsSig_CA[0];
 #else
        adAvlElm = &DFES_xAsgnEnvAllSetsDid_CA[0];
 #endif

        limitParamCmnEnv = Dem_EvalEnvDataCalibration(
                                        adAvlElm,
                                        DFES_CNF_NUM_CMNENV_ELM,
                                        DFES_CNF_NUM_ENV_BYTES,
 #if (DFES_NUM_COMMON_ENV_DID == 0)
                                        DEM_SIGNAL_DATA_ELEMENT,
 #else
                                        DEM_DID_DATA_ELEMENT,
 #endif
                                        &ctElmCmnEnv,
                                        &ctBytesCmnEnv
                                        );
#endif

        numCheck = DFES_numDFC[idxFES];

#if (DFES_CNF_NUM_ENV_DID == 0)
/* MISRA RULE 17.4 VIOLATION: environment data addressing requires pointer arithmetic  */
        adAvlElm = DFES_GetAdEnv() + (DFES_numSizeEnv * DFES_GetEnvRef(numCheck));
#else
/* MISRA RULE 17.4 VIOLATION: environment data addressing requires pointer arithmetic  */
        adAvlElm = DFES_GetAdEnvDid() + (DFES_numSizeEnv * DFES_GetEnvRef(numCheck));
#endif

        /* evaluate dfc specific env calibration */
        limitParam = Dem_EvalEnvDataCalibration(
                                adAvlElm,
                                DFES_CNF_NUM_ENV_ELM,
#if (DFES_CNF_NUM_CMNENV_ELM > 0)
                                (DFES_CNF_NUM_ENV_BYTES - ctBytesCmnEnv),
#else
                                DFES_CNF_NUM_ENV_BYTES,
#endif
#if (DFES_CNF_NUM_ENV_DID == 0)
                                DEM_SIGNAL_DATA_ELEMENT,
#else
                                DEM_DID_DATA_ELEMENT,
#endif
                                &ctElm,
                                &ctBytes
                                );

#if (DFES_CNF_NUM_CMNENV_ELM > 0)
        /* merge evaluation result of common and dfc specific env calibration */
        ctElm += ctElmCmnEnv;
        ctBytes += ctBytesCmnEnv;
#endif

        if (ReportDTCSnapshotRecordNumberOfIdentifiers != FALSE)
        {
            if (destBufAvl >= 1)
            {
                /* DTCSnapshotRecordNumberOfIdentifiers */
                /* MISRA RULE 12.13 VIOLATION: postincrement operator increases readability */
                DestBuffer[idxBuf++] = (uint8)ctElm;

                destBufAvl -= 1;
            }
            else
            {
                /* buffer to small */
                retVal = DEM_DFESINTDAT_BUFSIZE;
                return retVal;
            }
        }


        if (ReportTotalRecord != FALSE)
        {
            /* check required buffer for total record, check single element request later */
            if (ReportDataIdentifiers != FALSE)
            {
                /* considering dataIdentifiers (2 byte each) and snapshotData  */
                if ( destBufAvl < (ctBytes + (ctElm * 2)) )
                {
                    /* buffer to small */
                    retVal = DEM_DFESINTDAT_BUFSIZE;
                    return retVal;
                }
            }
            else
            {
                /* considering snapshotData  */
                if ( destBufAvl < ctBytes  )
                {
                    /* buffer to small */
                    retVal = DEM_DFESINTDAT_BUFSIZE;
                    return retVal;
                }
            }
        }

        /* correct indexing DFES_EnvBlock is addressed by RecordNumber >0, but internal
        index starts with 0 */
        RecordNumber--;

        idxStrt  = (((idxFES * (uint)DFES_numEnvBlk) + RecordNumber) * (uint)DFES_numSizeEnvRAM  );

#if (DFES_CNF_NUM_CMNENV_ELM > 0)
        /**************/
        /* common env */
        /**************/
 #if (DFES_NUM_COMMON_ENV_DID == 0)
        adAvlElm = &DFES_xAsgnEnvAllSetsSig_CA[0];
 #else
        adAvlElm = &DFES_xAsgnEnvAllSetsDid_CA[0];
 #endif

        for (idxParam=0u; idxParam < limitParamCmnEnv; idxParam++)
        {
            numElm = adAvlElm[idxParam]; /* element number from calibration */
            numLngth = 0u;

 #if (DFES_NUM_COMMON_ENV_DID == 0)
            /* get length of signal, not available signals, have a length of 0 */
            numLngth = (uint32)Signals_GetSigLngth((Signals_Num_t)numElm, SIGNALS_NORM_DIA);
            numLngth = numLngth >> 3; /* divide by 8 to get number of bytes       */
 #else
            if(E_OK == Dcm_GetIndexOfDID(numElm, &idxDid))  /* Get index of DID */
            {
                if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numElm)) /* Get size of DID */
                {
                }
                else
                {
                    numLngth = 0u;
                }
            }
 #endif
            numLngthRef = numLngth;

            /* read all or single data element but skip empty elements */
            if ( ((ReportTotalRecord != FALSE) || (numElm == DataId)) && (numLngth > 0u))
            {
                if (ReportDataIdentifiers != FALSE)
                {
                    numLngth += 2;
                }

                /* check if there is space for data in target buffer */
                if (numLngth <= destBufAvl)
                {
                    if (ReportDataIdentifiers != FALSE)
                    {
                        /* copy dataIdentifier to buffer */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                        DestBuffer[idxBuf++] = (uint8) ((numElm & 0xFF00)>> 0x08); /* DID_HB */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                        DestBuffer[idxBuf++] = (uint8) (numElm);    /* DID_LB */

                        destBufAvl -= 2;
                    }

 #if (DFES_NUM_COMMON_ENV_DID == 0)
                    /* Fetch value from Signal. Value must be copied byte by byte because it may start
                       on an odd adress or have an odd length */
                    valSigBuf = 0;
                    numLngth = numLngthRef;
                    while(numLngth > 0u)
                    {
                        valSigBuf |= ((uint)(DFES_EnvBlock[(idxStrt + idxByte )]) <<
                                          ((uint16)(numLngthRef - numLngth) << 3u));
                        idxByte ++;
                        numLngth --;
                    }

                    /* Fill buffer with Snapshot data, highBytes first */
                    for(numLngth = numLngthRef; numLngth > 0u; numLngth--)
                    {
                        /* MISRA RULE 47 VIOLATION: Conversion is required here. */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator increases readability */
                        DestBuffer[idxBuf++] =
                                        (uint8)( ( valSigBuf >> (0x08 * (numLngth-1)) ) & 0xFF );
                    }
 #else
                    numLngth = numLngthRef;
#if(DSM2AUTOSAR_DCMIF_SC == 2)
                    /* If the DID calibrated is 0x1702 and length is correct */
                    if((numElm == DEM_DID_SAE_CODE) && (numLngth == DEM_DID_SAE_CODE_LEN))
                    {
                        /* Get DTCO(SAE code) information */
                        dtco = (uint16)DFES_GetDTCDFC(numCheck,DFES_DTC_TAB_CARB);

                        /* copy SAE code information */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                        DestBuffer[idxBuf++] = (uint8) ((dtco & 0xFF00)>> 0x08); /* HB */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                        DestBuffer[idxBuf++] = (uint8) (dtco);                   /* MB */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                        DestBuffer[idxBuf++] = 0;                                /* LB */

                        /* Increment variable pointing DFES_EnvBlock as alternate value is copied */
                        idxByte += (uint)numLngth;
                    }
                    /* If the DID calibrated is 0x1731 and length is correct */
                    else if((numElm == DEM_DID_FLTCLS) && (numLngth == DEM_DID_FLTCLS_LEN))
                    {
                        /* Copy fault class information */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                        DestBuffer[idxBuf++] = (uint8) DFES_GetFltCls(numCheck);

                        /* Increment variable pointing DFES_EnvBlock as alternate value is copied */
                        idxByte += (uint)numLngth;
                    }
                    else
#endif
                    {
                        for(; 0 < numLngth; numLngth--)
                        {
                            DestBuffer[idxBuf] = DFES_EnvBlock[(idxStrt + idxByte)];
                            idxBuf++;
                            idxByte++;
                        }
                    }
 #endif
                    destBufAvl -= (uint16)numLngthRef;
                }
                else
                {
                    /* end for loop Det? */
                    /* provided buffer is to small */
                    retVal = DEM_DFESINTDAT_BUFSIZE;
                    return retVal;
                }
            }
            else
            {
                /* current data value is not requested, move only idxByte position */
                idxByte += (uint)numLngthRef;
            }
        }
#endif
        /********************/
        /* dfc specific env */
        /********************/
#if (DFES_CNF_NUM_ENV_DID == 0)
/* MISRA RULE 17.4 VIOLATION: environment data addressing requires pointer arithmetic  */
        adAvlElm = DFES_GetAdEnv() + (DFES_numSizeEnv * DFES_GetEnvRef(numCheck));
#else
/* MISRA RULE 17.4 VIOLATION: environment data addressing requires pointer arithmetic  */
        adAvlElm = DFES_GetAdEnvDid() + (DFES_numSizeEnv * DFES_GetEnvRef(numCheck));
#endif

        for (idxParam=0u; idxParam < limitParam; idxParam++)
        {
            numElm = adAvlElm[idxParam]; /* element number from calibration */
            numLngth = 0u;

#if (DFES_CNF_NUM_ENV_DID == 0)
            /* get length of signal, not available signals, have a length of 0 */
            numLngth = (uint16)Signals_GetSigLngth((Signals_Num_t)numElm, SIGNALS_NORM_DIA);
            numLngth = numLngth >> 3; /* divide by 8 to get number of bytes       */
#else
            if(E_OK == Dcm_GetIndexOfDID(numElm, &idxDid))  /* Get index of DID */
            {
                if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numElm)) /* Get size of DID */
                {
                }
                else
                {
                    numLngth = 0u;
                }
            }
#endif
            numLngthRef = numLngth;

            /* read all or single data element but skip empty elements */
            if ( ((ReportTotalRecord != FALSE) || (numElm == DataId)) && (numLngth > 0u))
            {
                if (ReportDataIdentifiers != FALSE)
                {
                    numLngth += 2;
                }

                /* check if there is space for data in target buffer */
                if (numLngth <= destBufAvl)
                {
                    if (ReportDataIdentifiers != FALSE)
                    {
                        /* copy dataIdentifier to buffer */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                        DestBuffer[idxBuf++] = (uint8) ((numElm & 0xFF00)>> 0x08); /* DID_HB */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator for readability */
                        DestBuffer[idxBuf++] = (uint8) (numElm);    /* DID_LB */

                        destBufAvl -= 2;
                    }

#if (DFES_CNF_NUM_ENV_DID == 0)
                    /* Fetch value from Signal. Value must be copied byte by byte because it may start
                       on an odd adress or have an odd length */
                    valSigBuf = 0;
                    numLngth = numLngthRef;
                    while(numLngth > 0u)
                    {
                        valSigBuf |= ((uint)(DFES_EnvBlock[(idxStrt + idxByte )]) <<
                                          ((uint16)(numLngthRef - numLngth) << 3u));
                        idxByte ++;
                        numLngth --;
                    }

                    /* Fill buffer with Snapshot data, highBytes first */
                    for(numLngth = numLngthRef; numLngth > 0u; numLngth--)
                    {
                        /* MISRA RULE 47 VIOLATION: Conversion is required here. */
                        /* MISRA RULE 12.13 VIOLATION: postincrement operator increases readability */
                        DestBuffer[idxBuf++] =
                                        (uint8)( ( valSigBuf >> (0x08 * (numLngth-1)) ) & 0xFF );
                    }
#else
                    numLngth = numLngthRef;
                    for(; 0 < numLngth; numLngth--)
                    {
                        DestBuffer[idxBuf] = DFES_EnvBlock[(idxStrt + idxByte)];
                        idxBuf++;
                        idxByte++;
                    }
#endif
                    destBufAvl -= (uint16)numLngthRef;
                }
                else
                {
                    /* end for loop Det? */
                    /* provided buffer is to small */
                    retVal = DEM_DFESINTDAT_BUFSIZE;
                    return retVal;
                }
            }
            else
            {
                /* current data value is not requested, move only idxByte position */
                idxByte += (uint)numLngthRef;
            }
        }


        /* return the number of written bytes, value is zero if no data element found */
        *BufSize = (uint16)idxBuf;
#endif
      }

    }
    else
    {
        retVal = DEM_DFESINTDAT_ENTRY;
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Read freezeframe data of event, API is not restricted to DCM
 * RecordNumber = 0 --> DFES_FrzFr without DFES_ExtdFrzFr
 * RecordNumber > 0    --> DFES_EnvBlock
 * RecordNumber = 0xFF --> latest DFES_EnvBlock
 *
 * Search the corresponding DFES entry.
 * The format of the data in DestBuffer is raw hexadecimal values and
 * the same byte ordering as Dem_GetFreezeFrameDataByDTC
 *
 * \param   event identifier of freezeframe to read
 * \param   RecordNumber number of snapshot record with relative addressing
 *          0xFF means most recent freeze frame record is returned
 * \param   ReportTotalRecord TRUE all dataIds are requested
 * \param   requested dataId ignored with ReportTotalRecord=TRUE
 * \return  Std_ReturnType
 * \retval  *DestBuffer target buffer for environment data
 * \retval  *BufSize size of target buffer, returns used size
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetEventFreezeFrameData(
                            Dem_EventIdType EventId,
                            uint8 RecordNumber,
                            boolean ReportTotalRecord,
                            uint16 DataId,
                            uint8* DestBuffer,
                            uint8* BufSize)
{
    Std_ReturnType  retVal;
    DSM_DFCType     dfc;
    uint16          tempBuf_u16;
    uint            numDFC;
    uint            idxFES;


    retVal = E_NOT_OK;
    dfc = eventId2DfcType(EventId);
    numDFC = (uint)dfc.id;

    idxFES = DFES_ConvChkNum2Idx(numDFC);
    if(idxFES != IDX_NOT_VALID)
    {
        Dem_RetGetDfesIntDatTyp tempRet;

        tempBuf_u16 = *BufSize;
        tempRet = getDFESEntryFreezeFrameDataInternal(
                        idxFES,
                        RecordNumber,
                        ReportTotalRecord,
                        FALSE,
                        FALSE,
                        FALSE,
                        DataId,
                        DestBuffer,
                        &tempBuf_u16);

        if(tempRet == DEM_DFESINTDAT_OK)
        {
            /* simple cast of return value because 0 = E_OK = DEM_DFESINTDAT_OK */
            retVal = (Std_ReturnType) tempRet;
            *BufSize = (uint8)tempBuf_u16;
        }
        /* else returns default value E_NOT_OK */
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return DTC and content of an absolute addressed FreezeFrameRecord.
 * Data format is NumberOfIdentifiers, DataIdentifiers and SnapshotData.
 *
 * The absolute addressing is mapped to chronological sequence numbers.
 *
 * \param RecordNumber with absolute addressing
 * \param DTCOrigin
 * \return Dem_ReturnGetFreezeFrameDataByRecordType
 * \retval *DTC
 * \retval  *DestBuffer target buffer for environment data
 * \retval  *BufSize size of target buffer, returns used size
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetFreezeFrameDataByRecordType Dem_GetFreezeFrameDataByRecord (
                            uint8               RecordNumber,
                            Dem_DTCOriginType   DTCOrigin,
                            uint32*             DTC,
                            uint8*              DestBuffer,
                            uint16*             BufSize
)
{
    DFES_VisType Dem_DFESvisBuf; /* DFES visibility filter, local to this function */
    Dem_ReturnGetFreezeFrameDataByRecordType retVal;
    uint idxFES;
    uint8 relativeRecordNumber;

    retVal = DEM_GET_FFBYRECORD_NO_DTC_FOR_RECORD;

    /* formal checks on parameters */
    if(isDemDTCOriginType(DTCOrigin) == FALSE)
    {
        /* no return type for wrong origin */
        retVal = DEM_GET_FFBYRECORD_NO_DTC_FOR_RECORD;
    }


    if (DTCOrigin != DEM_DTC_ORIGIN_PRIMARY_MEMORY)
    {
        /* apply DTCOrigin as dynamic state of entry? */
        /* DCM uses only DEM_DTC_ORIGIN_PRIMARY_MEMORY */
        /* Det? */

        /* no return type for wrong origin */
        retVal = DEM_GET_FFBYRECORD_NO_DTC_FOR_RECORD;
    }

    if(  (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
       &&(RecordNumber == 0x00))
    {


        /* According to CARB OBD II requirements the Freeze frame data is required in
         * service$02 even for the pending faults. This feature is encapsulated using
         * DSMBAS_PNDRPRTMOD2_SC
         * */


        /* Report Freeze frame data for confirmed faults only in S$02 if DSMBAS_PNDRPRTMOD2_SC == 0
         * Priority will be as follows:
         * Confirmed OBDHigh > Confimred OBDLow
         * */
#if(DSMBAS_PNDRPRTMOD2_SC == 0)


        /* Check Confirmed OBDHIgh */
        DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGH,
                     DFES_VIS_ST_SERVICE03,
                     DFES_VIS_FLT_ALL);


        if (Dem_DFESvisBuf.count == 0u )
        {
            /* Check Confirmed OBDLOW */
            DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_LOW,
                DFES_VIS_ST_SERVICE03,
                DFES_VIS_FLT_ALL);
        }


        /* Report Freeze frame data for Pending faults as well in S$02, if DSMBAS_PNDRPRTMOD2_SC == 1.
         * Priority will be as follows:
         * Pending OBDHighPlus > Confirmed OBDHIgh > Pending OBDHigh > Confirmed OBDLow > Pending OBDLow
         */
#elif (DSMBAS_PNDRPRTMOD2_SC == 1)

        /* request for Srv$02 PID$02 freezeframe zero */

        /* Confirmed OBDHighPlus faults has highest priority */
        DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGHPLUS,
                                        DFES_VIS_ST_SERVICE03,
                                        DFES_VIS_FLT_ALL);


        if (Dem_DFESvisBuf.count == 0u )
        {
           /* Check Pemding OBDHighPlus */
           DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGHPLUS,
                      DFES_VIS_ST_SERVICE07,
                      DFES_VIS_FLT_ALL);
        }

        if (Dem_DFESvisBuf.count == 0u )
        {
           /* Check Confirmed OBDHigh */
           DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGH_ONLY,
                     DFES_VIS_ST_SERVICE03,
                     DFES_VIS_FLT_ALL);
        }

        if (Dem_DFESvisBuf.count == 0u )
        {
           /* Check Pemding OBDHIgh */
           DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGH_ONLY,
                      DFES_VIS_ST_SERVICE07,
                      DFES_VIS_FLT_ALL);
        }

        if (Dem_DFESvisBuf.count == 0u )
        {
            /* Check Confirmed OBDLOW */
            DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_LOW,
                DFES_VIS_ST_SERVICE03,
                DFES_VIS_FLT_ALL);
        }


        if (Dem_DFESvisBuf.count == 0u )
        {
            /* Check Pending OBDLOW */
            DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_LOW,
                DFES_VIS_ST_SERVICE07,
                DFES_VIS_FLT_ALL);
        }

#endif

        if (Dem_DFESvisBuf.count > 0u)
        {
            Dem_RetGetDfesIntDatTyp tempRet;

            /* apply chronological order for PID$02 */
            DFES_VisSortHistOld2New(&Dem_DFESvisBuf);

            /* As per AR403, the DTC is in UDS format even though OBD format makes more sense here */
            *DTC = getDTCOfEvent(DFES_numDFC[Dem_DFESvisBuf.buffer[0]], (uint8)DEM_DTC_FORMAT_UDS);

            /* relative RecordNumber is set to 0x00 in order to get DFES_FrzFr (=OBD) of DTC */
           tempRet = getDFESEntryFreezeFrameDataInternal(
                        (Dem_DFESvisBuf.buffer[0]),
                        0x00,
                        TRUE,
                        FALSE, /* do not report DTCSnapshotRecordNumber */
                        TRUE,
                        TRUE,
                        0,
                        DestBuffer,
                        BufSize);

            if (tempRet == DEM_DFESINTDAT_OK)
            {
                retVal = DEM_GET_FFBYRECORD_OK;
            }
            else
            {
                /* Det? this should not happen because conditions have already been checked */
                switch (tempRet)
                {
                    case DEM_DFESINTDAT_ENTRY:
                    {
                        retVal = DEM_GET_FFBYRECORD_WRONG_RECORD;
                    }
                    break;
                    case DEM_DFESINTDAT_BUFSIZE:
                    {
                        retVal = DEM_GET_FFBYRECORD_WRONG_BUFFERSIZE;
                    }
                    break;
                    case DEM_DFESINTDAT_RECORD:
                    {
                        retVal = DEM_GET_FFBYRECORD_WRONG_RECORD;
                    }
                    break;
                    case DEM_DFESINTDAT_RECORD_EMPTY:
                    {
                        retVal = DEM_GET_FFBYRECORD_NO_DTC_FOR_RECORD;
                    }
                    break;
                    default:
                    {
                        retVal = DEM_GET_FFBYRECORD_WRONG_RECORD;
                    }
                    break;

                }
            }

        }
        else
        {
            retVal = DEM_GET_FFBYRECORD_NO_DTC_FOR_RECORD;
        }

    }
    else if(  (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
            &&(RecordNumber > 0x00))
    {
        /* absolute addressing must be equal to
         * Dem_SetFreezeFrameRecordFilter(), Dem_GetNextFilteredRecord()
         * Dem_DFESvisBufDTCFltRec cannot be reused
         * because it requires call of Dem_SetFreezeFrameRecordFilter() before */
        DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_ALL,
            (DFES_VIS_ST_SERVICE07|DFES_VIS_ST_SERVICE03|DFES_VIS_ST_SERVICE_HISTORY),
            DFES_VIS_FLT_NO);

        /* apply chronological order, however order is unspecified by AUTOSAR */
        DFES_VisSortHistOld2New(&Dem_DFESvisBuf);

        if (RecordNumber > ((Dem_DFESvisBuf.count)*(DEM_SNAPSHOT_RECS_ENTRY)))
        {
            /* no explicit check if requested RecordNumber is outside ISO14229 range */
            retVal = DEM_GET_FFBYRECORD_WRONG_RECORD;
        }
        else
        {
            /* transform the absolute RecordNumber to DTC entry and relative RecordNumber,
             * RecordNumber is > 0 and <= ((Dem_DFESvisBuf.count)*(DEM_SNAPSHOT_RECS_ENTRY)))
             * RecordNumber 1 means first relative record of first DTC entry */
            Dem_RetGetDfesIntDatTyp tempRet;

            /*Get the index number of DFES entry with respect to the absolute record number*/
            idxFES = Dem_DFESvisBuf.buffer[(RecordNumber-1)/(DEM_SNAPSHOT_RECS_ENTRY)];
            /* As per AR403, the DTC is in UDS format even though OBD format makes more sense here */
            *DTC = getDTCOfEvent(DFES_numDFC[idxFES], DEM_DTC_FORMAT_UDS);

            /* transform the absolute RecordNumber to DTC entry and relative RecordNumber */
            relativeRecordNumber = (RecordNumber-1)%(DEM_SNAPSHOT_RECS_ENTRY);

            tempRet = getDFESEntryFreezeFrameDataInternal(
                        idxFES,
                        relativeRecordNumber,
                        TRUE,
                        FALSE, /* do not report DTCSnapshotRecordNumber */
                        TRUE,
                        TRUE,
                        0,
                        DestBuffer,
                        BufSize);

            if (tempRet == DEM_DFESINTDAT_OK)
            {
                retVal = DEM_GET_FFBYRECORD_OK;
            }
            else
            {
                /* Det? this should not happen because conditions have already been checked */
                switch (tempRet)
                {
                    case DEM_DFESINTDAT_ENTRY:
                    {
                        retVal = DEM_GET_FFBYRECORD_WRONG_RECORD;
                    }
                    break;
                    case DEM_DFESINTDAT_BUFSIZE:
                    {
                        retVal = DEM_GET_FFBYRECORD_WRONG_BUFFERSIZE;
                    }
                    break;
                    case DEM_DFESINTDAT_RECORD:
                    {
                        retVal = DEM_GET_FFBYRECORD_WRONG_RECORD;
                    }
                    break;
                    case DEM_DFESINTDAT_RECORD_EMPTY:
                    {
                        retVal = DEM_GET_FFBYRECORD_NO_DTC_FOR_RECORD;
                    }
                    break;
                    default:
                    {
                        retVal = DEM_GET_FFBYRECORD_WRONG_RECORD;
                    }
                    break;

                }
            }

        }
    }
    else
    {
        /* unsupported request, appropriate return value is already set */
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Read freezeframe data of one DTC (->event)
 * RecordNumber = 0 --> DFES_FrzFr without DFES_ExtdFrzFr
 * RecordNumber > 0 --> DFES_EnvBlock (when DSM2AUTOSAR_DCMIFC_SC != 1)
 * RecordNumber = 0x20 --> REC20
 * RecordNumber = 0x30 --> REC30
 * RecordNumber = 0x40 --> REC40
 * Data format is RecordNumber, NumberOfIdentifiers, DataIdentifiers and SnapshotData.
 *
 * Search the corresponding DFES entry.
 * The format of the data in DestBuffer is according ISO.
 *
 * \param   DTC identifier of freezeframe to read
 * \param   DTCOrigin
 * \param   RecordNumber number of snapshot record with relative addressing
 * \return  Dem_ReturnGetFreezeFrameDataByDTCType
 * \retval  *DestBuffer target buffer for environment data
 * \retval  *BufSize size of target buffer, returns used size
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetFreezeFrameDataByDTCType Dem_GetFreezeFrameDataByDTC(
                            uint32              DTC,
                            Dem_DTCKindType     DTCKind,
                            Dem_DTCOriginType   DTCOrigin,
                            uint8               RecordNumber,
                            uint8*              DestBuffer,
                            uint16*             BufSize)
{

    Dem_ReturnGetFreezeFrameDataByDTCType retVal;
    uint idxFES;
    uint event;

    /* default is positive response with *BufSize = 0 */
    retVal = DEM_GET_FFDATABYDTC_OK;

    if (isDemDTCOriginType(DTCOrigin) == FALSE)
    {
        retVal = DEM_GET_FFDATABYDTC_WRONG_DTCORIGIN;
        return retVal;
    }

    if (isDemDTCKindType(DTCKind) == FALSE)
    {
        retVal = DEM_GET_FFDATABYDTC_WRONG_DTCKIND;
        return retVal;
    }
    /*** !access to DFES entry needs in fact protection against preemption! ***/
    /* but DFES visibility does no protection, either */
    /* solution could be inside implementation of Dem_DisableDTCRecordUpdate() */

    if (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
    {
        idxFES = getDFESEntryOfDTC(DTC, DEM_ORIGIN_PRIMARY, 0, (uint8)DEM_DTC_FORMAT_UDS);
    }
#if (DSM2AUTOSAR_SECFCM_SC > 0)
    else if (DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY)
    {
        idxFES = getDFESEntryOfDTC(DTC, DEM_ORIGIN_SECONDARY, 0, (uint8)DEM_DTC_FORMAT_UDS);
    }
#endif
    else
    {
        /* apply DTCOrigin as dynamic state of entry? */
        /* DCM uses only DEM_DTC_ORIGIN_PRIMARY_MEMORY or DEM_DTC_ORIGIN_SECONDARY_MEMORY */
        /* Det? */
        retVal = DEM_GET_FFDATABYDTC_WRONG_DTCORIGIN;
        return retVal;
    }


    if(idxFES != IDX_NOT_VALID)
    {

      if (RecordNumber == 0x00)
      {
        Dem_RetGetDfesIntDatTyp tempRet;

        /* read DFES_FrzFr */
        tempRet = getDFESEntryFreezeFrameDataInternal(
                        idxFES,
                        RecordNumber,
                        TRUE,
                        TRUE,
                        TRUE,
                        TRUE,
                        0,
                        DestBuffer,
                        BufSize);

        if ((tempRet == DEM_DFESINTDAT_OK) || (tempRet == DEM_DFESINTDAT_RECORD_EMPTY))
        {
            retVal = DEM_GET_FFDATABYDTC_OK;
        }
        else
        {
            /* Det? */
            /* we have checked all conditions except DEM_DFESINTDAT_BUFSIZE already outside */
            switch (tempRet)
            {
                case DEM_DFESINTDAT_ENTRY:
                {
                    retVal = DEM_GET_FFDATABYDTC_WRONG_DTC;
                }
                break;
                case DEM_DFESINTDAT_BUFSIZE:
                {
                    retVal = DEM_GET_FFDATABYDTC_WRONG_BUFFERSIZE;
                }
                break;
                case DEM_DFESINTDAT_RECORD:
                {
                    retVal = DEM_GET_FFDATABYDTC_WRONG_RECORDNUMBER;
                }
                break;
                default:
                {
                    retVal = DEM_GET_FFDATABYDTC_WRONG_RECORDNUMBER;
                }
                break;

            }
        }
      }
      else
      {
        Dem_RetGetDfesIntDatTyp tempRet;

#if(DSM2AUTOSAR_DCMIF_SC == 1)
        /* Is REC20 or REC30 or REC40 requested? */
        if ((RecordNumber != DEM_REC20) &&
            (RecordNumber != DEM_REC30) &&
            (RecordNumber != DEM_REC40))
#else
        /* read DFES_EnvBlock */
        if (RecordNumber > DFES_numEnvBlk)
#endif
        {
             retVal=DEM_GET_FFDATABYDTC_WRONG_RECORDNUMBER;
             return retVal;
        }

        tempRet = getDFESEntryFreezeFrameDataInternal(
                        idxFES,
                        RecordNumber,
                        TRUE,
                        TRUE,
                        TRUE,
                        TRUE,
                        0,
                        DestBuffer,
                        BufSize);

        if ((tempRet == DEM_DFESINTDAT_OK) || (tempRet == DEM_DFESINTDAT_RECORD_EMPTY))
        {
            retVal = DEM_GET_FFDATABYDTC_OK;
        }
        else
        {
            /* Det? */
            /* we have checked all conditions except DEM_DFESINTDAT_BUFSIZE already outside */
            switch (tempRet)
            {
                case DEM_DFESINTDAT_ENTRY:
                {
                    retVal = DEM_GET_FFDATABYDTC_WRONG_DTC;
                }
                break;
                case DEM_DFESINTDAT_BUFSIZE:
                {
                    retVal = DEM_GET_FFDATABYDTC_WRONG_BUFFERSIZE;
                }
                break;
                case DEM_DFESINTDAT_RECORD:
                {
                    retVal = DEM_GET_FFDATABYDTC_WRONG_RECORDNUMBER;
                }
                break;
                default:
                {
                    retVal = DEM_GET_FFDATABYDTC_WRONG_RECORDNUMBER;
                }
                break;
            }
        }
      }

    }
    else
    {
        /* DTC has no DFES entry which matches DTCOrigin */
        event = getEventOfDTC(DTC, (uint8)DEM_DTC_FORMAT_UDS);
        if (event == INVALID_EVENT)
        {
            /* DTC has no event */
            retVal = DEM_GET_FFDATABYDTC_WRONG_DTC;
            return retVal;
        }
        else
        {
#if (DSM2AUTOSAR_SECFCM_SC > 0)
            idxFES = DFES_ConvChkNum2Idx(event);
            /* inquire active entries that meet the secondary memory conditions */
            if (idxFES != IDX_NOT_VALID)
            {
                if( DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
                {
                    if (IsEntrySecFCM(idxFES) != FALSE )
                    {
                        /* inquired entry does not belong to primary memory, return default buffer size 0 */
                        retVal = DEM_GET_FFDATABYDTC_WRONG_DTC;
                        return retVal;
                    }
                }
                else if (DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY)
                {
                    if (IsEntrySecFCM(idxFES) == FALSE )
                    {
                        /* inquired entry does not belong to secondary memory, return default buffer size 0 */
                        retVal = DEM_GET_FFDATABYDTC_WRONG_DTC;
                        return retVal;
                    }
                }
                else
                {
                    ; /* Wrong DTC origin check already carried out */
                }
            }
#endif
#if(DSM2AUTOSAR_DCMIF_SC == 1)
            /* event with no entry present, DFES can verify the RecordNumber */
            if ((RecordNumber != 0x00u) &&
                (RecordNumber != DEM_REC20) &&
                (RecordNumber != DEM_REC30) &&
                (RecordNumber != DEM_REC40))
#else
            /* event with no entry present, DFES can verify the RecordNumber */
            if (RecordNumber > DFES_numEnvBlk)
#endif
            {
                 retVal=DEM_GET_FFDATABYDTC_WRONG_RECORDNUMBER;
                 return retVal;
            }

            *BufSize = 0;
            retVal=DEM_GET_FFDATABYDTC_OK;
            return retVal;

        }
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Read byte size of freezeframe including all header information
 * RecordNumber = 0 --> DFES_FrzFr without DFES_ExtdFrzFr
 * RecordNumber > 0 --> DFES_EnvBlock (when DSM2AUTOSAR_DCMIFC_SC != 1)
 * RecordNumber = 0x20 --> REC20
 * RecordNumber = 0x30 --> REC30
 * RecordNumber = 0x40 --> REC40
 * RecordNumber = 0xFF --> overall size
 *
 * Size is fixed by configuration, calibrated signal size is not calculated!
 *
 * \param   DTC identifier of freezeframe to read
 * \param   DTCOrigin origin of DTC
 * \param   RecordNumber number of snapshot record with relative addressing
 * \return  Dem_ReturnGetSizeOfFreezeFrameByDTCType
 * \retval  *SizeOfFreezeFrame
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetSizeOfFreezeFrameByDTCType Dem_GetSizeOfFreezeFrameByDTC(
                            uint32              DTC,
                            Dem_DTCKindType     DTCKind,
                            Dem_DTCOriginType   DTCOrigin,
                            uint8               RecordNumber,
                            uint16*             SizeOfFreezeFrame)
{
    Dem_ReturnGetSizeOfFreezeFrameByDTCType retVal;
    uint event;
    uint idxFES;

    retVal = DEM_GET_SIZEOFFF_OK;
    *SizeOfFreezeFrame = (uint16)0;

    if (isDemDTCOriginType(DTCOrigin) == FALSE)
    {
        retVal = DEM_GET_SIZEOFFF_WRONG_DTCOR;
        return retVal;
    }
    if (isDemDTCKindType(DTCKind) == FALSE)
    {
        retVal = DEM_GET_SIZEOFFF_WRONG_DTCKIND;
        return retVal;
    }

#if(DSM2AUTOSAR_DCMIF_SC == 1)
    /* Is requested record number valid/allowed? */
    if ((RecordNumber != 0x00u)      &&
        (RecordNumber != DEM_REC20) &&
        (RecordNumber != DEM_REC30) &&
        (RecordNumber != DEM_REC40) &&
        (RecordNumber != 0xFFu))
#else
    if ((RecordNumber > DFES_CNF_NUM_ENV_BLOCKS) && (RecordNumber != 0xFF))
#endif
    {
        retVal = DEM_GET_SIZEOFFF_WRONG_RNUM;
        return retVal;
    }

    if (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
    {
        idxFES = getDFESEntryOfDTC(DTC, DEM_ORIGIN_PRIMARY, 0, (uint8)DEM_DTC_FORMAT_UDS);
    }
#if (DSM2AUTOSAR_SECFCM_SC > 0)
    else if (DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY)
    {
        idxFES = getDFESEntryOfDTC(DTC, DEM_ORIGIN_SECONDARY, 0, (uint8)DEM_DTC_FORMAT_UDS);
    }
#endif
    else
    {
        /* apply DTCOrigin as dynamic state of entry? */
        /* DCM uses only DEM_DTC_ORIGIN_PRIMARY_MEMORY or DEM_DTC_ORIGIN_SECONDARY_MEMORY */
        /* Det? */
        retVal = DEM_GET_SIZEOFFF_WRONG_DTCOR;
        return retVal;
    }

    event = getEventOfDTC(DTC, (uint8)DEM_DTC_FORMAT_UDS);
    if (event != INVALID_EVENT)
    {
        uint ctElmFrzFr;
        uint ctBytesFrzFr;
#if (DSM2AUTOSAR_DCMIF_SC == 1)
        uint16 ctBytesRec30; /* Variable to hold bytes required for REC30       */
        uint8  ctElmRec20;   /* Variable to hold number of REC20 valid elements */
        uint8  ctBytesRec20; /* Variable to hold bytes required for REC20       */
        uint8  ctElmRec40;   /* Variable to hold number of REC40 valid elements */
        uint8  ctBytesRec40; /* Variable to hold bytes required for REC40       */
#else
        uint ctElmEnv;
        uint ctBytesEnv;
#endif

        ctElmFrzFr = 0;
        ctBytesFrzFr = 0;
#if (DSM2AUTOSAR_DCMIF_SC == 1)
        /* Assign default values to local variables */
        ctElmRec20 = 0;
        ctBytesRec20 = 0;
        ctBytesRec30 = 0;
        ctElmRec40 = 0;
        ctBytesRec40 = 0;
#else
        ctElmEnv = 0;
        ctBytesEnv = 0;
#endif

        /* Calculate size of records only when DTC is valid and fault reported in Error memory */
        if (idxFES != IDX_NOT_VALID)
        {
#if (DSM2AUTOSAR_DCMIF_SC != 1)
            if((RecordNumber > (uint)DFES_ctFrq[idxFES]) && (RecordNumber != 0xFF))
            {
                /* RecordNumber is available but it not yet stored, return default size 0 and default return value DEM_GET_SIZEOFFF_OK */
                return retVal;
            }
#endif
            /* Evaluate the size of FrzFrm data if the record number is 0x00 or 0xFF */
            if ((RecordNumber == 0x00) || (RecordNumber == 0xFFu))
            {
                /* evaluate FrzFr calibration */
                (void)Dem_EvalEnvDataCalibration(
    #if (DFES_CNF_NUM_FRZFR_DID == 0)
                                DFES_adAsgnFrzFrSig,
    #else
                                DFES_adAsgnFrzFrDid,
    #endif
                                DFES_CNF_NUM_FRZFR_ELM,
                                DFES_CNF_NUM_FRZFR_BYTES,
    #if (DFES_CNF_NUM_FRZFR_DID == 0)
                                DEM_SIGNAL_DATA_ELEMENT,
    #else
                                DEM_DID_DATA_ELEMENT,
    #endif
                                &ctElmFrzFr,
                                &ctBytesFrzFr
                                );
            }

            /* Evaluate the size of env/record data for a record number != 0x00*/
            if(RecordNumber != 0x00)
            {
                const uint16 * adAvlElm; /* pointer to start of element list */
#if (DSM2AUTOSAR_DCMIF_SC == 1)

                /* Evaluate the size of REC20 data if the record number is DEM_REC20(0x20) or 0xFF */
                if((RecordNumber == DEM_REC20) || (RecordNumber == 0xFFu))
                {
                    uint ctElmCmnRec;        /* variable to hold total number of valid DIDs configured in common array   */
                    uint ctBytesCmnRec;      /* variable to hold total bytes required by DIDs configured in common array */
                    uint ctElmRec;           /* variable to hold total number of DIDs configured for an event            */
                    uint ctBytesRec;         /* variable to hold total bytes required by DIDs configured for an event    */
                    uint16 numCheck;         /* variable to hold name of DFC                                             */

                    /* Assign default values to local variables */
                    ctElmCmnRec = 0;
                    ctBytesCmnRec = 0;
                    ctElmRec = 0;
                    ctBytesRec = 0;

                    /* Get the DFC in requested index */
                    numCheck = DFES_numDFC[idxFES];

                    /* Common part of REC20 */
                    /* Get the start address of DID of common DID calibration array */
                    adAvlElm = DFESOBSVR_REC20_CMN_DID;

                    /* Get the total valid elements, total bytes required */
                    /* No data is lost due to type casting since          */
                    /* DFESOBSVR_NUM_REC20_CMN_DID is restricted to 255   */
                    (void)Dem_EvalEnvDataCalibration(
                                            adAvlElm,
                                            DFESOBSVR_NUM_REC20_CMN_DID,
                                            DFESOBSVR_NUM_REC20_BYTES,
                                            DEM_DID_DATA_ELEMENT,
                                            &ctElmCmnRec,
                                            &ctBytesCmnRec
                                            );


                    /* Event specific part of REC20                                         */
                    /* Get the start address of DID of event specific DID calibration array */
                    adAvlElm = DFESOBSVR_REC20_DID;
                    adAvlElm = adAvlElm + (SrvB_Mul_U32U32_U32((uint32)numCheck,DFESOBSVR_NUM_REC20_DID));

                    /* Get the total valid elements, total bytes required */
                    /* No data is lost due to type casting since          */
                    /* DFESOBSVR_NUM_REC20_DID is restricted to 255       */
                    (void)Dem_EvalEnvDataCalibration(
                                            adAvlElm,
                                            DFESOBSVR_NUM_REC20_DID,
                                            (uint)(DFESOBSVR_NUM_REC20_BYTES - ctBytesCmnRec),
                                            DEM_DID_DATA_ELEMENT,
                                            &ctElmRec,
                                            &ctBytesRec
                                            );


                    /* Total valid elements and total bytes required  */
                    /* Common part + Event specific part              */
                    ctElmRec20 = (uint8)(ctElmRec + ctElmCmnRec);
                    ctBytesRec20 = (uint8)(ctBytesRec + ctBytesCmnRec);
                }
                /* REC30 requested */
                if((RecordNumber == DEM_REC30) || (RecordNumber == 0xFFu))
                {
                    /* Get the total size required for REC30 */
                    ctBytesRec30 = DFESObsvr_GetSizeOfRec30((uint8)idxFES);
                }
                /* REC40 requested */
                if((RecordNumber == DEM_REC40) || (RecordNumber == 0xFFu))
                {
                    uint ctElmCmnRec;        /* variable to hold total number of valid DIDs configured in common array   */
                    uint ctBytesCmnRec;      /* variable to hold total bytes required by DIDs configured in common array */
                    uint ctElmRec;           /* variable to hold total number of DIDs configured for an event            */
                    uint ctBytesRec;         /* variable to hold total bytes required by DIDs configured for an event    */
                    uint16 numCheck;         /* variable to hold name of DFC                                              */
                    bool stRec40Exists;

                    /* Assign default values to local variables */
                    ctElmCmnRec = 0;
                    ctBytesCmnRec = 0;
                    ctElmRec = 0;
                    ctBytesRec = 0;
                    stRec40Exists = FALSE;

                    stRec40Exists = DFESObsvr_IsRec40Exist((uint8)idxFES);

                    if(stRec40Exists != FALSE)
                    {
                        /* Get the DFC in requested index */
                        numCheck = DFES_numDFC[idxFES];

                        /* Common part of REC40 */
                        /* Get the start address of DID of common DID calibration array */
                        adAvlElm = DFESOBSVR_REC40_CMN_DID;

                        /* Get the total valid elements, total bytes required */
                        /* No data is lost due to type casting since          */
                        /* DFESOBSVR_NUM_REC40_CMN_DID is restricted to 255   */
                        (void)Dem_EvalEnvDataCalibration(
                                                adAvlElm,
                                                DFESOBSVR_NUM_REC40_CMN_DID,
                                                DFESOBSVR_NUM_REC40_BYTES,
                                                DEM_DID_DATA_ELEMENT,
                                                &ctElmCmnRec,
                                                &ctBytesCmnRec
                                                );


                        /* Event specific part of REC40                                         */
                        /* Get the start address of DID of event specific DID calibration array */
                        adAvlElm = DFESOBSVR_REC40_DID;
                        adAvlElm = adAvlElm + (SrvB_Mul_U32U32_U32((uint32)numCheck,DFESOBSVR_NUM_REC40_DID));

                        /* Get the total valid elements, total bytes required */
                        /* No data is lost due to type casting since          */
                        /* DFESOBSVR_NUM_REC40_DID is restricted to 255       */
                        (void)Dem_EvalEnvDataCalibration(
                                                adAvlElm,
                                                DFESOBSVR_NUM_REC40_DID,
                                                (uint)(DFESOBSVR_NUM_REC40_BYTES - ctBytesCmnRec),
                                                DEM_DID_DATA_ELEMENT,
                                                &ctElmRec,
                                                &ctBytesRec
                                                );


                        /* Total valid elements and total bytes required  */
                        /* Common part + Event specific part              */
                        ctElmRec40 = (uint8)(ctElmRec + ctElmCmnRec);
                        ctBytesRec40 = (uint8)(ctBytesRec + ctBytesCmnRec);
                    }
                }
#else
    #if (DFES_CNF_NUM_CMNENV_ELM > 0)
                uint ctElmCmnEnv;
                uint ctBytesCmnEnv;
    #endif

    #if (DFES_CNF_NUM_CMNENV_ELM > 0)
                /* evaluate common env calibration */
     #if (DFES_NUM_COMMON_ENV_DID == 0)
                adAvlElm = &DFES_xAsgnEnvAllSetsSig_CA[0];
     #else
                adAvlElm = &DFES_xAsgnEnvAllSetsDid_CA[0];
     #endif

                (void)Dem_EvalEnvDataCalibration(
                                    adAvlElm,
                                    DFES_CNF_NUM_CMNENV_ELM,
                                    DFES_CNF_NUM_ENV_BYTES,
     #if (DFES_NUM_COMMON_ENV_DID == 0)
                                    DEM_SIGNAL_DATA_ELEMENT,
     #else
                                    DEM_DID_DATA_ELEMENT,
     #endif
                                    &ctElmCmnEnv,
                                    &ctBytesCmnEnv
                                    );
    #endif

    #if (DFES_CNF_NUM_ENV_DID == 0)
    /* MISRA RULE 17.4 VIOLATION: environment data addressing requires pointer arithmetic  */
                adAvlElm = DFES_GetAdEnv() + (DFES_numSizeEnv * DFES_GetEnvRef(event));
    #else
    /* MISRA RULE 17.4 VIOLATION: environment data addressing requires pointer arithmetic  */
                adAvlElm = DFES_GetAdEnvDid() + (DFES_numSizeEnv * DFES_GetEnvRef(event));
    #endif

                /* evaluate dfc specific env calibration */
                (void)Dem_EvalEnvDataCalibration(
                                                adAvlElm,
                                                DFES_CNF_NUM_ENV_ELM,
    #if (DFES_CNF_NUM_CMNENV_ELM > 0)
                                                (DFES_CNF_NUM_ENV_BYTES - ctBytesCmnEnv),
    #else
                                                DFES_CNF_NUM_ENV_BYTES,
    #endif
    #if (DFES_CNF_NUM_ENV_DID == 0)
                                                DEM_SIGNAL_DATA_ELEMENT,
    #else
                                                DEM_DID_DATA_ELEMENT,
    #endif
                                                &ctElmEnv,
                                                &ctBytesEnv
                                                );

    #if (DFES_CNF_NUM_CMNENV_ELM > 0)
                /* merge evaluation result of common and dfc specific env calibration */
                ctElmEnv += ctElmCmnEnv;
                ctBytesEnv += ctBytesCmnEnv;
    #endif
#endif
            }

            if(RecordNumber == 0x00)
            {
                /* considering RecordNumber, NumberOfIdentifiers, dataIdentifiers (2 byte each), snapshotData          */
                *SizeOfFreezeFrame = (uint16) (ctBytesFrzFr + (ctElmFrzFr * 2) + 2 );
            }
#if (DSM2AUTOSAR_DCMIF_SC == 1)
            else if(RecordNumber == DEM_REC20)
            {
                /* Considering RecordNumber, NumberOfIdentifiers, dataIdentifiers (2 byte each), snapshotData          */
                *SizeOfFreezeFrame = (uint16) (ctBytesRec20 + (ctElmRec20 * 2) + 2 );
            }
            else if(RecordNumber == DEM_REC30)
            {
                /* Considering RecordNumber, NumberOfIdentifiers , sample time , delay time , constant and snapshot    */
                *SizeOfFreezeFrame = (uint16)(ctBytesRec30 + 2);
            }
            else if(RecordNumber == DEM_REC40)
            {
                /* Considering RecordNumber, NumberOfIdentifiers, dataIdentifiers (2 byte each), snapshotData          */
                *SizeOfFreezeFrame = (uint16) (ctBytesRec40 + (ctElmRec40 * 2) + 2 );
            }
#else
            else if(RecordNumber != 0xFF)
            {
                /* considering RecordNumber, NumberOfIdentifiers, dataIdentifiers (2 byte each), snapshotData          */
                *SizeOfFreezeFrame = (uint16) (ctBytesEnv + (ctElmEnv * 2) + 2 );
            }
#endif
            else /* Record 0xFF queried --> return size of all records */
            {
#if (DSM2AUTOSAR_DCMIF_SC == 1)
                *SizeOfFreezeFrame = (uint16)
                                        (  /* Freeze frame size   */
                                           (ctBytesFrzFr + (ctElmFrzFr * 2) + 2 )
                                           /* Size of REC20 data  */
                                         + ((ctBytesRec20 + (ctElmRec20 * 2) + 2))
                                            /* Size of REC30 data  */
                                         + (ctBytesRec30 + 2)
                                            /* Size of REC40 data  */
                                         + ((ctBytesRec40 + (ctElmRec40 * 2) + 2))
                                        );
#else
                *SizeOfFreezeFrame = (uint16)
                                        (  /* Freeze frame size */
                                           (ctBytesFrzFr + (ctElmFrzFr * 2) + 2 )
                                           /* Size of Env data (All configured blocks) */
                                         + ((ctBytesEnv + (ctElmEnv * 2) + 2) * (SrvB_Min_U8(DFES_ctFrq[idxFES], DFES_numEnvBlk)))
                                        );
#endif
            }
        }
        else
        {
#if (DSM2AUTOSAR_SECFCM_SC > 0)
            /* inquire active entries that meet the secondary memory conditions */
            idxFES = DFES_ConvChkNum2Idx(event);
            if (idxFES != IDX_NOT_VALID)
            {
                if( DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
                {
                    if (IsEntrySecFCM(idxFES) != FALSE)
                    {
                        /* inquired entry does not belong to primary memory, return "WRONG_DTC" and default buffer size 0 */
                        retVal = DEM_GET_SIZEOFFF_WRONG_DTC;
                        return retVal;
                    }
                }
                else if (DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY)
                {
                    if (IsEntrySecFCM(idxFES) == FALSE)
                    {
                        /* inquired entry does not belong to secondary memory, return "WRONG_DTC" and default buffer size 0 */
                        retVal = DEM_GET_SIZEOFFF_WRONG_DTC;
                        return retVal;
                    }
                }
                else
                {
                    ; /* Wrong DTC origin validity check was already carried out */
                }
            }
#endif
            /* Event is Valid and when other validity checks have passed => only possibility is that the given DTC is not in FCM, return default value DEM_GET_SIZEOFFF_OK and buffer size 0*/
        }
    }
    else
    {
        *SizeOfFreezeFrame = (uint16)0;
        retVal = DEM_GET_SIZEOFFF_WRONG_DTC;
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Map ExtendedData access APIs to one internal function
 *
 *
 * \param   idxFES index number of DFES entry
 * \param   RecordNumber
 * \return  Dem_RetGetDfesIntDatTyp
                DEM_DFESINTDAT_OK       (0x00)  all ok
                DEM_DFESINTDAT_ENTRY    (0x01)  entry not found
                DEM_DFESINTDAT_BUFSIZE  (0x02)  bufsize too small
                DEM_DFESINTDAT_RECORD   (0x03)  wrong RecordNumber

 * \retval  *DestBuffer target buffer
 * \retval  *BufSize IN:    available size in target buffer
 *                   OUT:   used size of target buffer
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_RetGetDfesIntDatTyp getDFESEntryExtendedDataRecordInternal(
                            uint            idxFES,
                            uint8           RecordNumber,
                            uint8*          DestBuffer,
                            uint16*         BufSize)
{
    Dem_RetGetDfesIntDatTyp retVal;
#if (DSM2AUTOSAR_MAXEXTDDATARECORD > 0)
    uint16 destBufAvl = *BufSize;
#endif

    retVal = DEM_DFESINTDAT_OK;
    *BufSize    = 0;

    if (idxFES != IDX_NOT_VALID)
    {
        uint16 byteSize = 0;
#if (DSM2AUTOSAR_MAXEXTDDATARECORD > 0)
        uint16 idxBuf     = 0;
        uint8 loopIdx;


        if (RecordNumber == 0xFF)
        {
#if (DSM2AUTOSAR_DCMIF_SC == 1)
            /* record number = 0, 0xEF - 0xFF and the non-configured number leads to a neg. response */
            retVal = DEM_DFESINTDAT_RECORD;
            return retVal;
#else
            /* all records are requested */
            for ( loopIdx = 0; loopIdx < DSM2AUTOSAR_MAXEXTDDATARECORD; loopIdx++)
            {
                /* get and sum up the size of the records */
                byteSize += DEM_EXTDDATARECORD[loopIdx][1];
            }
            if (destBufAvl < byteSize)
            {
                retVal = DEM_DFESINTDAT_BUFSIZE;
                return retVal;
            }
            else
            {
                for (loopIdx = 0; loopIdx < DSM2AUTOSAR_MAXEXTDDATARECORD; loopIdx++)
                {
                    /* fetch the data records corresponding to the record number */
                    copyExtendedDataRecord(idxFES, DEM_EXTDDATARECORD[loopIdx][0], DestBuffer, &idxBuf);
                }
            }
#endif
        }
        else
        {   /* single record is requested */
            for (loopIdx = 0; loopIdx < DSM2AUTOSAR_MAXEXTDDATARECORD; loopIdx++)
            {
                if (DEM_EXTDDATARECORD[loopIdx][0] == RecordNumber)
                {
                    /* get the size of record */
                    byteSize += DEM_EXTDDATARECORD[loopIdx][1];
                    break;
                }
            }
            if ((RecordNumber > 0xEF) || (RecordNumber == 0x00) || (byteSize == 0))
            {
                /* record number = 0, 0xEF - 0xFE and the non-configured number leads to a neg. response */
                retVal = DEM_DFESINTDAT_RECORD;
                return retVal;
            }
            if (destBufAvl < byteSize)
            {
                retVal = DEM_DFESINTDAT_BUFSIZE;
                return retVal;
            }

            copyExtendedDataRecord(idxFES, RecordNumber, DestBuffer, &idxBuf);
        }
#else
        PARAM_UNUSED(RecordNumber);
        PARAM_UNUSED(DestBuffer);
#endif
        *BufSize = byteSize;
    }
    else
    {
        retVal= DEM_DFESINTDAT_ENTRY;
        return retVal;
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"



/**
 ***************************************************************************************************
 * Read extended data records, API is not restricted to DCM
 *
 * Each ExtendedDataNumber is a single dataitem of DFES_ExtdFrzFr.
 * The format of the data in DestBuffer is raw hexadecimal values.
 *
 * \param   event
 * \param   RecordNumber valid values 0x01 to 0xEF in relative addressing,
 *          0xFF means all data records
 * \return  Std_ReturnType
 * \retval  *DestBuffer
 * \retval  *BufSize
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetEventExtendedDataRecord(
                            Dem_EventIdType EventId,
                            uint8           RecordNumber,
                            uint8*          DestBuffer,
                            uint8*          BufSize)
{
    Std_ReturnType  retVal;
    uint            idxFES;
    DSM_DFCType     dfc;
    uint16          tempBuf_u16;
    uint            numDFC;


    retVal = E_NOT_OK;
    dfc = eventId2DfcType(EventId);
    numDFC = (uint)dfc.id;

    idxFES = DFES_ConvChkNum2Idx(numDFC);

    if(idxFES != IDX_NOT_VALID)
    {
        Dem_RetGetDfesIntDatTyp tempRet;

        tempBuf_u16 = *BufSize;
        tempRet = getDFESEntryExtendedDataRecordInternal(
                    idxFES,
                    RecordNumber,
                    DestBuffer,
                    &tempBuf_u16);

        if(tempRet == DEM_DFESINTDAT_OK)
        {
            /* simple cast of return value because 0 = E_OK = DEM_DFESINTDAT_OK */
            retVal = (Std_ReturnType) tempRet;
            *BufSize = (uint8)tempBuf_u16;
        }
        /* else returns default value E_NOT_OK */
    }
    return retVal;


}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Read extended data records
 *
 * Each ExtendedDataNumber addresses a single dataitem configured in ECUC.
 * The format of the data in DestBuffer is raw hexadecimal values.
 *
 * \param DTC
 * \param DTCOrign
 * \param ExtendedDataNumber valid values 0x01 to 0xEF in relative addressing
 * \return
 * \retval *DestBuffer
 * \retval *BufSize
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetExtendedDataRecordByDTCType Dem_GetExtendedDataRecordByDTC(
                            uint32              DTC,
                            Dem_DTCKindType     DTCKind,
                            Dem_DTCOriginType   DTCOrigin,
                            uint8               ExtendedDataNumber,
                            uint8*              DestBuffer,
                            uint16*             BufSize)
{

    Dem_ReturnGetExtendedDataRecordByDTCType retVal;
    Dem_RetGetDfesIntDatTyp tempRet;
    uint    idxFES;

    /* default is positive response with *BufSize = 0 */
    retVal = DEM_RECORD_OK;

    if (isDemDTCOriginType(DTCOrigin) == FALSE)
    {
        retVal = DEM_RECORD_WRONG_DTCORIGIN;
        return retVal;
    }

    if (isDemDTCKindType(DTCKind) == FALSE)
    {
        retVal = DEM_RECORD_WRONG_DTCKIND;
        return retVal;
    }

    /* each DFES_ExtdFrzFr is an extended data record */
    /* valid values are 0x01 to 0xEF */
    if ((ExtendedDataNumber > 0xEF) || (ExtendedDataNumber == 0x00))
    {
         retVal = DEM_RECORD_WRONG_NUMBER;
         return retVal;
    }
    /* correct indexing from 0 is done inside getDFESEntryExtendedDataRecordInternal() */

    if (  (DTCOrigin != DEM_DTC_ORIGIN_PRIMARY_MEMORY)
        &&(DTCOrigin != DEM_DTC_ORIGIN_MIRROR_MEMORY)
#if (DSM2AUTOSAR_SECFCM_SC > 0)
        &&(DTCOrigin != DEM_DTC_ORIGIN_SECONDARY_MEMORY)
#endif
    )
    {
        /* apply DTCOrigin as dynamic state of entry? */
        /* DCM uses DEM_DTC_ORIGIN_PRIMARY_MEMORY,
           DEM_DTC_ORIGIN_MIRROR_MEMORY and if available,
           DEM_DTC_ORIGIN_SECONDARY_MEMORY */
        retVal = DEM_RECORD_WRONG_DTCORIGIN;
        return retVal;
    }

    if (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
    {
#if (DSM2AUTOSAR_DCMIF_SC == 1)
        idxFES = getEntryIdxOfDTC(DTC, DEM_ORIGIN_PRIMARY, 0, (uint8)DEM_DTC_FORMAT_UDS);
#else
        idxFES = getDFESEntryOfDTC(DTC, DEM_ORIGIN_PRIMARY, 0, (uint8)DEM_DTC_FORMAT_UDS);
#endif
    }
    else if (DTCOrigin == DEM_DTC_ORIGIN_MIRROR_MEMORY)
    {
        idxFES = getDFESEntryOfDTC(DTC, DEM_ORIGIN_MIRROR, 0, (uint8)DEM_DTC_FORMAT_UDS);
    }
#if (DSM2AUTOSAR_SECFCM_SC > 0)
    else if (DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY)
    {
        idxFES = getDFESEntryOfDTC(DTC, DEM_ORIGIN_SECONDARY, 0, (uint8)DEM_DTC_FORMAT_UDS);
    }
#endif
    else
    {
        idxFES = IDX_NOT_VALID;
    }

    tempRet = getDFESEntryExtendedDataRecordInternal(
                idxFES,
                ExtendedDataNumber,
                DestBuffer,
                BufSize);

    if (tempRet == DEM_DFESINTDAT_OK)
    {
        retVal = DEM_RECORD_OK;
    }
    else
    {
        /* Det? */
        /* we have checked all conditions except DEM_DFESINTDAT_BUFSIZE already outside */
        switch (tempRet)
        {
            case DEM_DFESINTDAT_ENTRY:
            /* idxFES == IDX_NOT_VALID => DTC has no DFES entry which matches DTCOrigin */
            {
                if (getEventOfDTC(DTC, (uint8)DEM_DTC_FORMAT_UDS) == INVALID_EVENT)
                {
                    /* DTC has no event */
                    retVal = DEM_RECORD_WRONG_DTC;
                    return retVal;
                }
                else
                {
#if (DSM2AUTOSAR_SECFCM_SC > 0)
                    uint event = getEventOfDTC(DTC, (uint8)DEM_DTC_FORMAT_UDS);
                    uint idxEntryActv = DFES_ConvChkNum2Idx(event);
                    if (idxEntryActv != IDX_NOT_VALID)
                    {
                        if  (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
                        {
                            if (IsEntrySecFCM (idxEntryActv) != FALSE)
                            {
                                /* there must be a mismatching on DTCOrigin*/
                                retVal = DEM_RECORD_WRONG_DTC;
                            }
                        }
                        if  (DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY)
                        {
                            if (IsEntrySecFCM (idxEntryActv) == FALSE)
                            {
                                /* there must be a mismatching on DTCOrigin*/
                                retVal = DEM_RECORD_WRONG_DTC;
                            }
                        }
                    }
                    else
#endif
                    {
                        /* no unerased entry associated with the evant at all */
                        *BufSize = 0;
                        retVal = DEM_RECORD_OK;
                    }
                }
            }
            break;
            case DEM_DFESINTDAT_BUFSIZE:
            {
                retVal = DEM_RECORD_WRONG_BUFFERSIZE;
            }
            break;
            case DEM_DFESINTDAT_RECORD:
            {
                retVal = DEM_RECORD_WRONG_NUMBER;
            }
            break;
            default:
            {
                retVal = DEM_RECORD_WRONG_NUMBER;
            }
            break;
        }
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Read size of extended data record
 *
 * Return the static configurated data size plus one byte ExtendedDataNumber
 * ExtendedDataNumber addresses single dataitems configured in ECUC
 *
 * \param DTC
 * \param DTCKind
 * \param DTCOrign
 * \param ExtendedDataNumber valid values 0x01 to 0xEF in relative addressing
 *                          0xFE --> size of OBD records
 *                          0xFF --> overall size of all records
 * \return
 * \retval *SizeOfExtendedDataRecord
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnGetSizeOfExtendedDataRecordByDTCType Dem_GetSizeOfExtendedDataRecordByDTC (
                            uint32              DTC,
                            Dem_DTCKindType     DTCKind,
                            Dem_DTCOriginType   DTCOrigin,
                            uint8               ExtendedDataNumber,
                            uint16*             SizeOfExtendedDataRecord)
{

    Dem_ReturnGetSizeOfExtendedDataRecordByDTCType retVal;
    uint   event;
    uint   idxFES;
    uint16 byteSize = 0;
#if (DSM2AUTOSAR_MAXEXTDDATARECORD > 0)
    uint8  loopIdx;
#endif


    retVal = DEM_GET_SIZEOFEDRBYDTC_OK;
    *SizeOfExtendedDataRecord = (uint16)0;

    if (isDemDTCKindType(DTCKind) == FALSE)
    {
        retVal = DEM_GET_SIZEOFEDRBYDTC_W_DTCKI;
        return retVal;
    }

    if (isDemDTCOriginType(DTCOrigin) == FALSE)
    {
        retVal = DEM_GET_SIZEOFEDRBYDTC_W_DTCOR;
        return retVal;
    }

    /* extended data records are configured in DemGeneral\DemExtendedDataRecordClass */
    /* valid values of record number are 0x01 to 0xEF */
    if (  ((ExtendedDataNumber > 0xEF) || (ExtendedDataNumber == 0x00))
        &&(ExtendedDataNumber != 0xFF) /* special meaning */
        &&(ExtendedDataNumber != 0xFE) /* special meaning */
        )
    {
         retVal = DEM_GET_SIZEOFEDRBYDTC_W_RNUM;
         return retVal;
    }

    if (DTCKind != DEM_DTC_KIND_ALL_DTCS)
    {
        /* apply DTCKind as filter of configuration attribute like at DTCFilter? */
        /* or as dynamic state of entry filter like DTCOrigin? */
        /* DCM uses only DEM_DTC_KIND_ALL */
        /* Det? */
        retVal = DEM_GET_SIZEOFEDRBYDTC_W_DTCKI;
        return retVal;
    }

    if (  (DTCOrigin != DEM_DTC_ORIGIN_PRIMARY_MEMORY)
        &&(DTCOrigin != DEM_DTC_ORIGIN_MIRROR_MEMORY)
#if (DSM2AUTOSAR_SECFCM_SC > 0)
        &&(DTCOrigin != DEM_DTC_ORIGIN_SECONDARY_MEMORY)
#endif
    )
    {
        /* apply DTCOrigin as dynamic state of entry? */
        /* DCM uses DEM_DTC_ORIGIN_PRIMARY_MEMORY,
           DEM_DTC_ORIGIN_MIRROR_MEMORY and if avaiable,
           DEM_DTC_ORIGIN_SECONDARY_MEMORY  */
        /* Det? */
        retVal = DEM_GET_SIZEOFEDRBYDTC_W_DTCOR;
        return retVal;
    }

    event = getEventOfDTC(DTC, (uint8)DEM_DTC_FORMAT_UDS);
    if (event != INVALID_EVENT)
    {
         idxFES = DFES_ConvChkNum2Idx (event);
         if (idxFES != IDX_NOT_VALID)
         {
#if (DSM2AUTOSAR_SECFCM_SC > 0)
             /* inquire active entries that meet the secondary memory conditions */
             if( DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
             {
                 if (IsEntrySecFCM(idxFES) != FALSE )
                 {
                     /* inquired entry does not belong to primary memory, return default buffer size 0 */
                     retVal = DEM_GET_SIZEOFEDRBYDTC_W_DTC;
                     return retVal;
                 }
             }
             if (DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY)
             {
                 if (IsEntrySecFCM(idxFES) == FALSE )
                 {
                     /* inquired entry does not belong to secondary memory, return default buffer size 0 */
                     retVal = DEM_GET_SIZEOFEDRBYDTC_W_DTC;
                     return retVal;
                 }
             }
#endif
         }
         else
         {
             /* the given DTC is not in FCM, return default value DEM_GET_SIZEOFEDRBYDTC_OK and buffer size 0*/
             *SizeOfExtendedDataRecord = (uint16)0;
             return retVal;
         }
#if (DSM2AUTOSAR_MAXEXTDDATARECORD > 0)
        if ((ExtendedDataNumber == 0xFF) || (ExtendedDataNumber == 0xFE))
        {
            /* return full configurated size no difference between ALL and OBD */
            for (loopIdx = 0; loopIdx < DSM2AUTOSAR_MAXEXTDDATARECORD; loopIdx++)
            {
                /* get the size of record */
                byteSize += DEM_EXTDDATARECORD[loopIdx][1];
            }
        }
        else
        {
            for (loopIdx = 0; loopIdx < DSM2AUTOSAR_MAXEXTDDATARECORD; loopIdx++)
            {
                if (DEM_EXTDDATARECORD[loopIdx][0] == ExtendedDataNumber)
                {
                    /* get the size of record */
                    byteSize += DEM_EXTDDATARECORD[loopIdx][1];
                    break;
                }
            }

            if (byteSize == 0x00)
            {
                retVal = DEM_GET_SIZEOFEDRBYDTC_W_RNUM;
                return retVal;
            }
        }
#endif
        /*store the calculated result and it will return default value DEM_GET_SIZEOFEDRBYDTC_OK*/
        *SizeOfExtendedDataRecord = byteSize;
    }
    else
    {
        *SizeOfExtendedDataRecord = (uint16)0;
        retVal = DEM_GET_SIZEOFEDRBYDTC_W_DTC;
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/* parameters of last Dem_ClearDTC() request for return pending             */
/* The following variables are converted from function static to file static
 * for satisfying the Memory location concept Coding Guidelines.            */
#define DEM_START_SEC_VAR_INIT_32
#include "Dem_MemMap.h"
static uint32              Dem_lstClearReqDTC          = 0x00;
#define DEM_STOP_SEC_VAR_INIT_32
#include "Dem_MemMap.h"

#define DEM_START_SEC_VAR_INIT_8
#include "Dem_MemMap.h"
static Dem_DTCFormatType   Dem_lstClearReqDTCFormat    = DEM_DTC_FORMAT_INVALID;
static Dem_DTCOriginType   Dem_lstClearReqDTCOrigin    = DEM_DTC_ORIGIN_INVALID;
#define DEM_STOP_SEC_VAR_INIT_8
#include "Dem_MemMap.h"

/******************************/
/* Clear DTC parameter checks */
/******************************/
/**
 ***************************************************************************************************
 * 
 * Checks for Clear DTC operation 
 *
 * This interface checks the validity of clear DTC parameters such as
 * DTC format, DTC Origin etc,
 *
 * \param   DTC in respective format, that shall be cleared from the event memory.
 *          If the DTC fits to a DTC group number, all DTCs of the group shall be cleared.
 * \param   DTCFormat Defines the input-format of the provided DTC value.
 * \param   DTCOrigin origin of DTC
 * \return  Dem_ReturnClearDTCType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnClearDTCType Dem_DcmCheckClearParameter (uint32 DTC, Dem_DTCFormatType DTCFormat, Dem_DTCOriginType DTCOrigin) 
{
    Dem_ReturnClearDTCType retVal;
    retVal = DEM_CLEAR_OK;
    
    if (isDemDTCFormatType(DTCFormat) == FALSE)
    {
        retVal = DEM_CLEAR_WRONG_DTC;
        /* should return WRONG_DTCFORMAT, but not yet defined in the AR4.0.3 */
        return retVal;
    }

    if (isDemDTCOriginType(DTCOrigin) == FALSE)
    {
        retVal = DEM_CLEAR_WRONG_DTCORIGIN;
        return retVal;
    }

    if ((DTCOrigin != DEM_DTC_ORIGIN_PRIMARY_MEMORY)
#if (DSM2AUTOSAR_SECFCM_SC > 0)
        && (DTCOrigin != DEM_DTC_ORIGIN_SECONDARY_MEMORY)
#endif
        )
    {
        /* apply DTCOrigin as dynamic state of entry? */
        /* DCM uses only DEM_DTC_ORIGIN_PRIMARY_MEMORY or DEM_DTC_ORIGIN_SECONDARY_MEMORY */
        retVal = DEM_CLEAR_WRONG_DTCORIGIN;
        return retVal;
    }
    /* pending return value handling */
    if ( !(  (DTC          == Dem_lstClearReqDTC)
            &&(DTCFormat    == Dem_lstClearReqDTCFormat)
            &&(DTCOrigin    == Dem_lstClearReqDTCOrigin)
          ) )
    {
        /* new clear request with different parameters */
        if (DFES_GetStClr() > 0u)
        {
            /* DFES clearing still busy, Det? */
            retVal = DEM_CLEAR_FAILED;
            return retVal;
        }
    }

    switch (DTC)
    {
        case DEM_DTC_GROUP_ALL_DTCS:
        case DEM_DTC_GROUP_EMISSION_REL_DTCS:
        case DEM_DTC_GROUP_POWERTRAIN_DTCS:
        case DEM_DTC_GROUP_CHASSIS_DTCS:
        case DEM_DTC_GROUP_BODY_DTCS:
        case DEM_DTC_GROUP_NETWORK_COM_DTCS:
        {
            break;
        }
        default:
        {
            /* clear single DTC/event */
            /* DTCKind is not considered in case of single DTC clear */
            uint event;
            event = getEventOfDTC(DTC, DTCFormat);
            if (event != INVALID_EVENT)
            {
#if (DSM2AUTOSAR_SECFCM_SC > 0)
                uint idxEntry;
                uint idxEntrySecM;
                if (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
                {
                    /* exclude secondary memory DTC except for DOBD, independent of whether DTC is already stored in DFES or not */
                    idxEntrySecM = getDFESEntryOfDTC(DTC, DEM_ORIGIN_SECONDARY, 0, (uint8)DTCFormat);
                    if( ((IsEventSecFCM(event) != FALSE ) || (idxEntrySecM != IDX_NOT_VALID)   )
#if (DSM_DOBD_SC > 0)
                            && (!IsEventDOBD(event) )
#endif
                    )
                    {
                        retVal = DEM_CLEAR_WRONG_DTC;
                    }
                    else
                    {
                        ;
                    }
                }
                if (DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY)
                {
                    /* search all DFES entries storing the event to intercept entries
                     * also with status ERASED - multiple existence is possible
                     * Currently no action to the not in DFES stored DTCs */
                    uint8 findNxtEntry = 0;
                    uint ctLoop;
                    for(ctLoop = 0; (ctLoop < DFES_numEntries); ctLoop++)
                    {
                        idxEntry = getDFESEntryOfDTC (DTC, DEM_ORIGIN_SECONDARY, findNxtEntry, (uint8)DTCFormat);

                        if (idxEntry != IDX_NOT_VALID)
                        {
                            findNxtEntry = (uint8)(idxEntry + 1);
                        }
                        else
                        {
                            break;
                        }
                    }
                    if (ctLoop == 0)
                    {
                        /* no entry in secondary memory found */
                        retVal = DEM_CLEAR_WRONG_DTC;
                    }
                }
#endif
            }
            else
            {
                retVal = DEM_CLEAR_WRONG_DTC;
            }

            break;
        }
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/*************************/
/* Clear DTC information */
/*************************/
/**
 ***************************************************************************************************
 * [AR403]
 * Clear one or several DTCs (--> events)
 *
 * Identify the events to delete then use DSM internal delete methods.
 * Call _fcmclr tasks manually and propagate status change.
 *
 * \param   DTC in respective format, that shall be cleared from the event memory.
 *          If the DTC fits to a DTC group number, all DTCs of the group shall be cleared.
 * \param   DTCFormat Defines the input-format of the provided DTC value.
 * \param   DTCOrigin origin of DTC
 * \return  Dem_ReturnClearDTCType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnClearDTCType Dem_ClearDTC(
                            uint32              DTC,
                            Dem_DTCFormatType   DTCFormat,
                            Dem_DTCOriginType   DTCOrigin)
{


    Dem_ReturnClearDTCType retVal;

    retVal = DEM_CLEAR_FAILED;

    if (isDemDTCFormatType(DTCFormat) == FALSE)
    {
        retVal = DEM_CLEAR_WRONG_DTC;
        /* should return WRONG_DTCFORMAT, but not yet defined in the AR4.0.3 */
        return retVal;
    }

    if (isDemDTCOriginType(DTCOrigin) == FALSE)
    {
        retVal = DEM_CLEAR_WRONG_DTCORIGIN;
        return retVal;
    }

    if ((DTCOrigin != DEM_DTC_ORIGIN_PRIMARY_MEMORY)
#if (DSM2AUTOSAR_SECFCM_SC > 0)
        && (DTCOrigin != DEM_DTC_ORIGIN_SECONDARY_MEMORY)
#endif
        )
    {
        /* apply DTCOrigin as dynamic state of entry? */
        /* DCM uses only DEM_DTC_ORIGIN_PRIMARY_MEMORY or DEM_DTC_ORIGIN_SECONDARY_MEMORY */
        retVal = DEM_CLEAR_WRONG_DTCORIGIN;
        return retVal;
    }

    /* pending return value handling */
    if (  (DTC          == Dem_lstClearReqDTC)
        &&(DTCFormat    == Dem_lstClearReqDTCFormat)
        &&(DTCOrigin    == Dem_lstClearReqDTCOrigin)
       )
    {
        /* same parameters as last request */
        if (DFES_GetStClr() > 0u)
        {
            /* DFES clearing still busy */
            retVal = DEM_CLEAR_PENDING;
            return retVal;
        }
        else
        {
            /* last request is finished now, do not trigger same delete again */
            /* reset last request status to allow even same delete request later */
            Dem_lstClearReqDTC          = 0x00;
            Dem_lstClearReqDTCFormat    = DEM_DTC_FORMAT_INVALID;
            Dem_lstClearReqDTCOrigin    = DEM_DTC_ORIGIN_INVALID;
            retVal = DEM_CLEAR_OK;
            return retVal;

        }
    }
    else
    {
        /* new clear request with differen parameters */
        if (DFES_GetStClr() > 0u)
        {
            /* DFES clearing still busy, Det? */
            retVal = DEM_CLEAR_FAILED;
            return retVal;
        }
    }

    /* store new request for pending handling in subsequent calls */
    Dem_lstClearReqDTC          = DTC;
    Dem_lstClearReqDTCFormat    = DTCFormat;
    Dem_lstClearReqDTCOrigin    = DTCOrigin;

    switch (DTC)
    {
        case DEM_DTC_GROUP_ALL_DTCS:
        {
            if (DTCFormat == DEM_DTC_FORMAT_OBD)
            {
                /* clear OBD DFES-entries */
                if (DFES_VisClr(DFES_VIS_CLS_OBD,(DFES_VIS_ST_SERVICE07|DFES_VIS_ST_SERVICE03)))
                {
                    /* modified DFES_ActvClrTsk for FMHOBD
                    because no clear-task available so do own clear-task */
                    Dem_Clear();

                    retVal = DEM_CLEAR_PENDING;
                }
            }
            else
            {

#if (DSM2AUTOSAR_SECFCM_SC > 0)
                uint idxLoop;
                uint16 idxEvent;

                /* Clear all DFES-entries in primary memory, if primary memory
                 * is specified as DTCOrigin and the condition for secondary memory is not met */
                if(DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
                {
                    for(idxLoop = 0; idxLoop < (uint) DFES_numEntries; idxLoop++)
                    {
                        idxEvent = DFES_numDFC[idxLoop];
                        /*Check whether entry belongs to Primary Memory (does not
                         * belong to Secondary Memory except for DOBD), and the entry must be active)*/
                        if (((IsEntrySecFCM (idxLoop) == FALSE)
#if (DSM_DOBD_SC > 0)
                            || (IsEventDOBD(idxEvent))
#endif
                            )  && (IsEntryActive(idxLoop) == TRUE))
                        {
                            if (DFES_AddClrEntry(idxEvent) == 0)
                            {
                                ;/* should not happen Det? */
                            }

                            /* some entries (e.g. self healing) cannot be deleted in DFES
                            * by tester request, mark EventId to record delete intension */
                            Dem_event_m2d[idxLoop] = idxEvent;
                        }
                    }

                    if (DFES_ClearListedDTCOrigin(DEM_ORIGIN_PRIMARY) > 0)
                    {
                        /* modified DFES_ActvClrTsk for FMHOBD
                        because no clear-task available so do own clear-task */
                        Dem_Clear();

                        retVal = DEM_CLEAR_PENDING;
                    }
                }

                /* Clear all DFES-entries in secondary memory, if secondary memory
                 * is specitied as DTCOrigin and the the condition for secondary memory is met*/
                if(DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY)
                {
                    for(idxLoop = 0; idxLoop < (uint) DFES_numEntries; idxLoop++)
                    {
                        if (IsEntrySecFCM (idxLoop) != FALSE )
                        {
                            idxEvent = DFES_numDFC[idxLoop];
                            if (DFES_AddClrEntry(idxEvent) == 0)
                            {
                                ;/* should not happen Det? */
                            }

                            /* some entries (e.g. self healing) cannot be deleted in DFES
                            * by tester request, mark EventId to record delete intension */
                            Dem_event_m2d[idxLoop] = idxEvent;
                        }
                    }

                    if (DFES_ClearListedDTCOrigin(DEM_ORIGIN_SECONDARY) > 0)
                    {
                        /* modified DFES_ActvClrTsk for FMHOBD
                        because no clear-task available so do own clear-task */
                        Dem_Clear();

                        retVal = DEM_CLEAR_PENDING;
                    }
                }
#else

                /* clear all DFES-entries */
                if (DFES_VisClr(DFES_VIS_CLS_ALL,DFES_VIS_ST_ALL))
                {

                    /* modified DFES_ActvClrTsk for FMHOBD
                    because no clear-task available so do own clear-task */
                    Dem_Clear();

                    retVal = DEM_CLEAR_PENDING;
                }

#endif
            }
            break;
        }

        case DEM_DTC_GROUP_EMISSION_REL_DTCS:
        case DEM_DTC_GROUP_POWERTRAIN_DTCS:
        case DEM_DTC_GROUP_CHASSIS_DTCS:
        case DEM_DTC_GROUP_BODY_DTCS:
        case DEM_DTC_GROUP_NETWORK_COM_DTCS:
        {
            /* clear restricted number of DFES-entries */

            uint dtcGroupMsk;
            uint idxEntry = 0;
            uint idxEvent =0;
            uint statusEntry=0;

            dtcGroupMsk = getDTCGroupMsk(DTC);

            if (DTCFormat == DEM_DTC_FORMAT_OBD)
            {
                /* filter relevant EMISSION_REL entries */
                for(idxEntry = 0; idxEntry < (uint) DFES_numEntries  ; idxEntry++)
                {
                    if (DFES_IsVisible( idxEntry,
                                        DFES_VIS_CLS_OBD,
                                        (DFES_VIS_ST_SERVICE07|DFES_VIS_ST_SERVICE03),
                                        DFES_VIS_FLT_ALL))
                    {
                        idxEvent = DFES_numDFC[idxEntry];

                        /* apply DTCGroup matching */
                        if((dtcGroupMsk & getDTCGroupMskOfEvent(idxEvent)) > 0u )
                        {
                            /* delete that entry */
                            if (DFES_AddClrEntry(idxEvent) == 0)
                            {
                                ;/* should not happen Det? */
                            }
                        }
                    }
                }

            }
            else
            {

                /* filter relevant entries */
                for(idxEntry = 0; idxEntry < (uint) DFES_numEntries  ; idxEntry++)
                {
                    statusEntry = SrvB_GetBitFieldU8(DFES_stEntry[idxEntry]
                                              ,DFES_ST_ENTRY_POS
                                              ,DFES_ST_ENTRY_LEN);
                    if(statusEntry >= DFES_ST_ENTRY_PRIV_HISTORY) /* if entry is active or deleted through self healing */
                    {
                        idxEvent = DFES_numDFC[idxEntry];
                        if((idxEvent > 0u) && (idxEvent < (uint)LAST_INVALID_EVENT))
                        {
                            /* apply DTCGroup matching */
                            if((dtcGroupMsk & getDTCGroupMskOfEvent(idxEvent)) > 0u )
                            {
                                /* delete that entry */
#if (DSM2AUTOSAR_SECFCM_SC > 0)
                                Dem_event_m2d[idxEntry] = (uint16)idxEvent;
#endif
                                if (DFES_AddClrEntry(idxEvent) == 0)
                                {
                                    ;/* should not happen Det? */
                                }
                            }
                        }
                    }
                }
            }

            if (DFES_ClearListedDTCGroup((uint8)dtcGroupMsk) > 0)
            {
                /* modified DFES_ActvClrTsk for FMHOBD
                because no clear-task available so do own clear-task */
                Dem_Clear();

                retVal = DEM_CLEAR_PENDING;
            }

            break;
        }

        default:
        {
            /* clear single DTC/event */
            /* DTCKind is not considered in case of single DTC clear */

            uint event;

            event = getEventOfDTC(DTC, DTCFormat);
            if (event != INVALID_EVENT)
            {
#if (DSM2AUTOSAR_SECFCM_SC > 0)
                uint idxEntry;
                uint idxEntrySecM;

                if (DTCOrigin == DEM_DTC_ORIGIN_PRIMARY_MEMORY)
                {
                    /* exclude secondary memory DTC except for DOBD, independent of whether DTC is already stored in DFES or not */
                    idxEntrySecM = getDFESEntryOfDTC(DTC, DEM_ORIGIN_SECONDARY, 0, (uint8)DTCFormat);
                    if( ((IsEventSecFCM(event) != FALSE ) || (idxEntrySecM != IDX_NOT_VALID)   )
#if (DSM_DOBD_SC > 0)
                            && (!IsEventDOBD(event) )
#endif
                    )
                    {
                        retVal = DEM_CLEAR_WRONG_DTC;
                    }
                    else
                    {
                        idxEntry = getDFESEntryOfDTC(DTC, DEM_ORIGIN_PRIMARY, 0, (uint8)DTCFormat);
                        if (idxEntry != IDX_NOT_VALID)
                        {
                            /* some entries (e.g. self healing) cannot be deleted in DFES
                             * by tester request, mark EventId to record delete intension */
                            Dem_event_m2d[idxEntry] = (uint16)event;
                        }
#if (DSM_DOBD_SC > 0)
                        else
                        {   /* besides primary DTC, DOBD event should be deleted */
                            if (IsEventDOBD(event) && (idxEntrySecM != IDX_NOT_VALID))
                            {
                                Dem_event_m2d[idxEntrySecM] = (uint16)event;
                            }
                        }
#endif
                        if (DFES_ClrEntry(event))
                        {
                            /* modified DFES_ActvClrTsk for FMHOBD
                             because no clear-task available so do own clear-task */
                            Dem_Clear();

                            retVal = DEM_CLEAR_PENDING;
                        }
                    }
                }

                if (DTCOrigin == DEM_DTC_ORIGIN_SECONDARY_MEMORY)
                {
                    /* search all DFES entries storing the event to intercept entries
                     * also with status ERASED - multiple existence is possible
                     * Currently no action to the not in DFES stored DTCs */

                    uint8 findNxtEntry = 0;
                    uint ctLoop;

                    for(ctLoop = 0; (ctLoop < DFES_numEntries); ctLoop++)
                    {
                        idxEntry = getDFESEntryOfDTC (DTC, DEM_ORIGIN_SECONDARY, findNxtEntry, (uint8)DTCFormat);

                        if (idxEntry != IDX_NOT_VALID)
                        {
                            /* some entries (e.g. self healing) cannot be deleted in DFES
                            * by tester request, mark EventId to record delete intension */
                            Dem_event_m2d[idxEntry] = (uint16)event;

                            if (DFES_ClrEntry(event))
                            {
                                /* modified DFES_ActvClrTsk for FMHOBD
                                 because no clear-task available so do own clear-task */
                                Dem_Clear();

                                retVal = DEM_CLEAR_PENDING;
                            }

                            findNxtEntry = (uint8)(idxEntry + 1);
                        }
                        else
                        {
                            break;
                        }
                    }
                    if (ctLoop == 0)
                    {
                        /* no entry in secondary memory found */
                        retVal = DEM_CLEAR_WRONG_DTC;
                    }
                }
#else
                if (DFES_ClrEntry(event))
                {
                    /* modified DFES_ActvClrTsk for FMHOBD
                    because no clear-task available so do own clear-task */
                    Dem_Clear();

                    retVal = DEM_CLEAR_PENDING;
                }
#endif
            }
            else
            {
                retVal = DEM_CLEAR_WRONG_DTC;
            }

            break;
        }
    }
    if(retVal != DEM_CLEAR_PENDING)
    {
        /* there is no pending request, for e.g. request has been rejected by DEM_CLEAR_WRONG_DTC;
         * so reset the pending handling */
        Dem_lstClearReqDTC          = 0x00;
        Dem_lstClearReqDTCFormat    = DEM_DTC_FORMAT_INVALID;
        Dem_lstClearReqDTCOrigin    = DEM_DTC_ORIGIN_INVALID;
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**********************************/
/* Control DTC storage, setting   */
/**********************************/

/**
 ***************************************************************************************************
 * Disable status update of DTCs/events/DFCs for UDS service 0x85. No lock necessary for updation of
 * Dem_disableEventStatusUpdateGroup as long as it is updated only by Dcm (--> Dcm-Dem protocol
 * ensures that no parallel writes happen). However, it should be ensured that no intermediate
 * values are written to avoid problems for the reading actors.
 *
 * Suppress handling at AUTOSAR interface setEventStatus()
 * via Dem_disableEventStatusUpdateGroup
 * TODO unify with DGS disable features.
 *
 * \param   DTCGroup group of DTCs to disable
 * \param   DTCKind
 * \return  Dem_ReturnControlDTCSettingType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnControlDTCSettingType Dem_DisableDTCSetting(
                            Dem_DTCGroupType    DTCGroup,
                            Dem_DTCKindType     DTCKind)
{
    Dem_ReturnControlDTCSettingType retVal;

    retVal = DEM_CONTROL_DTC_SETTING_OK;

    if (isDemDTCGroupType(DTCGroup) == FALSE)
    {
        retVal = DEM_CONTROL_DTC_WRONG_DTCGROUP;
        return retVal;
    }

    if (isDemDTCKindType(DTCKind) == FALSE)
    {
        retVal = DEM_CONTROL_DTC_SETTING_N_OK;
        return retVal;
    }
    /* no sensible use for DTCKind parameter */

    switch (DTCGroup)
    {
        case DEM_DTC_GROUP_ALL_DTCS:
        Dem_disableEventStatusUpdateGroup |= (uint8)DEM_DTC_GROUP_ALL_DTCS_MSK;

        /* DFES supports only global disable instead of group specific.
         * Dem report APIs can support group specific disable, but report is routed to DFES subsequently
         * where DFC disable mechanisms are applied */
        if (DFES_ctlSetting(DFES_CTLSET_DIA_OFF, Dem_disableEventStatusUpdateGroup) == 0u)
        {
            retVal = DEM_CONTROL_DTC_SETTING_N_OK;
        }

        break;

        case DEM_DTC_GROUP_EMISSION_REL_DTCS:
        Dem_disableEventStatusUpdateGroup |= (uint8)DEM_DTC_GROUP_EMISSION_REL_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_POWERTRAIN_DTCS:
        Dem_disableEventStatusUpdateGroup |= (uint8)DEM_DTC_GROUP_POWERTRAIN_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_CHASSIS_DTCS:
        Dem_disableEventStatusUpdateGroup |= (uint8)DEM_DTC_GROUP_CHASSIS_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_BODY_DTCS:
        Dem_disableEventStatusUpdateGroup |= (uint8)DEM_DTC_GROUP_BODY_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_NETWORK_COM_DTCS:
        Dem_disableEventStatusUpdateGroup |= (uint8)DEM_DTC_GROUP_NETWORK_COM_DTCS_MSK;
        break;

        default:
        retVal = DEM_CONTROL_DTC_WRONG_DTCGROUP;
        return retVal;
        break;
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Enable status update of DTC/Events/DFCs for UDS service 0x85. No lock necessary for updation of
 * Dem_disableEventStatusUpdateGroup as long as it is updated only by Dcm (--> Dcm-Dem protocol
 * ensures that no parallel writes happen). However, it should be ensured that no intermediate
 * values are written to avoid problems for the reading actors.
 *
 * \param   DTCGroup group of DTCs to enable
 * \return  Dem_ReturnControlEventUpdateType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Dem_ReturnControlDTCSettingType Dem_EnableDTCSetting (
                            Dem_DTCGroupType    DTCGroup,
                            Dem_DTCKindType     DTCKind)
{
    Dem_ReturnControlDTCSettingType retVal;

/* currently not implemented */
#if(0)
    uint idx;
    uint8 disableDTCGroupOld;

    disableDTCGroupOld = Dem_disableEventStatusUpdateGroup;
#endif

    retVal = DEM_CONTROL_DTC_SETTING_OK;


    if (isDemDTCGroupType(DTCGroup) == FALSE)
    {
        retVal = DEM_CONTROL_DTC_WRONG_DTCGROUP;
        return retVal;
    }

    if (isDemDTCKindType(DTCKind) == FALSE)
    {
        retVal = DEM_CONTROL_DTC_SETTING_N_OK;
        return retVal;
    }
    /* no sensible use for DTCKind parameter */

    switch (DTCGroup)
    {
        case DEM_DTC_GROUP_ALL_DTCS:
        Dem_disableEventStatusUpdateGroup &= (uint8) ~DEM_DTC_GROUP_ALL_DTCS_MSK;

        /* DFES supports only global disable and not group specific */
        if (DFES_ctlSetting(DFES_CTLSET_DIA_ON,Dem_disableEventStatusUpdateGroup) == 0u)
        {
            retVal = DEM_CONTROL_DTC_SETTING_N_OK;
            return retVal;
        }

        break;

        case DEM_DTC_GROUP_EMISSION_REL_DTCS:
        Dem_disableEventStatusUpdateGroup &= (uint8) ~DEM_DTC_GROUP_EMISSION_REL_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_POWERTRAIN_DTCS:
        Dem_disableEventStatusUpdateGroup &= (uint8) ~DEM_DTC_GROUP_POWERTRAIN_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_CHASSIS_DTCS:
        Dem_disableEventStatusUpdateGroup &= (uint8) ~DEM_DTC_GROUP_CHASSIS_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_BODY_DTCS:
        Dem_disableEventStatusUpdateGroup &= (uint8) ~DEM_DTC_GROUP_BODY_DTCS_MSK;
        break;

        case DEM_DTC_GROUP_NETWORK_COM_DTCS:
        Dem_disableEventStatusUpdateGroup &= (uint8) ~DEM_DTC_GROUP_NETWORK_COM_DTCS_MSK;
        break;

        default:
        retVal = DEM_CONTROL_DTC_WRONG_DTCGROUP;
        return retVal;
        break;
    }

/* Disabled currently to save runtime, can be activated when callback for init monitor is implemented */
#if(0)
    /* call xxxInitMonitor for reenabled MFs according Dem spec picture
    Xxx Dem_InitMonitor (Use case 1) but not required by sequence diagram.
    Even if it is required to call xxxInitMonitor here, it causes complications to determine and provide
    the call context to RTE since this API is called by Dcm and hence, we do not know the call context. */
    for(idx = FIRST_VALID_EVENT; idx < LAST_INVALID_EVENT; idx++)
    {
        if(  ((getDTCGroupMskOfEvent(idx) & disableDTCGroupOld) > 0u )
           &&((getDTCGroupMskOfEvent(idx) & Dem_disableEventStatusUpdateGroup) == 0u )
        )
        {
            /* TODO (perhaps) callback InitMonitor */
        }
    }
#endif

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Stop a pending operation, started by Dcm
 *
 * \param
 * \return
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void Dem_DcmCancelOperation(void)
{
    /* DGS cannot stop Dem_ClearDTC() after ActivateTask(OS_DSM_Clear_Task); */

    /* There is no need to cancel Dem_SetDTCFilter(), Dem_SetFreezeFrameRecordFilter()
       because a new request will stop the running one */
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/*********************************************************/
/* statistical data / OBD data / indicator status */
/*********************************************************/

/**
 ***************************************************************************************************
 * Return IUMPR data in service$09-infotype-format
 * Hint: No check for sufficient buffer size is possible due to signature of the AR API.
 * \param
 * \return  Std_ReturnType
 * \retval  *Iumprdata08
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetInfoTypeValue08 (
                            Dcm_OpStatusType OpStatus,
                            uint8* Iumprdata08)
{
    Std_ReturnType retVal;

    /* required for interface compatibility to Dcm, only DCM_INITIAL will appear */
    PARAM_UNUSED(OpStatus);

    retVal = E_NOT_OK;

#if (DEM_ENV_CONFIG == DEM_ENV_CONFIG_DGS)

    /* size check of buffer is disabled by 0xFF */
    if (DIUMPR_GetInfoData(Iumprdata08, 0xFF) == DIUMPR_OK )
    {
        retVal = E_OK;
    }

#endif

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Return IUMPR data in service$09-infotype-format.
 * Hint: No check for sufficient buffer size is possible due to signature of the AR API.
 *
 * \param
 * \return  Std_ReturnType
 * \retval  *Iumprdata0B
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetInfoTypeValue0B (
                            Dcm_OpStatusType OpStatus,
                            uint8* Iumprdata0B)
{
    Std_ReturnType retVal;

    /* required for interface compatibility to Dcm, only DCM_INITIAL will appear */
    PARAM_UNUSED(OpStatus);

    retVal = E_NOT_OK;

#if (DEM_ENV_CONFIG == DEM_ENV_CONFIG_DGS)

    /* size check of buffer is disabled by 0xFF */
    if (DIUMPR_GetInfoData(Iumprdata0B, 0xFF) == DIUMPR_OK )
    {
        retVal = E_OK;
    }

#endif

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Return OBD service $02 freezeframe data content via single PID access.
 * Currently, this interface works only if the freeze frame is configured to be in terms of DIDs.
 * The function simply returns E_NOT_OK if the freeze frame is stored in terms if signals. This is
 * because the DSM/DEM can not derive the supported PID info just with the information about the
 * signal numbers. This needs also the information about the mapping between signal and PID numbers
 * which is private to DiaBas at the moment.
 *
 * \param   PID identifier
 * \param   data element configurated for PID at DCM ECUC
 * \return  Std_ReturnType  E_NOT_OK if provided *BufSize is too small or unsupported configuration,
 *                          else E_OK
 * \retval  *DestBuffer
 * \retval  *BufSize        =0 if PID not found or PID has really size=0
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_ReadDataOfOBDFreezeFrame (
                            uint8   PID,
                            uint8   DataElementIndexOfPID,
                            uint8*  DestBuffer,
                            uint8*  BufSize)
{
#if ((DEM_ENV_CONFIG == DEM_ENV_CONFIG_DGS) && (DFES_CNF_NUM_FRZFR_DID > 0))
    DFES_VisType Dem_DFESvisBuf; /* DFES visibility filter, local to this function */
    Dcm_DIDIndexType_tst idxDid;
    Std_ReturnType retVal;
    uint16 ctBytes;
    uint16 numDid;

    PARAM_UNUSED(DataElementIndexOfPID); /* requires access to DCM ECUC */
    retVal = E_NOT_OK;                   /* Initialization */

    /* check whether support or data PID */
    if (PID % 0x20 == 0u)
    {
        /* support PID */
        if (*BufSize >= 4)
        {
            uint32 suppPid;
            uint8 idxData;

            *BufSize = 4;
            suppPid= Dem_EvalPidSupp(PID);

            /* Copy supported bits to msg buffer of service */
            for(idxData=0; idxData<4u; idxData++ )
            {
                /* Copy data into message buffer bytewise */
                DestBuffer[idxData] = (uint8)((suppPid>>((3u-idxData)*8u)) & 0xFF);
            }
            retVal = E_OK;
        }
        else
        {
            /* buffer too small */
            /* DET ? */
        }
    }
    else
    {
        /* data PID */
        /************/


        /* According to CARB OBD II requirements the Freeze frame data is required in
         * service$02 even for the pending faults. This feature is encapsulated using
         * DSMBAS_PNDRPRTMOD2_SC
         * */


        /* Report Freeze frame data for confirmed faults only in S$02 if DSMBAS_PNDRPRTMOD2_SC == 0
         * Priority will be as follows:
         * Confirmed OBDHigh > Confimred OBDLow
         * */
#if(DSMBAS_PNDRPRTMOD2_SC == 0)


        /* Check Confirmed OBDHIgh */
        DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGH,
                     DFES_VIS_ST_SERVICE03,
                     DFES_VIS_FLT_ALL);


        if (Dem_DFESvisBuf.count == 0u )
        {
            /* Check Confirmed OBDLOW */
            DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_LOW,
                DFES_VIS_ST_SERVICE03,
                DFES_VIS_FLT_ALL);
        }


        /* Report Freeze frame data for Pending faults as well in S$02, if DSMBAS_PNDRPRTMOD2_SC == 1.
         * Priority will be as follows:
         * Pending OBDHighPlus > Confirmed OBDHIgh > Pending OBDHigh > Confirmed OBDLow > Pending OBDLow
         */
#elif (DSMBAS_PNDRPRTMOD2_SC == 1)


        /* search for service $02 entry is identical to Dem_GetDTCOfOBDFreezeFrame() */
        /* request for Srv$02 PID$02 freezeframe zero */
        /* Confirmed OBDHighPlus faults has highest priority */
        DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGHPLUS,
                                        DFES_VIS_ST_SERVICE03,
                                        DFES_VIS_FLT_ALL);

        if (Dem_DFESvisBuf.count == 0u )
        {
           /* Check Pemding OBDHighPlus */
           DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGHPLUS,
                      DFES_VIS_ST_SERVICE07,
                      DFES_VIS_FLT_ALL);
        }

        if (Dem_DFESvisBuf.count == 0u )
        {
           /* Check Confirmed OBDHigh */
           DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGH_ONLY,
                     DFES_VIS_ST_SERVICE03,
                     DFES_VIS_FLT_ALL);
        }

        if (Dem_DFESvisBuf.count == 0u )
        {
           /* Check Pemding OBDHIgh */
           DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGH_ONLY,
                      DFES_VIS_ST_SERVICE07,
                      DFES_VIS_FLT_ALL);
        }

        if (Dem_DFESvisBuf.count == 0u )
        {
            /* Check Confirmed OBDLOW */
            DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_LOW,
                DFES_VIS_ST_SERVICE03,
                DFES_VIS_FLT_ALL);
        }


        if (Dem_DFESvisBuf.count == 0u )
        {
            /* Check Pending OBDLOW */
            DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_LOW,
                DFES_VIS_ST_SERVICE07,
                DFES_VIS_FLT_ALL);
        }

#endif

        if (Dem_DFESvisBuf.count > 0u)
        {
            /* apply chronological order for PID$02 */
            DFES_VisSortHistOld2New(&Dem_DFESvisBuf);

            /* buffer OBD entry instead of always searching again?
               --> I15031 does not either */

            /* map PID to DID number F400 - F4FF are OBDDataIdentifier
            according ISO14229 Table C.1 - dataIdentifier data parameter definitions */
            numDid = 0xF400u + (uint16)PID;

            /* Get length of DID data */
            if(E_OK == Dcm_GetIndexOfDID(numDid, &idxDid))
            {
                uint32 numLngth;

                if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numDid))
                {
                    /* Input buffer is big enough to contain the DID data */
                    if(numLngth <= (*BufSize))
                    {
                        /* return did value */
                        ctBytes =  (uint16) DFES_VisGetFrzFrDidData(&Dem_DFESvisBuf
                                           , numDid
                                           , 0 // first entry in visBuf
                                           , DFES_DIA_LEGAL_FRZFR
                                           , DestBuffer);

                        *BufSize = (uint8)ctBytes;
                        retVal = E_OK;

                        if(ctBytes != numLngth)
                        {
                            /* something fishy, size of the DID differs which should never happen */
                            retVal = E_NOT_OK;
                        }
                    }
                }
            }
        }

    }

    return retVal;
#else
    /* No support for non-DGS environment or signal interface within DGS environment */
    PARAM_UNUSED(PID);
    PARAM_UNUSED(DataElementIndexOfPID);
    *DestBuffer = *DestBuffer;  /* To avoid MISRA warning */
    *BufSize = *BufSize;        /* To avoid MISRA warning */

    return (E_NOT_OK);
#endif
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Return DTC of OBD service $02 freezeframe
 *
 * \param   FrameNumber only 0x00 supported, other values for future functionality
 * \return  Std_ReturnType
 * \retval  *DTC
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetDTCOfOBDFreezeFrame (
                            uint8   FrameNumber,
                            uint32* DTC)
{
    DFES_VisType Dem_DFESvisBuf; /* DFES visibility filter, local to this function */
    Std_ReturnType retVal;

    retVal = E_NOT_OK;

    if (FrameNumber == 0x00)
    {



         /* According to CARB OBD II requirements the Freeze frame data is required in
          * service$02 even for the pending faults. This feature is encapsulated using
          * DSMBAS_PNDRPRTMOD2_SC
          * */


         /* Report Freeze frame data for confirmed faults only in S$02 if DSMBAS_PNDRPRTMOD2_SC == 0
          * Priority will be as follows:
          * Confirmed OBDHigh > Confimred OBDLow
          * */
 #if(DSMBAS_PNDRPRTMOD2_SC == 0)


        /* Check Confirmed OBDHIgh */
        DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGH,
                     DFES_VIS_ST_SERVICE03,
                     DFES_VIS_FLT_ALL);


         if (Dem_DFESvisBuf.count == 0u )
         {
             /* Check Confirmed OBDLOW */
             DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_LOW,
                 DFES_VIS_ST_SERVICE03,
                 DFES_VIS_FLT_ALL);
         }


         /* Report Freeze frame data for Pending faults as well in S$02, if DSMBAS_PNDRPRTMOD2_SC == 1.
          * Priority will be as follows:
          * Pending OBDHighPlus > Confirmed OBDHIgh > Pending OBDHigh > Confirmed OBDLow > Pending OBDLow
          */
 #elif (DSMBAS_PNDRPRTMOD2_SC == 1)

        /* request for Srv$02 PID$02 freezeframe zero */
        /* Confirmed OBDHighPlus faults has highest priority */
        DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGHPLUS,
                                        DFES_VIS_ST_SERVICE03,
                                        DFES_VIS_FLT_ALL);


         if (Dem_DFESvisBuf.count == 0u )
         {
            /* Check Pemding OBDHighPlus */
            DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGHPLUS,
                       DFES_VIS_ST_SERVICE07,
                       DFES_VIS_FLT_ALL);
         }

         if (Dem_DFESvisBuf.count == 0u )
         {
            /* Check Confirmed OBDHigh */
            DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGH_ONLY,
                      DFES_VIS_ST_SERVICE03,
                      DFES_VIS_FLT_ALL);
         }

         if (Dem_DFESvisBuf.count == 0u )
         {
            /* Check Pemding OBDHIgh */
            DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_HIGH_ONLY,
                       DFES_VIS_ST_SERVICE07,
                       DFES_VIS_FLT_ALL);
         }

         if (Dem_DFESvisBuf.count == 0u )
         {
             /* Check Confirmed OBDLOW */
             DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_LOW,
                 DFES_VIS_ST_SERVICE03,
                 DFES_VIS_FLT_ALL);
         }


         if (Dem_DFESvisBuf.count == 0u )
         {
             /* Check Pending OBDLOW */
             DFES_VisSet (&Dem_DFESvisBuf, DFES_VIS_CLS_OBD_LOW,
                 DFES_VIS_ST_SERVICE07,
                 DFES_VIS_FLT_ALL);
         }
#endif

        if (Dem_DFESvisBuf.count > 0u)
        {
            /* apply chronological order for PID$02 */
            DFES_VisSortHistOld2New(&Dem_DFESvisBuf);
            *DTC = getDTCOfEvent(DFES_numDFC[Dem_DFESvisBuf.buffer[0]], (uint8)DEM_DTC_FORMAT_OBD);
            retVal = E_OK;
        }
        else
        {
            retVal = E_NOT_OK; /* meaning no DTC available */
        }
    }
    else
    {
        /* Det?
         * reserved for future functionality */
    }
    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


#if (DEM_ENV_CONFIG == DEM_ENV_CONFIG_DGS)
/**
 ***************************************************************************************************
 * Supply DGS DTR values collected by DSM to Dcm
 *
 * \param   DTR element identifier from Port API option
 * \return  Std_ReturnType
 * \retval  *Testval from DTR
 * \retval  *Minlimit from DTR
 * \retval  *Maxlimit from DTR
 * \retval  *Status from DTR (visible / invisible)

 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType DSM_GetDTRValue (
                            uint16  DTRPortId,
                            uint16* Testval,
                            uint16* Minlimit,
                            uint16* Maxlimit,
                            uint8*  Status)
{
    uint16  int_DsblUpLim; /* calculated disable value of upper limit thresholds */
    uint16  int_DsblLoLim; /* calculated disable value of lower limit thresholds */
    uint16  valUpLim;
    uint16  valLoLim;
    uint16  valTst;
    uint8   valOnlyInit;
    bool    valScalingId;
    Std_ReturnType retVal;

    retVal = E_NOT_OK;

    if (DTRPortId < DTR_numElements)
    {
        /* Begin atomic */
        DSM_LCK_START();

        /* Read complete record under lock */
        valTst     = DTR_valTst[DTRPortId];
        valUpLim   = DTR_valUpLim[DTRPortId];
        valLoLim   = DTR_valLoLim[DTRPortId];

        /* End atomic */
        DSM_LCK_END();

        /* invisibility of DTR is coded as special min/max limits - Return value not required here */
        valScalingId = DTR_SetLimits(  DTRPortId
                                     , &int_DsblUpLim
                                     , &int_DsblLoLim);

        /* If not hidden from tester */
        if(
                ((valLoLim != int_DsblLoLim) || (valUpLim != int_DsblUpLim))
            #if (DSMBAS_CENSUPPDTR_SC > 0)
             && (DTR_IsCenSuppd(DTRPortId) == FALSE)  /* Not centrally suppressed */
            #endif
          )
        {
            /* check if upper lim and low lim is disabled and calculate upper
             * and lower limit value new depending on scaling ID */
            if(valScalingId != FALSE)  /* If signed */
            {
                /* handle a signed value */
                /* Handle the limitation  (UpLim) */
                if (valUpLim == DTR_NO_MAX_SIGNED)
                {
                    valUpLim = 0x7FFFu;
                }

                /* Handle the limitation  (LoLim) */
                if (valLoLim == DTR_NO_MIN_SIGNED)
                {
                    valLoLim = 0x8000u;
                }
            }
            else
            {
                /* valUpLim = ValLoLim = valTst = 0u --> show init values 0 at tester */
                valOnlyInit = (uint8)(valUpLim || valLoLim || valTst);

                /* handle a unsigned value */
                /* Handle the limitation  (UpLim) */
                if ( (valUpLim == DTR_NO_MAX)
                     && ( valOnlyInit != 0u))
                {
                    valUpLim = 0xFFFFu;
                }

                /* Handle the limitation  (LoLim) */
                if (valLoLim == DTR_NO_MIN)
                {
                    valLoLim = 0x0u;
                }
            }

            *Testval    = valTst;
            *Minlimit   = valLoLim;
            *Maxlimit   = valUpLim;

            *Status = 0x00; /* DCM_DTRSTATUS_VISIBLE */
        }
        else
        {
            *Status = 0x01; /* DCM_DTRSTATUS_INVISIBLE */
        }

        retVal = E_OK;
    }
    else
    {
        ; /* Det? */
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif

/**
 ***************************************************************************************************
 * DSM response on event callback
 *
 *  To initialize erased flag, clear the stored entry in Dem_event_m2d as the
 *  same position in DFES_numDFC, in which a new entry is created. preemptive calls
 *
 * \param            event of DSMAUX_EvtType
 * \return           void
 * \retval
 * \retval
 ***************************************************************************************************
 */
#if (DSM2AUTOSAR_SECFCM_SC > 0)
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void DSM2AUTOSAR_ClrEntryM2D ( DSMAUX_EvtType  event )
{
    uint8 idxEntry;

    idxEntry = event.LstEvtIdxFES;

    /* Update Dem_event_m2d[] */
    Dem_event_m2d[idxEntry] = 0;
    /* ==> Dem_event_m2d[idxEntry]!= DFES_numDFC */
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif



#if (DSM2AUTOSAR_MAXEXTDDATARECORD > 0)
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void copyExtendedDataRecord(uint idxEntry, uint8 numRecord, uint8* DestBuffer, uint16* idxBuf)
{
#if (DSM2AUTOSAR_DCMIF_SC == 1)
    uint32 locVal;  /* Variable to hold local copy of TS   */
    uint8 idx;      /* Variable to loop through size of TS */

    /* Pointer to structure DFESObsvr_stExtdData */
    DFESObsvr_stExtdData stExtdData;
    /* Get current value of extended data        */
    DFESObsvr_CopyExtdDataTostExtdData(numRecord,(uint8)idxEntry, &stExtdData);

        switch(numRecord)
        {
#ifdef DEM_FDC10
            case DEM_FDC10:
            {
                /* Copy FDC10 value */
                *DestBuffer = (uint8)stExtdData.fdc10;
                break;
            }
#endif
#ifdef DEM_FDC12
            case DEM_FDC12:
            {
                /* Copy FDC12 value */
                *DestBuffer = (uint8)stExtdData.fdc12;
                break;
            }
#endif
#ifdef DEM_SI30
            case DEM_SI30:
            {
                /* Copy SI30 value */
                *DestBuffer = stExtdData.si30;
                break;
            }
#endif
#ifdef DEM_OCC1
            case DEM_OCC1:
            {
                /* Copy OCC1 value */
                *DestBuffer = stExtdData.occ1;
                break;
            }
#endif
#ifdef DEM_OCC2
            case DEM_OCC2:
            {
                /* Copy OCC2 value */
                *DestBuffer = stExtdData.occ2;
                break;
            }
#endif
#ifdef DEM_OCC3
            case DEM_OCC3:
            {
                /* Copy OCC3 value */
                *DestBuffer = stExtdData.occ3;
                break;
            }
#endif
#ifdef DEM_OCC4
            case DEM_OCC4:
            {
                /* Copy OCC4 value */
                *DestBuffer = stExtdData.occ4;
                break;
            }
#endif
#ifdef DEM_OCC5
            case DEM_OCC5:
            {
                /* Copy OCC5 value */
                *DestBuffer = DFES_GetAgingCtr(idxEntry);
                break;
            }
#endif
#ifdef DEM_OCC6
            case DEM_OCC6:
            {
                /* Copy OCC6 value */
                *DestBuffer = stExtdData.occ6;
                break;
            }
#endif
#ifdef DEM_OCC7
            case DEM_OCC7:
            {
                /* Copy OCC7 value */
                *DestBuffer = stExtdData.occ7;
                break;
            }
#endif
#ifdef DEM_TS20
            case DEM_TS20:
            {
                /* Take local copy of TS20 */
                locVal = stExtdData.ts20;

               for( idx = 0u; idx < DEM_TS20_SIZE; idx++)
                {
                    /* Store value in destination buffer                */
                    DestBuffer[(DEM_TS20_SIZE - (idx+1))] = (uint8)(locVal >> (idx*8));
                }

                break;
            }
#endif
#ifdef DEM_TS21
            case DEM_TS21:
            {
                /* Take local copy of TS21 */
                locVal = stExtdData.ts21;

               for( idx = 0u; idx < DEM_TS21_SIZE; idx++)
                {
                    /* Store value in destination buffer                */
                    DestBuffer[(DEM_TS21_SIZE - (idx+1))] = (uint8)(locVal >> (idx*8));
                }

                break;
            }
#endif
            default:    break;
        }
    /* dummy assignment to get rid of warning */
    *idxBuf = *idxBuf;
#else
#if (DSM2AUTOSAR_SECFCM_SC > 0)
    uint   stEntry;
#endif
    DFES_stEntryType2 stDFESEntry;
    DFES_CopyIntEntryToStEntryType2(idxEntry, &stDFESEntry);

        switch(numRecord)
        {
#ifdef DEM_OVFLIND
            case DEM_OVFLIND:
            {
                Dem_DTCOriginType DTCOrigin = DEM_DTC_ORIGIN_PRIMARY_MEMORY;        /* dummy parameter, initialized to avoid warning */
                boolean OverflowIndication = FALSE;

                Dem_GetEventMemoryOverflow(DTCOrigin, &OverflowIndication);

                DestBuffer[(*idxBuf)] = OverflowIndication ? 0x01 : 0;
                (*idxBuf)++;
                break;
            }
#endif
#ifdef DEM_OCCCTR
            case DEM_OCCCTR:
            {
                DestBuffer[(*idxBuf)] = stDFESEntry.ctFreq;
                (*idxBuf)++;
                break;
            }
#endif
#ifdef DEM_AGINGCTR
            case DEM_AGINGCTR:
            {
#if (DSM2AUTOSAR_SECFCM_SC > 0)
            stEntry = (stDFESEntry.stEntry & 0x0F);
            if ((stEntry == (uint8) DFES_ST_ENTRY_PRIV_HISTORY)
                    &&
                    (stDFESEntry.ctDel == 0)
                    &&
                    (Dem_event_m2d[idxEntry] != DFES_numDFC[idxEntry])  )
            {
                /* in case of self-healing a special value 0xFF is output, independant
                 * of the previous state (before entering "erased") of entry */
                DestBuffer[(*idxBuf)] = 0xFF;
            }
            else
#endif
            {
                DestBuffer[(*idxBuf)] = DFES_GetAgingCtr(idxEntry);
            }
                (*idxBuf)++;
                break;
            }
#endif
            default:    break;
        }
#endif
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
#endif
