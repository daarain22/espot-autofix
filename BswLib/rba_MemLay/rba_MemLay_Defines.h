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


#ifndef _RBA_MEMLAY_DEFINES_H
#define _RBA_MEMLAY_DEFINES_H

/* for import of FAR adressed linker labels */

/* MR12 RULE 20.7 VIOLATION: linker command no () needed */
#if  defined(__arm__)
    #define RBA_MEMLAY_USE_LABEL(typ, var)                typ var __attribute__ ((section(".label_only")))
#else
    #define RBA_MEMLAY_USE_LABEL(typ, var)                typ var __attribute__ ((asection(".label_only","f=awB")))
#endif
/* Force inlining */
#define RBA_MEMLAY_USE_FORCE_INLINE(fct)                  static inline fct __attribute__ ((always_inline)); \
                                                          static inline fct
/* Functions in Scratch Pad Ram */
/* MR12 RULE 20.7 VIOLATION: linker command no () needed */
    #if (defined(MCU_RB_MACHINE_FAM))
        #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            #define RBA_MEMLAY_USE_PRAM_CODE(fct)                    fct __attribute__ ((asection(".text_vle.spram","f=axv")))
        #else
            #if defined (__TASKING__) 
				#define RBA_MEMLAY_USE_PRAM_CODE(typ, var)                fct __attribute__ ((section(".text.spram","f=ax")))
			#else
            #define RBA_MEMLAY_USE_PRAM_CODE(fct)                    fct __attribute__ ((asection(".text.spram","f=ax")))
			#endif
         #endif
    #else
        #error "MCU_RB_MACHINE_FAM undefined"
    #endif
#if defined (__TASKING__) 
#define RBA_MEMLAY_USE_CALDATA(typ, var)                  typ var __attribute__ ((section(".caldata","f=a")))
#define RBA_MEMLAY_USE_FIRSTAVAILABLE(typ, var)           typ var __attribute__ ((section(".bss.ram_firstavailable","f=awB")))
#define RBA_MEMLAY_USE_PORSTRAM(typ, var)                 typ var __attribute__ ((section(".bss.porst_clrd","f=awB")))
#define RBA_MEMLAY_USE_ENVRAM(typ, var)                   typ var __attribute__ ((section(".bss.envram","f=awB")))
#define RBA_MEMLAY_USE_PROTRAM(typ, var)                  typ var __attribute__ ((section(".bss.protram","f=awB")))
#define RBA_MEMLAY_USE_PROTRAM0(typ, var)                  typ var __attribute__ ((section(".bss.protram0","f=awB")))
#define RBA_MEMLAY_USE_PROTRAM1(typ, var)                  typ var __attribute__ ((section(".bss.protram1","f=awB")))
#define RBA_MEMLAY_USE_EDRAM_STANDBY(typ, var)            typ var __attribute__ ((section(".bss.edram_standby","f=awB")))
#define RBA_MEMLAY_USE_EDRAM_CLEAR(typ, var)              typ var __attribute__ ((section(".bss.edram_clear","f=awB")))
#define RBA_MEMLAY_USE_EDRAM_POWERFAIL(typ, var)          typ var __attribute__ ((section(".bss.edram_powerfail","f=awB")))
#define RBA_MEMLAY_USE_EDRAM_FIXCAL(typ, var)             typ var __attribute__ ((section(".bss.edram_fixcal","f=awB")))
#define RBA_MEMLAY_USE_RAM0_A32768(typ, var)               typ var __attribute__ ((section(".bss.ram0_a32768","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A16384(typ, var)               typ var __attribute__ ((section(".bss.ram0_a16384","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A8192(typ, var)                typ var __attribute__ ((section(".bss.ram0_a8192","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A4096(typ, var)                typ var __attribute__ ((section(".bss.ram0_a4096","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A2048(typ, var)                typ var __attribute__ ((section(".bss.ram0_a2048","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A1024(typ, var)                typ var __attribute__ ((section(".bss.ram0_a1024","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A512(typ, var)                 typ var __attribute__ ((section(".bss.ram0_a512","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A256(typ, var)                 typ var __attribute__ ((section(".bss.ram0_a256","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A128(typ, var)                 typ var __attribute__ ((section(".bss.ram0_a128","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A64(typ, var)                  typ var __attribute__ ((section(".bss.ram0_a64","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A32(typ, var)                  typ var __attribute__ ((section(".bss.ram0_a32","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A16(typ, var)                  typ var __attribute__ ((section(".bss.ram0_a16","f=awB","a=16")))
#define RBA_MEMLAY_USE_RAM0_A8(typ, var)                   typ var __attribute__ ((section(".bss.ram0_a8","f=awB","a=8")))
#define RBA_MEMLAY_USE_SYSRAM_A32768(typ, var)               typ var __attribute__ ((section(".bss.sysram_a32768","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A16384(typ, var)               typ var __attribute__ ((section(".bss.sysram_a16384","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A8192(typ, var)                typ var __attribute__ ((section(".bss.sysram_a8192","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A4096(typ, var)                typ var __attribute__ ((section(".bss.sysram_a4096","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A2048(typ, var)                typ var __attribute__ ((section(".bss.sysram_a2048","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A1024(typ, var)                typ var __attribute__ ((section(".bss.sysram_a1024","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A512(typ, var)                 typ var __attribute__ ((section(".bss.sysram_a512","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A256(typ, var)                 typ var __attribute__ ((section(".bss.sysram_a256","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A128(typ, var)                 typ var __attribute__ ((section(".bss.sysram_a128","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A64(typ, var)                  typ var __attribute__ ((section(".bss.sysram_a64","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A32(typ, var)                  typ var __attribute__ ((section(".bss.sysram_a32","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A16(typ, var)                  typ var __attribute__ ((section(".bss.sysram_a16","f=awB","a=16")))
#define RBA_MEMLAY_USE_SYSRAM_A8(typ, var)                   typ var __attribute__ ((section(".bss.sysram_a8","f=awB","a=8")))

#define RBA_MEMLAY_USE_RAM_DMA_BUFFER(typ, var)           typ var __attribute__ ((section(".bss.dma_buffer","f=awB")))
#define RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(typ, var)      typ var __attribute__ ((section(".data.dma_buffer","f=aw")))
#define RBA_MEMLAY_USE_RAM_DMA_CONST(typ, var)            typ var __attribute__ ((section(".rodata.dma","f=a")))	
#else	
/* calibration data */
/* MR12 RULE 20.7 VIOLATION: linker command no () needed */
#define RBA_MEMLAY_USE_CALDATA(typ, var)                  typ var __attribute__ ((asection(".caldata","f=a")))
/***********************************************************************/
/** GCC >= 4.x.x.x requires additional flag 'B' for uninitialized RAM **/
/***********************************************************************/
/* MR12 RULE 20.7 VIOLATION: linker command no () needed */
/* Variables in Ram which where cleared in every start up before other Rams a cleared*/
#define RBA_MEMLAY_USE_FIRSTAVAILABLE(typ, var)           typ var __attribute__ ((asection(".bss.ram_firstavailable","f=awB")))
/* Variables in Ram which is cleared only by Trap or HW-Reset*/
#define RBA_MEMLAY_USE_PORSTRAM(typ, var)                 typ var __attribute__ ((asection(".bss.porst_clrd","f=awB")))
/* Variables in emulated non volatile (env) Ram */
#define RBA_MEMLAY_USE_ENVRAM(typ, var)                   typ var __attribute__ ((asection(".bss.envram","f=awB")))
/* Variables in Protected Ram */
#define RBA_MEMLAY_USE_PROTRAM(typ, var)                  typ var __attribute__ ((asection(".bss.protram","f=awB")))
#define RBA_MEMLAY_USE_PROTRAM0(typ, var)                  typ var __attribute__ ((asection(".bss.protram0","f=awB")))
#define RBA_MEMLAY_USE_PROTRAM1(typ, var)                  typ var __attribute__ ((asection(".bss.protram1","f=awB")))
/* Variables in EdRam: only available, if RBA_MEMLAY_EDRAM_START is defined and rba_Eec_EdRamAvailable() returns not 0 */
#define RBA_MEMLAY_USE_EDRAM_STANDBY(typ, var)            typ var __attribute__ ((asection(".bss.edram_standby","f=awB")))
#define RBA_MEMLAY_USE_EDRAM_CLEAR(typ, var)              typ var __attribute__ ((asection(".bss.edram_clear","f=awB")))
#define RBA_MEMLAY_USE_EDRAM_POWERFAIL(typ, var)          typ var __attribute__ ((asection(".bss.edram_powerfail","f=awB")))
#define RBA_MEMLAY_USE_EDRAM_FIXCAL(typ, var)             typ var __attribute__ ((asection(".bss.edram_fixcal","f=awB")))
/* Variables in Ram with special alignment sections. Must only contain size aligned data.*/
/* Compiler does support alignment up to 32 bytes. Larger alignment must be handled by the linker */
#define RBA_MEMLAY_USE_RAM0_A32768(typ, var)               typ var __attribute__ ((asection(".bss.ram0_a32768","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A16384(typ, var)               typ var __attribute__ ((asection(".bss.ram0_a16384","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A8192(typ, var)                typ var __attribute__ ((asection(".bss.ram0_a8192","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A4096(typ, var)                typ var __attribute__ ((asection(".bss.ram0_a4096","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A2048(typ, var)                typ var __attribute__ ((asection(".bss.ram0_a2048","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A1024(typ, var)                typ var __attribute__ ((asection(".bss.ram0_a1024","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A512(typ, var)                 typ var __attribute__ ((asection(".bss.ram0_a512","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A256(typ, var)                 typ var __attribute__ ((asection(".bss.ram0_a256","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A128(typ, var)                 typ var __attribute__ ((asection(".bss.ram0_a128","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A64(typ, var)                  typ var __attribute__ ((asection(".bss.ram0_a64","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A32(typ, var)                  typ var __attribute__ ((asection(".bss.ram0_a32","f=awB","a=32")))
#define RBA_MEMLAY_USE_RAM0_A16(typ, var)                  typ var __attribute__ ((asection(".bss.ram0_a16","f=awB","a=16")))
#define RBA_MEMLAY_USE_RAM0_A8(typ, var)                   typ var __attribute__ ((asection(".bss.ram0_a8","f=awB","a=8")))
#define RBA_MEMLAY_USE_SYSRAM_A32768(typ, var)               typ var __attribute__ ((asection(".bss.sysram_a32768","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A16384(typ, var)               typ var __attribute__ ((asection(".bss.sysram_a16384","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A8192(typ, var)                typ var __attribute__ ((asection(".bss.sysram_a8192","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A4096(typ, var)                typ var __attribute__ ((asection(".bss.sysram_a4096","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A2048(typ, var)                typ var __attribute__ ((asection(".bss.sysram_a2048","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A1024(typ, var)                typ var __attribute__ ((asection(".bss.sysram_a1024","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A512(typ, var)                 typ var __attribute__ ((asection(".bss.sysram_a512","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A256(typ, var)                 typ var __attribute__ ((asection(".bss.sysram_a256","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A128(typ, var)                 typ var __attribute__ ((asection(".bss.sysram_a128","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A64(typ, var)                  typ var __attribute__ ((asection(".bss.sysram_a64","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A32(typ, var)                  typ var __attribute__ ((asection(".bss.sysram_a32","f=awB","a=32")))
#define RBA_MEMLAY_USE_SYSRAM_A16(typ, var)                  typ var __attribute__ ((asection(".bss.sysram_a16","f=awB","a=16")))
#define RBA_MEMLAY_USE_SYSRAM_A8(typ, var)                   typ var __attribute__ ((asection(".bss.sysram_a8","f=awB","a=8")))
#define RBA_MEMLAY_USE_RAM_DMA_BUFFER(typ, var)           typ var __attribute__ ((asection(".bss.dma_buffer","f=awB")))
#define RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(typ, var)      typ var __attribute__ ((asection(".data.dma_buffer","f=aw")))
#define RBA_MEMLAY_USE_RAM_DMA_CONST(typ, var)            typ var __attribute__ ((asection(".rodata.dma","f=a")))
#endif
#define RBA_MEMLAY_USE_RAM_A32768             RBA_MEMLAY_USE_RAM0_A32768
#define RBA_MEMLAY_USE_RAM_A16384             RBA_MEMLAY_USE_RAM0_A16384
#define RBA_MEMLAY_USE_RAM_A8192              RBA_MEMLAY_USE_RAM0_A8192
#define RBA_MEMLAY_USE_RAM_A4096              RBA_MEMLAY_USE_RAM0_A4096
#define RBA_MEMLAY_USE_RAM_A2048              RBA_MEMLAY_USE_RAM0_A2048
#define RBA_MEMLAY_USE_RAM_A1024              RBA_MEMLAY_USE_RAM0_A1024
#define RBA_MEMLAY_USE_RAM_A512               RBA_MEMLAY_USE_RAM0_A512
#define RBA_MEMLAY_USE_RAM_A256               RBA_MEMLAY_USE_RAM0_A256
#define RBA_MEMLAY_USE_RAM_A128               RBA_MEMLAY_USE_RAM0_A128
#define RBA_MEMLAY_USE_RAM_A64                RBA_MEMLAY_USE_RAM0_A64
#define RBA_MEMLAY_USE_RAM_A32                RBA_MEMLAY_USE_RAM0_A32
#define RBA_MEMLAY_USE_RAM_A16                RBA_MEMLAY_USE_RAM0_A16
#define RBA_MEMLAY_USE_RAM_A8                 RBA_MEMLAY_USE_RAM0_A8
#define RBA_MEMLAY_USE_RAM_A4                 RBA_MEMLAY_USE_RAM0_A4
#define RBA_MEMLAY_USE_RAM_A2                 RBA_MEMLAY_USE_RAM0_A2
#define RBA_MEMLAY_USE_RAM_A1                 RBA_MEMLAY_USE_RAM0_A1


#define RBA_MEMLAY_UNDEF_RESULT   0x01u
/* <<<< TSWCOM_CHECK_START >>>> (Do not remove this comment) */
#define RBA_MEMLAY_BLK_NOT_FOUND  0x02u
#define RBA_MEMLAY_FCT_NOT_FOUND  0x03u
#define RBA_MEMLAY_BLK_NO_INFTAB  0x04u
#define RBA_MEMLAY_BLKADR_INVALID 0x05u
/* <<<< TSWCOM_CHECK_END >>>> (Do not remove this comment) */

#define RBA_MEMLAY_CRC_CALCSIZE  0x20000u

/* Platform Infotable Content Identificator */
/* Platform range 0x0..0xFF*/
/* Custom  range 0x100..0xFFFF*/
#define RBA_MEMLAY_TTNR                             0x01u
#define RBA_MEMLAY_MAIN                             0x02u
#define RBA_MEMLAY_EKP                              0x03u
#define RBA_MEMLAY_RESET_ENV                        0x04u
#define RBA_MEMLAY_RESET_HISTORY                    0x05u
#define RBA_MEMLAY_RESET_INFO                       0x06u
#define RBA_MEMLAY_RESET_CONF                       0x07u
#define RBA_MEMLAY_RESET_SOFTRESET                  0x08u
#define RBA_MEMLAY_TARGET_INFO_ST                   0x09u
#define RBA_MEMLAY_ECUSECU_VERSION                  0x10u
#define RBA_MEMLAY_ECUSECU_INIT                     0x11u
#define RBA_MEMLAY_ECUSECU_SECFLASHINITOFFSET       0x12u
#define RBA_MEMLAY_ECUSECU_SECFLASHINIT             0x13u
#define RBA_MEMLAY_ECUSECU_SECFLASHUPDATE           0x14u
#define RBA_MEMLAY_ECUSECU_SECFLASHFINIAL           0x15u
#define RBA_MEMLAY_SECUACC_GENERATERANDOM           0x16u
#define RBA_MEMLAY_SECUACC_VERIFY                   0x17u
#define RBA_MEMLAY_ECUSECU_GETECUMODE               0x18u
#define RBA_MEMLAY_COSECU_JOBLIST                   0x19u
#define RBA_MEMLAY_COSECU_HSMUPTIMECT               0x1Au
#define RBA_MEMLAY_ECUSECU_HEX_VERSION              0x1Bu
#define RBA_MEMLAY_ECUSECU_HOSTFLASHOPERATION       0x1Cu
#define RBA_MEMLAY_ECUSECU_GETEXTINFO               0x1Du
#define RBA_MEMLAY_ECUSECU_GETHSMSTARTADDR          0x1Eu
#define RBA_MEMLAY_PKCS11_INIT                      0x20u
#define RBA_MEMLAY_PKCS11_OPENSESSION               0x21u
#define RBA_MEMLAY_PKCS11_CLOSESESSION              0x22u
#define RBA_MEMLAY_PKCS11_VERIFYINIT                0x23u
#define RBA_MEMLAY_PKCS11_VERIFY                    0x24u
#define RBA_MEMLAY_PKCS11_VERIFYUPDATE              0x25u
#define RBA_MEMLAY_PKCS11_VERIFYFINAL               0x26u
#define RBA_MEMLAY_PKCS11_GENERATERANDOM            0x27u
#define RBA_MEMLAY_PKCS11_DECRYPTINIT               0x28u
#define RBA_MEMLAY_PKCS11_DECRYPT                   0x29u
#define RBA_MEMLAY_PKCS11_ENCRYPTINIT               0x2Au
#define RBA_MEMLAY_PKCS11_ENCRYPT                   0x2Bu
#define RBA_MEMLAY_PKCS11_DIGESTINIT                0x2Cu
#define RBA_MEMLAY_PKCS11_DIGESTUPDATE              0x2Du
#define RBA_MEMLAY_PKCS11_DIGESTFINAL               0x2Eu
#define RBA_MEMLAY_SWID                             0x2Fu
#define RBA_MEMLAY_DME_VARIANT_INFOBLOCK            0x30u
#define RBA_MEMLAY_PKCS11_SIGNINIT                  0x31u
#define RBA_MEMLAY_PKCS11_SIGNUPDATE                0x32u
#define RBA_MEMLAY_PKCS11_SIGNFINAL                 0x33u
#define RBA_MEMLAY_PKCS11_SIGN                      0x34u
#define RBA_MEMLAY_PKCS11_ENCRYPTUPDATE             0x35u
#define RBA_MEMLAY_PKCS11_ENCRYPTFINAL              0x36u
#define RBA_MEMLAY_PKCS11_DECRYPTUPDATE             0x37u
#define RBA_MEMLAY_PKCS11_DECRYPTFINAL              0x38u
#define RBA_MEMLAY_ECUSECU_UNLOCK_MEMORY            0x39u
#define RBA_MEMLAY_COSECU_UPDATEKEY                 0x3Au
#define RBA_MEMLAY_COSECU_CHECKKEY                  0x3Bu
#define RBA_MEMLAY_COSECU_SETKEYSTATUS              0x3Cu
#define RBA_MEMLAY_COSECU_GETKEYSTATUS              0x3Du
#define RBA_MEMLAY_COSECU_RESETKEYSTATUS            0x3Eu
#define RBA_MEMLAY_COSECU_ENCRYPTKEY                0x3Fu
#define RBA_MEMLAY_ECUSECU_SWITCHOVER               0x40u
#define RBA_MEMLAY_COSECU_STOREDATA                 0x41u
#define RBA_MEMLAY_COSECU_READDATA                  0x42u
#define RBA_MEMLAY_COSECU_SHELOADKEY                0x43u
#define RBA_MEMLAY_ECUSECU_STARTREPROG              0x44u
#define RBA_MEMLAY_ECUSECU_GETLOGDATA               0x51u
#define RBA_MEMLAY_BOOTCTRL_VERSION                 0x80u
#define RBA_MEMLAY_TSWESBSCAN_MODE                  0x81u
#define RBA_MEMLAY_RESET_SAVETRAPINFO               0x82u
#define RBA_MEMLAY_RESET_TIPOWERON                  0x83u
#define RBA_MEMLAY_RESET_TIOTHERRESET               0x84u
#define RBA_MEMLAY_RESET_STTIMECALCULATION          0x85u
#define RBA_MEMLAY_GET_VERSIONINFO                  0x86u
#define RBA_MEMLAY_EMM_DATA_ST                      0x87u
#define RBA_MEMLAY_CB_SIZE_SYSRAM                   0x88u

#define ASW                                         1u
#define CB                                          2u
#define BOOTCTRL                                    3u
#define HSM_                                        4u
#define ECUSECU                                     5u

/* Vendor and module identification */
#define RBA_MEMLAY_VENDOR_ID   (6)
#define RBA_MEMLAY_MODULE_ID   (255)

/* Module version information */
#define RBA_MEMLAY_SW_MAJOR_VERSION (2)
#define RBA_MEMLAY_SW_MINOR_VERSION (0)
#define RBA_MEMLAY_SW_PATCH_VERSION (0)

/* RBA_MEMLAY_DEFINES_H_ */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
