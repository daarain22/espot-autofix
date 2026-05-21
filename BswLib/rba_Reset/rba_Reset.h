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
 *********************************************************************************************************************
 * \moduledescription
 *              global header file for reset functions
 *
 * \scope           API
 *********************************************************************************************************************
 */
#ifndef RBA_RESET_H
#define RBA_RESET_H

/* includes */
#include "Std_Types.h"
#include "rba_Reset_Cfg.h"
#include "rba_MemLay_Types.h"
#include "rba_MemLay_Defines.h"


/* Vendor and module identification */
#define RBA_RESET_VENDOR_ID   (6)
#define RBA_RESET_MODULE_ID   (255)
#define RBA_RESET_INSTANCE_ID (0)

/* Autosar version information */
#define RBA_RESET_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_RESET_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_RESET_AR_RELEASE_REVISION_VERSION (2)

/* short functional reset mode */
#define RESET_SHFCTRST_MODE             0x0uL
/* sw destructive reset mode */
#define RESET_SWDESTRST_MODE            0xABCD1234uL

/* value if loopcondition are true */
#define RESET_LOOPCOND_TRUE    0xDA


typedef unsigned long long   uint64_reset;

/* typedefs */
/* typedef for reset structure for application */
typedef struct
{
    uint64_reset TiStampCurr_u64;                                             /* timestamp of current SoftwareReset */
    uint32 Loc_u32;                                                       /* location where the reset was triggered */
    uint32 UserValue_u32;                                            /* user defined vaule, free for individual use */
    rba_Reset_Id_ten Id_en;                                                                             /* reset id */
    rba_Reset_Grp_ten  Grp_en;                                                                    /* reset group id */
    uint8  CntrRst_u8;                                       /* count the number of reset since last power on reset */
} rba_Reset_ApplEnv_tst;

/* typedef for reset version, protected RAM initialisation, safety switch off */
typedef struct
{
    rba_Reset_RAMClrAreas_ten RAMArea2Clr_en;                 /* RAM area which should be cleared. Used from MemLay */
    uint16 Version_u16;                                                                /* reset version of BootCtrl */
    uint16 WDTShutOff_u16;                                          /* marker for switching off ECU within BootCtrl */
    uint16 WDTShutOffCmpl_u16;                                               /* complement of WDTShutOff_u16 marker */
}rba_Reset_AddInfo_tst;

/* typedef for extended reset history buffer */
typedef struct
{
    rba_Reset_Id_ten    ResetId_en;                                                                     /* reset id */
    uint16              Cntr_u16;                                              /* count the number special reset id */
    uint32              Addr_u32;                                             /* location where reset was triggered */
}rba_Reset_ExtHistBuf_tst;

/* variables */
/* variable in PORST-RAM-area which stores the last reset causes */
/* reset history buffer */
RBA_MEMLAY_USE_PORSTRAM (extern rba_Reset_Id_ten, rba_Reset_HistBuf_a[RBA_RESET_HISTBUF_SIZE]);
/* extended reset history buffer */
RBA_MEMLAY_USE_PORSTRAM (extern rba_Reset_ExtHistBuf_tst, rba_Reset_ExtHistBuf_ast[RBA_RESET_EXTHISTBUF_SIZE]);

/* pointer to addtional reset information in FIX-RAM */
RBA_MEMLAY_USE_FIRSTAVAILABLE(extern rba_Reset_AddInfo_tst,*rba_Reset_AddInfo_pst);


#define RBA_RESET_START_SEC_VAR_CLEARED_32
#include "rba_Reset_MemMap.h"
extern rba_Reset_ApplEnv_tst rba_Reset_ApplEnv_st;             /* includes special environments of the actual reset */
#define RBA_RESET_STOP_SEC_VAR_CLEARED_32
#include "rba_Reset_MemMap.h"


/* Start MemMap for default code */
#define RBA_RESET_START_SEC_DEFAULT_CODE
#include "rba_Reset_MemMap.h"

/* prototype declaration for functions */
extern void rba_Reset_Init(void);
extern void rba_Reset_SetWdogMarker(void);
extern void rba_Reset_Monitor_Ini(void);
extern void rba_Reset_Monitor_Proc(void);
extern void rba_Reset_Monitor_Shutdown(void);
extern void rba_Reset_Request(rba_Reset_Grp_ten dResetGrp_en,
                              rba_Reset_Id_ten dResetIdentifier_en,
                              uint32 dUserDefined_u32);
extern boolean rba_Reset_SoftResetDetected(void);
extern rba_Reset_Id_ten rba_Reset_GetResetReason(void);
extern rba_Reset_DemEvent_ten rba_Reset_GetDemEvent(void);
extern uint8 rba_Reset_GetResetCounter(void);


/* Start MemMap for default code */
#define RBA_RESET_STOP_SEC_DEFAULT_CODE
#include "rba_Reset_MemMap.h"
/* ***************************** */


/**
 ***********************************************************************************************************************
 * rba_Reset_ClrRAMInitInfo -
 * This function clears the information about the RAM areas which should be cleared.
 *
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
LOCAL_INLINE void rba_Reset_ClrRAMInitInfo(void)
{
   if(rba_Reset_AddInfo_pst != NULL_PTR)
   {
       rba_Reset_AddInfo_pst->RAMArea2Clr_en = RBA_RESET_NOTHING;
   }
}

/**
 ***********************************************************************************************************************
 * rba_Reset_RAMInitInfo -
 * This function returns information about the reset. Due to that parts of RAM can be cleared or not.
 *
 *
 * \param           none
 * \return          rba_Reset_RAMClrAreas_ten
 *                  RBA_RESET_NOTHING:      nothing should be cleared
 *                  RBA_RESET_PORST_AREA:   PORST handling
 *                  RBA_RESET_SWR_AREA:     SWReset handling
 *                  RBA_RESET_TRAPHWR_AREA: Trap/HWReset handling
 *                  RBA_RESET_PORST_SIMU_AREA: PowerOnSimu reset handling
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
LOCAL_INLINE rba_Reset_RAMClrAreas_ten rba_Reset_RAMInitInfo(void)
{
    rba_Reset_RAMClrAreas_ten retVal = RBA_RESET_NOTHING;

    if(rba_Reset_AddInfo_pst != NULL_PTR)
    {
        retVal = rba_Reset_AddInfo_pst->RAMArea2Clr_en;
    }
    return(retVal);
}


/* compatibility define -> in first version of rba_Reset a special function for SoftReset was provided */
#define rba_Reset_SoftReset rba_Reset_Request


#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
