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
 * \rba_comp rba_Mpu
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Mpu.h"
#include "rba_Mpu_Prv.h"
#include "rba_Mpu_Cfg.h"
#include "rba_Emm.h"
#include "rba_Reg.h"
#include "rba_BswSrv.h"     // MPU special function register

#if ((MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1))

#include RBA_REG_SMPU_H     // SMPU hardware specific addressing inclusion

#if((MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV4_C2) && ((RBA_MPU_CACHE_CFG == 0x2u) || (RBA_MPU_CACHE_CFG == 0x3u)))
/* only needed for JDP dev4 Cut2.0A !!! */
/* makro to publicize the linker label to the header file*/
/* MR12 RULE 8.5 VIOLATION: would be set in a separate header file for the future */
RBA_MEMLAY_USE_LABEL (extern uint8, __MONITOR_CODE_START[]);
/* MR12 RULE 8.5 VIOLATION: would be set in a separate header file for the future */
RBA_MEMLAY_USE_LABEL (extern uint8, __MONITOR_CODE_END[]);
/* MR12 RULE 8.5 VIOLATION: would be set in a separate header file for the future */
RBA_MEMLAY_USE_LABEL (extern uint8, __MO_DATACYCLICCHECK_START[]);
/* MR12 RULE 8.5 VIOLATION: would be set in a separate header file for the future */
RBA_MEMLAY_USE_LABEL (extern uint8, __MO_DATACYCLICCHECK_END[]);
/* ************************************ */
#endif


#define RBA_MPU_START_SEC_VAR_CLEARED_8
#include "rba_Mpu_MemMap.h"

static uint8 rba_Mpu_CrossbarMpuDisableFlag_u8;

#define RBA_MPU_STOP_SEC_VAR_CLEARED_8
#include "rba_Mpu_MemMap.h"

/* Start MemMap for default code */
#define RBA_MPU_START_SEC_DEFAULT_CODE
#include "rba_Mpu_MemMap.h"
/* ***************************** */

/**
 ***************************************************************************************************
 * \brief sets the core MPU configuration
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function sets the core MPU configuration for data cacheable.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Mpu_EnableCoreMpu();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Mpu_SetCoreMpuCfg(void)
{
    RBA_BSWSRV_JDP_MSYNC();
    RBA_BSWSRV_JDP_ISYNC();

    /* monitoring instruction and data cache disable */
#if((MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV4_C2) && ((RBA_MPU_CACHE_CFG == 0x2u) || (RBA_MPU_CACHE_CFG == 0x3u)))

    Mcu_Rb_ChipId_tst ChipId_st;

    /* needed to remove compiler warning */
    (void)__MONITOR_CODE_START;
    (void)__MONITOR_CODE_END;
    (void)__MO_DATACYCLICCHECK_START;
    (void)__MO_DATACYCLICCHECK_END;

    /* check for JDP Dev4 Cut2.0A and safety core */
    Mcu_Rb_GetChipId(&ChipId_st);
    /* MR12 RULE 13.5 VIOLATION: called function has no side effects */
    if(((ChipId_st.MIDR1.MAJOR_MASK == 1) && (ChipId_st.MIDR1.MINOR_MASK == 0)) && (rba_BswSrv_GetPhysCore() == 0x0u))
    {
        /* first instruction area */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1000F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x089FFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x00000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* second instruction area */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1010F30u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, ((uint32)__MONITOR_CODE_START) - 1u);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x08A00000u);     // MAS3     --> instruction region needed

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* third instruction area */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1020F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, __MONITOR_CODE_END);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, __MONITOR_CODE_START);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* fourth instruction area */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1030F30u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x09FFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, ((uint32)__MONITOR_CODE_END) + 1u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* fifth instruction area */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1040F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xFFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x0A000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* ************************************************************************************************* */

        /* first data area */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0000F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x089FFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x00000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

#if(RBA_MPU_CACHE_CFG == 0x2)   //0x2 im MPU0CFG = Indicates that MPU0 contains six dedicated Instruction entries
        /* second data area */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0010F30u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, ((uint32)__MO_DATACYCLICCHECK_START) - 1);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x08A00000u);     // MAS3     --> data region needed!!!

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* third data area */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0020F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, __MO_DATACYCLICCHECK_END);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, __MO_DATACYCLICCHECK_START);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* forth data area */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0030F30u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x09FFFFFFu);     // MAS2     --> data region needed
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, ((uint32)__MO_DATACYCLICCHECK_END) + 1);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* fifth data area */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0040F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xEFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x0A000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* sixth area for guarded bit */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0050F3Au);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xFFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0xF0000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers
/* (RBA_MPU_CACHE_CFG == 0x3) */
#else
/* ************************** */
        /* second data section --> cached memory region */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0010F30u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x09FFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x08A00000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* third data section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0020F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xEFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x0A000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* peripheral area for guarded bit */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0030F3Au);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xFFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0xF0000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers
/* (RBA_MPU_CACHE_CFG == 0x2) */
#endif
/* ************************** */

    }
    else        // config for the other cores
    {
        /* first instruction section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1000F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x089FFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x00000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* second instruction section --> cached memory region */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1010F30u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x09FFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x08A00000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* third instruction section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1020F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xFFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x0A000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* ************************************************************************************************* */

        /* first data section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0000F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x089FFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x00000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* second data section --> cached memory region */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0010F30u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x09FFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x08A00000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* third data section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0020F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xEFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x0A000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* peripheral area for guarded bit */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0030F3Au);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xFFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0xF0000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

    }

    /* for: all JDP Dev3, all JDP Dev4 expect JDP Dev4 Cut2.0A if the cache should be not disabled */
#elif((MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV2_ALL) && (RBA_MPU_CACHE_CFG == 0x1))
    /* first instruction section */
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1000F38u);     // MAS0
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x089FFFFFu);     // MAS2
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x00000000u);     // MAS3

    RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

    /* second instruction section --> cached memory region */
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1010F30u);     // MAS0
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x09FFFFFFu);     // MAS2
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x08A00000u);     // MAS3

    RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

    /* third instruction section */
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1020F38u);     // MAS0
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xFFFFFFFFu);     // MAS2
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x0A000000u);     // MAS3

    RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

    /* ************************************************************************************************* */

    /* first data section */
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0000F38u);     // MAS0
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x089FFFFFu);     // MAS2
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x00000000u);     // MAS3

    RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

    /* second data section --> cached memory region */
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0010F30u);     // MAS0
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x09FFFFFFu);     // MAS2
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x08A00000u);     // MAS3

    RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

    /* third data section */
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0020F38u);     // MAS0
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xEFFFFFFFu);     // MAS2
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x0A000000u);     // MAS3

    RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

    /* peripheral area for guarded bit */
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0030F3Au);     // MAS0
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xFFFFFFFFu);     // MAS2
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0xF0000000u);     // MAS3

    RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

#elif(MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
    if(rba_BswSrv_GetPhysCore() == 0x2u)     /* JDP Dev2 peripheral core has only 8 shared regions */
    {
        /* first instruction section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1800F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x089FFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x00000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* second instruction section --> cached memory region */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1810F30u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x09FFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x08A00000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* third instruction section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1820F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xFFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x0A000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* ************************************************************************************************* */

        /* first data section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0830F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x089FFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x00000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* second data section --> cached memory region */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0840F30u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x09FFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x08A00000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* third data section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0850F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xEFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x0A000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* peripheral area for guarded bit */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0860F3Au);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xFFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0xF0000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers
    }
    else
    {
        /* first instruction section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1000F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x089FFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x00000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* second instruction section --> cached memory region */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1010F30u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x09FFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x08A00000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* third instruction section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA1020F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xFFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x0A000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* ************************************************************************************************* */

        /* first data section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0000F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x089FFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x00000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* second data section --> cached memory region */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0010F30u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0x09FFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x08A00000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* third data section */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0020F38u);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xEFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0x0A000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers

        /* peripheral area for guarded bit */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, 0xA0030F3Au);     // MAS0
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS1, 0x00000000u);     // MAS1
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS2, 0xFFFFFFFFu);     // MAS2
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS3, 0xF0000000u);     // MAS3

        RBA_MPU_WE();   // write the MASx register values to the core MPU configuration registers
    }

#else

#error "This region should never be reached!!!"

#endif


}

/**
 ***************************************************************************************************
 * \brief read back core MPU configuration
 *
 * \param[in,out]   void
 *
 * \retval  rba_Mpu_MasValues_st   structure with the configuration values of the core MPU
 *
 * This function reads back the core MPU configuration.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Mpu_MasValues_tst rba_Mpu_MasValues_st;
 *
 *      rba_Mpu_MasValues_st = rba_Mpu_ReadCoreMpuCfg();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
rba_Mpu_MasValues_tst rba_Mpu_ReadCoreMpuCfg(void)
{
    rba_Mpu_MasValues_tst rba_Mpu_MasValues_st;
    uint32 index_u32;
    uint32 mas0Value1_u32;
    uint32 mas0Value2_u32;

    /* ***** read back MPU configuration ***** */

    RBA_BSWSRV_JDP_MSYNC();
    RBA_BSWSRV_JDP_ISYNC();

    RBA_MPU_SYNC();

    /* read instruction config */
    mas0Value1_u32 = 0x21000000u;     // initial value for instruction
                                      //  0x21000000 means  Select MPU (SEL = 10) and choose Instruction Area (INST = 1)
    for(index_u32 = 0; index_u32 < RBA_MPU_MAX_INST_REGIONS; index_u32++)
    {
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, mas0Value1_u32);      // MAS0

        RBA_MPU_RE();

        /* check for valid entry */
        /* MR12 RULE 1.2, 9.1 VIOLATION: statement expression is required by function */
        if((RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS0) & 0x80000000u) == 0x80000000u) // check if MAS0 has a valid MPU entry
        {
            /* MR12 RULE 1.2 VIOLATION: statement expression is required by function */
            rba_Mpu_MasValues_st.instCfg_ast[index_u32].cpuMas0_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS0);       // MAS0
            rba_Mpu_MasValues_st.instCfg_ast[index_u32].cpuMas1_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS1);       // MAS1
            rba_Mpu_MasValues_st.instCfg_ast[index_u32].cpuMas2_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS2);       // MAS2
            rba_Mpu_MasValues_st.instCfg_ast[index_u32].cpuMas3_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS3);       // MAS3
        }
        else
        {
            rba_Mpu_MasValues_st.instCfg_ast[index_u32].cpuMas0_u32 = 0x0u;        // MAS0
            rba_Mpu_MasValues_st.instCfg_ast[index_u32].cpuMas1_u32 = 0x0u;        // MAS1
            rba_Mpu_MasValues_st.instCfg_ast[index_u32].cpuMas2_u32 = 0x0u;        // MAS2
            rba_Mpu_MasValues_st.instCfg_ast[index_u32].cpuMas3_u32 = 0x0u;        // MAS3
        }

        mas0Value1_u32 = mas0Value1_u32 + 0x00010000u;       // increment ESEL for next entry
    }

    /* read data config */
    mas0Value1_u32 = 0x20000000u;     // initial value for data
                                      //   0x20000000 means Select MPU (SEL = 00) - choose data area
    for(index_u32 = 0; index_u32 < RBA_MPU_MAX_DATA_REGIONS; index_u32++)
    {
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, mas0Value1_u32);      // MAS0

        RBA_MPU_RE();

        /* check for valid entry */
        /* MR12 RULE 1.2, 9.1 VIOLATION: statement expression is required by function */
        if((RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS0) & 0x80000000u) == 0x80000000u)
        {
            /* MR12 RULE 1.2 VIOLATION: statement expression is required by function */
            rba_Mpu_MasValues_st.dataCfg_ast[index_u32].cpuMas0_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS0);       // MAS0
            rba_Mpu_MasValues_st.dataCfg_ast[index_u32].cpuMas1_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS1);       // MAS1
            rba_Mpu_MasValues_st.dataCfg_ast[index_u32].cpuMas2_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS2);       // MAS2
            rba_Mpu_MasValues_st.dataCfg_ast[index_u32].cpuMas3_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS3);       // MAS3
        }
        else
        {
            rba_Mpu_MasValues_st.dataCfg_ast[index_u32].cpuMas0_u32 = 0x0u;        // MAS0
            rba_Mpu_MasValues_st.dataCfg_ast[index_u32].cpuMas1_u32 = 0x0u;        // MAS1
            rba_Mpu_MasValues_st.dataCfg_ast[index_u32].cpuMas2_u32 = 0x0u;        // MAS2
            rba_Mpu_MasValues_st.dataCfg_ast[index_u32].cpuMas3_u32 = 0x0u;        // MAS3
        }

        mas0Value1_u32 = mas0Value1_u32 + 0x00010000u;       // increment ESEL for next entry
    }

    /* read shared config */
    mas0Value1_u32 = 0x21800000u;    // initial value for shared instruction
                                     // 2=SEL MPU, 1 = Instruction config, 8=Shared Entry Select = 1
    mas0Value2_u32 = 0x20800000u;    // initial value for shared data
                                     // 2=SEL MPU, 0 = Data config, 8=Shared Entry Select = 1
    for(index_u32 = 0; index_u32 < RBA_MPU_MAX_SHD_REGIONS; index_u32++)
    {
        /* check shared instruction */
        RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, mas0Value1_u32);      // MAS0

        RBA_MPU_RE();

        /* check for valid entry */
        /* MR12 RULE 1.2, 9.1 VIOLATION: statement expression is required by function */
        if((RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS0) & 0x80000000u) == 0x80000000u)
        {
            /* MR12 RULE 1.2, 2.2 VIOLATION: statement expression is required by function */
            rba_Mpu_MasValues_st.shdCfg_ast[index_u32].cpuMas0_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS0);        // MAS0
            rba_Mpu_MasValues_st.shdCfg_ast[index_u32].cpuMas1_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS1);        // MAS1
            rba_Mpu_MasValues_st.shdCfg_ast[index_u32].cpuMas2_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS2);        // MAS2
            rba_Mpu_MasValues_st.shdCfg_ast[index_u32].cpuMas3_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS3);        // MAS3
        }
        else
        {
            /* check shared data */
            RBA_BSWSRV_JDP_MTSPR(RBA_MPU_MAS0, mas0Value2_u32);      // MAS0

            RBA_MPU_RE();

            /* check for valid entry */
            /* MR12 RULE 1.2, 9.1 VIOLATION: statement expression is required by function */
            if((RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS0) & 0x80000000u) == 0x80000000u)
            {
                /* MR12 RULE 1.2 VIOLATION: statement expression is required by function */
                rba_Mpu_MasValues_st.shdCfg_ast[index_u32].cpuMas0_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS0);    // MAS0
                rba_Mpu_MasValues_st.shdCfg_ast[index_u32].cpuMas1_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS1);    // MAS1
                rba_Mpu_MasValues_st.shdCfg_ast[index_u32].cpuMas2_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS2);    // MAS2
                rba_Mpu_MasValues_st.shdCfg_ast[index_u32].cpuMas3_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_MPU_MAS3);    // MAS3
            }
            else
            {
                rba_Mpu_MasValues_st.shdCfg_ast[index_u32].cpuMas0_u32 = 0x0u;        // MAS0
                rba_Mpu_MasValues_st.shdCfg_ast[index_u32].cpuMas1_u32 = 0x0u;        // MAS1
                rba_Mpu_MasValues_st.shdCfg_ast[index_u32].cpuMas2_u32 = 0x0u;        // MAS2
                rba_Mpu_MasValues_st.shdCfg_ast[index_u32].cpuMas3_u32 = 0x0u;        // MAS3
            }
        }

        mas0Value1_u32 = mas0Value1_u32 + 0x00010000u;       // increment ESEL for next entry
        mas0Value2_u32 = mas0Value2_u32 + 0x00010000u;       // increment ESEL for next entry
    }

    return rba_Mpu_MasValues_st;
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief core MPU enable function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function enables the core MPU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Mpu_EnableCoreMpu();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Mpu_EnableCoreMpu(void)
{
    /* MPU enable */
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_SPR_MPU0CFG,  RBA_MPU_MPU0CSR0_MPUEN + RBA_MPU_MPU0CSR0_TIDCTL +
            RBA_MPU_MPU0CSR0_BYPSX + RBA_MPU_MPU0CSR0_BYPUX);
//    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_SPR_MPU0CFG,  RBA_MPU_MPU0CSR0_MPUEN + RBA_MPU_MPU0CSR0_TIDCTL);
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief data cache enable function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function enables the data cache.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Mpu_EnableDataCache();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Mpu_EnableDataCache(void)
{
    RBA_BSWSRV_JDP_MSYNC();
    RBA_BSWSRV_JDP_ISYNC();

    /* enable data cache */
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_SPR_L1CSR0, 0x00010023u);      // L1CSR0 L1 cache control and status register 0
                                                                // Data Cache Error Checking Enable
                                                                // Error Detection causes Correction/Auto-invalidation
                                                                // Data Cache Invalidate
                                                                // Data Cache Enable

    RBA_BSWSRV_JDP_ISYNC();
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief instruction cache enable function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function enables the instruction cache.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Mpu_EnableInstructionCache();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Mpu_EnableInstructionCache(void)
{
    RBA_BSWSRV_JDP_MSYNC();
    RBA_BSWSRV_JDP_ISYNC();

    /* register L1CSR1 for instruction cache*/
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_SPR_L1CSR1, 0x00010023u);  // L1CSR1 L1 Cache Control and Status Register 1
                                                            // Instruction Cache Error Checking Enable
                                                            // Error Detection causes Correction/Auto-invalidation
                                                            // Instruction Cache Invalidate
                                                            // Instruction Cache Enable

    RBA_BSWSRV_JDP_ISYNC();
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief branch target buffer enable function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function enables the branch target buffer.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Mpu_EnableBranchTargetBuffer();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Mpu_EnableBranchTargetBuffer(void)
{
    RBA_BSWSRV_JDP_MSYNC();
    RBA_BSWSRV_JDP_ISYNC();

    /* branch target buffer (BTB) enable */
    RBA_BSWSRV_JDP_MTSPR(RBA_MPU_SPR_BUCSR, 0x00000201u);

    RBA_BSWSRV_JDP_ISYNC();
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief configuration function for the crossbar MPU
 *
 * \param[in]       indexCores_u32      number of cores to configure
 * \param[in]       rba_Mpu_Region_ast  two dimensional array structure with the regions for the cores
 * \param[in]       regionCounter_au32  array with the different region counter for the cores
 *
 * \return void
 *
 * This function configures the all defined regions for the uC.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint32 regionCounter[1];
 *      regionCounter[0] = 1;
 *      rba_Mpu_Region_tst rba_Mpu_Region_st[1][1];
 *
 *      rba_Mpu_Region_st[0][0].startAddress_u32 = 0x00000000;
 *      rba_Mpu_Region_st[0][0].endAddress_u32 = 0xFFFFFFFF;
 *      rba_Mpu_Region_st[0][0].accessCfg_u32 = 0x00010003;
 *
 *      rba_Mpu_SetCrossbarMpuCfg(1, rba_Mpu_Region_st, 1);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
/* MR12 RULE 8.13 VIOLATION: The array rba_Mpu_Region_ast is modified in the sub function rba_Mpu_CheckCoreRegionCfg, const pointer not possible */
void rba_Mpu_SetCrossbarMpuCfg(uint32 indexCores_u32,
        rba_Mpu_Region_tst rba_Mpu_Region_ast[][RBA_MPU_MAX_REGION_NUMBER], const uint32 regionCounter_au32[])
{
    Std_ReturnType xRet = E_OK;
    uint32 index_u32;
    uint32 tmpVarSmpu_u32;

    uint32 coreFlag0_u32 = 0u;
    uint32 coreFlag1_u32 = 0u;
    uint32 coreFlag2_u32 = 0u;
    uint32 tmp_Flag_u32;

    uint32 coreIndex0_u32 = 0u;
    uint32 coreIndex1_u32 = 0u;
    uint32 coreIndex2_u32 = 0u;

    uint32 i_u32;

    uint32 startMemAddress_u32 = 0x0u;
    uint32 endMemAddress_u32 = 0x0u;

    uint32 startMemAddress0_u32 = 0x0u;
    uint32 endMemAddress0_u32 = 0x0u;

    uint32 smpuIndex_u32 = 0u;
    uint32 smpuIndex0_u32 = 0u;

    /* check the configuration start - end of each region */
    index_u32 = 0;
    while((index_u32 < indexCores_u32) && (xRet == E_OK))
    {
        xRet = rba_Mpu_CheckCoreRegionCfg(regionCounter_au32[index_u32], rba_Mpu_Region_ast[index_u32]);
        //check if start address < end adress of region
        index_u32++;    // increment for loop
    }

    /* sort the region direction */
    if(xRet == E_OK)
    {
        index_u32 = 0u;
        while((index_u32 < indexCores_u32))
        {
            rba_Mpu_BubbleSort(regionCounter_au32[index_u32], rba_Mpu_Region_ast[index_u32]);
            index_u32++;    // increment for loop
        }
    }


    /* check the different core regions/ranges and set core flags */
    index_u32 = 0;
    while((index_u32 < indexCores_u32) && (xRet == E_OK))
    {
        tmp_Flag_u32 = rba_Mpu_CheckAddresses(regionCounter_au32[index_u32], rba_Mpu_Region_ast[index_u32]);
        //check if region start adress >= core start address and region end address <= core end address
        // for core0, core1, core2
        if(tmp_Flag_u32 != RBA_MPU_INVALID_ADDR)
        {
            /* CPU0 */
            if((tmp_Flag_u32 == RBA_MPU_CORE0ID) && (coreFlag0_u32 != RBA_MPU_CORE0ID))
            {
                // OK

                coreFlag0_u32 = RBA_MPU_CORE0ID;
                coreIndex0_u32 = index_u32;

                /* find out the first address of the protected ranges for first free range */
                if((startMemAddress_u32 == 0x0u))
                {
                    startMemAddress_u32 = rba_Mpu_Region_ast[coreIndex0_u32][0].startAddress_u32;
                }
                else if((rba_Mpu_Region_ast[coreIndex0_u32][0].startAddress_u32 < startMemAddress_u32))
                {
                    startMemAddress_u32 = rba_Mpu_Region_ast[coreIndex0_u32][0].startAddress_u32;
                }
                else
                {
                    // do nothing
                }

                xRet = E_OK;
            }

            /* CPU1 */
            else if((tmp_Flag_u32 == RBA_MPU_CORE1ID) && (coreFlag1_u32 != RBA_MPU_CORE1ID))
            {
                // OK

                coreFlag1_u32 = RBA_MPU_CORE1ID;
                coreIndex1_u32 = index_u32;

                /* find out the first address of the protected ranges for first free range */
                if((startMemAddress_u32 == 0x0u))
                {
                    startMemAddress_u32 = rba_Mpu_Region_ast[coreIndex1_u32][0].startAddress_u32;
                }
                else if((rba_Mpu_Region_ast[coreIndex1_u32][0].startAddress_u32 < startMemAddress_u32))
                {
                    startMemAddress_u32 = rba_Mpu_Region_ast[coreIndex1_u32][0].startAddress_u32;
                }
                else
                {
                    // do nothing
                }

                xRet = E_OK;
            }

            /* CPU2 */
            else if((tmp_Flag_u32 == RBA_MPU_CORE2ID) && (coreFlag2_u32 != RBA_MPU_CORE2ID))
            {
                // OK

                coreFlag2_u32 = RBA_MPU_CORE2ID;
                coreIndex2_u32 = index_u32;

                /* find out the first address of the protected ranges for first free range */
                if((startMemAddress0_u32 == 0x0u))
                {
                    startMemAddress0_u32 = rba_Mpu_Region_ast[coreIndex2_u32][0].startAddress_u32;
                }
                else if((rba_Mpu_Region_ast[coreIndex2_u32][0].startAddress_u32 < startMemAddress0_u32))
                {
                    startMemAddress0_u32 = rba_Mpu_Region_ast[coreIndex2_u32][0].startAddress_u32;
                }
                else
                {
                    // do nothing
                }

                xRet = E_OK;
            }
            else
            {
                // error
                xRet = E_NOT_OK;
            }
        }
        else
        {
            // error
            xRet = E_NOT_OK;
        }

        index_u32++;    // increment for loop
    }

    /* check the different areas for 32 Byte accuracy */
    index_u32 = 0;
    while((index_u32 < indexCores_u32) && (xRet == E_OK))
    {
        xRet = rba_Mpu_CheckFor32ByteAddressAlignment(regionCounter_au32[index_u32], rba_Mpu_Region_ast[index_u32]);

        index_u32++;
    }


    /* ***** Safety MPU configuration ***** */

    /* disable crossbar MPUs */
    if(xRet == E_OK)
    {
        /* disable crossbar MPU 0 */
        SMPU0.CESR[0] = 0x00000000u;     // Disabling the SMPU 0 (fast crossbar switch)
        /* ********************** */

        /* disable crossbar MPU 1 */
        SMPU1.CESR[0] = 0x00000000u;     // Disabling the SMPU 1 (slow crossbar switch)
        /* ********************** */
    }


    /* set SMPU first area */
    if((startMemAddress_u32 != 0x0u) && (xRet == E_OK))
    {
        SMPU0.RGD[smpuIndex_u32].WORD[0] = 0x00000000u;                   // start of memory
        SMPU0.RGD[smpuIndex_u32].WORD[1] = startMemAddress_u32 - 0x1u;   // end address
        SMPU0.RGD[smpuIndex_u32].WORD[2] = 0xFFFFFFFFu;                  // permission
        // For the access control rights, there are two flags per logical bus master
        // 00 No read and no write permission can  be given
        // 01 No read but write permission is allowed
        // 10 Read but no write permission
        // 11 Permission for read as well as write
        SMPU0.RGD[smpuIndex_u32].WORD[3] = 0x00000001u;  // validating the region descriptor
        // Signals the region descriptor is valid. Any write to RGDn_WORD0..2 clears this bit.

        if(smpuIndex_u32 < 11u)
        {
            smpuIndex_u32++;    // increment the SMPU index
        }
        else
        {
            // DET hint
            xRet = E_NOT_OK;
        }

        /* save last address for end area */
        endMemAddress_u32 =  startMemAddress_u32;
    }


    /* set the configuration to the SMPU register */

    /* ***** set the ranges for core 0 ***** */
    if((coreFlag0_u32 == RBA_MPU_CORE0ID) && (xRet == E_OK))
    {
        /* set range between */
        if(rba_Mpu_Region_ast[coreIndex0_u32][0].startAddress_u32 != endMemAddress_u32)
        {
            SMPU0.RGD[smpuIndex_u32].WORD[0] = endMemAddress_u32;                                            // start address
            SMPU0.RGD[smpuIndex_u32].WORD[1] = rba_Mpu_Region_ast[coreIndex0_u32][0].startAddress_u32 - 1u;  // end address
            SMPU0.RGD[smpuIndex_u32].WORD[2] = 0xFFFFFFFFu;                                                  // permission
            // For the access control rights, there are two flags per logical bus master
            // 00 No read and no write permission can  be given
            // 01 No read but write permission is allowed
            // 10 Read but no write permission
            // 11 Permission for read as well as write
            SMPU0.RGD[smpuIndex_u32].WORD[3] = 0x00000001u;  // validating the region descriptor
            // Signals the region descriptor is valid. Any write to RGDn_WORD0..2 clears this bit.

            if(smpuIndex_u32 < 11u)      // --> only core 0 + 1 defined in smpu0 --> 12 regions for 2 cores !!!
            {
                smpuIndex_u32++;    // increment the SMPU index
            }
            else
            {
                // DET hint
                xRet = E_NOT_OK;
            }

            /* save last address for end area */
            endMemAddress_u32 =  rba_Mpu_Region_ast[coreIndex0_u32][0].startAddress_u32;
        }

        /* set the configured areas from param def */
        for(i_u32 = 0; i_u32 < regionCounter_au32[coreIndex0_u32]; i_u32++)
        {
            SMPU0.RGD[smpuIndex_u32].WORD[0] = endMemAddress_u32;                                           // start address
            SMPU0.RGD[smpuIndex_u32].WORD[1] = rba_Mpu_Region_ast[coreIndex0_u32][i_u32].endAddress_u32;    // end address
            SMPU0.RGD[smpuIndex_u32].WORD[2] = rba_Mpu_Region_ast[coreIndex0_u32][i_u32].accessCfg_u32;     // permission
            // For the access control rights, there are two flags per logical bus master
            // 00 No read and no write permission can  be given
            // 01 No read but write permission is allowed
            // 10 Read but no write permission
            // 11 Permission for read as well as write
            SMPU0.RGD[smpuIndex_u32].WORD[3] = 0x00000001u;  // validating the region descriptor
            // Signals the region descriptor is valid. Any write to RGDn_WORD0..2 clears this bit.

            if(smpuIndex_u32 < 11u)
            {
                smpuIndex_u32++;    // increment the SMPU index
            }
            else
            {
                // DET hint
                xRet = E_NOT_OK;
            }

            /* save last address for end area */
            endMemAddress_u32 =  rba_Mpu_Region_ast[coreIndex0_u32][i_u32].endAddress_u32 + 1u;
        }
    }
    /* ************************************* */

    /* ***** set the ranges for core 1 ***** */
    if((coreFlag1_u32 == RBA_MPU_CORE1ID) && (xRet == E_OK))
    {
        /* set range between */
        if(rba_Mpu_Region_ast[coreIndex1_u32][0].startAddress_u32 != endMemAddress_u32)
        {
            SMPU0.RGD[smpuIndex_u32].WORD[0] = endMemAddress_u32;                                           // start address
            SMPU0.RGD[smpuIndex_u32].WORD[1] = rba_Mpu_Region_ast[coreIndex1_u32][0].startAddress_u32 - 1u;  // end address
            SMPU0.RGD[smpuIndex_u32].WORD[2] = 0xFFFFFFFFu;                                                  // permission;
            // For the access control rights, there are two flags per logical bus master
            // 00 No read and no write permission can  be given
            // 01 No read but write permission is allowed
            // 10 Read but no write permission
            // 11 Permission for read as well as write
            SMPU0.RGD[smpuIndex_u32].WORD[3] = 0x00000001u;  // validating the region descriptor
            // Signals the region descriptor is valid. Any write to RGDn_WORD0..2 clears this bit.

            if(smpuIndex_u32 < 11u)
            {
                smpuIndex_u32++;    // increment the SMPU index
            }
            else
            {
                // DET hint
                xRet = E_NOT_OK;
            }

            /* save last address for end area */
            endMemAddress_u32 =  rba_Mpu_Region_ast[coreIndex1_u32][0].startAddress_u32;
        }

        /* set the configured areas from param def */
        for(i_u32 = 0; i_u32 < regionCounter_au32[coreIndex1_u32]; i_u32++)
        {

            SMPU0.RGD[smpuIndex_u32].WORD[0] = endMemAddress_u32;                                           // start address
            SMPU0.RGD[smpuIndex_u32].WORD[1] = rba_Mpu_Region_ast[coreIndex1_u32][i_u32].endAddress_u32;    // end address
            SMPU0.RGD[smpuIndex_u32].WORD[2] = rba_Mpu_Region_ast[coreIndex1_u32][i_u32].accessCfg_u32;     // permission;
            // For the access control rights, there are two flags per logical bus master
            // 00 No read and no write permission can  be given
            // 01 No read but write permission is allowed
            // 10 Read but no write permission
            // 11 Permission for read as well as write
            SMPU0.RGD[smpuIndex_u32].WORD[3] = 0x00000001u;      // validating the region descriptor
            // Signals the region descriptor is valid. Any write to RGDn_WORD0..2 clears this bit.

            if(smpuIndex_u32 < 11u)
            {
                smpuIndex_u32++;    // increment the SMPU index
            }
            else
            {
                // DET hint
                xRet = E_NOT_OK;
            }

            /* save last address for end area */
            endMemAddress_u32 =  rba_Mpu_Region_ast[coreIndex1_u32][i_u32].endAddress_u32 + 1u;
        }
    }
    /* ************************************* */

    /* ***** set SMPU0 last area ***** */
    if((startMemAddress_u32 != 0x0u) && (xRet == E_OK))
    {
        SMPU0.RGD[smpuIndex_u32].WORD[0] = endMemAddress_u32;    // start address
        SMPU0.RGD[smpuIndex_u32].WORD[1] = 0xFFFFFFFFu;          // end address
        SMPU0.RGD[smpuIndex_u32].WORD[2] = 0xFFFFFFFFu;          // permission
        // For the access control rights, there are two flags per logical bus master
        // 00 No read and no write permission can  be given
        // 01 No read but write permission is allowed
        // 10 Read but no write permission
        // 11 Permission for read as well as write
        SMPU0.RGD[smpuIndex_u32].WORD[3] = 0x00000001u;  // validating the region descriptor
        // Signals the region descriptor is valid. Any write to RGDn_WORD0..2 clears this bit.

    }
    else if((startMemAddress_u32 == 0x0u) && (xRet == E_OK))
    {
        SMPU0.RGD[smpuIndex_u32].WORD[0] = 0x00000000u;  // start address
        SMPU0.RGD[smpuIndex_u32].WORD[1] = 0xFFFFFFFFu;  // end address
        SMPU0.RGD[smpuIndex_u32].WORD[2] = 0xFFFFFFFFu;  // permission
        // For the access control rights, there are two flags per logical bus master
        // 00 No read and no write permission can  be given
        // 01 No read but write permission is allowed
        // 10 Read but no write permission
        // 11 Permission for read as well as write
        SMPU0.RGD[smpuIndex_u32].WORD[3] = 0x00000001u;  // validating the region descriptor
        //Signals the region descriptor is valid. Any write to RGDn_WORD0..2 clears this bit.

    }
    else
    {
        // DET hint
        xRet = E_NOT_OK;
    }
    /* ******************************* */

// -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    /* set the ranges for core 2 */

    /* set SMPU first area */
    if((startMemAddress0_u32 != 0x0u) && (xRet == E_OK))
    {
        SMPU1.RGD[smpuIndex0_u32].WORD[0] = 0x00000000u;                 // start of memory
        SMPU1.RGD[smpuIndex0_u32].WORD[1] = startMemAddress0_u32 - 0x1u; // end address
        SMPU1.RGD[smpuIndex0_u32].WORD[2] = 0xFFFFFFFFu;                 // permission
        // For the access control rights, there are two flags per logical bus master
        // 00 No read and no write permission can  be given
        // 01 No read but write permission is allowed
        // 10 Read but no write permission
        // 11 Permission for read as well as write
        SMPU1.RGD[smpuIndex0_u32].WORD[3] = 0x00000001u; // validating the region descriptor
        // Signals the region descriptor is valid. Any write to RGDn_WORD0..2 clears this bit.

        if(smpuIndex0_u32 < 11u)
        {
            smpuIndex0_u32++;   // increment the SMPU index
        }
        else
        {
            // DET hint
            xRet = E_NOT_OK;
        }

        /* save last address for end area */
        endMemAddress0_u32 =  startMemAddress0_u32;
    }

    if((coreFlag2_u32 == RBA_MPU_CORE2ID) && (xRet == E_OK))
    {
        /* set range between */
        if(rba_Mpu_Region_ast[coreIndex2_u32][0].startAddress_u32 != endMemAddress0_u32)
        {
            SMPU1.RGD[smpuIndex0_u32].WORD[0] = endMemAddress0_u32;                                          // start address
            SMPU1.RGD[smpuIndex0_u32].WORD[1] = rba_Mpu_Region_ast[coreIndex2_u32][0].startAddress_u32 - 1u; // end address
            SMPU1.RGD[smpuIndex0_u32].WORD[2] = 0xFFFFFFFFu;                                                 // permission
            // For the access control rights, there are two flags per logical bus master
            // 00 No read and no write permission can  be given
            // 01 No read but write permission is allowed
            // 10 Read but no write permission
            // 11 Permission for read as well as write
            SMPU1.RGD[smpuIndex0_u32].WORD[3] = 0x00000001u; // validating the region descriptor
            // Signals the region descriptor is valid. Any write to RGDn_WORD0..2 clears this bit.

            if(smpuIndex0_u32 < 11u)
            {
                smpuIndex0_u32++;   // increment the SMPU index
            }
            else
            {
                // DET hint
                xRet = E_NOT_OK;
            }

            /* save last address for end area */
            endMemAddress0_u32 =  rba_Mpu_Region_ast[coreIndex2_u32][0].startAddress_u32;
        }

        /* set the configured areas from param def */
        for(i_u32 = 0; i_u32 < regionCounter_au32[coreIndex2_u32]; i_u32++)
        {
            SMPU1.RGD[smpuIndex0_u32].WORD[0] = endMemAddress0_u32;                                         // start address
            SMPU1.RGD[smpuIndex0_u32].WORD[1] = rba_Mpu_Region_ast[coreIndex2_u32][i_u32].endAddress_u32;   // end address
            SMPU1.RGD[smpuIndex0_u32].WORD[2] = rba_Mpu_Region_ast[coreIndex2_u32][i_u32].accessCfg_u32;    // permission
            // For the access control rights, there are two flags per logical bus master
            // 00 No read and no write permission can  be given
            // 01 No read but write permission is allowed
            // 10 Read but no write permission
            // 11 Permission for read as well as write
            SMPU1.RGD[smpuIndex0_u32].WORD[3] = 0x00000001u;     // validating the region descriptor
            // Signals the region descriptor is valid. Any write to RGDn_WORD0..2 clears this bit.

            if(smpuIndex0_u32 < 11u)
            {
                smpuIndex0_u32++;   // increment the SMPU index
            }
            else
            {
                // DET hint
                xRet = E_NOT_OK;
            }

            /* save last address for end area */
            endMemAddress0_u32 =  rba_Mpu_Region_ast[coreIndex2_u32][i_u32].endAddress_u32 + 1u;
        }
    }


    /* set SMPU1 last area*/
    if((startMemAddress0_u32 != 0x0u) && (xRet == E_OK))
    {
        SMPU1.RGD[smpuIndex0_u32].WORD[0] = endMemAddress0_u32;      // start address
        SMPU1.RGD[smpuIndex0_u32].WORD[1] = 0xFFFFFFFFu;             // end address
        SMPU1.RGD[smpuIndex0_u32].WORD[2] = 0xFFFFFFFFu;             // permission
        // For the access control rights, there are two flags per logical bus master
        // 00 No read and no write permission can  be given
        // 01 No read but write permission is allowed
        // 10 Read but no write permission
        // 11 Permission for read as well as write
        SMPU1.RGD[smpuIndex0_u32].WORD[3] = 0x00000001u;     // validating the region descriptor
        // Signals the region descriptor is valid. Any write to RGDn_WORD0..2 clears this bit.

    }
    else if((startMemAddress0_u32 == 0x0u) && (xRet == E_OK))
    {
        SMPU1.RGD[smpuIndex0_u32].WORD[0] = 0x00000000u;     // start address
        SMPU1.RGD[smpuIndex0_u32].WORD[1] = 0xFFFFFFFFu;     // end address
        SMPU1.RGD[smpuIndex0_u32].WORD[2] = 0xFFFFFFFFu;     // permission
        //  For the access control rights, there are two flags per logical bus master
        // 00 No read and no write permission can  be given
        // 01 No read but write permission is allowed
        // 10 Read but no write permission
        // 11 Permission for read as well as write
        SMPU1.RGD[smpuIndex0_u32].WORD[3] = 0x00000001u;     // validating the region descriptor
        // Signals the region descriptor is valid. Any write to RGDn_WORD0..2 clears this bit.

    }
    else
    {
        // DET hint
        xRet = E_NOT_OK;
    }
    // -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    /* enable the MPU's */

    /* enable crossbar MPU 0 */
    if((xRet == E_OK) && ((coreFlag0_u32 == RBA_MPU_CORE0ID) || (coreFlag1_u32 == RBA_MPU_CORE1ID))
            && (rba_Mpu_CrossbarMpuDisableFlag_u8 == 0))
    {
        /* enable safety MPU 0 */
        tmpVarSmpu_u32 = SMPU0.CESR[0];     // read the smpu register
        SMPU0.CESR[0] = tmpVarSmpu_u32;     // Resetting the smpu Register

        SMPU0.CESR[0] = 0x00000001u;         // Enabling the SMPU
        /* ******************* */
    }

    /* enable crossbar MPU 1 */
    if((xRet == E_OK) && (coreFlag2_u32 == RBA_MPU_CORE2ID) && (rba_Mpu_CrossbarMpuDisableFlag_u8 == 0))
    {
        /* enable safety MPU 1 */
        tmpVarSmpu_u32 = SMPU1.CESR[0];     // read the smpu register
        SMPU1.CESR[0] = tmpVarSmpu_u32;     // Resetting the smpu Register

        SMPU1.CESR[0] = 0x00000001u;         // Enabling the SMPU
        /* ******************* */
    }

    /* if an error occurred make a reset for the first implementation of Crossbar MPU... later DET hint!!! */
    if(xRet == E_NOT_OK)
    {
        xRet = rba_Emm_TriggerSoftwareAlarmReset();
    }
    /* *************************************************************************** */
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief function for disabling the crossbar MPU
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function disables the Crossbar MPUs.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Mpu_DisableCrossbarMpu();
 * }
 * \endcode
 *
 * \hint This function is used through a friends header from Etks.
 ***************************************************************************************************
 */
void rba_Mpu_DisableCrossbarMpu(void)
{
    rba_Mpu_CrossbarMpuDisableFlag_u8 = 1u;

    /* disable crossbar MPU 0 */
    SMPU0.CESR[0] &= ~(0x00000001uL);     // Disabling the SMPU 0 (fast crossbar switch)
    /* ********************** */

    /* disable crossbar MPU 1 */
    SMPU1.CESR[0] &= ~(0x00000001uL);     // Disabling the SMPU 1 (slow crossbar switch)
    /* ********************** */
}

/* Stop MemMap for default code */
#define RBA_MPU_STOP_SEC_DEFAULT_CODE
#include "rba_Mpu_MemMap.h"
/* ***************************** */

/* ((MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)) */
#endif
/* **************************************** */

#if ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1))

#include RBA_REG_SPROT_H    // Safety MPU IFX

/*
 ***************************************************************************************************
 * Global Variables
 ***************************************************************************************************
 */

/* Start MemMap for default code */
#define RBA_MPU_START_SEC_DEFAULT_CODE
#include "rba_Mpu_MemMap.h"
/* ***************************** */

/**
 ***************************************************************************************************
 * \brief configuration function for the crossbar MPU
 *
 * \param[in]       indexCores_u32      number of cores to configure
 * \param[in]       rba_Mpu_Region_ast  two dimentional array structure with the regions for the cores
 * \param[in]       regionCounter_au32  array with the different region counter for the cores
 *
 * \return void
 *
 * This function configures the all defined regions for the uC.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint32 regionCounter[1];
 *      regionCounter[0] = 1;
 *      rba_Mpu_Region_tst rba_Mpu_Region_st[1][1];
 *
 *      rba_Mpu_Region_st[0][0].startAddress_u32 = 0x00000000u;
 *      rba_Mpu_Region_st[0][0].endAddress_u32 = 0xFFFFFFFFu;
 *      rba_Mpu_Region_st[0][0].accessCfg_u32 = 0x00010003u;
 *
 *      rba_Mpu_SetCrossbarMpuCfg(1, rba_Mpu_Region_st, 1);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
/* MR12 RULE 8.13 VIOLATION: The array rba_Mpu_Region_ast is modified in the sub function rba_Mpu_CheckCoreRegionCfg, const pointer not possible */
void rba_Mpu_SetCrossbarMpuCfg(uint32 indexCores_u32,
        rba_Mpu_Region_tst rba_Mpu_Region_ast[][RBA_MPU_MAX_REGION_NUMBER], const uint32 regionCounter_au32[])
{

    Std_ReturnType xRet = E_OK;
    uint32 index_u32;

    uint32 coreFlag0_u32 = 0u;
    uint32 coreFlag1_u32 = 0u;
    uint32 coreFlag2_u32 = 0u;
    uint32 tmp_Flag_u32;

    uint32 coreIndex0_u32 = 0u;
    uint32 coreIndex1_u32 = 0u;
#if(MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
    uint32 coreIndex2_u32 = 0u;
#endif

    uint32 i_u32;

    uint32 endMemAddressCore0_u32 = 0x0u;
    uint32 endMemAddressCore1_u32 = 0x0u;
#if(MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
    uint32 endMemAddressCore2_u32 = 0x0u;
#endif

    uint32 smpuIndex_u32 = 0u;


    /* check the configuration start - end of each region */
    index_u32 = 0u;
    while((index_u32 < indexCores_u32) && (xRet == E_OK))
    {
        xRet = rba_Mpu_CheckCoreRegionCfg(regionCounter_au32[index_u32], rba_Mpu_Region_ast[index_u32]);
        // startAddress > endAddress
        index_u32++;    // increment for loop
    }

    /* sort the region direction */
    if(xRet == E_OK)
    {
        index_u32 = 0u;
        while((index_u32 < indexCores_u32))
        {
            rba_Mpu_BubbleSort(regionCounter_au32[index_u32], rba_Mpu_Region_ast[index_u32]);
            index_u32++;    // increment for loop
        }
    }
    /* ************************************************** */

    /* check the different core regions/ranges and set core flags */
    index_u32 = 0u;
    while((index_u32 < indexCores_u32) && (xRet == E_OK))
    {
        tmp_Flag_u32 = rba_Mpu_CheckAddresses(regionCounter_au32[index_u32], rba_Mpu_Region_ast[index_u32]);
        // startAddress >= Core_Start_Address, endAddress <= Core_End_Address

        if(tmp_Flag_u32 != RBA_MPU_INVALID_ADDR)
        {
            /* CPU0 */
            if((tmp_Flag_u32 == RBA_MPU_CORE0ID) && (coreFlag0_u32 != RBA_MPU_CORE0ID))
            {
                // OK

                coreFlag0_u32 = RBA_MPU_CORE0ID;
                coreIndex0_u32 = index_u32;
            }

            /* CPU1 */
            else if((tmp_Flag_u32 == RBA_MPU_CORE1ID) && (coreFlag1_u32 != RBA_MPU_CORE1ID))
            {
                // OK

                coreFlag1_u32 = RBA_MPU_CORE1ID;
                coreIndex1_u32 = index_u32;
            }

            /* CPU2 */
            else if((tmp_Flag_u32 == RBA_MPU_CORE2ID) && (coreFlag2_u32 != RBA_MPU_CORE2ID))
            {
                // OK

                coreFlag2_u32 = RBA_MPU_CORE2ID;
#if(MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
                coreIndex2_u32 = index_u32;
#endif
            }
            else
            {
                // error
                xRet = E_NOT_OK;
            }
        }
        else
        {
            // error
            xRet = E_NOT_OK;
        }

        index_u32++;    // increment for loop
    }
    /* ********************************************************** */

    /* check the different areas for 32 Byte accuracy */
    index_u32 = 0u;
    while((index_u32 < indexCores_u32) && (xRet == E_OK))
    {
        xRet = rba_Mpu_CheckFor32ByteAddressAlignment(regionCounter_au32[index_u32], rba_Mpu_Region_ast[index_u32]);
        // xRet == E_NOT_OK if alignment is not 32Byte


        index_u32++;
    }


    /* ***** Safety (Crossbar) MPU Configuration ***** */

    /* set the different core regions */

    /* set core 0 if defined */
    if((coreFlag0_u32 == RBA_MPU_CORE0ID) && (xRet == E_OK))
    {

        /* set first area */
        if(rba_Mpu_Region_ast[coreIndex0_u32][0].startAddress_u32 > RBA_MPU_CORE0_START_ADDR)
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            SPROT0.SPR[smpuIndex_u32].RGNACCENA = 0xFFFFFFFFu;   // define the master who can access this region
            SPROT0.SPR[smpuIndex_u32].RGNLA = RBA_MPU_CORE0_START_ADDR;                                     // start address
            SPROT0.SPR[smpuIndex_u32].RGNUA = rba_Mpu_Region_ast[coreIndex0_u32][0].startAddress_u32;       // end address

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();

            if(smpuIndex_u32 < 8u)
            {
                smpuIndex_u32++;        // increment the SMPU index
            }
            else
            {
                // DET hint
                xRet = E_NOT_OK;
            }

            endMemAddressCore0_u32 = rba_Mpu_Region_ast[coreIndex0_u32][0].startAddress_u32;
        }
        else
        {
            endMemAddressCore0_u32 = RBA_MPU_CORE0_START_ADDR;
        }

        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();

        /* set the regions to protect */
        for(i_u32 = 0; i_u32 < regionCounter_au32[coreIndex0_u32]; i_u32++)
        {
            SPROT0.SPR[smpuIndex_u32].RGNACCENA = rba_Mpu_Region_ast[coreIndex0_u32][i_u32].accessCfg_u32;// define the master who can access this region
            SPROT0.SPR[smpuIndex_u32].RGNLA = endMemAddressCore0_u32;                                           // start address
            SPROT0.SPR[smpuIndex_u32].RGNUA = rba_Mpu_Region_ast[coreIndex0_u32][i_u32].endAddress_u32 + 0x1u;   // end address

            if(smpuIndex_u32 < 8u)
            {
                smpuIndex_u32++;    // increment the SMPU index
            }
            else
            {
                // DET hint
                xRet = E_NOT_OK;
            }

            endMemAddressCore0_u32 = rba_Mpu_Region_ast[coreIndex0_u32][i_u32].endAddress_u32 + 0x1u;
        }

        /* Set ENDINIT */
        Mcu_Rb_SetEndInitSfty();

        /* disable the remaining areas */
        if((xRet == E_OK) && (smpuIndex_u32 < 8u) && (endMemAddressCore0_u32 < RBA_MPU_CORE0_END_ADDR))
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            for(i_u32 = smpuIndex_u32; i_u32 < 8u; i_u32++)
            {
                SPROT0.SPR[i_u32].RGNACCENA = 0xFFFFFFFFu;           // define the master who can access this region
                SPROT0.SPR[i_u32].RGNLA = endMemAddressCore0_u32;   // start address
                SPROT0.SPR[i_u32].RGNUA = RBA_MPU_CORE0_END_ADDR;   // end address
            }

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();
        }

    }

    smpuIndex_u32 = 0;      // set the index to 0 for the next core

    /* set core 1 if defined */
    if((coreFlag1_u32 == RBA_MPU_CORE1ID) && (xRet == E_OK))
    {
        /* set first area */
        if(rba_Mpu_Region_ast[coreIndex1_u32][0].startAddress_u32 > RBA_MPU_CORE1_START_ADDR)
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            SPROT1.SPR[smpuIndex_u32].RGNACCENA = 0xFFFFFFFFu;       // define the master who can access this region
            SPROT1.SPR[smpuIndex_u32].RGNLA = RBA_MPU_CORE1_START_ADDR;                                 // start address
            SPROT1.SPR[smpuIndex_u32].RGNUA = rba_Mpu_Region_ast[coreIndex1_u32][0].startAddress_u32;   // end address

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();

            if(smpuIndex_u32 < 8u)
            {
                smpuIndex_u32++;        // increment the SMPU index
            }
            else
            {
                // DET hint
                xRet = E_NOT_OK;
            }

            endMemAddressCore1_u32 = rba_Mpu_Region_ast[coreIndex1_u32][0].startAddress_u32;
        }
        else
        {
            endMemAddressCore1_u32 = RBA_MPU_CORE1_START_ADDR;
        }

        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();

        /* set the regions to protect */
        for(i_u32 = 0; i_u32 < regionCounter_au32[coreIndex1_u32]; i_u32++)
        {
            SPROT1.SPR[smpuIndex_u32].RGNACCENA = rba_Mpu_Region_ast[coreIndex1_u32][i_u32].accessCfg_u32;   // define the master who can access this region
            SPROT1.SPR[smpuIndex_u32].RGNLA = endMemAddressCore1_u32;                                           // start address
            SPROT1.SPR[smpuIndex_u32].RGNUA = rba_Mpu_Region_ast[coreIndex1_u32][i_u32].endAddress_u32 + 0x1u;   // end address

            if(smpuIndex_u32 < 8u)
            {
                smpuIndex_u32++;        // increment the SMPU index
            }
            else
            {
                // DET hint
                xRet = E_NOT_OK;
            }

            endMemAddressCore1_u32 = rba_Mpu_Region_ast[coreIndex1_u32][i_u32].endAddress_u32 + 0x1u;
        }

        /* Set ENDINIT */
        Mcu_Rb_SetEndInitSfty();

        /* disable the remaining areas */
        if((xRet == E_OK) && (smpuIndex_u32 < 8u) && (endMemAddressCore1_u32 < RBA_MPU_CORE1_END_ADDR))
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            for(i_u32 = smpuIndex_u32; i_u32 < 8u; i_u32++)
            {
                SPROT1.SPR[i_u32].RGNACCENA = 0xFFFFFFFFu;           // define the master who can access this region
                SPROT1.SPR[i_u32].RGNLA = endMemAddressCore1_u32;   // start address
                SPROT1.SPR[i_u32].RGNUA = RBA_MPU_CORE1_END_ADDR;   // end address
            }

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();
        }

    }

    smpuIndex_u32 = 0;      // set the index to 0 for the next core

#if(MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
    /* set core 2 if defined */
    if((coreFlag2_u32 == RBA_MPU_CORE2ID) && (xRet == E_OK))
    {

        /* set first area */
        if(rba_Mpu_Region_ast[coreIndex2_u32][0].startAddress_u32 > RBA_MPU_CORE2_START_ADDR)
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            SPROT2.SPR[smpuIndex_u32].RGNACCENA = 0xFFFFFFFFu;       // define the master who can access this region
            SPROT2.SPR[smpuIndex_u32].RGNLA = RBA_MPU_CORE2_START_ADDR;                                 // start address
            SPROT2.SPR[smpuIndex_u32].RGNUA = rba_Mpu_Region_ast[coreIndex2_u32][0].startAddress_u32;   // end address

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();

            if(smpuIndex_u32 < 8u)
            {
                smpuIndex_u32++;        // increment the SMPU index
            }
            else
            {
                // DET hint
                xRet = E_NOT_OK;
            }

            endMemAddressCore2_u32 = rba_Mpu_Region_ast[coreIndex2_u32][0].startAddress_u32;
        }
        else
        {
            endMemAddressCore2_u32 = RBA_MPU_CORE2_START_ADDR;
        }

        /* Reset Safety ENDINIT */
        Mcu_Rb_ResetEndInitSfty();

        /* set the regions to protect */
        for(i_u32 = 0; i_u32 < regionCounter_au32[coreIndex2_u32]; i_u32++)
        {
            SPROT2.SPR[smpuIndex_u32].RGNACCENA = rba_Mpu_Region_ast[coreIndex2_u32][i_u32].accessCfg_u32;  // define the master who can access this region
            SPROT2.SPR[smpuIndex_u32].RGNLA = endMemAddressCore2_u32;                                           // start address
            SPROT2.SPR[smpuIndex_u32].RGNUA = rba_Mpu_Region_ast[coreIndex2_u32][i_u32].endAddress_u32 + 0x1u;   // end address

            if(smpuIndex_u32 < 8u)
            {
                smpuIndex_u32++;        // increment the SMPU index
            }
            else
            {
                // DET hint
                xRet = E_NOT_OK;
            }

            endMemAddressCore2_u32 = rba_Mpu_Region_ast[coreIndex2_u32][i_u32].endAddress_u32 + 0x1u;
        }

        /* Set ENDINIT */
        Mcu_Rb_SetEndInitSfty();

        /* disable the remaining areas */
        if((xRet == E_OK) && (smpuIndex_u32 < 8u) && (endMemAddressCore2_u32 < RBA_MPU_CORE2_END_ADDR))
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            for(i_u32 = smpuIndex_u32; i_u32 < 8u; i_u32++)
            {
                SPROT2.SPR[i_u32].RGNACCENA = 0xFFFFFFFFu;           // define the master who can access this region
                SPROT2.SPR[i_u32].RGNLA = endMemAddressCore2_u32;   // start address
                SPROT2.SPR[i_u32].RGNUA = RBA_MPU_CORE2_END_ADDR;   // end address
            }

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();
        }

    }
#endif

    /* Reset Safety ENDINIT */
    Mcu_Rb_ResetEndInitSfty();

    /* set the special function register access rights */
    SPROT0.ACCENA = 0xFFFFFFFFu;     // CSFR + SFR access rights
    SPROT1.ACCENA = 0xFFFFFFFFu;     // CSFR + SFR access rights
#if(MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
    SPROT2.ACCENA = 0xFFFFFFFFu;     // CSFR + SFR access rights
#endif

    /* Set ENDINIT */
    Mcu_Rb_SetEndInitSfty();

    /* if error occurred make a reset for the first implementation of Crossbar MPU */
    if(xRet == E_NOT_OK)
    {
        xRet = rba_Emm_TriggerSoftwareAlarmReset();
    }
    /* *************************************************************************** */

    /* ************************************ */
}

/* Stop MemMap for default code */
#define RBA_MPU_STOP_SEC_DEFAULT_CODE
#include "rba_Mpu_MemMap.h"
/* ***************************** */

/* ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)) */
#endif
/* **************************************** */


/* ************************************* */
/* ***** functions for IFX and JDP ***** */
/* ************************************* */

/* Start MemMap for default code */
#define RBA_MPU_START_SEC_DEFAULT_CODE
#include "rba_Mpu_MemMap.h"
/* ***************************** */

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief address region sort function
 *
 * \param[in]   regionCounter_u32   number of regions
 * \param[in]   rba_Mpu_Region_ast  array structure with the different regions
 *
 * \param[in,out]   void
 *
 * This function sorts the different regions of a core for the right direction.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint32 regionCounter_u32 = 1;
 *      rba_Mpu_Region_ast[1];
 *
 *      rba_Mpu_Region_st[0].startAddress_u32 = 0x00000000u;
 *      rba_Mpu_Region_st[0].endAddress_u32 = 0xFFFFFFFFu;
 *      rba_Mpu_Region_st[0].accessCfg_u32 = 0x00010003u;
 *
 *      rba_Mpu_BubbleSort(regionCounter_u32, rba_Mpu_Region_ast);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Mpu_BubbleSort(uint32 regionCounter_u32, rba_Mpu_Region_tst *rba_Mpu_Region_ast)
{
    uint32 i_u32;
    uint32 j_u32;
    rba_Mpu_Region_tst tmp_st;


    for(i_u32 = regionCounter_u32 - 1u; i_u32 > 0u; i_u32--)
    {
        for(j_u32 = 1; j_u32 <= i_u32; j_u32++)
        {
            if(rba_Mpu_Region_ast[j_u32 - 1u].startAddress_u32 > rba_Mpu_Region_ast[j_u32].startAddress_u32)
            {
                tmp_st = rba_Mpu_Region_ast[j_u32 - 1u];
                rba_Mpu_Region_ast[j_u32 - 1u] = rba_Mpu_Region_ast[j_u32];
                rba_Mpu_Region_ast[j_u32] = tmp_st;
            }
        }
    }
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief Address region check function
 *
 * \param[in]   regionCounter_u32   number of regions
 * \param[in]   rba_Mpu_Region_ast  array structure with the different regions
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * This function checks the plausibility of the region address definitions.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint32 regionCounter_u32 = 1;
 *      Std_ReturnType xRet;
 *      rba_Mpu_Region_ast[1];
 *
 *      rba_Mpu_Region_st[0].startAddress_u32 = 0x00000000u;
 *      rba_Mpu_Region_st[0].endAddress_u32 = 0xFFFFFFFFu;
 *      rba_Mpu_Region_st[0].accessCfg_u32 = 0x00010003u;
 *
 *      xRet = rba_Mpu_CheckCoreRegionCfg(regionCounter_u32, rba_Mpu_Region_ast);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Mpu_CheckCoreRegionCfg(uint32 regionCounter_u32, const rba_Mpu_Region_tst rba_Mpu_Region_ast[])
{
    Std_ReturnType xRet = E_OK;

    uint32 index_u32;

    /* check the seperate regions of the core for the correct direction */
    index_u32 = 0;
    while((index_u32 < regionCounter_u32) && (xRet == E_OK))
    {
        if(rba_Mpu_Region_ast[index_u32].startAddress_u32 > rba_Mpu_Region_ast[index_u32].endAddress_u32)
        {
            // DET !!!
            xRet = E_NOT_OK;
        }
        else
        {
            // OK
            xRet = E_OK;
        }
        index_u32++;
    }

    /* check the correckt direction of the regions of the core */

    return xRet;
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief Address direction check function
 *
 * \param[in]   regionCounter_u32   number of regions
 * \param[in]   rba_Mpu_Region_ast  array structure with the different regions
 *
 * \retval  RBA_MPU_CORE0ID         core0
 * \retval  RBA_MPU_CORE1ID         core1
 * \retval  RBA_MPU_CORE2ID         core2
 * \retval  RBA_MPU_INVALID_ADDR          not OK
 *
 * This function check the separate regions of the core for the correct direction
 * and for the same address area of a core.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint32 regionCounter_u32 = 1;
 *      uint32 xRet;
 *      rba_Mpu_Region_ast[1];
 *
 *      rba_Mpu_Region_st[0].startAddress_u32 = 0x00000000u;
 *      rba_Mpu_Region_st[0].endAddress_u32 = 0xFFFFFFFFu;
 *      rba_Mpu_Region_st[0].accessCfg_u32 = 0x00010003u;
 *
 *      xRet = rba_Mpu_CheckAddresses(regionCounter_u32, rba_Mpu_Region_ast);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
uint32 rba_Mpu_CheckAddresses(uint32 regionCounter_u32, const rba_Mpu_Region_tst rba_Mpu_Region_ast[])
{
    uint32 returnValue_u32 = 0x00000000;        // return value of this function
    uint32 index_u32;

    /* check the seperate regions of the core for the correct direction and for the same address area of a core */
    index_u32 = 0;
    while((index_u32 < regionCounter_u32) && (returnValue_u32 != RBA_MPU_INVALID_ADDR))
    {
        // JDP core0 adress range check
        if((rba_Mpu_Region_ast[index_u32].startAddress_u32 >= RBA_MPU_CORE0_START_ADDR) &&
                (rba_Mpu_Region_ast[index_u32].endAddress_u32 <= RBA_MPU_CORE0_END_ADDR))
        {
            if((returnValue_u32 == RBA_MPU_CORE0ID) || (returnValue_u32 == 0x00000000u))
            {
                // OK
                returnValue_u32 = RBA_MPU_CORE0ID;
            }
            else
            {
                // error !!! --> break
                returnValue_u32 = RBA_MPU_INVALID_ADDR;
            }
        }

        // JDP core1 adress range check
        if((rba_Mpu_Region_ast[index_u32].startAddress_u32 >= RBA_MPU_CORE1_START_ADDR) &&
                (rba_Mpu_Region_ast[index_u32].endAddress_u32 <= RBA_MPU_CORE1_END_ADDR))
        {
            if((returnValue_u32 == RBA_MPU_CORE1ID) || (returnValue_u32 == 0x00000000u))
            {
                // OK
                returnValue_u32 = RBA_MPU_CORE1ID;
            }
            else
            {
                // error !!! --> break
                returnValue_u32 = RBA_MPU_INVALID_ADDR;
            }
        }

        // JDP core2 adress range check
        if((rba_Mpu_Region_ast[index_u32].startAddress_u32 >= RBA_MPU_CORE2_START_ADDR) &&
                (rba_Mpu_Region_ast[index_u32].endAddress_u32 <= RBA_MPU_CORE2_END_ADDR))
        {
            if((returnValue_u32 == RBA_MPU_CORE2ID) || (returnValue_u32 == 0x00000000u))
            {
                // OK
                returnValue_u32 = RBA_MPU_CORE2ID;
            }
            else
            {
                // error !!! --> break
                returnValue_u32 = RBA_MPU_INVALID_ADDR;
            }
        }

        index_u32++;
    }

    return returnValue_u32;
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief Address alignment check function
 *
 * \param[in]   regionCounter_u32   number of regions
 * \param[in]   rba_Mpu_Region_ast  array structure with the different regions
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * This function checks the 32Bit alignment for the different address regions.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint32 regionCounter_u32 = 1;
 *      Std_ReturnType xRet;
 *      rba_Mpu_Region_ast[1];
 *
 *      rba_Mpu_Region_st[0].startAddress_u32 = 0x00000000u;
 *      rba_Mpu_Region_st[0].endAddress_u32 = 0xFFFFFFFFu;
 *      rba_Mpu_Region_st[0].accessCfg_u32 = 0x00010003u;
 *
 *      xRet = rba_Mpu_CheckFor32ByteAddressAlignment(regionCounter_u32, rba_Mpu_Region_ast);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Mpu_CheckFor32ByteAddressAlignment(uint32 regionCounter_u32, const rba_Mpu_Region_tst rba_Mpu_Region_ast[])
{
    Std_ReturnType xRet = E_OK;
    uint32 index_u32;

    /* check the addresses for a 32Byte accuracy */
    index_u32 = 0;
    while((index_u32 < regionCounter_u32) && (xRet == E_OK))
    {
        if((rba_Mpu_Region_ast[index_u32].startAddress_u32 & RBA_MPU_ALIGNMENT) > 0x0u)
        {
            // no 32Byte alignment --> DET
            xRet = E_NOT_OK;
        }
        else if(((rba_Mpu_Region_ast[index_u32].endAddress_u32 + 1u) & RBA_MPU_ALIGNMENT) > 0x0u)
        {
            // no 32Byte alignment --> DET
            xRet = E_NOT_OK;
        }
        else
        {
            xRet = E_OK;
        }

        index_u32++;
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief Init function for the Crossbar MPU
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This is a API function which calls the Crossbar MPU configuration.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Mpu_CrossbarMpuInit();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Mpu_CrossbarMpuInit(void)
{
    rba_Mpu_SetCrossbarMpuConfiguration();
}

/* Stop MemMap for default code */
#define RBA_MPU_STOP_SEC_DEFAULT_CODE
#include "rba_Mpu_MemMap.h"
/* **************************** */

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
