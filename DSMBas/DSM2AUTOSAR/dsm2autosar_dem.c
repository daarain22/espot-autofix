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

/* std_type.h has to be included here but this is not the case here because there are supports
   for uint64 datatype which is enabled in common.h hence std_types.h leads to build failure.
   hence the include stratergy has to be changed in case of autosar tools environment */
#include "common.h"                   /* include the standard data types supported by compiler */
#include "dsm2autosar_dem_inf.h"        /* Own interface header */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#ifndef DSM2AUTOSAR_ASWPF_SC
    #error >>>> 'DSM2AUTOSAR_ASWPF_SC' undefined!
#endif

#ifndef DSMBAS_PREFAILDINTDEB_SC
    #error >>>> 'DSMBAS_PREFAILDINTDEB_SC' undefined!
#endif

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#define DEM_START_SEC_VAR_CLEARED_32
#include "Dem_MemMap.h"
uint32              Dem_stEnaCond;                  /* enable condition status                    */
#define DEM_STOP_SEC_VAR_CLEARED_32
#include "Dem_MemMap.h"

/* Variables to handle reports between preinit and init:                                          */
#define DEM_START_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"
uint16              Dem_BswErrorBufferWriteIndex;   /* Write index for pre init buffer            */
uint16              Dem_BswErrorBufferWriteCounter; /* Write access counter                       */
#define DEM_STOP_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"

#define DEM_START_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"
uint8               Dem_stInit;                     /* Initialization state of Dem.               */
#define DEM_STOP_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"

#if(DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE > 0)

#define DEM_START_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"
Dem_EventIdType     Dem_BswErrorBufferId[DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE];      /* Error buffer */
#define DEM_STOP_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"

#define DEM_START_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"
Dem_EventStatusType Dem_BswErrorBufferStatus[DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE];  /* Type buffer  */
#define DEM_STOP_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"

#endif


#define DEM_START_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"
boolean Dem_PTOSt;  /* current PTO state */
#define DEM_STOP_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"

 /*
 ***************************************************************************************************
 * local support functions
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * To convert EventId to DFCType
 *
 * This function is only for internal
 * purpose and not part of Dem interface hence this function should not be exported !
 *
 * \param            Dem_EventIdType
 * \return           DSM_DFCType structure
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
DSM_DFCType eventId2DfcType(Dem_EventIdType eventId)
{
    DSM_DFCType dfc;

    /* Copy into dfc structure */
    dfc.id      = (uint16)(eventId & DFC_INDEX_BIT_MASK);
    dfc.debmode = (uint16)((eventId & DEBOUNCE_METHOD_BIT_MASK) >> 12u);

    return dfc;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * To convert Dem_RatioIdType to DSM_FIdType
 *
 * DGS DIUMPR ratios are configurated at DGS FIDs.
 *
 * \param            Dem_RatioIdType
 * \return           DSM_FIdType structure
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
DSM_FIdType demRatio2DsmFidType(Dem_RatioIdType ratio)
{
    DSM_FIdType dsmFid;

    dsmFid.id = ratio;

    return dsmFid;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/*
 ***************************************************************************************************
 *** AUTOSAR API
 ***************************************************************************************************
 */

/*************************************************************/
/* Interaction with system environment, system control, ECUM */
/*************************************************************/

/**
 ***************************************************************************************************
 * Init before NVRAM available
 *
 * Prepare buffering of BSW reports, init debounce counters.
 * There is no implementation because DGS system and OS environment is in place!
 *
 * \param   void
 * \return  void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void Dem_PreInit(const Dem_ConfigType* ConfigPtr)
{
#if(DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE > 0)
    uint i;     /* Loop counter */
#endif

    /* Dem_ConfigType contains postbuild configuration data if supported */
    PARAM_UNUSED(ConfigPtr);

#if(DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE > 0)
    /* explicit zero init of variables, no lock necessary since the other writer is not active
     * until Pre-init is marked as "completed" by setting Dem_stInit */
    for(i = 0; i < DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE; i++)
    {
        Dem_BswErrorBufferId[i]   = 0;
        Dem_BswErrorBufferStatus[i] = 0;
    }
#endif

    Dem_BswErrorBufferWriteIndex   = 0;
    Dem_BswErrorBufferWriteCounter = 0;

    /* Enable BSW reporting buffer: */
    Dem_stInit = DEM_STINIT_PREINIT;

    /* init debounce counters */
    /* Not done yet, because debouncing needs calibration values which might not be initialized */
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Init after NVRAM available
 *
 * Process buffered BSW reports.
 * There is no implementation because DGS system and OS environment is in place!
 *
 * \param   void
 * \return  void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void Dem_Init(void)
{
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Cyclic processing task
 *
 * There is no implementation because DGS system and OS environment is in place!
 *
 * \param   void
 * \return  void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void Dem_MainFunction(void)
{

}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Shutdown, prepare NVRAM storage
 *
 * Finish all monitoring cycles, accept no further reports.
 * There is no implementation because DGS system and OS environment is in place!
 *
 * \param   void
 * \return  void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void Dem_Shutdown(void)
{
    /* postdrive,predrive handling before shutdown */
    Dem_stInit = DEM_STINIT_STOPPED; /* Disable Dem reporting buffer*/
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/************************************************************/
/* Interface to SW-Components, diagnostic monitorings etc.  */
/************************************************************/


/**
 ***************************************************************************************************
 * Report event status to Dem from SW-C (not via RTE)
 *
 * The BSW reports the event status to DEM using this functions. Debouncing must be processed,
 * results must be buffered until NVRAM available.
 *
 *
 * \param   Event identifier
 * \param   Event status
 * \return
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void Dem_ReportErrorStatus(
                            Dem_EventIdType     EventId,
                            Dem_EventStatusType EventStatus)
{
    switch (Dem_stInit)
    {
        case DEM_STINIT_FULLINIT:
        {
            /* Usual case, Dem is ready. Report event via AR ASW API to DSM: */

            /* process debouncing */
            /* buffering can be skipped if init handling is not splitted by NVRAM,
               as in DGS system */
            (void)Dem_SetEventStatus(EventId, EventStatus);

            break;
        }

        case DEM_STINIT_PREINIT:
        {
#if (0)
/* access to calibration parameters is not possible so no evaluation of disable mechanisms here */
            if(  ((Dem_disableEventStatusUpdateGroup & getDTCGroupMskOfEvent(numDfc)) == 0u )
               &&((DSM_GetDFCDisblSt(numDfc) & (DSM_ST_DFC_DYN_DISBL_MSK|DSM_ST_DFC_STAT_DISBL_MSK)) == 0u )
            )
#endif
            {
                DSM_LCK_START();

#if(DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE > 0)
                /* Report in early initialisation stage. Buffer it: */
                if(Dem_BswErrorBufferWriteIndex < DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE)
                {
                    Dem_BswErrorBufferId[Dem_BswErrorBufferWriteIndex] = EventId;
                    Dem_BswErrorBufferStatus[Dem_BswErrorBufferWriteIndex] = EventStatus;
                    Dem_BswErrorBufferWriteIndex++;
                }
#endif

                /* Increment counter unconditionally to give a hint on the required size of the buffer */
                Dem_BswErrorBufferWriteCounter++;

                DSM_LCK_END();

#if(DSM2AUTOSAR_DEV_ERROR_DETECT)
                /* Report to Det only once at the first buffer overflow and not in every subsequent calls to this API */
                if(Dem_BswErrorBufferWriteCounter == (DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE + 1u))
                {
                    /* Set Det error code to indicate configured buffer size not sufficient. Tracking such an error
                     * is not explicitly mentioned in the Dem spec though. */
                    (void)Det_ReportError(DEM_MODULE_ID, DEM_INSTANCE_ID, DEM_GET_VERSION_INFO, DEM_E_PARAM_CONFIG);
                }
#endif
            }
            break;
        }


        case DEM_STINIT_INIT:
        case DEM_STINIT_STOPPED:
        default:
        {
            /* No reports permitted in this state. Set error code: */
#if(DSM2AUTOSAR_DEV_ERROR_DETECT)
            /* Return value not interesting */
            (void)Det_ReportError(DEM_MODULE_ID, DEM_INSTANCE_ID, DEM_GET_VERSION_INFO, DEM_E_UNINIT);
#endif
            break;
        }
    }
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Report event status to Dem from SW-C via RTE
 *
 * The SW-C reports the event status to Dem using this functions.
 *
 * \param   Dem_EventIdType
 * \param   Latest Event status
 * \return  Std_ReturnType
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_SetEventStatus(
                            Dem_EventIdType     EventId,
                            Dem_EventStatusType EventStatus)
{
    DSM_DFCType     dfc;
    uint            numDFC;
    Std_ReturnType  retVal;

    /* Convert Event id to DFC structure */
    dfc = eventId2DfcType(EventId);
    numDFC = (uint)dfc.id;  /* To increase the access speed. Structure access will take more time */

    /* No lock for reading Dem_disableEventStatusUpdateGroup. Assumption is that the read will be
       atomic and no intermediate values are written to Dem_disableEventStatusUpdateGroup by the
       writers */
    if(
         ((Dem_disableEventStatusUpdateGroup & getDTCGroupMskOfEvent(numDFC)) > 0u)
       ||((DSM_GetDFCDisblSt(numDFC) & (DSM_ST_DFC_DYN_DISBL_MSK|DSM_ST_DFC_STAT_DISBL_MSK)) > 0u)
    )
    {
        /* Return NotOk as per the AR spec. Explicit DSM_GetDFCDisblSt() is necessary because
         * there is no feedback from the low level DSM functions about the DGS disable state */
        retVal = E_NOT_OK;

        if (numDFC < DSM_ctCfgPreDebNoDebMax)
        {
            DSM_ResetDebounce(dfc);
        }
        else if ( (numDFC >= DSM_ctCfgPreDebNoDebMax) && (numDFC < DSM_ctCfgPreDebArCtrBaseClassMax))
        {
            DSM_ArDebResetDebounce(dfc);
        }
        else
        {
            ;
        }
    }
    else if ((numDFC > 0u) && (numDFC < (uint)DSM_ctCfgDFCMax))
    /* Call lower level functions only if the Event id is valid */
    {
        retVal = E_OK;          /* Set return to OK                */
        switch (EventStatus)    /* Switch based on reported result */
        {
            case DEM_EVENT_STATUS_PASSED :
            {
                if(numDFC < DSM_ctCfgPreDebEvntSmMax)    /* Event Ids or DFCs having debouncing */
                {
                    DSM_ResetDebRep(
                                       dfc,
                                       DSM_FAULT_PERCENT_00,
                                       0
                                   );
                }
                else if ((numDFC >= DSM_ctCfgPreDebNoDebMax) && (numDFC < DSM_ctCfgPreDebArCtrBaseClassMax))
                {
                    DSM_ArDebRepCheck(dfc, EventStatus);
                }
                else if(numDFC < DSM_ctCfgDFCMax)
                {
                    /* Make call to lower level NATIVE function and report OK result */
                    DSM_RepCheck (
                                     dfc,
                                     DSM_FAULT_PERCENT_00,
                                     DSM_TST_READY,
                                     DSM_DEBOUNCE_PERCENT_00,
                                     0
                                 );
                }
                else
                {
                    retVal = E_NOT_OK;
                }

                /* explicit delete of prestored freeze frame - Dem465 */
                /* no sensible use for return value, hence not used */
                (void)Dem_ClearPrestoredFreezeFrame(EventId);

                break;
            }

            case DEM_EVENT_STATUS_FAILED :
            {
                if(numDFC < DSM_ctCfgPreDebEvntSmMax)    /* Event Ids or DFCs having debouncing */
                {
                    DSM_ResetDebRep(
                                       dfc,
                                       DSM_FAULT_PERCENT_100,
                                       0
                                   );
                }
                else if ((numDFC >= DSM_ctCfgPreDebNoDebMax) && (numDFC < DSM_ctCfgPreDebArCtrBaseClassMax))
                {
                    DSM_ArDebRepCheck(dfc, EventStatus);
                }
                else if(numDFC < DSM_ctCfgDFCMax)
                {
                    /* Make call to lower level NATIVE function and report FAILED result */
                    DSM_RepCheck (
                                     dfc,
                                     DSM_FAULT_PERCENT_100,
                                     DSM_TST_READY,
                                     DSM_DEBOUNCE_PERCENT_100,
                                     0
                                 );
                }
                else
                {
                    retVal = E_NOT_OK;
                }
                break;
            }

            case DEM_EVENT_STATUS_PREPASSED :
            {
                if(numDFC < DSM_ctCfgPreDebEvntSmMax)    /* Event Ids or DFCs having debouncing */
                {
                    /* Make call to lower level debounce function, return value not useful here */
                    (void)DSM_DebRepCheck (
                                            dfc,
                                            DSM_FAULT_PERCENT_00,
                                            0,
                                            (uint32)DT
                                          );
                }
                else if ((numDFC >= DSM_ctCfgPreDebNoDebMax) && (numDFC < DSM_ctCfgPreDebArCtrBaseClassMax))
                {
                    DSM_ArDebRepCheck(dfc, EventStatus);
                }
                else
                {
                    /* As per Dem spec, PREPASSED is not allowed to be reported by functions which do their own
                     * internal debouncing */
                    retVal = E_NOT_OK;
                }

                break;
            }

            case DEM_EVENT_STATUS_PREFAILED :
            {

                if(numDFC < DSM_ctCfgPreDebEvntSmMax)    /* Event Ids or DFCs having debouncing */
                {
                    /* Make call to lower level debounce function, return value not useful here */
                    (void)DSM_DebRepCheck (
                                            dfc,
                                            DSM_FAULT_PERCENT_100,
                                            0,
                                            (uint32)DT
                                          );
                }
                else if ((numDFC >= DSM_ctCfgPreDebNoDebMax) && (numDFC < DSM_ctCfgPreDebArCtrBaseClassMax))
                {
                    DSM_ArDebRepCheck(dfc, EventStatus);
                }
                else
                {
#if(DSMBAS_PREFAILDINTDEB_SC == 0)
					/* As per Dem spec, PREFAILED is not allowed to be reported by functions which do their own
					 * internal debouncing */
					retVal = E_NOT_OK;
#else
					/* In case DSMBAS_PREFAILDINTDEB_SC ==1, PREFAILED is allowed to be reported by functions
					 * which do their own internal debouncing */
					DSM_RepCheck (
									 dfc,
									 DSM_FAULT_PERCENT_100,
									 DSM_TST_NOT_READY,
									 DSM_DEBOUNCE_PERCENT_50,
									 0
								 );
#endif
                }
                break;
            }

            default:
            {
                /* Not expected but just incase !!! */
                retVal = E_NOT_OK;
                break;
            }
        }
    }
    else
    {
        retVal = E_NOT_OK;     /* If not valid Event Id then Not Ok is reported from here !*/
    }
    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Reset event status in Dem
 *
 * Dem_ResetEventStatus resets DTCStatus.bit0 "TestFailed" of the event and has no influence on
 * "TestNotCompletedThisOperationCycle".
 * Dem_ResetEventStatus resets the debounce counters in case of fault debouncing.
 * Dem_ResetEventStatus returns E_NOT_OK if event has already been tested [since AR403]
 * Dem_ResetEventStatus is not affected by enableConditions or any other disable mechanism.
 *
 * This report API changes DFC_st, DDRC_st, DFES_Order in one locked sequence, no try and rollback.
 *
 * DTCStatus "TestFailed" must be mapped to DFC_st.LDF in order to enable reset!
 *
 * \param   Dem_EventIdType Event identifier
 * \return  Std_ReturnType
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_ResetEventStatus(
                            Dem_EventIdType EventId)

{
    DSM_DFCType    dfc;
    uint16         numDfc;
    Std_ReturnType retVal;
    uint8          locCntIdx;      /* local index to current "active-inhibit-update counter" */

    /* extended bits to clear of DFC_st (do bitwise AND with complement)
     * similar to reset at init handling within DFC_ReInitDfcSerialized*/
      const uint rstMskExtd = (uint) (
              DSM_ST_CHECK_INT_FAULT_MSK    // fault level
            | DSM_ST_CHECK_INT_DA_MSK       // debounce active
            | DSM_ST_CHECK_INT_LDF_MSK      // last deb. fault state
            | DSM_ST_CHECK_INT_MAXFLT_MSK   // max fault state
    ) ;

    /* conditional update inhibit executed - conditionally "active update counter" incremented
     * the value DINH_RUNCNTUPDS encodes "no increment" --> no decrement of "active update counter" */
    locCntIdx = DINH_RUNCNTUPDS;
    /* Convert Event id to DFC structure */
    dfc    = eventId2DfcType(EventId);
    numDfc = dfc.id;

    if (numDfc > 0u)
    {
        DSM_SFCInt_t   stDfc;

        /* single read of DFC_st to ensure consistency outside of lock */
        stDfc = DFC_st[numDfc];

        if( (stDfc & DSM_ST_CHECK_INT_TST_MSK) == 0u)
        {
            DSM_SFCInt_t stDfcLck;
            uint8 dfcDebTyp;
            uint8 idxSuggEntry;   /* Search dfc's entry without lock to speed up search within lock */
            bool  isNxtTrip;      /* Has the dfc done its trip transition                           */
            bool  isScndByDINHMon;/* Has DINH monitoring already scanned the previous DFC_st ?      */


            retVal = E_OK;
            stDfcLck = 0u;/* init value which must not be used (but required because of warning), assign real value under lock! */
            isNxtTrip   = FALSE;
            isScndByDINHMon = FALSE;

            dfcDebTyp = DFC_GetDfcDebType(numDfc);

            /* search for entry before lock */
            idxSuggEntry = DFES_GetOrdEntry(numDfc);

            switch(dfcDebTyp)
            {
                case DSM_DEB_LARGE:
                {
                    DSM_MEAS_LCK_START(DSM2AUTOSAR_DEM_1);
                    /* read again under lock */
                    stDfc    = DFC_st[numDfc];
                    stDfcLck = stDfc;

                    if(  ((stDfcLck & DSM_ST_CHECK_INT_TST_MSK) == 0u)
                       &&((stDfcLck & (rstMskExtd)) > 0)
                    )
                    {
                        /* increment semaphore "active inhibit counter" for consistency protection
                         * from change of inhibit state until finished inhibit update
                         * --> DINH_UdtDFCInh()         */
                        locCntIdx = DINH_InctFidUpds();
                        stDfcLck &= (DSM_SFCInt_t) (~(rstMskExtd));
                        DFC_st[numDfc] = stDfcLck;
                        isNxtTrip   = (bool) DFC_GetStTripTran(numDfc);
                        isScndByDINHMon = (bool) (numDfc <= DINH_numInhSrcScnd);

                        /* DDRC state:
                         *  clear "last fault state" flag,
                         *  clear "Tested debouncing/detection active" flag,
                         *  clear "Tested" flag (which should not be present),
                         *  reset the debounce counter to start value
                         *  multiple cycle debouncing has no effect
                         * */
                        ctPreDeb(numDfc) = DSM_CHECK_DEB_TI_MAX;

                        /* validate suggested entry */
                        idxSuggEntry = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);
                        if (idxSuggEntry != IDX_NOT_VALID)
                        {
                            /* clear LDF in current order */
                            DFES_UpdIntlRes(idxSuggEntry, ((uint16)~((uint16)DFES_ORD_INTL_LDF_MSK)), 0x00);
                        }
                    }
                    DSM_MEAS_LCK_END(DSM2AUTOSAR_DEM_1);
                    break;
                }

                case DSM_DEB_SMALL:
                {
                    DSM_MEAS_LCK_START(DSM2AUTOSAR_DEM_2);
                    /* read again under lock */
                    stDfc    = DFC_st[numDfc];
                    stDfcLck = stDfc;

                    if(  ((stDfcLck & DSM_ST_CHECK_INT_TST_MSK) == 0u)
                       &&((stDfcLck & (rstMskExtd)) > 0)
                    )
                    {
                        /* increment semaphore "active inhibit counter" for consistency protection
                         * from change of inhibit state until finished inhibit update
                         * --> DINH_UdtDFCInh()         */
                        locCntIdx = DINH_InctFidUpds();
                        stDfcLck &= (DSM_SFCInt_t) (~(rstMskExtd));
                        DFC_st[numDfc] = stDfcLck;
                        isNxtTrip   = (bool) DFC_GetStTripTran(numDfc);
                        isScndByDINHMon = (bool) (numDfc <= DINH_numInhSrcScnd);

                        /* DDRC state:
                         *  clear "last fault state" flag,
                         *  clear "Tested debouncing/detection active" flag,
                         *  clear "Tested" flag (which should not be present),
                         *  reset the debounce counter to start value
                         *  multiple cycle debouncing has no effect
                         * */
                        ctPreDebSmall(numDfc) = DSM_CHECK_DEBSM_TI_MAX;

                        /* validate suggested entry */
                        idxSuggEntry = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);
                        if (idxSuggEntry != IDX_NOT_VALID)
                        {
                            /* clear LDF in current order */
                            DFES_UpdIntlRes(idxSuggEntry, ((uint16)~((uint16)DFES_ORD_INTL_LDF_MSK)), 0x00);
                        }
                    }
                    DSM_MEAS_LCK_END(DSM2AUTOSAR_DEM_2);
                    break;
                }

#if (DDRC_CT_ARDEB > 0)
                case DSM_DEB_AUTOSAR:
                {
                    uint16 idxDfcArDeb;

                    idxDfcArDeb  = (numDfc - DSM_ctCfgPreDebNoDebMax);

                    DSM_MEAS_LCK_START(DSM2AUTOSAR_DEM_3);
                    /* read again under lock */
                    stDfc    = DFC_st[numDfc];
                    stDfcLck = stDfc;

                    if(  ((stDfcLck & DSM_ST_CHECK_INT_TST_MSK) == 0u)
                       &&((stDfcLck & (rstMskExtd)) > 0)
                    )
                    {
                        /* increment semaphore "active inhibit counter" for consistency protection
                         * from change of inhibit state until finished inhibit update
                         * --> DINH_UdtDFCInh()         */
                        locCntIdx = DINH_InctFidUpds();
                        stDfcLck &= (DSM_SFCInt_t) (~(rstMskExtd));
                        DFC_st[numDfc] = stDfcLck;
                        isNxtTrip   = (bool) DFC_GetStTripTran(numDfc);
                        isScndByDINHMon = (bool) (numDfc <= DINH_numInhSrcScnd);

                        DDRC_ctArDebLvl[idxDfcArDeb]   = 0;
                        DDRC_stLstRprtEve[idxDfcArDeb] = DEM_EVENT_STATUS_INVALIDREPORT;

                        /* validate suggested entry */
                        idxSuggEntry = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);
                        if (idxSuggEntry != IDX_NOT_VALID)
                        {
                            /* clear LDF in current order */
                            DFES_UpdIntlRes(idxSuggEntry, ((uint16)~((uint16)DFES_ORD_INTL_LDF_MSK)), 0x00);
                        }
                    }
                    DSM_MEAS_LCK_END(DSM2AUTOSAR_DEM_3);
                    break;
                }
#endif

                case DSM_DEB_NATIVE:
                default:
                {
                    DSM_MEAS_LCK_START(DSM2AUTOSAR_DEM_4);
                    /* read again under lock */
                    stDfc    = DFC_st[numDfc];
                    stDfcLck = stDfc;

                    if(  ((stDfcLck & DSM_ST_CHECK_INT_TST_MSK) == 0u)
                       &&((stDfcLck & (rstMskExtd)) > 0)
                    )
                    {
                        /* increment semaphore "active inhibit counter" for consistency protection
                         * from change of inhibit state until finished inhibit update
                         * --> DINH_UdtDFCInh()         */
                        locCntIdx = DINH_InctFidUpds();
                        stDfcLck &= (DSM_SFCInt_t) (~(rstMskExtd));
                        DFC_st[numDfc] = stDfcLck;
                        isNxtTrip   = (bool) DFC_GetStTripTran(numDfc);
                        isScndByDINHMon = (bool) (numDfc <= DINH_numInhSrcScnd);

                        /* validate suggested entry */
                        idxSuggEntry = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);
                        if (idxSuggEntry != IDX_NOT_VALID)
                        {
                            /* clear LDF in current order */
                            DFES_UpdIntlRes(idxSuggEntry, ((uint16)~((uint16)DFES_ORD_INTL_LDF_MSK)), 0x00);
                        }
                    }
                    DSM_MEAS_LCK_END( DSM2AUTOSAR_DEM_4);
                    break;
                }
            }

            DINH_UdtDFCInh((uint16)numDfc, (uint32)stDfc, (uint32)stDfcLck, isScndByDINHMon, isNxtTrip);
            if (locCntIdx < DINH_RUNCNTUPDS)
            {
                /* only called if semaphore was incremented before
                 * (but DINH-UdtDFCInh() gets called unconditionally) */
                DINH_DecFidUpds(locCntIdx);
            }
        }
        else
        {
            retVal = E_NOT_OK;
        }
    }
    else
    {
        retVal = E_NOT_OK;
    }

    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * AR4.1.1: Stops the debounce counter
 *
 * Parameter DebounceResetStatus specifies what to to with the debounce counter.
 * Timebased filter may be stopped using FREEZE. In case of using RESET, the counter will be reset additionally.
 * The TestFailed flag is not changed with calling this interface.
 * DGS DDRC supports only RESET.
 *
 * \param   Dem_EventIdType Event identifier
 * \param   Dem_DebounceResetStatusType DebounceResetStatus
 * \return  Std_ReturnType
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
/* local prototype until we make the IF public via RTE port and RTE datatype for Dem_DebounceResetStatusType */
Std_ReturnType Dem_ResetEventDebounceStatus (Dem_EventIdType EventId, Dem_DebounceResetStatusType DebounceResetStatus);
Std_ReturnType Dem_ResetEventDebounceStatus (Dem_EventIdType EventId, Dem_DebounceResetStatusType DebounceResetStatus)
{
    if (DebounceResetStatus == DEM_DEBOUNCE_STATUS_RESET)
    {
        DSM_DFCType dfc;

        dfc = eventId2DfcType(EventId);

        if (dfc.id < DSM_ctCfgPreDebNoDebMax)
        {
            DSM_ResetDebounce(dfc);
        }
        else if ((dfc.id >= DSM_ctCfgPreDebNoDebMax) && (dfc.id < DSM_ctCfgPreDebArCtrBaseClassMax))
        {
            DSM_ArDebResetDebounce(dfc);
        }
        else
        {
            ; /* nothing to do */
        }
    }
    return E_OK;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * To pre-store freeze frame in Dem
 *
 * This function pre-stores the freeze frame which will be stored in case of error. This
 * function uses the mem flag to indicate that a Freeze frame was sucessfully created
 *
 * \param   Dem_EventIdType Event identifier
 * \return  Std_ReturnType
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_PrestoreFreezeFrame(
                            Dem_EventIdType EventId)
{

    DSM_DFCType    dfc;                /* For DFC structure         */
    uint           numDFC;             /* For DFC internal number   */
    Std_ReturnType retVal;             /* For return value          */

    /* Convert Event id to DFC structure */
    dfc = eventId2DfcType(EventId);

    numDFC = dfc.id;  /* To increase the access speed. Structure has slower access */

    retVal = E_NOT_OK;

    /* Call lower level functions only if the Event id is a valid id */
    if ((numDFC > 0u) && (numDFC < (uint)DSM_ctCfgDFCMax))
    {
        DSM_CreatSusFrzFrm(dfc);   /* Call to lower level Suspected freeze frame function */

        /* If Mem flag is set, then Suspected Freeze frame is created. No lock necessary here
         * since Mem flag is set only by diagnostic reports and report for same event from
         * non-exclusive tasks is not supported */
        if (DFC_GetStMem(numDFC) != 0)
        {
            retVal = E_OK;
        }
    }
    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * To clear prestored freezeframe in Dem
 *
 * The lower level function DSM_DltSusFrzFrm() deletes a prestored freezeframe entry
 * of state DFES_ST_ENTRY_PRIV_ALLOC_FRZ. Otherwise it unlocks the freezeframe
 * overwrite in the order buffer but does not exactly clear the entry. Hence it is not possible
 * to use the mem flag to check a proper clear of the prestored freezeframe.
 *
 *
 * \param   Dem_EventIdType Event identifier
 * \return  Std_ReturnType
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_ClearPrestoredFreezeFrame(
                            Dem_EventIdType EventId)
{
    DSM_DFCType    dfc;               /* For DFC structure         */
    uint           numDFC;            /* For DFC internal number   */
    Std_ReturnType retVal;            /* For return value          */

    /* Convert Event id to DFC structure */
    dfc = eventId2DfcType(EventId);

    numDFC = dfc.id;  /* To increase the access speed. Structure has slower access */

    retVal = E_NOT_OK;

    /* Call lower level functions only if the Event id is a valid id */
    if ((numDFC > 0u) && (numDFC < (uint)DSM_ctCfgDFCMax))
    {
        DSM_DltSusFrzFrm(dfc);    /* Call lower level funciton to delete freeze frame */

        retVal = E_OK;
    }

    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * To set the OperationCycle state in DEM
 *
 * This function will not be supported as operation cycles are handled internally!
 *
 * \param            uint8 OperationCycleId, identifier of operation cycle
 * \param            Dem_OperationCycleStateType CycleState, state of operation cycle
 * \return           Std_ReturnType, E_NOT_OK is returned as there is no funcitonality implemented!
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_SetOperationCycleState(
                            uint8   OperationCycleId,
                            Dem_OperationCycleStateType CycleState)
{
    /* To remove compiler warnings */
    PARAM_UNUSED(OperationCycleId);
    PARAM_UNUSED(CycleState);
    return (E_NOT_OK);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * To set a OperationCycle counter in DEM
 *
 * New cycles are triggered by counter increments.
 * This function will not be supported as operation cycles are handled internally!
 *
 * \param            uint8 OperationCycleId, identifier of operation cycle
 * \param            uint8 CounterValue, increment of counter implies cycle change
 * \return           Std_ReturnType, E_NOT_OK is returned as there is no funcitonality implemented!
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_SetOperationCycleCntValue(
                            uint8 OperationCycleId,
                            uint8 CounterValue)
{
    PARAM_UNUSED(OperationCycleId);
    PARAM_UNUSED(CounterValue);
    return (E_NOT_OK);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * To set the AgingCycle state in DEM
 *
 * Unlike to operation cycles there is no cycle state parameter, each call triggers a new cycle.
 * This function will not be supported as aging cycles are handled internally!
 *
 * \param            uint8 AgingCycleId, identifier of cycle
 * \return           Std_ReturnType, E_NOT_OK is returned as there is no funcitonality implemented!
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_SetAgingCycleState(
                            uint8 AgingCycleId)
{
    PARAM_UNUSED(AgingCycleId);
    return (E_NOT_OK);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * To set a AgingCycle counter in DEM
 *
 * New cycles are triggered by counter increments.
 * This function will not be supported as aging cycles are handled internally!
 *
 * \param            uint8 CounterValue, increment of counter implies cycle change
 * \return           Std_ReturnType, E_NOT_OK is returned as there is no funcitonality implemented!
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_SetAgingCycleCounterValue(
                            uint8 CounterValue)
{
    PARAM_UNUSED(CounterValue);
    return (E_NOT_OK);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * To get event status from Dem
 *
 * This function will return the status of the event.
 * Bit information is according DTCStatus ISO14229:
 *    7 6 5 4 3 2 1 0 (LSB)
 *    | | | | | | | |
 *    | | | | | | | \_  -- testFailed (based on ldf)
 *    | | | | | | \___  -- testFailedThisOperationCycle
 *    | | | | | \_____  -- pendingDTC
 *    | | | | \_______  -- confirmedDTC
 *    | | | \_________  -- testNotCompletedSinceLastClear
 *    | | \___________  -- testFailedSinceLastClear
 *    | \_____________  -- testNotCompletedThisOperationCycle
 *    \_______________  -- WarningIndicatorRequested
 *
 * \param   Dem_EventIdType, Event identifier
 * \return  Std_ReturnType
 * \retval  Dem_EventStatusExtendedType*, status of event
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetEventStatus(
                            Dem_EventIdType                 EventId,
                            Dem_EventStatusExtendedType*    EventStatusExtended)
{

    DSM_DFCType    dfc;               /* For DFC structure                    */
    uint           numDFC;            /* For DFC internal number              */
    Std_ReturnType retVal;            /* For return value                     */

    /* Convert Event id to DFC structure */
    dfc = eventId2DfcType(EventId);
    numDFC = (uint)dfc.id;  /* To increase the access speed. Structure access will reduce speed */

    /* Call lower level functions only if the Event id is a valid id */
    if ((numDFC > 0u) && (numDFC < (uint)DSM_ctCfgDFCMax))
    {
        retVal = E_OK;

        *EventStatusExtended = getDTCStatusOfEvent(numDFC);
    }
    else
    {
        retVal = E_NOT_OK;
    }
    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * To check the test failed status of event in Dem
 *
 *
 * \param   Dem_EventIdType, Event identifier
 * \return  Std_ReturnType
 * \retval  boolean*, EventFailed
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetEventFailed(
                            Dem_EventIdType EventId,
                            boolean*        EventFailed)
{
    Std_ReturnType retVal;
    Dem_EventStatusExtendedType eventSt;

    retVal = Dem_GetEventStatus(EventId, &eventSt);

    if (retVal == E_OK)
    {
        *EventFailed = (boolean)((eventSt & DEM_STEVENT_TF_MSK) > 0u);
    }

    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * To check the testCompleted for event in Dem
 *
 * This function will indicate whether a test has completed for the event in this cycle
 *
 * \param   Dem_EventIdType, Event identifier
 * \return  Std_ReturnType
 * \retval  boolean*, EventTested
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetEventTested(
                            Dem_EventIdType EventId,
                            boolean*        EventTested)
{
    Std_ReturnType retVal;
    Dem_EventStatusExtendedType eventSt;

    retVal = Dem_GetEventStatus(EventId, &eventSt);

    if (retVal == E_OK)
    {
        *EventTested = (boolean)((eventSt & DEM_STEVENT_TNCTMC_MSK) == 0u);
    }

    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * To get the DTC of the event from Dem
 *
 * This function for a given event will return the respective DTC.
 * Dem_DTCType is an internal datatype representing uint32 from AUTOSAR specification.
 *
 * \param   Dem_EventIdType, Event identifier
 * \param   Dem_DTCKindType,
 * \return  Std_ReturnType
 * \retval  Dem_DTCType*, DTCOfEvent
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetDTCOfEvent(
                            Dem_EventIdType  EventId,
                            Dem_DTCFormatType  DTCFormat,
                            uint32*     DTCOfEvent)
{
    DSM_DFCType    dfc;             /* For DFC structure         */
    uint           numDFC;          /* For DFC internal number   */
    Std_ReturnType retVal;          /* For return value          */


    /* Convert Event id to DFC structure */
    dfc = eventId2DfcType(EventId);

    numDFC = (uint)dfc.id;  /* To increase the access speed. Structure access will reduce speed */

    retVal = E_OK;

    /* Call lower level functions only if the Event id is a valid id */
    if ((numDFC > 0u) && (numDFC < (uint)DSM_ctCfgDFCMax))
    {
        *DTCOfEvent = getDTCOfEvent(numDFC, (uint8)DTCFormat);
    }
    else
    {
        /* TODO return E_NO_DTC_AVAILABLE as value of Std_ReturnType (add to RTE configuration ?)*/
        /* MISRA RULE 10.1 VIOLATION: E_NO_DTC_AVAILABLE should be part of enum Std_ReturnType */
        retVal = E_NO_DTC_AVAILABLE;
    }

    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/**
 ***************************************************************************************************
 * Report enable condition, which can filter event reports.
 *
 * only supported for mapping to the DSM disable mask
 *
 * \param   EnableConditionID, identifier of enable condition
 * \param   boolean, condition fulfill status
 * \return  Std_ReturnType
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_SetEnableCondition(
                            uint8   EnableConditionID,
                            boolean ConditionFulfilled)
{
    Std_ReturnType retVal = E_OK;
#if (DSM2AUTOSAR_ASWPF_SC == 1)
    if (EnableConditionID < DEM_ENABLECOND_CONF_MAX)
    {
        if (ConditionFulfilled != FALSE)
        {
            /* Begin atomic */
            DSM_LCK_START();

            /* set the corresponding bit to the enable condition ID. The lock is used to serialize
             * the writing actors. If the below SrvB function does not write any intermediate values
             * to Dem_stEnaCond, then reading actors can live without lock. Otherwise, even the readers
             * need to use a lock for their access */
            SrvB_SetBit(Dem_stEnaCond, EnableConditionID);

            /* End atomic */
            DSM_LCK_END();
        }
        else
        {
            /* Begin atomic */
            DSM_LCK_START();

            /* set the corresponding bit to the enable condition ID. The lock is used to serialize
             * the writing actors. If the below SrvB function does not write any intermediate values
             * to Dem_stEnaCond, then reading actors can live without lock. Otherwise, even the readers
             * need to use a lock for their access */
            SrvB_ClrBit(Dem_stEnaCond, EnableConditionID);

            /* End atomic */
            DSM_LCK_END();
        }
    }
    else
#else
        /* no support for enable condition interface */
        PARAM_UNUSED(EnableConditionID);
        PARAM_UNUSED(ConditionFulfilled);
#endif
    {
        retVal = E_NOT_OK;
    }
    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Report storage condition to control event storage.
 *
 * not yet supported
 *
 * \param   StorageConditionID, identifier of storage condition
 * \param   boolean, condition fulfill status
 * \return  Std_ReturnType
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_SetStorageCondition(
                            uint8   StorageConditionID,
                            boolean ConditionFulfilled)
{
    PARAM_UNUSED(StorageConditionID);
    PARAM_UNUSED(ConditionFulfilled);

    return (E_NOT_OK);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Return level of debouncing as FaultDetectionCounter for event
 *
 * The internal resolution of debouncing must be scaled to -128 till 127 according ISO 14229
 *  >0 means in fault debouncing, 127 (0x7F) means debounced fault
 *  =0 means no debouncing active
 *  <0 means heal debounce active, -128 (0x80) is debounced OK
 * For events/dfcs without central debouncing an intermediate value is emulated.
 *
 * \param   Dem_EventIdType
 * \return  Std_ReturnType
 * \retval  sint8*, FaultDetectionCounter representing debouncing status
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetFaultDetectionCounter(
                            Dem_EventIdType EventId,
                            sint8*          FaultDetectionCounter
)
{
    Std_ReturnType  retVal;
    DSM_DFCType     dfc;
    uint            numDFC;

    dfc = eventId2DfcType(EventId);
    numDFC = (uint)dfc.id;

    if ((numDFC > 0u) && (numDFC < (uint)DSM_ctCfgDFCMax))
    {
        retVal = E_OK;
        *FaultDetectionCounter = DSM_GetDebFaultDetCnt(dfc);
    }
    else
    {
        retVal = E_NOT_OK;
    }
    return (retVal);
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * To get indicator status from Dem
 *
 * Currently DSM2AUTOSAR and DFES are fixed to MIL and SVS indicators.
 *
 * \param   uint8, IndicatorId
 * \return  Std_ReturnType
 * \retval  uint8*, IndicatorStatus
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_GetIndicatorStatus(
                            uint8   IndicatorId,
                            Dem_IndicatorStatusType*  IndicatorStatus)
{
    Std_ReturnType retVal;
    uint    indSt;

    retVal = E_NOT_OK;

    if (DFES_stOutstate != FALSE)
    {
        /* Read DFES_stErrLamp only if it is valid as indicated by DFES_stOutstate.
           Read directly assuming single read will be atomic and no intermediate values are written
           to DFES_stErrLamp inside DFES */
        indSt = DFES_stErrLamp;

        if (IndicatorId == DEM_INDICATOR_ID_MIL)
        {
             if ((indSt & (DFES_ST_LAMP_OUT_MIL|DFES_ST_LAMP_OUT_MIL_BLINK)) ==
                          (DFES_ST_LAMP_OUT_MIL|DFES_ST_LAMP_OUT_MIL_BLINK))
             {
                *IndicatorStatus = DEM_INDICATOR_BLINK_CONT;
             }
             else if ((indSt & DFES_ST_LAMP_OUT_MIL) > 0u)
             {
                *IndicatorStatus = DEM_INDICATOR_CONTINUOUS;
             }
             else if ((indSt & DFES_ST_LAMP_OUT_MIL_BLINK) > 0u)
             {
                *IndicatorStatus = DEM_INDICATOR_BLINKING;
             }
             else
             {
                *IndicatorStatus = DEM_INDICATOR_OFF;
             }
             retVal = E_OK;
        }
        else if (IndicatorId == DEM_INDICATOR_ID_SVS)
        {
             if ((indSt & (DFES_ST_LAMP_OUT_SVS|DFES_ST_LAMP_OUT_SVS_BLINK)) ==
                          (DFES_ST_LAMP_OUT_SVS|DFES_ST_LAMP_OUT_SVS_BLINK))
             {
                *IndicatorStatus = DEM_INDICATOR_BLINK_CONT;
             }
             else if ((indSt & DFES_ST_LAMP_OUT_SVS) > 0u)
             {
                *IndicatorStatus = DEM_INDICATOR_CONTINUOUS;
             }
             else if ((indSt & DFES_ST_LAMP_OUT_SVS_BLINK) > 0u)
             {
                *IndicatorStatus = DEM_INDICATOR_BLINKING;
             }
             else
             {
                *IndicatorStatus = DEM_INDICATOR_OFF;
             }
             retVal = E_OK;
        }
        else
        {
            /* Init value of retVal takes care of returning E_NOT_OK */
            /* Det? */
        }
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


/************************************************************/
/* OBD specific interfaces  */
/************************************************************/


/**
 ***************************************************************************************************
 * To set PID41 disabled
 *
 * Mapped to DSM_SetDFCFinal().
 *
 * \param   Dem_EventIdType, EventId
 * \return  Std_ReturnType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_SetEventDisabled(
                            Dem_EventIdType EventId)
{
    Std_ReturnType retVal;
    DSM_DFCType dfc;
    uint numDFC;

    retVal = E_NOT_OK;

    dfc = eventId2DfcType(EventId);
    numDFC = (uint)dfc.id;

    if ((numDFC > 0u) && (numDFC < (uint)DSM_ctCfgDFCMax))
    {
        /* No lock necessary here since the function DSM_SetDFCFinal() updates the final flag under
           its own lock */
        DSM_SetDFCFinal(dfc);
        retVal = E_OK;
    }

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * To set numerator complete
 *
 * Mapped to DIUMPR_RlsNum().
 *
 * \param   Dem_RatioIdType, RatioID
 * \return  Std_ReturnType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_RepIUMPRFaultDetect(
                            Dem_RatioIdType RatioID)
{
    Std_ReturnType retVal;

    retVal = E_OK;

    /* IUMPR_SY = 0 and FId-IUMPR configuration is checked inside DSM */
    DIUMPR_RlsNum(demRatio2DsmFidType(RatioID));

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * To lock denominator
 *
 * Mapped to DIUMPR_LckDenPhy().
 *
 * \param   Dem_RatioIdType, RatioID
 * \return  Std_ReturnType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_RepIUMPRDenLock(
                            Dem_RatioIdType RatioID)
{
    Std_ReturnType retVal;

    retVal = E_OK;

    /* IUMPR_SY = 0 and FId-IUMPR configuration is checked inside DSM */
    DIUMPR_LckDenPhy(demRatio2DsmFidType(RatioID));

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * To lock denominator
 *
 * Mapped to DIUMPR_RlsDenPhy().
 *
 * \param   Dem_RatioIdType, RatioID
 * \return  Std_ReturnType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_RepIUMPRDenRelease(
                            Dem_RatioIdType RatioID)
{
    Std_ReturnType retVal;

    retVal = E_OK;

    /* IUMPR_SY = 0 and FId-IUMPR configuration is checked inside DSM */
    DIUMPR_RlsDenPhy(demRatio2DsmFidType(RatioID));

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * To set status for PTO
 *
 * Variable Dem_PTOSt can be used for DSM_GetPTOActv() in DSM_Conf.
 *
 * \param   boolean, PtoStatus
 * \return  Std_ReturnType
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
Std_ReturnType Dem_SetPtoStatus(
                            boolean PtoStatus)
{
    Std_ReturnType retVal;

    retVal = E_OK;

    /* No lock necessary, assuming atomic write operation */
    Dem_PTOSt = PtoStatus;

    return retVal;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"
/**
 ***************************************************************************************************
 * Initialize the variable Dem_stEnaCond
 *
 *
 * \param   void
 * \return  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void DSM2AUTOSAR_Proc_Ini(void)
{
#if(DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE > 0)
    uint16 readIndex;                   /* Index to read buffer     */
#endif

#if (DSM2AUTOSAR_ASWPF_SC == 1)
    /* Begin atomic */
    DSM_LCK_START();

    Dem_stEnaCond = 0;

    /* End atomic */
    DSM_LCK_END();
#endif


    /* process BSW reporting buffer */
    Dem_stInit = DEM_STINIT_FULLINIT;   /* Disable buffering        */

#if(DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE > 0)
    readIndex = 0;
    while((Dem_BswErrorBufferWriteIndex > readIndex) &&
          (readIndex < DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE))
    {
        Dem_EventIdType     EventId;
        Dem_EventStatusType EventStatus;

        /* Read one element: */
        EventId     = Dem_BswErrorBufferId[readIndex];
        EventStatus = Dem_BswErrorBufferStatus[readIndex];
        /* Report element: */
        Dem_ReportErrorStatus(EventId, EventStatus);

        readIndex++;
    }
#endif
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Initialize the variable Dem_stEnaCond
 *
 *
 * \param   void
 * \return  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void DSM2AUTOSAR_ReInit(void)
{
#if (DSM2AUTOSAR_ASWPF_SC == 1)
    /* Begin atomic */
    DSM_LCK_START();

    Dem_stEnaCond = 0;

    /* End atomic */
    DSM_LCK_END();

#endif
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Dummy runnable to enable make completion when the RTE is enabled.
 *
 * Note: Older versions of RTE appended the prefix Dem_ automatically and hence, the runnable name
 * is with double prefix.
 *
 * \param   void
 * \return  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
FUNC(void, DEM_CODE) Dem_Dem_Mainfunction_1000ms(void);
FUNC(void, DEM_CODE) Dem_Dem_Mainfunction_1000ms(void)
{
    ;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Dummy runnable to enable make completion when the RTE is enabled.
 *
 * Note: Older versions of RTE appended the prefix Dem_ automatically and hence, the runnable name
 * is with double prefix.
 *
 * \param   void
 * \return  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
FUNC(void, DEM_CODE) Dem_Dem_RteDummyForDgsSchedule_DSMAUX_Init(void);
FUNC(void, DEM_CODE) Dem_Dem_RteDummyForDgsSchedule_DSMAUX_Init(void)
{
    ;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Dummy runnable to enable make completion when the RTE is enabled.
 *
 * \param   void
 * \return  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
FUNC(void, DEM_CODE) Dem_Mainfunction_1000ms(void);
FUNC(void, DEM_CODE) Dem_Mainfunction_1000ms(void)
{
    ;
}
#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

/**
 ***************************************************************************************************
 * Dummy runnable to enable make completion when the RTE is enabled.
 *
 * \param   void
 * \return  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
FUNC(void, DEM_CODE) Dem_RteDummyForDgsSchedule_DSMAUX_Init(void);
FUNC(void, DEM_CODE) Dem_RteDummyForDgsSchedule_DSMAUX_Init(void)
{
    ;
}

#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"


