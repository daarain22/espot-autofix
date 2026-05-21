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
 *              header file for reset modul
 *
 * \scope           API
 *********************************************************************************************************************
 */
#ifndef RBA_RESET_PRV_H
#define RBA_RESET_PRV_H

#include "rba_Reset_CB.h"
#include "Mcu.h"
#include "Mcu_rba_Reset.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_SCU_H
#include RBA_REG_SMU_H
#else
#include RBA_REG_MC_ME_H
#include RBA_REG_FLASH_H
#include RBA_REG_PFLASH_H
#endif

/* defines */
/* Pattern for marker which indicate after watchdog trap the system should be shut off */
#define RBA_RESET_WDT_SHUTOFF     0xED78u

/* pattern for PORST detection */
#define RBA_RESET_PORSTPATTERN  0xABCD1234uL

/* mask for reset config table */
#define RBA_RESET_CONFTABLE_MSK 0xF000uL

/* mask for reset conf id */
#define RBA_RESET_CONFID_MSK    0x0FFFuL

/* macro for configuration access */
#define RBA_RESET_GETCONFIG(conf, table, index) (*((const uint8*)(*((conf)+(table)))+(index)))

/* macro for simple complement */
#define RBA_RESET_STORE_COMPL(word) (~(word))


/* enumerators */
/* enumerator for history buffer handling via application (clearing from history buffer) */
typedef enum
{
    RBA_RESET_HISTBUF_IDLE,
    RBA_RESET_HISTBUF_INIT,
    RBA_RESET_HISTBUF_INITPOLL
}rba_Reset_StateHistBufProc_ten;


/* typedef structs */
/* typedef for extended reset history buffer */
typedef struct
{
    uint32 TiBuffer_u32[RBA_RESET_HISTBUF_SIZE];                                           /* buffer for timestamps */
    uint16 IdBuffer_u16[RBA_RESET_HISTBUF_SIZE];                                            /* buffer for reset ids */
    uint8  Index_u8;                                                                     /* index to the next entry */
    uint32 Addr_u32[RBA_RESET_HISTBUF_SIZE];     /* buffer for addresses. must be last element, because in older SB */
                                                 /* this element is not part of struct                              */
}rba_Reset_ExtHist_tst;


/* extern declarations of variables */
/* pointer to ASW configuration */
RBA_MEMLAY_USE_FIRSTAVAILABLE (extern const rba_Reset_Conf_tst, **rba_Reset_CurConf_ppcst);

/* variable for reset history buffer handling */
RBA_MEMLAY_USE_PORSTRAM (extern uint32, rba_Reset_PORSTDetected_u32);

/* variable for spinlock handling */
#if(RBA_MEMLAY_MAKE_ENVIRONMENT == BOOTCTRL)
RBA_BOOTCTRL_USE_FIXRAM(extern volatile uint32, rba_Reset_ResetLock_u32);
#else
#define RBA_RESET_START_SEC_VAR_CLEARED_32
#include "rba_Reset_MemMap.h"
extern volatile uint32 rba_Reset_ResetLock_u32;
#define RBA_RESET_STOP_SEC_VAR_CLEARED_32
#include "rba_Reset_MemMap.h"
#endif

/* table of different loopconditions */
#define RBA_RESET_START_SEC_CONST_UNSPECIFIED
#include "rba_Reset_MemMap.h"
extern const rba_Reset_LoopCond_tst rba_Reset_LoopCondTable_cst[];
#define RBA_RESET_STOP_SEC_CONST_UNSPECIFIED
#include "rba_Reset_MemMap.h"



/**
 *********************************************************************************************************************
 * rba_Reset_GetResetLock - lock mechanism for rba_Reset. Only one core should trigger the reset
 *                          This function will set the rba_Reset corresponding spinlock.
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
LOCAL_INLINE void rba_Reset_GetResetLock(void)
{
    uint32 Swap_u32;

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

    /* suspend all interrupts unconditionally */
    asm volatile ("disable":::"memory");

    /* try to set lock for current core: Only the first swap instruction receives 0 */
    Swap_u32 = 1uL;
    asm volatile(" swap.w [%1]0,%0 " : "+d"(Swap_u32) : "a"(&rba_Reset_ResetLock_u32): "memory");

#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

    /* suspend all interrupts unconditionally */
    asm volatile ("wrteei 0":::"memory");

    /* try to set lock for current core: Only the first read instruction with swap decoration receives 0 */
    Swap_u32 = 0x5FFF0000; /* 0x5*******: Swap decoration */
                           /* 0x*FFF0000: Swap value */
    asm volatile (" lwdx %0,%0,%1 " : "+r"(Swap_u32) : "r" (&rba_Reset_ResetLock_u32) : "memory");

#else
#error "Machine family not supported"
#endif

    /* only the first core returns. The other cores go into a endless loop until reset */
    if(Swap_u32 != 0uL)
    {
        // TODO: add time evaluation. After 10ms a hard reset can be done
        while(1)
        {
            ;
        }
    }
}

/**
 *********************************************************************************************************************
 * rba_Reset_ClrResetLock - lock mechanism for rba_Reset. Only one core should trigger the reset
 *                          This function will reset the rba_Reset corresponding spinlock.
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
LOCAL_INLINE void rba_Reset_ClrResetLock(void)
{
    /* clear spinlock variable, only to be sure that the variable is cleared in the next driving cycle */
    /* will normally also be cleared in SB                                                             */
    rba_BswSrv_SyncWrite32(&rba_Reset_ResetLock_u32, 0);
}

/**
 *********************************************************************************************************************
 * rba_Reset_PerformReset - causes the reset in the controller
 *
 * \param           uint32 mode_u32
 *                  mode_u32 == 0: trigger short functional reset
 *                  mode_u32 == 1: trigger destructive reset
 * \return          none
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
LOCAL_INLINE void rba_Reset_PerformReset(uint32 mode_u32)
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
/* ------------------------start IFX -------------------------------------------------------------------------------- */

    (void)mode_u32;               /* variable not used for Ifx controller */
    /* Halt in debug mode */
    RBA_BSWSRV_DEBUG_HALT();

    /* unlock WDT_CON0 register */
    Mcu_Rb_UnlockWDTCON0(MCU_RB_SAFETY_WDT);
    /* reset ENDINIT protection  */
    Mcu_Rb_ModifyWDTCON0(0x0, 0x1UL, MCU_RB_SAFETY_WDT);
    /* SMU kernel reset should only be done, when SMU reset is enabled in SCU_RSTCON */
    /* SMU kernel reset should only be done, when safety endinit is reset -> timeout mode active */
    /* check if reset safety endinit was successful is not necessary because */
    /* next writing to SCU_RSTCON will lead to a trap in this case           */
    /* guarantee that SMU reset is enabled */
    rba_Reg_SetBitField(SCU, RSTCON, RSTCON_SMU, 2);
    /* SMU_KRST1 set bit RST to request for a smu kernel reset */
    rba_Reg_SetBit(SMU, KRST1, KRST1_RST);
    /* SMU_KRST0 set bit RST to request for a smu kernel reset */
    rba_Reg_SetBit(SMU, KRST0, KRST0_RST);
    /* be sure that commands finished before next code execution */
    RBA_BSWSRV_IFX_DSYNC();
    RBA_BSWSRV_IFX_ISYNC();
    /* clear spinlock */
    /* this inline call must be done directly before triggering the reset     */
    /* no other command should be set between this call and the reset trigger */
    rba_Reset_ClrResetLock();
    /* restart the system */
    rba_Reg_SetBit(SCU, SWRSTCON, SWRSTCON_SWRSTREQ);
    /* no other commands should be executed -> problem in RAM-mode the executing of code is as fast,           */
    /* that the cpu executes additional command within the time from setting reset bit til executing the reset */
    /* Due to that the while(1)-loop is implemented. cpu waits at this position til reset is executed          */
    /* A direct insert of while(1) leads to a compiler warning "candidate for noreturn". Declaration with      */
    /* attribute no_return leads to that, that the function which calls this function creates the mentioned    */
    /* warning.                                                                                                */
    asm volatile ("j .       ");
/* ------------------------end IFX ---------------------------------------------------------------------------------- */
#elif(MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV1)
/* ------------------------start JDP -------------------------------------------------------------------------------- */
/* ------------------------not Jdp Dev1 ----------------------------------------------------------------------------- */

    /* Halt in debug mode */
    RBA_BSWSRV_DEBUG_HALT();

#if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    /* Initialise overlay registers: deactivate overlay mechanism like in PowerOn reset case */
    PFLASH_0.PFCRDE = 0;
    PFLASH_1.PFCRDE = 0;
    PFLASH_0.PFCRCR = 0;
    PFLASH_1.PFCRCR = 0;
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    PFLASH.PFCRDE = 0;
    PFLASH.PFCRCR = 0;
#endif

    /* abort pending erase/program on DFlash                                                                          */
    /* reset during pending erase DFlash/PFlash leads to ~200ms delayed startup time.                                 */
    /* Controller waits til end of erase, after that the BAF code is executed                                         */
    FLASH.MCR = (FLASH.MCR & 0x00000FFEuL);    /* Clear bit31: MCR.EHV = 0 ->  rba_Reg_ClrBit(FLASH, MCR, MCR_EHV);   */
    while((boolean)rba_Reg_GetBit(FLASH, MCR, MCR_DONE) == (boolean)0)  /* while (MCR.Done == 0)  datasheet -> max. 20,8us */
    {
    ;                                                              /* do nothing                                      */
    }
    FLASH.MCR = (FLASH.MCR & 0x00000FEBuL);    /* Clear bit29: MCR.ERS = 0 -> rba_Reg_ClrBit(FLASH, MCR, MCR_ERS);    */
                                               /* Clear bit27: MCR.PGM = 0 -> rba_Reg_ClrBit(FLASH, MCR, MCR_PGM);    */

    /* clear spinlock */
    /* this inline call must be done directly before triggering the reset     */
    /* no other command should be set between this call and the reset trigger */
    rba_Reset_ClrResetLock();

    if(mode_u32 == RESET_SWDESTRST_MODE)
    {
        // 1111 RESET (triggers a destructive reset event); KEY:0101101011110000 (0x5AF0)
        MC_ME.MCTL = 0xF0005AF0uL;
        // 0000 RESET (triggers a destructive reset event); INVERTED KEY:1010010100001111 (0xA50F)
        MC_ME.MCTL = 0xF000A50FuL;
    }
    else
    {
        // 0000 RESET (triggers a functional reset event); KEY:0101101011110000 (0x5AF0)
        MC_ME.MCTL = 0x00005AF0;
        // 0000 RESET (triggers a functional reset event); INVERTED KEY:1010010100001111 (0xA50F)
        MC_ME.MCTL = 0x0000A50F;
    }
    /* no other commands should be executed -> problem in RAM-mode the executing of code is as fast,           */
    /* that the cpu executes additional command within the time from setting reset bit til executing the reset */
    /* Due to that the while(1)-loop is implemented. cpu waits at this position til reset is executed          */
    /* A direct insert of while(1) leads to a compiler warning "candidate for noreturn". Declaration with      */
    /* special attribute leads to that, that the call function of this function creates the mentioned warning. */
    asm volatile("1: se_b 1b");
#else
/* ------------------------ Jdp Dev1 -------------------------------------------------------------------------------- */

    /* Initialise overlay registers: deactivate overlay mechanism like in PowerOn reset case */
    PFLASH.PFCRDE = 0;
    PFLASH.PFCRCR = 0;

    /* Only necessary for Dev1 because HW errata "e5087:                                                      */
    /* Flash: Short functional reset causes flash error"                                                      */
    /* is not fixed.                                                                                          */
    /* BEGINN: workaround for buggy jdp Dev1 hardware                                                         */
    /* workaround for buggy controller -> reset should be triggered from RAM-area not from flash              */
    /* By triggering of reset within flash some resets didn't work because of flash access problems           */
    /* Due to that the reset commands are copied in RAM and then the reset is triggered by calling  the array */
    /* with the hex-code for reseting workaround is only necessary for cut1 controller from Jdp               */
    void (*xFct_pf)(void);
    volatile uint32 dummyArray[6];
    dummyArray[0]= 0x70FFE7FC;                                /* opcode based on rba_Reset_TrgRstWorkaround() */
    dummyArray[1]= 0x1CE78000;
    dummyArray[2]= 0x700B02F0;
    dummyArray[3]= 0xD1074800;
    dummyArray[4]= 0x7014C50F;
    dummyArray[5]= 0xD107E800;

    /* Halt in debug mode */
    RBA_BSWSRV_DEBUG_HALT();
    /* abort pending erase/program on DFlash                                                                          */
    /* reset during pending erase DFlash/PFlash leads to ~200ms delayed startup time.                                 */
    /* Controller waits til end of erase, after that the BAF code is executed                                         */

    FLASH.MCR = (FLASH.MCR & 0x00000FFEul);    /* Clear bit31: MCR.EHV = 0 ->  rba_Reg_ClrBit(FLASH, MCR, MCR_EHV);   */
    while(rba_Reg_GetBit(FLASH, MCR, MCR_DONE) == 0)               /* while (MCR.Done == 0)  datasheet -> max. 20,8us */
    {
    ;                                                              /* do nothing                                      */
    }
    FLASH.MCR = (FLASH.MCR & 0x00000FEBul);    /* Clear bit29: MCR.ERS = 0 -> rba_Reg_ClrBit(FLASH, MCR, MCR_ERS);    */
                                               /* Clear bit27: MCR.PGM = 0 -> rba_Reg_ClrBit(FLASH, MCR, MCR_PGM);    */

    /* clear spinlock */
    /* this inline call must be done directly before triggering the reset     */
    /* no other command should be set between this call and the reset trigger */
    rba_Reset_ClrResetLock();

    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here  */
    /* set function pointer to array which is located on stack */
    xFct_pf = (void (*)(void))(uint32)&dummyArray[0];
    /* jump to reset execution in RAM */
    (*xFct_pf)();
    /* END: workaround for buggy jdp hardware */
/* ------------------------end JDP ---------------------------------------------------------------------------------- */
#endif
}

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
