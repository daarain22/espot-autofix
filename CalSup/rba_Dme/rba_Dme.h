/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


/**
 ***************************************************************************************************
 * \moduledescription
 *              global header file for rba_Dme functions
 *
 * \scope           API
 ***************************************************************************************************
 */
#ifndef RBA_DME_H
#define RBA_DME_H

#include "Std_Types.h"

#include "rba_Dme_Cfg.h"
#include "rba_Dme_Cfg_SchM.h"

#ifndef RBA_DME_CFG_PRV_GENERATED
#  error "Configuration file mismatch. please only use generated file rba_Dme_Cfg.h!"
#endif

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */
/* Vendor and module identification */
#define RBA_DME_VENDOR_ID   (6)
#define RBA_DME_MODULE_ID   (255)
#define RBA_DME_INSTANCE_ID (0)

/* Module version information */
#define RBA_DME_SW_MAJOR_VERSION (1)
#define RBA_DME_SW_MINOR_VERSION (22)
#define RBA_DME_SW_PATCH_VERSION (0)

/* Attention: most code does not support RBA_DME_NUM_PAGE > 2! */
#define RBA_DME_PAGE_0      0           /* reference page  */
#define RBA_DME_PAGE_1      1           /* working page    */
#define RBA_DME_NUM_PAGE    2           /* number of pages */

/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */

/* return values of the DME functions read, write, checksum, setcalpage, ... */
#define RBA_DME_ST_IDLE             0u /* No action was activated before                           */
#define RBA_DME_ST_FINISHED         1u /* Requested action completed successfully                  */
#define RBA_DME_ST_REJECTED         2u /* a DME driver function is already in use                  */
#define RBA_DME_ST_OUT_OF_RAM       3u /* Not enough RAM/registers available for requested action  */
#define RBA_DME_ST_PAGE_NOT_VALID   4u /* selected page is not available                           */
#define RBA_DME_ST_BUSY             5u /* process started but not yet finished,                    */
                                       /* call rba_Dme_GetState() on next task activation to check again */

typedef struct
{
    sint32 ctVectTabIndex_s32;
    uint32 ctStructOffset_u32;
} rba_Dme_adrCalData_tst;

typedef struct
{
    uint32 adrData_u32;  /* redirected address */
    uint32 numData_u32; /* size of redirected block */
} rba_Dme_RedirectBlock_tst;

/* Interface structures for copy to flash done in CB. */
/* Information buffer for rba_Dme_CopyFlash* functions only: Structure elements must not be used from outside Dme */
/* Internal comment: Any structure layout change requires changing the value of ctVersion_u8. */
typedef struct
{
    uint32 adrStart_u32;
    uint32 adrLimit_u32;
    uint32 adrOffset_u32;
}rba_Dme_CopyFlashRedirect_tst;

typedef struct
{
    uint8   ctVersion_u8;
    uint8   dummyfill_u8[3];
    uint8   numRedirectPre_u8;
    uint8   numRedirectPost_u8;
    uint16  numVectTabElement_u16;
    uint32* adrVectTabFlash_pu32;
    uint32* adrVectTabCopy_pu32;
    rba_Dme_CopyFlashRedirect_tst *Redirect_pst;
}rba_Dme_CopyFlash_tst;

/* Infoblock for variant encoding (used by Hexmod tool) */
/* Must be located in VDS MemLay Block and linked by the Infoblock info table. */
typedef struct
{
    uint32 VariantPattern_u32;          /* variant pattern, value can be used to validate the presence of   */
                                        /*   this structure                                                 */
    uint32 InfoBlockVersion_u32;        /* Infoblock structure version                                      */
    uint32 KeepAlignment_u32;           /* Alignment to be retained by hexmod when generating VDS data.     */
    uint32 adrVectTabFlashStart_u32;    /* address of first entry in master vector table,                   */
    uint32 adrVectTabFlashEnd_u32;      /* address of last entry in master vector table:                    */
                                        /*   gives address of first byte after SERAP-dataset                */
                                        /*   last entry is not copied to variant vector tables              */
    uint32 adrVectTabVariantStart_u32;  /* start address of memory reserved for variant vector tables       */
                                        /*   data variants start after variant vector tables                */
    uint32 adrDataVariantEnd_u32;       /* first address after the memory reserved for data variants        */
    uint8  numVectTab_u8;               /* number of dataset variants (changed by Hexmod tool)              */
                                        /*   There must be (numVectTab_u8 - 1) vectortables                 */
                                        /*   starting at adrVectTabVariantStart_u32.                        */
                                        /*   Each vector table has a size of                                */
                                        /*   (adrVectTabFlashEnd_u32 - adrVectTabFlashStart_u32)            */
} rba_Dme_VariantInfoBlock_tst;

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

/* measurement variables present in a2l-file */
#define RBA_DME_START_SEC_VAR_CLEARED_8
#include "rba_Dme_MemMap.h"
extern sint8  rba_Dme_ctDataSetVariant;
#define RBA_DME_STOP_SEC_VAR_CLEARED_8
#include "rba_Dme_MemMap.h"
#define RBA_DME_START_SEC_VAR_CLEARED_32
#include "rba_Dme_MemMap.h"
extern uint32 rba_Dme_numBytesAvailable;
extern uint32 rba_Dme_numBytesAvailableOvl;
#define RBA_DME_STOP_SEC_VAR_CLEARED_32
#include "rba_Dme_MemMap.h"

/* Info block for Dataset Variants. Only present, if RBA_MEMLAY_VDS_START is defined */
#define RBA_DME_START_SEC_CONST_VDS_INFOBLOCK
#include "rba_Dme_MemMap.h"
extern const volatile rba_Dme_VariantInfoBlock_tst rba_Dme_VariantInfoBlock_cst;
#define RBA_DME_STOP_SEC_CONST_VDS_INFOBLOCK
#include "rba_Dme_MemMap.h"

/*
 *********************************************************************
 * Prototypes
 *********************************************************************
 */

#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
/* Preliminary init in _main() */
extern void     rba_Dme_FirstInit(void);

/* Processes */
extern void     rba_Dme_Core0_Init(void);
extern void     rba_Dme_Core1_Init(void);
extern void     rba_Dme_Core2_Init(void);
extern void     rba_Dme_Core0_10ms_Proc(void);
extern void     rba_Dme_Core1_10ms_Proc(void);
extern void     rba_Dme_Core2_10ms_Proc(void);
extern void     rba_Dme_Background_Proc(void);

/* Functions */
extern void     rba_Dme_Reset(void);
extern void     rba_Dme_ReserveExtCalHw(void);
extern uint32   rba_Dme_Read(uint32 adrRead_u32, uint32 ctCalPage_u32, uint32 numRead_u32,
                             uint8* DestBuffer_pu8, uint32 ctUser_u32);
extern uint32   rba_Dme_Write(uint32 adrWrite_u32, uint32 ctCalPage_u32, uint32 numWrite_u32,
                              uint8* SourceBuffer_pu8, uint32 ctUser_u32);
extern uint32   rba_Dme_BuildChecksumCrc32(uint32 adrStart_u32, uint32 ctCalPage_u32,
                                           uint32 numSize_u32, uint32* Checksum_pu32,
                                           uint32 ctUser_u32);
extern uint32   rba_Dme_BuildChecksumAdd12(uint32 adrStart_u32, uint32 ctCalPage_u32,
                                           uint32 numSize_u32, uint32* Checksum_pu32,
                                           uint32 ctUser_u32);
extern uint32   rba_Dme_SetCalPage(const uint32 ctCalPage_cu32);
extern uint8    rba_Dme_GetCalPage(void);
extern uint32   rba_Dme_GetState(uint32 ctUser_u32);
extern uint32   rba_Dme_CancelBackgroundAction(uint32 ctUser_u32);

/* rba_Dme_variant.c: */
/* Functions for selection of dataset variant. Only present, if RBA_MEMLAY_VDS_START is defined */
/* dataset variants require sorted PTA/DSERAP vector table */
#ifndef RBA_DME_CFG_UNSORTED_VECTTAB
extern void     rba_Dme_LocateCalData(uint32 adrData_u32,
                                      rba_Dme_adrCalData_tst* const adrCalData_cpst);
extern uint32   rba_Dme_GetAdrCalDataByVariant(const sint32 ctVariant_cs32,
                                               const rba_Dme_adrCalData_tst* const adrCalData_cpcst);
extern uint32   rba_Dme_GetSizeCalData(const rba_Dme_adrCalData_tst* const adrCalData_cpcst);

extern sint32   rba_Dme_GetVariantByIdentifier(const uint32* const VariantId_cpcu32,
                                               const uint32 VariantId_cu32,
                                               const uint32 VariantIdMask_cu32);
extern void     rba_Dme_SetDataVariant(sint32 ctVariant_s32);
#endif

/* rba_Dme_calmem.c */
extern void     rba_Dme_Shutdown(void);

/* rba_Dme_ovlsuspend.c */
extern void     rba_Dme_OvlSuspend(void);
extern void     rba_Dme_OvlResume(void);

/* rba_Dme_cycliccalibration.c */
extern void     rba_Dme_StartCyclicCalibration(uint32 ctUser_u32);
extern uint32   rba_Dme_CheckCyclicCalibration(uint32 ctUser_u32);
extern uint32   rba_Dme_SetCyclicCalibration(uint32 adrVar_u32, uint32 ctCalPage_u32,
                                             uint32* adrWrite_pu32, uint32 ctUser_u32);

/* rba_Dme_copyflashprepare.c */
/* Copy to flash requires sorted PTA/DSERAP vector table */
#ifndef RBA_DME_CFG_UNSORTED_VECTTAB
extern rba_Dme_CopyFlash_tst* rba_Dme_CopyFlashPrepare(uint32 ctCalPage_u32);
#endif

/* rba_Dme_redirect.c */
extern rba_Dme_RedirectBlock_tst rba_Dme_Redirect(uint32 adrBlockData_u32);

/* rba_Dme_copyflash.c: File is used in CB */
extern uint32   rba_Dme_CopyFlashReadInit(const rba_Dme_CopyFlash_tst * const CopyFlash_cpcst);
extern void     rba_Dme_CopyFlashRead(const rba_Dme_CopyFlash_tst * const CopyFlash_cpcst,
                                      uint32 adrRead_u32, uint32 numRead_u32, uint8* DestBuffer_pu8);

/* rba_Dme_Amu.c */
extern const uint32* rba_Dme_GetAmuModelData(uint32 Model_u32);
extern void rba_Dme_ReleaseAmuModelData(uint32 Model_u32);

#define RBA_DME_STOP_SEC_CODE
#include "rba_Dme_MemMap.h"

/* end #ifndef RBA_DME_H */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
