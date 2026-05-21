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

#ifndef _DSM2AUTOSAR_DEM_PROT_H
#define _DSM2AUTOSAR_DEM_PROT_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


/*
 *
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* bit allocation Dem_DTCStatusMaskType see ISO 14229-1 */
/* bit0 testFailed */
#define DEM_ISO_ST_LAF_POS                      (0u)
#define DEM_ISO_ST_LAF_MSK                      (1u << (DEM_ISO_ST_LAF_POS))

/* bit1 testFailedThisOperationCycle */
#define DEM_ISO_ST_CYF_POS                      (1u)
#define DEM_ISO_ST_CYF_MSK                      (1u << (DEM_ISO_ST_CYF_POS))

/* bit2 pendingDTC  */
#define DEM_ISO_ST_PEN_POS                      (2u)
#define DEM_ISO_ST_PEN_MSK                      (1u << (DEM_ISO_ST_PEN_POS))

/* bit3 Confirmed DTC status */
#define DEM_ISO_ST_COF_POS                      (3u)
#define DEM_ISO_ST_COF_MSK                      (1u << (DEM_ISO_ST_COF_POS))

/* bit4 testNotCompleteSinceLastClear */
#define DEM_ISO_ST_NTSC_POS                     (4u)
#define DEM_ISO_ST_NTSC_MSK                     (1u << (DEM_ISO_ST_NTSC_POS))

/* bit5 testFailedSinceLastClear */
#define DEM_ISO_ST_FSC_POS                      (5u)
#define DEM_ISO_ST_FSC_MSK                      (1u << (DEM_ISO_ST_FSC_POS))

/* bit6 testNotCompletedThisOperationCycle */
#define DEM_ISO_ST_NTS_POS                      (6u)
#define DEM_ISO_ST_NTS_MSK                      (1u << (DEM_ISO_ST_NTS_POS))

/* bit 7 indicator request */
#define DEM_ISO_ST_WRN_POS                      (7u)
#define DEM_ISO_ST_WRN_MSK                      (1u << (DEM_ISO_ST_WRN_POS))

/* DTCGroups as single bit masks to support enable/disable of several groups */
#define DEM_DTC_GROUP_NONE_DTCS_MSK             (0x00) /* special mask fits to no group */
#define DEM_DTC_GROUP_ALL_DTCS_MSK              (0xFF)
#define DEM_DTC_GROUP_EMISSION_REL_DTCS_MSK     (0x01)
#define DEM_DTC_GROUP_POWERTRAIN_DTCS_MSK       (0x02)
#define DEM_DTC_GROUP_CHASSIS_DTCS_MSK          (0x04)
#define DEM_DTC_GROUP_BODY_DTCS_MSK             (0x08)
#define DEM_DTC_GROUP_NETWORK_COM_DTCS_MSK      (0x10)

typedef uint8 Dem_RetGetDfesIntDatTyp;
#define DEM_DFESINTDAT_OK                       (0x00)
#define DEM_DFESINTDAT_ENTRY                    (0x01)
#define DEM_DFESINTDAT_BUFSIZE                  (0x02)
#define DEM_DFESINTDAT_RECORD                   (0x03)
#define DEM_DFESINTDAT_RECORD_EMPTY             (0x04)



#define DFC_INDEX_BIT_MASK                      (0x0FFFu)
#define DEBOUNCE_METHOD_BIT_MASK                (0xF000u)

 /* In the lower byte the Bit 0 information is masked as it will be calculated based on the LDF flag */
#define DEM_EVENT_STATUS_MASK                   (0x00FEu)


#define DTC_BYTE_3_MASK                         (0xFF000000)
#define DTC_BYTE_2_MASK                         (0x00FF0000)
#define DTC_BYTE_1_MASK                         (0x0000FF00)
#define DTC_BYTE_0_MASK                         (0x000000FF)

#define DTC_BYTE_2_AND_1_MASK                   (DTC_BYTE_2_MASK | DTC_BYTE_1_MASK)


#define DEM_STEVENT_TF_MSK                      (0x01u)
#define DEM_STEVENT_TFTMC_MSK                   (0x02u)
#define DEM_STEVENT_PDTC_MSK                    (0x04u)
#define DEM_STEVENT_CDTC_MSK                    (0x08u)
#define DEM_STEVENT_TNCSLC_MSK                  (0x10u)
#define DEM_STEVENT_TFSLC_MSK                   (0x20u)
#define DEM_STEVENT_TNCTMC_MSK                  (0x40u)
#define DEM_STEVENT_WIR_MSK                     (0x80u)

/* status of Dem_SetDTCFilter request */
#define DEM_DTCFLT_IDLE                         (0x00)
#define DEM_DTCFLT_UDS_ENTRIES_PENDING          (0x01)
#define DEM_DTCFLT_UDS_DTCS_PENDING             (0x02)
#define DEM_DTCFLT_UDS_ENTRIES_RSLT             (0x03)
#define DEM_DTCFLT_OBD_ENTRIES_RSLT             (0x04)
#define DEM_DTCFLT_UDS_DTCS_RSLT                (0x05)

/* Defines for the initialization states stored in Dem_stInit */
#define DEM_STINIT_INIT                         0   /* After ECU initialization                 */
#define DEM_STINIT_PREINIT                      1   /* After preinitialization by Dem_PreInit() */
#define DEM_STINIT_FULLINIT                     2   /* After full initialization by Dem_Init()  */
#define DEM_STINIT_STOPPED                      3   /* After stop by Dem_Shutdown()             */

/* defines for various states of Dem_stCoorrFlt */
#define DEM_SETDTCFLT_IDLE                      (0u)
#define DEM_SETDTCFLT_ENTER                     (1u)
#define DEM_SETDTCFLT_EXIT                      (2u)

/* defines for various DIDs and length which needs special values to be stored */
#define DEM_DID_SAE_CODE                        (0x1702u)
#define DEM_DID_SAE_CODE_LEN                    (3u)
#define DEM_DID_FLTCLS                          (0x1731u)
#define DEM_DID_FLTCLS_LEN                      (1u)

/*
 ***************************************************************************************************
 * Variable prototypes
 ***************************************************************************************************
 */

/* disable/enable conditions for reporting interface */
/* DTCGroups are bit encoded */
#define DEM_START_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"
extern uint8 Dem_disableEventStatusUpdateGroup;
#define DEM_STOP_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"

/* array to memorize entris to be deleted but already with erased status
 * (e.g. for self healing entries); index parallel to DFES_numDFC[] */
MEMLAY_USE_ENVRAM(extern uint16, Dem_event_m2d[]);

/*
 ***************************************************************************************************
 * Function prototypes
 ***************************************************************************************************
 */

#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
bool isDemDTCKindType(Dem_DTCKindType checkValue);

bool isDemDTCFormatType(Dem_DTCFormatType checkValue);

bool isDemDTCGroupType(Dem_DTCGroupType checkValue);

bool isDemDTCOriginType(Dem_DTCOriginType checkValue);

bool isDemFilterWithSeverityType(Dem_FilterWithSeverityType checkValue);

bool isDemDTCSeverityType(Dem_DTCSeverityType checkValue);

bool isDemFilterForFDCType(Dem_FilterForFDCType checkValue);

bool isDTCFilterMatching(uint event);

uint8 getDTCGroupMsk(Dem_DTCGroupType autosarValue);


Dem_ReturnGetNextFilteredDTCType getNextFilteredEvent(
                            uint* event
                            );

Dem_RetGetDfesIntDatTyp getDFESEntryFreezeFrameDataInternal(
                            uint idxFES,
                            uint8 RecordNumber,
                            boolean ReportTotalRecord,
                            boolean ReportDTCSnapshotRecordNumber,
                            boolean ReportDTCSnapshotRecordNumberOfIdentifiers,
                            boolean ReportDataIdentifiers,
                            uint16  DataId,
                            uint8*  DestBuffer,
                            uint16* BufSize);

Dem_RetGetDfesIntDatTyp getDFESEntryExtendedDataRecordInternal(
                            uint            idxFES,
                            uint8           RecordNumber,
                            uint8*          DestBuffer,
                            uint16*         BufSize);

void Dem_DTCFilterProc(void);

uint Dem_EvalEnvDataCalibration(
                            const uint16 * adEnvDataCalib,
                            uint numDataElem,
                            uint valSizeByte,
                            uint typeDataElem,
                            uint * numValidDataElem,
                            uint * numUsedByte
                            );

uint32 Dem_EvalPidSupp(uint8 suppPid);

/* legacy feature for DGS DTR */
Std_ReturnType DSM_GetDTRValue (
                            uint16  DTRPortId,
                            uint16* Testval,
                            uint16* Minlimit,
                            uint16* Maxlimit,
                            uint8*  Status);

void DSM2AUTOSAR_ClrEntryM2D ( DSMAUX_EvtType  event );

DSM_DFCType eventId2DfcType(Dem_EventIdType eventId);

DSM_FIdType demRatio2DsmFidType(Dem_RatioIdType ratio);

void copyExtendedDataRecord(uint idxEntry, uint8 numRecord, uint8* DestBuffer, uint16* idxBuf);

#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

#endif /* _DSM2AUTOSAR_DEM_PROT_H */
