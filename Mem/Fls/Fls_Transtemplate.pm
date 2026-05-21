#!/tools/perl/5004/bin/perl -w
#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#    __   __   ___  __
#   /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
#  C O R E
#
####################################################################################################

####################################################################################################
# Script used to generate the necessary configuration and report files for the MemStack component FLS:
# - Fls_Cfg.c
# - Fls_Cfg.h
# - Fls_Report.txt
# - Fls_Export.xml
#
# Author: CDG-SMT/ESA1-Leipold
####################################################################################################
package Fls_Transtemplate;
use warnings;
use conf_process;
use strict;

my $Fls_LLD_Init_Functions_tmp = "";                    # Global String for replacing the LLD Init functions place holder in the Fls_Cfg.ct
my $Fls_Externals_tmp = "";                             # GlobalString for replacing the external define place holder in the Fls_Cfg.ht

# Fls Device table containing all supported FLS devices (will be used for HW validation and register configuration)
my %Fls_DevTable_h = (

    MCU_RB_IFX_UC1_DEV2 =>                              # IFX TC26x - Series device
    {
        RBA_FLSIFX_PFLASH0 =>                           # Device type: PFlash
        {
            FlsBaseAddress  => 0x80000000,              # Base address
            FlsTotalSize    => 0x100000,                # Sector size
            FlsErasedValue  => 0x00000000,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8, 8, 4, 3],									# Number of identical sectors
                FlsPageSize             => [32, 32, 32, 32],								# Page size
                FlsSectorSize           => [0x4000, 0x8000, 0x10000, 0x20000],				# Sector size
                FlsSectorStartaddress   => [0x80000000, 0x80020000, 0x80060000, 0x800A0000]	# Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSIFX_PFLASH1 =>                           # Device type: PFlash
        {
            FlsBaseAddress  => 0x80100000,              # Base address
            FlsTotalSize    => 0x180000,                # Sector size
            FlsErasedValue  => 0x00000000,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8, 8, 4, 3, 2],									# Number of identical sectors
                FlsPageSize             => [32, 32, 32, 32, 32],							# Page size
                FlsSectorSize           => [0x4000, 0x8000, 0x10000, 0x20000, 0x40000],		# Sector size
                FlsSectorStartaddress   => [0x80100000, 0x80120000, 0x80160000, 0x801A0000, 0x80200000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSIFX_DFLASH0 =>                           # Device type: DFlash
        {
            FlsBaseAddress  => 0xAF000000,              # Base address
            FlsTotalSize    => 0x18000,                 # Sector size
            FlsErasedValue  => 0x00000000,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [6],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x4000],    # Sector size
                FlsSectorStartaddress   => [0xAF000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSIFX_FLASH", # Indication for LLD availability in general
            rba_Fls_MinEraseAmntDF   => 0x4000,         # Amount of bytes that have to be erased at once for the DFlash
            rba_Fls_SecBaseAdrDF0    => 0xAF000000,     # DF0 sector base address for writing command sequences
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsIfx_Prog", # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsIfx_Read", # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsIfx_Erase",            # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsIfx_Compare",          # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsIfx_Init",             # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction  => "&rba_FlsIfx_BlankChk",     # Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility  => "FALSE",        # Suspend feature currently not supported
            rba_FlsIfx_Fsr_CorPFBE   => "FSR_PFDBER",   # Register definition for a correctable bit error in PFlash
            rba_FlsIfx_Fsr_UnCorPFBE => "FSR_PFMBER",   # Register definition for an uncorrectable bit error in PFlash
            rba_FlsIfx_Fsr_CorDFBE   => "FSR_DFDBER",   # Register definition for a correctable bit error in DFlash
            rba_FlsIfx_Fsr_UnCorDFBE => "FSR_DFMBER",   # Register definition for an uncorrectable bit error in DFlash
            rba_Fls_PFlash_Burst     => 0x100,          # 256 Bytes can be written in burst mode for the PFlash
            rba_Fls_DFlash_Burst     => 0x20,           # 32 Bytes can be written in burst mode for the DFlash
            rba_FlsIfx_Mard_Reg      => "MARD",         # MARD Register definition
            rba_FlsIfx_Spnd_Bit      => "MARD_SPND",    # Suspend control bit
            rba_FlsIfx_Fsr_Reg       => "FSR",          # FSR Register definition
            rba_FlsIfx_FsrSpnd_Bit   => "FSR_SPND",     # Suspend status bit
            rba_Fls_WordLine_Size    => 512             # Word-line size in PFlash / DFlash
        }
    },
    MCU_RB_IFX_UC1_DEV3 =>                              # IFX TC27x
    {
        RBA_FLSIFX_PFLASH0 =>                           # Device type: PFlash
        {
            FlsBaseAddress  => 0x80000000,              # Base address
            FlsTotalSize    => 0x200000,                # Sector size
            FlsErasedValue  => 0x00000000,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8, 8, 4, 3, 4],                             # Number of identical sectors
                FlsPageSize             => [32, 32, 32, 32, 32],                        # Page size
                FlsSectorSize           => [0x4000, 0x8000, 0x10000, 0x20000, 0x40000], # Sector size
                FlsSectorStartaddress   => [0x80000000, 0x80020000, 0x80060000, 0x800A0000, 0x80100000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSIFX_PFLASH1 =>                           # Device type: PFlash
        {
            FlsBaseAddress  => 0x80200000,              # Base address
            FlsTotalSize    => 0x200000,                # Sector size
            FlsErasedValue  => 0x00000000,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8, 8, 4, 3, 4],                             # Number of identical sectors
                FlsPageSize             => [32, 32, 32, 32, 32],                        # Page size
                FlsSectorSize           => [0x4000, 0x8000, 0x10000, 0x20000, 0x40000], # Sector size
                FlsSectorStartaddress   => [0x80200000, 0x80220000, 0x80260000, 0x802A0000, 0x80300000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSIFX_DFLASH0 =>                           # Device type: DFlash
        {
            FlsBaseAddress  => 0xAF000000,              # Base address
            FlsTotalSize    => 0x60000,                 # Sector size
            FlsErasedValue  => 0x00000000,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [6],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x10000],   # Sector size
                FlsSectorStartaddress   => [0xAF000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles
        },
        RBA_FLSIFX_DFLASH0_HSM =>                       # Device type: DFlash
        {
            FlsBaseAddress  => 0xFF110000,              # Base address for non cached access
            FlsTotalSize    => 0x10000,                 # Sector size
            FlsErasedValue  => 0x00000000,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [4],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x4000],    # Sector size
                FlsSectorStartaddress   => [0xFF110000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSIFX_FLASH", # Indication for LLD availability in general
            rba_Fls_MinEraseAmntDF    => 0x10000,       # Amount of bytes that have to be erased at once for the DFlash
            rba_Fls_MinEraseAmntHSMDF => 0x4000,        # Amount of bytes that have to be erased at once for the HSM DFlash
            rba_Fls_SecBaseAdrDF0     => 0xAF000000,    # DF0 sector base address for writing command sequences
            rba_Fls_SecBaseAdrDF1     => 0xFF110000,    # DF1 sector base address for writing command sequences
            FlsJobErrorNotification   => "NULL_PTR",    # Job Error notification
            FlsJobEndNotification     => "NULL_PTR",    # Job End notification
            FlsRbProgramFunction => "&rba_FlsIfx_Prog", # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsIfx_Read", # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsIfx_Erase",			# Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsIfx_Compare",			# Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsIfx_Init",				# Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction   => "&rba_FlsIfx_BlankChk",	# Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility   => "FALSE",       # Suspend feature currently not supported
            rba_FlsIfx_Fsr_CorPFBE    => "FSR_PFDBER",  # Register definition for a correctable bit error in PFlash
            rba_FlsIfx_Fsr_UnCorPFBE  => "FSR_PFMBER",  # Register definition for an uncorrectable bit error in PFlash
            rba_FlsIfx_Fsr_CorDFBE    => "FSR_DFDBER",  # Register definition for a correctable bit error in DFlash
            rba_FlsIfx_Fsr_UnCorDFBE  => "FSR_DFMBER",  # Register definition for an uncorrectable bit error in DFlash
            rba_Fls_PFlash_Burst      => 0x100,         # 256 Bytes can be written in burst mode for the PFlash
            rba_Fls_DFlash_Burst      => 0x20,          # 32 Bytes can be written in burst mode for the DFlash
            rba_FlsIfx_Mard_Reg       => "MARD",        # MARD Register definition
            rba_FlsIfx_HsmMard_Reg    => "HSMMARD",     # MARD Register definition for HSM sectors (HSMMARD)
            rba_FlsIfx_Spnd_Bit       => "MARD_SPND",   # Suspend control bit
            rba_FlsIfx_HsmSpnd_Bit    => "MARD_SPND",   # Suspend control bit for a controller with HSM support (HSMMARD_SPND)
            rba_FlsIfx_Fsr_Reg        => "FSR",         # FSR Register definition
            rba_FlsIfx_HsmFsr_Reg     => "HSMFSR",      # FSR Register definition for a controller with HSM support (HSMFSR)
            rba_FlsIfx_FsrSpnd_Bit    => "FSR_SPND",    # Suspend status bit
            rba_FlsIfx_HsmFsrSpnd_Bit => "FSR_SPND",    # Suspend status bit for a controller with HSM support (HSMFSR_SPND)
            rba_Fls_WordLine_Size     => 512            # Word-line size in PFlash / DFlash
        }
    },
    MCU_RB_IFX_UC1_DEV4 =>                         		# IFX TC29x Series device
    {
        RBA_FLSIFX_PFLASH0 =>                           # Device type: PFlash0 (bank PF0 and bank PF1 are combined)
        {
            FlsBaseAddress  => 0x80000000,              # Base address
            FlsTotalSize    => 0x400000,                # Sector size
            FlsErasedValue  => 0x00000000,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8, 8, 4, 3, 4, 8, 8, 4, 3, 4],															# Number of identical sectors
                FlsPageSize             => [32, 32, 32, 32, 32, 32, 32, 32, 32, 32],												# Page size
                FlsSectorSize           => [0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000],	# Sector size
                FlsSectorStartaddress   => [0x80000000, 0x80020000, 0x80060000, 0x800A0000, 0x80100000, 0x80200000, 0x80220000, 0x80260000, 0x802A0000, 0x80300000]	# Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSIFX_PFLASH1 =>                           # Device type: PFlash1 (bank PF2 and bank PF3 are combined)
        {
            FlsBaseAddress  => 0x80400000,              # Base address
            FlsTotalSize    => 0x400000,                # Sector size
            FlsErasedValue  => 0x00000000,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8, 8, 4, 3, 4, 8, 8, 4, 3, 4],															# Number of identical sectors
                FlsPageSize             => [32, 32, 32, 32, 32, 32, 32, 32, 32, 32],												# Page size
                FlsSectorSize           => [0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000],	# Sector size
                FlsSectorStartaddress   => [0x80400000, 0x80420000, 0x80460000, 0x804A0000, 0x80500000, 0x80600000, 0x80620000, 0x80660000, 0x806A0000, 0x80700000]	# Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSIFX_DFLASH0 =>                           # Device type: DFlash
        {
            FlsBaseAddress  => 0xAF000000,              # Base address
            FlsTotalSize    => 0xC0000,                 # Sector size
            FlsErasedValue  => 0x00000000,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [6],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x20000],   # Sector size
                FlsSectorStartaddress   => [0xAF000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles
        },
        RBA_FLSIFX_DFLASH0_HSM =>                       # Device type: DFlash
        {
            FlsBaseAddress  => 0xFF110000,              # Base address for non cached access
            FlsTotalSize    => 0x10000,                 # Sector size
            FlsErasedValue  => 0x00000000,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [4],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x4000],    # Sector size
                FlsSectorStartaddress   => [0xFF110000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSIFX_FLASH", # Indication for LLD availability in general
            rba_Fls_MinEraseAmntDF    => 0x20000,       # Amount of bytes that have to be erased at once for the DFlash
            rba_Fls_MinEraseAmntHSMDF => 0x4000,        # Amount of bytes that have to be erased at once for the HSM DFlash
            rba_Fls_SecBaseAdrDF0     => 0xAF000000,    # DF0 sector base address for writing command sequences
            rba_Fls_SecBaseAdrDF1     => 0xFF110000,    # DF1 sector base address for writing command sequences
            FlsJobErrorNotification   => "NULL_PTR",    # Job Error notification
            FlsJobEndNotification     => "NULL_PTR",    # Job End notification
            FlsRbProgramFunction => "&rba_FlsIfx_Prog", # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsIfx_Read", # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsIfx_Erase",    		# Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsIfx_Compare",			# Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsIfx_Init",				# Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction   => "&rba_FlsIfx_BlankChk",	# Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility   => "FALSE",       # Suspend feature currently not supported
            rba_FlsIfx_Fsr_CorPFBE    => "FSR_PFDBER",  # Register definition for a correctable bit error in PFlash
            rba_FlsIfx_Fsr_UnCorPFBE  => "FSR_PFMBER",  # Register definition for an uncorrectable bit error in PFlash
            rba_FlsIfx_Fsr_CorDFBE    => "FSR_DFDBER",  # Register definition for a correctable bit error in DFlash
            rba_FlsIfx_Fsr_UnCorDFBE  => "FSR_DFMBER",  # Register definition for an uncorrectable bit error in DFlash
            rba_Fls_PFlash_Burst      => 0x100,         # 256 Bytes can be written in burst mode for the PFlash
            rba_Fls_DFlash_Burst      => 0x20,          # 32 Bytes can be written in burst mode for the DFlash
            rba_FlsIfx_Mard_Reg       => "MARD",        # MARD Register definition
            rba_FlsIfx_HsmMard_Reg    => "HSMMARD",     # MARD Register definition for HSM sectors (HSMMARD)
            rba_FlsIfx_Spnd_Bit       => "MARD_SPND",   # Suspend control bit
            rba_FlsIfx_HsmSpnd_Bit    => "MARD_SPND",   # Suspend control bit for a controller with HSM support (HSMMARD_SPND)
            rba_FlsIfx_Fsr_Reg        => "FSR",         # FSR Register definition
            rba_FlsIfx_HsmFsr_Reg     => "HSMFSR",      # FSR Register definition for a controller with HSM support (HSMFSR)
            rba_FlsIfx_FsrSpnd_Bit    => "FSR_SPND",    # Suspend status bit
            rba_FlsIfx_HsmFsrSpnd_Bit => "FSR_SPND",    # Suspend status bit for a controller with HSM support (HSMFSR_SPND)
            rba_Fls_WordLine_Size     => 512            # Word-line size in PFlash / DFlash
        }
    },
    MCU_RB_JDP_UC1_DEV1 =>                              # JDP FSL Production device
    {
        RBA_FLSJDP_PFLASH1 =>                           # Device type: PFlash
        {
            FlsBaseAddress  => 0x09000000,              # Base address
            FlsTotalSize    => 0x180000,                # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [6],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x40000],   # Sector size
                FlsSectorStartaddress   => [0x09000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSJDP_DFLASH0 =>                           # Device type: DFlash
        {
            FlsBaseAddress  => 0x00800000,              # Base address
            FlsTotalSize    => 0x8000,                  # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [2],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x4000],    # Sector size
                FlsSectorStartaddress   => [0x00800000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 250000,          # Specified erase cycles
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSJDP_FLASH", # Indication for LLD availability in general
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsJdp_Prog",         # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsJdp_Read",         # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsJdp_Erase",        # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsJdp_Compare",      # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsJdp_Init",         # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsJdp_BlankCheck",# Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_Fls_DFlash_Burst     => 0x00000080,     # 128 bytes burst programming is possible for DFlash
            rba_Fls_DFlash_PageMode  => 0x00000020,     # 32 byte (1 Page = 256 bit) programming is supported for DFlash in Page Mode
        }
    },
    MCU_RB_JDP_UC1_DEV2 =>                              # JDP FSL Production device
    {
        RBA_FLSJDP_PFLASH0 =>                           # Device type: PFlash
        {
            FlsBaseAddress  => 0x08FC0000,              # Base address
            FlsTotalSize    => 0x40000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [4, 2, 2],                   		# Number of identical sectors
                FlsPageSize             => [8, 8, 8],                   		# Page size
                FlsSectorSize           => [0x4000, 0x8000, 0x10000],			# Sector size
                FlsSectorStartaddress   => [0x08FC0000, 0x08FD0000, 0x08FE0000]	# Sector start address
            },
            FlsSpecifiedEraseCycles => 10000,           # Specified erase cycles
        },
        RBA_FLSJDP_PFLASH1 =>                           # Device type: PFlash
        {
            FlsBaseAddress  => 0x09000000,              # Base address
            FlsTotalSize    => 0x240000,                # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [9],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x40000],   # Sector size
                FlsSectorStartaddress   => [0x09000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSJDP_DFLASH0 =>                           # Device type: DFlash
        {
            FlsBaseAddress  => 0x00800000,              # Base address
            FlsTotalSize    => 0x10000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [4],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x4000],    # Sector size
                FlsSectorStartaddress   => [0x00800000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 250000,          # Specified erase cycles
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSJDP_FLASH", # Indication for LLD availability in general
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsJdp_Prog",         # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsJdp_Read",         # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsJdp_Erase",        # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsJdp_Compare",      # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsJdp_Init",         # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsJdp_BlankCheck",# Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_Fls_DFlash_Burst     => 0x00000080,     # 128 bytes burst programming is possible for DFlash
            rba_Fls_DFlash_PageMode  => 0x00000020,     # 32 byte (1 Page = 256 bit) programming is supported for DFlash in Page Mode
        }
    },
    MCU_RB_JDP_UC1_DEV3 =>                              # JDP FSL Production device
    {
        RBA_FLSJDP_PFLASH0 =>                           # Device type: PFlash
        {
            FlsBaseAddress  => 0x08FC0000,              # Base address
            FlsTotalSize    => 0x40000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [4, 2, 2],               	# Number of identical sectors
                FlsPageSize             => [8, 8, 8],               	# Page size
                FlsSectorSize           => [0x4000, 0x8000, 0x10000],	# Sector size
                FlsSectorStartaddress   => [0x08FC0000, 0x08FD0000, 0x08FE0000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSJDP_PFLASH1 =>                           # Device type: PFlash
        {
            FlsBaseAddress  => 0x09000000,              # Base address
            FlsTotalSize    => 0x380000,                # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [14],        # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x40000],   # Sector size
                FlsSectorStartaddress   => [0x09000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSJDP_DFLASH0 =>                           # Device type: DFlash
        {
            FlsBaseAddress  => 0x00800000,              # Base address
            FlsTotalSize    => 0x40000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [4],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x10000],   # Sector size
                FlsSectorStartaddress   => [0x00800000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 250000,          # Specified erase cycles
        },
        RBA_FLSJDP_UTEST =>                             # Device type: UTest
        {
            FlsBaseAddress  => 0x00400000,              # Base address
            FlsTotalSize    => 0x4000,                  # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [1],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x4000],    # Sector size
                FlsSectorStartaddress   => [0x00400000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSJDP_PFLASH0_HSM =>                       # Device type: DFlash
        {
            FlsBaseAddress  => 0x0060C000,              # Base address
            FlsTotalSize    => 0x24000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [1, 2],              	# Number of identical sectors
                FlsPageSize             => [8, 8],              	# Page size
                FlsSectorSize           => [0x4000, 0x10000],   	# Sector size
                FlsSectorStartaddress   => [0x0060C000, 0x00610000]	# Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # Specified erase cycles
        },
        RBA_FLSJDP_DFLASH0_HSM =>                       # Device type: DFlash
        {
            FlsBaseAddress  => 0x00680000,              # Base address
            FlsTotalSize    => 0x8000,                  # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [2],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x4000],    # Sector size
                FlsSectorStartaddress   => [0x00680000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # Specified erase cycles
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSJDP_FLASH", # Indication for LLD availability in general
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsJdp_Prog",         # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsJdp_Read",         # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsJdp_Erase",        # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsJdp_Compare",      # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsJdp_Init",         # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsJdp_BlankCheck",	# Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_Fls_DFlash_Burst     => 0x00000080,     # 128 bytes burst programming is possible for DFlash (only supported for the normal Program Interface)
            rba_Fls_DFlash_PageMode  => 0x00000020,     # 32 byte (1 Page = 256 bit) programming is supported for DFlash in Page Mode and over the Alternate Program Interface
        }
    },
    MCU_RB_ST_UC1_DEV3PLUS_C1 =>                        # ST Dev3+ - Eiger (based on JDP Dev3 C2)
    {
        RBA_FLSJDP_PFLASH0 =>                           # Device type: PFlash (Low & Mid Flash Blocks)
        {
            FlsBaseAddress  => 0x08FC0000,              # Base address
            FlsTotalSize    => 0x40000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [4, 2, 2],                   # Number of identical sectors
                FlsPageSize             => [8, 8, 8],                   # Page size
                FlsSectorSize           => [0x4000, 0x8000, 0x10000],   # Sector size
                FlsSectorStartaddress   => [0x08FC0000, 0x08FD0000, 0x08FE0000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSJDP_PFLASH1 =>                           # Device type: PFlash (Large Flash Blocks)
        {
            FlsBaseAddress  => 0x09000000,              # Base address
            FlsTotalSize    => 0x5C0000,                # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [2, 22],                 # Number of identical sectors
                FlsPageSize             => [8, 8],                  # Page size
                FlsSectorSize           => [0x20000, 0x40000],      # Sector size
                FlsSectorStartaddress   => [0x09000000, 0x09040000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSJDP_DFLASH0 =>                           # Device type: DFlash
        {
            FlsBaseAddress  => 0x00800000,              # Base address
            FlsTotalSize    => 0x40000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [4],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x10000],   # Sector size
                FlsSectorStartaddress   => [0x00800000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 250000,          # Specified erase cycles
        },
        RBA_FLSJDP_UTEST =>                             # Device type: UTest
        {
            FlsBaseAddress  => 0x00400000,              # Base address
            FlsTotalSize    => 0x4000,                  # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [1],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x4000],    # Sector size
                FlsSectorStartaddress   => [0x00400000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSJDP_PFLASH0_HSM =>                       # Device type: DFlash
        {
            FlsBaseAddress  => 0x0060C000,              # Base address
            FlsTotalSize    => 0x24000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [1, 2],                  # Number of identical sectors
                FlsPageSize             => [8, 8],                  # Page size
                FlsSectorSize           => [0x4000, 0x10000],       # Sector size
                FlsSectorStartaddress   => [0x0060C000, 0x00610000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # Specified erase cycles
        },
        RBA_FLSJDP_DFLASH0_HSM =>                       # Device type: DFlash
        {
            FlsBaseAddress  => 0x00680000,              # Base address
            FlsTotalSize    => 0x8000,                  # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [2],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x4000],    # Sector size
                FlsSectorStartaddress   => [0x00680000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # Specified erase cycles
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSJDP_FLASH", # Indication for LLD availability in general
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsJdp_Prog",         # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsJdp_Read",         # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsJdp_Erase",        # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsJdp_Compare",      # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsJdp_Init",         # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsJdp_BlankCheck",    # Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_Fls_DFlash_Burst     => 0x00000080,     # 128 bytes burst programming is possible for DFlash (only supported for the normal Program Interface)
            rba_Fls_DFlash_PageMode  => 0x00000020,     # 32 byte (1 Page = 256 bit) programming is supported for DFlash in Page Mode and over the Alternate Program Interface
        }
    },
    MCU_RB_JDP_UC1_DEV4 =>                              # JDP FSL Production device
    {
        RBA_FLSJDP_PFLASH0 =>                           # Device type: PFlash
        {
            FlsBaseAddress  => 0x08FC0000,              # Base address
            FlsTotalSize    => 0x40000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [4, 2, 2],                   # Number of identical sectors
                FlsPageSize             => [8, 8, 8],                   # Page size
                FlsSectorSize           => [0x4000, 0x8000, 0x10000],   # Sector size
                FlsSectorStartaddress   => [0x08FC0000, 0x08FD0000, 0x08FE0000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # Specified erase cycles
        },
        RBA_FLSJDP_PFLASH1 =>                           # Device type: PFlash
        {
            FlsBaseAddress  => 0x09000000,              # Base address
            FlsTotalSize    => 0x780000,                # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [30],        # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x40000],   # Sector size
                FlsSectorStartaddress   => [0x09000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSJDP_DFLASH0 =>                           # Device type: DFlash
        {
            FlsBaseAddress  => 0x00800000,              # Base address
            FlsTotalSize    => 0x80000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x10000],   # Sector size
                FlsSectorStartaddress   => [0x00800000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 250000,          # Specified erase cycles
        },
        RBA_FLSJDP_UTEST =>                             # Device type: UTest
        {
            FlsBaseAddress  => 0x00400000,              # Base address
            FlsTotalSize    => 0x4000,                  # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [1],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x4000],    # Sector size
                FlsSectorStartaddress   => [0x00400000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSJDP_PFLASH0_HSM =>                       # Device type: DFlash
        {
            FlsBaseAddress  => 0x0060C000,              # Base address
            FlsTotalSize    => 0x24000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [1, 2],                  # Number of identical sectors
                FlsPageSize             => [8, 8],                  # Page size
                FlsSectorSize           => [0x4000, 0x10000],       # Sector size
                FlsSectorStartaddress   => [0x0060C000, 0x00610000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # Specified erase cycles
        },
        RBA_FLSJDP_DFLASH0_HSM =>                       # Device type: DFlash
        {
            FlsBaseAddress  => 0x00680000,              # Base address
            FlsTotalSize    => 0x8000,                  # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [2],         # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x4000],    # Sector size
                FlsSectorStartaddress   => [0x00680000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # Specified erase cycles
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSJDP_FLASH", # Indication for LLD availability in general
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsJdp_Prog",         	# Program function of LLD
            FlsRbReadFunction    => "&rba_FlsJdp_Read",         	# Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsJdp_Erase",        	# Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsJdp_Compare",      	# Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsJdp_Init",         	# Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsJdp_BlankCheck",	# Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_Fls_DFlash_Burst     => 0x00000080,     # 128 bytes burst programming is possible for DFlash (only supported for the normal Program Interface)
            rba_Fls_DFlash_PageMode  => 0x00000020,     # 32 byte (1 Page = 256 bit) programming is supported for DFlash in Page Mode and over the Alternate Program Interface
        }
    },
    MCU_RB_TI_CARINA =>                                 # TI CARINA - TMS570LS1204 (emulation device, non-series)
    {
        RBA_FLSTI_PFLASH0 =>                            # Device type: PFlash (F021)
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x00180000,              # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [4, 11],             # Number of identical sectors
               FlsPageSize              => [8, 8],              # Page size
               FlsSectorSize            => [0x8000, 0x20000],   # Sector size
               FlsSectorStartaddress    => [0x00000000, 0x00020000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSTI_PFLASH1 =>                            # Device type: PFlash (F021)
        {
            FlsBaseAddress  => 0x00180000,              # Base address
            FlsTotalSize    => 0x00180000,              # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [12],        # Number of identical sectors
               FlsPageSize              => [8],         # Page size
               FlsSectorSize            => [0x20000],   # Sector size
               FlsSectorStartaddress    => [0x00180000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSTI_DFLASH =>                             # Device type: DFlash (F021)
        {
            FlsBaseAddress  => 0xF0200000,              # Base address
            FlsTotalSize    => 0x10000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [4],         # Number of identical sectors
               FlsPageSize              => [8],         # Page size
               FlsSectorSize            => [0x4000],    # Sector size
               FlsSectorStartaddress    => [0xF0200000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 60000,           # Specified erase cycles
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSTI_FLASH",  # Indication for LLD availability in general
            rba_Fls_Flash_Burst     => 0x00000010,      # 16 bytes can be programmable in Burst mode for the P/DFlash
            rba_Fls_PFlash_BankSize => 0x00180000,      # PFLASH sectors bank size
            rba_Fls_DFlash_BankSize => 0x00010000,      # DFLASH sectors bank size
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsTi_Prog",  # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsTi_Read",  # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsTi_Erase", # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsTi_Compare",       # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsTi_Init",          # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsTi_BlankChk",   # Blank check function of LLD (depends on the FlsRbBlankCheckApi setting)
            FlsRbSuspendPossibility => "TRUE"                   # Suspend feature is supported
        }
    },
    MCU_RB_TI_CAPELLA =>                                # TI CAPELLA - TMS570LS12005 (emulation device, non-series)
    {
        RBA_FLSTI_PFLASH0 =>                            # Device type: PFlash (F021)
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x00140000,              # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [6, 1, 9],               	# Number of identical sectors
               FlsPageSize              => [8, 8, 8],               	# Page size
               FlsSectorSize            => [0x4000, 0x8000, 0x20000],	# Sector size
               FlsSectorStartaddress    => [0x00000000, 0x00018000, 0x00020000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSTI_DFLASH =>                             # Device type: DFlash (F021)
        {
            FlsBaseAddress  => 0xF0200000,              # Base address
            FlsTotalSize    => 0x10000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [4],         # Number of identical sectors
               FlsPageSize              => [8],         # Page size
               FlsSectorSize            => [0x4000],    # Sector size
               FlsSectorStartaddress    => [0xF0200000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # Specified erase cycles
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSTI_FLASH",  # Indication for LLD availability in general
            rba_Fls_Flash_Burst     => 0x00000010,      # 16 bytes can be programmable in Burst mode for the P/DFlash
            rba_Fls_PFlash_BankSize => 0x00140000,      # PFLASH sectors bank size
            rba_Fls_DFlash_BankSize => 0x00010000,      # DFLASH sectors bank size
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsTi_Prog",  # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsTi_Read",  # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsTi_Erase", # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsTi_Compare",       # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsTi_Init",          # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsTi_BlankChk",   # Blank check function of LLD (depends on the FlsRbBlankCheckApi setting)
            FlsRbSuspendPossibility => "TRUE"                   # Suspend feature is supported
        }
    },
    MCU_RB_TI_GLADIATOR =>                              # TI GLADIATOR - TMS570LS31x/21x (emulation device, non-series)
    {
        RBA_FLSTI_PFLASH0 =>                            # Device type: PFlash (F021)
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x00180000,              # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [4, 11],             	# Number of identical sectors
               FlsPageSize              => [8, 8],              	# Page size
               FlsSectorSize            => [0x8000, 0x20000],   	# Sector size
               FlsSectorStartaddress    => [0x00000000, 0x00020000]	# Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSTI_PFLASH1 =>                            # Device type: PFlash (F021)
        {
            FlsBaseAddress  => 0x00180000,              # Base address
            FlsTotalSize    => 0x00180000,              # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [12],        # Number of identical sectors
               FlsPageSize              => [8],         # Page size
               FlsSectorSize            => [0x20000],   # Sector size
               FlsSectorStartaddress    => [0x00180000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSTI_DFLASH =>                             # Device type: DFlash (F021)
        {
            FlsBaseAddress  => 0xF0200000,              # Base address
            FlsTotalSize    => 0x10000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [4],         # Number of identical sectors
               FlsPageSize              => [8],         # Page size
               FlsSectorSize            => [0x4000],    # Sector size
               FlsSectorStartaddress    => [0xF0200000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # Specified erase cycles
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSTI_FLASH",  # Indication for LLD availability in general
            rba_Fls_Flash_Burst     => 0x00000010,      # 16 bytes can be programmable in Burst mode for the P/DFlash
            rba_Fls_PFlash_BankSize => 0x00180000,      # PFLASH sectors bank size
            rba_Fls_DFlash_BankSize => 0x00010000,      # DFLASH sectors bank size
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsTi_Prog",  # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsTi_Read",  # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsTi_Erase", # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsTi_Compare",		# Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsTi_Init",			# Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsTi_BlankChk",	# Blank check function of LLD (depends on the FlsRbBlankCheckApi setting)
            FlsRbSuspendPossibility => "TRUE"                   # Suspend feature is supported
        }
    },
    MCU_RB_TI_CORONA =>                                 # TI CORONA - TMDX570LS0404 (emulation device, non-series)
    {
        RBA_FLSTI_PFLASH0 =>                            # Device type: PFlash (F021)
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x00060000,              # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [12, 1, 2],					# Number of identical sectors
               FlsPageSize              => [8, 8, 8],					# Page size
               FlsSectorSize            => [0x2000, 0x8000, 0x20000],	# Sector size
               FlsSectorStartaddress    => [0x00000000, 0x00018000, 0x00020000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles
        },
        RBA_FLSTI_DFLASH =>                             # Device type: DFlash (F021)
        {
            FlsBaseAddress  => 0xF0200000,              # Base address
            FlsTotalSize    => 0x4000,                  # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [4],         # Number of identical sectors
               FlsPageSize              => [8],         # Page size
               FlsSectorSize            => [0x1000],    # Sector size
               FlsSectorStartaddress    => [0xF0200000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # Specified erase cycles
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSTI_FLASH",  # Indication for LLD availability in general
            rba_Fls_PFlash_Burst     => 0x00000010,     # 16 bytes of burst mode write is supported only for the PFlash bank
			rba_Fls_Flash_Burst     => 0xFFFFFFFF,      # Burst mode for the DFlash is not supported
            rba_Fls_PFlash_BankSize => 0x00060000,      # PFLASH sectors bank size
            rba_Fls_DFlash_BankSize => 0x00004000,      # DFLASH sectors bank size
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsTi_Prog",  # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsTi_Read",  # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsTi_Erase", # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsTi_Compare",       # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsTi_Init",          # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsTi_BlankChk",   # Blank check function of LLD (depends on the FlsRbBlankCheckApi setting)
            FlsRbSuspendPossibility => "TRUE"                   # Suspend feature is supported
        }
    },
    MCU_RB_EXT_SPN_QSPIFLASH =>
    {
        RBA_FLSSPN_DFEEPROM =>                          # Device type: Flash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x2000000,               # Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [512],       # Number of identical sectors
               FlsPageSize              => [16],        # Page size
               FlsSectorSize            => [0x10000],   # Sector size
               FlsSectorStartaddress    => [0x00000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # not used
        },
        RBA_FLSSPN_DFCRASH =>                           # Device type: Flash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x2000000,               # Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [512],       # Number of identical sectors
               FlsPageSize              => [16],        # Page size
               FlsSectorSize            => [0x10000],   # Sector size
               FlsSectorStartaddress    => [0x00000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # not used
        },
        RBA_FLSSPN_DFGENERIC =>                         # Device type: Flash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x2000000,               # Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [512],       # Number of identical sectors
               FlsPageSize              => [16],        # Page size
               FlsSectorSize            => [0x10000],   # Sector size
               FlsSectorStartaddress    => [0x00000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # not used
        },
        RBA_FLSSPN_FLASHUSER  =>                        # Device type: Flash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x2000000,               # Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [512],       # Number of identical sectors
               FlsPageSize              => [16],        # Page size
               FlsSectorSize            => [0x10000],   # Sector size
               FlsSectorStartaddress    => [0x00000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # not used
        },
        RBA_FLSSPN_BITFILEUSER =>                       # Device type: Flash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x2000000,               # Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [512],       # Number of identical sectors
               FlsPageSize              => [16],        # Page size
               FlsSectorSize            => [0x10000],   # Sector size
               FlsSectorStartaddress    => [0x00000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # not used
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSSQF_FLASH", # Indication for LLD availability in general
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsSqf_Prog", # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsSqf_Read", # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsSqf_Erase",# Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsSqf_Compare",			# Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsSqf_Init", # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsSqf_Blankcheck",    # Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility => "TRUE",          # Suspend feature supported for erase only
            rba_Fls_LLD_Init_Func   => \&rba_FlsSqf_InitConfReg,    # Name of perl sub function to call in order to add the uC specific LLD init
            rba_FlsSqf_SpiWritePageSize  => 128,        # Every 256 bytes there is a boundary that can not be crossed with one Spi write command.
            rba_FlsSqf_LinearModeLimit   => 0x0000000,  # Upper limit of the space that is addressable in linear mode
            rba_FlsSqf_AddressAlignment  => 4,          # Addresses must be word aligned
            rba_FlsSqf_JedecManufacturerId => "0x01",   # JEDEC manufacturer id
            rba_FlsSqf_DeviceIdMsb  => "0x02",          # JEDEC device id msb
            rba_FlsSqf_DeviceIdLsb  => "0x19",          # JEDEC device id lsb
            rba_FlsSqf_FamilyId     => "0x80",          # Flash family ID for B-Muster
        }
    },
    MCU_RB_MPC56XX_LPD =>                           # MPC5643 Leopard
    {
        RBA_FLSMPC56XX_LPD_DFLASH =>                # Device type: Data Flash or Boot Manager address area
        {
            FlsBaseAddress  => 0x00000000,          # Base address
            FlsTotalSize    => 0x00040000,          # Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,          # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [1, 2, 1, 2],        				# Number of identical sectors
               FlsPageSize              => [8, 8, 8, 8],						# Page size
               FlsSectorSize            => [0x4000, 0xC000, 0x4000, 0x10000],	# Sector size
               FlsSectorStartaddress    => [0x00000000, 0x00004000, 0x0001C000, 0x00020000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,      # not used
        },
        RBA_FLSMPC56XX_LPD_PFLASH0 =>               # Device type: Program Flash
        {
            FlsBaseAddress  => 0x00040000,			# Base address
            FlsTotalSize    => 0x00100000,          # Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,          # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [2, 2],				# Number of identical sectors
               FlsPageSize              => [8, 8],				# Page size
               FlsSectorSize            => [0x20000, 0x40000],	# Sector size
               FlsSectorStartaddress    => [0x00040000, 0x00080000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,		# not used
        },
        RBA_FLSMPC56XX_LPD_PFLASH1 =>               # Device type: Program Flash
        {
            FlsBaseAddress  => 0x00040000,          # Base address
            FlsTotalSize    => 0x00100000,          # Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,          # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [2, 2],				# Number of identical sectors
               FlsPageSize              => [8, 8],				# Page size
               FlsSectorSize            => [0x20000, 0x40000],  # Sector size
               FlsSectorStartaddress    => [0x00040000, 0x00080000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # not used
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSMPC_FLASH", # Indication for LLD availability in general
            rba_Fls_Mpc_Lld_Define   => "RBA_FLSMPC_LPD_FLASH", 	# Indication of Leopard availability for MPC devices
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsMpc_Prog", # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsMpc_Read", # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsMpc_Erase",# Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsMpc_Compare",			# Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsMpc_Init", # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsMpc_BlankCheck",    # Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_FlsMpc_Lml_Lme_Pswd => 0xA1A11111,      # Password to be set for accessing Low and Mid address space
            rba_FlsMpc_Sll_Sle_Pswd => 0xC3C33333,      # Secondary password to be set for accessing Low and Mid address space
            rba_FlsMpc_Hbl_Hbe_Pswd  => 0xB2B22222,     # Password to be set for accessing High address space
			rba_fls_mid_addr_sec0_start  => 0x00040000, # Sector 0 start address in mid address space
			rba_fls_mid_addr_sec1_start  => 0x00060000, # Sector 1 start address in mid address space
			rba_fls_high_addr_sec0_start => 0x00080000, # Sector 0 start address in high address space
			rba_fls_high_addr_sec1_start => 0x000C0000, # Sector 1 start address in high address space
			rba_fls_high_addr_end        => 0x00100000, # Sector end address
            rba_Fls_PFlash_Burst     => 0x00000010,     # 16 bytes burst programming is possible for PFlash
            rba_Fls_DFlash_Burst     => 0x00000010,     # 16 bytes burst programming is possible for DFlash
        }
    },
	MCU_RB_SPC56XL_70XX =>                           # SPC56XL_70XX
    {
        RBA_FLSSPC56XL_70XX_DFLASH =>                # Device type: Data Flash or Boot Manager address area
        {
            FlsBaseAddress  => 0x00000000,          # Base address
            FlsTotalSize    => 0x00040000,          # Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,          # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [8, 2],        				# Number of identical sectors
               FlsPageSize              => [8, 8],						# Page size
               FlsSectorSize            => [0x4000, 0x10000],	# Sector size
               FlsSectorStartaddress    => [0x00000000, 0x00020000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,      # not used
        },
        RBA_FLSSPC56XL_70XX_PFLASH0 =>               # Device type: Program Flash
        {
            FlsBaseAddress  => 0x00040000,			# Base address
            FlsTotalSize    => 0x00200000,          # Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,          # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [2, 6],				# Number of identical sectors
               FlsPageSize              => [8, 8],				# Page size
               FlsSectorSize            => [0x20000, 0x40000],	# Sector size
               FlsSectorStartaddress    => [0x00040000, 0x00080000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,		# not used
        },
        RBA_FLSSPC56XL_70XX_PFLASH1 =>               # Device type: Program Flash
        {
            FlsBaseAddress  => 0x00040000,          # Base address
            FlsTotalSize    => 0x00200000,          # Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,          # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [2, 6],				# Number of identical sectors
               FlsPageSize              => [8, 8],				# Page size
               FlsSectorSize            => [0x20000, 0x40000],  # Sector size
               FlsSectorStartaddress    => [0x00040000, 0x00080000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # not used
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSMPC_FLASH", # Indication for LLD availability in general
            rba_Fls_Mpc_Lld_Define   => "RBA_FLSSPC_70XX_FLASH", 	# Indication of Leopard availability for MPC devices
            FlsJobErrorNotification  => "NULL_PTR",     # Job Error notification
            FlsJobEndNotification    => "NULL_PTR",     # Job End notification
            FlsRbProgramFunction => "&rba_FlsMpc_Prog", # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsMpc_Read", # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsMpc_Erase",# Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsMpc_Compare",			# Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsMpc_Init", # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsMpc_BlankCheck",    # Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_FlsMpc_Lml_Lme_Pswd => 0xA1A11111,      # Password to be set for accessing Low and Mid address space
            rba_FlsMpc_Sll_Sle_Pswd => 0xC3C33333,      # Secondary password to be set for accessing Low and Mid address space
            rba_FlsMpc_Hbl_Hbe_Pswd  => 0xB2B22222,     # Password to be set for accessing High address space
			rba_fls_mid_addr_sec0_start  => 0x00040000, # Sector 0 start address in mid address space
			rba_fls_mid_addr_sec1_start  => 0x00060000, # Sector 1 start address in mid address space
			rba_fls_high_addr_sec0_start => 0x00080000, # Sector 0 start address in high address space
			rba_fls_high_addr_sec1_start => 0x000C0000, # Sector 1 start address in high address space
			rba_fls_high_addr_sec2_start => 0x00100000, # Sector 1 start address in high address space
			rba_fls_high_addr_sec3_start => 0x00140000, # Sector 1 start address in high address space
			rba_fls_high_addr_sec4_start => 0x00180000, # Sector 1 start address in high address space
			rba_fls_high_addr_sec5_start => 0x001C0000, # Sector 1 start address in high address space
			rba_fls_high_addr_end        => 0x00200000, # Sector end address
            rba_Fls_PFlash_Burst     => 0x00000010,     # 16 bytes burst programming is possible for PFlash
            rba_Fls_DFlash_Burst     => 0x00000010,     # 16 bytes burst programming is possible for DFlash
        }
	},
	MCU_RB_MPC56XX_KOMODO =>                            # MPC5675 KOMODO
    {
        RBA_FLSMPC56XX_KOMODO_DFLASH =>                	# Device type: Data Flash or Boot Manager address area
        {
            FlsBaseAddress  => 0x00800000,          	# Base address
            FlsTotalSize    => 0x00010000,          	# Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,          	# Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [4],        	# Number of identical sectors
               FlsPageSize              => [4],        	# Page size
               FlsSectorSize            => [0x4000],   	# Sector size
               FlsSectorStartaddress    => [0x00800000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,      	# not used
        },
        RBA_FLSMPC56XX_KOMODO_PFLASH =>                 # Device type: Program Flash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x2C0000,              	# Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [2, 2, 2, 2, 2, 2, 2, 2, 6],      											# Number of identical sectors
               FlsPageSize              => [8, 8, 8, 8, 8, 8, 8, 8, 8],      											# Page size
               FlsSectorSize            => [0x4000, 0x8000, 0x4000, 0x10000, 0x4000, 0x8000, 0x4000, 0x10000, 0x40000], # Sector size
               FlsSectorStartaddress    => [0x00000000, 0x00008000, 0x00018000, 0x00020000, 0x00040000, 0x00048000, 0x00058000, 0x00060000, 0x00080000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # not used
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSMPC_FLASH", # Indication for LLD availability in general
			rba_Fls_Mpc_Lld_Define    => "RBA_FLSMPC_KMD_FLASH", 	# Indication of Leopard availability for MPC devices
			rba_Fls_Mpc_Lld_Pf_Define => "RBA_FLSMPC_KMD_PFLASH", 	# Indication of Pflash availability for komodo devices
            FlsJobErrorNotification   => "NULL_PTR",    # Job Error notification
            FlsJobEndNotification     => "NULL_PTR",    # Job End notification
            FlsRbProgramFunction => "&rba_FlsMpc_Prog", # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsMpc_Read", # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsMpc_Erase",# Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsMpc_Compare",			# Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsMpc_Init", # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsMpc_BlankCheck",    # Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_FlsMpc_Lml_Lme_Pswd => 0xA1A11111,      # Password to be set for accessing Low and Mid address space
            rba_FlsMpc_Sll_Sle_Pswd => 0xC3C33333,      # Secondary password to be set for accessing Low and Mid address space
            rba_FlsMpc_Hbl_Hbe_Pswd => 0xB2B22222,      # Password to be set for accessing High address space
			rba_fls_low_addr_sec8_start  => 0x00040000, # Sector 8 start address in low address space
			rba_fls_mid_addr_sec0_start  => 0x00080000, # Sector 0 start address in mid address space
			rba_fls_mid_addr_sec1_start  => 0x000C0000, # Sector 1 start address in mid address space
			rba_fls_high_addr_sec0_start => 0x00100000, # Sector 0 start address in high address space
			rba_fls_high_addr_sec1_start => 0x00140000, # Sector 1 start address in high address space
			rba_fls_high_addr_end        => 0x00200000, # Sector end address
            rba_Fls_PFlash_Burst    => 0x00000010,      # 16 bytes burst programming is possible for PFlash
            rba_Fls_DFlash_Burst    => 0x00000010,      # 16 bytes burst programming is possible for DFlash
        }
    },
	MCU_RB_MPC56XX_BOLERO =>                            # MPC5646C BOLERO
    {
        RBA_FLSMPC56XX_BOLERO_DFLASH =>                	# Device type: Data Flash or Boot Manager address area
        {
            FlsBaseAddress  => 0x00800000,          	# Base address
            FlsTotalSize    => 0x00010000,          	# Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,          	# Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [4],        	# Number of identical sectors
               FlsPageSize              => [4],        	# Page size
               FlsSectorSize            => [0x4000],   	# Sector size
               FlsSectorStartaddress    => [0x00800000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,      	# not used
        },
        RBA_FLSMPC56XX_BOLERO_PFLASH0 =>                # Device type: Program Flash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x180000,              	# Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [1, 2, 2, 11],      								# Number of identical sectors
               FlsPageSize              => [8, 8, 8, 8],      								# Page size
               FlsSectorSize            => [0x8000,     0x4000,     0x8000,     0x20000 ],  # Sector size
               FlsSectorStartaddress    => [0x00000000, 0x00008000, 0x00010000, 0x00020000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # not used
        },
		RBA_FLSMPC56XX_BOLERO_PFLASH1 =>                # Device type: Program Flash
        {
            FlsBaseAddress  => 0x180000,              	# Base address
            FlsTotalSize    => 0x180000,              	# Total size of flash
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
               FlsNumberOfSectors       => [8, 1, 2, 2, 3],      										# Number of identical sectors
               FlsPageSize              => [8, 8, 8, 8, 8],      										# Page size
               FlsSectorSize            => [0x20000,    0x8000,     0x4000,     0x8000,   0x20000 ], 	# Sector size
               FlsSectorStartaddress    => [0x00180000, 0x00280000, 0x00288000, 0x290000, 0x2A0000] 	# Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # not used
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSMPC_FLASH", # Indication for LLD availability in general
			rba_Fls_Mpc_Lld_Define    => "RBA_FLSMPC_BOLERO_FLASH", 	# Indication of Bolero availability for MPC devices
			rba_Fls_Mpc_Lld_Pf_Define => "RBA_FLSMPC_BOLERO_PFLASH", 	# Indication of Pflash availability for Bolero devices
            FlsJobErrorNotification   => "NULL_PTR",    # Job Error notification
            FlsJobEndNotification     => "NULL_PTR",    # Job End notification
            FlsRbProgramFunction => "&rba_FlsMpc_Prog", # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsMpc_Read", # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsMpc_Erase",# Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsMpc_Compare",			# Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsMpc_Init", # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsMpc_BlankCheck",    # Blank check function of LLD (not supported for this device)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_FlsMpc_Lml_Lme_Pswd => 0xA1A11111,      # Password to be set for accessing Low and Mid address space
            rba_FlsMpc_Sll_Sle_Pswd => 0xC3C33333,      # Secondary password to be set for accessing Low and Mid address space
            rba_FlsMpc_Hbl_Hbe_Pswd => 0xB2B22222,      # Password to be set for accessing High address space
        }
    },
    MCU_RB_V850FX4_512K =>                              # Renesas Series V850Fx4-512K
    {
        RBA_FLSV850FX4_DFLASH =>                        # Device type: DFlash
        {
            FlsBaseAddress  => 0x02000000,              # Base address
            FlsTotalSize    => 0x8000,                  # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [16],        # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x800],     # Sector size
                FlsSectorStartaddress   => [0x02000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 5000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSV850FX4_PFLASH =>                        # Device type: PFlash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x80000,                 # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [128],       # Number of identical sectors
                FlsPageSize             => [16],        # Page size
                FlsSectorSize           => [0x1000],    # Sector size
                FlsSectorStartaddress   => [0x00000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSV850xx4_FLASH",         # Indication for LLD availability in general
            FlsJobErrorNotification => "NULL_PTR",      # Job Error notification
            FlsJobEndNotification   => "NULL_PTR",      # Job End notification
            FlsRbProgramFunction => "&rba_FlsV850xx4_Prog",         # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsV850xx4_CommonBCR",    # Read function of LLD (Common function for Blank Check, Compare and Read)
            FlsRbEraseFunction   => "&rba_FlsV850xx4_Erase",        # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsV850xx4_CommonBCR",    # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsV850xx4_Init",         # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsV850xx4_CommonBCR", # Blank check function of LLD (depends on the FlsRbBlankCheckApi setting)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_Fls_DFlash_Burst    => 0x10,            # 16 Bytes can be written in burst mode for the DFlash
        }
    },
    MCU_RB_V850FX4_768K =>                              # Renesas Series V850Fx4-768K
    {
        RBA_FLSV850FX4_DFLASH =>                        # Device type: DFlash
        {
            FlsBaseAddress  => 0x02000000,              # Base address
            FlsTotalSize    => 0x8000,                  # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [16],        # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x800],     # Sector size
                FlsSectorStartaddress   => [0x02000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 5000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSV850FX4_PFLASH =>                        # Device type: DFlash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0xC0000,                 # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [192],       # Number of identical sectors
                FlsPageSize             => [16],        # Page size
                FlsSectorSize           => [0x1000],    # Sector size
                FlsSectorStartaddress   => [0x00000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSV850xx4_FLASH",         # Indication for LLD availability in general
            FlsJobErrorNotification => "NULL_PTR",      # Job Error notification
            FlsJobEndNotification   => "NULL_PTR",      # Job End notification
            FlsRbProgramFunction => "&rba_FlsV850xx4_Prog",         # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsV850xx4_CommonBCR",    # Read function of LLD (Common function for Blank Check, Compare and Read)
            FlsRbEraseFunction   => "&rba_FlsV850xx4_Erase",        # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsV850xx4_CommonBCR",    # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsV850xx4_Init",         # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsV850xx4_CommonBCR", # Blank check function of LLD (depends on the FlsRbBlankCheckApi setting)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_Fls_DFlash_Burst    => 0x10,            # 16 Bytes can be written in burst mode for the DFlash
        }
    },
    MCU_RB_V850FX4_1M =>                                # Renesas Series V850Fx4-1M
    {
        RBA_FLSV850FX4_DFLASH =>                        # Device type: DFlash
        {
            FlsBaseAddress  => 0x02000000,              # Base address
            FlsTotalSize    => 0x8000,                  # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [16],        # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x800],     # Sector size
                FlsSectorStartaddress   => [0x02000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 5000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSV850FX4_PFLASH =>                        # Device type: DFlash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x100000,                # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [256],       # Number of identical sectors
                FlsPageSize             => [16],        # Page size
                FlsSectorSize           => [0x1000],    # Sector size
                FlsSectorStartaddress   => [0x00000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSV850xx4_FLASH",         # Indication for LLD availability in general
            FlsJobErrorNotification => "NULL_PTR",      # Job Error notification
            FlsJobEndNotification   => "NULL_PTR",      # Job End notification
            FlsRbProgramFunction => "&rba_FlsV850xx4_Prog",         # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsV850xx4_CommonBCR",    # Read function of LLD (Common function for Blank Check, Compare and Read)
            FlsRbEraseFunction   => "&rba_FlsV850xx4_Erase",        # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsV850xx4_CommonBCR",    # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsV850xx4_Init",         # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsV850xx4_CommonBCR", # Blank check function of LLD (depends on the FlsRbBlankCheckApi setting)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_Fls_DFlash_Burst    => 0x10,            # 16 Bytes can be written in burst mode for the DFlash
        }
    },
    MCU_RB_V850FX4_1_5M =>                              # Renesas Series V850Fx4-1.5M
    {
        RBA_FLSV850FX4_DFLASH =>                        # Device type: DFlash
        {
            FlsBaseAddress  => 0x02000000,              # Base address
            FlsTotalSize    => 0x10000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [32],        # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x800],     # Sector size
                FlsSectorStartaddress   => [0x02000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 5000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSV850Fx4_PFLASH =>                        # Device type: DFlash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x180000,                # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [384],       # Number of identical sectors
                FlsPageSize             => [16],        # Page size
                FlsSectorSize           => [0x1000],    # Sector size
                FlsSectorStartaddress   => [0x00000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSV850xx4_FLASH",         # Indication for LLD availability in general
            FlsJobErrorNotification => "NULL_PTR",      # Job Error notification
            FlsJobEndNotification   => "NULL_PTR",      # Job End notification
            FlsRbProgramFunction => "&rba_FlsV850xx4_Prog",         # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsV850xx4_CommonBCR",    # Read function of LLD (Common function for Blank Check, Compare and Read)
            FlsRbEraseFunction   => "&rba_FlsV850xx4_Erase",        # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsV850xx4_CommonBCR",    # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsV850xx4_Init",         # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsV850xx4_CommonBCR", # Blank check function of LLD (depends on the FlsRbBlankCheckApi setting)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_Fls_DFlash_Burst    => 0x10,            # 16 Bytes can be written in burst mode for the DFlash
        }
    },
    MCU_RB_V850R1X_256K =>                              # Renesas V850R1X ==> 256 Kilo byte flash variant device
    {
        RBA_FLSV850R1X_DFLASH =>                        # Device type: DFlash
        {
            FlsBaseAddress  => 0xFF204000,              # Base address
            FlsTotalSize    => 0x4000,                  # Sector size
            FlsErasedValue  => '0x15',              	# Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [256],       # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF204000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
		RBA_FLSV850R1X_CRASHDATA =>                     # Device type: Crash data
        {
            FlsBaseAddress  => 0xFF204000,              # Base address
            FlsTotalSize    => 0x4000,                  # Sector size
            FlsErasedValue  => '0x15',              	# Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [256],       # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF204000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSV850R1X_PFLASH0 =>                       # Device type: PFlash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x40000,                 # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8, 6],           # Number of identical sectors
                FlsPageSize             => [256, 256],       # Page size
                FlsSectorSize           => [0x2000, 0x8000], # Sector size
                FlsSectorStartaddress   => [0x00000000, 0x00010000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSV850R1X_PFLASH1 =>                       # Device type: PFlash
        {
            FlsBaseAddress  => 0x01000000,				# Base address
            FlsTotalSize    => 0x8000,					# Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [1],			# Number of identical sectors
                FlsPageSize             => [256],		# Page size
                FlsSectorSize           => [0x8000],    # Sector size
                FlsSectorStartaddress   => [0x01000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSV850R1x_FLASH",			# Indication for LLD availability in general
			rba_Fls_uCDFDefine   => "RBA_FLSV850R1x_DATAFLASH",     # Indication for Dflash definition
            FlsJobErrorNotification => "NULL_PTR",					# Job Error notification
            FlsJobEndNotification   => "NULL_PTR",					# Job End notification
            FlsRbProgramFunction => "&rba_FlsV850R1x_Prog",     	# Program function of LLD
            FlsRbReadFunction    => "&rba_FlsV850R1x_Read",     	# Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsV850R1x_Erase",		# Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsV850R1x_Compare",  	# Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsV850R1x_Init",     	# Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsV850R1x_BlankCheck",# Blank check function of LLD (not supported for this device)
      		FlsRbPf0Blk1BaseAddress => 0x00010000,					# Base address of block1 in Pflash0
			FlsRbLldMaxWriteDf      => 0x40,                        # Maximum number of bytes written in one Lld call of main function for Dflash user
			FlsRbLldSecSizeDf       => 0x200,                       # Total number of sectors supported by Dflash
            FlsRbSuspendPossibility => "TRUE",						# Erase suspend feature is necessary to accept faster Crash data writes
        }
    },
    MCU_RB_V850R1X_512K =>                              # Renesas V850R1X ==> 512 Kilo byte flash variant device
    {
        RBA_FLSV850R1X_DFLASH =>                        # Device type: DFlash
        {
            FlsBaseAddress  => 0xFF200000,              # Base address
            FlsTotalSize    => 0x8000,                  # Sector size
            FlsErasedValue  => '0x15',              	# Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [512],       # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF200000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
		RBA_FLSV850R1X_CRASHDATA =>                     # Device type: Crash data
        {
            FlsBaseAddress  => 0xFF200000,              # Base address
            FlsTotalSize    => 0x8000,                  # Sector size
            FlsErasedValue  => '0x15',              	# Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [512],       # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF200000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSV850R1X_PFLASH0 =>                       # Device type: PFlash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x80000,                 # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8, 14],          # Number of identical sectors
                FlsPageSize             => [256, 256],       # Page size
                FlsSectorSize           => [0x2000, 0x8000], # Sector size
                FlsSectorStartaddress   => [0x00000000, 0x00010000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSV850R1X_PFLASH1 =>                       # Device type: PFlash
        {
            FlsBaseAddress  => 0x01000000,				# Base address
            FlsTotalSize    => 0x8000,					# Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [1],			# Number of identical sectors
                FlsPageSize             => [256],		# Page size
                FlsSectorSize           => [0x8000],    # Sector size
                FlsSectorStartaddress   => [0x01000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSV850R1x_FLASH",         # Indication for LLD availability in general
			rba_Fls_uCDFDefine   => "RBA_FLSV850R1x_DATAFLASH",     # Indication for Dflash definition
            FlsJobErrorNotification => "NULL_PTR",                  # Job Error notification
            FlsJobEndNotification   => "NULL_PTR",                  # Job End notification
            FlsRbProgramFunction => "&rba_FlsV850R1x_Prog",         # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsV850R1x_Read",         # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsV850R1x_Erase",        # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsV850R1x_Compare",      # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsV850R1x_Init",         # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsV850R1x_BlankCheck",# Blank check function of LLD (not supported for this device)
			FlsRbLldMaxWriteDf      => 0x40,                        # Maximum number of bytes written in one Lld call of main function for Dflash user
			FlsRbLldSecSizeDf       => 0x200,                       # Total number of sectors supported by Dflash
      		FlsRbPf0Blk1BaseAddress => 0x00010000,                  # Base address of block1 in Pflash0
            FlsRbSuspendPossibility => "TRUE",                      # Erase suspend feature is necessary to accept faster Crash data writes
        }
    },
    MCU_RB_V850R1X_1M =>                                # Renesas V850R1X ==> 1 Mega byte flash variant device
    {
        RBA_FLSV850R1X_DFLASH =>                        # Device type: DFlash
        {
            FlsBaseAddress  => 0xFF200000,              # Base address
            FlsTotalSize    => 0x8000,                  # Sector size
            FlsErasedValue  => '0x15',              	# Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [512],       # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF200000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
		RBA_FLSV850R1X_CRASHDATA =>                     # Device type: Crash data
        {
            FlsBaseAddress  => 0xFF200000,              # Base address
            FlsTotalSize    => 0x8000,                  # Sector size
            FlsErasedValue  => '0x15',              	# Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [512],       # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF200000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSV850R1X_PFLASH0 =>                       # Device type: PFlash
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x100000,                # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8, 30],          # Number of identical sectors
                FlsPageSize             => [256, 256],       # Page size
                FlsSectorSize           => [0x2000, 0x8000], # Sector size
                FlsSectorStartaddress   => [0x00000000, 0x00010000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSV850R1X_PFLASH1 =>                       # Device type: PFlash
        {
            FlsBaseAddress  => 0x01000000,				# Base address
            FlsTotalSize    => 0x8000,					# Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [1],			# Number of identical sectors
                FlsPageSize             => [256],		# Page size
                FlsSectorSize           => [0x8000],	# Sector size
                FlsSectorStartaddress   => [0x01000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSV850R1x_FLASH",         # Indication for LLD availability in general
			rba_Fls_uCDFDefine   => "RBA_FLSV850R1x_DATAFLASH",     # Indication for Dflash definition
            FlsJobErrorNotification => "NULL_PTR",                  # Job Error notification
            FlsJobEndNotification   => "NULL_PTR",                  # Job End notification
            FlsRbProgramFunction => "&rba_FlsV850R1x_Prog",         # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsV850R1x_Read",         # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsV850R1x_Erase",        # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsV850R1x_Compare",      # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsV850R1x_Init",         # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsV850R1x_BlankCheck",# Blank check function of LLD (not supported for this device)
			FlsRbLldMaxWriteDf      => 0x40,                        # Maximum number of bytes written in one Lld call of main function for Dflash user
			FlsRbLldSecSizeDf       => 0x200,                       # Total number of sectors supported by Dflash
      		FlsRbPf0Blk1BaseAddress => 0x00010000,                  # Base address of block1 in Pflash0
            FlsRbSuspendPossibility => "TRUE",                      # Erase suspend feature is necessary to accept faster Crash data writes
        }
    },
    MCU_RB_RH850P1XC_DEV3 =>                            # Renesas V850P1X - Device 3
    {
        RBA_FLSRH850P1XC_BMDATA =>                      # Device type: Boot-Manager Data Flash
        {
            FlsBaseAddress  => 0xFF2002C0,              # Base address
            FlsTotalSize    => 0xFD40,                  # Sector size
            FlsErasedValue  => '0x15',                  # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [1013],      # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF2002C0] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSRH850P1XC_CRASHDATA =>                   # Device type: Crash data
        {
            FlsBaseAddress  => 0xFF2002C0,              # Base address
            FlsTotalSize    => 0xFD40,                  # Sector size
            FlsErasedValue  => '0x15',                  # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [1013],      # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF2002C0] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSRH850P1XC_DFLASH0 =>                     # Device type: DFlash
        {
            FlsBaseAddress  => 0xFF2002C0,              # Base address
            FlsTotalSize    => 0xFD40,                  # Sector size
            FlsErasedValue  => '0x15',                  # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [1013],      # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF2002C0] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSRH850P1XC_DFLASH0_HSM =>                 # Device type: DFlash
        {
            FlsBaseAddress  => 0xFF3002C0,              # Base address
            FlsTotalSize    => 0x7D40,                  # Sector size
            FlsErasedValue  => '0x15',                  # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [501],       # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF3002C0] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSRH850P1XC_PFLASH0 =>                     # Device type: PFlash Bank A
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x200000,                # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8, 62],          # Number of identical sectors
                FlsPageSize             => [256, 256],       # Page size
                FlsSectorSize           => [0x2000, 0x8000], # Sector size
                FlsSectorStartaddress   => [0x00000000, 0x00010000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSRH850P1XC_PFLASH1 =>                     # Device type: PFlash Bank B
        {
            FlsBaseAddress  => 0x00800000,              # Base address
            FlsTotalSize    => 0x80000,                 # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [16],        # Number of identical sectors
                FlsPageSize             => [256],       # Page size
                FlsSectorSize           => [0x8000],    # Sector size
                FlsSectorStartaddress   => [0x00800000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSRH850P1xC_FLASH",           # Indication for LLD availability in general
            FlsJobErrorNotification => "NULL_PTR",                      # Job Error notification
            FlsJobEndNotification   => "NULL_PTR",                      # Job End notification
            FlsRbProgramFunction => "&rba_FlsRH850P1xC_Prog",           # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsRH850P1xC_CommonRC",       # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsRH850P1xC_Erase",          # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsRH850P1xC_CommonRC",       # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsRH850P1xC_Init",           # Register Init function of LLD
            FlsRbBlankCheckFunction => "&rba_FlsRH850P1xC_BlankCheck",  # Blank check function of LLD
            FlsRbLldBaseAddrDF0     => 0xFF200000,                      # Base address of data flash 0
            FlsRbLldBaseAddrDF1     => 0xFF300000,                      # Base address of data flash 1
            FlsRbLldBaseAddrPF1     => 0x800000,                        # Base address of code flash 1
            FlsRbLldBlckStartPF1    => 70,                              # Starting index of Bank B in code flash memory area
            FlsRbLldMaxWriteDf      => 0x40,                            # Maximum number of bytes written in one Lld call of main function for Dflash user
            FlsRbLldBankBStartDf    => 1024,                            # Starting index of Bank B for data flash memory area
            FlsRbLldDf8KSec         => 0x8,                             # Total number of 8K sectors in Code flash
            FlsRbLldSecSizeDf       => 0x600,                           # Total number of sectors supported by Dflash
            FlsRbPfBlk32KBaseAddress => 0x00010000,                     # Starting base address of 32K block in Pflash
            FlsRbSuspendPossibility => "FALSE",                         # Erase suspend feature is necessary to accept faster Crash data writes
            rba_Fls_DFlash_Burst    => 0x10,                            # 16 Bytes can be written in burst mode for the DFlash
        }
    },
	MCU_RB_RH850P1XC_DEV4 =>                            # Renesas V850P1X - Device 4
    {
        RBA_FLSRH850P1XC_BMDATA =>                      # Device type: Boot-Manager Data Flash
        {
            FlsBaseAddress  => 0xFF2002C0,              # Base address
            FlsTotalSize    => 0x1FD40,                 # Sector size
            FlsErasedValue  => '0x15',                  # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [2037],      # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF2002C0] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSRH850P1XC_CRASHDATA =>                   # Device type: Crash data
        {
            FlsBaseAddress  => 0xFF2002C0,              # Base address
            FlsTotalSize    => 0x1FD40,                 # Sector size
            FlsErasedValue  => '0x15',                  # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [2037],      # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF2002C0] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSRH850P1XC_DFLASH0 =>                     # Device type: DFlash
        {
            FlsBaseAddress  => 0xFF2002C0,              # Base address
            FlsTotalSize    => 0x1FD40,                 # Sector size
            FlsErasedValue  => '0x15',                  # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [2037],      # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF2002C0] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
		RBA_FLSRH850P1XC_DFLASH0_HSM =>                 # Device type: DFlash
        {
            FlsBaseAddress  => 0xFF3002C0,              # Base address
            FlsTotalSize    => 0x7D40,                  # Sector size
            FlsErasedValue  => '0x15',              	# Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [501],       # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF3002C0] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
		RBA_FLSRH850P1XC_PFLASH0 =>                     # Device type: PFlash Bank A
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x300000,                # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8, 94],         # Number of identical sectors
                FlsPageSize             => [256, 256],       # Page size
                FlsSectorSize           => [0x2000, 0x8000], # Sector size
                FlsSectorStartaddress   => [0x00000000, 0x00010000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
		RBA_FLSRH850P1XC_PFLASH1 =>                     # Device type: PFlash Bank B
        {
            FlsBaseAddress  => 0x00800000,              # Base address
            FlsTotalSize    => 0x200000,                # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [64],       # Number of identical sectors
                FlsPageSize             => [256],       # Page size
                FlsSectorSize           => [0x8000],    # Sector size
                FlsSectorStartaddress   => [0x00800000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSRH850P1xC_FLASH",           # Indication for LLD availability in general
            FlsJobErrorNotification => "NULL_PTR",                      # Job Error notification
            FlsJobEndNotification   => "NULL_PTR",                      # Job End notification
            FlsRbProgramFunction => "&rba_FlsRH850P1xC_Prog",           # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsRH850P1xC_CommonRC",       # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsRH850P1xC_Erase",          # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsRH850P1xC_CommonRC",       # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsRH850P1xC_Init",           # Register Init function of LLD
            FlsRbBlankCheckFunction => "&rba_FlsRH850P1xC_BlankCheck",  # Blank check function of LLD
			FlsRbLldBaseAddrDF0     => 0xFF200000,                      # Base address of data flash 0
			FlsRbLldBaseAddrDF1     => 0xFF300000,                      # Base address of data flash 1
			FlsRbLldBaseAddrPF1     => 0x800000,                        # Base address of code flash 1
			FlsRbLldBlckStartPF1    => 102,                             # Starting index of Bank B in code flash memory area
			FlsRbLldMaxWriteDf      => 0x40,                            # Maximum number of bytes written in one Lld call of main function for Dflash user
			FlsRbLldBankBStartDf    => 2048,                            # Starting index of Bank B for data flash memory area
			FlsRbLldDf8KSec         => 0x8,                             # Total number of 8K sectors in Code flash
			FlsRbLldSecSizeDf       => 0xA00,                           # Total number of sectors supported by Dflash
      		FlsRbPfBlk32KBaseAddress => 0x00010000,                     # Starting base address of 32K block in Pflash
            FlsRbSuspendPossibility => "FALSE",                         # Erase suspend feature is necessary to accept faster Crash data writes
            rba_Fls_DFlash_Burst    => 0x10,                            # 16 Bytes can be written in burst mode for the DFlash
        }
    },
	MCU_RB_RH850P1XC_DEV5 =>                            # Renesas V850P1X - Device 5
    {
        RBA_FLSRH850P1XC_BMDATA =>                      # Device type: Boot-Manager Data Flash
        {
            FlsBaseAddress  => 0xFF2002C0,              # Base address
            FlsTotalSize    => 0x2FD40,                 # Sector size
            FlsErasedValue  => '0x15',                  # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [3061],      # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF2002C0] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSRH850P1XC_CRASHDATA =>                   # Device type: Crash data
        {
            FlsBaseAddress  => 0xFF2002C0,              # Base address
            FlsTotalSize    => 0x2FD40,                 # Sector size
            FlsErasedValue  => '0x15',                  # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [3061],      # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF2002C0] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSRH850P1XC_DFLASH0 =>                     # Device type: DFlash
        {
            FlsBaseAddress  => 0xFF2002C0,              # Base address
            FlsTotalSize    => 0x2FD40,                 # Sector size
            FlsErasedValue  => '0x15',                  # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [3061],      # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF2002C0] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
		RBA_FLSRH850P1XC_DFLASH0_HSM =>                 # Device type: DFlash
        {
            FlsBaseAddress  => 0xFF3002C0,              # Base address
            FlsTotalSize    => 0x7D40,                  # Sector size
            FlsErasedValue  => '0x15',              	# Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [501],       # Number of identical sectors
                FlsPageSize             => [4],         # Page size
                FlsSectorSize           => [0x40],      # Sector size
                FlsSectorStartaddress   => [0xFF3002C0] # Sector start address
            },
            FlsSpecifiedEraseCycles => 125000,          # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
		RBA_FLSRH850P1XC_PFLASH0 =>                     # Device type: PFlash Bank A
        {
            FlsBaseAddress  => 0x00000000,              # Base address
            FlsTotalSize    => 0x600000,                # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [8, 190],         # Number of identical sectors
                FlsPageSize             => [256, 256],       # Page size
                FlsSectorSize           => [0x2000, 0x8000], # Sector size
                FlsSectorStartaddress   => [0x00000000, 0x00010000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
		RBA_FLSRH850P1XC_PFLASH1 =>                     # Device type: PFlash Bank B
        {
            FlsBaseAddress  => 0x00800000,              # Base address
            FlsTotalSize    => 0x400000,                # Sector size
            FlsErasedValue  => '0xFFFFFFFF',            # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [128],       # Number of identical sectors
                FlsPageSize             => [256],       # Page size
                FlsSectorSize           => [0x8000],    # Sector size
                FlsSectorStartaddress   => [0x00800000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 1000,            # Specified erase cycles (15 years)
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSRH850P1xC_FLASH",           # Indication for LLD availability in general
            FlsJobErrorNotification => "NULL_PTR",                      # Job Error notification
            FlsJobEndNotification   => "NULL_PTR",                      # Job End notification
            FlsRbProgramFunction => "&rba_FlsRH850P1xC_Prog",           # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsRH850P1xC_CommonRC",       # Read function of LLD
            FlsRbEraseFunction   => "&rba_FlsRH850P1xC_Erase",          # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsRH850P1xC_CommonRC",       # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsRH850P1xC_Init",           # Register Init function of LLD
            FlsRbBlankCheckFunction => "&rba_FlsRH850P1xC_BlankCheck",  # Blank check function of LLD
			FlsRbLldBaseAddrDF0     => 0xFF200000,                      # Base address of data flash 0
			FlsRbLldBaseAddrDF1     => 0xFF300000,                      # Base address of data flash 1
			FlsRbLldBaseAddrPF1     => 0x800000,                        # Base address of code flash 1
			FlsRbLldBlckStartPF1    => 198,                             # Starting index of Bank B in code flash memory area
			FlsRbLldMaxWriteDf      => 0x40,                            # Maximum number of bytes written in one Lld call of main function for Dflash user
			FlsRbLldBankBStartDf    => 3072,                            # Starting index of Bank B for data flash memory area
			FlsRbLldDf8KSec         => 0x8,                             # Total number of 8K sectors in Code flash
			FlsRbLldSecSizeDf       => 0xE00,                           # Total number of sectors supported by Dflash
      		FlsRbPfBlk32KBaseAddress => 0x00010000,                     # Starting base address of 32K block in Pflash
            FlsRbSuspendPossibility => "FALSE",                         # Erase suspend feature is necessary to accept faster Crash data writes
            rba_Fls_DFlash_Burst    => 0x10,                            # 16 Bytes can be written in burst mode for the DFlash
        }
    },
    MCU_RB_STV0991 =>                              		# STV0991 - external Flash
    {
        RBA_FLSSTV0991_PFLASH0 =>                       # Device type: PFlash
        {
            FlsBaseAddress  => 0x40000000,              # Base address
            FlsTotalSize    => 0x30000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [48],        # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x1000],    # Sector size (size of one subsector)
                FlsSectorStartaddress   => [0x40000000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # Specified erase cycles
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSSTV0991_PFLASH1 =>                       # Device type: PFlash
        {
            FlsBaseAddress  => 0x40050000,              # Base address
            FlsTotalSize    => 0x1B0000,                # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [432],       # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x1000],    # Sector size (size of one subsector)
                FlsSectorStartaddress   => [0x40050000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,          # Specified erase cycles
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        RBA_FLSSTV0991_DFLASH =>                        # Device type: DFlash
        {
            FlsBaseAddress  => 0x40030000,              # Base address
            FlsTotalSize    => 0x20000,                 # Sector size
            FlsErasedValue  => 0xFFFFFFFF,              # Erase pattern
            FlsSectorList   =>
            {
                FlsNumberOfSectors      => [32],        # Number of identical sectors
                FlsPageSize             => [8],         # Page size
                FlsSectorSize           => [0x1000],    # Sector size (size of one subsector)
                FlsSectorStartaddress   => [0x40030000] # Sector start address
            },
            FlsSpecifiedEraseCycles => 100000,         	# Specified erase cycles
            rba_Fls_NumSecErase  => 1                   # Number of sectors that have to be erased at once
        },
        FLS_GENERAL_UC_SETTINGS =>                      # General controller settings
        {
            Fls_AddressType      => "uint32",           # Address type
            Fls_LengthType       => "uint32",           # Length type
            rba_Fls_uCDefine     => "RBA_FLSSTV0991_FLASH",         # Indication for LLD availability in general
            FlsJobErrorNotification => "NULL_PTR",      # Job Error notification
            FlsJobEndNotification   => "NULL_PTR",      # Job End notification
            FlsRbProgramFunction => "&rba_FlsSTV0991_Prog",         # Program function of LLD
            FlsRbReadFunction    => "&rba_FlsSTV0991_CommonBCR",    # Read function of LLD (Common function for Blank Check, Compare and Read)
            FlsRbEraseFunction   => "&rba_FlsSTV0991_Erase",        # Erase function of LLD
            FlsRbCompareFunction => "&rba_FlsSTV0991_CommonBCR",    # Compare function of LLD (depends on the FlsCompareApi setting)
            FlsRbInitFunction    => "&rba_FlsSTV0991_Init",         # Register Init function of LLD (will only be called once per uC/ext. flash)
            FlsRbBlankCheckFunction => "&rba_FlsSTV0991_CommonBCR", # Blank check function of LLD (depends on the FlsRbBlankCheckApi setting)
            FlsRbSuspendPossibility => "FALSE",         # Suspend feature currently not supported
            rba_Fls_LLD_Init_Func   => \&rba_FlsSTV0991_InitConf,	# Name of perl sub function to call in order to add the uC specific LLD init
        }
    },
    FLS_DEFAULT_SETTINGS =>                             # Controller unspecific default settings (also available in AR config)
    {
        FlsDefaultMode              => "MEMIF_MODE_FAST",           # Default of FLS device mode
        FlsCancelApi                => "TRUE",          # Activation of FlsCancel API
        FlsDevErrorDetect           => "TRUE",          # Activation of Development Error Detection mode
        FlsGetJobResultApi          => "FALSE",         # Activation of the Fls_GetJobResult API
        FlsGetStatusApi             => "TRUE",          # Activation of the Fls_GetStatus API
        FlsSetModeApi               => "FALSE",         # Activation of the Fls_SetMode function
        FlsVersionInfoApi           => "TRUE",          # Activation of FlsVersionInfo API
        FlsCompareApi               => "TRUE",          # Activation of the Fls_Compare API
        FlsRbBlankCheckApi          => "FALSE",         # Activation of Fls_BlankCheck API
        FlsRbSuspendApi             => "FALSE",         # Activation of the suspend/resume functionality
        FlsMaxReadFastMode          => 512,             # Number of bytes read when Fls in Fast mode
        FlsMaxReadNormalMode        => 256,             # Number of bytes read when Fls in Normal mode
        FlsMaxWriteFastMode         => 512,             # Number of bytes write when Fls in Fast mode
        FlsMaxWriteNormalMode       => 256              # Number of bytes write when Fls in Normal mode
    }
);

sub GetDevTable
{
	return %Fls_DevTable_h;
}

####################################################################################################
# rba_FlsSqf_InitConfReg:  uC specific initialization routine for the Xilinx Zyng controller
#
# Parameters:
# \retval  none
####################################################################################################
sub rba_FlsSqf_InitConfReg
{
    $Fls_LLD_Init_Functions_tmp .= "/**\n" .
                                 "void rba_FlsSqf_InitConfReg(void)\n" .
                                 "{\n" .
                                 "\n" .
                                 " *********************************************************************\n" .
                                 " * Add the Spansion QSPI Ext Flash init config sequence \n" .
                                 " *********************************************************************\n" .
                                 "\n" .
                                 "}\n".
                                 "**/\n" ;
    $Fls_Externals_tmp .= sprintf "extern void rba_FlsSqf_InitConfReg(void);\n";

    return ($Fls_LLD_Init_Functions_tmp,$Fls_Externals_tmp);
}

####################################################################################################
# rba_FlsMpc_InitConfReg:  uC specific initialization routine for the MPC5643 Leopard controller
#
# Parameters:
# \retval  none
####################################################################################################
sub rba_FlsMpc_InitConfReg
{
    $Fls_LLD_Init_Functions_tmp .= "/**\n" .
                                 "void rba_FlsMpc_InitConfReg(void)\n" .
                                 "{\n" .
                                 "\n" .
                                 " *********************************************************************\n" .
                                 " * Add the MPC5643 Leopard Flash init config sequence \n" .
                                 " *********************************************************************\n" .
                                 "\n" .
                                 "}\n".
                                 "**/\n" ;
    $Fls_Externals_tmp .= sprintf "extern void rba_FlsMpc_InitConfReg(void);\n";

    return ($Fls_LLD_Init_Functions_tmp,$Fls_Externals_tmp);
}

####################################################################################################
# rba_FlsSTV0991_InitConf:  uC specific initialization routine for the STV0991 controller
#
# Parameters:
# \retval  none
####################################################################################################
sub rba_FlsSTV0991_InitConf
{
    $Fls_LLD_Init_Functions_tmp .= "rba_QuadSpi_FlashDeviceConfigType *rba_Fls_DeviceConfig_pst;\n" .
    							 "\n" .
    							 "\n" .
    							 "void rba_FlsSTV0991_InitConf(const rba_QuadSpi_FlashDeviceConfigType *FlashDeviceConfig)\n" .
                                 "{\n" .
                                 "	if(FlashDeviceConfig != NULL_PTR)\n" .
                                 "	{\n" .
								 "		/* MISRA RULE 11.5 VIOLATION: Removing const is OK to initialize the global variable */\n" .
                                 "		rba_Fls_DeviceConfig_pst = (rba_QuadSpi_FlashDeviceConfigType*)FlashDeviceConfig;\n" .
                                 "	}\n" .
                                 "	else\n" .
                                 "	{\n" .
                                 "		rba_Fls_DeviceConfig_pst = NULL_PTR;\n" .
                                 "	}\n" .
                                 "}\n";

	$Fls_Externals_tmp .= sprintf "extern rba_QuadSpi_FlashDeviceConfigType *rba_Fls_DeviceConfig_pst;\n";
    $Fls_Externals_tmp .= sprintf "extern void rba_FlsSTV0991_InitConf(const rba_QuadSpi_FlashDeviceConfigType *FlashDeviceConfig);\n";

    return ($Fls_LLD_Init_Functions_tmp,$Fls_Externals_tmp);
}

####################################################################################################
# Anonymous function required at the end of any Perl module
####################################################################################################
{
    1;
}
