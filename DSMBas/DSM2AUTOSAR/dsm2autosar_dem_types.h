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


#ifndef _DSM2AUTOSAR_DEM_TYPES_H
#define _DSM2AUTOSAR_DEM_TYPES_H

/**
 ***************************************************************************************************
 * \moduledescription
 *             Dem - standard data types (corresponds to the Autosar header Dem_Types.h)
 *
 * \scope      API
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "Std_Types.h"
#include "Rte_Dem_Type.h"                   /* RTE standard data types */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* As per Autosar, a unique version identifier per FC is necessary. But we can not use the FC version
 * from SDOM directly here since AUTOSAR expects it to be representable as uint8 */
#define DEM_SW_MAJOR_VERSION                        (4u)
#define DEM_SW_MINOR_VERSION                        (1u)
#define DEM_SW_PATCH_VERSION                        (0u)
/* Major/Minor/Revision Release Version number of AUTOSAR specification which the Dem implementation
 * is based on */
#define DEM_AR_RELEASE_MAJOR_VERSION                (4u)
#define DEM_AR_RELEASE_MINOR_VERSION                (0u)
#define DEM_AR_RELEASE_REVISION_VERSION             (2u)

/* Module and vendor IDs (representable as uint16) */
/* BOSCH vendor id from HIS */
#define DEM_VENDOR_ID                               (6u)

/* The module id for DEM as defined by AUTOSAR */
#define DEM_MODULE_ID                               (54u)

/* INSTANCE ID of DEM */
#define DEM_INSTANCE_ID                             (0u)

/* API ID */
#define DEM_GET_VERSION_INFO                        (0u)



/* TODO INDICATOR_ID must be generated */
#define DEM_INDICATOR_ID_MIL                        (0x01u)
#define DEM_INDICATOR_ID_SVS                        (0x02u)

/* additional value of Std_ReturnType */
#define E_NO_DTC_AVAILABLE                          (0x02u)



/* Enumerators for Dem_ReturnSetFilterType */
#define DEM_FILTER_ACCEPTED                         (0x00u)
#define DEM_WRONG_FILTER                            (0x01u)

/* Enumerators for Dem_DTCKindType, value 0x00 not used */
#ifndef DEM_DTC_KIND_ALL_DTCS
#define DEM_DTC_KIND_ALL_DTCS                       (0x01u)
#endif
#ifndef DEM_DTC_KIND_EMISSION_REL_DTCS
#define DEM_DTC_KIND_EMISSION_REL_DTCS              (0x02u)
#endif

/* Enumerators for Dem_FilterWithSeverityType */
#define DEM_FILTER_WITH_SEVERITY_YES                (0x00u)
#define DEM_FILTER_WITH_SEVERITY_NO                 (0x01u)

/* Enumerators for Dem_DTCSeverityType */
#define DEM_SEVERITY_NO_SEVERITY                    (0x00u)
#define DEM_SEVERITY_MAINTENANCE_ONLY               (0x20u)
#define DEM_SEVERITY_CHECK_AT_NEXT_HALT             (0x40u)
#define DEM_SEVERITY_CHECK_IMMEDIATELY              (0x80u)

/* Enumerators for Dem_FilterForFDCType */
#define DEM_FILTER_FOR_FDC_YES                      (0x00u)
#define DEM_FILTER_FOR_FDC_NO                       (0x01u)

/* Enumerators for Dem_ReturnGetStatusOfDTCType */
#define DEM_STATUS_OK                               (0x00u)
#define DEM_STATUS_WRONG_DTC                        (0x01u)
#define DEM_STATUS_WRONG_DTCORIGIN                  (0x02u)
#define DEM_STATUS_WRONG_DTCKIND                    (0x03u)
#define DEM_STATUS_FAILED                           (0x04u)

/* Enumerators for Dem_ReturnGetNumberOfFilteredDTCType */
#define DEM_NUMBER_OK                               (0x00u)
#define DEM_NUMBER_FAILED                           (0x01u)
#define DEM_NUMBER_PENDING                          (0x02u)

/* Enumerators for Dem_ReturnGetNextFilteredDTCType */
#define DEM_FILTERED_OK                             (0x00u)
#define DEM_FILTERED_NO_MATCHING_DTC                (0x01u)
#define DEM_FILTERED_WRONG_DTCKIND                  (0x02u)
#define DEM_FILTERED_PENDING                        (0x03u)

/* Enumerators for Dem_ReturnGetDTCByOccurrenceTimeType */
#define DEM_OCCURR_OK                               (0x00u)
#define DEM_OCCURR_WRONG_DTCKIND                    (0x01u)
#define DEM_OCCURR_FAILED                           (0x02u)

/* Enumerators for Dem_DTCRequestType, value 0x00 not used */
#define DEM_FIRST_FAILED_DTC                        (0x01u)
#define DEM_MOST_RECENT_FAILED_DTC                  (0x02u)
#define DEM_FIRST_DET_CONFIRMED_DTC                 (0x03u)
#define DEM_MOST_REC_DET_CONFIRMED_DTC              (0x04u)

/* Enumerators for Dem_DTCTranslationFormatType */
#define DEM_DTC_TRANSLATION_ISO15031_6              (0x00u)
#define DEM_DTC_TRANSLATION_ISO14229_1              (0x01u)
#define DEM_DTC_TRANSLATION_SAEJ1939_73             (0x02u)
#define DEM_DTC_TRANSLATION_ISO11992_4              (0x03u)

/* Enumerators for Dem_ReturnGetSeverityOfDTCType and Dem_ReturnGetFunctionalUnitOfDTCType */
/* no separated #defines in AR402 */
#define DEM_GET_SEVERITYOFDTC_OK                    (0x00u)
#define DEM_GET_SEVERITYOFDTC_WRONG_DTC             (0x01u)
#define DEM_GET_SEVERITYOFDTC_WRONG_DTCORIGIN       (0x02u)
#define DEM_GET_SEVERITYOFDTC_NOSEVERITY            (0x03u)

/* Enumerators for Dem_ReturnGetFreezeFrameDataByRecordType */
#define DEM_GET_FFBYRECORD_OK                       (0x00u)
#define DEM_GET_FFBYRECORD_WRONG_RECORD             (0x01u)
#define DEM_GET_FFBYRECORD_NO_DTC_FOR_RECORD        (0x02u)
#define DEM_GET_FFBYRECORD_WRONG_BUFFERSIZE         (0x03u)

/* Enumerators for Dem_ReturnDisableDTCRecordUpdateType */
#define DEM_DISABLE_DTCRECUP_OK                     (0x00u)
#define DEM_DISABLE_DTCRECUP_WRONG_DTC              (0x01u)
#define DEM_DISABLE_DTCRECUP_WRONG_DTCORIGIN        (0x02u)
#define DEM_DISABLE_DTCRECUP_PENDING                (0x03u)

/* Enumerators for Dem_ReturnGetFreezeFrameDataByDTCType */
#define DEM_GET_FFDATABYDTC_OK                      (0x00u)
#define DEM_GET_FFDATABYDTC_WRONG_DTC               (0x01u)
#define DEM_GET_FFDATABYDTC_WRONG_DTCORIGIN         (0x02u)
#define DEM_GET_FFDATABYDTC_WRONG_DTCKIND           (0x03u)
#define DEM_GET_FFDATABYDTC_WRONG_RECORDNUMBER      (0x04u)
#define DEM_GET_FFDATABYDTC_WRONG_BUFFERSIZE        (0x05u)
#define DEM_GET_FFDATABYDTC_PENDING                 (0x06u)

/* Enumerators for Dem_ReturnGetSizeOfFreezeFrameByDTCType */
#define DEM_GET_SIZEOFFF_OK                         (0x00u)
#define DEM_GET_SIZEOFFF_WRONG_DTC                  (0x01u)
#define DEM_GET_SIZEOFFF_WRONG_DTCOR                (0x02u)
#define DEM_GET_SIZEOFFF_WRONG_DTCKIND              (0x03u)
#define DEM_GET_SIZEOFFF_WRONG_RNUM                 (0x04u)
#define DEM_GET_SIZEOFFF_PENDING                    (0x05u)

/* Enumerators for Dem_ReturnGetExtendedDataRecordByDTCType */
#define DEM_RECORD_OK                               (0x00u)
#define DEM_RECORD_WRONG_DTC                        (0x01u)
#define DEM_RECORD_WRONG_DTCORIGIN                  (0x02u)
#define DEM_RECORD_WRONG_DTCKIND                    (0x03u)
#define DEM_RECORD_WRONG_NUMBER                     (0x04u)
#define DEM_RECORD_WRONG_BUFFERSIZE                 (0x05u)
#define DEM_RECORD_PENDING                          (0x06u)

/* Enumerators for Dem_ReturnGetSizeOfExtendedDataRecordByDTCType */
#define DEM_GET_SIZEOFEDRBYDTC_OK                   (0x00u)
#define DEM_GET_SIZEOFEDRBYDTC_W_DTC                (0x01u)
#define DEM_GET_SIZEOFEDRBYDTC_W_DTCOR              (0x02u)
#define DEM_GET_SIZEOFEDRBYDTC_W_DTCKI              (0x03u)
#define DEM_GET_SIZEOFEDRBYDTC_W_RNUM               (0x04u)
#define DEM_GET_SIZEOFEDRBYDTC_PENDING              (0x05u)

/* Enumerators for Dem_ReturnClearDTCType */
#define DEM_CLEAR_OK                                (0x00u)
#define DEM_CLEAR_WRONG_DTC                         (0x01u)
#define DEM_CLEAR_WRONG_DTCORIGIN                   (0x02u)
#define DEM_CLEAR_FAILED                            (0x03u)
#define DEM_CLEAR_PENDING                           (0x04u)
#define DEM_CLEAR_MEMORY_ERROR                      (0x06u)

/* TODO must be generated from configuration */
/* using special values which cannot interfere with real single DTCs */
/* Enumerators for Dem_DTCGroupType */
#define DEM_DTC_GROUP_EMISSION_REL_DTCS             (0x00000000u)
#define DEM_DTC_GROUP_POWERTRAIN_DTCS               (0xFF000001u)
#define DEM_DTC_GROUP_CHASSIS_DTCS                  (0xFF000002u)
#define DEM_DTC_GROUP_BODY_DTCS                     (0xFF000003u)
#define DEM_DTC_GROUP_NETWORK_COM_DTCS              (0xFF000004u)
#define DEM_DTC_GROUP_ALL_DTCS                      (0x00FFFFFFu)

/* Enumerators for Dem_ReturnControlDTCSettingType */
#define DEM_CONTROL_DTC_SETTING_OK                  (0x00u)
#define DEM_CONTROL_DTC_SETTING_N_OK                (0x01u)
#define DEM_CONTROL_DTC_WRONG_DTCGROUP              (0x02u)

/*
 ***************************************************************************************************
 * Datatypes
 ***************************************************************************************************
 */
typedef uint8   Dem_ReturnSetFilterType;
typedef uint8   Dem_FilterWithSeverityType;
typedef uint8   Dem_DTCSeverityType;
typedef uint8   Dem_FilterForFDCType;
typedef uint8   Dem_ReturnControlDTCSettingType;
typedef uint32  Dem_DTCGroupType;
typedef uint8   Dem_ReturnClearDTCType;
typedef uint8   Dem_ReturnGetSizeOfExtendedDataRecordByDTCType;
typedef uint8   Dem_ReturnGetExtendedDataRecordByDTCType;
typedef uint8   Dem_ReturnGetSizeOfFreezeFrameByDTCType;
typedef uint8   Dem_ReturnGetFreezeFrameDataByDTCType;
typedef uint8   Dem_ReturnDisableDTCRecordUpdateType;
typedef uint8   Dem_ReturnGetFreezeFrameDataByRecordType;
typedef uint8   Dem_ReturnGetSeverityOfDTCType;
typedef uint8   Dem_ReturnGetFunctionalUnitOfDTCType;
typedef uint8   Dem_DTCTranslationFormatType;
typedef uint8   Dem_DTCRequestType;
typedef uint8   Dem_ReturnGetDTCByOccurrenceTimeType;
typedef uint8   Dem_ReturnGetNextFilteredDTCType;
typedef uint8   Dem_ReturnGetNumberOfFilteredDTCType;
typedef uint8   Dem_ReturnGetStatusOfDTCType;

/* if postbuild configuration via Dem_ConfigType is really supported this datatype will be
 * a complex structure depending on project configuration */
typedef uint8 Dem_ConfigType;

#endif  /* _DSM2AUTOSAR_DEM_TYPES_H */
