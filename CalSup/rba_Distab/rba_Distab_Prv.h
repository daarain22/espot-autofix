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

#ifndef RBA_DISTAB_PRIV_H
#define RBA_DISTAB_PRIV_H


/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#define RBA_DISTAB_DISTAB17_CONFIG_TDM 1uL


/* Check if selected uC is supported */
# if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

# elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

# else
#  error "Machine family not supported"
# endif


# ifdef RBA_DISTAB_ENABLE

#  if (RBA_DISTAB_TYPE == RBA_DISTAB_V13)

/*
 **********************************************************************************************************************
 * Extern variable declarations - Distab13
 **********************************************************************************************************************
*/
#define RBA_DISTAB_START_SEC_VAR_CLEARED_8
#include RBA_DISTAB_MEMMAP_H
extern uint8 rba_Distab_stValid_au8[];                      /* must not be located in ED-RAM */
#define RBA_DISTAB_STOP_SEC_VAR_CLEARED_8
#include RBA_DISTAB_MEMMAP_H

/*
 **********************************************************************************************************************
 * Extern function declarations - Distab13
 **********************************************************************************************************************
*/
#define  RBA_DISTAB_START_SEC_CODE
#include RBA_DISTAB_MEMMAP_H
extern void rba_Distab_CheckV13(const rba_Distab_Info_tst* Distab_Info_pcst);
#define  RBA_DISTAB_STOP_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

/* (RBA_DISTAB_TYPE == RBA_DISTAB_V13) */
#  endif


#  if (RBA_DISTAB_TYPE == RBA_DISTAB_V17)

/*
 **********************************************************************************************************************
 * Extern variable declarations - Distab17
 **********************************************************************************************************************
*/
#define RBA_DISTAB_START_SEC_DATA_READ
#include RBA_DISTAB_MEMMAP_H
extern const uint32 rba_Distab_EvtList_cau32[RBA_DISTAB_NUM_RASTER + 1];
extern const uint32 rba_Distab_EvtCfgArea_cau32[RBA_DISTAB_EVENTCONFIGAREA_SIZE];
#define RBA_DISTAB_STOP_SEC_DATA_READ
#include RBA_DISTAB_MEMMAP_H

#define RBA_DISTAB_START_SEC_TBM_WRITE
#include RBA_DISTAB_MEMMAP_H
#   if (RBA_DISTAB_TBM_ENABLE == STD_ON)
extern uint32 rba_Distab_TBMTrigger_u32;
#   endif
#define RBA_DISTAB_STOP_SEC_TBM_WRITE
#include RBA_DISTAB_MEMMAP_H

#   if ( RBA_DISTAB_WRITE_LOC == RBA_DISTAB_WRITE_LOCAL )
#define RBA_DISTAB_START_SEC_TBM_WRITE
#   else
/* RBA_DISTAB_WRITE_LOC == EDRAM */
#define RBA_DISTAB_START_SEC_DATA_WRITE
#   endif
#include RBA_DISTAB_MEMMAP_H
extern uint32 rba_Distab_EvtOutputArea_au32[RBA_DISTAB_EVENTOUTPUTAREA_SIZE];
#   if (RBA_DISTAB_WRITE_LOC == RBA_DISTAB_WRITE_LOCAL)
#define RBA_DISTAB_STOP_SEC_TBM_WRITE
#   else
/* RBA_DISTAB_WRITE_LOC == EDRAM */
#define RBA_DISTAB_STOP_SEC_DATA_WRITE
#   endif
#include RBA_DISTAB_MEMMAP_H

/*
 **********************************************************************************************************************
 * Extern function declarations - Distab17
 **********************************************************************************************************************
*/
#define  RBA_DISTAB_START_SEC_CODE
#include RBA_DISTAB_MEMMAP_H
extern void rba_Distab_CopyV17(const rba_Distab_EvtCfgV17_tst* EvtCfgStackV17_pcst, const uint32* adMeasure_pcu32,
                               uint32 adChannel_u32);
extern void rba_Distab_CopyV17Asm(const rba_Distab_EvtCfgV17_tst* EvtCfgStackV17_pcst, const uint32* adMeasure_pcu32,
                                  uint32 adChannel_u32);
extern void rba_Distab_WriteTrigger (uint16 Trigger_u16);
#define  RBA_DISTAB_STOP_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

/*
 **********************************************************************************************************************
 * Inline Function Definitions - Distab17
 **********************************************************************************************************************
*/
/* MR12 RULE 2.7 VIOLATION: Function parameters xDest_pu32, xSrc_pcu32 are used in asm code */
LOCAL_INLINE void rba_Distab_Copy128(uint32* xDest_pu32, const uint32* xSrc_pcu32);
LOCAL_INLINE void rba_Distab_Copy128(uint32* xDest_pu32, const uint32* xSrc_pcu32)
{
#   if ((RBA_DISTAB_ASMCOPY_ENABLE == STD_ON) || (RBA_DISTAB_TESTCOMPILE == STD_ON) )
#    if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    rba_Distab_uint64 xTemp0_u64;
    rba_Distab_uint64 xTemp1_u64;
    asm volatile( "         \n\
        ld.d   %A0,[%3+]8   \n\
        ld.d   %A1,[%3+]8   \n\
        st.d   [%2+]8,%A0   \n\
        st.d   [%2+]8,%A1   \n\
        " : "=d"(xTemp0_u64), "=d"(xTemp1_u64), "+a"(xDest_pu32), "+a"(xSrc_pcu32) : : "memory");
        /*       0                 1                 2                 3         */
#    elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    /* use r28, r29, r30 and r31 for copying 128 bit data in one shot */
    asm volatile(" e_lmw    %%r28,0(%1)  \n\
                   e_stmw   %%r28,0(%0)  \n\
                 " : "+wr"(xDest_pu32), "+wr"(xSrc_pcu32) : : "r0", "r28", "r29", "r30", "r31", "memory");
                  /*       0                 1        */
                  /* r0 must be clobbered, because it must not be used for load/store instructions */
#    else
#     error "Machine family not supported"
#    endif

#   else
    /* C-Implementation */
    rba_Distab_uint64 xTemp0_u64;
    rba_Distab_uint64 xTemp1_u64;
    /* MR12 VIOLATION: Cast must place here to ensure the optimised 64Bit access. */
    xTemp0_u64 = *((const rba_Distab_uint64*) xSrc_pcu32);
    xSrc_pcu32 += 2;
    /* MR12 VIOLATION: Cast must place here to ensure the optimised 64Bit access. */
    xTemp1_u64 = *((const rba_Distab_uint64*) xSrc_pcu32);
    /* MR12 VIOLATION: Cast must place here to ensure the optimised 64Bit access. */
    *((rba_Distab_uint64*) xDest_pu32) = xTemp0_u64;
    xDest_pu32 += 2;
    /* MR12 VIOLATION: Cast must place here to ensure the optimised 64Bit access. */
    *((rba_Distab_uint64*) xDest_pu32) = xTemp1_u64;

    /* ((RBA_DISTAB_ASMCOPY_ENABLE == STD_ON) || (RBA_DISTAB_TESTCOMPILE == STD_ON) ) */
#   endif
    return;
}

/* (RBA_DISTAB_TYPE == RBA_DISTAB_V17) */
#  endif

/* RBA_DISTAB_ENABLE */
# endif

/* RBA_DISTAB_PRIV_H */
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
