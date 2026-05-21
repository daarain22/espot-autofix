#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:BASD$
# $Namespace_:\Comp\Fee$
# $Class_____:PM$
# $Name______:Fee_Transtemplate$
# $Variant___:AR40.6.0.1$
# $Revision__:0$
#**********************************************************************************************************************
#</BASDKey>

package Fee_Translation_And_Templates;
use strict;
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# GetFlashProp
# Function returns the configuration of DFLASH, depending on the used controller
#
# Parameters:
# $_[0]: Used controller [IN]
#
# Return:
# Flash properties Hash
#----------------------------------------------------------------------------------------------------------------------
sub GetFlashProp
{
    my (undef, $controller) = @_;

    my %SuppMachType_h =
    (
        # ==========================================================================================================
        # CPU Type / Subtype specific configuration. Main differences are in the DFLASH or the supported flash types
        # Moreover some FLS specific config parameters are described
        #
        # Hint: If the SEC_KEY for all sectors is identical, only one PUSH (configs) is performed
        #       If the SEC_KEY for all sectors is different, several PUSHs (configs) are performed.
        #       Sectors with the same sector key must have the following attributes:
        #       - no "holes"
        #       - same page size
        #       - same sector size
        #       Sector key must be ascending considering the SEC_KEYS and
        #       the sector start address order within one machine type must also be ascending
        #
        # Hint: Some LLD of the FLS need to know the physical sectorization also in order to execute a proper
        #       erase sequence. Therefore either the number of physical sectors needs to be mentioned or a
        #       different size (physical sector size) in order to provide the necessary information.
        # ==========================================================================================================
        MCU_RB_IFX_UC1_DEV2_B =>
                                    # <---- CONFIGURATION OF IFX DEV 2 B step: ---->
                                    # <---- Total DFlash size: 96kB (12 x 8k), 16kB erasable (6 x 16kB) ---->
                                    # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xAF000000 - AF003FFF ---->
                                    STRTADR         => '0xAF000000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 1: 0xAF004000 - AF007FFF ---->
                                    STRTADR         => '0xAF004000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 2: 0xAF008000 - AF00BFFF ---->
                                    STRTADR         => '0xAF008000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 3: 0xAF00C000 - AF00FFFF ---->
                                    STRTADR         => '0xAF00C000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 4: 0xAF010000 - AF013FFF ---->
                                    STRTADR         => '0xAF010000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 5: 0xAF014000 - AF017FFF ---->
                                    STRTADR         => '0xAF014000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_IFX_UC1_DEV3_C =>
                                    # <---- CONFIGURATION OF IFX DEV 3 C step: ---->
                                    # <---- Total DFlash size: 384kB (48 x 8k), 64kB erasable (6 x 64kB) ---->
                                    # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xAF000000 - AF00FFFF ---->
                                    STRTADR         => '0xAF000000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 1: 0xAF010000 - AF01FFFF ---->
                                    STRTADR         => '0xAF010000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 2: 0xAF020000 - AF02FFFF ---->
                                    STRTADR         => '0xAF020000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 3: 0xAF030000 - AF03FFFF ---->
                                    STRTADR         => '0xAF030000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 4: 0xAF040000 - AF04FFFF ---->
                                    STRTADR         => '0xAF040000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 5: 0xAF050000 - AF05FFFF ---->
                                    STRTADR         => '0xAF050000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_IFX_UC1_DEV3_D =>
                                    # <---- CONFIGURATION OF IFX DEV 3 D step: ---->
                                    # <---- Total DFlash size: 384kB (48 x 8k), 64kB erasable (6 x 64kB) ---->
                                    # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xAF000000 - AF00FFFF ---->
                                    STRTADR         => '0xAF000000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 1: 0xAF010000 - AF01FFFF ---->
                                    STRTADR         => '0xAF010000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 2: 0xAF020000 - AF02FFFF ---->
                                    STRTADR         => '0xAF020000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 3: 0xAF030000 - AF03FFFF ---->
                                    STRTADR         => '0xAF030000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 4: 0xAF040000 - AF04FFFF ---->
                                    STRTADR         => '0xAF040000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 5: 0xAF050000 - AF05FFFF ---->
                                    STRTADR         => '0xAF050000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        # Internal Machine Type only!
        MCU_RB_IFX_UC1_DEV3_HSM =>
                                # <---- CONFIGURATION OF IFX DEV 3 HSM: ---->
                                # <---- Total DFlash size: 64kB (8 x 8k), 16kB erasable (4 x 16kB) ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF110000 - FF113FFF ---->
                                    STRTADR         => '0xFF110000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_HSM',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0_HSM',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF114000 - FF117FFF ---->
                                    STRTADR         => '0xFF114000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_HSM', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0_HSM',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF118000 - FF11BFFF ---->
                                    STRTADR         => '0xFF118000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_HSM', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0_HSM',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF11C000 - FF11FFFF ---->
                                    STRTADR         => '0xFF11C000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_HSM',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0_HSM',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_IFX_UC1_DEV4_B =>
                                    # <---- CONFIGURATION OF IFX DEV 4 B step: ---->
                                    # <---- Total DFlash size: 768kB (96 x 8k), 128kB erasable (6 x 128kB) ---->
                                    # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xAF000000 - AF01FFFF ---->
                                    STRTADR         => '0xAF000000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 131072,     # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 16384,        # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 1: 0xAF020000 - AF03FFFF ---->
                                    STRTADR         => '0xAF020000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 131072,     # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 16384,        # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 2: 0xAF040000 - AF05FFFF ---->
                                    STRTADR         => '0xAF040000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 131072,     # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 16384,        # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 3: 0xAF060000 - AF07FFFF ---->
                                    STRTADR         => '0xAF060000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 131072,     # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 16384,        # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 4: 0xAF080000 - AF09FFFF ---->
                                    STRTADR         => '0xAF080000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 131072,     # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 16384,        # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 5: 0xAF0A0000 - AF0AFFFF ---->
                                    STRTADR         => '0xAF0A0000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 131072,     # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 16384,        # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_Host', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        # Internal Machine Type only!
        MCU_RB_IFX_UC1_DEV4_HSM =>
                                # <---- CONFIGURATION OF IFX DEV 4 HSM: ---->
                                # <---- Total DFlash size: 64kB (8 x 8k), 16kB erasable (4 x 16kB) ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF110000 - FF113FFF ---->
                                    STRTADR         => '0xFF110000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_HSM',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0_HSM',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF114000 - FF117FFF ---->
                                    STRTADR         => '0xFF114000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_HSM', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0_HSM',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF118000 - FF11BFFF ---->
                                    STRTADR         => '0xFF118000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_HSM', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0_HSM',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF11C000 - FF11FFFF ---->
                                    STRTADR         => '0xFF11C000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0,            # Erase pattern of DFLASH
                                    INV_PATTERN     => 0xFF,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsIfx_DF_HSM',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSIFX_DFLASH0_HSM',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        # JDP
        MCU_RB_JDP_UC1_DEV1 =>
                                    # <---- CONFIGURATION OF JDP DEV 1 (Lavaredo) ---->
                                    # <---- Total DFlash size: 32kB (2 x 16k), 16kB erasable ---->
                                    # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00800000 - 0x00803FFF ---->
                                    STRTADR         => '0x800000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 1: 0x00804000 - 0x00807FFF ---->
                                    STRTADR         => '0x804000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_JDP_UC1_DEV2_C2 =>
                                    # <---- CONFIGURATION OF JDP DEV 2 Cut 2.0 (K2)---->
                                    # <---- Total DFlash size: 64kB (4 x 16k), 16kB erasable (4 x 16kB)  ---->
                                    # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00800000 - 0x00803FFF ---->
                                    STRTADR         => '0x800000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 1: 0x00804000 - 0x00807FFF ---->
                                    STRTADR         => '0x804000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 2: 0x00808000 - 0x0080BFFF ---->
                                    STRTADR         => '0x808000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 3: 0x0080C000 - 0x0080FFFF ---->
                                    STRTADR         => '0x80C000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_JDP_UC1_DEV3_C2 =>
                                    # <---- CONFIGURATION OF JDP DEV 3 Cut 2.0 (McKinley): ---->
                                    # <---- Total DFlash size: 256kB (4 x 64k), 64kB erasable (4 x 64kB) ---->
                                    # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00800000 - 0x0080FFFF ---->
                                    STRTADR         => '0x800000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 1: 0x00810000 - 0x0081FFFF ---->
                                    STRTADR         => '0x810000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 2: 0x00820000 - 0x0082FFFF ---->
                                    STRTADR         => '0x820000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 3: 0x00830000 - 0x0083FFFF ---->
                                    STRTADR         => '0x830000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_ST_UC1_DEV3PLUS_C1 =>
                                    # <---- CONFIGURATION OF ST DEV3+ (Eiger) - based on JDP DEV 3 Cut 2.0: ---->
                                    # <---- Total DFlash size: 256kB (4 x 64k), 64kB erasable (4 x 64kB) ---->
                                    # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00800000 - 0x0080FFFF ---->
                                    STRTADR         => '0x800000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 1: 0x00810000 - 0x0081FFFF ---->
                                    STRTADR         => '0x810000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 2: 0x00820000 - 0x0082FFFF ---->
                                    STRTADR         => '0x820000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 3: 0x00830000 - 0x0083FFFF ---->
                                    STRTADR         => '0x830000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        # Internal machine type only
        MCU_RB_JDP_UC1_DEV3_HSM =>
                                    # <---- CONFIGURATION OF JDP DEV 3 HSM (McKinley) ---->
                                    # <---- Total DFlash size: 32kB (2 x 16k), 16kB erasable ---->
                                    # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00680000 - 0x00683FFF ---->
                                    STRTADR         => '0x680000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 1000000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_HSM',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0_HSM',# Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 1: 0x00684000 - 0x00687FFF ---->
                                    STRTADR         => '0x684000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_HSM',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0_HSM',# Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_JDP_UC1_DEV4_C2 =>
                                    # <---- CONFIGURATION OF JDP DEV 4 Cut 2.0 (Matterhorn) ---->
                                    # <---- Total DFlash size: 512kB (8 x 64k), 64kB erasable (8 x 16kB) ---->
                                    # <---- CAUTION: Due to a HW errata (exception for non-correctable ECC errors)
                                    #                only the first 4 sectors should be used for Cut 1.0
                                    #                (modified in Fee_Init if necessary)                  ---->
                                    # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00800000 - 0x0080FFFF ---->
                                    STRTADR         => '0x800000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 1: 0x00810000 - 0x0081FFFF ---->
                                    STRTADR         => '0x810000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 2: 0x00820000 - 0x0082FFFF ---->
                                    STRTADR         => '0x820000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 3: 0x00830000 - 0x0083FFFF ---->
                                    STRTADR         => '0x830000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 4: 0x00840000 - 0x0084FFFF ---->
                                    STRTADR         => '0x840000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 5: 0x00850000 - 0x0085FFFF ---->
                                    STRTADR         => '0x850000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 6: 0x00860000 - 0x0086FFFF ---->
                                    STRTADR         => '0x860000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 7: 0x00870000 - 0x0087FFFF ---->
                                    STRTADR         => '0x870000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 250000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_Host',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        # Internal machine type only
        MCU_RB_JDP_UC1_DEV4_HSM =>
                                    # <---- CONFIGURATION OF JDP DEV 4 HSM (Matterhorn) ---->
                                    # <---- Total DFlash size: 32kB (2 x 16k), 16kB erasable ---->
                                    # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00680000 - 0x00683FFF ---->
                                    STRTADR         => '0x680000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_HSM',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0_HSM',# Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {   # <---- Sector 1: 0x00684000 - 0x00687FFF ---->
                                    STRTADR         => '0x684000',   # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsJdp_DF_HSM',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSJDP_DFLASH0_HSM',# Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        # TI
        MCU_RB_TI_CARINA =>
                                # <---- CONFIGURATION OF TI CARINA: ---->
                                # <---- Total DFlash size: 64kB (4 x 16k), 8kB erasable (4 x 16kB) ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xF0200000 - 0xF0203FFF ---->
                                    STRTADR         => '0xF0200000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTICarina_DF', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xF0204000 - 0xF0207FFF---->
                                    STRTADR         => '0xF0204000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTICarina_DF', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xF0208000 - 0xF020BFFF ---->
                                    STRTADR         => '0xF0208000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTICarina_DF', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xF020C000 - 0xF0210000 ---->
                                    STRTADR         => '0xF020C000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTICarina_DF', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_TI_GLADIATOR =>
                                # <---- CONFIGURATION OF TI GLADIATOR: ---->
                                # <---- Total DFlash size: 64kB (4 x 16k), 8kB erasable (4 x 16kB) ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xF0200000 - 0xF0203FFF ---->
                                    STRTADR         => '0xF0200000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTIGladiator_DF', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xF0204000 - 0xF0207FFF---->
                                    STRTADR         => '0xF0204000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTIGladiator_DF', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xF0208000 - 0xF020BFFF ---->
                                    STRTADR         => '0xF0208000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTIGladiator_DF', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xF020C000 - 0xF0210000 ---->
                                    STRTADR         => '0xF020C000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTIGladiator_DF', # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_TI_CORONA_ON_GLADIATOR =>
        						# <---- CONFIGURATION OF TI CORONA on GLADIATOR: ---->
                    		    # <---- Total DFlash size: 16kB (4 x 4k), 8kB erasable (4 x 4kB) ---->
                    		    # <---- ------------------------------------------------------------- ---->
        [
	                    		{
	                    		    # <---- Sector 0: 0xF0200000 - 0xF0200FFF ---->
		                        	STRTADR         => '0xF0200000', # Start adr. of Sector x in DFLASH
		                        	PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
	                                LOG_SEC_SIZE_BYTE => 4096,      # Sector size of DFLASH (in byte)
		                        	NUM_PAGES       => 512,         # Number of Pages in DFLASH
		                        	ERASE_PATTERN   => 0xFF,   		 # Erase pattern of DFLASH
		                        	INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
		                        	ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
		                        	SEC_KEY			=> 'FlsTICoronaOnGladiator_DF', # Sector key for config push
		                        	DEV_TYPE		=> 'RBA_FLSTI_DFLASH',	# Device type
	                        		DEV_ID			=> 'FLS_TI_DFLASH',		# Device ID for the deactivation interface
	                        		CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
	                    		},
	                    		{
	                    		    # <---- Sector 1: 0xF0204000 - 0xF0204FFF---->
		                        	STRTADR         => '0xF0204000', # Start adr. of Sector x in DFLASH
		                        	PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
	                                LOG_SEC_SIZE_BYTE => 4096,      # Sector size of DFLASH (in byte)
		                        	NUM_PAGES       => 512,         # Number of Pages in DFLASH
		                        	ERASE_PATTERN   => 0xFF,   		 # Erase pattern of DFLASH
		                        	INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
		                        	ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
		                        	SEC_KEY			=> 'FlsTICoronaOnGladiator_DF', # Sector key for config push
		                        	DEV_TYPE		=> 'RBA_FLSTI_DFLASH',	# Device type
	                        		DEV_ID			=> 'FLS_TI_DFLASH',		# Device ID for the deactivation interface
	                        		CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
	                    		},
	                    		{
	                    		    # <---- Sector 2: 0xF0208000 - 0xF0208FFF ---->
		                        	STRTADR         => '0xF0208000', # Start adr. of Sector x in DFLASH
		                        	PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
	                                LOG_SEC_SIZE_BYTE => 4096,      # Sector size of DFLASH (in byte)
		                        	NUM_PAGES       => 512,         # Number of Pages in DFLASH
		                        	ERASE_PATTERN   => 0xFF,   		 # Erase pattern of DFLASH
		                        	INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
		                        	ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
		                        	SEC_KEY			=> 'FlsTICoronaOnGladiator_DF', # Sector key for config push
		                        	DEV_TYPE		=> 'RBA_FLSTI_DFLASH',	# Device type
	                        		DEV_ID			=> 'FLS_TI_DFLASH',		# Device ID for the deactivation interface
	                        		CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
	                    		},
	                    		{
	                    		    # <---- Sector 3: 0xF020C000 - 0xF020CFFF ---->
		                        	STRTADR         => '0xF020C000', # Start adr. of Sector x in DFLASH
		                        	PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
	                                LOG_SEC_SIZE_BYTE => 4096,      # Sector size of DFLASH (in byte)
		                        	NUM_PAGES       => 512,         # Number of Pages in DFLASH
		                        	ERASE_PATTERN   => 0xFF,   		 # Erase pattern of DFLASH
		                        	INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
		                        	ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
		                        	SEC_KEY			=> 'FlsTICoronaOnGladiator_DF', # Sector key for config push
		                        	DEV_TYPE		=> 'RBA_FLSTI_DFLASH',	# Device type
	                        		DEV_ID			=> 'FLS_TI_DFLASH',		# Device ID for the deactivation interface
	                        		CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
	                    		}
	    ],
        MCU_RB_TI_CORONA =>
                                # <---- CONFIGURATION OF TI CORONA: ---->
                                # <---- Total DFlash size: 16kB (4 x 4k), 4kB erasable ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xF0200000 - 0xF0000FFF ---->
                                    STRTADR         => '0xF0200000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 4096,       # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 512,          # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTICorona_DF',    # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xF0201000 - 0xF0201FFF---->
                                    STRTADR         => '0xF0201000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 4096,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 512,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
									ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTICorona_DF',    # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xF0202000 - 0xF0202FFF ---->
                                    STRTADR         => '0xF0202000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 4096,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 512,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
									ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTICorona_DF',    # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xF0203000 - 0xF0203FFF ---->
                                    STRTADR         => '0xF0203000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 4096,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 512,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
									ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTICorona_DF',    # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
		MCU_RB_TI_CAPELLA =>
                                # <---- CONFIGURATION OF TI CAPELLA: ---->
                                # <---- Total DFlash size: 64kB (4 x 16k), 8kB erasable (4 x 16kB) ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xF0200000 - 0xF0203FFF ---->
                                    STRTADR         => '0xF0200000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTICapella_DF',   # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xF0204000 - 0xF0207FFF---->
                                    STRTADR         => '0xF0204000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTICapella_DF',   # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xF0208000 - 0xF020BFFF ---->
                                    STRTADR         => '0xF0208000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTICapella_DF',   # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xF020C000 - 0xF0210000 ---->
                                    STRTADR         => '0xF020C000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH (with ECC deactivated)
                                    SEC_KEY         => 'FlsTICapella_DF',   # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSTI_DFLASH',  # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        # FREESCALE
        MCU_RB_MPC56XX_LPD =>
                                # <---- CONFIGURATION OF FREESCALE MPC56XX LEOPARD ---->
                                # <---- Total DFlash size: 96kB (2 x 48k), 16kB erasable ---->
                                # <---- ATTENTION: This should be freely configurable in future ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00004000 - 0x0000FFFF ---->
                                    STRTADR         => '0x4000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 49152,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 6144,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsMPC56XXLPD_DF',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSMPC56XX_LPD_DFLASH', # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0x00010000 - 0x0001BFFF ---->
                                    STRTADR         => '0x10000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 49152,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 6144,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsMPC56XXLPD_DF',          # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSMPC56XX_LPD_DFLASH', # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        # STMICROELECTRONICS
        MCU_RB_SPC56XL_70XX =>
                                # <---- CONFIGURATION OF STMICROELECTRONICS SPC56XL 70XX ---->
                                # <---- Total DFlash size: 96kB (2 x 48k), 16kB erasable ---->
                                # <---- ATTENTION: This should be freely configurable in future ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00004000 - 0x0000FFFF ---->
                                    STRTADR         => '0x4000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 49152,      # Sector size of DFLASH (in byte)
									PHY_SEC_SIZE_BYTE => 16384,       # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 6144,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsSPC56XL70XX_DF',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSSPC56XL_70XX_DFLASH', # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0x00010000 - 0x0001BFFF ---->
                                    STRTADR         => '0x10000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 49152,      # Sector size of DFLASH (in byte)
									PHY_SEC_SIZE_BYTE => 16384,      # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 6144,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsSPC56XL70XX_DF',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSSPC56XL_70XX_DFLASH', # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_MPC56XX_KOMODO =>
                                # <---- CONFIGURATION OF FREESCALE MPC56XX KOMODO ---->
                                # <---- Total DFlash size: 64kB (4 x 16k), 16kB erasable ---->
                                # <---- ATTENTION: This should be freely configurable in future ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00800000 - 0x00803FFF ---->
                                    STRTADR         => '0x800000', 	 # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsMPC56XXKOMODO_DF',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSMPC56XX_KOMODO_DFLASH', # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0x00804000 - 0x00807FFF ---->
                                    STRTADR         => '0x804000', 	 # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsMPC56XXKOMODO_DF',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSMPC56XX_KOMODO_DFLASH', # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0x00808000 - 0x0080BFFF ---->
                                    STRTADR         => '0x808000', 	 # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsMPC56XXKOMODO_DF',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSMPC56XX_KOMODO_DFLASH', # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0x0080C000 - 0x0080FFFF ---->
                                    STRTADR         => '0x80C000', 	 # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsMPC56XXKOMODO_DF',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSMPC56XX_KOMODO_DFLASH', # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
		MCU_RB_MPC56XX_BOLERO =>
                                # <---- CONFIGURATION OF FREESCALE MPC56XX BOLERO ---->
                                # <---- Total DFlash size: 64kB (4 x 16k), 16kB erasable ---->
                                # <---- ATTENTION: This should be freely configurable in future ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00800000 - 0x00803FFF ---->
                                    STRTADR         => '0x800000', 	 # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsMPC56XXBOLERO_DF',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSMPC56XX_BOLERO_DFLASH', # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0x00804000 - 0x00807FFF ---->
                                    STRTADR         => '0x804000', 	 # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsMPC56XXBOLERO_DF',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSMPC56XX_BOLERO_DFLASH', # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0x00808000 - 0x0080BFFF ---->
                                    STRTADR         => '0x808000', 	 # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsMPC56XXBOLERO_DF',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSMPC56XX_BOLERO_DFLASH', # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0x0080C000 - 0x0080FFFF ---->
                                    STRTADR         => '0x80C000', 	 # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsMPC56XXBOLERO_DF',  # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSMPC56XX_BOLERO_DFLASH', # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        # RENESAS
        MCU_RB_V850FX4_512K =>  # (Fx4_32K DFlash)
                                # <---- CONFIGURATION OF RENESAS V850 Fx4 ---->
                                # <---- Total DFlash size: 32kB (2 x 16k), 2kB erasable ---->
                                # <---- ATTENTION: This should be freely configurable in future ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x02000000 - 0x02003FFF ---->
                                    STRTADR         => '0x02000000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 2048,       # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 5000,       	 # Erase cycles of DFLASH (15 years)
                                    SEC_KEY         => 'FlsV850FX4_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850FX4_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0x02004000 - 0x02007FFF ---->
                                    STRTADR         => '0x02004000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 2048,       # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 5000,       	 # Erase cycles of DFLASH (15 years)
                                    SEC_KEY         => 'FlsV850FX4_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850FX4_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_V850FX4_768K =>  # (Fx4_32K DFlash)
                                # <---- CONFIGURATION OF RENESAS V850 Fx4 ---->
                                # <---- Total DFlash size: 32kB (2 x 16k), 2kB erasable ---->
                                # <---- ATTENTION: This should be freely configurable in future ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x02000000 - 0x02003FFF ---->
                                    STRTADR         => '0x02000000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 2048,       # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 5000,       	 # Erase cycles of DFLASH (15 years)
                                    SEC_KEY         => 'FlsV850FX4_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850FX4_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0x02004000 - 0x02007FFF ---->
                                    STRTADR         => '0x02004000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 2048,       # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 5000,       	 # Erase cycles of DFLASH (15 years)
                                    SEC_KEY         => 'FlsV850FX4_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850FX4_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_V850FX4_1M 	=>  # (Fx4_32K DFlash)
                                # <---- CONFIGURATION OF RENESAS V850 Fx4 ---->
                                # <---- Total DFlash size: 32kB (2 x 16k), 2kB erasable ---->
                                # <---- ATTENTION: This should be freely configurable in future ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x02000000 - 0x02003FFF ---->
                                    STRTADR         => '0x02000000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 2048,       # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 5000,       	 # Erase cycles of DFLASH (15 years)
                                    SEC_KEY         => 'FlsV850FX4_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850FX4_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0x02004000 - 0x02007FFF ---->
                                    STRTADR         => '0x02004000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 16384,      # Sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 2048,       # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 5000,       	 # Erase cycles of DFLASH (15 years)
                                    SEC_KEY         => 'FlsV850FX4_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850FX4_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_V850FX4_1_5M =>  # (Fx4_64K DFlash)
                                # <---- CONFIGURATION OF RENESAS V850 Fx4 ---->
                                # <---- Total DFlash size: 64kB (2 x 32k), 2kB erasable ---->
                                # <---- ATTENTION: This should be freely configurable in future ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x02000000 - 0x02007FFF ---->
                                    STRTADR         => '0x02000000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 32768,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 2048,       # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 5000,       	 # Erase cycles of DFLASH (15 years)
                                    SEC_KEY         => 'FlsV850FX4_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850FX4_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0x02008000 - 0x0200FFFF ---->
                                    STRTADR         => '0x02008000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 32768,      # Sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 2048,       # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 5000,       	 # Erase cycles of DFLASH (15 years)
                                    SEC_KEY         => 'FlsV850FX4_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850FX4_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_V850R1X_256K =>  # <---- CONFIGURATION OF RENESAS V850 R1X ---->
                                # <---- Total DFlash size: 16kB (4 x 4k), 64 Byte erasable ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF204000 - 0xFF204FFF ---->
                                    STRTADR         => '0xFF204000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 4096,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 1024,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF205000 - 0xFF205FFF ---->
                                    STRTADR         => '0xFF205000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 4096,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 1024,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF206000 - 0xFF206FFF ---->
                                    STRTADR         => '0xFF206000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 4096,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 1024,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF207000 - 0xFF207FFF ---->
                                    STRTADR         => '0xFF207000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 4096,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 1024,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_V850R1X_256K_REDUCED =>
                                # <---- CONFIGURATION OF RENESAS V850 R1X reduced by Crash data size ---->
                                # <---- Total DFlash size: 16kB (4 x 3,5k + 2k Crash data), 64 Byte erasable ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF204000 - 0xFF204DFF ---->
                                    STRTADR         => '0xFF204000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 3584,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 896,          # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF204E00 - 0xFF205BFF ---->
                                    STRTADR         => '0xFF204E00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 3584,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 896,          # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF205C00 - 0xFF2069FF ---->
                                    STRTADR         => '0xFF205C00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 3584,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 896,          # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF206A00 - 0xFF2077FF ---->
                                    STRTADR         => '0xFF206A00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 3584,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 896,          # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_V850R1X_512K =>  # <---- CONFIGURATION OF RENESAS V850 R1X ---->
                                # <---- Total DFlash size: 32kB (4 x 8k), 64 Byte erasable ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF200000 - 0xFF201FFF ---->
                                    STRTADR         => '0xFF200000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 8192,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF202000 - 0xFF203FFF ---->
                                    STRTADR         => '0xFF202000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 8192,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF204000 - 0xFF205FFF ---->
                                    STRTADR         => '0xFF204000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 8192,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF206000 - 0xFF207FFF ---->
                                    STRTADR         => '0xFF206000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 8192,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_V850R1X_512K_REDUCED =>
                                # <---- CONFIGURATION OF RENESAS V850 R1X reduced by Crash data size ---->
                                # <---- Total DFlash size: 32kB (4 x 7,5k + 2k Crash data), 64 Byte erasable ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF200000 - 0xFF201DFF ---->
                                    STRTADR         => '0xFF200000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 7680,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 1920,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF201E00 - 0xFF203BFF ---->
                                    STRTADR         => '0xFF201E00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 7680,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 1920,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF203C00 - 0xFF2059FF ---->
                                    STRTADR         => '0xFF203C00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 7680,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 1920,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF205A00 - 0xFF2077FF ---->
                                    STRTADR         => '0xFF205A00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 7680,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 1920,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_V850R1X_1M =>    # <---- CONFIGURATION OF RENESAS V850 R1X ---->
                                # <---- Total DFlash size: 32kB (4 x 8k), 64 Byte erasable ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF200000 - 0xFF201FFF ---->
                                    STRTADR         => '0xFF200000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 8192,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF202000 - 0xFF203FFF ---->
                                    STRTADR         => '0xFF202000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 8192,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF204000 - 0xFF205FFF ---->
                                    STRTADR         => '0xFF204000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 8192,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF206000 - 0xFF207FFF ---->
                                    STRTADR         => '0xFF206000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 8192,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 2048,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_V850R1X_1M_REDUCED =>
                                # <---- CONFIGURATION OF RENESAS V850 R1X reduced by Crash data size ---->
                                # <---- Total DFlash size: 32kB (4 x 7,5k + 2k Crash data), 64 Byte erasable ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF200000 - 0xFF201DFF ---->
                                    STRTADR         => '0xFF200000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 7680,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 1920,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF201E00 - 0xFF203BFF ---->
                                    STRTADR         => '0xFF201E00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 7680,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 1920,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF203C00 - 0xFF2059FF ---->
                                    STRTADR         => '0xFF203C00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 7680,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 1920,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF205A00 - 0xFF2077FF ---->
                                    STRTADR         => '0xFF205A00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Page size in DFLASH (in byte)
                                    LOG_SEC_SIZE_BYTE => 7680,       # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 1920,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH (undefined)
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH (undefined)
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH (@20 years, 250.000 @3 year)
                                    SEC_KEY         => 'FlsV850R1X_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSV850R1X_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_RH850P1XC_DEV3 =>
                                # <---- CONFIGURATION OF REN CC CUBE DEV 3 Flash ---->
                                # <---- Total DFlash size: 64kB, 64 Byte erasable ---->
                                # <---- (4 x 15,75k + 704 Byte erase counters + 320 Byte BM data) ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF200400 - 0xFF2042FF ---->
                                    STRTADR         => '0xFF200400', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 16128,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 4032,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF204300 - 0xFF2081FF ---->
                                    STRTADR         => '0xFF204300', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 16128,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 4032,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF208200 - 0xFF20C0FF ---->
                                    STRTADR         => '0xFF208200', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 16128,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 4032,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF20C100 - 0xFF20FFFF ---->
                                    STRTADR         => '0xFF20C100', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 16128,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 4032,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_RH850P1XC_DEV3_REDUCED =>
                                # <---- CONFIGURATION OF REN CC CUBE DEV 3 Flash reduced by Crash data size ---->
                                # <---- Total DFlash size: 64kB, 64 Byte erasable ---->
                                # <---- (4 x 14,75k + 704 Byte erase counters + 320 Byte BM data + 4k Crash data) ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF201400 - 0xFF204EFF ---->
                                    STRTADR         => '0xFF201400', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 15104,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 3776,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF204F00 - 0xFF2089FF ---->
                                    STRTADR         => '0xFF204F00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 15104,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 3776,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF208A00 - 0xFF20C4FF ---->
                                    STRTADR         => '0xFF208A00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 15104,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 3776,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF20C500 - 0xFF20FFFF ---->
                                    STRTADR         => '0xFF20C500', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 15104,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 3776,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_RH850P1XC_DEV4 =>
                                # <---- CONFIGURATION OF REN CC CUBE DEV 4 Flash ---->
                                # <---- Total DFlash size: 128kB, 64 Byte erasable ---->
                                # <---- (4 x 31,75k + 704 Byte erase counters + 320 Byte BM data) ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF200400 - 0xFF2082FF ---->
                                    STRTADR         => '0xFF200400', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 32512,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 8128,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF208300 - 0xFF2101FF ---->
                                    STRTADR         => '0xFF208300', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 32512,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 8128,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF210200 - 0xFF2180FF ---->
                                    STRTADR         => '0xFF210200', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 32512,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 8128,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF218100 - 0xFF21FFFF ---->
                                    STRTADR         => '0xFF218100', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 32512,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 8128,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_RH850P1XC_DEV4_REDUCED =>
                                # <---- CONFIGURATION OF REN CC CUBE DEV 4 Flash reduced by Crash data size ---->
                                # <---- Total DFlash size: 128kB, 64 Byte erasable ---->
                                # <---- (4 x 30,75k + 704 Byte erase counters + 320 Byte BM data + 4k Crash data) ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF201400 - 0xFF208EFF ---->
                                    STRTADR         => '0xFF201400', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 31488,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 7872,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF208F00 - 0xFF2109FF ---->
                                    STRTADR         => '0xFF208F00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 31488,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 7872,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF210A00 - 0xFF2184FF ---->
                                    STRTADR         => '0xFF210A00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 31488,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 7872,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF218500 - 0xFF21FFFF ---->
                                    STRTADR         => '0xFF218500', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 31488,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 7872,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_RH850P1XC_DEV5 =>
                                # <---- CONFIGURATION OF REN CC CUBE DEV 5 Flash ---->
                                # <---- Total DFlash size: 192kB, 64 Byte erasable ---->
                                # <---- (8 x 23,875k + 704 Byte erase counters + 320 Byte BM data) ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF200400 - 0xFF20637F ---->
                                    STRTADR         => '0xFF200400', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 24448,      # Logical sector size of DFLASH (in byte)
									PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 6112,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF206380 - 0xFF20C2FF ---->
                                    STRTADR         => '0xFF206380', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 24448,      # Logical sector size of DFLASH (in byte)
									PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 6112,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF20C300 - 0xFF21227F ---->
                                    STRTADR         => '0xFF20C300', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 24448,      # Logical sector size of DFLASH (in byte)
									PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 6112,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF212280 - 0xFF2181FF ---->
                                    STRTADR         => '0xFF212280', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 24448,      # Logical sector size of DFLASH (in byte)
									PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 6112,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 4: 0xFF218200 - 0xFF21E17F ---->
                                    STRTADR         => '0xFF218200', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 24448,      # Logical sector size of DFLASH (in byte)
									PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 6112,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 5: 0xFF21E180 - 0xFF2240FF ---->
                                    STRTADR         => '0xFF21E180', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 24448,      # Logical sector size of DFLASH (in byte)
									PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 6112,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 6: 0xFF224100 - 0xFF22A07F ---->
                                    STRTADR         => '0xFF224100', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 24448,      # Logical sector size of DFLASH (in byte)
									PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 6112,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 7: 0xFF22A080 - 0xFF22FFFF ---->
                                    STRTADR         => '0xFF22A080', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 24448,      # Logical sector size of DFLASH (in byte)
									PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 6112,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_RH850P1XC_DEV5_REDUCED =>
                                # <---- CONFIGURATION OF REN CC CUBE DEV 5 Flash reduced by Crash data size ---->
                                # <---- Total DFlash size: 192kB, 64 Byte erasable ---->
                                # <---- (8 x 23,375k + 704 Byte erase counters + 320 Byte BM data + 4k Crash data) ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0xFF201400 - 0xFF20717F ---->
                                    STRTADR         => '0xFF201400', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 23936,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 5984,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0xFF207180 - 0xFF20CEFF ---->
                                    STRTADR         => '0xFF207180', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 23936,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 5984,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0xFF20CF00 - 0xFF212C7F ---->
                                    STRTADR         => '0xFF20CF00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 23936,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 5984,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0xFF212C80 - 0xFF2189FF ---->
                                    STRTADR         => '0xFF212C80', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 23936,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 5984,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 4: 0xFF218A00 - 0xFF21E77F ---->
                                    STRTADR         => '0xFF218A00', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 23936,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 5984,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 5: 0xFF21E780 - 0xFF2244FF ---->
                                    STRTADR         => '0xFF21E780', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 23936,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 5984,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 6: 0xFF224500 - 0xFF22A27F ---->
                                    STRTADR         => '0xFF224500', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 23936,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 5984,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 7: 0xFF22A280 - 0xFF22FFFF ---->
                                    STRTADR         => '0xFF22A280', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 4,            # Hint: Minimum page size for indirect mode
                                    LOG_SEC_SIZE_BYTE => 23936,      # Logical sector size of DFLASH (in byte)
                                    PHY_SEC_SIZE_BYTE => 64,         # Physical sector size in DFlash (in byte)
                                    NUM_PAGES       => 5984,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0x15,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x0A,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 125000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsRH850P1XC_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSRH850P1XC_DFLASH0',    # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        # MISC
        MCU_RB_EXT_SPN_QSPIFLASH =>
                                # <---- CONFIGURATION OF External Quad SPI Flash ---->
                                # <---- Total DFlash size: 128kB (2 x 64k), 4kB/64kb erasable ---->
                                # <---- ATTENTION: This should be freely configurable in future ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00040000 - 0x0004FFFF ---->
                                    STRTADR         => '0x00040000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 16,           # Hint: 1 Byte prog is possible / Burst is 512 Byte
                                    LOG_SEC_SIZE_BYTE => 65536,      # Logical sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsSqf_DF',                 # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSSPN_DFEEPROM',       # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0x00050000 - 0x0005FFFF ---->
                                    STRTADR         => '0x00050000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 16,           # Hint: 1 Byte prog is possible / Burst is 512 Byte
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsSqf_DF',                 # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSSPN_DFEEPROM',       # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        # MISC
        MCU_RB_EXT_SPN_QSPIFLASH_EXTENDED =>
                                # <---- CONFIGURATION OF External Quad SPI Flash - Extended ---->
                                # <---- Total DFlash size: 256kB (4 x 64k), 4kB/64kb erasable ---->
                                # <---- ATTENTION: This should be freely configurable in future ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x00040000 - 0x0004FFFF ---->
                                    STRTADR         => '0x00040000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 16,           # Hint: 1 Byte prog is possible / Burst is 512 Byte
                                    LOG_SEC_SIZE_BYTE => 65536,      # Logical sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsSqf_DF',                 # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSSPN_DFEEPROM',       # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0x00050000 - 0x0005FFFF ---->
                                    STRTADR         => '0x00050000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 16,           # Hint: 1 Byte prog is possible / Burst is 512 Byte
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsSqf_DF',                 # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSSPN_DFEEPROM',       # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 2: 0x00060000 - 0x0006FFFF ---->
                                    STRTADR         => '0x00060000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 16,           # Hint: 1 Byte prog is possible / Burst is 512 Byte
                                    LOG_SEC_SIZE_BYTE => 65536,      # Logical sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsSqf_DF',                 # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSSPN_DFEEPROM',       # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 3: 0x00070000 - 0x0007FFFF ---->
                                    STRTADR         => '0x00070000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 16,           # Hint: 1 Byte prog is possible / Burst is 512 Byte
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 4096,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsSqf_DF',                 # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSSPN_DFEEPROM',       # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        MCU_RB_STV0991 =>
                                # <---- CONFIGURATION OF STV0991 QSPI Flash ---->
                                # <---- Total DFlash size: 128kB (2 x 64k), 4kB/64kb erasable ---->
                                # <---- ------------------------------------------------------------- ---->
        [
                                {
                                    # <---- Sector 0: 0x40030000 - 0x4003FFFF ---->
                                    STRTADR         => '0x40030000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size for direct mode (can be varied)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Logical sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsSTV0991_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSSTV0991_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                },
                                {
                                    # <---- Sector 1: 0x40040000 - 0x4004FFFF ---->
                                    STRTADR         => '0x40040000', # Start adr. of Sector x in DFLASH
                                    PAGE_SIZE_BYTE  => 8,            # Page size for direct mode (can be varied)
                                    LOG_SEC_SIZE_BYTE => 65536,      # Sector size of DFLASH (in byte)
                                    NUM_PAGES       => 8192,         # Number of Pages in DFLASH
                                    ERASE_PATTERN   => 0xFF,         # Erase pattern of DFLASH
                                    INV_PATTERN     => 0x00,         # Invalidate pattern of DFLASH
                                    ERASE_CYCLES    => 100000,       # Erase cycles of DFLASH
                                    SEC_KEY         => 'FlsSTV0991_DF',             # Sector key for config push
                                    DEV_TYPE        => 'RBA_FLSSTV0991_DFLASH',     # Device type
                                    CACHE_INIT      => '0xCAFEAFFE', # INIT-Pattern for cache initialization must not be inside address range
                                    CACHE_TMP_INV   => '0xAFFECAFE'  # Invalidation-Pattern for cache must not be inside address range
                                }
        ],
        FEE_DEFAULT_SETTINGS => {}
    );

    return (@{$SuppMachType_h{$controller}});
}


#----------------------------------------------------------------------------------------------------------------------
# GetVersionInformation
# Function returns the version information. This information is visible e.g. in the file fee_cfg.h
#
# Parameters:
# none
#
# Return:
# translation Hash
#----------------------------------------------------------------------------------------------------------------------
sub GetVersionInformation
{
    return ( (
                FEE_VENDOR_ID           => '6',
                FEE_MODULE_ID           => '21',

                FEE_AR_RELEASE_MAJOR_VERSION    => '4',
                FEE_AR_RELEASE_MINOR_VERSION    => '0',
                FEE_AR_RELEASE_REVISION_VERSION => '2',

                FEE_SW_MAJOR_VERSION    => '6',
                FEE_SW_MINOR_VERSION    => '0',
                FEE_SW_PATCH_VERSION    => '1',

                FEE_INSTANCE_ID         => '0',
    ) );
}


#----------------------------------------------------------------------------------------------------------------------
# GetPublishedInformation
# Function returns the published information. This information is visible e.g. in the file fee_cfg.h
#
# Parameters:
# none
#
# Return:
# translation Hash
#----------------------------------------------------------------------------------------------------------------------
sub GetPublishedInformation
{
    return ( (
                FEE_BLOCK_OVERHEAD          => '14',    # FEE117_Conf
                FEE_MAXIMUM_BLOCKING_TIME   => '5',     # FEE070_Conf
                FEE_PAGE_OVERHEAD           => '0'      # FEE118_Conf
    ) );
}


#----------------------------------------------------------------------------------------------------------------------
# GetFeeGeneralTranslationHash
# Function returns a hash with the configuration tag of "FeeGeneral" to placeholder, used in all templates. This table
# can also contain translations for e.g. for the Airbag project
#
# Parameters:
# none
#
# Return:
# translation Hash
#----------------------------------------------------------------------------------------------------------------------
sub GetFeeGeneralTranslationHash
{
    return ( (
                FeeDevErrorDetect                   => 'FEE_DEV_ERROR_DETECT',                  # FEE111_Conf
                FeeIndex                            => 'FEE_FEEINDEX',                          # FEE152_Conf
                FeeNvmJobEndNotification            => 'FEE_NVM_JOB_END_NOTIFICATION',          # FEE112_Conf
                FeeNvmJobErrorNotification          => 'FEE_NVM_JOB_ERROR_NOTIFICATION',        # FEE113_Conf
                FeePollingMode                      => 'FEE_POLLING_MODE',                      # FEE114_Conf
                FeeSetModeSupported                 => 'FEE_SET_MODE_SUPPORTED',                # FEE119_Conf
                FeeVersionInfoApi                   => 'FEE_VERSION_INFO_API',                  # FEE115_Conf
                FeeVirtualPageSize                  => 'FEE_VIRTUAL_PAGE_SIZE',                 # FEE116_Conf
                FeeRbMachineType                    => 'FEE_RB_MACHINE_TYPE',                   # Machine Type
                FeeRbReadForce                      => 'FEE_RB_READ_FORCE',                     # Forced Read
                FeeRbMaintainRedundantBlocks        => 'FEE_RB_MAINTAIN',                       # Maintain redundant blocks
                FeeRbAddonsCCAS                     => 'FEE_RB_ADDONS_CCAS',                    # CC-AS Add Ons
                FeeRbActSurvivalEval                => 'FEE_RB_ACT_SURVIVAL_EVAL',              # Block specific "afterburner"
                FeeRbActUnknownBlockReorg           => 'FEE_RB_ACT_UNKNOWN_BLOCK_REORG',        # General "afterburner"
                FeeRbActUnknownBlockReorgCacheSize  => 'FEE_RB_ACT_UNKNOWN_BLOCK_CACHE_SIZE',   # Cache size for optimised general "afterburner"
                FeeRbActSafetyChecks                => 'FEE_RB_ACT_SAFETY_CHECKS',              # Safety checks
                FeeRbActEraseSuspension             => 'FEE_RB_ACT_ERASE_SUSPENSION'    	    # Erase suspension for Ti Devices
    ) );
}


#----------------------------------------------------------------------------------------------------------------------
# Function returns a string, containing the flash raw template for the report file (xml part)
#
# Parameters:
# none
#
# Return:
# template xml string
#----------------------------------------------------------------------------------------------------------------------
sub GetFeeFlashSectorXMLTemplate
{
    return (
"
        <FEE_FLASH_SECTOR>
            <STRTADR><\/STRTADR\/></STRTADR>
            <PAGE_SIZE_BYTE><\/PAGE_SIZE_BYTE\/></PAGE_SIZE_BYTE>
            <SEC_SIZE_BYTE><\/LOG_SEC_SIZE_BYTE\/></SEC_SIZE_BYTE>
            <NUM_PAGES><\/NUM_PAGES\/></NUM_PAGES>
            <ERASE_PATTERN><\/ERASE_PATTERN\/></ERASE_PATTERN>
            <INV_PATTERN><\/INV_PATTERN\/></INV_PATTERN>
            <ERASE_CYCLES><\/ERASE_CYCLES\/></ERASE_CYCLES>
        </FEE_FLASH_SECTOR>"
    )
}


#----------------------------------------------------------------------------------------------------------------------
# Function returns a string, containing the raw template for the report file (xml part)
#
# Parameters:
# none
#
# Return:
# template xml string
#----------------------------------------------------------------------------------------------------------------------
sub GetFeeBlockDescriptorXMLTemplate
{
    return (
"
        <FEE_BLOCK_PROP>
            <!-- Specified by Autosar -->
            <FEE_BLOCK_SHORT_NAME></FEEBLOCKDESCRIPTOR__KEY/></FEE_BLOCK_SHORT_NAME>
            <FEE_BLOCK_SIZE></FEE_BLOCK_SIZE/></FEE_BLOCK_SIZE>
            <FEE_IMMEDIATE_DATA></FEE_IMMEDIATE_DATA/></FEE_IMMEDIATE_DATA>
            <FEE_NUMBER_OF_WRITE_CYCLES></FEE_NUMBER_OF_WRITE_CYCLES/></FEE_NUMBER_OF_WRITE_CYCLES>
            <!-- Bosch AddOns -->
            <FEE_RB_PERSISTENT_ID></FEE_RB_PERSISTENT_ID/></FEE_RB_PERSISTENT_ID>
            <FEE_RB_CALLBACK_END></FEE_RB_CALLBACK_END/></FEE_RB_CALLBACK_END>
            <FEE_RB_CALLBACK_ERROR></FEE_RB_CALLBACK_ERROR/></FEE_RB_CALLBACK_ERROR>
            <FEE_RB_DATAFILTERTYPE></FEE_RB_DATAFILTERTYPE/></FEE_RB_DATAFILTERTYPE>
            <FEE_RB_DEVICE_INDEX></FEE_RB_DEVICE_INDEX/></FEE_RB_DEVICE_INDEX>
            <FEE_RB_NO_FALLBACK></FEE_RB_NO_FALLBACK/></FEE_RB_NO_FALLBACK>
            <FEE_RB_ORIGIN></FEE_RB_ORIGIN/></FEE_RB_ORIGIN>
            <FEE_RB_SEC_LEVEL></FEE_RB_SEC_LEVEL/></FEE_RB_SEC_LEVEL>
            <FEE_RB_SURVIVAL></FEE_RB_SURVIVAL/></FEE_RB_SURVIVAL>
            <FEE_RB_ROBUSTNESS></FEE_RB_ROBUSTNESS/></FEE_RB_ROBUSTNESS>
            <FEE_RB_STATUS_FLAGS></FEE_RB_STATUS_FLAGS/></FEE_RB_STATUS_FLAGS>
        </FEE_BLOCK_PROP>"
    )
}


#----------------------------------------------------------------------------------------------------------------------
# Function returns a string, containing the raw template for the txt report file
#
# Parameters:
# none
#
# Return:
# template string
#----------------------------------------------------------------------------------------------------------------------
sub GetFeeBlockDescriptorTemplate
{
    return (
"
 ***********************************************************************************************************************
 * Blockname:   </FEEBLOCKDESCRIPTOR__KEY/>
 *
 * FeeBlockNumber (FEE150_Conf):         - [not configurable, auto-generated by Fee]
 * FeeBlockSize (FEE148_Conf):           </FEE_BLOCK_SIZE/>
 * FeeImmediateData (FEE151_Conf):       </FEE_IMMEDIATE_DATA/>
 * FeeNumberOfWriteCycles (FEE110_Conf): </FEE_NUMBER_OF_WRITE_CYCLES/> [optional]
 * FeeRbDeviceIndex (Bosch AddOn):       </FEE_RB_DEVICE_INDEX/>
 * FeeRbNoFallback (Bosch AddOn):        </FEE_RB_NO_FALLBACK/>
 * FeeRbBlockPersistentID (Bosch AddOn): </FEE_RB_PERSISTENT_ID/>
 * FeeRbCallbackEnd (Bosch AddOn):       </FEE_RB_CALLBACK_END/>
 * FeeRbCallbackError (Bosch AddOn):     </FEE_RB_CALLBACK_ERROR/>
 * FeeRbDataFilterType (Bosch AddOn):    </FEE_RB_DATAFILTERTYPE/>
 * FeeRbOrigin (Bosch AddOn):            </FEE_RB_ORIGIN/>
 * FeeRbSecLevel (Bosch AddOn):          </FEE_RB_SEC_LEVEL/>
 * FeeRbSurvival (Bosch AddOn):          </FEE_RB_SURVIVAL/>
 * FeeRbRobustness (Bosch AddOn):        </FEE_RB_ROBUSTNESS/>
 * FeeRbStatusFlags (Bosch AddOn):       </FEE_RB_STATUS_FLAGS/>
 *
 ***********************************************************************************************************************"

    )
}


#----------------------------------------------------------------------------------------------------------------------
# GetFeeBlockDescriptorTranslationHash
# Function returns a hash with the configuration tag of "FeeBlockDescriptor" to placeholder, used in all templates
#
# Parameters:
# none
#
# Return:
# translation Hash
#----------------------------------------------------------------------------------------------------------------------
sub GetFeeBlockDescriptorTranslationHash
{
    return ( (
                ShortName               => 'FEEBLOCKDESCRIPTOR__KEY',   # RB internal requirement
                FileRef                 => 'FILEREF',                   # RB internal requirement
                Module                  => 'MODULE',                    # RB internal requirement
                FeeBlockNumber          => '-',                         # FEE150_Conf
                FeeBlockSize            => 'FEE_BLOCK_SIZE',            # FEE148_Conf
                FeeImmediateData        => 'FEE_IMMEDIATE_DATA',        # FEE151_Conf
                FeeNumberOfWriteCycles  => 'FEE_NUMBER_OF_WRITE_CYCLES',# FEE110_Conf
                FeeRbBlockPersistentId  => 'FEE_RB_PERSISTENT_ID',      # RB internal requirement
                FeeRbCallbackEnd        => 'FEE_RB_CALLBACK_END',       # RB internal requirement
                FeeRbCallbackError      => 'FEE_RB_CALLBACK_ERROR',     # RB internal requirement
                FeeRbDataFilterType     => 'FEE_RB_DATAFILTERTYPE',     # RB internal requirement
                FeeRbDeviceIndex        => 'FEE_RB_DEVICE_INDEX',       # RB internal requirement
                FeeRbNoFallback         => 'FEE_RB_NO_FALLBACK',        # RB internal requirement
                FeeRbOrigin             => 'FEE_RB_ORIGIN',             # RB internal requirement
                FeeRbSecLevel           => 'FEE_RB_SEC_LEVEL',          # RB internal requirement
                FeeRbSurvival           => 'FEE_RB_SURVIVAL',           # RB internal requirement
                FeeRbRobustness         => 'FEE_RB_ROBUSTNESS',         # RB internal requirement
                FeeRbStatusFlags        => 'FEE_RB_STATUS_FLAGS'        # RB internal requirement
    ) );
}


#----------------------------------------------------------------------------------------------------------------------
# GetFeeBlkDefaultValHash
# Function returns a hash with the default values for each configuration item for Fee blocks
#
# Parameters:
# none
#
# Return:
# translation Hash
#----------------------------------------------------------------------------------------------------------------------
sub GetFeeBlkDefaultValHash
{
    return ( (
                ShortName               => "BlockUnknown",
                #FeeBlockNumber             => '-',         # FEE150_Conf - no default value possible
                FeeBlockSize            => '0',             # FEE148_Conf
                FeeImmediateData        => 'FALSE',         # FEE151_Conf
                FeeNumberOfWriteCycles  => '0',             # FEE110_Conf
                # RB extensions, not specified in Autosar for Fee
                #FeeRbBlockPersistentId  => '0',            # RB extension for Cubas - no default value possible
                FeeRbCallbackEnd        => 'NULL_PTR',      # RB extension for Cubas
                FeeRbCallbackError      => 'NULL_PTR',      # RB extension for Cubas
                FeeRbDataFilterType     => 'DYNAMIC',       # RB extension for Cubas
                FeeRbDeviceIndex        => '0',             # RB extension for Cubas
                FeeRbOrigin             => 'NVM',           # RB extension for Cubas
                FeeRbSecLevel           => '1',             # RB extension for Cubas
                FeeRbSurvival           => 'FALSE',         # RB extension for Cubas
                FeeRbRobustness         => 'FALSE',         # RB extension for Cubas
                FeeRbStatusFlags        => '0'              # RB extension for Cubas
    ) );
}


#----------------------------------------------------------------------------------------------------------------------
# GetFlsConfig
# Function returns the configuration values for the FLS and some controller specific settings
#
# Parameters:
# none
#
# Return:
# Flash config Hash
#----------------------------------------------------------------------------------------------------------------------
sub GetFlsAndControllerConfig
{
    my %FlsConfig =
    (
        # IFX Device 2
        MCU_RB_IFX_UC1_DEV2_B =>
        {
            FlsKey                  => "FlsIfx_DF_Host",# Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "TRUE",          # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # IFX Device 3 C silicon
        MCU_RB_IFX_UC1_DEV3_C =>
        {
            FlsKey                  => "FlsIfx_DF_Host",# Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "TRUE",          # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # IFX Device 3 D silicon
        MCU_RB_IFX_UC1_DEV3_D =>
        {
            FlsKey                  => "FlsIfx_DF_Host",# Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive  => "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "TRUE",          # Robust programming feature
            FeeNoFallbackPossib     => "FALSE"          # Possibility to configure the NoFallback feature
        },

        # IFX Device 3 for HSM (internal machine type only)
        MCU_RB_IFX_UC1_DEV3_HSM =>
        {
            FlsKey                  => "FlsIfx_DF_HSM", # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "TRUE",          # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # IFX Device 4 B silicon
        MCU_RB_IFX_UC1_DEV4_B =>
        {
            FlsKey                  => "FlsIfx_DF_Host",# Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive  => "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "TRUE",          # Robust programming feature
            FeeNoFallbackPossib     => "FALSE"          # Possibility to configure the NoFallback feature
        },

        # IFX Device 4 for HSM (internal machine type only)
        MCU_RB_IFX_UC1_DEV4_HSM =>
        {
            FlsKey                  => "FlsIfx_DF_HSM", # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "TRUE",          # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # JDP Device 1
        MCU_RB_JDP_UC1_DEV1 =>
        {
            FlsKey                  => "FlsJdp_DF_Host",# Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # JDP Device 2 Cut 2
        MCU_RB_JDP_UC1_DEV2_C2 =>
        {
            FlsKey                  => "FlsJdp_DF_Host",# Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # JDP Device 3 Cut 2
        MCU_RB_JDP_UC1_DEV3_C2 =>
        {
            FlsKey                  => "FlsJdp_DF_Host",# Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # ST Device 3+ - based on JDP Device 3 Cut 2
        MCU_RB_ST_UC1_DEV3PLUS_C1 =>
        {
            FlsKey                  => "FlsJdp_DF_Host",# Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive  => "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib     => "FALSE"          # Possibility to configure the NoFallback feature
        },

        # JDP Device 3 for HSM (internal machine type only)
        MCU_RB_JDP_UC1_DEV3_HSM =>
        {
            FlsKey                  => "FlsJdp_DF_HSM", # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # JDP Device 4 Cut 2
        MCU_RB_JDP_UC1_DEV4_C2 =>
        {
            FlsKey                  => "FlsJdp_DF_Host",# Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # JDP Device 4 for HSM (internal machine type only)
        MCU_RB_JDP_UC1_DEV4_HSM =>
        {
            FlsKey                  => "FlsJdp_DF_HSM", # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # TI Carina
        MCU_RB_TI_CARINA  =>
        {
            FlsKey                  => "FlsTICarina_DF",# Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "TRUE"           # Possibility to configure the NoFallback feature
        },

        # TI Gladiator
        MCU_RB_TI_GLADIATOR =>
        {
            FlsKey                  => "FlsTIGladiator_DF", # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE", 			# Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",			# Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "TRUE"			# Possibility to configure the NoFallback feature
        },

        # TI Capella
        MCU_RB_TI_CAPELLA  =>
        {
            FlsKey                  => "FlsTICapella_DF",   # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "TRUE"           # Possibility to configure the NoFallback feature
        },

        # TI Corona
        MCU_RB_TI_CORONA  =>
        {
            FlsKey                  => "FlsTICorona_DF",# Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "TRUE"           # Possibility to configure the NoFallback feature
        },

        # TI Corona on Gladiator
        MCU_RB_TI_CORONA_ON_GLADIATOR  =>
        {
            FlsKey                  => "FlsTICoronaOnGladiator_DF", # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "TRUE"           # Possibility to configure the NoFallback feature
        },

        # Freescale Leopard Device
        MCU_RB_MPC56XX_LPD =>
        {
            FlsKey                  => "FlsMPC56XXLPD_DF",  # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "FALSE",         # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

		MCU_RB_SPC56XL_70XX =>
        {
            FlsKey                  => "FlsSPC56XL70XX_DF",  # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "FALSE",         # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feauture
        },

        # Freescale Komodo Device
        MCU_RB_MPC56XX_KOMODO =>
        {
            FlsKey                  => "FlsMPC56XXKOMODO_DF",   # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "FALSE",         # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

		# Freescale Bolero Device
        MCU_RB_MPC56XX_BOLERO =>
        {
            FlsKey                  => "FlsMPC56XXBOLERO_DF",  # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "FALSE",			# Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",			# Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"			# Possibility to configure the NoFallback feature
        },
        # RENESAS MCU_RB_V850FX4_512K Device
        MCU_RB_V850FX4_512K =>
        {
            FlsKey                  => "FlsV850FX4_DF", # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_V850FX4_768K Device
        MCU_RB_V850FX4_768K =>
        {
            FlsKey                  => "FlsV850FX4_DF", # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_V850FX4_1M Device
        MCU_RB_V850FX4_1M =>
        {
            FlsKey                  => "FlsV850FX4_DF", # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_V850FX4_1_5M Device
        MCU_RB_V850FX4_1_5M =>
        {
            FlsKey                  => "FlsV850FX4_DF", # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_V850R1X_256K Device
        MCU_RB_V850R1X_256K =>
        {
            FlsKey                  => "FlsV850R1X_DF", # Key for push
            FlsMaxReadFastMode      => 256,	            # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 256,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 0,             	# Only 100탎ec are allowed within any function
            FlsMaxWriteNormalMode   => 0,             	# Only 100탎ec are allowed within any function
            FeeFastModeAlignment    => 16,              # Necessary address alignment to write in FastMode
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "TRUE",          # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_V850R1X_256K_REDUCED Device
        MCU_RB_V850R1X_256K_REDUCED =>
        {
            FlsKey                  => "FlsV850R1X_DF", # Key for push
            FlsMaxReadFastMode      => 256,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 256,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 0,               # Only 100탎ec are allowed within any function
            FlsMaxWriteNormalMode   => 0,               # Only 100탎ec are allowed within any function
            FeeFastModeAlignment    => 16,              # Necessary address alignment to write in FastMode
            FeeFastCacheInitActive  => "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "TRUE",          # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib     => "FALSE"          # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_V850R1X_512K Device
        MCU_RB_V850R1X_512K =>
        {
            FlsKey                  => "FlsV850R1X_DF", # Key for push
            FlsMaxReadFastMode      => 256,            	# Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 256,            	# Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 0,             	# Only 100탎ec are allowed within any function
            FlsMaxWriteNormalMode   => 0,             	# Only 100탎ec are allowed within any function
            FeeFastModeAlignment    => 16,              # Necessary address alignment to write in FastMode
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "TRUE",          # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_V850R1X_512K_REDUCED Device
        MCU_RB_V850R1X_512K_REDUCED =>
        {
            FlsKey                  => "FlsV850R1X_DF", # Key for push
            FlsMaxReadFastMode      => 256,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 256,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 0,               # Only 100탎ec are allowed within any function
            FlsMaxWriteNormalMode   => 0,               # Only 100탎ec are allowed within any function
            FeeFastModeAlignment    => 16,              # Necessary address alignment to write in FastMode
            FeeFastCacheInitActive  => "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "TRUE",          # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib     => "FALSE"          # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_V850R1X_1M Device
        MCU_RB_V850R1X_1M =>
        {
            FlsKey                  => "FlsV850R1X_DF", # Key for push
            FlsMaxReadFastMode      => 256,            	# Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 256,            	# Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 0,             	# Only 100탎ec are allowed within any function
            FlsMaxWriteNormalMode   => 0,             	# Only 100탎ec are allowed within any function
            FeeFastModeAlignment    => 16,              # Necessary address alignment to write in FastMode
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "TRUE",          # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_V850R1X_1M_REDUCED Device
        MCU_RB_V850R1X_1M_REDUCED =>
        {
            FlsKey                  => "FlsV850R1X_DF", # Key for push
            FlsMaxReadFastMode      => 256,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 256,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 0,               # Only 100탎ec are allowed within any function
            FlsMaxWriteNormalMode   => 0,               # Only 100탎ec are allowed within any function
            FeeFastModeAlignment    => 16,              # Necessary address alignment to write in FastMode
            FeeFastCacheInitActive  => "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "TRUE",          # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib     => "FALSE"          # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_RH850P1XC_DEV3
        MCU_RB_RH850P1XC_DEV3 =>
        {
            FlsKey                  => "FlsRH850P1XC_DF",   # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Only 100탎ec are allowed within any function
            FlsMaxWriteNormalMode   => 512,             # Only 100탎ec are allowed within any function
            FeeFastModeAlignment    => 16,              # Necessary address alignment to write in FastMode
            FeeFastCacheInitActive  => "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "TRUE",          # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib     => "TRUE"           # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_RH850P1XC_DEV3_REDUCED
        MCU_RB_RH850P1XC_DEV3_REDUCED =>
        {
            FlsKey                  => "FlsRH850P1XC_DF",   # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Only 100탎ec are allowed within any function
            FlsMaxWriteNormalMode   => 512,             # Only 100탎ec are allowed within any function
            FeeFastModeAlignment    => 16,              # Necessary address alignment to write in FastMode
            FeeFastCacheInitActive  => "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "TRUE",          # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib     => "TRUE"           # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_RH850P1XC_DEV4
        MCU_RB_RH850P1XC_DEV4 =>
        {
            FlsKey                  => "FlsRH850P1XC_DF",   # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Only 100탎ec are allowed within any function
            FlsMaxWriteNormalMode   => 512,             # Only 100탎ec are allowed within any function
            FeeFastModeAlignment    => 16,              # Necessary address alignment to write in FastMode
            FeeFastCacheInitActive  => "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "TRUE",          # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib     => "TRUE"           # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_RH850P1XC_DEV4_REDUCED
        MCU_RB_RH850P1XC_DEV4_REDUCED =>
        {
            FlsKey                  => "FlsRH850P1XC_DF",   # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Only 100탎ec are allowed within any function
            FlsMaxWriteNormalMode   => 512,             # Only 100탎ec are allowed within any function
            FeeFastModeAlignment    => 16,              # Necessary address alignment to write in FastMode
            FeeFastCacheInitActive  => "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "TRUE",          # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib     => "TRUE"           # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_RH850P1XC_DEV5
        MCU_RB_RH850P1XC_DEV5 =>
        {
            FlsKey                  => "FlsRH850P1XC_DF",   # Key for push
            FlsMaxReadFastMode      => 512,            	# Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,            	# Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,            	# Only 100탎ec are allowed within any function
            FlsMaxWriteNormalMode   => 512,            	# Only 100탎ec are allowed within any function
            FeeFastModeAlignment    => 16,              # Necessary address alignment to write in FastMode
            FeeFastCacheInitActive	=> "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "TRUE",          # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "TRUE"           # Possibility to configure the NoFallback feature
        },

        # RENESAS MCU_RB_RH850P1XC_DEV5_REDUCED
        MCU_RB_RH850P1XC_DEV5_REDUCED =>
        {
            FlsKey                  => "FlsRH850P1XC_DF",   # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Only 100탎ec are allowed within any function
            FlsMaxWriteNormalMode   => 512,             # Only 100탎ec are allowed within any function
            FeeFastModeAlignment    => 16,              # Necessary address alignment to write in FastMode
            FeeFastCacheInitActive  => "TRUE",          # Fast cache initialization
            FeeHeaderRecheckActive  => "TRUE",          # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib     => "TRUE"           # Possibility to configure the NoFallback feature
        },

        # Ext. Quad SPI Flash
        MCU_RB_EXT_SPN_QSPIFLASH =>
        {
            FlsKey                  => "FlsSqf_DF",     # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 16,              # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "FALSE",         # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # STV0991 QSPI Flash
        MCU_RB_STV0991 =>
        {
            FlsKey                  => "FlsSTV0991_DF", # Key for push
            FlsMaxReadFastMode      => 512,             # Number of bytes to read in one main function call
            FlsMaxReadNormalMode    => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteFastMode     => 512,             # Number of bytes to read in one main function call
            FlsMaxWriteNormalMode   => 512,             # Number of bytes to read in one main function call
            FeeFastModeAlignment    => 8,               # FastMode is not supported - minimal page size is used
            FeeFastCacheInitActive	=> "FALSE",         # Fast cache initialization
            FeeHeaderRecheckActive  => "FALSE",         # Header Recheck
            FeeRobustProgActive     => "FALSE",         # Robust programming feature
            FeeNoFallbackPossib  	=> "FALSE"          # Possibility to configure the NoFallback feature
        },

        # Default settings
        FEE_DEFAULT_SETTINGS =>
        {
            FlsCancelApi            => "FALSE",             # The Fls_Cancel() interface is not necessary
            FlsCompareApi           => "TRUE",              # The Fls_Compare() interface is necessary by default
            FlsDriverIndex          => 1,                   # The Fls Driver Index is not relevant
            FlsGetJobResultApi      => "TRUE",              # The Fls_GetJobResult() interface is necessary by default
            FlsRbBlankCheckApi      => "TRUE",              # The Fls_Rb_BlankCheck() interface is necessary by default
            FlsSetModeApi           => "TRUE",              # The Fls_SetMode() interface is necessary by default)
            FlsDefaultMode          => "MEMIF_MODE_SLOW",   # The Default Mode is set to slow mode by the Fee
            FlsJobEndNotification   => "NULL_PTR",          # No callbacks are used by the Fee
            FlsJobErrorNotification => "NULL_PTR",          # No callbacks are used by the Fee
        }
    );

    return \%FlsConfig;
}


#----------------------------------------------------------------------------------------------------------------------
# GetInternalCpuTypeForHSM
# Function returns the Fee internal cpu type for HSM flash types
#
# Parameters:
# $_[0]: Used controller (pushed by MCU or set via configuration) [IN]
#
# Return:
# Flash properties Hash
#----------------------------------------------------------------------------------------------------------------------
sub GetInternalCpuTypeForHSM
{
    my (undef, $controller) = @_;

    my %FeeInternalCpuTypes =
    (
        MCU_RB_IFX_UC1_DEV3_C =>
        {
            FeeInternalCpuType =>   "MCU_RB_IFX_UC1_DEV3_HSM"
        },
        MCU_RB_IFX_UC1_DEV3_D =>
        {
            FeeInternalCpuType =>   "MCU_RB_IFX_UC1_DEV3_HSM"
        },
        MCU_RB_IFX_UC1_DEV4_B =>
        {
            FeeInternalCpuType =>   "MCU_RB_IFX_UC1_DEV4_HSM"
        },
        MCU_RB_JDP_UC1_DEV3_C2 =>
        {
            FeeInternalCpuType =>   "MCU_RB_JDP_UC1_DEV3_HSM"
        },
        MCU_RB_ST_UC1_DEV3PLUS_C1 =>
        {
            FeeInternalCpuType =>   "MCU_RB_JDP_UC1_DEV3_HSM"
        },
        MCU_RB_JDP_UC1_DEV4_C2 =>
        {
            FeeInternalCpuType =>   "MCU_RB_JDP_UC1_DEV4_HSM"
        }
    );

    return $FeeInternalCpuTypes{$controller}{FeeInternalCpuType};
}


#----------------------------------------------------------------------------------------------------------------------
# GetAutoGeneratedFunctions
# Function returns the auto generated init function for a certain machine type
#
# Parameters:
# $_[0]: Used controller (pushed by MCU or set via configuration) [IN]
#
# Return:
# Auto generated function
#----------------------------------------------------------------------------------------------------------------------
sub GetAutoGeneratedFunctions
{
	my (undef, $controller, $function) = @_;

	my %FeeAutoGeneratedFunctions =
	(
		MCU_RB_TI_CARINA =>
		{
			Fee_ResetUsedSectors =>
						             "/* Auto generated functions of the Fee */\n" .
						             "void Fee_ResetUsedSectors(void)\n" .
						             "{\n" .
						             "    \/* The Ram init of the boot block is not complete for Evo13. */\n" .
						             "    \/* Therefore all global variables are initialized with zero independent from their real init values. */\n" .
						             "       Fee_NumFlashBanksUsed_u8 = 4;" .
						             "\n}"
		},
		MCU_RB_TI_GLADIATOR =>
		{
			Fee_ResetUsedSectors =>
						             "/* Auto generated functions of the Fee */\n" .
						             "void Fee_ResetUsedSectors(void)\n" .
						             "{\n" .
						             "    \/* The Ram init of the boot block is not complete for Evo13. */\n" .
						             "    \/* Therefore all global variables are initialized with zero independent from their real init values. */\n" .
						             "       Fee_NumFlashBanksUsed_u8 = 4;" .
						             "\n}"
		},
		MCU_RB_TI_CORONA =>
		{
			Fee_ResetUsedSectors =>
						             "/* Auto generated functions of the Fee */\n" .
						             "void Fee_ResetUsedSectors(void)\n" .
						             "{\n" .
						             "    \/* The Ram init of the boot block is not complete for Evo13. */\n" .
						             "    \/* Therefore all global variables are initialized with zero independent from their real init values. */\n" .
						             "       Fee_NumFlashBanksUsed_u8 = 4;" .
						             "\n}"
		},
		MCU_RB_TI_CAPELLA =>
		{
			Fee_ResetUsedSectors =>
						             "/* Auto generated functions of the Fee */\n" .
						             "void Fee_ResetUsedSectors(void)\n" .
						             "{\n" .
						             "    \/* The Ram init of the boot block is not complete for Evo13. */\n" .
						             "    \/* Therefore all global variables are initialized with zero independent from their real init values. */\n" .
						             "       Fee_NumFlashBanksUsed_u8 = 4;" .
						             "\n}"
		},
		MCU_RB_TI_CORONA_ON_GLADIATOR =>
		{
			Fee_ResetUsedSectors =>
						             "/* Auto generated functions of the Fee */\n" .
						             "void Fee_ResetUsedSectors(void)\n" .
						             "{\n" .
						             "    \/* The Ram init of the boot block is not complete for Evo13. */\n" .
						             "    \/* Therefore all global variables are initialized with zero independent from their real init values. */\n" .
						             "       Fee_NumFlashBanksUsed_u8 = 4;" .
						             "\n}"
		}
	);

	return $FeeAutoGeneratedFunctions{$controller}{$function};
}


#---------------------------------------------------------------------------------------------------
#anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}


####################################################################################################
# END OF FILE ######################################################################################
####################################################################################################


