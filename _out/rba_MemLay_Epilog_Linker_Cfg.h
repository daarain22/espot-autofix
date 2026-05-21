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

#ifndef RBA_MEMLAY_EPILOG_LCFG_H_
#define RBA_MEMLAY_EPILOG_LCFG_H_

/* provide symbols for a2l file generation */
rba_MemLay_CompRefDs0_u64 = rba_MemLay_PrologDS0_cst + 280;
rba_MemLay_CompIdLast_u64 = rba_MemLay_EpilogVDS_cst + 8;
rba_MemLay_CompIdDs0Ref_u64 = rba_MemLay_EpilogASW2_cst + 8;




#if(MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
_. = ASSERT (__PROTRAM0_START > RBA_MEMLAY_FIRMWARE_END,
             "Protected Ram must be bigger that first 8Kbyte of CPU0.DSPR because is used by firmware") ;
#endif
#if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    /* enforce workaround for decorated storage problem: all variables used for decorated storage must be located in RAM1/2 */
_. = ASSERT ((Os_lock_alarmaccess       >= RBA_MEMLAY_RAM1_START) && (Os_lock_alarmaccess       < RBA_MEMLAY_RAM1_END), "Decorated storage is only allowed in RAM1") ;
_. = ASSERT ((Os_lock_taskaccess        >= RBA_MEMLAY_RAM1_START) && (Os_lock_taskaccess        < RBA_MEMLAY_RAM1_END), "Decorated storage is only allowed in RAM1") ;
_. = ASSERT ((rba_BswSrv_LockCommon_st  >= RBA_MEMLAY_RAM1_START) && (rba_BswSrv_LockCommon_st  < RBA_MEMLAY_RAM1_END), "Decorated storage is only allowed in RAM1") ;
/* location of rba_BswSrv_LockLowPrio_st cannot be tested because symbol is not present in all cases */
#endif

_. = ASSERT (__ENVRAM_SIZE == RBA_MEMLAY_ENVRAM_CONF_SIZE,
             "Needed EnvRam Size is bigger than configured size! Change Value in EEP") ;

_. = ASSERT ((__SIZE_INTTAB & (__SIZE_INTTAB - 1)) == 0,
             "Interrupt vector table incomplete. Must be 2^n. Check OS!") ;

_. = ASSERT ((__INT_TABLE & (__SIZE_INTTAB - 1)) == 0,
             "Interrupt vector table misaligned. Must be aligned to its size. Check locate.inv!") ;

/* Check size of manually aligned DPRAM sections: */
/* As the compiler/linker cannot guarantee proper alignment, each section must only contain */
/* symbols with the same size as the specified alignment. */
_. = ASSERT (((__RAM0_A16384_START - __RAM0_A32768_START) & (32768 - 1)) == 0,
             "Size of section bss.ram0_a32768 is not a multiple of 32768!") ;
_. = ASSERT (((__RAM0_A8192_START - __RAM0_A16384_START)  & (16384  - 1)) == 0,
             "Size of section bss.ram0_a16384 is not a multiple of 16384!") ;
_. = ASSERT (((__RAM0_A4096_START - __RAM0_A8192_START)  & (8192 - 1)) == 0,
             "Size of section bss.ram0_a8192 is not a multiple of 8192!") ;
_. = ASSERT (((__RAM0_A2048_START  - __RAM0_A4096_START)  & (4096  - 1)) == 0,
             "Size of section bss.ram0_a4096 is not a multiple of 4096!") ;
_. = ASSERT (((__RAM0_A1024_START  - __RAM0_A2048_START)   & (2048   - 1)) == 0,
             "Size of section bss.ram0_a2048 is not a multiple of 2048!") ;
_. = ASSERT (((__RAM0_A512_START - __RAM0_A1024_START) & (1024 - 1)) == 0,
             "Size of section bss.ram0_a1024 is not a multiple of 1024!") ;
_. = ASSERT (((__RAM0_A256_START - __RAM0_A512_START)  & (512  - 1)) == 0,
             "Size of section bss.ram0_a512 is not a multiple of 512!") ;
_. = ASSERT (((__RAM0_A128_START - __RAM0_A256_START)  & (256  - 1)) == 0,
             "Size of section bss.ram0_a256 is not a multiple of 256!") ;
_. = ASSERT (((__RAM0_A64_START  - __RAM0_A128_START)  & (128  - 1)) == 0,
             "Size of section bss.ram0_a128 is not a multiple of 128!") ;
_. = ASSERT (((__RAM0_A32_START  - __RAM0_A64_START)   & (64   - 1)) == 0,
             "Size of section bss.ram0_a64 is not a multiple of 64!") ;
_. = ASSERT (((__RAM0_A16_START  - __RAM0_A32_START)   & (32   - 1)) == 0,
             "Size of section bss.ram0_a32 is not a multiple of 32!") ;
_. = ASSERT (((__RAM0_A8_START   - __RAM0_A16_START)   & (16   - 1)) == 0,
             "Size of section bss.ram0_a16 is not a multiple of 16!") ;

/* Check alignment of ram data. __HUGE_ALIGN_RAM0_ALIGN is calculated in group.inv. It is always 2^n. */
_. = ASSERT (((__RAM0_A32768_START) & (__HUGE_ALIGN_RAM0_ALIGN - 1)) == 0,
             "Start of special alignment data is not aligned properly. This is most possibly caused by a editing error in locate.inv.") ;

#if ( MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV1 )   /*Dev1_JDP only has RAM0 */
/* Check size of manually aligned DPRAM sections: */
/* As the compiler/linker cannot guarantee proper alignment, each section must only contain */
/* symbols with the same size as the specified alignment. */
_. = ASSERT (((__RAM1_A16384_START - __RAM1_A32768_START) & (32768 - 1)) == 0,
             "Size of section bss.ram1_a32768 is not a multiple of 32768!") ;
_. = ASSERT (((__RAM1_A8192_START - __RAM1_A16384_START)  & (16384  - 1)) == 0,
             "Size of section bss.ram1_a16384 is not a multiple of 16384!") ;
_. = ASSERT (((__RAM1_A4096_START - __RAM1_A8192_START)  & (8192 - 1)) == 0,
             "Size of section bss.ram1_a8192 is not a multiple of 8192!") ;
_. = ASSERT (((__RAM1_A2048_START  - __RAM1_A4096_START)  & (4096  - 1)) == 0,
             "Size of section bss.ram1_a4096 is not a multiple of 4096!") ;
_. = ASSERT (((__RAM1_A1024_START  - __RAM1_A2048_START)   & (2048   - 1)) == 0,
             "Size of section bss.ram1_a2048 is not a multiple of 2048!") ;
_. = ASSERT (((__RAM1_A512_START - __RAM1_A1024_START) & (1024 - 1)) == 0,
             "Size of section bss.ram1_a1024 is not a multiple of 1024!") ;
_. = ASSERT (((__RAM1_A256_START - __RAM1_A512_START)  & (512  - 1)) == 0,
             "Size of section bss.ram1_a512 is not a multiple of 512!") ;
_. = ASSERT (((__RAM1_A128_START - __RAM1_A256_START)  & (256  - 1)) == 0,
             "Size of section bss.ram1_a256 is not a multiple of 256!") ;
_. = ASSERT (((__RAM1_A64_START  - __RAM1_A128_START)  & (128  - 1)) == 0,
             "Size of section bss.ram1_a128 is not a multiple of 128!") ;
_. = ASSERT (((__RAM1_A32_START  - __RAM1_A64_START)   & (64   - 1)) == 0,
             "Size of section bss.ram1_a64 is not a multiple of 64!") ;
_. = ASSERT (((__RAM1_A16_START  - __RAM1_A32_START)   & (32   - 1)) == 0,
             "Size of section bss.ram1_a32 is not a multiple of 32!") ;
_. = ASSERT (((__RAM1_A8_START   - __RAM1_A16_START)   & (16   - 1)) == 0,
             "Size of section bss.ram1_a16 is not a multiple of 16!") ;

/* Check alignment of ram data. __HUGE_ALIGN_RAM1_ALIGN is calculated in group.inv. It is always 2^n. */
_. = ASSERT (((__RAM1_A32768_START) & (__HUGE_ALIGN_RAM1_ALIGN - 1)) == 0,
             "Start of special alignment data is not aligned properly. This is most possibly caused by a editing error in locate.inv.") ;

/* Check size of manually aligned DPRAM sections: */
/* As the compiler/linker cannot guarantee proper alignment, each section must only contain */
/* symbols with the same size as the specified alignment. */
_. = ASSERT (((__RAM2_A16384_START - __RAM2_A32768_START) & (32768 - 1)) == 0,
             "Size of section bss.ram2_a32768 is not a multiple of 32768!") ;
_. = ASSERT (((__RAM2_A8192_START - __RAM2_A16384_START)  & (16384  - 1)) == 0,
             "Size of section bss.ram2_a16384 is not a multiple of 16384!") ;
_. = ASSERT (((__RAM2_A4096_START - __RAM2_A8192_START)  & (8192 - 1)) == 0,
             "Size of section bss.ram2_a8192 is not a multiple of 8192!") ;
_. = ASSERT (((__RAM2_A2048_START  - __RAM2_A4096_START)  & (4096  - 1)) == 0,
             "Size of section bss.ram2_a4096 is not a multiple of 4096!") ;
_. = ASSERT (((__RAM2_A1024_START  - __RAM2_A2048_START)   & (2048   - 1)) == 0,
             "Size of section bss.ram2_a2048 is not a multiple of 2048!") ;
_. = ASSERT (((__RAM2_A512_START - __RAM2_A1024_START) & (1024 - 1)) == 0,
             "Size of section bss.ram2_a1024 is not a multiple of 1024!") ;
_. = ASSERT (((__RAM2_A256_START - __RAM2_A512_START)  & (512  - 1)) == 0,
             "Size of section bss.ram2_a512 is not a multiple of 512!") ;
_. = ASSERT (((__RAM2_A128_START - __RAM2_A256_START)  & (256  - 1)) == 0,
             "Size of section bss.ram2_a256 is not a multiple of 256!") ;
_. = ASSERT (((__RAM2_A64_START  - __RAM2_A128_START)  & (128  - 1)) == 0,
             "Size of section bss.ram2_a128 is not a multiple of 128!") ;
_. = ASSERT (((__RAM2_A32_START  - __RAM2_A64_START)   & (64   - 1)) == 0,
             "Size of section bss.ram2_a64 is not a multiple of 64!") ;
_. = ASSERT (((__RAM2_A16_START  - __RAM2_A32_START)   & (32   - 1)) == 0,
             "Size of section bss.ram2_a32 is not a multiple of 32!") ;
_. = ASSERT (((__RAM2_A8_START   - __RAM2_A16_START)   & (16   - 1)) == 0,
             "Size of section bss.ram2_a16 is not a multiple of 16!") ;

/* Check alignment of ram data. __HUGE_ALIGN_RAM2_ALIGN is calculated in group.inv. It is always 2^n. */
_. = ASSERT (((__RAM2_A32768_START) & (__HUGE_ALIGN_RAM2_ALIGN - 1)) == 0,
             "Start of special alignment data is not aligned properly. This is most possibly caused by a editing error in locate.inv.") ;


/* Check size of manually aligned DPRAM sections: */
/* As the compiler/linker cannot guarantee proper alignment, each section must only contain */
/* symbols with the same size as the specified alignment. */
_. = ASSERT (((__SYSRAM_A16384_START - __SYSRAM_A32768_START) & (32768 - 1)) == 0,
             "Size of section bss.ram2_a32768 is not a multiple of 32768!") ;
_. = ASSERT (((__SYSRAM_A8192_START - __SYSRAM_A16384_START)  & (16384  - 1)) == 0,
             "Size of section bss.ram2_a16384 is not a multiple of 16384!") ;
_. = ASSERT (((__SYSRAM_A4096_START - __SYSRAM_A8192_START)  & (8192 - 1)) == 0,
             "Size of section bss.ram2_a8192 is not a multiple of 8192!") ;
_. = ASSERT (((__SYSRAM_A2048_START  - __SYSRAM_A4096_START)  & (4096  - 1)) == 0,
             "Size of section bss.ram2_a4096 is not a multiple of 4096!") ;
_. = ASSERT (((__SYSRAM_A1024_START  - __SYSRAM_A2048_START)   & (2048   - 1)) == 0,
             "Size of section bss.ram2_a2048 is not a multiple of 2048!") ;
_. = ASSERT (((__SYSRAM_A512_START - __SYSRAM_A1024_START) & (1024 - 1)) == 0,
             "Size of section bss.ram2_a1024 is not a multiple of 1024!") ;
_. = ASSERT (((__SYSRAM_A256_START - __SYSRAM_A512_START)  & (512  - 1)) == 0,
             "Size of section bss.ram2_a512 is not a multiple of 512!") ;
_. = ASSERT (((__SYSRAM_A128_START - __SYSRAM_A256_START)  & (256  - 1)) == 0,
             "Size of section bss.ram2_a256 is not a multiple of 256!") ;
_. = ASSERT (((__SYSRAM_A64_START  - __SYSRAM_A128_START)  & (128  - 1)) == 0,
             "Size of section bss.ram2_a128 is not a multiple of 128!") ;
_. = ASSERT (((__SYSRAM_A32_START  - __SYSRAM_A64_START)   & (64   - 1)) == 0,
             "Size of section bss.ram2_a64 is not a multiple of 64!") ;
_. = ASSERT (((__SYSRAM_A16_START  - __SYSRAM_A32_START)   & (32   - 1)) == 0,
             "Size of section bss.ram2_a32 is not a multiple of 32!") ;
_. = ASSERT (((__SYSRAM_A8_START   - __SYSRAM_A16_START)   & (16   - 1)) == 0,
             "Size of section bss.ram2_a16 is not a multiple of 16!") ;


/* Check alignment of ram data. __HUGE_ALIGN_SYSRAM_ALIGN is calculated in group.inv. It is always 2^n. */
_. = ASSERT (((__SYSRAM_A32768_START) & (__HUGE_ALIGN_SYSRAM_ALIGN - 1)) == 0,
             "Start of special alignment data is not aligned properly. This is most possibly caused by a editing error in locate.inv.") ;
#endif 
_. = ASSERT (((__DMA_BUFFER_END & 0xFFFF8000) - (__DMA_BUFFER_START & 0xFFFF8000)) == 0,
              "DMA Buffer must not cross 32k alignment border");

_. = ASSERT (((__DMA_INIT_BUFFER_END & 0xFFFF8000) - (__DMA_INIT_BUFFER_START & 0xFFFF8000)) == 0,
              ".data.initvar.dma_buffer must not cross 32k alignment border");

_. = ASSERT (((__DMA_CONST_END & 0xFFFF8000) - (__DMA_CONST_START & 0xFFFF8000)) == 0,
              ".rodata.dma must not cross 32k alignment border");

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
_. = ASSERT (RBA_MEMLAY_OFFSET_NONCACHED == 0x20000000,
             "RBA_MEMLAY_OFFSET_NONCACHED must be 0x20000000. Do not overwrite this in locate.inv!") ;
#endif


_. = ASSERT ((__INITVAR_SDATA_REINI_VAR0_SIZE & (8 - 1)) == 0,
             "Size of section .sdata.ReIni.var0 is not a multiple of 8!");
_. = ASSERT ((__INITVAR_SDATA_REINI_VAR1_SIZE & (8 - 1)) == 0,
             "Size of section .sdata.ReIni.var1 is not a multiple of 8!");
#ifdef RBA_MEMLAY_RAM2_START
_. = ASSERT ((__INITVAR_SDATA_REINI_VAR2_SIZE & (8 - 1)) == 0,
             "Size of section ..sdata.ReIni.var0 is not a multiple of 8!");
#endif
#ifdef SMALL_SYSRAM0
_. = ASSERT ((__INITVARSYS_SDATA_SIZE & (8 - 1)) == 0,
             "Size of section .sdata.initvarsys is not a multiple of 8!");
#endif

_. = ASSERT ((__INITVAR0_SDATA_SIZE & (8 - 1)) == 0,
             "Size of section .sdata.initvar0 is not a multiple of 8!");
_. = ASSERT ((__INITVAR1_SDATA_SIZE & (8 - 1)) == 0,
             "Size of section .sdata.initvar1 is not a multiple of 8!");
#ifdef RBA_MEMLAY_RAM2_START
_. = ASSERT ((__INITVAR2_SDATA_SIZE & (8 - 1)) == 0,
             "Size of section .sdata.initvar2 is not a multiple of 8!");
#endif
_. = ASSERT ((__INITVARSYS_DATA_SIZE & (8 - 1)) == 0,
             "Size of section .data.initvarsys is not a multiple of 8!");

_. = ASSERT ((__INITVAR0_DATA_REINI_VAR0_SIZE & (8 - 1)) == 0,
             "Size of section .data.ReIni.var0 is not a multiple of 8!");
_. = ASSERT ((__INITVAR1_DATA_REINI_VAR1_SIZE & (8 - 1)) == 0,
             "Size of section .data.ReIni.var1 is not a multiple of 8!");
#ifdef RBA_MEMLAY_RAM2_START
_. = ASSERT ((__INITVAR2_DATA_REINI_VAR2_SIZE & (8 - 1)) == 0,
             "Size of section .data.ReIni.var2 is not a multiple of 8!");
#endif
_. = ASSERT ((__INITVARSYS_DATA_REINI_VARSYS_SIZE & (8 - 1)) == 0,
             "Size of section .data.initvarsys is not a multiple of 8!");

_. = ASSERT ((__INITVAR0_DATA_SIZE & (8 - 1)) == 0,
             "Size of section .data.initvar0 is not a multiple of 8!");
_. = ASSERT ((__INITVAR1_DATA_SIZE & (8 - 1)) == 0,
             "Size of section .data.initvar1 is not a multiple of 8!");
#ifdef RBA_MEMLAY_RAM2_START
_. = ASSERT ((__INITVAR2_DATA_SIZE & (8 - 1)) == 0,
             "Size of section .data.initvar2 is not a multiple of 8!");
#endif
_. = ASSERT ((__INITVARSYS_DATA_SIZE & (8 - 1)) == 0,
             "Size of section .data.initvarsys is not a multiple of 8!");

_. = ASSERT ((__PRAM_FNC_0_SIZE & (8 - 1)) == 0,
             "Size of section .code_pram_0 is not a multiple of 8!");
_. = ASSERT ((__PRAM_FNC_1_SIZE & (8 - 1)) == 0,
             "Size of section .code_pram_1 is not a multiple of 8!");
#ifdef RBA_MEMLAY_PRAM2_START
_. = ASSERT ((__PRAM_FNC_2_SIZE & (8 - 1)) == 0,
             "Size of section .code_pram_2 is not a multiple of 8!");
#endif
_. = ASSERT ((__PRAM_FNC_ALL_SIZE & (8 - 1)) == 0,
             "Size of section .code_pram_all is not a multiple of 8!");
_. = ASSERT ((__INITDMA_DATA_SIZE & (8 - 1)) == 0,
             "Size of section .data.initDma is not a multiple of 8!");

_. = ASSERT ((__INITVAR0_SDATA_FLASH_START & (8 - 1)) == 0,
             "__INITVAR0_SDATA_FLASH_START must be 8 byte aligned!");
_. = ASSERT ((__INITVAR1_SDATA_FLASH_START & (8 - 1)) == 0,
             "__INITVAR1_SDATA_FLASH_START must be 8 byte aligned!");
_. = ASSERT ((__INITVAR2_SDATA_FLASH_START & (8 - 1)) == 0,
             "__INITVAR2_SDATA_FLASH_START must be 8 byte aligned!");
#ifdef SMALL_SYSRAM0
_. = ASSERT ((__INITVARSYS_SDATA_FLASH_START & (8 - 1)) == 0,
             "__INITVARSYS_SDATA_FLASH_START must be 8 byte aligned!");
#endif
_. = ASSERT ((__INITVAR0_DATA_FLASH_START & (8 - 1)) == 0,
             "__INITVAR0_DATA_FLASH_START must be 8 byte aligned!");
_. = ASSERT ((__INITVAR1_DATA_FLASH_START & (8 - 1)) == 0,
             "__INITVAR1_DATA_FLASH_START must be 8 byte aligned!");
#ifdef RBA_MEMLAY_RAM2_START
_. = ASSERT ((__INITVAR2_DATA_FLASH_START & (8 - 1)) == 0,
             "__INITVAR2_DATA_FLASH_START must be 8 byte aligned!");
#endif
_. = ASSERT ((__INITVARSYS_DATA_FLASH_START & (8 - 1)) == 0,
             "__INITVARSYS_DATA_FLASH_START must be 8 byte aligned!");
_. = ASSERT ((__PRAM_FNC_0_FLASH_START & (8 - 1)) == 0,
             "__PRAM_FNC_0_FLASH_START must be 8 byte aligned!");
_. = ASSERT ((__PRAM_FNC_1_FLASH_START & (8 - 1)) == 0,
             "__PRAM_FNC_1_FLASH_START must be 8 byte aligned!");
#ifdef RBA_MEMLAY_PRAM2_START
_. = ASSERT ((__PRAM_FNC_2_FLASH_START & (8 - 1)) == 0,
             "__PRAM_FNC_2_FLASH_START must be 8 byte aligned!");
#endif
_. = ASSERT ((__PRAM_FNC_ALL_FLASH_START & (8 - 1)) == 0,
             "__PRAM_FNC_ALL_FLASH_START must be 8 byte aligned!");
_. = ASSERT ((__INITDMA_DATA_FLASH_START & (8 - 1)) == 0,
             "__INITDMA_DATA_FLASH_START must be 8 byte aligned!");

_. = ASSERT ((__RAM0_CORE_PROT_START & (32 - 1)) == 0,
              "__RAM0_CORE_PROT_START must be 32 byte aligned!");
_. = ASSERT ((__RAM1_CORE_PROT_START & (32 - 1)) == 0,
              "__RAM1_CORE_PROT_START must be 32 byte aligned!");
#ifdef RBA_MEMLAY_RAM2_START
_. = ASSERT ((__RAM2_CORE_PROT_START & (32 - 1)) == 0,
              "__RAM2_CORE_PROT_START must be 32 byte aligned!");
#endif


#endif /* RBA_MEMLAY_EPILOG_LCFG_HT_ */

