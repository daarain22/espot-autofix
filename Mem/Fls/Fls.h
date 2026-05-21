/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Fls$
 * $Class_____:H$
 * $Name______:Fls$
 * $Variant___:AR40.5.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef _FLS_H
#define _FLS_H

/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FLS
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 ****************************************************************************************************
 * Includes
 ****************************************************************************************************
 */
#include "Std_Types.h"
#ifdef EXT_SPI_FLASH
    #include "Spi.h"
#endif
#include "Fls_Cfg.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Check whether AR versions are defined correctly */
/* TODO: activate check again (deactivated because of inconsistency of
 *       CC-AS PST) */
/*#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
      (STD_TYPES_AR_RELEASE_MAJOR_VERSION != FLS_AR_RELEASE_MAJOR_VERSION))
  #error "AUTOSAR major version undefined or mismatch"
  #endif

  #if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
      (STD_TYPES_AR_RELEASE_MINOR_VERSION != FLS_AR_RELEASE_MINOR_VERSION))
  #error "AUTOSAR minor version undefined or mismatch"
#endif */



/*
 ***************************************************************************************************
 * Type definition and enums
 ***************************************************************************************************
 */
/* Internal fls return type */
typedef enum
{
    FLS_RB_ST_OK_E          = 0x00,                         /* Status OK */
    FLS_RB_ST_ERROR_E       = 0x01,                         /* A general error occurred */
    FLS_RB_ST_ERASING_E     = 0x02,                         /* The FLS is currently erasing */
    FLS_RB_ST_PROGRAMMING_E = 0x03,                         /* The FLS is currently programming */
    FLS_RB_ST_READING_E     = 0x04,                         /* The FLS is currently reading */
    FLS_RB_ST_COMPARING_E   = 0x05,                         /* The FLS is currently comparing */
    FLS_RB_ST_COMPARE_FAILED_E  = 0x06,                     /* Compare has failed */
    /* The following defines are used in combination with the DeviceIndex meaning */
    FLS_RB_ST_ADDR_ERR_E    = 0xFE,                         /* An address error occurred */
    FLS_RB_ST_LENGTH_ERR_E  = 0xFF                          /* Passed number of bytes is wrong */
}Fls_Rb_stReturn_ten;


/* Suspend types */
typedef enum
{
    FLS_RB_ST_SUSPEND_IDLE_E,                               /* No suspend or resume requested */
    FLS_RB_ST_SUSPEND_REQUESTED_E,                          /* Suspend requested */
    FLS_RB_ST_SUSPEND_DONE_E,                               /* Current operation was suspended */
    FLS_RB_ST_SUSPEND_NOT_NECESSARY_E,                      /* Current operation finished before a suspend was necessary */
    FLS_RB_ST_SUSPEND_ACC_AND_EXEC_ORDERS_E,                /* Accept and execute special suspend orders */
    FLS_RB_ST_RESUME_REQUESTED_E                            /* Resume requested */
}Fls_Rb_stSuspend_ten;


/* Internal fls order return type */
typedef struct
{
    Fls_Rb_stReturn_ten stRet_en;                           /* Lld order status */
    Fls_LengthType      DoneBytes_uo;                       /* Amount of processed bytes */
}Fls_Rb_stLldCurrDoneRet_tst;


/* Return type for the function Fls_Rb_GetLogSectorInfo */
typedef struct
{
    Fls_LengthType dSecSize_uo;                             /* Size of current physical sector */
    uint16         NumSectorTmp_uo;                         /* Sector number of current physical sector */
}Fls_Rb_LogSectInfoRet_tst;


/* Sector descriptor */
typedef struct
{
    uint16 Fls_NumberOfSectors_u16;                         /* Number of identical sectors */
    uint32 Fls_PageSize_u32;                                /* Page size */
    uint32 Fls_SectorSize_u32;                              /* Sector size */
    uint32 Fls_SectorStartAddress_u32;                      /* Start address of first sector */
}Fls_SectorDescriptor_tst;


/* Program/Erase Descriptor */
typedef struct
{
    /* Pointer to the program function */
    Fls_Rb_stLldCurrDoneRet_tst (* program_pfn)(void);                      /* Pointer to the program function */
    Fls_Rb_stLldCurrDoneRet_tst (* erase_pfn)(void);                        /* Pointer to the erase function */
    Fls_Rb_stReturn_ten (* read_pfn)(Fls_LengthType NumBytes_uo);           /* Pointer to the program function */
    Fls_Rb_stReturn_ten (* compare_pfn)(Fls_LengthType NumBytes_uo);        /* Pointer to the LLD compare function */
    Fls_Rb_stReturn_ten (* lldreginit_pfn)(void);                           /* Pointer to the LLD initialization */
    void (* Fls_JobEndNotification_pfn)(void);                              /* Pointer to the configured job end notification */
    void (* Fls_JobErrorNotification_pfn)(void);                            /* Pointer to the configured job error notification */
    Fls_Rb_stReturn_ten (* blankcheck_pfn)(Fls_LengthType NumBytes_uo);     /* Pointer to the LLD blank check function */
}Fls_ProgDescriptor_tst;


/* General configuration descriptor */
typedef struct
{
    uint32 Fls_ReadFastMode_u32;    /* The maximum number of bytes to read or compare in one cycle of     */
                                    /* the flash driver's job processing function in fast mode  */
    uint32 Fls_ReadNormalMode_u32;  /* The maximum number of bytes to read or compare in one cycle of the */
                                    /* flash driver's job processing function in normal mode */
    uint32 Fls_WriteFastMode_u32;   /* The maximum number of bytes to write in one cycle of the flash     */
                                    /* driver's job processing function in fast mode */
    uint32 Fls_WriteNormalMode_u32; /* The maximum number of bytes to write in one cycle of the flash     */
                                    /* driver's job processing function in normal mode */
}Fls_ConfDescriptor_tst;


/* Description of configured flash banks */
typedef struct
{
    uint8  Fls_Rb_DeviceType_u8;                                /* Device type */
    uint8  Fls_Rb_SectorNumOffset_u8;                           /* Sector number offset only for JDP and MPC devices*/
    uint32 Fls_TotalSize_u32;                                   /* Total size in bytes */
    uint32 Fls_ErasedValue_u32;                                 /* Erase pattern */
    const Fls_SectorDescriptor_tst *Fls_SectorDescriptor_pcst;  /* Sector descriptor */
    const Fls_ProgDescriptor_tst *Fls_ProgDescriptor_pcst;      /* Program/Erase/Init descriptor */
    const Fls_ConfDescriptor_tst *Fls_ConfDescriptor_pcst;      /* General configuration descriptor */
}Fls_ConfigType;


/*
 ***************************************************************************************************
 * Externals
 ***************************************************************************************************
 */
#define FLS_START_SEC_CONST_UNSPECIFIED
#include "Fls_MemMap.h"

extern Fls_ConfigType const Fls_ConfigTypes_cast[]; /* Table for configured modules */

#define FLS_STOP_SEC_CONST_UNSPECIFIED
#include "Fls_MemMap.h"


extern MemIf_StatusType Fls_stMain;                 /* Main state of the FLS driver */
extern MemIf_JobResultType Fls_JobResult;           /* Job Result of latest job */
extern MemIf_ModeType Fls_Mode;                     /* FLS Mode type */
extern uint8 Fls_Rb_DevIdxHighPrio_u8;              /* Device index for high prio order after suspend */

extern void Fls_MainFunction(void);
extern void Fls_Init(const Fls_ConfigType *ConfigPtr);

extern Std_ReturnType Fls_Erase(Fls_AddressType TargetAddress,
                                Fls_LengthType Length);

extern Std_ReturnType Fls_Write(Fls_AddressType TargetAddress,
                                const uint8* SourceAddressPtr,
                                Fls_LengthType Length);

extern Std_ReturnType Fls_Read(Fls_AddressType SourceAddress,
                               uint8* TargetAddressPtr,
                               Fls_LengthType Length);

#if (FLS_COMPARE_API != FALSE)
extern Std_ReturnType Fls_Compare(Fls_AddressType SourceAddress,
                                  const uint8* TargetAddressPtr,
                                  Fls_LengthType Length);
#endif

#if (FLS_GET_JOB_RESULT_API != FALSE)
extern MemIf_JobResultType Fls_GetJobResult(void);
#endif

#if (FLS_GET_STATUS_API != FALSE)
extern MemIf_StatusType Fls_GetStatus(void);
#endif

#if (FLS_CANCEL_API != FALSE)
extern void Fls_Cancel(void);
#endif

#if (FLS_SET_MODE_API != FALSE)
extern void Fls_SetMode(MemIf_ModeType Mode);
#endif

#if (FLS_VERSION_INFO_API != FALSE)
extern void Fls_GetVersionInfo(Std_VersionInfoType* VersioninfoPtr);
#endif

#if (FLS_RB_BLANK_CHECK_API != FALSE)
extern Std_ReturnType Fls_Rb_BlankCheck(Fls_AddressType TargetAddress,
                                        uint8* DestAddressPtr,
                                        Fls_LengthType Length);
#endif

#if (FLS_RB_SUSPEND_API != FALSE)
extern Std_ReturnType Fls_Rb_Suspend(Fls_AddressType TargetAddress);
extern Std_ReturnType Fls_Rb_Resume(Fls_AddressType TargetAddress);
extern Fls_Rb_stSuspend_ten Fls_Rb_GetSuspendStatus(void);
#endif

#if (FLS_RB_ROBUST_PROG_STATUS_API != FALSE)
extern Std_ReturnType Fls_Rb_GetRobustProgStatus(Fls_AddressType* xStartAddress,
                                                 uint8** DataBuffer,
                                                 Fls_LengthType* numBytes);
#endif

/* _FLS_H */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/
