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

/*!
 * \rba_comp rba_Distab
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_Distab.h"
#include "Mcu.h" /* required by rba_Distab_Prv.h */
#include "rba_BswSrv.h"
#include "rba_Reg.h" /* required by rba_Distab_Prv.h */
#include "rba_Distab_Prv.h"

#ifdef RBA_DISTAB_ENABLE

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Function definitions
 **********************************************************************************************************************
*/


#define  RBA_DISTAB_START_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

# if (RBA_DISTAB_TYPE == RBA_DISTAB_V17)
#  if ((RBA_DISTAB_ASMCOPY_ENABLE == STD_ON) || (RBA_DISTAB_TESTCOMPILE == STD_ON) )
/**
 ***************************************************************************************************
 * rba_Distab_CopyV17 - copy measurement data
 *
 * copy measurement data
 *
 * \param   const uint32   Index to Event config in Event list
 * \return  void
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
/* MR12 RULE 2.7 VIOLATION: Function parameter adMeasure_pcu32 is used in asm code */
void rba_Distab_CopyV17Asm(const rba_Distab_EvtCfgV17_tst* EvtCfgStackV17_pcst, const uint32* adMeasure_pcu32,
                           uint32 adChannel_u32)
{
    /* Check EvtCfgStackV17_pcst and adChannel_u32 is not NULL is done before */

    /* Display table measurement: copy data */
    /* Triggered direct measurement: all numElement = 0 */
    uint32 numElement64_u32 = EvtCfgStackV17_pcst->numElement64_u16;
    uint32 numElement32_u32 = EvtCfgStackV17_pcst->numElement32_u16;
    uint32 numElement16_u32 = EvtCfgStackV17_pcst->numElement16_u16;
    uint32 numElement8_u32  = EvtCfgStackV17_pcst->numElement8_u16;

#   if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    /* MISRA RULE 11.3 VIOLATION: Cast must place here.
       MR12 RULE 11.4 VIOLATION: Cast must place here.
       Address is stored as value to move address forward for different data types after copy action.
	   Mostly used by JDP implementation but because of compatibility reason cast here necessary  */
    void* Channel_pv = (void*)adChannel_u32;
    /* 64 Bit Data */
    while(numElement64_u32 > 0uL)
    {
        asm volatile("              \n\
            ld.a   %%a15,[%1+]4     \n\
            ld.d   %%e14,[%%a15]0   \n\
            st.d   [%0+]8,%%e14     \n\
            " : "+wa"(Channel_pv), "+wa"(adMeasure_pcu32) : : "a15", "d14", "d15", "memory");
              /*       0                  1        */
        numElement64_u32--;
    }

    /* 32 Bit Data */
    if(numElement32_u32 > 0uL)
    {
        while(numElement32_u32 > 3uL)
        {
            asm volatile(" \n\
                ld.da   %%a12,[%1+]8       \n\
                ld.da   %%a14,[%1+]8       \n\
                ld.w    %%d12,[%%a12]      \n\
                ld.w    %%d13,[%%a13]      \n\
                ld.w    %%d14,[%%a14]      \n\
                ld.w    %%d15,[%%a15]      \n\
                st.d   [%0+]8,%%e12        \n\
                st.d   [%0+]8,%%e14        \n\
               " : "+wa"(Channel_pv), "+wa"(adMeasure_pcu32) : : "a12", "a13", "a14", "a15", "d12", "d13", "d14", "d15", "memory");
                /*       0                 1         */
            numElement32_u32-=4uL;
        }
        while(numElement32_u32 > 0uL)
        {
            asm volatile("              \n\
                ld.a   %%a15,[%1+]4     \n\
                ld.w   %%d15,[%%a15]    \n\
                st.w   [%0+]4,%%d15     \n\
                " : "+wa"(Channel_pv), "+wa"(adMeasure_pcu32) : : "a15", "d15", "memory");
            numElement32_u32--;
        }
    }
    /* 16 Bit Data */
    if(numElement16_u32 > 0uL)
    {
        while(numElement16_u32 > 3uL)
        {
            asm volatile(" \n\
                ld.da   %%a12,[%1+]8       \n\
                ld.da   %%a14,[%1+]8       \n\
                ld.h    %%d12,[%%a12]  # ld.h generates smaller code than ld.hu. Replacement is possible, because leading bits are removed later  \n\
                ld.h    %%d13,[%%a13]  # ld.h generates smaller code than ld.hu. Replacement is possible, because leading bits are removed later  \n\
                ld.h    %%d14,[%%a14]  # ld.h generates smaller code than ld.hu. Replacement is possible, because leading bits are removed later  \n\
                ld.h    %%d15,[%%a15]  # ld.h generates smaller code than ld.hu. Replacement is possible, because leading bits are removed later  \n\
                insert  %%d15, %%d14, %%d15, 16, 16  # merge 16 bit data        \n\
                insert  %%d14, %%d12, %%d13, 16, 16  # merge 16 bit data        \n\
                st.d   [%0+]8,%%e14        \n\
               " : "+wa"(Channel_pv), "+wa"(adMeasure_pcu32) : : "a12", "a13", "a14", "a15", "d12", "d13", "d14", "d15", "memory");
                /*       0                 1         */
            numElement16_u32 -= 4uL;
        }
        while(numElement16_u32 > 0uL)
        {
            asm volatile("              \n\
                ld.a   %%a15,[%1+]4     \n\
                ld.h   %%d15,[%%a15]  # ld.h generates smaller code than ld.hu. Replacement is possible, because leading bits are removed later  \n\
                st.h   [%0+]2,%%d15     \n\
                " : "+wa"(Channel_pv), "+wa"(adMeasure_pcu32) : : "a15", "d15", "memory");
            numElement16_u32--;
        }
    }
    /* 8 Bit Data */
    if(numElement8_u32 > 0uL)
    {
        while(numElement8_u32 > 3uL)
        {
            asm volatile(" \n\
                ld.da   %%a12,[%1+]8       \n\
                ld.da   %%a14,[%1+]8       \n\
                ld.bu   %%d12,[%%a12]      \n\
                ld.bu   %%d13,[%%a13]      \n\
                insert  %%d13, %%d12, %%d13,  8,  8  # merge 8 bit data        \n\
                ld.bu   %%d14,[%%a14]      \n\
                ld.bu   %%d15,[%%a15]      \n\
                insert  %%d15, %%d14, %%d15,  8,  8  # merge 8 bit data        \n\
                insert  %%d15, %%d13, %%d15, 16, 16  # merge 16 bit data        \n\
                st.w   [%0+]4,%%d15        \n\
               " : "+wa"(Channel_pv), "+wa"(adMeasure_pcu32) : : "a12", "a13", "a14", "a15", "d12", "d13", "d14", "d15", "memory");
                /*       0                 1         */
            numElement8_u32-=4uL;
        }
        while(numElement8_u32 > 0uL)
        {
            asm volatile("              \n\
                ld.a   %%a15,[%1+]4     \n\
                ld.bu  %%d15,[%%a15]    \n\
                st.b   [%0+]1,%%d15     \n\
                " : "+wa"(Channel_pv), "+wa"(adMeasure_pcu32) : : "a15", "d15", "memory");
            numElement8_u32--;
        }
    }
#   elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    /* Power architecture only supports pre-increment during load. Initial decrement is required for optimized mix of C-Code and assembler */
    adMeasure_pcu32--;

    /* 64 Bit Data */
    while(numElement64_u32 > 0uL)
    {
        asm volatile("               \n\
            e_lwzu   %%r31,4(%1)     \n\
            e_lmw    %%r30,0(%%r31)  \n\
            e_stmw   %%r30,0(%0)     \n\
            " : "+wr"(adChannel_u32), "+wr"(adMeasure_pcu32) : : "r0", "r30", "r31", "memory");
              /*       0                  1        */
              /* r0 must be clobbered, because it must not be used for load/store addresses */
        adChannel_u32 += 8uL;
        numElement64_u32--;
    }

    /* 32 Bit Data */
    if(numElement32_u32 > 0uL)
    {
        while(numElement32_u32 > 3uL)
        {
            asm volatile(" \n\
                e_lmw    %%r28,4(%1)         # load next 4 pointer, fix offset for 4 byte pre-increment \n\
                se_lwz   %%r28,0(%%r28)      # replace pointer by data \n\
                se_lwz   %%r29,0(%%r29)      # replace pointer by data \n\
                se_lwz   %%r30,0(%%r30)      # replace pointer by data \n\
                se_lwz   %%r31,0(%%r31)      # replace pointer by data \n\
                e_stmw   %%r28,0(%0)         # write data              \n\
               " : "+wr"(adChannel_u32), "+wr"(adMeasure_pcu32) : : "r0", "r28", "r29", "r30", "r31", "memory");
                /*       0                  1        */
                /* r0 must be clobbered, because it must not be used for load/store addresses */
            adChannel_u32 += 16uL;
            adMeasure_pcu32 +=4uL;
            numElement32_u32-=4uL;
        }
        while(numElement32_u32 > 0uL)
        {
            /* MISRA RULE 11.3 VIOLATION: Cast must place here.
             * MR12 RULE 11.4 VIOLATION: Cast must place here.
             * Address is stored as value to move address forward for different data types after copy action. */
            adMeasure_pcu32++;
            *(uint32*)adChannel_u32 = *(uint32*)*adMeasure_pcu32;
            adChannel_u32 += 4uL;
            numElement32_u32--;
        }
    }
    /* 16 Bit Data */
    if(numElement16_u32 > 0uL)
    {
        while(numElement16_u32 > 3uL)
        {
            asm volatile(" \n\
                e_lmw    %%r28,4(%1)         # load next 4 pointer, fix offset for 4 byte pre-increment \n\
                se_lhz   %%r28,0(%%r28)      # replace pointer by data \n\
                se_lhz   %%r29,0(%%r29)      # replace pointer by data \n\
                rlwimi   %%r29,%%r28,16,0,15 # merge 16 bit data       \n\
                se_lhz   %%r30,0(%%r30)      # replace pointer by data \n\
                se_lhz   %%r31,0(%%r31)      # replace pointer by data \n\
                rlwimi   %%r31,%%r30,16,0,15 # merge 16 bit data       \n\
                se_mr    %%r30,%%r29         # move data for stmw      \n\
                e_stmw   %%r30,0(%0)         # write data              \n\
               " : "+wr"(adChannel_u32), "+wr"(adMeasure_pcu32) : : "r0", "r28", "r29", "r30", "r31", "memory");
                /*       0                  1        */
                /* r0 must be clobbered, because it must not be used for load/store addresses */
            adChannel_u32 += 8uL;
            adMeasure_pcu32 +=4uL;
            numElement16_u32-=4uL;
        }
        while(numElement16_u32 > 0uL)
        {
            /* MISRA RULE 11.3 VIOLATION: Cast must place here.
             * MR12 RULE 11.4 VIOLATION: Cast must place here.
             * Address is stored as value to move address forward for different data types after copy action. */
            adMeasure_pcu32++;
            *(uint16*)adChannel_u32 = *(uint16*)*adMeasure_pcu32;
            adChannel_u32 += 2uL;
            numElement16_u32--;
        }
    }
    /* 8 Bit Data */
    if(numElement8_u32 > 0uL)
    {
        while(numElement8_u32 > 3uL)
        {
            asm volatile(" \n\
                e_lmw    %%r28,4(%1)         # load next 4 pointer, fix offset for 4 byte pre-increment \n\
                se_lbz   %%r28,0(%%r28)      # replace pointer by data \n\
                se_lbz   %%r29,0(%%r29)      # replace pointer by data \n\
                rlwimi   %%r29,%%r28,8,0,23   # merge 8 bit data        \n\
                se_lbz   %%r30,0(%%r30)      # replace pointer by data \n\
                se_lbz   %%r31,0(%%r31)      # replace pointer by data \n\
                rlwimi   %%r31,%%r30,8,0,23   # merge 8 bit data        \n\
                se_sth   %%r29,0(%0)         # write 16 bit data       \n\
                se_sth   %%r31,2(%0)         # write 16 bit data       \n\
               " : "+wr"(adChannel_u32), "+wr"(adMeasure_pcu32) : : "r0", "r28", "r29", "r30", "r31", "memory");
                /*       0                  1        */
                /* r0 must be clobbered, because it must not be used for load/store addresses */
            adChannel_u32 += 4uL;
            adMeasure_pcu32 +=4uL;
            numElement8_u32-=4uL;
        }
        while(numElement8_u32 > 0uL)
        {
            /* MISRA RULE 11.3 VIOLATION: Cast must place here.
             * MR12 RULE 11.4 VIOLATION: Cast must place here.
             * Address is stored as value to move address forward for different data types after copy action. */
            adMeasure_pcu32++;
            *(uint8*)adChannel_u32 = *(uint8*)*adMeasure_pcu32;
            adChannel_u32 += 1uL;
            numElement8_u32--;
        }
    }
#   else
#    error "machine family not supported"
#   endif

    return;
}
/* ((RBA_DISTAB_ASMCOPY_ENABLE == STD_ON) || (RBA_DISTAB_TESTCOMPILE == STD_ON) ) */
#  endif
/* (RBA_DISTAB_TYPE == RBA_DISTAB_V17) */
# endif

#define  RBA_DISTAB_STOP_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

/* RBA_DISTAB_ENABLE */
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
