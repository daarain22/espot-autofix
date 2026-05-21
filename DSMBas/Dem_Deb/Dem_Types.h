/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dem$
* $Class_____:H$
* $Name______:Dem_Types$
* $Variant___:AR40.8.0.0$
* $Revision__:14$
**********************************************************************************************************************
</BASDKey>*/


#ifndef DEM_TYPES_H
#define DEM_TYPES_H


#include "Std_Types.h"
#include "Dem_Cfg.h"
#include "Dem_Cfg_Main.h"
#include "Rte_Dem_Type.h"
#include "rba_BswSrv.h"
#include "dem_types_share.h"


/* component specific extension to the Std_ReturnType */
#define DEM_E_NO_DTC_AVAILABLE      2
#ifndef E_NO_DTC_AVAILABLE
#define E_NO_DTC_AVAILABLE      DEM_E_NO_DTC_AVAILABLE
#endif

#if (E_NO_DTC_AVAILABLE != DEM_E_NO_DTC_AVAILABLE)
#error E_NO_DTC_AVAILABLE not defined correctly
#endif


typedef uint8  Dem_NodeIdType;
typedef uint8 Dem_DTCGroupIdType;
typedef uint16 Dem_DtcIdType;


typedef struct
{
	boolean debouncerAlternativeParameters;
	boolean dtcAlternativeParameters;
} Dem_ConfigType;


/* internal definitions: implementation */

#define DEM_INLINE LOCAL_INLINE
#define DEM_UNUSED_PARAM(P)   ((void)(P))

/* mapping of memset and memcpy */
#define DEM_MEMCPY(dest, src, num)   rba_BswSrv_MemCopy((dest), (src), (sint32)(num))
#define DEM_MEMSET(ptr, value,num)   rba_BswSrv_MemSet((ptr), (value), (sint32)(num))


typedef  uint8_least  Dem_boolean_least;




/*** autosar serviceIDs ***/
#define DEM_DET_APIID_PREINIT                                   0x01
#define DEM_DET_APIID_INIT                                      0x02
#define DEM_DET_APIID_SHUTDOWN                                  0x03
#define DEM_DET_APIID_SETEVENTSTATUS                            0x04
#define DEM_DET_APIID_PRESTOREFREEZEFRAME                       0x06
#define DEM_DET_APIID_GETFAULTDETECTIONCOUNTER                  0x3E
#define DEM_DET_APIID_REPORTERRORSTATUS	                        0x0F
#define DEM_DET_APIID_SETSTORAGECONDITION                       0x38
#define DEM_DET_APIID_SETENABLECONDITION                        0x39
#define DEM_DET_APIID_GETFREEZEFRAMEDATABYRECORD                0x1C
#define DEM_DET_APIID_GETFREEZEFRAMEDATABYDTC                   0x1D
#define DEM_DET_APIID_GETSIZEOFFREEZEFRAMEBYDTC                 0x1F
#define DEM_DET_APIID_GETEXTENDEDDATARECORDBYDTC                0x20
#define DEM_DET_APIID_GETSIZEOFEXTENDEDDATARECORDBYDTC          0x21
#define DEM_DET_APIID_CLEARDTC                                  0x22
#define DEM_DET_APIID_GETEVENTEXTENDEDDATARECORD                0x30
#define DEM_DET_APIID_GETEVENTFREEZEFRAMEDATA                   0x31
#define DEM_DET_APIID_GETNEXTFILTEREDDTCANDFDC                  0x3b
#define DEM_DET_APIID_GETDTCBYOCCURRENCETIME                    0x19
#define DEM_DET_APIID_GETEVENTMEMORYOVERFLOW                    0x32

/*** internal ids 0xA0 - 0xFF ***/
#define DEM_DET_APIID_DEBCALLFILTER                             0xA0
#define DEM_DET_APIID_DEBMAINFUNCTION                           0xA1
#define DEM_DET_APIID_ENVDARETRIEVE                             0xA2
#define DEM_DET_APIID_ENVGETSIZEOFEDR                           0xA3
#define DEM_DET_APIID_ENVGETSIZEOFED                            0xA4
#define DEM_DET_APIID_ENVRETRIEVEEDR                            0xA5
#define DEM_DET_APIID_ENVRETRIEVEFF                             0xA6
#define DEM_DET_APIID_ENVDACAPTURE                              0xA7
#define DEM_DET_APIID_ENVDASKIP                                 0xA8
#define DEM_DET_APIID_ENVDAUPDATE                               0xA9
#define DEM_DET_APIID_ENVEDCOPYRAW                              0xAA
#define DEM_DET_APIID_ENVCAPTUREED                              0xAB
#define DEM_DET_APIID_ENVCAPTUREFF                              0xAC
#define DEM_DET_APIID_ENVCOPYRAWFF                              0xAD
#define DEM_DET_APIID_ENVFFCOPYRAW                              0xAE
#define DEM_DET_APIID_ENVUPDATERAWED                            0xAF
#define DEM_DET_APIID_EVTSRESTOREFAILUREFROMPREVIOUSIC          0xB0
#define DEM_DET_APIID_EVMEMERASEEVENTMEMORY                     0xB1
#define DEM_DET_APIID_EVMEMCLEAREVENTMEMORYLOCATION             0xB2
#define DEM_DET_APIID_EVMEMCLEARALLDTCS                         0xB3
#define DEM_DET_APIID_EVMEMCLEARSINGLEDTC                       0xB4
#define DEM_DET_APIID_EVMEMSETEVENTFAILED                       0xB5
#define DEM_DET_APIID_EVMEMGETEVENTMEMORYLOCIDOFEVENT           0xB6
#define DEM_DET_APIID_EVMEMSETEVENTPASSED                       0xB7
#define DEM_DET_APIID_EVMEMSTARTOPERATIONCYCLE                  0xB8
#define DEM_DET_APIID_EVMEMSTARTAGINGCYCLE                      0xB9
#define DEM_DET_APIID_EVMEMGETEVENTMEMORYSTATUSOFDTC            0xBA
#define DEM_DET_APIID_EVMEMGETNVMIDFROMLOCID                    0xBB
#define DEM_DET_APIID_EVMEMNVMREADEVENTMEMORYINIT               0xBC
#define DEM_DET_APIID_EVENTIDLISTITERATOR                       0xBD
#define DEM_DET_APIID_EVMEMCOPYTOMIRRORMEMORY                   0xBE
#define DEM_DET_APIID_EVMEMCLEARSHADOWMEMORY                    0xBF
#define DEM_DET_APIID_EVMEMGETSHADOWMEMORYLOCIDOFDTC            0xC0
#define DEM_DET_APIID_EVMEMGETEVENTMEMORYSTATUSOFEVENT          0xC1
#define DEM_DET_APIID_DEM_EVMEMGETEVENTMEMID                    0xC2
/* FC_VariationPoint_START */
#define DEM_DET_APIID_OBDENVCAPTUREFF                           0xC3
#define DEM_DET_APIID_OBDENVFFCOPYRAW                           0xC4
/* FC_VariationPoint_END */
#define DEM_DET_APIID_DTCGROUPIDIDLISTITERATOR                  0xC5
#define DEM_DET_APIID_EVENTDEPENDENCY                           0xC6
/* FC_VariationPoint_START */
#define DEM_DET_APIID_BFM                                       0xC7
#define DEM_DET_APIID_BFM_BUFFER                                0xC8
#define DEM_DET_APIID_BFM_RECORD                                0xC9
/* FC_VariationPoint_END */
#define DEM_DET_APIID_DISTMEMORY                                0xCA
#define DEM_DET_APIID_ENVGETINDEXFROMFFRECNUM                   0xCB
#define DEM_DET_APIID_ENVGETFFRECNUMFROMINDEX                   0xCC
#define DEM_DET_APIID_ENVGETINDEXOFCONFFFREC                    0xCD
#define DEM_DET_APIID_GETHISTORYSTATUS                          0xCE
#define DEM_DET_APIID_SERIALIZATION                             0xCF
#define DEM_DET_APIID_EVMEMSETEVENTUNROBUST                     0xD0


#define DEM_E_PARAM_CONFIG    0x10
#define DEM_E_PARAM_ADDRESS   0x11
#define DEM_E_PARAM_DATA      0x12
#define DEM_E_PARAM_LENGTH    0x13
#define DEM_E_UNINIT          0x20
#define DEM_E_NODATAAVAILABLE 0x30
#define DEM_E_WRONG_CONDITION 0x40
#define DEM_E_INTERNAL        0x50
#define DEM_E_OUTOFTIME       0x60


#if (DEM_CFG_BUILDTARGET == DEM_CFG_BUILDTARGET_DEMTESTSUITE)
	#include "rba_SimCUnit.h"
	#include "DemTest_Det.h"
	#define DEM_DET(APIID,ERRORID)   do { assertTrue(DemTestDET::isDetExpected());  DemTestDET::resetDetExpected(); } while (0)
#else
	#if (DEM_CFG_DEVERRORDETECT == DEM_CFG_DEVERRORDETECT_ON)
	#include "Det.h"
	#define DEM_DET(APIID,ERRORID)   Det_ReportError(DEM_MODULE_ID,DEM_INSTANCE_ID,APIID,ERRORID)
	#else
	#define DEM_DET(APIID,ERRORID)   do { } while(0)
	#endif
#endif

#ifdef QAC
	#define DEM_ASSERT(C,APIID,ERRORID)  (void)(C)
#elif (DEM_CFG_BUILDTARGET == DEM_CFG_BUILDTARGET_DEMTESTSUITE)
	#include "rba_SimCUnit.h"
	#define DEM_ASSERT(C,APIID,ERRORID)  assertTrue(C)
#else
	#define DEM_ASSERT(C,APIID,ERRORID)  do { if (!(C)) { DEM_DET(APIID,ERRORID); } } while(0)
#endif

typedef uint8 Dem_ReturnControlDTCSettingType;
#define DEM_CONTROL_DTC_SETTING_OK		0x00
#define DEM_CONTROL_DTC_SETTING_N_OK	0x01
#define DEM_CONTROL_DTC_WRONG_DTCGROUP	0x02


/*
 * Identifier of a Event IndicatorDeActivation Trigger
 */
#define  DEM_DEACTIVATION_BEHAVIOUR_NOT_SUPPORTED       0x00
#define  DEM_DEACTIVATION_TRIGGER_TEST_FAILED           0x01
#define  DEM_DEACTIVATION_TRIGGER_TEST_FAILED_TOC       0x02
#define  DEM_DEACTIVATION_TRIGGER_CONFIRMED    	        0x03

/**
 * @ingroup DEM_H
 *
 * This type specifies what to do on resetting of the debounce status.
 * @ref Dem_ResetEventDebounceStatus.
 * Possible values are:\n
 * \n
 * DEM_DEBOUNCE_STATUS_FREEZE \n
 * DEM_DEBOUNCE_STATUS_RESET
 */

#ifndef DEM_EVENT_STATUS_INACTIVE
#define  DEM_EVENT_STATUS_INACTIVE        0x50
#endif


#if (0) // Rte_Dem_Type.h provides those at DGS
/**
 * @ingroup DEM_H
 *
 * This enum is used to define the location of the events. The definition and use of the different memory types is OEM-specific.\n
 * \n
 * DEM_DTC_ORIGIN_PRIMARY_MEMORY\n
 * DEM_DTC_ORIGIN_MIRROR_MEMORY\n
 * DEM_DTC_ORIGIN_PERMANENT_MEMORY\n
 * DEM_DTC_ORIGIN_SECONDARY_MEMORY
 */
#define DEM_DTC_ORIGIN_PRIMARY_MEMORY          0x01
#define DEM_DTC_ORIGIN_MIRROR_MEMORY           0x02
#define DEM_DTC_ORIGIN_PERMANENT_MEMORY        0x03
#define DEM_DTC_ORIGIN_SECONDARY_MEMORY        0x04
#endif


/**
 * @ingroup DEM_H
 *
 * Used to return the status of @ref Dem_GetExtendedDataRecordByDTC.\n
 * \n
 * DEM_RECORD_OK\n
 * DEM_RECORD_WRONG_DTC\n
 * DEM_RECORD_WRONG_DTCORIGIN\n
 * DEM_RECORD_WRONG_DTCKIND\n
 * DEM_RECORD_WRONG_NUMBER\n
 * DEM_RECORD_WRONG_BUFFERSIZE\n
 * DEM_RECORD_PENDING
 */
typedef uint8 Dem_ReturnGetExtendedDataRecordByDTCType;
#define DEM_RECORD_OK                            0x00
#define DEM_RECORD_WRONG_DTC                     0x01
#define DEM_RECORD_WRONG_DTCORIGIN               0x02
#define DEM_RECORD_WRONG_DTCKIND                 0x03
#define DEM_RECORD_WRONG_NUMBER                  0x04
#define DEM_RECORD_WRONG_BUFFERSIZE              0x05
#define DEM_RECORD_PENDING                       0x06


/**
 * @ingroup DEM_H
 *
 * Used to return the status of Used to return the status of @ref Dem_GetSizeOfExtendedDataRecordByDTC.\n
 * \n
 * DEM_GET_SIZEOFEDRBYDTC_OK\n
 * DEM_GET_SIZEOFEDRBYDTC_W_DTC\n
 * DEM_GET_SIZEOFEDRBYDTC_W_DTCOR\n
 * DEM_GET_SIZEOFEDRBYDTC_W_DTCKI\n
 * DEM_GET_SIZEOFEDRBYDTC_W_RNUM\n
 * DEM_GET_SIZEOFEDRBYDTC_PENDING
 */
typedef uint8 Dem_ReturnGetSizeOfExtendedDataRecordByDTCType;

#define DEM_GET_SIZEOFEDRBYDTC_OK                0x00
#define DEM_GET_SIZEOFEDRBYDTC_W_DTC             0x01
#define DEM_GET_SIZEOFEDRBYDTC_W_DTCOR           0x02
#define DEM_GET_SIZEOFEDRBYDTC_W_DTCKI           0x03
#define DEM_GET_SIZEOFEDRBYDTC_W_RNUM            0x04
#define DEM_GET_SIZEOFEDRBYDTC_PENDING           0x05


/**
 * @ingroup DEM_H
 *
 * Used to return the status of @ref Dem_GetFreezeFrameDataByDTC.\n
 * \n
 * DEM_GET_FFDATABYDTC_OK\n
 * DEM_GET_FFDATABYDTC_WRONG_DTC\n
 * DEM_GET_FFDATABYDTC_WRONG_DTCORIGIN\n
 * DEM_GET_FFDATABYDTC_WRONG_DTCKIND\n
 * DEM_GET_FFDATABYDTC_WRONG_BUFFERSIZE\n
 * DEM_GET_FFDATABYDTC_PENDING
 */
typedef uint8 Dem_ReturnGetFreezeFrameDataByDTCType;
#define DEM_GET_FFDATABYDTC_OK                   0x00
#define DEM_GET_FFDATABYDTC_WRONG_DTC            0x01
#define DEM_GET_FFDATABYDTC_WRONG_DTCORIGIN      0x02
#define DEM_GET_FFDATABYDTC_WRONG_DTCKIND        0x03
#define DEM_GET_FFDATABYDTC_WRONG_RECORDNUMBER   0x04
#define DEM_GET_FFDATABYDTC_WRONG_BUFFERSIZE     0x05
#define DEM_GET_FFDATABYDTC_PENDING              0x06


/**
 * @ingroup DEM_H
 *
 * Used to return the status of @ref Dem_GetSizeOfFreezeFrameByDTC.\n
 * \n
 * DEM_GET_SIZEOFFF_OK\n
 * DEM_GET_SIZEOFFF_WRONG_DTC\n
 * DEM_GET_SIZEOFFF_WRONG_DTCOR\n
 * DEM_GET_SIZEOFFF_WRONG_DTCKIND\n
 * DEM_GET_SIZEOFFF_WRONG_RNUM\n
 * DEM_GET_SIZEOFFF_PENDING
 */
typedef uint8 Dem_ReturnGetSizeOfFreezeFrameByDTCType;
#define DEM_GET_SIZEOFFF_OK                      0x00
#define DEM_GET_SIZEOFFF_WRONG_DTC               0x01
#define DEM_GET_SIZEOFFF_WRONG_DTCOR             0x02
#define DEM_GET_SIZEOFFF_WRONG_DTCKIND           0x03
#define DEM_GET_SIZEOFFF_WRONG_RNUM              0x04
#define DEM_GET_SIZEOFFF_PENDING                 0x05


/**
 * @ingroup DEM_H
 *
 * Used to return the status of (re-)setting a specific filter.\n
 * \n
 * DEM_FILTER_ACCEPTED\n
 * DEM_WRONG_FILTER
 */
typedef uint8 Dem_ReturnSetFilterType;
#define DEM_FILTER_ACCEPTED                      0x00
#define DEM_WRONG_FILTER                         0x01


/**
 * @ingroup DEM_H
 * DEM_FILTER_WITH_SEVERITY_YES\n
 * DEM_FILTER_WITH_SEVERITY_NO
 */
typedef uint8 Dem_FilterWithSeverityType;
#define DEM_FILTER_WITH_SEVERITY_YES             0x00
#define DEM_FILTER_WITH_SEVERITY_NO              0x01


/**
 * @ingroup DEM_H
 * Defines the type of a DTCSeverityMask according to ISO14229-1.\n
 * \n
 * DEM_SEVERITY_NO_SEVERITY\n
 * DEM_SEVERITY_MAINTENANCE_ONLY\n
 * DEM_SEVERITY_CHECK_AT_NEXT_HALT\n
 * DEM_SEVERITY_CHECK_IMMEDIATELY
 */
typedef uint8 Dem_DTCSeverityType;
#define DEM_SEVERITY_NO_SEVERITY                 0x00
#define DEM_SEVERITY_MAINTENANCE_ONLY            0x20
#define DEM_SEVERITY_CHECK_AT_NEXT_HALT          0x40
#define DEM_SEVERITY_CHECK_IMMEDIATELY           0x80


/**
 * @ingroup DEM_H
 * DEM_FILTER_FOR_FDC_YES\n
 * DEM_FILTER_FOR_FDC_NO
 */
typedef uint8 Dem_FilterForFDCType;
#define DEM_FILTER_FOR_FDC_YES                   0x00
#define DEM_FILTER_FOR_FDC_NO                    0x01



/**
 * @ingroup DEM_H
 *
 * Used to return the status of the @ref Dem_GetNextFiltered interfaces.\n
 * \n
 * DEM_FILTERED_OK\n
 * DEM_FILTERED_NO_MATCHING_DTC\n
 * DEM_FILTERED_WRONG_DTCKIND\n
 * DEM_FILTERED_PENDING
 */
typedef uint8 Dem_ReturnGetNextFilteredDTCType;
#define DEM_FILTERED_OK                     0x00
#define DEM_FILTERED_NO_MATCHING_DTC        0x01
#define DEM_FILTERED_WRONG_DTCKIND          0x02
#define DEM_FILTERED_PENDING                0x03


/**
 * @ingroup DEM_H
 *
 * Used to return the status of @ref Dem_GetStatusOfDTC.\n
 * \n
 * DEM_STATUS_OK\n
 * DEM_STATUS_WRONG_DTC\n
 * DEM_STATUS_WRONG_DTCORIGIN\n
 * DEM_STATUS_WRONG_DTCKIND\n
 * DEM_STATUS_FAILED
 */
typedef uint8 Dem_ReturnGetStatusOfDTCType;
#define DEM_STATUS_OK                       0x00
#define DEM_STATUS_WRONG_DTC                0x01
#define DEM_STATUS_WRONG_DTCORIGIN          0x02
#define DEM_STATUS_WRONG_DTCKIND            0x03
#define DEM_STATUS_FAILED                   0x04


/**
 * @ingroup DEM_H
 * Used to return the status of Dem_ClearDTC.\n
 * \n
 * DEM_CLEAR_OK\n
 * DEM_CLEAR_WRONG_DTC\n
 * DEM_CLEAR_WRONG_DTCORIGIN\n
 * DEM_CLEAR_FAILED\n
 * DEM_CLEAR_PENDING\n
 */
typedef uint8  Dem_ReturnClearDTCType;
#define DEM_CLEAR_OK                        0x00
#define DEM_CLEAR_WRONG_DTC                 0x01
#define DEM_CLEAR_WRONG_DTCORIGIN           0x02
#define DEM_CLEAR_FAILED                    0x03
#define DEM_CLEAR_PENDING                   0x04

/**
 * @ingroup DEM_H
 * Selects a group of DTCs. Currently only ALL_DTCS is accepted.\n
 * \n
 * DEM_DTC_GROUP_EMISSION_REL_DTCS\n
 * DEM_DTC_GROUP_ALL_DTCS
 */
typedef uint32 Dem_DTCGroupType;
#define DEM_DTC_GROUP_EMISSION_REL_DTCS     0x00000000
#define DEM_DTC_GROUP_ALL_DTCS              0xFFFFFFFFu

/**
 * @ingroup DEM_H
 * Used to return the status of @ref Dem_GetNumberOfFilteredDTC.\n
 * \n
 * DEM_NUMBER_OK\n
 * DEM_NUMBER_FAILED\n
 * DEM_NUMBER_PENDING
 */
typedef uint8 Dem_ReturnGetNumberOfFilteredDTCType;
#define DEM_NUMBER_OK                     0x00
#define DEM_NUMBER_FAILED                 0x01
#define DEM_NUMBER_PENDING                0x02


/**
 * @ingroup DEM_H
 * DTC translation format as defined in ISO14229-1 Service 0x19 returned by @ref Dem_GetTranslationType.\
 * \n
 * DEM_DTC_TRANSLATION_ISO15031_6\n
 * DEM_DTC_TRANSLATION_ISO14229_1\n
 * DEM_DTC_TRANSLATION_SAEJ1939_73\n
 * DEM_DTC_TRANSLATION_ISO11992_4
 */
typedef uint8 Dem_DTCTranslationFormatType;
#define DEM_DTC_TRANSLATION_ISO15031_6    0x00
#define DEM_DTC_TRANSLATION_ISO14229_1    0x01
#define DEM_DTC_TRANSLATION_SAEJ1939_73   0x02
#define DEM_DTC_TRANSLATION_ISO11992_4    0x03


/**
 * @ingroup DEM_H
 * Used to return the status of @ref Dem_GetSeverityOfDTC.\n
 * \n
 * DEM_GET_SEVERITYOFDTC_OK\n
 * DEM_GET_SEVERITYOFDTC_WRONG_DTC\n
 * DEM_GET_SEVERITYOFDTC_WRONG_DTCORIGIN\n
 * DEM_GET_SEVERITYOFDTC_NOSEVERITY
 */
typedef uint8 Dem_ReturnGetSeverityOfDTCType;
#define DEM_GET_SEVERITYOFDTC_OK               0x00
#define DEM_GET_SEVERITYOFDTC_WRONG_DTC        0x01
#define DEM_GET_SEVERITYOFDTC_WRONG_DTCORIGIN  0x02
#define DEM_GET_SEVERITYOFDTC_NOSEVERITY       0x03

/**
 * @ingroup DEM_H
 * Used to return the status of @ref Dem_GetFunctionalUnitOfDTC.\n
 * \n
 * DEM_GET_FUNCTIONALUNITOFDTC_OK\n
 * DEM_GET_FUNCTIONALUNITOFDTC_WRONG_DTC
 */
typedef uint8 Dem_ReturnGetFunctionalUnitOfDTCType;
#define DEM_GET_FUNCTIONALUNITOFDTC_OK          0x00
#define DEM_GET_FUNCTIONALUNITOFDTC_WRONG_DTC   0x01

/**
 * @ingroup DEM_H
 * Used to define the request type of the DTC in @ref Dem_GetDTCByOccurrenceTime.\n
 * \n
 * DEM_FIRST_FAILED_DTC\n
 * DEM_MOST_RECENT_FAILED_DTC\n
 * DEM_FIRST_DET_CONFIRMED_DTC\n
 * DEM_MOST_REC_DET_CONFIRMED_DTC
 */
typedef uint8 Dem_DTCRequestType;
#define DEM_FIRST_FAILED_DTC            0x01
#define DEM_MOST_RECENT_FAILED_DTC      0x02
#define DEM_FIRST_DET_CONFIRMED_DTC     0x03
#define DEM_MOST_REC_DET_CONFIRMED_DTC  0x04


/**
 * @ingroup DEM_H
 * Used to return the status of @ref Dem_GetFreezeFrameDataByRecord.\n
 * \n
 * DEM_GET_FFBYRECORD_OK\n
 * DEM_GET_FFBYRECORD_WRONG_RECORD\n
 * DEM_GET_FFBYRECORD_NO_DTC_FOR_RECORD\n
 * DEM_GET_FFBYRECORD_WRONG_BUFFERSIZE
 */
typedef uint8 Dem_ReturnGetFreezeFrameDataByRecordType;
#define DEM_GET_FFBYRECORD_OK                    0x00
#define DEM_GET_FFBYRECORD_WRONG_RECORD          0x01
#define DEM_GET_FFBYRECORD_NO_DTC_FOR_RECORD     0x02
#define DEM_GET_FFBYRECORD_WRONG_BUFFERSIZE      0x03

/**
 * @ingroup DEM_H
 * Used to return the status of @ref Dem_GetDTCByOccurrenceTime.\n
 * \n
 * DEM_OCCURR_OK\n
 * DEM_OCCURR_WRONG_DTCKIND\n
 * DEM_OCCURR_FAILED
 */
typedef uint8 Dem_ReturnGetDTCByOccurrenceTimeType;
#define DEM_OCCURR_OK                     0x00
#define DEM_OCCURR_WRONG_DTCKIND          0x01
#define DEM_OCCURR_FAILED                 0x02



/**
 * @ingroup DEM_H
 * (Re-)Initialization reason returned by the callback <Module>_DemInitMonitorFor<EventName>().\n
 * \n
 * DEM_INIT_MONITOR_CLEAR\n
 * DEM_INIT_MONITOR_RESTART
 */
//provided by RTE at DGS typedef uint8 Dem_InitMonitorReasonType;
#define DEM_INIT_MONITOR_CLEAR    	0x01
#define DEM_INIT_MONITOR_RESTART  	0x02


#if (DEM_CFG_DEBUGDATA == DEM_CFG_DEBUGDATA_32BIT)
typedef uint32 Dem_DebugDataType;
#else
typedef uint8 Dem_DebugDataType;
#endif


/**
 * @ingroup DEM_H
 *
 * This data-type defines the 'kind' of a requested DTC, either only OBD-relevant DTCs or all DTC\n
 * \n
 * DEM_DTC_KIND_ALL_DTCS\n
 * DEM_DTC_KIND_EMISSION_REL_DTCS
 */
//provided by RTE at DGS typedef uint8  Dem_DTCKindType;
#define DEM_DTC_KIND_ALL_DTCS                  0x01
#define DEM_DTC_KIND_EMISSION_REL_DTCS         0x02

/**
 * @ingroup DEM_H
 *
 * Used to return the status of Dem_DisableDTCRecordUpdate.\n
 * \n
 * DEM_DISABLE_DTCRECUP_OK\n
 * DEM_DISABLE_DTCRECUP_WRONG_DTC\n
 * DEM_DISABLE_DTCRECUP_WRONG_DTCORIGIN\n
 * DEM_DISABLE_DTCRECUP_PENDING\n
 */

typedef uint8 Dem_ReturnDisableDTCRecordUpdateType;
#define DEM_DISABLE_DTCRECUP_OK                0x00
#define DEM_DISABLE_DTCRECUP_WRONG_DTC         0x01
#define DEM_DISABLE_DTCRECUP_WRONG_DTCORIGIN   0x02
#define DEM_DISABLE_DTCRECUP_PENDING           0x03


typedef uint8 Dem_TriggerType;
#define DEM_TRIGGER_NONE                0x00
#define DEM_TRIGGER_ON_TEST_FAILED      0x01
#define DEM_TRIGGER_ON_PENDING          0x02
#define DEM_TRIGGER_ON_CONFIRMED        0x04
#define DEM_TRIGGER_ON_FDC_THRESHOLD    0x08
#define DEM_TRIGGER_ON_PASSED           0x10
#define DEM_TRIGGER_ON_MIRROR           0x20

#endif
/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
*
* AR40.8.0.0; 14     18.07.2014 VSA2COB
*   CSCRM00635984
*
* AR40.8.0.0; 13     16.07.2014 BRM2COB
*   CSCRM00688243
*
* AR40.8.0.0; 12     19.06.2014 BRM2COB
*   CSCRM00659761
*
* AR40.8.0.0; 11     13.06.2014 WUG3ABT
*   CSCRM00610171
*
* AR40.8.0.0; 10     18.04.2014 NAL2KOR
*   CSCRM00370778
*
* AR40.8.0.0; 9     17.04.2014 BRM2COB
*   CSCRM00648111
*
* AR40.8.0.0; 8     07.04.2014 UDKOEGEL
*   CSCRM00594823
*
* AR40.8.0.0; 7     21.03.2014 BRM2COB
*   CSCRM00320811
*
* AR40.8.0.0; 6     12.03.2014 SAL2COB
*   CSCRM00594822_IntroduceHistoryStatus
*
* AR40.8.0.0; 5     10.03.2014 VSA2COB
*   CSCRM00619537_ComassoChanges
*
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */

