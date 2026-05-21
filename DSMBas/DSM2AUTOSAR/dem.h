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


#ifndef _DSM2AUTOSAR_DEM_H
#define _DSM2AUTOSAR_DEM_H

/**
 ***************************************************************************************************
 * \moduledescription
 *             Dem - Public export header
 *
 * \scope      API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "dsm2autosar_dem_types.h"                          /* Export of Dem standard data types    */
#include "Dcm.h"                                          /* Types exported by Dcm                */
#include "dsm2autosar_dem_intevtid.h"                     /* Export of Dem event ids foreach DFC  */
#include "dsm2autosar_dem_interrid.h"                      /* Export BSW event symbols             */



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* Dem error IDs */
#define DEM_E_PARAM_CONFIG              (0x10u)
#define DEM_E_UNINIT                    (0x20u)


/*
 ***************************************************************************************************
 * Variable prototypes
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Public Function Prototypes
 ***************************************************************************************************
 */

#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
void Dem_PreInit(const Dem_ConfigType* ConfigPtr);
void Dem_Init(void);
void Dem_MainFunction(void);
void Dem_Shutdown(void);

void Dem_ReportErrorStatus(
                            Dem_EventIdType     EventId,
                            Dem_EventStatusType EventStatus);

Std_ReturnType Dem_SetEventStatus(
                            Dem_EventIdType     EventId,
                            Dem_EventStatusType EventStatus);

Std_ReturnType Dem_ResetEventStatus(
                            Dem_EventIdType  EventId);

Std_ReturnType Dem_PrestoreFreezeFrame(
                            Dem_EventIdType  EventId);


Std_ReturnType Dem_ClearPrestoredFreezeFrame(
                            Dem_EventIdType  EventId);

Std_ReturnType Dem_SetOperationCycleState(
                            uint8   OperationCycleId,
                            Dem_OperationCycleStateType CycleState);

Std_ReturnType Dem_SetOperationCycleCntValue(
                            uint8 OperationCycleId,
                            uint8 CounterValue);

Std_ReturnType Dem_SetAgingCycleState(
                            uint8 AgingCycleId);

Std_ReturnType Dem_SetAgingCycleCounterValue(
                            uint8 CounterValue);

Std_ReturnType Dem_GetEventStatus(
                            Dem_EventIdType                 EventId,
                            Dem_EventStatusExtendedType*    EventStatusExtended);

Std_ReturnType Dem_GetEventFailed(
                            Dem_EventIdType EventId,
                            boolean*        EventFailed);

Std_ReturnType Dem_GetEventTested(
                            Dem_EventIdType EventId,
                            boolean*        EventTested);

Std_ReturnType Dem_GetDTCOfEvent(
                            Dem_EventIdType   EventId,
                            Dem_DTCFormatType DTCFormat,
                            uint32*           DTCOfEvent);

Std_ReturnType Dem_SetEnableCondition(
                            uint8   EnableConditionID,
                            boolean ConditionFulfilled);

Std_ReturnType Dem_SetStorageCondition(
                            uint8   StorageConditionID,
                            boolean ConditionFulfilled);

Std_ReturnType Dem_GetFaultDetectionCounter(
                            Dem_EventIdType EventId,
                            sint8*          FaultDetectionCounter);

Std_ReturnType Dem_GetIndicatorStatus(
                            uint8   IndicatorId,
                            Dem_IndicatorStatusType*  IndicatorStatus);

Std_ReturnType Dem_SetEventDisabled(
                            Dem_EventIdType EventId);

Std_ReturnType Dem_RepIUMPRFaultDetect(
                            Dem_RatioIdType RatioID);

Std_ReturnType Dem_RepIUMPRDenLock(
                            Dem_RatioIdType RatioID);

Std_ReturnType Dem_RepIUMPRDenRelease(
                            Dem_RatioIdType RatioID);

Std_ReturnType Dem_SetPtoStatus(
                            boolean PtoStatus);

void DSM2AUTOSAR_ReInit(void);

void DSM2AUTOSAR_Proc_Ini(void);

/*
 ***************************************************************************************************
 * AUTOSAR APIs exported by Dem for use by Dcm
 ***************************************************************************************************
 */

void Dem_GetVersionInfo (Std_VersionInfoType *versioninfo);

Std_ReturnType Dem_GetEventMemoryOverflow(
                            Dem_DTCOriginType DTCOrigin,
                            boolean* OverflowIndication);

Std_ReturnType Dem_SetDTCSuppression(
        uint32 DTC,
        Dem_DTCFormatType DTCFormat,
        boolean SuppressionStatus);

Dem_ReturnSetFilterType Dem_SetDTCFilter(
                            Dem_DTCStatusMaskType       DTCStatusMask,
                            Dem_DTCKindType             DTCKind,
                            Dem_DTCFormatType           DTCFormat,
                            Dem_DTCOriginType           DTCOrigin,
                            Dem_FilterWithSeverityType  FilterWithSeverity,
                            Dem_DTCSeverityType         DTCSeverityMask,
                            Dem_FilterForFDCType        FilterForFaultDetectionCounter);

Dem_ReturnSetFilterType Dem_SetFreezeFrameRecordFilter(
                            Dem_DTCFormatType DTCFormat,
                            uint16* NumberOfFilteredRecords);

Dem_ReturnGetStatusOfDTCType Dem_GetStatusOfDTC(
                            uint32              DTC,
                            Dem_DTCKindType     DTCKind,
                            Dem_DTCOriginType   DTCOrigin,
                            uint8*              DTCStatus);

Std_ReturnType Dem_GetDTCStatusAvailabilityMask(
                            uint8* DTCStatusMask);

Dem_ReturnGetNumberOfFilteredDTCType Dem_GetNumberOfFilteredDTC(
                            uint16* NumberOfFilteredDTC);

Dem_ReturnGetNextFilteredDTCType Dem_GetNextFilteredDTC(
                            uint32* DTC,
                            uint8*  DTCStatus);

Dem_ReturnGetDTCByOccurrenceTimeType Dem_GetDTCByOccurrenceTime(
                            Dem_DTCRequestType  DTCRequest,
                            Dem_DTCKindType     DTCKind,
                            uint32*             DTC);

Dem_ReturnGetNextFilteredDTCType Dem_GetNextFilteredRecord(
                            uint32* DTC,
                            uint8*  RecordNumber);

Dem_ReturnGetNextFilteredDTCType Dem_GetNextFilteredDTCAndFDC(
                            uint32* DTC,
                            sint8*  DTCFaultDetectionCounter);

Dem_ReturnGetNextFilteredDTCType Dem_GetNextFilteredDTCAndSeverity(
                            uint32*                 DTC,
                            uint8*                  DTCStatus,
                            Dem_DTCSeverityType*    DTCSeverity,
                            uint8*                  DTCFunctionalUnit);

Dem_DTCTranslationFormatType Dem_GetTranslationType(void);

Dem_ReturnGetSeverityOfDTCType Dem_GetSeverityOfDTC(
                            uint32                  DTC,
                            Dem_DTCSeverityType*    DTCSeverity);


Dem_ReturnGetFunctionalUnitOfDTCType Dem_GetFunctionalUnitOfDTC(
                            uint32 DTC,
                            uint8* DTCFunctionalUnit);

/*******************************/
/* Access to environment data */
/*******************************/

Dem_ReturnDisableDTCRecordUpdateType Dem_DisableDTCRecordUpdate(
                            uint32 DTC,
                            Dem_DTCOriginType DTCOrigin);

Std_ReturnType Dem_EnableDTCRecordUpdate(void);

Std_ReturnType Dem_GetEventFreezeFrameData(
                            Dem_EventIdType EventId,
                            uint8 RecordNumber,
                            boolean ReportTotalRecord,
                            uint16 DataId,
                            uint8* DestBuffer,
                            uint8* BufSize);

Dem_ReturnGetFreezeFrameDataByRecordType Dem_GetFreezeFrameDataByRecord (
                            uint8               RecordNumber,
                            Dem_DTCOriginType   DTCOrigin,
                            uint32*             DTC,
                            uint8*              DestBuffer,
                            uint16*             BufSize);

Dem_ReturnGetFreezeFrameDataByDTCType Dem_GetFreezeFrameDataByDTC(
                            uint32              DTC,
                            Dem_DTCKindType     DTCKind,
                            Dem_DTCOriginType   DTCOrigin,
                            uint8               RecordNumber,
                            uint8*              DestBuffer,
                            uint16*             BufSize);

Dem_ReturnGetSizeOfFreezeFrameByDTCType Dem_GetSizeOfFreezeFrameByDTC(
                            uint32              DTC,
                            Dem_DTCKindType     DTCKind,
                            Dem_DTCOriginType   DTCOrigin,
                            uint8               RecordNumber,
                            uint16*             SizeOfFreezeFrame);

Std_ReturnType Dem_GetEventExtendedDataRecord(
                            Dem_EventIdType EventId,
                            uint8           RecordNumber,
                            uint8*          DestBuffer,
                            uint8*          BufSize);

Dem_ReturnGetExtendedDataRecordByDTCType Dem_GetExtendedDataRecordByDTC(
                            uint32              DTC,
                            Dem_DTCKindType     DTCKind,
                            Dem_DTCOriginType   DTCOrigin,
                            uint8               ExtendedDataNumber,
                            uint8*              DestBuffer,
                            uint16*             BufSize);

Dem_ReturnGetSizeOfExtendedDataRecordByDTCType Dem_GetSizeOfExtendedDataRecordByDTC (
                            uint32              DTC,
                            Dem_DTCKindType     DTCKind,
                            Dem_DTCOriginType   DTCOrigin,
                            uint8               ExtendedDataNumber,
                            uint16*             SizeOfExtendedDataRecord);

/******************************/
/* Clear DTC parameter checks */
/******************************/                            
Dem_ReturnClearDTCType Dem_DcmCheckClearParameter (uint32 DTC, 
                                                   Dem_DTCFormatType DTCFormat, 
                                                   Dem_DTCOriginType DTCOrigin);                            
/*************************/
/* Clear DTC information */
/*************************/

Dem_ReturnClearDTCType Dem_ClearDTC(
                            uint32              DTC,
                            Dem_DTCFormatType   DTCFormat,
                            Dem_DTCOriginType   DTCOrigin);

/**********************************/
/* Control DTC storage, setting   */
/**********************************/

Dem_ReturnControlDTCSettingType Dem_DisableDTCSetting(
                            Dem_DTCGroupType    DTCGroup,
                            Dem_DTCKindType     DTCKind);

Dem_ReturnControlDTCSettingType Dem_EnableDTCSetting (
                            Dem_DTCGroupType    DTCGroup,
                            Dem_DTCKindType     DTCKind);

void Dem_DcmCancelOperation(void);

/*********************************************************/
/* statistical data / OBD data */
/*********************************************************/

Std_ReturnType Dem_GetInfoTypeValue08 (
                            Dcm_OpStatusType OpStatus,
                            uint8* Iumprdata08);

Std_ReturnType Dem_GetInfoTypeValue0B (
                            Dcm_OpStatusType OpStatus,
                            uint8* Iumprdata0B);

Std_ReturnType Dem_DcmReadDataOfPID01 (
                            uint8* PID01value);

Std_ReturnType Dem_DcmReadDataOfPID21 (
                            uint8* PID21value);

Std_ReturnType Dem_DcmReadDataOfPID30 (
                            uint8* PID30value);

Std_ReturnType Dem_DcmReadDataOfPID31 (
                            uint8* PID31value);

Std_ReturnType Dem_DcmReadDataOfPID41 (
                            uint8* PID41value);

Std_ReturnType Dem_DcmReadDataOfPID4D (
                            uint8* PID4Dvalue);

Std_ReturnType Dem_DcmReadDataOfPID4E (
                            uint8* PID4Evalue);

Std_ReturnType Dem_DcmReadDataOfPID1C (
                            uint8* PID1Cvalue);

Std_ReturnType Dem_ReadDataOfOBDFreezeFrame (
                            uint8   PID,
                            uint8   DataElementIndexOfPID,
                            uint8*  DestBuffer,
                            uint8*  BufSize);

Std_ReturnType Dem_GetDTCOfOBDFreezeFrame (
                            uint8   FrameNumber,
                            uint32* DTC);

#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

#endif /* _DSM2AUTOSAR_DEM_H */
