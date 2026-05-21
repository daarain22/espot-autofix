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
</RBHead>*/

#ifndef RBA_SVBBETK_PRIV_H
#define RBA_SVBBETK_PRIV_H



#if (RBA_SVBB_ETK_ENABLE != 0)

#include "rba_Distab.h"
#include "rba_SvbbEtk_Prv_CalPrms.h"

/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */


#define RBA_SVBB_ETK_TIMEOUT_PRE      0x01u
#define RBA_SVBB_ETK_TIMEOUT_POST     0x02u



#if (RBA_SVBB_ETK_MAX_LOST_RASTER_CAL_ENABLE == 1)
#  define RBA_SVBB_ETK_MAX_LOST_RASTER     SchM_CData_rba_SvbbEtk_rba_SvbbEtk_MaxLostRaster_C()
#else
#  define RBA_SVBB_ETK_MAX_LOST_RASTER     RBA_SVBB_ETK_MAX_LOST_RASTER_VALUE
#endif


#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)

/* defines for state of rba_SvbbEtk_EtkBypRpHwState */
#define RBA_SVBBETK_RP_HARDWARE_STOPPED 0u
#define RBA_SVBBETK_RP_HARDWARE_RUNNING 1u

#endif
/*
 ***************************************************************************************************
 * typedefs
 ***************************************************************************************************
 */

#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
/* Used for rba_SvbbEtk_EtkBypEna_C */
typedef enum
{
    RBA_SVBBETK_COMPLETELY_DISABLE_E    = 0,
    RBA_SVBBETK_ENABLE_RIGHT_NOW_E      = 1,
    RBA_SVBBETK_AUTOMATIC_ENABLE_AFTER_IGK_CHANGE_E = 2,
    RBA_SVBBETK_DISABLE_WRITEBACK_E     = 5                 /* no typo, 5 is defined in "Lastenheft" ! */
} rba_SvbbEtk_Enable_ten;

/* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */
#endif




/* Header of stimuli-data --> BypassRevPre00 DAQ */
typedef struct
{
    uint8  Counter_u8;                                    /* Counter of stimuli-data. Is written by intecrio */
    uint8  Dummy1_u8;
    uint16 TableLength_u16;                               /* length of one reverse display table. size of struct is: 4 + 2*TableLength_u16 */
    uint32 adStimDat_au32[1];                             /* first element of Stimuli channel */
} rba_SvbbEtk_StimuliHeader_tst;

/* Structure for reverse extended distab (=stimuli-data) --> BypassRevPre00 output */
typedef struct
{
    uint8  stChange_u8;            /* Distab is activ or not active */
    uint8  Dummy1_u8;
    uint16 numElement64_u16;       /* Number of  64-bit stimuli-values*/
    uint32 adStimDat_u32;          /* Address of Output Table */
    uint16 numElement32_u16;       /* Number of 32-bit stimuli-values*/
    uint16 numBits32_u16;          /* Number of packed 32-bit stimuli-values*/
    uint16 numElement16_u16;       /* Number of 16-bit stimuli-values*/
    uint16 numBits16_u16;          /* Number of packed 16-bit stimuli-values*/
    uint16 numElement8_u16;        /* Number of  8-bit stimuli-values*/
    uint16 numBits8_u16;           /* Number of packed  8-bit stimuli-values*/
    uint32 adStimAdr_au32[1];      /* First element of address list for stimuli values */
} rba_SvbbEtk_ExtDistabHeader_tst;

/* Service Point Configuration */
typedef struct
{
    uint8                             Dummy1_u8;
    uint8                             Dummy2_u8;
    uint8                             MaxValPre_u8;             /* only used in VARIANT_VOLKSWAGEN. Number of timeouts before error handling is called */
    uint8                             RaIdPre_u8;               /* Read-Action Identifier (RAID) of SP_Pre */
    uint8                             ErrCfg_u8;                /* Not used! definition of error handling */
    uint8                             Dummy3_u8;
    uint8                             MaxValPost_u8;            /* only used in VARIANT_VOLKSWAGEN. Number of timeouts before error handling is called */
    uint8                             RaIdPost_u8;              /* Read-Action Identifier (RAID) of SP_Post */
    /* SP-PRE */
    uint8*                            TrgFlagPre_pu8;          /* and RAID address */
    rba_Distab_EvtCfgV17_tst*         AdrTabFromEcuPre_pst;     /* SBB + HBB */
    rba_SvbbEtk_ExtDistabHeader_tst*  AdrTabToEcuPre_pst;       /* only SBB */
    rba_SvbbEtk_StimuliHeader_tst*    DatTabToEcuPre_pst;       /* only HBB */
    /* SP-POST */
    uint8*                            TrgFlagPost_pu8;         /* and RAID address */
    rba_Distab_EvtCfgV17_tst*         AdrTabFromEcuPost_pst;    /* only SBB */
    rba_SvbbEtk_ExtDistabHeader_tst* AdrTabToEcuPost_pst;      /* only SBB */
} rba_SvbbEtk_ServicePointDescriptor_tst;


/* internal status of all service points */
typedef struct
{
    uint8 ctStimPreLastStep_u8;                           /* Raster lost counter for Pre-SP */
    uint8 ctStimPostLastStep_u8;                          /* Raster lost counter for Post-SP */
}rba_SvbbEtk_Counter_tst;

typedef struct
{
    #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
    uint32                    stHbbReceived_u32;                     /* list of all Hooked-SP which received stimuli-data */
    uint32                    stHbbExpected_u32;                     /* list of all Hooked SP which expect stimuli-data */
    #endif
    rba_SvbbEtk_Counter_tst   Raster_ast[RBA_SVBB_ETK_NUM_TRIGGER];  /* Raster-lost counter */
    #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
    uint8                     stSvbbEtkEnableOld_u8;                 /* Last value of rba_SvbbEtk_Enable_C */
    #endif
    #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
    uint8                     EtkBypEnaOld_u8;                       /* Last value of rba_SvbbEtk_EtkBypEna_C */
    #endif
}rba_SvbbEtk_State_tst;

typedef struct
{
    uint8               Control_u8;                       /* Bit0: TimeOut for PreSp occured
                                                             Bit1: TimeOut for PostSp occured
                                                             Bit2: Failed TriggerPre
                                                             Bit3: Failed TriggerPost
                                                          */
    uint8               ErrCntPre_u8;                     /* Number of Raster loses PreServicePoint */
    uint8               ErrCntPost_u8;                    /* Number of Raster loses PostServicePoint */
    uint8               FailedTriggerCounter_u8;          /* count how often a trigger is not set */
}rba_SvbbEtk_ControlVar_tst;




#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"
extern void rba_SvbbEtk_RevExtDistabReadV17 (const rba_SvbbEtk_ExtDistabHeader_tst* const AdrTabToEcu_cpcst,
                                             const uint32 CurrentCounter_cu32,
                                             const uint32 StimValuesAvailable_cu32
                                            );
#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"


#define  RBA_SVBB_START_SEC_SPDESC_32
#include "rba_Svbb_MemMap.h"
extern const rba_SvbbEtk_ServicePointDescriptor_tst  rba_SvbbEtk_ServicePointDescriptor_cast[RBA_SVBB_ETK_NUM_TRIGGER];
#define  RBA_SVBB_STOP_SEC_SPDESC_32
#include "rba_Svbb_MemMap.h"

#define  RBA_SVBB_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Svbb_MemMap.h"
extern rba_SvbbEtk_State_tst rba_SvbbEtk_State_st;
#define  RBA_SVBB_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Svbb_MemMap.h"


#define  RBA_SVBB_START_SEC_VAR_CLEARED_32
#include "rba_Svbb_MemMap.h"
/* Caution: In A2L-file this array is defined as array of uint32 */
extern rba_SvbbEtk_ControlVar_tst             rba_SvbbEtk_ControlVar[RBA_SVBB_ETK_NUM_TRIGGER];
extern uint32 rba_SvbbEtk_StartTicks_u32;
#define  RBA_SVBB_STOP_SEC_VAR_CLEARED_32
#include "rba_Svbb_MemMap.h"

#define  RBA_SVBB_START_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"
extern uint8 rba_SvbbEtk_StimDataReceived_au8[RBA_SVBB_ETK_NUM_TRIGGER];
#define  RBA_SVBB_STOP_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"



#define  RBA_SVBB_START_SEC_ETK_WRITE_8
#include "rba_Svbb_MemMap.h"
extern volatile uint8 rba_SvbbEtk_WriteBuf_vau8[RBA_SVBB_ETK_SIZE_WRITE_BUFFER];

#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
extern uint8 rba_SvbbEtk_StateOffSafeAfterReset_u8;
#endif

#define  RBA_SVBB_STOP_SEC_ETK_WRITE_8
#include "rba_Svbb_MemMap.h"

#define  RBA_SVBB_START_SEC_ETK_READ_8
#include "rba_Svbb_MemMap.h"
extern const volatile uint8 rba_SvbbEtk_ReadBuf_vau8[RBA_SVBB_ETK_SIZE_READ_BUFFER];
#define  RBA_SVBB_STOP_SEC_ETK_READ_8
#include "rba_Svbb_MemMap.h"



/* (RBA_SVBB_ETK_ENABLE != 0) */
#endif

/* RBA_SVBBETK_PRIV_H */
#endif


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
