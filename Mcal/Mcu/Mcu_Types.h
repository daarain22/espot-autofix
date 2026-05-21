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

#ifndef MCU_TYPES_H_
#define MCU_TYPES_H_

/*-------------------------------------------------------------------------------------------------------------------*
 * Types
 *-------------------------------------------------------------------------------------------------------------------*/

/* Type for Mcu_Init configuration */
typedef uint8 Mcu_ConfigType;

typedef rba_Reset_Id_ten Mcu_ResetType;

typedef enum
{
    Mcu_Rb_Active_e,
    Mcu_Rb_Inactive_e,
    Mcu_Rb_NotAvailable_e,
    Mcu_Rb_InvalidCoreNumber_e
} Mcu_Rb_LockStepSt_ten;

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

typedef struct {
    uint16  PartNum;        ///< MCU Part Number: These digits identify the part number of the chip
    uint8   ED;             ///< Always reads back 0
    uint8   PKG;            ///< Package Settings: Package type that is used for the particular device
    uint8   MAJOR_MASK;     ///< Major Mask Revision
    uint8   MINOR_MASK;     ///< Minor Mask Revision

} Mcu_Rb_ChipId_MIDR1_tst;

typedef struct {
    uint8 SF;               ///< Manufacturer: 0 Freescale 1 STMicroelectronics
    uint8 FLASH_SIZE_1;     ///< Flash memory size. Needs to be combined with FLASH_SIZE_2 to calculate the actual memory size
    uint8 FLASH_SIZE_2;     ///< Flash memory size. Needs to be combined with FLASH_SIZE_1 to calculate the actual memory size:
    uint8 FAMILYNUM;        ///< ASCII character in MCU Part Number

} Mcu_Rb_ChipId_MIDR2_tst;

typedef struct {
    Mcu_Rb_ChipId_MIDR1_tst MIDR1;  ///< Content of SIUL2_PD_MIDR1 register
    Mcu_Rb_ChipId_MIDR2_tst MIDR2;  ///< Content of SIUL2_PD_MIDR2 register
} Mcu_Rb_ChipId_tst;

#elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

typedef struct {
    uint8 SEC;      ///< Security Device: 0 No HSM available, 1 HSM available
    uint8 SP;       ///< Speed: This bit field indicates the maximum allowed frequency for the application CPU
    uint8 FSIZE;    ///< Program Flash Size: Available program flash size for
    uint8 UCODE;    ///< uCode Version: This bit field displays the Version X.Y of the flash uCode
    uint8 EEA;      ///< Emulation Extension Available: Indicates if the emulation extension is available or not.
    uint8 CHID;     ///< Chip Identification Number for ex. SAK-TC275Tx-64F200W (LQFP176)
    uint8 CHTEC;    ///< Chip Family for ex. Aurix Gen1 Family
    uint8 CHREV;    ///< Chip Revision Number A-step, B-step ...
} Mcu_Rb_ChipId_tst;

#else

#error "Machine family not supported"

//MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1
#endif

/* MCU_TYPES_H_ */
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
