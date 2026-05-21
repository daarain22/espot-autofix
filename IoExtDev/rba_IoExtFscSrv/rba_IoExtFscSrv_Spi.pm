#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################

#
####################################################################################################
#
#   sub eval_spi - main entry called by rba_IoExtFscSrv_EcucProc.pm
#
#   evaluate the spi related configuration
#
#####################################################################################################
package rba_IoExtFscSrv_Spi;
require Exporter;

use strict;
use Data::Dumper;
use Storable qw(dclone);        # contains the function for recursive copy of deep data storages

####################################################################################################

#---------------------------------------------------------------------------------------------------
# eval_spi
#
# Does everything that is required to generate the spi stuff
#  - collect rba_IoExtFscSrv_Method
#  - main loop
#     - interrupt stuff
#     - spi sequences
#     - method sequences
#
# \param    [0] [in]     $ECUC_ph - address of config hash
#           [1] [in/out] $DB_ph   - address of DeviceData array (hold also some register pushes from microcode)
#
# \return   $fileC_s,
#           $fileH_s,
#           $fileR_s
#
# \push     Spi
#---------------------------------------------------------------------------------------------------
sub eval_spi
{
    my ($ECUC_ph, $DB_ph) = @_;
    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

    #-----------------------------------------------------------------------------------------------
    # SpiMaster_h  hold all sequences wich are required to bring the chip in a defined state
    #-----------------------------------------------------------------------------------------------
    my %Sequence_h =
    (
        # -------------------------------------------------------------------------------------------------
        # Device eMGS625
        #
        #  device hold 2 channels each with 2 sequencer
        T0 =>
        {
            master =>
            {
                #-----------------------------------------------------------------------------------------------
                # Isr sequences  -  read interrupt source
                #                -  reset errors to restore the communication
                #-----------------------------------------------------------------------------------------------
                Isr => [
                          { Prio  => 0,
                            RxLoc => "RAM",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # ISR selection register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_SELECTION",   #
                                       "RBA_IOEXTFSCSRV_T0_SELECTION_COMM", # select common page
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # ISR SPI error register separate
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_RD_SPI_ERROR", # 0x1d3 - spi error
                                       0x0000,                            #
                                     ],
                            },
                          { Prio  => 0,
                            RxLoc => "RAM",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # ISR main error register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_RD_MAIN_ERR",
                                       0x0000,             # 0x1d2 - driver status
                                       0x0000,             # 0x1d3 - spi error
                                       0x0000,             # 0x1d4 - interrupt register
                                       0x0000,             # 0x1d5 - id register
                                       0x0000,             # 0x1d6 - reset source
                                     ],
                          },
                          { Prio  => 0,
                            ClBck => "rba_IoExtFscSrv_Isr_T0_Callback ( </DEV/>u )",  # callback at end of sequence
                            RxLoc => "RAM",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # ISR clock error register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_RD_VIP_ERR",
                                       0x0000,             # 0x1c5 - Driver Config
                                       0x0000,             # 0x1c6 - PLL config
                                       0x0000,             # 0x1c7 - Backup_Clock_Status
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # Ver sequences  -  get the chip id first to decide updates of the init sequences
                #                -  prepare sequencer to reloade code
                #-----------------------------------------------------------------------------------------------
                Ver => [
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ "RBA_IOEXTFSCSRV_T0_WR_SELECTION",        #
                                       "RBA_IOEXTFSCSRV_T0_SELECTION_COMM",      # select common page
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer to evaluate the Id
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # READ id register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_RD_ID",               #
                                       0x0000,                                   # 0x01D5 get identifier and revision
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # unlock register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_DEVICE_UNLOCK",    #
                                       "RBA_IOEXTFSCSRV_T0_UNLOCK_DEVICE_WORD",  # key to unlock the device
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # STOP channel 1
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_UNLOCK_WORD_CH1",  #
                                       "RBA_IOEXTFSCSRV_T0_UNLOCK_CH_WORD",      # key to unlock/stop the sequencer
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # STOP channel 2
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_UNLOCK_WORD_CH2",  #
                                       "RBA_IOEXTFSCSRV_T0_UNLOCK_CH_WORD",      # key to unlock/stop the sequencer
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # FORCE spi mode A
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_SPI",              #
                                       0x000A,                                   # write reset value (mode A)
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # Reg sequences  - register initialisation
                #
                #-----------------------------------------------------------------------------------------------
                Reg => [
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- peovide the RX buffer to evaluate the Id
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # Read som essential register
                                       #
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_SELECTION",                        #
                                       "RBA_IOEXTFSCSRV_T0_SELECTION_COMM",                      # select common page
                                       "RBA_IOEXTFSCSRV_T0_RD_MAIN_ERR",                         #
                                       0x0000,                                                   # !!0x01D2 get the actual status
                                       0x0000,                                                   # 0x01D3 check ext clock
                                       0x0000,                                                   # 0x01D4 get int status
                                       0x0000,                                                   # 0x01D5 read chip id
                                       0x0000,                                                   # 0x01D6 get reset source
                                       "RBA_IOEXTFSCSRV_T0_RD_CLOCK_BACKUP",                     #
                                       0x0000,                                                   # 0x01C7 get clock state (bit0)
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # INIT MAIN CONFIG REGISTER  0x1C0 - 0x1C6
                                       # -filled with the reset values-
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_VIP",
                                       "RBA_IOEXTFSCSRV_REGINI_CLOCK_PRESCALER",                 # 0x01C0 clock prescaler
                                       "RBA_IOEXTFSCSRV_REGINI_FLAGS_DIRECTION",                 # 0x01C1 flags direction
                                       "RBA_IOEXTFSCSRV_REGINI_FLAGS_POLARITY",                  # 0x01C2 flags polarity
                                       "RBA_IOEXTFSCSRV_REGINI_FLAGS_SOURCE ",                   # 0x01C3 flags source
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION_PRESCALER",   # 0x01C4 clock offset comp
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_CONFIG",                   # 0x01C5 driver xconfig
                                       "(RBA_IOEXTFSCSRV_REGINI_PLL_CONFIG & 0xFFFEu)",          # 0x01C6 PLL config (force 12Mhz)
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # INIT MAIN CONFIG REGISTER  0x1C8 - 0x1CC
                                       # -filled with the reset values-
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_VIP2",
                                       0x000A,                                                   # 0x01C8 SPI config  -  MODE A
                                       "RBA_IOEXTFSCSRV_REGINI_CIPHER_CONFIG",                   # 0x01C9 Cipher config
                                       "RBA_IOEXTFSCSRV_REGINI_TRACE_START",                     # 0x01CA TRACE_START
                                       "RBA_IOEXTFSCSRV_REGINI_TRACE_STOP",                      # 0x01CB TRACE_STOP
                                       "RBA_IOEXTFSCSRV_REGINI_TRACE_CONFIG",                    # 0x01CC TRACE_CONFIG
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # INIT MAIN CONFIG REGISTER  0x1CE - 0x1CF
                                       # -filled with the reset values-
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_VIP3",
                                       "RBA_IOEXTFSCSRV_REGINI_RESET_BEHAVIOUR",                 # 0x01CE reset beviour
                                       0x0000,                                                   # 0x01CF DEVICE_UNLOCK
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # [0] init channel 1 register (flash enable not activated)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_CH1",
                                       0x0000,                                                   # 0x100  FLASH_ENABLE     not yet activated
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ0_CH1",               # 0x101  CTRL_SEQ0        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ1_CH1",               # 0x102  CTRL_SEQ1        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_UNLOCK_REG_CH1",                  # 0x103  UNLOCK_WORD      clear register
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_CH1",            # 0x104  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ0_CH1",             # 0x105  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ1_CH1",             # 0x106  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_CODE_WIDTH_CH1",                  # 0x107  CODE_WIDTH       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_H_CH1",                  # 0x108  CHECKSUM_H       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_L_CH1",                  # 0x109  CHECKSUM_L       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_ENTRY_POINT_CH1",            # 0x10A  ENTRY_SEQ0       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_ENTRY_POINT_CH1",            # 0x10B  ENTRY_SEQ1       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DIAG_ROUTINE_ADDR_CH1",           # 0x10C  ENTRY_DIAG       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_DISABLE_ROUTINE_ADDR_CH1", # 0x10D  ENTRY_DISABLE    --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SW_INTERRUPT_ROUTINE_ADDR_CH1",   # 0x10E  ENTRY_SW_INT     --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_IRQ_STATUS_CH1",             # 0x10F  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_IRQ_STATUS_CH1",             # 0x110  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_COUNTER34_PRESCALER_CH1",         # 0x111  COUNTER34
                                       "RBA_IOEXTFSCSRV_REGINI_CONTROL_REGISTER_SPLIT_CH1",      # 0x112  CTRL_REG_SPLIT
                                       #######################################################
                                       # [20] init channel 2 register (flash enable not activated)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_CH2",
                                       0x0000,                                                   # 0x120  FLASH_ENABLE     not yet activated
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ0_CH2",               # 0x121  CTRL_SEQ0        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ1_CH2",               # 0x122  CTRL_SEQ1        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_UNLOCK_REG_CH2",                  # 0x123  UNLOCK_WORD      clear register
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_CH2",            # 0x124  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ0_CH2",             # 0x125  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ1_CH2",             # 0x126  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_CODE_WIDTH_CH2",                  # 0x127  CODE_WIDTH       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_H_CH2",                  # 0x128  CHECKSUM_H       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_L_CH2",                  # 0x129  CHECKSUM_L       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_ENTRY_POINT_CH2",            # 0x12A  ENTRY_SEQ0       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_ENTRY_POINT_CH2",            # 0x12B  ENTRY_SEQ1       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DIAG_ROUTINE_ADDR_CH2",           # 0x12C  ENTRY_DIAG       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_DISABLE_ROUTINE_ADDR_CH2", # 0x12D  ENTRY_DISABLE    --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SW_INTERRUPT_ROUTINE_ADDR_CH2",   # 0x12E  ENTRY_SW_INT     --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_IRQ_STATUS_CH2",             # 0x12F  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_IRQ_STATUS_CH2",             # 0x130  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_COUNTER34_PRESCALER_CH2",         # 0x131  COUNTER34
                                       "RBA_IOEXTFSCSRV_REGINI_CONTROL_REGISTER_SPLIT_CH2",      # 0x132  CTRL_REG_SPLIT
                                       #######################################################
                                       # [40] write Low side register  0x0140 to 0x0152
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_LS",
                                       "RBA_IOEXTFSCSRV_REGINI_LS1_DIAG_CONFIG1",                # 0x0140  LS1_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS1_DIAG_CONFIG2",                # 0x0141  LS1_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS1_OUTPUT_CONFIG",               # 0x0142  LS1_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS2_DIAG_CONFIG1",                # 0x0143  LS2_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS2_DIAG_CONFIG2",                # 0x0144  LS2_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS2_OUTPUT_CONFIG",               # 0x0145  LS2_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS3_DIAG_CONFIG1",                # 0x0146  LS3_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS3_DIAG_CONFIG2",                # 0x0147  LS3_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS3_OUTPUT_CONFIG",               # 0x0148  LS3_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS4_DIAG_CONFIG1",                # 0x0149  LS4_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS4_DIAG_CONFIG2",                # 0x014A  LS4_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS4_OUTPUT_CONFIG",               # 0x014B  LS4_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS5_DIAG_CONFIG1",                # 0x014C  LS5_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS5_DIAG_CONFIG2",                # 0x014D  LS5_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS5_OUTPUT_CONFIG",               # 0x014E  LS5_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS6_DIAG_CONFIG1",                # 0x014F  LS6_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS6_DIAG_CONFIG2",                # 0x0150  LS6_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS6_OUTPUT_CONFIG",               # 0x0151  LS6_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS7_OUTPUT_CONFIG",               # 0x0152  LS7_OUT
                                       #######################################################
                                       # [60] write High side register  0x0153 to 0x0161
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_HS",
                                       "RBA_IOEXTFSCSRV_REGINI_HS1_DIAG_CONFIG1",                # 0x0153  HS1_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS1_DIAG_CONFIG2",                # 0x0154  HS1_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS1_OUTPUT_CONFIG",               # 0x0155  HS1_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS2_DIAG_CONFIG1",                # 0x0156  HS2_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS2_DIAG_CONFIG2",                # 0x0157  HS2_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS2_OUTPUT_CONFIG",               # 0x0158  HS2_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS3_DIAG_CONFIG1",                # 0x0159  HS3_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS3_DIAG_CONFIG2",                # 0x015A  HS3_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS3_OUTPUT_CONFIG",               # 0x015B  HS3_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS4_DIAG_CONFIG1",                # 0x015C  HS4_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS4_DIAG_CONFIG2",                # 0x015D  HS4_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS4_OUTPUT_CONFIG",               # 0x015E  HS4_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS5_DIAG_CONFIG1",                # 0x015F  HS5_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS5_DIAG_CONFIG2",                # 0x0160  HS5_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS5_OUTPUT_CONFIG",               # 0x0161  HS5_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_ERR_SEQ0CH1_PART1",               # 0x0162  Read only
                                       "RBA_IOEXTFSCSRV_REGINI_ERR_SEQ0CH1_PART2",               # 0x0163  Read only
                                       "RBA_IOEXTFSCSRV_REGINI_ERR_SEQ1CH1_PART1",               # 0x0164  Read only
                                       "RBA_IOEXTFSCSRV_REGINI_ERR_SEQ1CH1_PART2",               # 0x0165  Read only
                                       "RBA_IOEXTFSCSRV_REGINI_ERR_SEQ0CH2_PART1",               # 0x0166  Read only
                                       "RBA_IOEXTFSCSRV_REGINI_ERR_SEQ0CH2_PART2",               # 0x0167  Read only
                                       "RBA_IOEXTFSCSRV_REGINI_ERR_SEQ1CH2_PART1",               # 0x0168  Read only
                                       "RBA_IOEXTFSCSRV_REGINI_ERR_SEQ1CH2_PART2",               # 0x0169  Read only
                                       "RBA_IOEXTFSCSRV_REGINI_FW_EXT_REQ",                      # 0x016A  FW_EXT-REQ
                                       "RBA_IOEXTFSCSRV_REGINI_DIAGNOSIS_OPTION",                # 0x016B  DIAG_OPTION
                                       #######################################################
                                       # [86] write io register 0x180 to 0x019A
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_IO",
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH1",               # 0x0180  SENS_SEQ0CH1
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH1",               # 0x0181  SENS_SEQ1CH1
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH2",               # 0x0182  SENS_SEQ0CH2
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH2",               # 0x0183  SENS_SEQ1CH2
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ0_CH1",                # 0x0184  OUT_SEQ0CH1
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ1_CH1",                # 0x0185  OUT_SEQ1CH1
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ0_CH2",                # 0x0186  OUT_SEQ0CH2
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ1_CH2",                # 0x0187  OUT_SEQ1CH2
                                       "RBA_IOEXTFSCSRV_REGINI_CUR_BLOCK_ACCESS_PART1",          # 0x0188  CURRENT_ACCESS_1
                                       "RBA_IOEXTFSCSRV_REGINI_CUR_BLOCK_ACCESS_PART2",          # 0x0189  CURRENT_ACCESS_2
                                       "RBA_IOEXTFSCSRV_REGINI_VDS_THRESHOLD_HS",                # 0x018A  THRESHOLD_VDS_HS
                                       "RBA_IOEXTFSCSRV_REGINI_VSRC_THRESHOLD_HS",               # 0x018B  THRESHOLD_VSRC
                                       "RBA_IOEXTFSCSRV_REGINI_VDS_THRESHOLD_LS_PART1",          # 0x018C  THRESHOLD_VDS_LS1
                                       "RBA_IOEXTFSCSRV_REGINI_VDS_THRESHOLD_LS_PART2",          # 0x018D  THRESHOLD_VDS_LS2
                                       "RBA_IOEXTFSCSRV_REGINI_HS_SLEWRATE",                     # 0x018E  SLEWRATE_HS
                                       "RBA_IOEXTFSCSRV_REGINI_LS_SLEWRATE",                     # 0x018F  SLEWRATE_LS
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION1",            # 0x0190  CURRENT_OFFSET_1
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION2",            # 0x0191  CURRENT_OFFSET_2
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION3",            # 0x0192  CURRENT_OFFSET_3
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION4",            # 0x0193  CURRENT_OFFSET_4
                                       "RBA_IOEXTFSCSRV_REGINI_ADC1_RESULT",                     # 0x0194  CURRENT_ADC_1
                                       "RBA_IOEXTFSCSRV_REGINI_ADC2_RESULT",                     # 0x0195  CURRENT_ADC_2
                                       "RBA_IOEXTFSCSRV_REGINI_ADC3_RESULT",                     # 0x0196  CURRENT_ADC_3
                                       "RBA_IOEXTFSCSRV_REGINI_ADC4_RESULT",                     # 0x0197  CURRENT_ADC_4
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER12",                # 0x0198  CURRENT_FILTER_12
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER34L",               # 0x0199  CURRENT_FILTER_34L
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER4H4NEG",            # 0x019A  CURRENT_FILTER_4H4NEG
                                       #######################################################
                                       # [114] write HS register to 1 to stop bootstrap
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_HSLS_ACT",
                                       0xFFFF,                                                   # 0x01A6  HS12_LS_ACT
                                       0xFFFF,                                                   # 0x01A7  HS34_LS_ACT
                                       0xFFFF,                                                   # 0x01A8  HS5_LS_ACT
                                       #######################################################
                                       # [118] write io register 0x019B to 0x01AA
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_IO_DAC",
                                       "RBA_IOEXTFSCSRV_REGINI_BOOST_DAC",                       # 0x019B  BOOST_DAC
                                       "RBA_IOEXTFSCSRV_REGINI_BOOST_DAC_ACCESS",                # 0x019C  BOOST_DAC_ACCESS
                                       "RBA_IOEXTFSCSRV_REGINI_BOOST_FILTER",                    # 0x019D  EOACT
                                       "RBA_IOEXTFSCSRV_REGINI_DAC1_VALUE",                      # 0x019E  DAC1
                                       "RBA_IOEXTFSCSRV_REGINI_DAC2_VALUE",                      # 0x019F  DAC2
                                       "RBA_IOEXTFSCSRV_REGINI_DAC3_VALUE",                      # 0x01A0  DAC3
                                       "RBA_IOEXTFSCSRV_REGINI_DAC4L_VALUE",                     # 0x01A1  DAC4L
                                       "RBA_IOEXTFSCSRV_REGINI_DAC4H_VALUE",                     # 0x01A2  DAC4H
                                       "RBA_IOEXTFSCSRV_REGINI_DAC4NEG_VALUE",                   # 0x01A3  DAC4NEG
                                       "RBA_IOEXTFSCSRV_REGINI_BIAS_CONFIG",                     # 0x01A4  BIAS
                                       "RBA_IOEXTFSCSRV_REGINI_BOOTSTRAP_CHARGED",               # 0x01A5  BOOTSTRAP
                                       "RBA_IOEXTFSCSRV_REGINI_HS12_LS_ACT",                     # 0x01A6  HS12_LS_ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS34_LS_ACT",                     # 0x01A7  HS34_LS_ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS5_LS_ACT",                      # 0x01A8  HS5_LS_ACT
                                       "RBA_IOEXTFSCSRV_REGINI_DAC_SETTLING_TIME",               # 0x01A9  Dac Settling time
                                       "RBA_IOEXTFSCSRV_REGINI_OA_OUT1_CONFIG",                  # 0x01AA  OA_OUT1
                                       "RBA_IOEXTFSCSRV_REGINI_OA_OUT2_CONFIG",                  # 0x01AB  OA_OUT2
                                       "RBA_IOEXTFSCSRV_REGINI_MEAS_FUNC1",                      # 0x01AC  MEAS_FUNC1
                                       "RBA_IOEXTFSCSRV_REGINI_MEAS_FUNC2",                      # 0x01AD  MEAS_FUNC2
                                       #######################################################
                                       # [138]
                                       #######################################################
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # Co1/Co2 - will be added later device specific if the are created in the ....microcode.pm
                #
                #-----------------------------------------------------------------------------------------------
                #-----------------------------------------------------------------------------------------------
                # CLK sequences  -  switch to external clock (if configured)
                #
                #-----------------------------------------------------------------------------------------------
                Clk => [
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # INIT clock - start the external clock (hopefully)
                                       #########################################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_SELECTION",                        #
                                       "RBA_IOEXTFSCSRV_T0_SELECTION_COMM",                      # select common page
                                       "RBA_IOEXTFSCSRV_T0_WR_CLOCK_BACKUP",                     # 0x01C7 Backup clock
                                       "RBA_IOEXTFSCSRV_REGINI_BACKUP_CLOCK_STATUS",             #
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # EXE sequences
                #
                #-----------------------------------------------------------------------------------------------
                Exe => [
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ "RBA_IOEXTFSCSRV_T0_WR_SELECTION",                        #
                                       "RBA_IOEXTFSCSRV_T0_SELECTION_COMM",                      # select page 4
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ "RBA_IOEXTFSCSRV_T0_WR_PLL_CONFIG",                       #
                                       "RBA_IOEXTFSCSRV_REGINI_PLL_CONFIG",                      # 0x01C6 PLL config
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # START channel 1
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_FLASH_ENABLE_CH1",
                                       "RBA_IOEXTFSCSRV_REGINI_FLASH_ENABLE_CH1",                # -> default no start
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # START channel 2
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_FLASH_ENABLE_CH2",
                                       "RBA_IOEXTFSCSRV_REGINI_FLASH_ENABLE_CH2",                #  -> default no start
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # write SPI mode (A or B) and timeout
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_SPI",
                                       "RBA_IOEXTFSCSRV_REGINI_SPI_CONFIG",                      # setp spi mode
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # write LOCK mode (nomaly locked after exe)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_DEVICE_LOCK",
                                       "RBA_IOEXTFSCSRV_REGINI_DEVICE_LOCK",                     # default
                                     ],
                          },
                       ],

                #-----------------------------------------------------------------------------------------------
                # Status sequence used in the 10 ms schedule (to now chip status)
                #
                # channel 1   : FIX and needed to get information which is required for the drven interface
                # channel 2   : FIX and needed to get information which is required for the perimon interface
                # channel 3   : FIX and needed to get information which is required for the LOSCLK interface
                # channel 4   : read channel status  can be used to debug
                # channel 5   : read channel status  can be used to debug
                #
                # !! in case we use the Spi mode A the jobs will be merged into one large job later on
				#    this will bring less interrupts during SPI transmission
				#    but also less SPI supervision
                #    the access to the data is also adapted in c-code
                #-----------------------------------------------------------------------------------------------
                Sta => [
                          { Prio  => 0,
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "RAM",  # RAM - fix for voltage errors
                            TxVal => [ #######################################################
                                       # READ general driver status !!! --> FIX located to first channel(for OT,UVBOOST,UVUCC5,UVVCCP)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_RD_DRIVER_STATUS", # read driver status
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",       # 0x1d2 - driver status
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "RAM",  # RAM - fix for PERIMON
                            TxVal => [ #######################################################
                                       # READ spi config !!! --> FIX located to second channel(for perimon)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_RD_SPI_CONFIG",    # read spi_config
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",       # 0x1c8 - spi_config
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "RAM",  # RAM - fix for LOSSCLK
                            TxVal => [ #######################################################
                                       # READ clock backup !!! --> FIX located to third channel(for LOSSCLK)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_RD_CLOCK_BACKUP",  # read backup clock status
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",       # 0x1c8 - spi_config
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "RAM",  # RAM - fix debug feature
                            TxVal => [ #######################################################
                                       # READ channel1 flash enable
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_RD_FLASH_ENABLE_CH1",
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",    # 0x100 - flash_enable channel1
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "RAM",  # RAM - fix debug feature
                            TxVal => [ #######################################################
                                       # READ channel2 flash enable
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_RD_FLASH_ENABLE_CH2",
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",    # 0x120 - flash_enable channel2
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # StartReg sequence will be generated for each device/channel
                #
                # !! in case we do not lock the register the first and the last job will be deleted later on
				#    this will bring less interrupts during SPI transmission
				#    but also less Register security
                #    than the access to the data is also adapted in c-code
                #-----------------------------------------------------------------------------------------------
                St1 => [
                          { Prio  => 0,
                            RxLoc => "NO",
                            TxLoc => "RAM",  # RAM because the complete sequence must locate in the same area
                            TxVal => [ #######################################################
                                       # Unlock register - deleted later on in case of no RegLock
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_DEVICE_UNLOCK",    #
                                       "RBA_IOEXTFSCSRV_T0_UNLOCK_DEVICE_WORD",  #
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # <- provide the RX buffer for the callback
                            TxLoc => "RAM",  # hold TX buffer in ram
                            TxVal => [ #######################################################
                                       # write start config register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_START_CONFIG_CH1", #
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_CH1",      #
                                     ],
                          },
                          { Prio  => 0,
                            ClBck => "rba_IoExtFscSrv_Str_Callback ( </DEV/>u , 1u )",  # callback at end of sequence
                            RxLoc => "NO",
                            TxLoc => "RAM",  # RAM because the complete sequence must locate in the same locaten
                            TxVal => [ #######################################################
                                       # lock the register again - deleted later on in case of no RegLock
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_DEVICE_LOCK",
                                       "RBA_IOEXTFSCSRV_REGINI_DEVICE_LOCK",
                                     ],
                          },
                       ],
                St2 => [
                          { Prio  => 0,
                            RxLoc => "NO",
                            TxLoc => "RAM",  # RAM because the complete sequence must located in the same area
                            TxVal => [ #######################################################
                                       # Unlock register - deleted later on in case of no RegLock
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_DEVICE_UNLOCK",    #
                                       "RBA_IOEXTFSCSRV_T0_UNLOCK_DEVICE_WORD",  #
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # <- provide the RX buffer for the callback
                            TxLoc => "RAM",  # hold TX buffer in ram
                            TxVal => [ #######################################################
                                       # write start config register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_START_CONFIG_CH2", #
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_CH2",    #
                                     ],
                          },
                          { Prio  => 0,
                            ClBck => "rba_IoExtFscSrv_Str_Callback ( </DEV/>u , 2u )",  # callback at end of sequence
                            RxLoc => "NO",
                            TxLoc => "RAM",  # RAM because the complete sequence must locate in the same locaten
                            TxVal => [ #######################################################
                                       # lock the register again - deleted later on in case of no RegLock
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_WR_DEVICE_LOCK",
                                       "RBA_IOEXTFSCSRV_REGINI_DEVICE_LOCK",
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # drive enable status
                #
                #-----------------------------------------------------------------------------------------------
                Dve => [
                          { Prio  => 0,
                            ClBck => "rba_IoExtFscSrv_Dve_Callback( </DEV/>u )",  # callback at end of sequence
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # READ driver status register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T0_RD_DRIVER_STATUS",    #
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # register monitoring (probably deleted in case of not activated)
                #
                #-----------------------------------------------------------------------------------------------
                RegMon => [
                              { Prio  => 0,
                                RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                                TxLoc => "RAM",  # provide the TX buffer to evaluate the data
                                TxVal => [ #######################################################
                                           # READ user defined register
                                           #######################################################
                                           "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",    # sequence will be setup during runtime
                                           "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",
                                         ],
                              },
                          ],
            }, # master_h =>
        }, # type eMGS625 =>
        # -------------------------------------------------------------------------------------------------
        # Device eMGS3325
        #
        #  device hold 3 channels each with 2 sequencer
        T1 =>
        {
            master =>
            {
                #-----------------------------------------------------------------------------------------------
                # Isr sequences  -  read interrupt source
                #                -  reset errors to restore the communication
                #-----------------------------------------------------------------------------------------------
                Isr => [
                          { Prio  => 0,
                            RxLoc => "RAM",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # ISR selection register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_SELECTION",   #
                                       "RBA_IOEXTFSCSRV_T1_SELECTION_COMM", # select common page
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # ISR SPI error register separate
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_RD_SPI_ERROR",   # 0x1d3 - spi error
                                       0x0000,                              #
                                     ],
                            },
                          { Prio  => 0,
                            RxLoc => "RAM",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # ISR main error register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_RD_MAIN_ERR",
                                       0x0000,             # 0x1b2 - driver status
                                       0x0000,             # 0x1b3 - spi error
                                       0x0000,             # 0x1b4 - interrupt register part1
                                       0x0000,             # 0x1b4 - interrupt register part2
                                       0x0000,             # 0x1b5 - id register
                                       0x0000,             # 0x1b6 - reset source
                                     ],
                          },
                          { Prio  => 0,
                            ClBck => "rba_IoExtFscSrv_Isr_T1_Callback ( </DEV/>u )",  # callback at end of sequence
                            RxLoc => "RAM",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # ISR clock error register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_RD_VIP_ERR",
                                       0x0000,             # 0x1A5 - Driver Config part1
                                       0x0000,             # 0x1A6 - Driver Config part2
                                       0x0000,             # 0x1A7 - PLL config
                                       0x0000,             # 0x1A8 _ Backup_Clock_Status
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # Ver sequences  -  get the chip id first to decide updates of the init sequences
                #                -  prepare sequencer to reloade code
                #-----------------------------------------------------------------------------------------------
                Ver => [
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ "RBA_IOEXTFSCSRV_T1_WR_SELECTION",        #
                                       "RBA_IOEXTFSCSRV_T1_SELECTION_COMM",      # select common page
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer to evaluate the Id
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # READ id register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_RD_ID",               #
                                       0x0000,                                   # 0x01b6 get identifier and revision
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # unlock register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_DEVICE_UNLOCK",    #
                                       "RBA_IOEXTFSCSRV_T1_UNLOCK_DEVICE_WORD",     # key to unlock the device
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # STOP channel 1
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_UNLOCK_WORD_CH1",  #
                                       "RBA_IOEXTFSCSRV_T1_UNLOCK_CH_WORD",      # key to unlock/stop the sequencer
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # STOP Channel 2
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_UNLOCK_WORD_CH2",  #
                                       "RBA_IOEXTFSCSRV_T1_UNLOCK_CH_WORD",      # key to unlock/stop the sequencer
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # STOP Channel 3
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_UNLOCK_WORD_CH3",  #
                                       "RBA_IOEXTFSCSRV_T1_UNLOCK_CH_WORD",      # key to unlock/stop the sequencer
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # FORCE spi mode A
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_SPI",              #
                                       0x000A,                                   # write reset value (mode A)
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # Reg sequences  - register initialisation
                #
                #-----------------------------------------------------------------------------------------------
                Reg => [
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- peovide the RX buffer to evaluate the Id
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # Read som essential register
                                       #
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_SELECTION",                        #
                                       "RBA_IOEXTFSCSRV_T1_SELECTION_COMM",                      # select common page
                                       "RBA_IOEXTFSCSRV_T1_RD_MAIN_ERR",                         #
                                       0x0000,                                                   # !!0x01D2 get the actual status
                                       0x0000,                                                   # 0x01D3 check ext clock
                                       0x0000,                                                   # 0x01D4 get int status part1
                                       0x0000,                                                   # 0x01D4 get int status part2
                                       0x0000,                                                   # 0x01D5 read chip id
                                       0x0000,                                                   # 0x01D6 get reset source
                                       "RBA_IOEXTFSCSRV_T1_RD_CLOCK_BACKUP",                     #
                                       0x0000,                                                   # 0x01C7 get clock state (bit0)
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # INIT MAIN CONFIG REGISTER  0x1A0 - 0x1A7
                                       # -filled with the reset values-
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_VIP",
                                       "RBA_IOEXTFSCSRV_REGINI_CLOCK_PRESCALER",                 # 0x01A0 clock prescaler
                                       "RBA_IOEXTFSCSRV_REGINI_FLAGS_DIRECTION",                 # 0x01A1 flags direction
                                       "RBA_IOEXTFSCSRV_REGINI_FLAGS_POLARITY",                  # 0x01A2 flags polarity
                                       "RBA_IOEXTFSCSRV_REGINI_FLAGS_SOURCE ",                   # 0x01A3 flags source
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION_PRESCALER",   # 0x01A4 clock offset comp
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_CONFIG_PART1",             # 0x01A5 driver xconfig
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_CONFIG_PART2",             # 0x01A6 driver xconfig
                                       "(RBA_IOEXTFSCSRV_REGINI_PLL_CONFIG & 0xFFFEu)",          # 0x01A7 PLL config (force 12Mhz)
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # INIT MAIN CONFIG REGISTER  0x1A9 - 0x1AC
                                       # -filled with the reset values-
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_VIP2",
                                       0x000A,                                                   # 0x01A9 SPI config  -  MODE A
                                       "RBA_IOEXTFSCSRV_REGINI_TRACE_START",                     # 0x01AA TRACE_START
                                       "RBA_IOEXTFSCSRV_REGINI_TRACE_STOP",                      # 0x01AB TRACE_STOP
                                       "RBA_IOEXTFSCSRV_REGINI_TRACE_CONFIG",                    # 0x01AC TRACE_CONFIG
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # INIT MAIN CONFIG REGISTER  0x1AE - 0x1AF
                                       # -filled with the reset values-
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_VIP3",
                                       "RBA_IOEXTFSCSRV_REGINI_RESET_BEHAVIOUR",                 # 0x01AE reset beviour
                                       0x0000,                                                   # 0x01AF DEVICE_UNLOCK
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # [0] init channel 1 register (flash enable not activated)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_CH1",
                                       0x0000,                                                   # 0x100  FLASH_ENABLE     not yet activated
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ0_CH1",               # 0x101  CTRL_SEQ0        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ1_CH1",               # 0x102  CTRL_SEQ1        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART1_CH1",      # 0x103  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART2_CH1",      # 0x104  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ0_CH1",             # 0x105  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ1_CH1",             # 0x106  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_CODE_WIDTH_CH1",                  # 0x107  CODE_WIDTH       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_H_CH1",                  # 0x108  CHECKSUM_H       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_L_CH1",                  # 0x109  CHECKSUM_L       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_ENTRY_POINT_CH1",            # 0x10A  ENTRY_SEQ0       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_ENTRY_POINT_CH1",            # 0x10B  ENTRY_SEQ1       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DIAG_ROUTINE_ADDR_CH1",           # 0x10C  ENTRY_DIAG       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_DISABLE_ROUTINE_ADDR_CH1", # 0x10D  ENTRY_DISABLE    --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SW_INTERRUPT_ROUTINE_ADDR_CH1",   # 0x10E  ENTRY_SW_INT     --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_IRQ_STATUS_CH1",             # 0x10F  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_IRQ_STATUS_CH1",             # 0x110  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_COUNTER34_PRESCALER_CH1",         # 0x111  COUNTER34
                                       "RBA_IOEXTFSCSRV_REGINI_DAC_RXTX_CR_CONFIG_CH1",          # 0x112  CTRL_REG_SPLIT
                                       "RBA_IOEXTFSCSRV_REGINI_UNLOCK_REG_CH1",                  # 0x113  UNLOCK_WORD      clear register
                                       #######################################################
                                       # [21] init channel 2 register (flash enable not activated)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_CH2",
                                       0x0000,                                                   # 0x120  FLASH_ENABLE     not yet activated
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ0_CH2",               # 0x121  CTRL_SEQ0        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ1_CH2",               # 0x122  CTRL_SEQ1        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART1_CH2",      # 0x123  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART2_CH2",      # 0x124  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ0_CH2",             # 0x125  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ1_CH2",             # 0x126  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_CODE_WIDTH_CH2",                  # 0x127  CODE_WIDTH       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_H_CH2",                  # 0x128  CHECKSUM_H       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_L_CH2",                  # 0x129  CHECKSUM_L       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_ENTRY_POINT_CH2",            # 0x12A  ENTRY_SEQ0       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_ENTRY_POINT_CH2",            # 0x12B  ENTRY_SEQ1       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DIAG_ROUTINE_ADDR_CH2",           # 0x12C  ENTRY_DIAG       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_DISABLE_ROUTINE_ADDR_CH2", # 0x12D  ENTRY_DISABLE    --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SW_INTERRUPT_ROUTINE_ADDR_CH2",   # 0x12E  ENTRY_SW_INT     --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_IRQ_STATUS_CH2",             # 0x12F  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_IRQ_STATUS_CH2",             # 0x120  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_COUNTER34_PRESCALER_CH2",         # 0x121  COUNTER34
                                       "RBA_IOEXTFSCSRV_REGINI_DAC_RXTX_CR_CONFIG_CH2",          # 0x122  CTRL_REG_SPLIT
                                       "RBA_IOEXTFSCSRV_REGINI_UNLOCK_REG_CH2",                  # 0x123  UNLOCK_WORD      clear register
                                       #######################################################
                                       # [42] init channel 3 register (flash enable not activated)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_CH3",
                                       0x0000,                                                   # 0x140  FLASH_ENABLE     not yet activated
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ0_CH3",               # 0x141  CTRL_SEQ0        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ1_CH3",               # 0x142  CTRL_SEQ1        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART1_CH3",      # 0x143  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART2_CH3",      # 0x144  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ0_CH3",             # 0x145  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ1_CH3",             # 0x146  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_CODE_WIDTH_CH3",                  # 0x147  CODE_WIDTH       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_H_CH3",                  # 0x148  CHECKSUM_H       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_L_CH3",                  # 0x149  CHECKSUM_L       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_ENTRY_POINT_CH3",            # 0x14A  ENTRY_SEQ0       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_ENTRY_POINT_CH3",            # 0x14B  ENTRY_SEQ1       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DIAG_ROUTINE_ADDR_CH3",           # 0x14C  ENTRY_DIAG       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_DISABLE_ROUTINE_ADDR_CH3", # 0x14D  ENTRY_DISABLE    --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SW_INTERRUPT_ROUTINE_ADDR_CH3",   # 0x14E  ENTRY_SW_INT     --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_IRQ_STATUS_CH3",             # 0x14F  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_IRQ_STATUS_CH3",             # 0x140  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_COUNTER34_PRESCALER_CH3",         # 0x141  COUNTER34
                                       "RBA_IOEXTFSCSRV_REGINI_DAC_RXTX_CR_CONFIG_CH3",          # 0x142  CTRL_REG_SPLIT
                                       "RBA_IOEXTFSCSRV_REGINI_UNLOCK_REG_CH3",                  # 0x143  UNLOCK_WORD      clear register
                                       #######################################################
                                       # [63] write Low side register  0x01C0 to 0x01D7
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_LS",
                                       "RBA_IOEXTFSCSRV_REGINI_LS1_DIAG_CONFIG1",                # 0x01C0  LS1_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS1_DIAG_CONFIG2",                # 0x01C1  LS1_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS1_OUTPUT_CONFIG",               # 0x01C2  LS1_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS2_DIAG_CONFIG1",                # 0x01C3  LS2_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS2_DIAG_CONFIG2",                # 0x01C4  LS2_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS2_OUTPUT_CONFIG",               # 0x01C5  LS2_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS3_DIAG_CONFIG1",                # 0x01C6  LS3_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS3_DIAG_CONFIG2",                # 0x01C7  LS3_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS3_OUTPUT_CONFIG",               # 0x01C8  LS3_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS4_DIAG_CONFIG1",                # 0x01C9  LS4_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS4_DIAG_CONFIG2",                # 0x01CA  LS4_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS4_OUTPUT_CONFIG",               # 0x01CB  LS4_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS5_DIAG_CONFIG1",                # 0x01CC  LS5_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS5_DIAG_CONFIG2",                # 0x01CD  LS5_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS5_OUTPUT_CONFIG",               # 0x01CE  LS5_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS6_DIAG_CONFIG1",                # 0x01CF  LS6_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS6_DIAG_CONFIG2",                # 0x01D0  LS6_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS6_OUTPUT_CONFIG",               # 0x01D1  LS6_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS7_DIAG_CONFIG1",                # 0x01D2  LS7_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS7_DIAG_CONFIG2",                # 0x01D3  LS7_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS7_OUTPUT_CONFIG",               # 0x01D4  LS7_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS8_DIAG_CONFIG1",                # 0x01D5  LS8_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS8_DIAG_CONFIG2",                # 0x01D6  LS8_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS8_OUTPUT_CONFIG",               # 0x01D7  LS8_OUT
                                       #######################################################
                                       # [88] write High side register  0x01D8 to 0x01EC
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_HS",
                                       "RBA_IOEXTFSCSRV_REGINI_HS1_DIAG_CONFIG1",                # 0x01D8  HS1_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS1_DIAG_CONFIG2",                # 0x01D9  HS1_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS1_OUTPUT_CONFIG",               # 0x01DA  HS1_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS2_DIAG_CONFIG1",                # 0x01DB  HS2_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS2_DIAG_CONFIG2",                # 0x01DC  HS2_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS2_OUTPUT_CONFIG",               # 0x01DD  HS2_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS3_DIAG_CONFIG1",                # 0x01DE  HS3_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS3_DIAG_CONFIG2",                # 0x01DF  HS3_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS3_OUTPUT_CONFIG",               # 0x01E0  HS3_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS4_DIAG_CONFIG1",                # 0x01E1  HS4_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS4_DIAG_CONFIG2",                # 0x01E2  HS4_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS4_OUTPUT_CONFIG",               # 0x01E3  HS4_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS5_DIAG_CONFIG1",                # 0x01E4  HS5_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS5_DIAG_CONFIG2",                # 0x01E5  HS5_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS5_OUTPUT_CONFIG",               # 0x01E6  HS5_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS6_DIAG_CONFIG1",                # 0x01E7  HS6_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS6_DIAG_CONFIG2",                # 0x01E8  HS6_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS6_OUTPUT_CONFIG",               # 0x01E9  HS6_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS7_DIAG_CONFIG1",                # 0x01EA  HS7_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS7_DIAG_CONFIG2",                # 0x01EB  HS7_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS7_OUTPUT_CONFIG",               # 0x01EC  HS7_OUT
                                       #######################################################
                                       # [111] write DIAGNOSIS_OPTION 0x01FF
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_DIAGNOSIS_OPTION",
                                       "RBA_IOEXTFSCSRV_REGINI_DIAGNOSIS_OPTION",                # 0x01FF  DIAG_OPTION
                                       #######################################################
                                       # [114] write io register 0x0154..0x0170
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_IO",
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH1_PART1",         # 0x0154  SENS_SEQ0CH1
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH1_PART2",         # 0x0155  SENS_SEQ0CH1
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH1_PART1",         # 0x0156  SENS_SEQ1CH1
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH1_PART2",         # 0x0157  SENS_SEQ1CH1
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH2_PART1",         # 0x0158  SENS_SEQ0CH2
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH2_PART2",         # 0x0159  SENS_SEQ0CH2
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH2_PART1",         # 0x015A  SENS_SEQ1CH2
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH2_PART2",         # 0x015B  SENS_SEQ1CH2
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH3_PART1",         # 0x015C  SENS_SEQ0CH3
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH3_PART2",         # 0x015D  SENS_SEQ0CH3
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH3_PART1",         # 0x015E  SENS_SEQ1CH3
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH3_PART2",         # 0x015F  SENS_SEQ1CH3
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ0_CH1",                # 0x0160  OUT_SEQ0CH1
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ1_CH1",                # 0x0161  OUT_SEQ1CH1
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ0_CH2",                # 0x0162  OUT_SEQ0CH2
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ1_CH2",                # 0x0163  OUT_SEQ1CH2
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ0_CH3",                # 0x0164  OUT_SEQ0CH3
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ1_CH3",                # 0x0165  OUT_SEQ1CH3
                                       "RBA_IOEXTFSCSRV_REGINI_CUR_BLOCK_ACCESS_PART1",          # 0x0166  CURRENT_ACCESS_1
                                       "RBA_IOEXTFSCSRV_REGINI_CUR_BLOCK_ACCESS_PART2",          # 0x0167  CURRENT_ACCESS_2
                                       "RBA_IOEXTFSCSRV_REGINI_CUR_BLOCK_ACCESS_PART3",          # 0x0168  CURRENT_ACCESS_3
                                       "RBA_IOEXTFSCSRV_REGINI_FW_LINK",                         # 0x0169  fw_link
                                       "RBA_IOEXTFSCSRV_REGINI_FW_EXT_REQ",                      # 0x016A  fw_ext_req
                                       "RBA_IOEXTFSCSRV_REGINI_VDS_THRESHOLD_HS_PART1",          # 0x016B  THRESHOLD_VDS_HS
                                       "RBA_IOEXTFSCSRV_REGINI_VDS_THRESHOLD_HS_PART2",          # 0x016C  THRESHOLD_VDS_HS
                                       "RBA_IOEXTFSCSRV_REGINI_VSRC_THRESHOLD_HS_PART1",         # 0x016D  THRESHOLD_VSRC
                                       "RBA_IOEXTFSCSRV_REGINI_VSRC_THRESHOLD_HS_PART2",         # 0x016E  THRESHOLD_VSRC
                                       "RBA_IOEXTFSCSRV_REGINI_VDS_THRESHOLD_LS_PART1",          # 0x016F  THRESHOLD_VDS_LS1
                                       "RBA_IOEXTFSCSRV_REGINI_VDS_THRESHOLD_LS_PART2",          # 0x0170  THRESHOLD_VDS_LS2
                                       #######################################################
                                       # [145] write io io2 0x0171..0x017E
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_IO2",
                                       "RBA_IOEXTFSCSRV_REGINI_HS_SLEWRATE",                     # 0x0171  SLEWRATE_HS
                                       "RBA_IOEXTFSCSRV_REGINI_LS_SLEWRATE_PART1",               # 0x0172  SLEWRATE_LS
                                       "RBA_IOEXTFSCSRV_REGINI_LS_SLEWRATE_PART2",               # 0x0173  SLEWRATE_LS
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION12",           # 0x0174  CURRENT_OFFSET_1_2
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION34",           # 0x0175  CURRENT_OFFSET_3_4
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION56",           # 0x0176  CURRENT_OFFSET_5_6
                                       "RBA_IOEXTFSCSRV_REGINI_ADC12_RESULT",                    # 0x0177  CURRENT_ADC_1
                                       "RBA_IOEXTFSCSRV_REGINI_ADC34_RESULT",                    # 0x0178  CURRENT_ADC_2
                                       "RBA_IOEXTFSCSRV_REGINI_ADC56_RESULT",                    # 0x0179  CURRENT_ADC_3
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER12",                # 0x017A  CURRENT_FILTER_12
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER34",                # 0x017B  CURRENT_FILTER_34
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER5L5H",              # 0x017C  CURRENT_FILTER_5l5h
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER6L6H",              # 0x017D  CURRENT_FILTER_6l6h
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER5NEG6NEG",          # 0x017E  CURRENT_FILTER_5neg6neg
                                       #######################################################
                                       # [161] write HS register to 1 to stop bootstrap
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_HSLS_ACT",
                                       0xFFFF,                                                   # 0x018F  HS1_LS ACT
                                       0xFFFF,                                                   # 0x0190  HS2_LS ACT
                                       0xFFFF,                                                   # 0x0191  HS3_LS ACT
                                       0xFFFF,                                                   # 0x0192  HS4_LS_ACT
                                       0xFFFF,                                                   # 0x0193  HS5_LS_ACT
                                       0xFFFF,                                                   # 0x0194  HS6_LS_ACT
                                       0xFFFF,                                                   # 0x0195  HS7_LS_ACT
                                       #######################################################
                                       # [170] write io dac 0x017F..0x019C
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_IO_DAC",
                                       "RBA_IOEXTFSCSRV_REGINI_BOOST_DAC",                       # 0x017F  BOOST_DAC
                                       "RBA_IOEXTFSCSRV_REGINI_BOOST_DAC_ACCESS",                # 0x0180  BOOST_DAC_ACCESS
                                       "RBA_IOEXTFSCSRV_REGINI_BOOST_FILTER",                    # 0x0181  EOACT
                                       "RBA_IOEXTFSCSRV_REGINI_VDS7_DCDC_CONFIG",                # 0x0182  VDS7_DCDC_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_VDS8_DCDC_CONFIG",                # 0x0183  VDS8_DCDC_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_BATT_RESULT",                     # 0x0184  VDS8_DCDC_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_DAC12_VALUE",                     # 0x0185  DAC12
                                       "RBA_IOEXTFSCSRV_REGINI_DAC34_VALUE",                     # 0x0186  DAC34
                                       "RBA_IOEXTFSCSRV_REGINI_DAC5L5H_VALUE",                   # 0x0187  DAC5l5h
                                       "RBA_IOEXTFSCSRV_REGINI_DAC5NEG_VALUE",                   # 0x0188  DAC5nrg
                                       "RBA_IOEXTFSCSRV_REGINI_DAC6L6H_VALUE",                   # 0x0189  DAC6l6h
                                       "RBA_IOEXTFSCSRV_REGINI_DAC6NEG_VALUE",                   # 0x018A  DAC6neg
                                       "RBA_IOEXTFSCSRV_REGINI_BIAS_CONFIG_PART1",               # 0x018B  BIAS
                                       "RBA_IOEXTFSCSRV_REGINI_BIAS_CONFIG_PART2",               # 0x018C  BIAS
                                       "RBA_IOEXTFSCSRV_REGINI_BOOTSTRAP_CHARGED",               # 0x018D  BOOTSTRAP
                                       "RBA_IOEXTFSCSRV_REGINI_BOOTSTRAP_TIMER",                 # 0x018E  BOOTSTRAP
                                       "RBA_IOEXTFSCSRV_REGINI_HS1_LS_ACT",                      # 0x018F  HS1_LS ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS2_LS_ACT",                      # 0x0180  HS2_LS ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS3_LS_ACT",                      # 0x0181  HS3_LS ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS4_LS_ACT",                      # 0x0192  HS4_LS_ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS5_LS_ACT",                      # 0x0193  HS5_LS_ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS6_LS_ACT",                      # 0x0194  HS6_LS_ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS7_LS_ACT",                      # 0x0195  HS7_LS_ACT
                                       "RBA_IOEXTFSCSRV_REGINI_DAC_SETTLING_TIME",               # 0x0196  Dac Settling time
                                       "RBA_IOEXTFSCSRV_REGINI_OA_OUT1_CONFIG",                  # 0x0197  OA_OUT1
                                       "RBA_IOEXTFSCSRV_REGINI_OA_OUT2_CONFIG",                  # 0x0198  OA_OUT2
                                       "RBA_IOEXTFSCSRV_REGINI_OA_OUT3_CONFIG",                  # 0x0199  OA_OUT2
                                       "RBA_IOEXTFSCSRV_REGINI_MEAS_FUNC1",                      # 0x019A  MEAS_FUNC1
                                       "RBA_IOEXTFSCSRV_REGINI_MEAS_FUNC2",                      # 0x019B  MEAS_FUNC2
                                       "RBA_IOEXTFSCSRV_REGINI_MEAS_FUNC3",                      # 0x019C  MEAS_FUNC3
                                       #######################################################
                                       # [202]
                                       #######################################################
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # Reg sequences  - register initialisation for 3325 A-silicon
                #
                #-----------------------------------------------------------------------------------------------
                RegOLD => [
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- peovide the RX buffer to evaluate the Id
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # Read som essential register
                                       #
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_SELECTION",                        #
                                       "RBA_IOEXTFSCSRV_T1_SELECTION_COMM",                      # select common page
                                       "RBA_IOEXTFSCSRV_T1_RD_MAIN_ERR",                         #
                                       0x0000,                                                   # !!0x01D2 get the actual status
                                       0x0000,                                                   # 0x01D3 check ext clock
                                       0x0000,                                                   # 0x01D4 get int status part1
                                       0x0000,                                                   # 0x01D4 get int status part2
                                       0x0000,                                                   # 0x01D5 read chip id
                                       0x0000,                                                   # 0x01D6 get reset source
                                       "RBA_IOEXTFSCSRV_T1_RD_CLOCK_BACKUP",                     #
                                       0x0000,                                                   # 0x01C7 get clock state (bit0)
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # INIT MAIN CONFIG REGISTER  0x1A0 - 0x1A7
                                       # -filled with the reset values-
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_VIP",
                                       "RBA_IOEXTFSCSRV_REGINI_CLOCK_PRESCALER",                 # 0x01A0 clock prescaler
                                       "RBA_IOEXTFSCSRV_REGINI_FLAGS_DIRECTION",                 # 0x01A1 flags direction
                                       "RBA_IOEXTFSCSRV_REGINI_FLAGS_POLARITY",                  # 0x01A2 flags polarity
                                       "RBA_IOEXTFSCSRV_REGINI_FLAGS_SOURCE ",                   # 0x01A3 flags source
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION_PRESCALER",   # 0x01A4 clock offset comp
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_CONFIG_PART1",             # 0x01A5 driver xconfig
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_CONFIG_PART2",             # 0x01A6 driver xconfig
                                       "(RBA_IOEXTFSCSRV_REGINI_PLL_CONFIG & 0xFFFEu)",          # 0x01A7 PLL config (force 12Mhz)
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # INIT MAIN CONFIG REGISTER  0x1A9 - 0x1AC
                                       # -filled with the reset values-
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_VIP2",
                                       0x000A,                                                   # 0x01A9 SPI config  -  MODE A
                                       "RBA_IOEXTFSCSRV_REGINI_TRACE_START",                     # 0x01AA TRACE_START
                                       "RBA_IOEXTFSCSRV_REGINI_TRACE_STOP",                      # 0x01AB TRACE_STOP
                                       "RBA_IOEXTFSCSRV_REGINI_TRACE_CONFIG",                    # 0x01AC TRACE_CONFIG
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # INIT MAIN CONFIG REGISTER  0x1AE - 0x1AF
                                       # -filled with the reset values-
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_VIP3",
                                       "RBA_IOEXTFSCSRV_REGINI_RESET_BEHAVIOUR",                 # 0x01AE reset beviour
                                       0x0000,                                                   # 0x01AF DEVICE_UNLOCK
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # [0] init channel 1 register (flash enable not activated)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_CH1",
                                       0x0000,                                                   # 0x100  FLASH_ENABLE     not yet activated
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ0_CH1",               # 0x101  CTRL_SEQ0        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ1_CH1",               # 0x102  CTRL_SEQ1        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART1_CH1",      # 0x103  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART2_CH1",      # 0x104  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ0_CH1",             # 0x105  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ1_CH1",             # 0x106  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_CODE_WIDTH_CH1",                  # 0x107  CODE_WIDTH       --> from .rep file
                                    "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_H_CH1OLD",         ######   # 0x108  CHECKSUM_H       --> from .rep file
                                    "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_L_CH1OLD",         ######   # 0x109  CHECKSUM_L       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_ENTRY_POINT_CH1",            # 0x10A  ENTRY_SEQ0       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_ENTRY_POINT_CH1",            # 0x10B  ENTRY_SEQ1       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DIAG_ROUTINE_ADDR_CH1",           # 0x10C  ENTRY_DIAG       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_DISABLE_ROUTINE_ADDR_CH1", # 0x10D  ENTRY_DISABLE    --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SW_INTERRUPT_ROUTINE_ADDR_CH1",   # 0x10E  ENTRY_SW_INT     --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_IRQ_STATUS_CH1",             # 0x10F  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_IRQ_STATUS_CH1",             # 0x110  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_COUNTER34_PRESCALER_CH1",         # 0x111  COUNTER34
                                       "RBA_IOEXTFSCSRV_REGINI_DAC_RXTX_CR_CONFIG_CH1",          # 0x112  CTRL_REG_SPLIT
                                       "RBA_IOEXTFSCSRV_REGINI_UNLOCK_REG_CH1",                  # 0x113  UNLOCK_WORD      clear register
                                       #######################################################
                                       # [21] init channel 2 register (flash enable not activated)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_CH2",
                                       0x0000,                                                   # 0x120  FLASH_ENABLE     not yet activated
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ0_CH2",               # 0x121  CTRL_SEQ0        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ1_CH2",               # 0x122  CTRL_SEQ1        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART1_CH2",      # 0x123  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART2_CH2",      # 0x124  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ0_CH2",             # 0x125  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ1_CH2",             # 0x126  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_CODE_WIDTH_CH2",                  # 0x127  CODE_WIDTH       --> from .rep file
                                    "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_H_CH2OLD",         ######   # 0x128  CHECKSUM_H       --> from .rep file
                                    "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_L_CH2OLD",         ######   # 0x129  CHECKSUM_L       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_ENTRY_POINT_CH2",            # 0x12A  ENTRY_SEQ0       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_ENTRY_POINT_CH2",            # 0x12B  ENTRY_SEQ1       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DIAG_ROUTINE_ADDR_CH2",           # 0x12C  ENTRY_DIAG       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_DISABLE_ROUTINE_ADDR_CH2", # 0x12D  ENTRY_DISABLE    --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SW_INTERRUPT_ROUTINE_ADDR_CH2",   # 0x12E  ENTRY_SW_INT     --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_IRQ_STATUS_CH2",             # 0x12F  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_IRQ_STATUS_CH2",             # 0x120  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_COUNTER34_PRESCALER_CH2",         # 0x121  COUNTER34
                                       "RBA_IOEXTFSCSRV_REGINI_DAC_RXTX_CR_CONFIG_CH2",          # 0x122  CTRL_REG_SPLIT
                                       "RBA_IOEXTFSCSRV_REGINI_UNLOCK_REG_CH2",                  # 0x123  UNLOCK_WORD      clear register
                                       #######################################################
                                       # [42] init channel 3 register (flash enable not activated)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_CH3",
                                       0x0000,                                                   # 0x140  FLASH_ENABLE     not yet activated
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ0_CH3",               # 0x141  CTRL_SEQ0        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_CTRL_REG_SEQ1_CH3",               # 0x142  CTRL_SEQ1        clear register
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART1_CH3",      # 0x143  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART2_CH3",      # 0x144  START_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ0_CH3",             # 0x145  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_STATUS_REG_SEQ1_CH3",             # 0x146  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_CODE_WIDTH_CH3",                  # 0x147  CODE_WIDTH       --> from .rep file
                                    "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_H_CH3OLD",         ######   # 0x148  CHECKSUM_H       --> from .rep file
                                    "RBA_IOEXTFSCSRV_REGINI_CHECKSUM_L_CH3OLD",         ######   # 0x149  CHECKSUM_L       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_ENTRY_POINT_CH3",            # 0x14A  ENTRY_SEQ0       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_ENTRY_POINT_CH3",            # 0x14B  ENTRY_SEQ1       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DIAG_ROUTINE_ADDR_CH3",           # 0x14C  ENTRY_DIAG       --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_DRIVER_DISABLE_ROUTINE_ADDR_CH3", # 0x14D  ENTRY_DISABLE    --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SW_INTERRUPT_ROUTINE_ADDR_CH3",   # 0x14E  ENTRY_SW_INT     --> from .rep file
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ0_IRQ_STATUS_CH3",             # 0x14F  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_SEQ1_IRQ_STATUS_CH3",             # 0x140  nothing - read only
                                       "RBA_IOEXTFSCSRV_REGINI_COUNTER34_PRESCALER_CH3",         # 0x141  COUNTER34
                                       "RBA_IOEXTFSCSRV_REGINI_DAC_RXTX_CR_CONFIG_CH3",          # 0x142  CTRL_REG_SPLIT
                                       "RBA_IOEXTFSCSRV_REGINI_UNLOCK_REG_CH3",                  # 0x143  UNLOCK_WORD      clear register
                                       #######################################################
                                       # [63] write Low side register  0x01C0 to 0x01D7
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_LS",
                                       "RBA_IOEXTFSCSRV_REGINI_LS1_DIAG_CONFIG1",                # 0x01C0  LS1_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS1_DIAG_CONFIG2",                # 0x01C1  LS1_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS1_OUTPUT_CONFIG",               # 0x01C2  LS1_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS2_DIAG_CONFIG1",                # 0x01C3  LS2_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS2_DIAG_CONFIG2",                # 0x01C4  LS2_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS2_OUTPUT_CONFIG",               # 0x01C5  LS2_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS3_DIAG_CONFIG1",                # 0x01C6  LS3_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS3_DIAG_CONFIG2",                # 0x01C7  LS3_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS3_OUTPUT_CONFIG",               # 0x01C8  LS3_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS4_DIAG_CONFIG1",                # 0x01C9  LS4_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS4_DIAG_CONFIG2",                # 0x01CA  LS4_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS4_OUTPUT_CONFIG",               # 0x01CB  LS4_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS5_DIAG_CONFIG1",                # 0x01CC  LS5_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS5_DIAG_CONFIG2",                # 0x01CD  LS5_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS5_OUTPUT_CONFIG",               # 0x01CE  LS5_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS6_DIAG_CONFIG1",                # 0x01CF  LS6_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS6_DIAG_CONFIG2",                # 0x01D0  LS6_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS6_OUTPUT_CONFIG",               # 0x01D1  LS6_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS7_DIAG_CONFIG1",                # 0x01D2  LS7_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS7_DIAG_CONFIG2",                # 0x01D3  LS7_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS7_OUTPUT_CONFIG",               # 0x01D4  LS7_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_LS8_DIAG_CONFIG1",                # 0x01D5  LS8_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_LS8_DIAG_CONFIG2",                # 0x01D6  LS8_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_LS8_OUTPUT_CONFIG",               # 0x01D7  LS8_OUT
                                       #######################################################
                                       # [88] write High side register  0x01D8 to 0x01EC
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_HS",
                                       "RBA_IOEXTFSCSRV_REGINI_HS1_DIAG_CONFIG1",                # 0x01D8  HS1_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS1_DIAG_CONFIG2",                # 0x01D9  HS1_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS1_OUTPUT_CONFIG",               # 0x01DA  HS1_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS2_DIAG_CONFIG1",                # 0x01DB  HS2_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS2_DIAG_CONFIG2",                # 0x01DC  HS2_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS2_OUTPUT_CONFIG",               # 0x01DD  HS2_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS3_DIAG_CONFIG1",                # 0x01DE  HS3_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS3_DIAG_CONFIG2",                # 0x01DF  HS3_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS3_OUTPUT_CONFIG",               # 0x01E0  HS3_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS4_DIAG_CONFIG1",                # 0x01E1  HS4_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS4_DIAG_CONFIG2",                # 0x01E2  HS4_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS4_OUTPUT_CONFIG",               # 0x01E3  HS4_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS5_DIAG_CONFIG1",                # 0x01E4  HS5_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS5_DIAG_CONFIG2",                # 0x01E5  HS5_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS5_OUTPUT_CONFIG",               # 0x01E6  HS5_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS6_DIAG_CONFIG1",                # 0x01E7  HS6_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS6_DIAG_CONFIG2",                # 0x01E8  HS6_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS6_OUTPUT_CONFIG",               # 0x01E9  HS6_OUT
                                       "RBA_IOEXTFSCSRV_REGINI_HS7_DIAG_CONFIG1",                # 0x01EA  HS7_DIAG1
                                       "RBA_IOEXTFSCSRV_REGINI_HS7_DIAG_CONFIG2",                # 0x01EB  HS7_DIAG2
                                       "RBA_IOEXTFSCSRV_REGINI_HS7_OUTPUT_CONFIG",               # 0x01EC  HS7_OUT
                                       #######################################################
                                       # [111] write DIAGNOSIS_OPTION 0x01FF
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_DIAGNOSIS_OPTION",
                                       "RBA_IOEXTFSCSRV_REGINI_DIAGNOSIS_OPTION",                # 0x01FF  DIAG_OPTION
                                       #######################################################
                                       # [114] write io register 0x0154..0x0170
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_IO",
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH1_PART1",         # 0x0154  SENS_SEQ0CH1
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH1_PART2",         # 0x0155  SENS_SEQ0CH1
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH1_PART1",         # 0x0156  SENS_SEQ1CH1
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH1_PART2",         # 0x0157  SENS_SEQ1CH1
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH2_PART1",         # 0x0158  SENS_SEQ0CH2
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH2_PART2",         # 0x0159  SENS_SEQ0CH2
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH2_PART1",         # 0x015A  SENS_SEQ1CH2
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH2_PART2",         # 0x015B  SENS_SEQ1CH2
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH3_PART1",         # 0x015C  SENS_SEQ0CH3
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ0_CH3_PART2",         # 0x015D  SENS_SEQ0CH3
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH3_PART1",         # 0x015E  SENS_SEQ1CH3
                                       "RBA_IOEXTFSCSRV_REGINI_FBK_SENS_SEQ1_CH3_PART2",         # 0x015F  SENS_SEQ1CH3
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ0_CH1",                # 0x0160  OUT_SEQ0CH1
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ1_CH1",                # 0x0161  OUT_SEQ1CH1
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ0_CH2",                # 0x0162  OUT_SEQ0CH2
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ1_CH2",                # 0x0163  OUT_SEQ1CH2
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ0_CH3",                # 0x0164  OUT_SEQ0CH3
                                       "RBA_IOEXTFSCSRV_REGINI_OUT_ACC_SEQ1_CH3",                # 0x0165  OUT_SEQ1CH3
                                       "RBA_IOEXTFSCSRV_REGINI_CUR_BLOCK_ACCESS_PART1",          # 0x0166  CURRENT_ACCESS_1
                                       "RBA_IOEXTFSCSRV_REGINI_CUR_BLOCK_ACCESS_PART2",          # 0x0167  CURRENT_ACCESS_2
                                       "RBA_IOEXTFSCSRV_REGINI_CUR_BLOCK_ACCESS_PART3",          # 0x0168  CURRENT_ACCESS_3
                                       "RBA_IOEXTFSCSRV_REGINI_FW_LINK",                         # 0x0169  fw_link
                                       "RBA_IOEXTFSCSRV_REGINI_FW_EXT_REQ",                      # 0x016A  fw_ext_req
                                       "RBA_IOEXTFSCSRV_REGINI_VDS_THRESHOLD_HS_PART1",          # 0x016B  THRESHOLD_VDS_HS
                                       "RBA_IOEXTFSCSRV_REGINI_VDS_THRESHOLD_HS_PART2",          # 0x016C  THRESHOLD_VDS_HS
                                       "RBA_IOEXTFSCSRV_REGINI_VSRC_THRESHOLD_HS_PART1",         # 0x016D  THRESHOLD_VSRC
                                       "RBA_IOEXTFSCSRV_REGINI_VSRC_THRESHOLD_HS_PART2",         # 0x016E  THRESHOLD_VSRC
                                       "RBA_IOEXTFSCSRV_REGINI_VDS_THRESHOLD_LS_PART1",          # 0x016F  THRESHOLD_VDS_LS1
                                       "RBA_IOEXTFSCSRV_REGINI_VDS_THRESHOLD_LS_PART2",          # 0x0170  THRESHOLD_VDS_LS2
                                       #######################################################
                                       # [145] write io io2 0x0171..0x017E
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_IO2",
                                       "RBA_IOEXTFSCSRV_REGINI_HS_SLEWRATE",                     # 0x0171  SLEWRATE_HS
                                       "RBA_IOEXTFSCSRV_REGINI_LS_SLEWRATE_PART1",               # 0x0172  SLEWRATE_LS
                                       "RBA_IOEXTFSCSRV_REGINI_LS_SLEWRATE_PART2",               # 0x0173  SLEWRATE_LS
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION12",           # 0x0174  CURRENT_OFFSET_1_2
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION34",           # 0x0175  CURRENT_OFFSET_3_4
                                       "RBA_IOEXTFSCSRV_REGINI_OFFSET_COMPENSATION56",           # 0x0176  CURRENT_OFFSET_5_6
                                       "RBA_IOEXTFSCSRV_REGINI_ADC12_RESULT",                    # 0x0177  CURRENT_ADC_1
                                       "RBA_IOEXTFSCSRV_REGINI_ADC34_RESULT",                    # 0x0178  CURRENT_ADC_2
                                       "RBA_IOEXTFSCSRV_REGINI_ADC56_RESULT",                    # 0x0179  CURRENT_ADC_3
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER12",                # 0x017A  CURRENT_FILTER_12
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER34",                # 0x017B  CURRENT_FILTER_34
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER5L5H",              # 0x017C  CURRENT_FILTER_5l5h
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER6L6H",              # 0x017D  CURRENT_FILTER_6l6h
                                       "RBA_IOEXTFSCSRV_REGINI_CURRENT_FILTER5NEG6NEG",          # 0x017E  CURRENT_FILTER_5neg6neg
                                       #######################################################
                                       # [161] write HS register to 1 to stop bootstrap
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_HSLS_ACT",
                                       0xFFFF,                                                   # 0x018F  HS1_LS ACT
                                       0xFFFF,                                                   # 0x0190  HS2_LS ACT
                                       0xFFFF,                                                   # 0x0191  HS3_LS ACT
                                       0xFFFF,                                                   # 0x0192  HS4_LS_ACT
                                       0xFFFF,                                                   # 0x0193  HS5_LS_ACT
                                       0xFFFF,                                                   # 0x0194  HS6_LS_ACT
                                       0xFFFF,                                                   # 0x0195  HS7_LS_ACT
                                       #######################################################
                                       # [170] write io dac 0x017F..0x019C
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_IO_DAC",
                                       "RBA_IOEXTFSCSRV_REGINI_BOOST_DAC",                       # 0x017F  BOOST_DAC
                                       "RBA_IOEXTFSCSRV_REGINI_BOOST_DAC_ACCESS",                # 0x0180  BOOST_DAC_ACCESS
                                       "RBA_IOEXTFSCSRV_REGINI_BOOST_FILTER",                    # 0x0181  EOACT
                                       "RBA_IOEXTFSCSRV_REGINI_VDS7_DCDC_CONFIG",                # 0x0182  VDS7_DCDC_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_VDS8_DCDC_CONFIG",                # 0x0183  VDS8_DCDC_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_BATT_RESULT",                     # 0x0184  VDS8_DCDC_CONFIG
                                       "RBA_IOEXTFSCSRV_REGINI_DAC12_VALUE",                     # 0x0185  DAC12
                                       "RBA_IOEXTFSCSRV_REGINI_DAC34_VALUE",                     # 0x0186  DAC34
                                       "RBA_IOEXTFSCSRV_REGINI_DAC5L5H_VALUE",                   # 0x0187  DAC5l5h
                                       "RBA_IOEXTFSCSRV_REGINI_DAC5NEG_VALUE",                   # 0x0188  DAC5nrg
                                       "RBA_IOEXTFSCSRV_REGINI_DAC6L6H_VALUE",                   # 0x0189  DAC6l6h
                                       "RBA_IOEXTFSCSRV_REGINI_DAC6NEG_VALUE",                   # 0x018A  DAC6neg
                                       "RBA_IOEXTFSCSRV_REGINI_BIAS_CONFIG_PART1",               # 0x018B  BIAS
                                       "RBA_IOEXTFSCSRV_REGINI_BIAS_CONFIG_PART2",               # 0x018C  BIAS
                                       "RBA_IOEXTFSCSRV_REGINI_BOOTSTRAP_CHARGED",               # 0x018D  BOOTSTRAP
                                       "RBA_IOEXTFSCSRV_REGINI_BOOTSTRAP_TIMER",                 # 0x018E  BOOTSTRAP
                                       "RBA_IOEXTFSCSRV_REGINI_HS1_LS_ACT",                      # 0x018F  HS1_LS ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS2_LS_ACT",                      # 0x0180  HS2_LS ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS3_LS_ACT",                      # 0x0181  HS3_LS ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS4_LS_ACT",                      # 0x0192  HS4_LS_ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS5_LS_ACT",                      # 0x0193  HS5_LS_ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS6_LS_ACT",                      # 0x0194  HS6_LS_ACT
                                       "RBA_IOEXTFSCSRV_REGINI_HS7_LS_ACT",                      # 0x0195  HS7_LS_ACT
                                       "RBA_IOEXTFSCSRV_REGINI_DAC_SETTLING_TIME",               # 0x0196  Dac Settling time
                                       "RBA_IOEXTFSCSRV_REGINI_OA_OUT1_CONFIG",                  # 0x0197  OA_OUT1
                                       "RBA_IOEXTFSCSRV_REGINI_OA_OUT2_CONFIG",                  # 0x0198  OA_OUT2
                                       "RBA_IOEXTFSCSRV_REGINI_OA_OUT3_CONFIG",                  # 0x0199  OA_OUT2
                                       "RBA_IOEXTFSCSRV_REGINI_MEAS_FUNC1",                      # 0x019A  MEAS_FUNC1
                                       "RBA_IOEXTFSCSRV_REGINI_MEAS_FUNC2",                      # 0x019B  MEAS_FUNC2
                                       "RBA_IOEXTFSCSRV_REGINI_MEAS_FUNC3",                      # 0x019C  MEAS_FUNC3
                                       #######################################################
                                       # [202]
                                       #######################################################
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # Co1/Co2/Co3 - will be added later device specific if the area created in the ....microcode.pm
                #
                #-----------------------------------------------------------------------------------------------
                #-----------------------------------------------------------------------------------------------
                # CLK sequences  -  switch to external clock (if configured)
                #
                #-----------------------------------------------------------------------------------------------
                Clk => [
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "NO",
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # INIT clock - start the external clock (hopefully)
                                       #########################################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_SELECTION",                        #
                                       "RBA_IOEXTFSCSRV_T1_SELECTION_COMM",                      # select common page
                                       "RBA_IOEXTFSCSRV_T1_WR_CLOCK_BACKUP",                     # 0x01C7 Backup clock
                                       "RBA_IOEXTFSCSRV_REGINI_BACKUP_CLOCK_STATUS",             #
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # EXE sequences
                #
                #-----------------------------------------------------------------------------------------------
                Exe => [
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ "RBA_IOEXTFSCSRV_T1_WR_SELECTION",                        #
                                       "RBA_IOEXTFSCSRV_T1_SELECTION_COMM",                      # select common page
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ "RBA_IOEXTFSCSRV_T1_WR_PLL_CONFIG",                       #
                                       "RBA_IOEXTFSCSRV_REGINI_PLL_CONFIG",                      # 0x01A7 PLL config
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # START channel 1
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_FLASH_ENABLE_CH1",
                                       "RBA_IOEXTFSCSRV_REGINI_FLASH_ENABLE_CH1",                # -> default no start
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # START channel 2
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_FLASH_ENABLE_CH2",
                                       "RBA_IOEXTFSCSRV_REGINI_FLASH_ENABLE_CH2",                #  -> default no start
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # START channel 3
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_FLASH_ENABLE_CH3",
                                       "RBA_IOEXTFSCSRV_REGINI_FLASH_ENABLE_CH3",                #  -> default no start
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # write SPI mode (A or B) and timeout
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_SPI",
                                       "RBA_IOEXTFSCSRV_REGINI_SPI_CONFIG",                      # setp spi mode
                                     ],
                          },
                          { Prio  => 0,
                            usage => "iniTime",
                            RxLoc => "RAM",  # <- provide the RX buffer for rba_IoExtFscSrv_CheckPmErrorIni
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # write LOCK mode (nomaly locked after exe)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_DEVICE_LOCK",
                                       "RBA_IOEXTFSCSRV_REGINI_DEVICE_LOCK",                     # default
                                     ],
                          },
                       ],

                #-----------------------------------------------------------------------------------------------
                # Status sequence used in the 10 ms schedule (to now chip status)
                #
                # channel 1   : FIX and needed to get information which is required for the drven interface
                # channel 2   : FIX and needed to get information which is required for the perimon interface
                # channel 3   : FIX and needed to get information which is required for the LOSCLK interface
                # channel 4   : read channel status  can be used to debug
                # channel 5   : read channel status  can be used to debug
                # channel 6   : read channel status  can be used to debug
                #
                # !! in case we use the Spi mode A the jobs will be merged into one large job later on
				#    this will bring less interrupts during SPI transmission
				#    but also less SPI supervision
                #    the access to the data is also adapted in c-code
                #-----------------------------------------------------------------------------------------------
                Sta => [
                          { Prio  => 0,
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "RAM",  # RAM - fix for voltage errors
                            TxVal => [ #######################################################
                                       # READ general driver status !!! --> FIX located to first channel(for Verr)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_RD_DRIVER_STATUS", # read driver status
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",    # 0x1d2 - driver status
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "RAM",  # RAM - fix for PERIMON
                            TxVal => [ #######################################################
                                       # READ spi config !!! --> FIX located to second channel(for perimon)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_RD_SPI_CONFIG",    # read spi_config
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",    # 0x1c8 - spi_config
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "RAM",  # RAM - fix for LOSSCLK
                            TxVal => [ #######################################################
                                       # READ spi config !!! --> FIX located to third channel(for lossclk)
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_RD_CLOCK_BACKUP",  # read backup clock status
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",       # 0x1c8 - spi_config
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "RAM",  # RAM - fix debug feature
                            TxVal => [ #######################################################
                                       # READ channel1 flash enable
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_RD_FLASH_ENABLE_CH1",
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",    # 0x100 - flash_enable channel1
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "RAM",  # RAM - fix debug feature
                            TxVal => [ #######################################################
                                       # READ channel2 flash enable
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_RD_FLASH_ENABLE_CH2",
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",    # 0x120 - flash_enable channel2
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "RAM",  # RAM - fix debug feature
                            TxVal => [ #######################################################
                                       # READ channel3 flash enable
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_RD_FLASH_ENABLE_CH3",
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",    # 0x120 - flash_enable channel3
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # StartReg sequence will be generated for each device/channel
                #
                # !! in case we do not lock the register the first and the last job will be deleted later on
				#    this will bring less interrupts during SPI transmission
				#    but also less Register security
                #    than the access to the data is also adapted in c-code
                #-----------------------------------------------------------------------------------------------
                St1 => [
                          { Prio  => 0,
                            RxLoc => "NO",
                            TxLoc => "RAM",  # RAm because the complete sequence msut locate in the same locaten
                            TxVal => [ #######################################################
                                       # Unlock register - deleted later on in case of no RegLock
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_DEVICE_UNLOCK",    #
                                       "RBA_IOEXTFSCSRV_T1_UNLOCK_DEVICE_WORD",  #
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # <- provide the RX buffer for the callback
                            TxLoc => "RAM",  # hold TX buffer in ram
                            TxVal => [ #######################################################
                                       # write start config register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_START_CONFIG_CH1", #
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART1_CH1",      #
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART2_CH1",      #
                                     ],
                          },
                          { Prio  => 0,
                            ClBck => "rba_IoExtFscSrv_Str_Callback ( </DEV/>u , 1u )",  # callback at end of sequence
                            RxLoc => "NO",
                            TxLoc => "RAM",  # RAM because the complete sequence must locate in the same locaten
                            TxVal => [ #######################################################
                                       # lock the register again - deleted later on in case of no RegLock
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_DEVICE_LOCK",
                                       "RBA_IOEXTFSCSRV_REGINI_DEVICE_LOCK",
                                     ],
                          },
                       ],
                St2 => [
                          { Prio  => 0,
                            RxLoc => "NO",
                            TxLoc => "RAM",  # RAM because the complete sequence must locate in the same locaten
                            TxVal => [ #######################################################
                                       # Unlock register - deleted later on in case of no RegLock
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_DEVICE_UNLOCK",    #
                                       "RBA_IOEXTFSCSRV_T1_UNLOCK_DEVICE_WORD",  #
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # <- provide the RX buffer for the callback
                            TxLoc => "RAM",  # hold TX buffer in ram
                            TxVal => [ #######################################################
                                       # write start config register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_START_CONFIG_CH2", #
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART1_CH2",      #
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART2_CH2",      #
                                     ],
                          },
                          { Prio  => 0,
                            ClBck => "rba_IoExtFscSrv_Str_Callback ( </DEV/>u , 2u )",  # callback at end of sequence
                            RxLoc => "NO",
                            TxLoc => "RAM",  # RAM because the complete sequence must locate in the same locaten
                            TxVal => [ #######################################################
                                       # lock the register again - deleted later on in case of no RegLock
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_DEVICE_LOCK",
                                       "RBA_IOEXTFSCSRV_REGINI_DEVICE_LOCK",
                                     ],
                          },
                       ],
                St3 => [
                          { Prio  => 0,
                            RxLoc => "NO",
                            TxLoc => "RAM",  # RAM because the complete sequence must locate in the same locaten
                            TxVal => [ #######################################################
                                       # Unlock register - deleted later on in case of no RegLock
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_DEVICE_UNLOCK",    #
                                       "RBA_IOEXTFSCSRV_T1_UNLOCK_DEVICE_WORD",  #
                                     ],
                          },
                          { Prio  => 0,
                            RxLoc => "RAM",  # <- provide the RX buffer for the callback
                            TxLoc => "RAM",  # hold TX buffer in ram
                            TxVal => [ #######################################################
                                       # write start config register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_START_CONFIG_CH3", #
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART1_CH3",      #
                                       "RBA_IOEXTFSCSRV_REGINI_START_CONFIG_REG_PART2_CH3",      #
                                     ],
                          },
                          { Prio  => 0,
                            ClBck => "rba_IoExtFscSrv_Str_Callback ( </DEV/>u , 3u )",  # callback at end of sequence
                            RxLoc => "NO",
                            TxLoc => "RAM",  # RAM because the complete sequence must locate in the same locaten
                            TxVal => [ #######################################################
                                       # lock the register again - deleted later on in case of no RegLock
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_WR_DEVICE_LOCK",
                                       "RBA_IOEXTFSCSRV_REGINI_DEVICE_LOCK",
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # drive enable status
                #
                #-----------------------------------------------------------------------------------------------
                Dve => [
                          { Prio  => 0,
                            ClBck => "rba_IoExtFscSrv_Dve_Callback ( </DEV/>u )",  # callback at end of sequence
                            RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                            TxLoc => "ROM",
                            TxVal => [ #######################################################
                                       # READ driver status register
                                       #######################################################
                                       "RBA_IOEXTFSCSRV_T1_RD_DRIVER_STATUS",    #
                                       "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",
                                     ],
                          },
                       ],
                #-----------------------------------------------------------------------------------------------
                # register monitoring (probably deleted in case of not activated)
                #
                #-----------------------------------------------------------------------------------------------
                RegMon => [
                              { Prio  => 0,
                                RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                                TxLoc => "RAM",  # provide the TX buffer to evaluate the data
                                TxVal => [ #######################################################
                                           # READ user defined register  deleted later on in case of no RegMon
                                           #######################################################
                                           "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",    # sequence will be setup during runtime
                                           "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",
                                         ],
                              },
                          ],

            } # master_h =>
        } # type eMGS3325 =>
    ); # my %Dev_h =

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

    my $hFileMethod_s = "";
    my $hFileSpi_s    = "";

    my $cFileMethod_s = "";
    my $cFileSpi_s    = "";

    my $fileR_s       = "";
    my $danger_s      = "";

    my $hFileCod_s    = "/*-----------------------------------------------------------------------------------------*/\n".
                        "/*  Interrupt related routines                                                             */\n".
                        "/*-----------------------------------------------------------------------------------------*/\n";
    my $hFileExt_s    = "";

    my $cFileCod_s    = "";
    my $cFileDec_s    = "";
    my $cFileInc_s    = "";

    ########################################################################################
    #
    #  collect rba_IoExtFscSrv_Method
    #
    #  U   U  SSS  EEEEE RRRR        M   M EEEEE TTTTT H    H  OOO  DDD    SSS
    #  U   U S     E     R   R       MM MM E       T   H    H O   O D  D  S
    #  U   U S     E     R   R       M M M E       T   H    H O   O D   D S
    #  U   U  SSS  EEE   RRRR   ===  M   M EEE     T   HHHHHH O   O D   D  SSS
    #  U   U     S E     R R         M   M E       T   H    H O   O D   D     S
    #  U   U     S E     R  R        M   M E       T   H    H O   O D  D      S
    #   UUU   SSS  EEEEE R   R       M   M EEEEE   T   H    H  OOO  DDD    SSS
    #
    ########################################################################################

    #-------------------------------------------------------------------------------------------
    # collect all methods from configuration
    #-------------------------------------------------------------------------------------------
    my $CfgIdx_s = 0;
    foreach my $currentCfg_ph (sort { $a->{rba_IoExtFscSrv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscSrv_ConfigSet__KEY}{content} } @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}})
    {
        foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Seq}})
        {
            my $DevChSeq_s = uc $currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content};

            $DevChSeq_s =~ m/DEV(\d+)/;
            my $dev_s = $1;

            my $type_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};
            #---------------------------------------------------------------------------------------
            #  collect the methods
            #---------------------------------------------------------------------------------------
            if (exists $currentSeq_ph->{rba_IoExtFscSrv_Method})
            {
                foreach my $currentMethod_ph (sort { $a->{rba_IoExtFscSrv_Method__KEY}{content} cmp $b->{rba_IoExtFscSrv_Method__KEY}{content} } @{$currentSeq_ph->{rba_IoExtFscSrv_Method}})
                {
                    #---------------------------------------------------------------------------------------
                    #  get name of configuration source
                    #---------------------------------------------------------------------------------------
                    my $module_s = "no_info";
                    if (exists $currentMethod_ph->{Module})
                    {
                        $module_s = $currentMethod_ph->{Module};
                    }
                    my $fileref_s = "no_info";
                    if (exists $currentMethod_ph->{FileRef})
                    {
                        $fileref_s = $currentMethod_ph->{FileRef};
                    }

                    my $MethodName_s = $currentMethod_ph->{rba_IoExtFscSrv_Method__KEY}{content};
                    # check name against blanks
                    if ($MethodName_s =~ m/\s/)
                    {
                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Spi.pm)                               \n". ### error
                                           "#                                                              \n". ### error
                                           "# XML-Tag rba_IoExtFscSrv_Diag hold blanks                     \n". ### error
                                           "#                                                              \n". ### error
                                           "# wrong content >".$MethodName_s."<                            \n". ### error
                                           "#                                                              \n". ### error
                                           "# CfgSet            : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." \n". ### error
                                           "# Sequencer         :".$DevChSeq_s."                           \n". ### error
                                           "# Module            :".$module_s."                             \n". ### error
                                           "# File              :".$fileref_s."                            \n". ### error
                                           "#                                                              \n"  ### error
                                          );                                                                    ### error
                    }

                    #-----------------------------------------------------------------------------------
                    #  check buffer name
                    #-----------------------------------------------------------------------------------
                    my $MethodBufferName_s = $MethodName_s."_BUF";
                    if (exists $currentMethod_ph->{rba_IoExtFscSrv_MethodBufName})
                    {
                        $MethodBufferName_s = $currentMethod_ph->{rba_IoExtFscSrv_MethodBufName}{content};
                    }

                    #-----------------------------------------------------------------------------------
                    #  check buffer file
                    #-----------------------------------------------------------------------------------
                    my $MethodBufferHeaderfile_s = $MethodName_s.".h";
                    if (exists $currentMethod_ph->{rba_IoExtFscSrv_MethodBufFile})
                    {
                        $MethodBufferHeaderfile_s = $currentMethod_ph->{rba_IoExtFscSrv_MethodBufFile}{content};
                    }
                    if ($MethodBufferHeaderfile_s eq "")
                    {
                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Spi.pm)                               \n". ### error
                                           "#                                                              \n". ### error
                                           "# rba_IoExtFscSrv_MethodBufFile  hold wrong value              \n". ### error
                                           "# the filename must not be blank                               \n". ### error
                                           "#                                                              \n". ### error
                                           "# wrong content >".$MethodBufferHeaderfile_s."<                \n". ### error
                                           "#                                                              \n". ### error
                                           "# currently parsing :                                          \n". ### error
                                           "# CfgSet            : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." \n". ### error
                                           "# Sequencer         : ".$DevChSeq_s."                          \n". ### error
                                           "# module description: ".$module_s."                            \n". ### error
                                           "# configuration file: ".$fileref_s."                           \n". ### error
                                           "# SPIMETHOD         : ".$MethodName_s."                        \n"  ### error
                                          );                                                                    ### error
                    }

                    if ( exists $DB_ph->{includeFiles}{$MethodBufferHeaderfile_s} )
                    {
                        $DB_ph->{includeFiles}{$MethodBufferHeaderfile_s} += 1 ;
                    }
                    else
                    {
                        $DB_ph->{includeFiles}{$MethodBufferHeaderfile_s} = 1;
                    }

                    #-----------------------------------------------------------------------------------
                    #  check direction ( mandatory configuration tag )
                    #-----------------------------------------------------------------------------------
                    my $MethodCmd_s;
                    if    ((lc $currentMethod_ph->{rba_IoExtFscSrv_MethodDir}{content} ) eq "read"  )
                    {
                        $MethodCmd_s = "RBA_IOEXTFSCSRV_RD_DRAM";
                    }
                    elsif ((lc $currentMethod_ph->{rba_IoExtFscSrv_MethodDir}{content} ) eq "write" )
                    {
                        $MethodCmd_s = "RBA_IOEXTFSCSRV_WR_DRAM";
                    }
                    else
                    {
                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Spi.pm)                               \n". ### error
                                           "#                                                              \n". ### error
                                           "# rba_IoExtFscSrv_MethodDir  hold wrong value                  \n". ### error
                                           "# wrong value       : ".$currentMethod_ph->{rba_IoExtFscSrv_MethodDir}{content}."<\n".
                                           "# allowed values    : read ( to read data from device )        \n". ### error
                                           "#                     write( to write date to device )         \n". ### error
                                           "#                                                              \n". ### error
                                           "# currently parsing :                                          \n". ### error
                                           "# CfgSet            : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." \n". ### error
                                           "# Sequencer         : ".$DevChSeq_s."                          \n". ### error
                                           "# module description: ".$module_s."                            \n". ### error
                                           "# configuration file: ".$fileref_s."                           \n". ### error
                                           "# SPIMETHOD         : ".$MethodName_s."                        \n"  ### error
                                          );                                                                    ### error
                    }

                    #---------------------------------------------------------------------------------------
                    #  check length
                    #---------------------------------------------------------------------------------------
                    my $MethodTransLen_s = 1;       #default value
                    if (exists $currentMethod_ph->{rba_IoExtFscSrv_MethodNbr})
                    {
                        $MethodTransLen_s = $currentMethod_ph->{rba_IoExtFscSrv_MethodNbr}{content};
                    }

                    if ($MethodTransLen_s == 0)
                    {
                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Spi.pm)                               \n". ### error
                                           "#                                                              \n". ### error
                                           "# rba_IoExtFscSrv_MethodNbr  hold wrong value                  \n". ### error
                                           "# the buffer length must not be 0                              \n". ### error
                                           "#                                                              \n". ### error
                                           "# currently parsing :                                          \n". ### error
                                           "# CfgSet            : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." \n". ### error
                                           "# Sequencer         : ".$DevChSeq_s."                          \n". ### error
                                           "# module description: ".$module_s."                            \n". ### error
                                           "# configuration file: ".$fileref_s."                           \n". ### error
                                           "# SPIMETHOD         : ".$MethodName_s."                        \n"  ### error
                                          );                                                                    ### error
                    }

                    #---------------------------------------------------------------------------------------
                    #  check prio ( optional configuration tag [NORMAL,high] )
                    #  normal --> SPI prio 0 (default)
                    #  high   --> SPI prio 1
                    # ( SPI prio 2,3 must not be used)
                    #---------------------------------------------------------------------------------------
                    my $MethodPrio_s    = "normal";
                    if (exists $currentMethod_ph->{rba_IoExtFscSrv_MethodPrio})
                    {
                        $MethodPrio_s = $currentMethod_ph->{rba_IoExtFscSrv_MethodPrio}{content};
                    }

                    my $MethodSpiPrio_s;
                    if    ( $MethodPrio_s eq "normal"  )
                    {
                        $MethodSpiPrio_s = 0; # value given by SPI for lowest priority
                    }
                    elsif ( $MethodPrio_s eq "high" )
                    {
                        $MethodSpiPrio_s = 1; # value given by SPI for next prio
                    }
                    else
                    {
                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Spi.pm)                               \n". ### error
                                           "#                                                              \n". ### error
                                           "# rba_IoExtFscSrv_MethodPrio  hold wrong value                 \n". ### error
                                           "# wrong value       : ".$currentMethod_ph->{rba_IoExtFscSrv_MethodPrio}{content}."<\n".
                                           "# allowed values    : normal ( default )                       \n". ### error
                                           "#                     high                                     \n". ### error
                                           "#                                                              \n". ### error
                                           "# currently parsing :                                          \n". ### error
                                           "# CfgSet            : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." \n". ### error
                                           "# Sequencer         : ".$DevChSeq_s."                          \n". ### error
                                           "# module description: ".$module_s."                            \n". ### error
                                           "# configuration file: ".$fileref_s."                           \n". ### error
                                           "# SPIMETHOD         : ".$MethodName_s."                        \n"  ### error
                                          );                                                                    ### error
                    }

                    #---------------------------------------------------------------------------------------
                    #  avoid double config
                    #---------------------------------------------------------------------------------------
                    if (exists $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s})
                    {
                        if (    ( !( exists $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Seq}  ) )
                             && (    ( $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{BufName} ne $MethodBufferName_s       )
                                  || ( $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{BufFile} ne $MethodBufferHeaderfile_s )
                                  || ( $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Cmd}     ne $MethodCmd_s              )
                                  || ( $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Length}  != $MethodTransLen_s         )
                                  || ( $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Device}  != $dev_s                    )
                                  || ( $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Prio}    != $MethodSpiPrio_s          )
                                 )
                           )
                        {
                            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Spi.pm)                               \n". ### error
                                               "#                                                              \n". ### error
                                               "# double defined rba_IoExtFscSrv_Method__KEY  >".$MethodName_s."< \n".
                                               "# CfgSet            : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." \n". ### error
                                               "# Sequencer         : ".$DevChSeq_s."                          \n". ### error
                                               "#                                                              \n". ### error
                                               "# currently parsing :                                          \n". ### error
                                               "# module description: ".$module_s."                            \n". ### error
                                               "# configuration file: ".$fileref_s."                           \n". ### error
                                               "#                                                              \n". ### error
                                               "# double configuration :                                       \n". ### error
                                               "# module description: ".$DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Module}."  \n".
                                               "# configuration file: ".$DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{FileRef}." \n"
                                              );                                                                    ### error
                        }
                    }

                    #---------------------------------------------------------------------------------------
                    #  collect method configuration data in database
                    #---------------------------------------------------------------------------------------
                    $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Module}  = $module_s;
                    $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{FileRef} = $fileref_s;
                    $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{BufName} = $MethodBufferName_s;
                    $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{BufFile} = $MethodBufferHeaderfile_s;
                    $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Cmd}     = $MethodCmd_s;
                    $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Length}  = $MethodTransLen_s;
                    $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Seq}     = $DevChSeq_s;
                    $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Device}  = $dev_s;
                    $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Prio}    = $MethodSpiPrio_s;
                } #foreach my $currentMethod_ph (sort { $a->{rba_IoExtFscSrv_Method__KEY}{content} cmp $b->{rba_IoExtFscSrv_Method__KEY}{content} } @{$currentDev_ph->{rba_IoExtFscSrv_Method}})
            } #if (exists $currentDev_ph->{rba_IoExtFscSrv_Method})
        } #  foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Seq}})

        #-------------------------------------------------------------------------------------------
        # increment the index of the configuration set
        #-------------------------------------------------------------------------------------------
        $CfgIdx_s++;
    }

    #---------------------------------------------------------------------------------------
    # collect method name over of all config sets in a separate variable to get a overall list
    #  - starting with the config set with less amount of methods
    #---------------------------------------------------------------------------------------
    my $MethodAllIdx_s = 0;
    # loop over all config sets - starting with the config which hold less amount of diags
    foreach my $CfgIdx_s (sort {     scalar(keys %{$DB_ph->{datCfg}{$a}{datMethod}})
                                 <=> scalar(keys %{$DB_ph->{datCfg}{$b}{datMethod}})
                               }
                          keys %{$DB_ph->{datCfg}})
    {
        # loop over all names of this config set
        foreach my $MethodName_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datMethod}} )
        {
            #add name if new
            if (!( exists $DB_ph->{MethodAll}{$MethodName_s} ))
            {
                $DB_ph->{MethodAll}{$MethodName_s} = $MethodAllIdx_s;
                $MethodAllIdx_s++;
            }
        }
    }

    #---------------------------------------------------------------------------------------
    # create also the inverted hash    key <--> value   [name<->index]
    #---------------------------------------------------------------------------------------
    %{$DB_ph->{MethodAllIdx}} = reverse %{$DB_ph->{MethodAll}};

    #---------------------------------------------------------------------------------------
    # create the enum (which is used by all config sets)
    #---------------------------------------------------------------------------------------
    $cFileMethod_s .= "/* -------------------------------------------------------------------------------------- */ \n";
    $cFileMethod_s .= "/* Method stuff                                                                           */ \n";
    $cFileMethod_s .= "/* ---------------------------------------------------------------------------------------*/ \n";

    $hFileMethod_s .= "/* -------------------------------------------------------------------------------------- */ \n";
    $hFileMethod_s .= "/* Method enum used for all config sets                                                   */ \n";
    $hFileMethod_s .= "/* ---------------------------------------------------------------------------------------*/ \n";
    $hFileMethod_s .= "typedef enum                                                                                 \n";
    $hFileMethod_s .= "{                                                                                            \n";
    foreach my $MethodName_s ( sort {  $DB_ph->{MethodAll}{$a} <=> $DB_ph->{MethodAll}{$b} } keys %{$DB_ph->{MethodAll}})
    {
        $hFileMethod_s .= sprintf("    RBA_IOEXTFSCSRV_METHODID_%-45s = %3u, \n",$MethodName_s,$DB_ph->{MethodAll}{$MethodName_s} );
    }
    # add invalid method id insed the enum
    $hFileMethod_s .= sprintf("    RBA_IOEXTFSCSRV_METHODID_%-45s = %3u, \n","INVALID",(scalar keys %{$DB_ph->{MethodAll}} ) );
    $hFileMethod_s .= "} rba_IoExtFscSrv_MethodId_ten;  \n\n";

    # remove trailing comma because of the CCecker
    $hFileMethod_s =~ s/(.+),/$1 /s;

    $hFileMethod_s .= "#define RBA_IOEXTFSCSRV_ALL_MAX_METHOD ".((scalar keys %{$DB_ph->{MethodAll}} )-1)."   \n";
    $hFileMethod_s .= "#define RBA_IOEXTFSCSRV_ALL_NUM_METHOD ". (scalar keys %{$DB_ph->{MethodAll}} )   ."   \n";

    #---------------------------------------------------------------------------------------
    # get the highest index of each config set and create a max define for each config set
    # ! max index is not the number of the methods because some indexes probably not used !
    #---------------------------------------------------------------------------------------
    # loop over all config sets
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}})
    {
        $DB_ph->{datCfg}{$CfgIdx_s}{maxMethod} = 0;
        foreach my $MethodName_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datMethod}})
        {
            if ($DB_ph->{datCfg}{$CfgIdx_s}{maxMethod} < $DB_ph->{MethodAll}{$MethodName_s} )
            {
                $DB_ph->{datCfg}{$CfgIdx_s}{maxMethod} = $DB_ph->{MethodAll}{$MethodName_s};
            }
        }
        $hFileMethod_s .= "#define RBA_IOEXTFSCSRV_P".$CfgIdx_s."_MAX_METHOD ".($DB_ph->{datCfg}{$CfgIdx_s}{maxMethod}  )."\n";
        $hFileMethod_s .= "#define RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_METHOD ".($DB_ph->{datCfg}{$CfgIdx_s}{maxMethod}+1)."\n";
    }
    $hFileMethod_s .= "\n";

    #---------------------------------------------------------------------------------------
    # create the RAM variable for the methods (once for all config sets with max length)
    #---------------------------------------------------------------------------------------
    if ( 0 != ( scalar keys %{$DB_ph->{MethodAll}} ) )
    {
        $cFileMethod_s .= "#define RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED                              \n".
                          "#include \"rba_IoExtFscSrv_MemMap.h\"                                                  \n".
                          "rba_IoExtFscSrv_Method_tst  rba_IoExtFscSrv_Method_ast[RBA_IOEXTFSCSRV_ALL_NUM_METHOD];\n".
                          "#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED                               \n".
                          "#include \"rba_IoExtFscSrv_MemMap.h\"                                                \n\n";
    }

    #---------------------------------------------------------------------------------------
    # create the FLASH variable for the methods  (one for each config set)
    #---------------------------------------------------------------------------------------
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg} } )
    {
        $hFileMethod_s .= "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                            \n".
                          "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                                          \n".
                          "extern const rba_IoExtFscSrv_MethodC_tst  rba_IoExtFscSrv_P".$CfgIdx_s."_Method_cast[RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_METHOD];\n".
                          "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                                             \n".
                          "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                                        \n\n";

        $cFileMethod_s .= "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                          \n".
                          "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                                        \n".
                          "const rba_IoExtFscSrv_MethodC_tst  rba_IoExtFscSrv_P".$CfgIdx_s."_Method_cast[RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_METHOD]=       \n".
                          "{                                                                                                                            \n";
        # loop to maximum diag index of this config set
        foreach my $MethodIdx_s ( 0..$DB_ph->{datCfg}{$CfgIdx_s}{maxMethod})
        {
            # get the name which is located on this index
            my $MethodName_s = $DB_ph->{MethodAllIdx}{$MethodIdx_s};

            # check if this name is used in this config set
            if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s} )
            {
                $cFileMethod_s .= "    {  /* [".$MethodIdx_s."] ".$MethodName_s." */                                      \n";
                $cFileMethod_s .= "         &".$DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{BufName}.",   /* ptr to user buffer */ \n";
                $cFileMethod_s .= "         {                                                                             \n";
                $cFileMethod_s .= "             &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Device}."_".$MethodName_s."_00_cs,  /* ptr to SPI sequence */        \n";
                $cFileMethod_s .= "             SpiConf_SpiSequence_rba_IoExtFscSrv_D".$DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Device}."_".$MethodName_s."         /* sequence id  */               \n";
                $cFileMethod_s .= "         }                                                                             \n";
                $cFileMethod_s .= "    },                                                                                 \n";
            }
            else
            {
                $cFileMethod_s .= "    {  /* [".$MethodIdx_s."]  not used for this config set */           \n";
                $cFileMethod_s .= "         RBA_IOEXTFSCSRV_METHODC_TST_NULL,                              \n";
                $cFileMethod_s .= "    },                                                                  \n";
            }
        }
        $cFileMethod_s .= "};                                                                              \n";
        # remove trailing comma because of the CCecker
        $cFileMethod_s =~ s/(.+),/$1 /s;

        $cFileMethod_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                              \n".
                          "#include \"rba_IoExtFscSrv_MemMap.h\"                                         \n\n";
    }

    #---------------------------------------------------------------------------------------
    # report methods
    #---------------------------------------------------------------------------------------
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg} } )
    {
        $fileR_s.= "+------------------------------------------------------------------------------------------------------------------- \n".
                   "| Method_Configuration                                                                                               \n".
                   "+------------------------------------------------------------------------------------------------------------------- \n".
                   "| ConfigSet   : [".$CfgIdx_s."] ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."                                             \n".
                   "|                                                                                                                    \n".
                   "| [IDX] Methodname                                                             (dev   [prio-dir-len] databuffer      \n";
        # loop to maximum diag index of this config set
        foreach my $MethodIdx_s ( 0..$DB_ph->{datCfg}{$CfgIdx_s}{maxMethod} )
        {
            # get the name which is located on this index
            my $MethodName_s = $DB_ph->{MethodAllIdx}{$MethodIdx_s};

            # check if this name is used in this config set
            if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s} )
            {
                my $line_s = sprintf("| [%3u] RBA_IOEXTFSCSRV_METHODID_%-45s (FSC_%s ",
                                     $MethodIdx_s,
                                     $MethodName_s,
                                     $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Device},
                                    );
                # read direction
                if( "RD" eq substr($DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Cmd},16,2) )
                {
                    $line_s.= sprintf("---%1d-%s-%3d->>",
                                      $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Prio},
                                      substr($DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Cmd},16,2),
                                      $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Length},
                                     );
                    $line_s =~ s/-  /---/g;
                    $line_s =~ s/- /--/g;
                }
                # write direction
                else
                {
                    $line_s.= sprintf("<<-%1d-%s-%3d---",
                                      $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Prio},
                                      substr($DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Cmd},16,2),
                                      $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Length},
                                     );
                    $line_s =~ s/-  /---/g;
                    $line_s =~ s/- /--/g;
                }
                $line_s.= sprintf(" &%s) ) \n",
                                  $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{BufName}
                                 );
                $fileR_s.= $line_s;
            }
            else
            {
                $fileR_s.=
                  "| [---] not used for this configset                                                                           \n";
            }
        }
        $fileR_s.= "+-----------------------------------------------------------------------------------------------------------\n\n";
    }

    ################################################################################################
    #
    #  collect rba_IoExtFscSrv_Int
    #
    #    IIIII  SSS  RRRR        CCCC   A   L     L     BBBB    A    CCCC K   K
    #      I   S     R   R      C      A A  L     L     B   B  A A  C     K  K
    #      I   S     R   R      C     A   A L     L     B   B A   A C     K K
    #      I    SSS  RRRR   === C     AAAAA L     L     BBBB  AAAAA C     KK
    #      I       S R R        C     A   A L     L     B   B A   A C     K K
    #      I       S R  R       C     A   A L     L     B   B A   A C     K  K
    #    IIIII  SSS  R   R       CCCC A   R LLLLL LLLLL BBBB  A   R  CCCC K   K
    #
    ################################################################################################
    $CfgIdx_s = 0;
    foreach my $currentCfg_ph (sort { $a->{rba_IoExtFscSrv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscSrv_ConfigSet__KEY}{content} } @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}})
    {
        #-------------------------------------------------------------------------------------------------#
        # collect the configured interrupt callback for each interrupt reported error                     #
        #-------------------------------------------------------------------------------------------------#
        if ( exists $currentCfg_ph->{rba_IoExtFscSrv_Seq})
        {
            foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Seq}})
            {
                if (exists $currentSeq_ph->{rba_IoExtFscSrv_Int})
                {
                    #---------------------------------------------------------------------------------------
                    #  get name of configuration source
                    #---------------------------------------------------------------------------------------
                    my $module_s = "no_info";
                    if (exists $currentSeq_ph->{Module})
                    {
                        $module_s = $currentSeq_ph->{Module};
                    }
                    my  $fileref_s  = "no_info";
                    if (exists $currentSeq_ph->{FileRef})
                    {
                         $fileref_s = $currentSeq_ph->{FileRef};
                    }

                    #---------------------------------------------------------------------------------------
                    #  get the sequencer name
                    #---------------------------------------------------------------------------------------
                    my $DevChSeq_s = $currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content};
                    my $dev_s = 0;
                    my $ch_s  = 0;
                    my $seq_s = 0;

                    if ($DevChSeq_s =~ m/DEV(\d+)CH(\d)SEQ(\d)/)
                    {
                        $dev_s = $1;
                        $ch_s  = $2;
                        $seq_s = $3;
                    }
                    elsif ($DevChSeq_s =~ m/DEV(\d+)_NONE/)
                    {
                        $dev_s = $1;
                    }
                    else
                    {
                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Spi.pm) - isr_callback            \n". ### error
                                           "#                                                          \n". ### error
                                           "# Problem   : XML-Tag rba_IoExtFscSrv_Seq__KEY             \n". ### error
                                           "#             hold wrong content                           \n". ### error
                                           "# -------------------------------------------------------- \n". ### error
                                           "# DevChSeq  : ".$DevChSeq_s." <-- error, use DEVxCHySEQz   \n". ### error
                                           "#                                        or  DEVx_NONE     \n". ### error
                                           "# -------------------------------------------------------- \n". ### error
                                           "# Hint      : please configure a valid sequencer name      \n". ### error
                                           "# -------------------------------------------------------- \n". ### error
                                           "# Module    : ".$module_s."                                \n". ### error
                                           "# File      : ".$fileref_s."                               \n". ### error
                                           "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                           "#                                                          \n"  ### error
                                          )  ;                                                              ### error
                    }

                    #---------------------------------------------------------------------------------------
                    #  loop over all interrupt callbacks of this sequencer
                    #---------------------------------------------------------------------------------------
                    foreach my $currentInt_ph (sort { $a->{rba_IoExtFscSrv_Int__KEY}{content} cmp $b->{rba_IoExtFscSrv_Int__KEY}{content} } @{$currentSeq_ph->{rba_IoExtFscSrv_Int}})
                    {
                        my $intSrc_s = $currentInt_ph->{rba_IoExtFscSrv_Int__KEY}{content};

                        if (!(exists $currentInt_ph->{rba_IoExtFscSrv_IntFunc}))
                        {
                            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Spi.pm - ISR )            \n". ### error
                                               "#                                                  \n". ### error
                                               "# XML-Tag rba_IoExtFscSrv_IntFunc is missing       \n". ### error
                                               "#                                                  \n". ### error
                                               "# IsrSrc:".$intSrc_s."                             \n". ### error
                                               "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."  \n". ### error
                                               "# Module:".$module_s."                             \n". ### error
                                               "# File  :".$fileref_s."                            \n". ### error
                                               "#                                                  \n"  ### error
                                              );                                                        ### error
                        }
                        my $intCallback_s = $currentInt_ph->{rba_IoExtFscSrv_IntFunc}{content};

                        if (!(exists $currentInt_ph->{rba_IoExtFscSrv_IntFile}))
                        {
                            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Spi.pm - ISR )            \n". ### error
                                               "#                                                  \n". ### error
                                               "# XML-Tag rba_IoExtFscSrv_IntFile is missing       \n". ### error
                                               "#                                                  \n". ### error
                                               "# IsrSrc:".$intSrc_s."                             \n". ### error
                                               "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."  \n". ### error
                                               "# Module:".$module_s."                             \n". ### error
                                               "# File  :".$fileref_s."                            \n". ### error
                                               "#                                                  \n"  ### error
                                              );                                                        ### error
                        }
                        my $intIncludeFile_s = $currentInt_ph->{rba_IoExtFscSrv_IntFile}{content};

                        # handle interrupt source which is available for each sequencer
                        if (  ($intSrc_s eq "DIAG")
                            ||($intSrc_s eq "CODE")
                           )
                        {
                            # check if given in sequencer specific context - then activate the sensitivity only for this sequencer
                            if ( $ch_s != 0 )
                            {
                                push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{callBckIsr}{$intSrc_s.$ch_s.$seq_s}}, $intCallback_s;
                            }
                            # it was configured in _NONE context - activate sensitivity to several sequencer
                            else
                            {
                                foreach my $lch_s (1..$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numCha})
                                {
                                    foreach my $lseq_s (0..($DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numSeq}-1))
                                    {
                                        push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{callBckIsr}{$intSrc_s.$lch_s.$lseq_s}}, $intCallback_s;
                                    }
                                }
                            }
                        }
                        # handle interrupt source which is available for each channel
                        elsif ($intSrc_s eq "CRC")
                        {
                            # check if given in sequencer specific context - then activate the sensitivity only for this sequencer
                            if ( $ch_s != 0 )
                            {
                                push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{callBckIsr}{$intSrc_s.$ch_s}}, $intCallback_s;
                            }
                            # it was configured in _NONE context - activate sensitivity to several channels
                            else
                            {
                                foreach my $lseq_s (1..$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numCha})
                                {
                                    push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{callBckIsr}{$intSrc_s.$ch_s}}, $intCallback_s;
                                }
                            }
                        }
                        # handle interrupt source which is available for each device
                        elsif (  ($intSrc_s eq "DRVEN")
                               ||($intSrc_s eq "SPI")
                              )
                        {
                            push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{callBckIsr}{$intSrc_s}}, $intCallback_s;
                        }
                        else
                        {
                            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Spi.pm - ISR )            \n". ### error
                                               "#                                                  \n". ### error
                                               "# XML-Tag rba_IoExtFscSrv_Int__KEY hold wrong value\n". ### error
                                               "#                                                  \n". ### error
                                               "# allowed: DIAG, CODE, CRC, DRVEN, SPI,            \n". ### error
                                               "# wrong  :".$intSrc_s."                            \n". ### error
                                               "# Seq    :".$DevChSeq_s."                          \n". ### error
                                               "#                                                  \n". ### error
                                               "# currently parsing :                              \n". ### error
                                               "# CfgSet :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." \n". ### error
                                               "# Module :".$module_s."                            \n". ### error
                                               "# File   :".$fileref_s."                           \n". ### error
                                               "#                                                  \n"  ### error
                                              );                                                        ### error
                        }

                        # collect include file - double includes avoided with the hash
                        if ( exists $DB_ph->{includeFiles}{$intIncludeFile_s} )
                        {
                            $DB_ph->{includeFiles}{$intIncludeFile_s} += 1;
                        }
                        else
                        {
                            $DB_ph->{includeFiles}{$intIncludeFile_s} = 1;
                        }

                    } # foreach my $currentInt_ph (sort { $a->{rba_IoExtFscSrv_Int__KEY}{content} cmp $b->{rba_IoExtFscSrv_Int__KEY}{content} } @{$currentSeq_ph->{rba_IoExtFscSrv_Int}})
                } # if (exists $currentSeq_ph->{rba_IoExtFscSrv_Int})
            } # foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Seq}})
        } # if ( exists $currentCfg_ph->{rba_IoExtFscSrv_Seq})

        #-------------------------------------------------------------------------------------------
        # increment the index of the configuration set
        #-------------------------------------------------------------------------------------------
        $CfgIdx_s++;
    } # foreach my $currentCfg_ph (sort { $a->{rba_IoExtFscSrv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscSrv_ConfigSet__KEY}{content} } @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}})

    #-------------------------------------------------------------------------------------------------#
    #
    #    IIIII N   N TTTTT EEEEE RRRR  RRRR  U   U PPPP  TTTTT
    #      I   N   N   T   E     R   R R   R U   U P   P   T
    #      I   NN  N   T   E     R   R R   R U   U P   P   T
    #      I   N N N   T   EEE   RRRR  RRRR  U   U PPPP    T
    #      I   N N N   T   E     R R   R R   U   U P       T
    #      I   N  NN   T   E     R  R  R  R  U   U P       T
    #    IIIII N   N   T   EEEEE R   R R   R  UUU  P       T
    #
    #-------------------------------------------------------------------------------------------------#
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        # no gap in the devicelist
        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}})
        {
            ########################################################################################
            #
            #  INTERRUPT data depending on the DEVICE
            #
            #  The name of all the interrupt resources is not the optimum but fix
            #  It cannot be changed. Please take care of this for further add-ons.
            #
            #  OS_CONF :  Task OS_rba_IoExtFscSrv_ISR_DEV0 will be triggered by RBA_IOEXTFSCSRV_ERR_DEV0_SRN
            #             Task OS_rba_IoExtFscSrv_ISR_DEV1 will be triggered by RBA_IOEXTFSCSRV_ERR_DEV1_SRN
            #
            #  OS_SHED :  Task OS_rba_IoExtFscSrv_ISR_DEV0 hold process: rba_IoExtFscSrv_Isr_Dev0_Proc
            #             Task OS_rba_IoExtFscSrv_ISR_DEV1 hold process: rba_IoExtFscSrv_Isr_Dev1_Proc
            #
            ########################################################################################

            #---------------------------------------------------------------------------------------
            #  generate the code to INITIALISE the interrupt handling (once for all config set)
            #  --> must be stored outside cfg.dev.ch.seq area because
            #      same device number of each config set use the same ISR
            #---------------------------------------------------------------------------------------
            my $isrIniFunc = "rba_IoExtFscSrv_D".$dev_s."_Isr_Ini";
            $DB_ph->{isrHfile}{$dev_s} = "#define  RBA_IOEXTFSCSRV_START_SEC_CODE                                              \n".
                                         "#include \"rba_IoExtFscSrv_MemMap.h\"                                                \n".
                                         "Std_ReturnType ".$isrIniFunc."(void);                                                \n".
                                         "#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE                                               \n".
                                         "#include \"rba_IoExtFscSrv_MemMap.h\"                                              \n\n";

            $DB_ph->{isrCfile}{$dev_s} = "/*********************************************************************************   \n".
                                         " * ".$isrIniFunc."                                                                   \n".
                                         " *                                                                                   \n".
                                         " * This routine will be called during rba_IoExtFscSrv_Proc_IniEnd()                  \n".
                                         " * if configured - Activate the Interrupt                                            \n".
                                         " *                                                                                   \n".
                                         " * \\return      Std_ReturnType                                                      \n".
                                         " * \\retval      E_OK     = no error                                                 \n".
                                         " * \\retval      E_NOT_OK = error during execution                                   \n".
                                         " *                                                                                   \n".
                                         " ********************************************************************************/   \n".
                                         "#define  RBA_IOEXTFSCSRV_START_SEC_CODE                                              \n".
                                         "#include \"rba_IoExtFscSrv_MemMap.h\"                                                \n".
                                         "Std_ReturnType ".$isrIniFunc."(void)                                                 \n".
                                         "{                                                                                    \n".
                                         "     Std_ReturnType   staExec_en;                                                    \n".
                                         "                                                                                     \n".
                                         "     /* clear interrupt request */                                                   \n".
                                         "     staExec_en = rba_Gtm_PinIntr_ClrIrq(rba_Gtm_PinIntr_Fsc".$dev_s."_PinInt);      \n".
                                         "                                                                                     \n".
                                         "     /* activate interrupt reguest */                                                \n".
                                         "     if (staExec_en == E_OK)                                                         \n".
                                         "     {                                                                               \n".
                                         "         staExec_en |= rba_Gtm_PinIntr_EnblIrq(rba_Gtm_PinIntr_Fsc".$dev_s."_PinInt);\n".
                                         "     }                                                                               \n".
                                         "                                                                                     \n".
                                         "      return(staExec_en);                                                            \n".
                                         "}                                                                                    \n".
                                         "#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE                                               \n".
                                         "#include \"rba_IoExtFscSrv_MemMap.h\"                                              \n\n";

            #---------------------------------------------------------------------------------------
            #  generate the code of the interrupt service routine
            #  the callback later on call the different error callbacks of the user
            #---------------------------------------------------------------------------------------
            my $isrProcFunc = "rba_IoExtFscSrv_D".$dev_s."_Isr_Proc";
            $DB_ph->{isrHfile}{$dev_s} .= "#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST                                       \n".
                                          "#include \"rba_IoExtFscSrv_MemMap.h\"                                              \n".
                                          "extern void ".$isrProcFunc."(void);                                                \n".
                                          "#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST                                        \n".
                                          "#include \"rba_IoExtFscSrv_MemMap.h\"                                            \n\n";

            $DB_ph->{isrCfile}{$dev_s} .= "/********************************************************************************* \n".
                                          " * ".$isrProcFunc."                                                                \n".
                                          " *                                                                                 \n".
                                          " * Interrupt handler witch is located in the interrupt task                        \n".
                                          " * rba_Gtm_Fsc".$dev_s."_PinInt_ISR                                                \n".
                                          " * Start SPI transmission to evaluate Interrupt reason                             \n".
                                          " *                                                                                 \n".
                                          " ********************************************************************************/ \n".
                                          "#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST                                       \n".
                                          "#include \"rba_IoExtFscSrv_MemMap.h\"                                              \n".
                                          "void ".$isrProcFunc."(void)                                                        \n".
                                          "{   /* return value is not relevant error will be checked in other way */          \n".
                                          "    (void)Spi_RbTransmit(rba_IoExtFscSrv_Pb_pcst->Dev_pca[".$dev_s."].SeqIsr_st.Id_cu8);\n".
                                          "}                                                                                  \n".
                                          "#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST                                        \n".
                                          "#include \"rba_IoExtFscSrv_MemMap.h\"                                            \n\n";

            #---------------------------------------------------------------------------------------
            #
            #  generate the code for the interrupt error callback
            #  !!! $DB_ph->{$CfgIdx_s}{callBckIsr}.... !!!!
            #
            #               typedef const struct
            #               {
            #                   void (*IsrDiag10_pfct)(void);
            #                   void (*IsrDiag11_pfct)(void);
            #                   void (*IsrDiag20_pfct)(void);
            #                   void (*IsrDiag21_pfct)(void);
            #                   void (*IsrDiag30_pfct)(void);
            #                   void (*IsrDiag31_pfct)(void);
            #                   void (*IsrCode10_pfct)(void);
            #                   void (*IsrCode11_pfct)(void);
            #                   void (*IsrCode20_pfct)(void);
            #                   void (*IsrCode21_pfct)(void);
            #                   void (*IsrCode30_pfct)(void);
            #                   void (*IsrCode31_pfct)(void);
            #                   void (*IsrSum1_pfct)(void);
            #                   void (*IsrSum2_pfct)(void);
            #                   void (*IsrSum3_pfct)(void);
            #                   void (*IsrDrvEn_pfct)(void);
            #                   void (*IsrSpi_pfct)(void);
            #                   void (*IsrClock_pfct)(void);
            #               } rba_IoExtFscSrv_IsrCallbackC_tst;
            #
            #---------------------------------------------------------------------------------------

            # ----------------------------------------------------------------------------------
            # open variable decleration
            $hFileCod_s .= "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                      \n".
                           "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                    \n".
                           "extern const rba_IoExtFscSrv_IsrCallbackC_tst  rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_IsrCallback_cs;\n".
                           "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                       \n".
                           "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                  \n\n";
            $cFileDec_s .= "                                                                                                         \n".
                           "/*------------------------------------------------------------------------------------------*/           \n".
                           "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                      \n".
                           "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                    \n".
                           "const rba_IoExtFscSrv_IsrCallbackC_tst  rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_IsrCallback_cs=       \n".
                           "{                                                                                                        \n";
            $hFileCod_s .= "#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST                                        \n".
                           "#include \"rba_IoExtFscSrv_MemMap.h\"                                               \n";
            $cFileCod_s .= "#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST                                        \n".
                           "#include \"rba_IoExtFscSrv_MemMap.h\"                                               \n";

            # loop over each interrupt source of a device
            foreach my $isrSrc_s("DIAG10","DIAG11","DIAG20","DIAG21","DIAG30","DIAG31",
                                 "CODE10","CODE11","CODE20","CODE21","CODE30","CODE31",
                                 "CRC1","CRC2","CRC3",
                                 "DRVEN","SPI","CLOCK")
            {
                my $itfName_s = "rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_".$isrSrc_s."_Isr";

                if (!( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{callBckIsr}{$isrSrc_s} ))
                {   # nobody want a callback for this interrupt source
                    $cFileDec_s .= "    NULL_PTR,                              /*  [".$isrSrc_s."] */                   \n";
                }
                else
                {   # somebody want a callback for this interrupt source
                    $cFileDec_s .= "    &".$itfName_s.",    /*  [".$isrSrc_s." ] ".scalar @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{callBckIsr}{$isrSrc_s}}." users */\n";

                    # create the wrapper to call the users callback
                    $hFileCod_s .= "extern void ".$itfName_s."(void);                                                   \n";

                    $cFileCod_s .= "/*********************************************************************************  \n".
                                   " * ".$itfName_s."  wrapper function to execute the user callbacks                   \n".
                                   " *********************************************************************************/ \n".
                                   "void ".$itfName_s."(void)                                                           \n".
                                   "{                                                                                   \n";
                    # write all callbacks of the interrupt source
                    foreach my $callBackFunc_s ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{callBckIsr}{$isrSrc_s}} )
                    {
                        $cFileCod_s .= "    ".$callBackFunc_s."(); \n";
                    }
                    $cFileCod_s .= "}                                                                                 \n\n";
                }
            }

            # ----------------------------------------------------------------------------------
            # close variable decleration
            $cFileCod_s .= "#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST          \n".
                           "#include \"rba_IoExtFscSrv_MemMap.h\"              \n\n";
            $hFileCod_s .= "#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST          \n".
                           "#include \"rba_IoExtFscSrv_MemMap.h\"              \n\n";
            $cFileDec_s .= "};                                                   \n".
                           "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED   \n".
                           "#include \"rba_IoExtFscSrv_MemMap.h\"              \n\n";

        } # foreach my $dev_s (0..$DB_ph->{$CfgIdx_s}{maxDev})
    }

    ################################################################################################
    #
    #   SSS  PPPP  IIIII     generate spi sequences for each device of each config set
    #  S     P   P   I       generate the required control structures
    #  S     P   P   I       generate the corresponding RX buffer
    #   SSS  PPPP    I       generate function to setup the SPI pointer during init time
    #      S P       I
    #      S P       I
    #   SSS  P     IIIII
    #
    ################################################################################################
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
        {
            my $devType_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};  # eg. t0(type eMGS625) or t1(type eMGS3325)
            #-------------------------------------------------------------------------------------------
            # use master_h as prototype for each config set  --> should be done per device
            #-------------------------------------------------------------------------------------------
            %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}} = %{dclone( $Sequence_h{$devType_s}{master} )};        # copy the master hash

            #-------------------------------------------------------------------------------------------
            # remove regmon sequences from sequence hash if hidden config hold register monitoring inactive
            #-------------------------------------------------------------------------------------------
            if ($DB_ph->{rules}{RegMon} ne "enable")
            {
                # remove regmon sequences
                delete $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{RegMon};
            }

            #-------------------------------------------------------------------------------------------
            # remove RegOLD sequences if only one 3325 is support at one time
            #-------------------------------------------------------------------------------------------
            if ($DB_ph->{rules}{Silicon3325} ne "AC")
            {
                # remove second register sequence in case only one silicon is supported
                delete $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{RegOLD};
            }

            #-------------------------------------------------------------------------------------------
            # remove unlock/lock job from St1/St2/St3 sequence if hidden config hold RegLock off
            #-------------------------------------------------------------------------------------------
            if ($DB_ph->{rules}{RegLock} eq "off")
            {
                # remove unlock/lock form St1
                shift @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{St1}};
                pop   @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{St1}};
                # remove unlock/lock form St2
                shift @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{St2}};
                pop   @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{St2}};
                # remove unlock/lock form St3
                if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{St3} )
                {
                    shift @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{St3}};
                    pop   @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{St3}};
                }
            }

            #-------------------------------------------------------------------------------------------
            # merge the STA jobs which are typically called each 10ms to one large job in case if hidden config hold protocol mode A
            # INFO: in mode A we can have more then on command inside 1 SPI transmission
            #       Therefore merge sequences which have multiple channels to one large channel
            #-------------------------------------------------------------------------------------------
            if ($DB_ph->{rules}{SpiProtocolMode} eq "A")
            {
                # get the buffer location out of the first SPI job
                my $TxLoc = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{Sta}[0]{TxLoc};
                my $RxLoc = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{Sta}[0]{RxLoc};
                my @TxValMerged = ();

                # merge the TXbuffer of all SPI jobs
                foreach my $ch_ph ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{Sta}} )
                {
                     foreach my $TxVal ( @{$ch_ph->{TxVal}} )
                     {
                         push @TxValMerged, $TxVal;
                     }
                }
                # remove all other SPI jobs by overwrite them with the merged SPI job
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{Sta} = [{ TxLoc => $TxLoc,
                                                                           RxLoc => $RxLoc,
                                                                           TxVal => [ @TxValMerged ],
                                                                        }];
            }

            #-------------------------------------------------------------------------------------------
            # add the channel specific sequences (typically the Co1/2/3 sequences located there)
            #-------------------------------------------------------------------------------------------
            foreach my $ch_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}} )
            {
                if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{spi} )
                {
                    foreach my $spi_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{spi}} )
                    {
                        # @hash1{keys %hash2} = values %hash2;
                        @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$spi_s}[0]}{keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{spi}{$spi_s} }} = values %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{spi}{$spi_s} };
                    };
                }
            }
            #-------------------------------------------------------------------------------------------
            # remove StartReg sequences for channels which have no code
            # ( also blocked in c-code and c-variables )
            #-------------------------------------------------------------------------------------------
            foreach my $ch_s ( 1..$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numCha} )
            {
                if(! (    ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s} )
                       && ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry} )
                     )
                  )
                {
                    # remove St1 or St2 or St3 sequences
                    delete $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{"St".$ch_s};
                }
            }

            #-------------------------------------------------------------------------------------------
            #  add user methods sequences
            #
            #  user methods are special: TX located in ram and only the parts of the first word of the TX buffer (command) is known.
            #
            #-------------------------------------------------------------------------------------------
            foreach my $MethodName_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datMethod}})
            {
                # check if the method is for the current device
                if ( $dev_s == $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Device} )
                {
                    # get the required part of the method config data from method hash
                    my $MethodCmd_s       = $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Cmd};
                    my $MethodTransLen_s  = $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Length};

                    #-------------------------------------------------------------------------------
                    # split the configured method buffer into TXram parts of maximum of 31 words (maximum length of one cmd)
                    #-------------------------------------------------------------------------------
                    my %TXram_h  = (); # clear TXram hash
                    my $ChaIdx_s = 0;  # spi channel index
                    foreach my $TXidx (1..$MethodTransLen_s)
                    {
                        # push placeholder for each data word
                        push @{$TXram_h{$ChaIdx_s}} , $TXidx;

                        # split into maximum 31 data words per channel
                        if (scalar @{$TXram_h{$ChaIdx_s}} == 31)
                        {
                            $ChaIdx_s++;
                        }
                    }

                    #-----------------------------------------------------------------------------------
                    # push a command in front of each data-buffer (with the correct length of the channel)
                    #-------------------------------------------------------------------------------
                    foreach $ChaIdx_s (sort keys %TXram_h)
                    {
                        # command hold only (RD_DRAM) or (WR_DRAM)  and must be ored with the length
                        my $TXcmd_s = $MethodCmd_s." | 0x".sprintf("%04X",scalar @{$TXram_h{$ChaIdx_s}})."u";

                        # push a command in front of each data-buffer
                        unshift @{$TXram_h{$ChaIdx_s}} , $TXcmd_s;
                    }

                    #-----------------------------------------------------------------------------------
                    # create SPI-sequence which hold a set of SPI-channels
                    # INFO: the TX ram will be located into RAM1 - that means that only the first byte must be initialised during init
                    #                                              the other bytes are filled during runtime
                    #                                       RAM  - all words are initialised during init
                    # e.g.
                    # userMethod => [
                    #           { ClBck => "rba_IoExtFscSrv_</SEQ/>_Callback(</DEV/>)",  # callback at end of sequence
                    #             RxLoc => "RAM",  # provide the RX buffer to evaluate the data
                    #             TxLoc => "RAM1", # hold TX buffer in ram
                    #             TxVal => [ #######################################################
                    #                        # READ DRAM channel2 (can be removed later on)
                    #                        #######################################################
                    #                        0x8810,                           # read DRAM 0..0F
                    #                        "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",          # 0x00
                    #                        "RBA_IOEXTFSCSRV_SPI_CMD_SPARE",          # 0x0F
                    #                      ],
                    #           },
                    #        ],
                    #-------------------------------------------------------------------------------
                    foreach my $ChaIdx_s (sort keys %TXram_h)
                    {
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$MethodName_s}[$ChaIdx_s]{Prio}     = $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Prio};
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$MethodName_s}[$ChaIdx_s]{RxLoc}    = "RAM";                   # provide the RX buffer to evaluate the data
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$MethodName_s}[$ChaIdx_s]{TxLoc}    = "RAM1";                  # hold TX buffer in ram1 - only first byte needs to be initialised
                        @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$MethodName_s}[$ChaIdx_s]{TxVal}} = @{$TXram_h{$ChaIdx_s}};  # txram content

                        if ( $ChaIdx_s == ( (scalar (keys %TXram_h)) -1) )
                        {
                            # callback to last channel off sequence
                            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$MethodName_s}[$ChaIdx_s]{ClBck} = "rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_".$MethodName_s." )";
                        }
                    };
                } # if ( $dev_s == $DB_ph->{datCfg}{$CfgIdx_s}{datMethod}{$MethodName_s}{Device} )
            } # foreach my $MethodName_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datMethod}})

            #-------------------------------------------------------------------------------------------
            # force all SPI sequences to RAM if hidden config hold DebugSpi = enable
            # ( for debug purpose - TX values can be changed and all RX buffer are available and initialised )
            # INFO : it takes a large amount of RAM
            #-------------------------------------------------------------------------------------------
            if ($DB_ph->{rules}{DebugSpi} eq "enable")
            {
                foreach my $seq_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}} )
                {
                    foreach my $ch_ph ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}} )
                    {
                        $ch_ph->{RxLoc} = "RAM";
                        $ch_ph->{TxLoc} = "RAM";
                    }
                }
            }
        } # foreach my $dev_s (0..$DB_ph->{$CfgIdx_s}{maxDev})
    } #foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    # now we have all spi sequences over all config sets and all devices
    #
    # to reduce ram usage we have one RXram for a sequence which has the same name in more then one config sets
    # This RXram get the length of the largest sequence
    #
    # to reduce ram usage we have one TXram for a sequence which has the same name in more then one config sets
    # This TXram get the length of the largest sequence
    # !! this TX buffer must be initialised with the config set specific values during init time !!
    #
    # INFO : give all buffers a location information - not required buffers are located to NO
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        # loop over all devices of the config set
        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
        {
            # loop over all sequences of the device
            foreach my $seq_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}})
            {
                my $ChaIdx_s = 0;

                # loop over all channels if the spi sequence
                foreach my $ch_ph ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}} )
                {
                    #   chName_s  =  rba_IoExtFscSrv_0_Ver_00 - WITHOUT postbuild index
                    my $chName_s = "rba_IoExtFscSrv_D".$dev_s."_".$seq_s."_".sprintf("%02d",$ChaIdx_s);
                    my $chLen_s  = scalar @{$ch_ph->{TxVal}};

                    # check if the sequence is known
                    if ( ! ( exists $DB_ph->{SpiAll}{$chName_s} ) )
                    {
                        # store the length
                        $DB_ph->{SpiAll}{$chName_s}{len} = $chLen_s;

                        # store the location info of the Rx buffer
                        $DB_ph->{SpiAll}{$chName_s}{RxLoc} = $ch_ph->{RxLoc};

                        # store the location info of the Tx buffer
                        $DB_ph->{SpiAll}{$chName_s}{TxLoc} = $ch_ph->{TxLoc};
                    }
                    else
                    {
                        # check if the current length is more then the stored length
                        if ($DB_ph->{SpiAll}{$chName_s}{len} < $chLen_s )
                        {
                            $DB_ph->{SpiAll}{$chName_s}{len} = $chLen_s;
                        }
                    }

                    # store also the index of the config set which hold this channel
                    $DB_ph->{SpiAll}{$chName_s}{cfg}{$CfgIdx_s} = "used";

                    $ChaIdx_s++;
                }
            }
        }
    }

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

    my $hFileRB_s = "/*-----------------------------------------------------------------------------------------*/\n".
                    "/*  SPI Ram buffer                                                                         */\n".
                    "/*-----------------------------------------------------------------------------------------*/\n";
    my $cFileRB_s = "/*-----------------------------------------------------------------------------------------*/\n".
                    "/*  SPI Ram buffer                                                                         */\n".
                    "/*-----------------------------------------------------------------------------------------*/\n";
#            $hFileRB_s .= "#define RBA_IOEXTFSCSRV_START_DMA_BUFFER                            \n".
#                          "#include \"rba_IoExtFscSrv_MemMap.h\"                               \n";
#            $cFileRB_s .= "#define RBA_IOEXTFSCSRV_START_DMA_BUFFER                            \n".
#                          "#include \"rba_IoExtFscSrv_MemMap.h\"                               \n";
    foreach my $chName_s ( sort keys %{$DB_ph->{SpiAll}} )
    {
        my $RxInfoLine_s = "/*--- used by Spi Channel:".$chName_s." for config set";
        foreach my $CfgIdx_s ( sort keys %{$DB_ph->{SpiAll}{$chName_s}{cfg}} )
        {
            $RxInfoLine_s .= " Cfg:[".$CfgIdx_s."]".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName};
        }
        $hFileRB_s .= $RxInfoLine_s." */\n";
        $cFileRB_s .= $RxInfoLine_s." */\n";

        $hFileRB_s .= "#define ".$chName_s."_MaxLen ".$DB_ph->{SpiAll}{$chName_s}{len}."u\n";

        if ( $DB_ph->{SpiAll}{$chName_s}{RxLoc} =~ m/RAM/ )  # location of RX RAM
        {
            $hFileRB_s .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, ".$chName_s."_Rx_auo[".$chName_s."_MaxLen] );  \n";
            $cFileRB_s .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        ".$chName_s."_Rx_auo[".$chName_s."_MaxLen] );        \n";
        }

        if ( $DB_ph->{SpiAll}{$chName_s}{TxLoc} =~ m/RAM/ )   # location of TX RAM or RAM1
        {
            $hFileRB_s .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, ".$chName_s."_Tx_auo[".$chName_s."_MaxLen] );  \n";
            $cFileRB_s .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        ".$chName_s."_Tx_auo[".$chName_s."_MaxLen] );        \n";
        }
    }
    $hFileRB_s .= "\n";
    $cFileRB_s .= "\n";
#            $hFileRB_s .= "#define RBA_IOEXTFSCSRV_STOP_DMA_BUFFER                             \n".
#                          "#include \"rba_IoExtFscSrv_MemMap.h\"                               \n";
#            $cFileRB_s .= "#define RBA_IOEXTFSCSRV_STOP_DMA_BUFFER                             \n".
#                          "#include \"rba_IoExtFscSrv_MemMap.h\"                               \n";

    #---------------------------------------------------------------------------------------
    # prepare the routines to setup spi buffer pointer and initialise the TX data which located in RAM
    #---------------------------------------------------------------------------------------
    my $hFileSpiIni_s = "#define  RBA_IOEXTFSCSRV_START_SEC_CODE              \n".
                        "#include \"rba_IoExtFscSrv_MemMap.h\"                \n";
    my $cFileSpiIni_s = "#define  RBA_IOEXTFSCSRV_START_SEC_CODE              \n".
                        "#include \"rba_IoExtFscSrv_MemMap.h\"                \n";
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
        {
            $hFileSpiIni_s .= "extern Std_ReturnType rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_SetupSpiEb(void); \n";

            $cFileSpiIni_s .= "/********************************************************************************* \n".
                              "* rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_SetupSpiEb                            \n".
                              "*                                                                                  \n".
                              "*            Initialise the Spi TX/RX buffer pointer                               \n".
                              "*            This interface is called during rba_IoExtFscSrv_ProcIni               \n".
                              "*                                                                                  \n".
                              "* return      Std_ReturnType                                                       \n".
                              "* retval      E_OK     = no error                                                  \n".
                              "* retval      E_NOT_OK = error during execution                                    \n".
                              "*********************************************************************************/ \n".
                              "Std_ReturnType rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_SetupSpiEb(void)         \n".
                              "{                                                                                  \n".
                              "    uint32          i;                                                             \n".
                              "    Std_ReturnType  staExec_en = E_OK;                                           \n\n";

            foreach my $seq_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}})
            {
                my $ChIdx_s = 0;

                foreach my $ch_ph ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}} )
                {
                    my $chNamePb_s  = "rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_".$seq_s."_".sprintf("%02d",$ChIdx_s);
                    my $chName_s    = "rba_IoExtFscSrv_D".$dev_s."_".$seq_s."_".sprintf("%02d",$ChIdx_s);

                    #-----------------------------------------------------------------------------------
                    #  add the call inside the SpiIni to setup SPI buffer pointer
                    #-----------------------------------------------------------------------------------
                    $cFileSpiIni_s .= "    /*---------------------------------------------------------------------* \n".
                                      "     * ..".$seq_s."_".sprintf("%02d",$ChIdx_s)."                             \n".
                                      "     *---------------------------------------------------------------------*/\n".
                                      "    if (staExec_en == E_OK)                                                  \n".
                                      "    {                                                                        \n";
                    #---------------------------------------------------------------------------------------
                    #  initialise the TX buffer (if located in RAM)
                    #---------------------------------------------------------------------------------------
                    if($ch_ph->{TxLoc} eq "RAM")
                    {
                        $cFileSpiIni_s .= "        /* initialise complete TX RAM from flash */                      \n".
                                          "        for ( i = 0 ; i < ".$chNamePb_s."_Len ; i++ )                    \n".
                                          "        {                                                                \n".
                                          "            ".$chName_s."_Tx_auo[i] = ".$chNamePb_s."_Tx_cauo[i];        \n".
                                          "        }                                                                \n";
                    }
                    elsif($ch_ph->{TxLoc} eq "RAM1")
                    {
                        $cFileSpiIni_s .= "        /* initialise only first TX RAM entry because the other one are always written during runtime */\n".
                                          "        ".$chName_s."_Tx_auo[0] = (".$ch_ph->{TxVal}[0].");              \n";
                    }
                    else
                    {
                        $cFileSpiIni_s .= "        /* TX ROM used directly */                                       \n";
                    }
                    #---------------------------------------------------------------------------------------
                    $cFileSpiIni_s .= "        /* setup SPI buffer */                                               \n";
                    $cFileSpiIni_s .= "        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_".$chName_s.",          \n";
                    if( $ch_ph->{TxLoc} =~ m/RAM/ )
                    {
                        $cFileSpiIni_s .= "                                  &".$chName_s."_Tx_auo[0],              \n";
                    }
                    else
                    {
                        $cFileSpiIni_s .= "                                  &".$chNamePb_s."_Tx_cauo[0],           \n";
                    }

                    if( $ch_ph->{RxLoc} =~ m/RAM/ )
                    {
                        $cFileSpiIni_s .= "                                  &".$chName_s."_Rx_auo[0],              \n";
                    }
                    else
                    {
                        $cFileSpiIni_s .= "                                  NULL_PTR,                              \n";
                    }

                    $cFileSpiIni_s .= "                                  ".$chNamePb_s."_Len                        \n".
                                      "                                );                                           \n";
                    $cFileSpiIni_s .= "    }                                                                      \n\n";

                    #---------------------------------------------------------------------------------------
                    # prepare next channel number
                    #---------------------------------------------------------------------------------------
                    $ChIdx_s++;
                }
            }
            # close the spi init function
            $cFileSpiIni_s .= "    return(staExec_en);                    \n".
                              "}                                          \n";
        }
    }
    $hFileSpiIni_s .= "#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE             \n".
                      "#include \"rba_IoExtFscSrv_MemMap.h\"            \n\n";
    $cFileSpiIni_s .= "#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE             \n".
                      "#include \"rba_IoExtFscSrv_MemMap.h\"            \n\n";

    #---------------------------------------------------------------------------------------
    # create the SPI TX buffer - if they are located in ROM or RAM (not RAM1,NO)
    #---------------------------------------------------------------------------------------
    my $hFileTx_s = "";
    my $cFileTx_s = "";
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        $hFileTx_s .= "/*-----------------------------------------------------------------------------------------*/\n".
                      "/*  SPI related stuff of Cfg: [".$CfgIdx_s."]".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."      */\n".
                      "/*-----------------------------------------------------------------------------------------*/\n";
        $cFileTx_s .= "/*-----------------------------------------------------------------------------------------*/\n".
                      "/*  SPI related stuff of Cfg: [".$CfgIdx_s."]".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."      */\n".
                      "/*-----------------------------------------------------------------------------------------*/\n";
        foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
        {
            foreach my $seq_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi} } )
            {
                my $ChIdx_s = 0;

                foreach my $ch_ph ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}} )
                {
                    my $chNamePb_s  = "rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_".$seq_s."_".sprintf("%02d",$ChIdx_s);
                    my $chName_s    = "rba_IoExtFscSrv_D".$dev_s."_".$seq_s."_".sprintf("%02d",$ChIdx_s);
                    #-----------------------------------------------------------------------------------
                    my $TxInfoLine_s = "\n/*---Cfg:[".$CfgIdx_s."]".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."---Device:".$dev_s."---Sequence:".$seq_s."[".($ChIdx_s+1)."/".scalar(@{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}})."]".
                                       "---------------------------------------------*/\n";
                    $cFileTx_s .= $TxInfoLine_s;

                    $hFileTx_s .= $TxInfoLine_s;
                    $hFileTx_s .= "#define ".$chNamePb_s."_Len ".scalar @{$ch_ph->{TxVal}}."u\n";

                    #-----------------------------------------------------------------------------------
                    # in case of ROM we use the variable directly by SPI-DMA - therefore locate them into DMA usable ROM area
                    if ( $ch_ph->{TxLoc} eq "ROM" )
                    {
                        $hFileTx_s .= "RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, ".$chNamePb_s."_Tx_cauo[".$chNamePb_s."_Len] );\n";

                        $cFileTx_s .= "RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  ".$chNamePb_s."_Tx_cauo[".$chNamePb_s."_Len] ) =     \n";

                        $cFileTx_s .= "{\n";
                        my $line_s = "    ";
                        foreach my $val_s( @{$ch_ph->{TxVal}} )
                        {
                            # write the TXRAM/TXFLASH elements
                            # hex value - use cmd as given
                            my $cmd_s = $val_s;
                            if    ($val_s =~ m/^0x/)
                            {
                                # $cmd_s = $val_s;
                            }
                            # stringvalue - update name in case of _REGINI_ is used
                            elsif ($val_s =~ m/^\D/)
                            {
                                $cmd_s =~ s/_REGINI_/_REGINI_P${CfgIdx_s}_D${dev_s}_/;
                            }
                            # decimal value - convert to hex value
                            else
                            {
                                $cmd_s = "0x".sprintf("%04Xu",$val_s);
                            }

                            $line_s .= $cmd_s.",";
                            if ( 100 < length($line_s) )
                            {
                                # copy line to TX buffer
                                $cFileTx_s .= $line_s."\n";

                                #reset line
                                $line_s = "    ";
                            }
                        }
                        $cFileTx_s.= $line_s."\n};\n";
                        # remove trailing comma because of the CCecker
                        $cFileTx_s =~ s/(.+),/$1 /s;
                    }

                    #-----------------------------------------------------------------------------------
                    # in case of RAM we use the variable to initialise the RAM buffer during ini time
                    # therefore locate them somewhere into RAM
                    elsif( $ch_ph->{TxLoc} eq "RAM" )
                    {
                        $hFileTx_s .= "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     \n".
                                      "#include \"rba_IoExtFscSrv_MemMap.h\"                                   \n".
                                      "extern const Spi_DataType ".$chNamePb_s."_Tx_cauo[".$chNamePb_s."_Len]; \n".
                                      "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      \n".
                                      "#include \"rba_IoExtFscSrv_MemMap.h\"                                   \n";

                        $cFileTx_s .= "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     \n".
                                      "#include \"rba_IoExtFscSrv_MemMap.h\"                                   \n".
                                      "const Spi_DataType ".$chNamePb_s."_Tx_cauo[".$chNamePb_s."_Len] =       \n";

                        $cFileTx_s .= "{                                                                       \n";
                        my $line_s = "    ";
                        foreach my $val_s( @{$ch_ph->{TxVal}} )
                        {
                            # write the TXRAM/TXFLASH elements
                            # hex value - use cmd as given
                            my $cmd_s = $val_s;
                            if    ($val_s =~ m/^0x/)
                            {
                                # $cmd_s = $val_s;
                            }
                            # stringvalue - update name in case of _REGINI_ is used
                            elsif ($val_s =~ m/^\D/)
                            {
                                $cmd_s =~ s/_REGINI_/_REGINI_P${CfgIdx_s}_D${dev_s}_/;
                            }
                            # decimal value - convert to hex value
                            else
                            {
                                $cmd_s = "0x".sprintf("%04X",$val_s);
                            }

                            $line_s .= $cmd_s.",";
                            if ( 100 < length($line_s) )
                            {
                                # copy lin to tx buffer
                                $cFileTx_s .= $line_s."\n";

                                #reset line
                                $line_s = "    ";
                            }
                        }
                        $cFileTx_s.= $line_s."\n};\n";
                        # remove trailing comma because of the CCecker
                        $cFileTx_s =~ s/(.+),/$1 /s;

                        $cFileTx_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      \n".
                                      "#include \"rba_IoExtFscSrv_MemMap.h\"                                   \n";
                    }
                    else
                    {
                       # nothing to do
                       # RAM1 is not located because only the first value is needed for initialisation
                       #      and this is done by immediate copy
                       # NO   nothing located SPI itself sends dummy during the transmit
                    }
                    #---------------------------------------------------------------------------------------
                    # prepare next channel number
                    #---------------------------------------------------------------------------------------
                    $ChIdx_s++;
                } # foreach my $ch_ph ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}} )
            } # foreach my $seq_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi} } )
        } # foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
    } # foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    $hFileTx_s .= "\n";
    $cFileTx_s .= "\n";

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    #---------------------------------------------------------------------------------------
    # create Channel struct - ROM/RAM depends on TxLoc
    #---------------------------------------------------------------------------------------
    my $hFileCh_s = "/*-----------------------------------------------------------------------------------------*/\n".
                    "/*  Channel control structs                                                                */\n".
                    "/*-----------------------------------------------------------------------------------------*/\n".
                    "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                 \n".
                    "#include \"rba_IoExtFscSrv_MemMap.h\"                               \n";
    my $cFileCh_s = "/*-----------------------------------------------------------------------------------------*/\n".
                    "/*  Channel control structs                                                                */\n".
                    "/*-----------------------------------------------------------------------------------------*/\n".
                    "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                 \n".
                    "#include \"rba_IoExtFscSrv_MemMap.h\"                               \n";

    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
        {
            foreach my $seq_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi} } )
            {
                my $seqNamePb_s = "rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_".$seq_s;  #      name =  rba_IoExtFscSrv_C0_D0_Ver - with postbuild index
                my $ChIdx_s = 0;

                foreach my $ch_ph ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}} )
                {
                    my $chNamePb_s  = "rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_".$seq_s."_".sprintf("%02d",$ChIdx_s);
                    my $chName_s    = "rba_IoExtFscSrv_D".$dev_s."_".$seq_s."_".sprintf("%02d",$ChIdx_s);

                    if ( $ch_ph->{TxLoc} =~ m/RAM/ )  # location of RX ram
                    {
                        $hFileCh_s .= "extern const rba_IoExtFscSrv_RamCh_tst ".$chNamePb_s."_cs;          \n";

                        $cFileCh_s .= "const rba_IoExtFscSrv_RamCh_tst  ".$chNamePb_s."_cs =               \n".
                                      "{                                                                   \n".
                                      sprintf("    %-82s, /* TX-RAM data pointer */ \n","&".$chName_s."_Tx_auo[0]");
                    }
                    else
                    {
                        $hFileCh_s .= "extern const rba_IoExtFscSrv_RomCh_tst ".$chNamePb_s."_cs;          \n";

                        $cFileCh_s .= "const rba_IoExtFscSrv_RomCh_tst  ".$chNamePb_s."_cs =               \n".
                                      "{                                                                   \n".
                                      sprintf("    %-82s, /* TX-ROM data pointer */ \n","&".$chNamePb_s."_Tx_cauo[0]");
                    }
                    #- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                    if ( $ch_ph->{RxLoc} eq "RAM" )  # location of RX ram
                    {
                        # rx buffer without config set part - used for all config set with the maximum length
                        $cFileCh_s .= sprintf("    %-82s, /* RX-RAM data pointer */ \n","&".$chName_s."_Rx_auo[0]");
                    }
                    else
                    {
                        $cFileCh_s .= sprintf("    %-82s, /* RX-RAM data pointer */ \n","NULL_PTR");
                    }
                    #- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                    # if not last channel then link to next channel
                    if ($ChIdx_s < ((scalar (@{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}}))-1) )
                    {
                        $cFileCh_s .= sprintf("    %-82s, /* ptr to next channel of the sequence */ \n","&".$seqNamePb_s."_".sprintf("%02d",($ChIdx_s+1))."_cs");
                    }
                    else
                    {
                        $cFileCh_s .= sprintf("    %-82s, /* last channel of this sequence */ \n","NULL_PTR");
                    }
                    #- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                    $cFileCh_s .= sprintf("    %-82s, /* Channel ID                          */ \n","SpiConf_SpiChannel_".$chName_s);
                    $cFileCh_s .= sprintf("    %-82s  /* Spi transfer length                 */ \n",$chNamePb_s."_Len");
                    $cFileCh_s .=     "};                                                                  \n";

                    #---------------------------------------------------------------------------------------
                    # prepare next channel number
                    #---------------------------------------------------------------------------------------
                    $ChIdx_s++;
                } # foreach my $ch_ph ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}} )
            } # foreach my $seq_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi} } )
        } # foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
    } # foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )

    $hFileCh_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED \n".
                  "#include \"rba_IoExtFscSrv_MemMap.h\"            \n\n";
    $cFileCh_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED \n".
                  "#include \"rba_IoExtFscSrv_MemMap.h\"            \n\n";

    #---------------------------------------------------------------------------------------
    # create callbacks
    #---------------------------------------------------------------------------------------
    my $hFileClb_s = "/*-----------------------------------------------------------------------------------------*/\n".
                     "/*  Callbacks                                                                              */\n".
                     "/*-----------------------------------------------------------------------------------------*/\n".
                     "#define RBA_IOEXTFSCSRV_START_SEC_CODE_FAST                                                  \n".
                     "#include \"rba_IoExtFscSrv_MemMap.h\"                                                        \n";
    my $cFileClb_s = "/*-----------------------------------------------------------------------------------------*/\n".
                     "/*  Callbacks                                                                              */\n".
                     "/*  called by spi after finished transmission                                              */\n".
                     "/*  must be void void to be context undependent                                            */\n".
                     "/*-----------------------------------------------------------------------------------------*/\n".
                     "#define RBA_IOEXTFSCSRV_START_SEC_CODE_FAST                                                  \n".
                     "#include \"rba_IoExtFscSrv_MemMap.h\"                                                        \n";

    my $ClbIdx_s = 0;
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
        {
            foreach my $seq_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi} } )
            {
                my $seqNamePb_s = "rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_".$seq_s;  #      name =  rba_IoExtFscSrv_C0_D0_Ver - with postbuild index
                my $ChIdx_s = 0;

                foreach my $ch_ph ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}} )
                {
                    if (exists $ch_ph->{ClBck} )
                    {
                        # check if the callback is really at the last channel of the sequence
                        # up to now nothing else is supported here
                        if( ! ( ( $ChIdx_s + 1 ) == scalar @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}} ) )
                        {
                            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Spi.pm) - internal error              \n". ### error
                                               "#                                                              \n". ### error
                                               "# Callback requested for spi channel which is NOT last         \n". ### error
                                               "# one of the spi sequence.                                     \n". ### error
                                               "# We are only support callback on the last channel of the      \n". ### error
                                               "# sequence to reduce interrupt load on the system.             \n". ### error
                                               "#                                                              \n". ### error
                                               "# spi-sequence              : ".$seqNamePb_s."                 \n". ### error
                                               "# number og channels        : ".$ChIdx_s."                     \n". ### error
                                               "# current spi channel index : ".$ChIdx_s."                     \n". ### error
                                               "# Callback                  : ".$ch_ph->{ClBck}."              \n". ### error
                                               "#                                                              \n"  ### error
                                              );                                                                    ### error
                        }
                        # expand the required callback function
                        my $callbackfunction = $ch_ph->{ClBck} ;
                        # replace sequence name
                        $callbackfunction =~ s/<\/SEQ\/>/$seq_s/g;
                        # replace device number
                        $callbackfunction =~ s/<\/DEV\/>/$dev_s/g;
                        # replace device number
                        $callbackfunction =~ s/<\/TYPE\/>/$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType}/g;

                        # store back the expanded callback function - used later on for the spi pushes
                        $ch_ph->{ClBck} = $callbackfunction;

                        if ( ! ( exists $DB_ph->{ClbFunc}{$callbackfunction}) )
                        {
                            # new callback function  - create a wrapper
                            my $callbackwrapper = "rba_IoExtFscSrv_Clb".$ClbIdx_s."_wrapper";

                            # store the new callbackfunction
                            $DB_ph->{ClbFunc}{$callbackfunction} = $callbackwrapper;

                            # create the used callback wrapper
                            $hFileClb_s  .= "extern void ".$callbackwrapper."(void); \n";

                            #get callback function which hold probably placeholder
                            # e.g "rba_IoExtFscSrv_</SEQ/>_</TYPE/>_Callback(</DEV/>u)"

                            $cFileClb_s  .= "void ".$callbackwrapper."(void)                                \n".
                                            "{                                                              \n".
                                            "    ".$callbackfunction.";                                     \n".
                                            "}                                                              \n";
                            #---------------------------------------------------------------------------------------
                            # prepare next callback number
                            #---------------------------------------------------------------------------------------
                            $ClbIdx_s++;
                        }
                    }

                    #---------------------------------------------------------------------------------------
                    # prepare next channel number
                    #---------------------------------------------------------------------------------------
                    $ChIdx_s++;
                } # foreach my $ch_ph ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}} )
            } # foreach my $seq_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi} } )
        } # foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
    } # foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )

    $hFileClb_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST         \n".
                   "#include \"rba_IoExtFscSrv_MemMap.h\"            \n\n";
    $cFileClb_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST         \n".
                   "#include \"rba_IoExtFscSrv_MemMap.h\"            \n\n";

    #---------------------------------------------------------------------------------------
    # create spi push
    #---------------------------------------------------------------------------------------
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
        {
            #---------------------------------------------------------------------------------------
            # prepare the push to the spi module
            #---------------------------------------------------------------------------------------
            my @pushSPIseq_a     = ();          # SPI configuration for each SPI sequence af all FSC device
            my @pushSPIjob_a     = ();          # SPI configuration for each SPI job af all FSC device
            my @pushSPIcha_a     = ();          # SPI configuration for each SPI channel af all FSC device

            foreach my $seq_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi} } )
            {
                my $seqName_s   = "rba_IoExtFscSrv_D".$dev_s."_".$seq_s;             #  seqName_s =  rba_IoExtFscSrv_DC0_Ver
                my $ChIdx_s = 0;

                foreach my $ch_ph ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}} )
                {
                    my $chName_s    = $seqName_s."_".sprintf("%02d",$ChIdx_s);       #   chName_s =  rba_IoExtFscSrv_C0_Ver_00 ( = jobName_s)

                    #-----------------------------------------------------------------------------------
                    #  plane list of all channels
                    #-----------------------------------------------------------------------------------
                    push @pushSPIcha_a,
                    {(
                        SpiChannel__KEY       => {content => $chName_s},
                        SpiChannelType        => {content => "EB"},
                        SpiDataWidth          => {content => 16},
                        SpiDefaultData        => {content => 0xffff},
                        SpiEbMaxLength        => {content => scalar @{$ch_ph->{TxVal}}},
                        SpiTransferStart      => {content => "MSB"},
                    )};

                    #-----------------------------------------------------------------------------------
                    # in case we use different baudrates dung init time and runtime we must
                    # select different spi hw units which are mapped to the same chip select
                    # !! all used HW units must be also configured in the spi !!
                    #-----------------------------------------------------------------------------------
                    my $DevName_s = "Fsc_".$dev_s;

                    if (   ( $DB_ph->{datCfg}{$CfgIdx_s}{NumBaudrate} == 2)  # check if use different baudrates for ini and runtime
                        && ( exists $ch_ph->{usage} )                        # check if the usage is given
                        && ( $ch_ph->{usage} eq "iniTime")                   # check if this is job is transfered during init time
                       )
                    {   # used during initialiastion time and require different baudrate -> use ini device with different baudrate
                        $DevName_s = "Fsc_".$dev_s."_Ini";
                    }

                    #-----------------------------------------------------------------------------------
                    #  list of all jobs ( here the assignment to the device is done)
                    #-----------------------------------------------------------------------------------
                    push @pushSPIjob_a,
                    {(
                        SpiJob__KEY           => {content => $chName_s."_job"},  # job name same as channel name ( one to one correlation )
                        SpiJobPriority        => {content => $ch_ph->{Prio}},
                        SpiRbJobTrsmMod       => {content => "CONTINUOUS"},
                        SpiDeviceAssignment   => {content => "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}."/".$DevName_s},
                        SpiChannelList        => [{
                                                     SpiChannelList__KEY   => {content => $chName_s."_ChList"},
                                                     SpiChannelIndex       => {content => 0},
                                                     SpiChannelAssignment  => {content => "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}."/".$chName_s},
                                                 }]
                    )};

                    #-----------------------------------------------------------------------------------
                    #  list of all sequences (assignment to list of jobs is done)
                    #-----------------------------------------------------------------------------------
                    if (exists $ch_ph->{ClBck} )
                    {
                        push @pushSPIseq_a,
                        {(
                            SpiSequence__KEY         => {content => $seqName_s},
                            SpiInterruptibleSequence => {content => "true"},
                            SpiSeqEndNotification    => {content => $DB_ph->{ClbFunc}{$ch_ph->{ClBck}} }, # name of callback wrapper
                            SpiJobAssignment         => [{
                                                            content => "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}."/".$chName_s."_job",    # job name same as channel name ( one to one correlation )
                                                        }]
                        )};
                    }
                    else
                    {
                        push @pushSPIseq_a,
                        {(
                            SpiSequence__KEY         => {content => $seqName_s},
                            SpiInterruptibleSequence => {content => "true"},
                            SpiJobAssignment         => [{
                                                            content => "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}."/".$chName_s."_job",    # job name same as channel name ( one to one correlation )
                                                        }]
                        )};
                    }

                    #---------------------------------------------------------------------------------------
                    # prepare next channel number
                    #---------------------------------------------------------------------------------------
                    $ChIdx_s++;
                } # foreach my $ch_ph ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi}{$seq_s}} )
            } # foreach my $seq_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{spi} } )

            #---------------------------------------------------------------------------------------
            #  push SPI data (separate for each device of each config set)
            #---------------------------------------------------------------------------------------
            my @pushSPIdev_a  = ();          # SPI configuration for spi device

            # overrule the default baudrate by the given baudrate
            if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{SpiRunBaudrate} )
            {
                push @pushSPIdev_a ,
                {(
                    SpiExternalDevice__KEY => {content => "Fsc_".$dev_s},
                    SpiBaudrate            => {content => $DB_ph->{datCfg}{$CfgIdx_s}{SpiRunBaudrate} },
                    SpiDataShiftEdge       => {content => "LEADING"},
                    SpiRbDevDelayInact     => {content => 500},   #250 - further value
                    SpiRbDevDelayLead      => {content => 500},   #50  - further value
                    SpiRbDevDelayTrail     => {content => 500},   #125 - further value
                )},
            }
            else
            {
                push @pushSPIdev_a ,
                {(
                    SpiExternalDevice__KEY => {content => "Fsc_".$dev_s},
                    SpiDataShiftEdge       => {content => "LEADING"},
                    SpiRbDevDelayInact     => {content => 500},   #250 - further value
                    SpiRbDevDelayLead      => {content => 500},   #50  - further value
                    SpiRbDevDelayTrail     => {content => 500},   #125 - further value
                )},
            }

            # setup the ini baudrate by the given baudrate
            if ( $DB_ph->{datCfg}{$CfgIdx_s}{NumBaudrate} == 2)  # only needed in case of different baudrates
            {
                if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{SpiIniBaudrate} )
                {
                    push @pushSPIdev_a ,
                    {(
                        SpiExternalDevice__KEY => {content => "Fsc_".$dev_s."_Ini"},
                        SpiBaudrate            => {content => $DB_ph->{datCfg}{$CfgIdx_s}{SpiIniBaudrate} },
                        SpiDataShiftEdge       => {content => "LEADING"},
                        SpiRbDevDelayInact     => {content => 500},   #250 - further value
                        SpiRbDevDelayLead      => {content => 500},   #50  - further value
                        SpiRbDevDelayTrail     => {content => 500},   #125 - further value
                    )},
                }
                else
                {
                    push @pushSPIdev_a ,
                    {(
                        SpiExternalDevice__KEY => {content => "Fsc_".$dev_s."_Ini"},
                        SpiDataShiftEdge       => {content => "LEADING"},
                        SpiRbDevDelayInact     => {content => 500},   #250 - further value
                        SpiRbDevDelayLead      => {content => 500},   #50  - further value
                        SpiRbDevDelayTrail     => {content => 500},   #125 - further value
                    )},
                }
            }

            #---------------------------------------------------------------------------------------
            #  push SPI data (separate for each device of each config set)
            #---------------------------------------------------------------------------------------
            if ( $DB_ph->{action} eq "FORWARD" )
            {
                rba_IoExtFscSrv_EcucProc::Push("rba_IoExtFscSrv",["Spi"],
                                   {( Spi__KEY  => {content => "Spi"},
                                      SpiDriver => {SpiDriver__KEY    => {content => "SpiDriver".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}},
                                                    FileRef           => "rba_IoExtFscSrv_Spi.pm",
                                                    SpiSequence       => [ @pushSPIseq_a ],
                                                    SpiJob            => [ @pushSPIjob_a ],
                                                    SpiChannel        => [ @pushSPIcha_a ],
                                                    SpiExternalDevice => [ @pushSPIdev_a ],
                                                   },
                                   )},
                                   "/AUTOSAR_Spi/EcucModuleDefs",
                                   $DB_ph->{dir}{dumps}
                                  );
            }

        } # foreach my $dev_s (0..$DB_ph->{$CfgIdx_s}{maxDev})

        #-----------------------------------------------------------------------------------------------------------
        # create rba_IoExtFscSrv_Channel_cas
        #-----------------------------------------------------------------------------------------------------------
        # no gap in device list
        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}})
        {
            # open variables decleration
            $hFileExt_s .=     "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                         \n".
                               "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                                       \n".
                               "extern const rba_IoExtFscSrv_ChannelC_tst  rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Channel_cast[RBA_IOEXTFSCSRV_P".$CfgIdx_s."_D".$dev_s."_NUM_CHA];\n".
                               "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                                          \n".
                               "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                                     \n\n";

            $cFileDec_s .=     "                                                                                                                            \n".
                               "/*--------------------------------------------------------------------*/                                                    \n".
                               "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                         \n".
                               "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                                       \n".
                               "const rba_IoExtFscSrv_ChannelC_tst  rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Channel_cast[RBA_IOEXTFSCSRV_P".$CfgIdx_s."_D".$dev_s."_NUM_CHA]=       \n".
                               "{                                                                                                                           \n";
            # probably gap in channel list
            foreach my $ch_s ( 1 .. $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numCha} )
            {
                $cFileDec_s .= "    { /*DEV".$dev_s." CHA".$ch_s."   */ \n";

                if(    ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s} )
                    && ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry} )
                  )
                {
                    $cFileDec_s .= "        {                                                                                                 \n".
                                   "            &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Co".$ch_s."_00_cs,  /* ptr to first Co channel */ \n".
                                   "            SpiConf_SpiSequence_rba_IoExtFscSrv_D".$dev_s."_Co".$ch_s."     /* sequence id             */ \n".
                                   "        },                                                                                                \n";

                    if ($DB_ph->{rules}{Silicon3325} eq "AC")
                    {
                        # needed to support both silicon of the 3325 at the same time
                        # in case of 625 a identical entry is created - otherwise we cannot use the same data type
                        my $age_s = "";
                        if( "T1" eq $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType} )
                        {
                            $age_s .= "OLD";
                        }
                        $cFileDec_s .= "        {                                                                                                 \n".
                                       "            &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Co".$ch_s.$age_s."_00_cs,  /* ptr to first Co channel */ \n".
                                       "            SpiConf_SpiSequence_rba_IoExtFscSrv_D".$dev_s."_Co".$ch_s.$age_s."     /* sequence id             */ \n".
                                       "        },                                                                                                \n";
                    }
                }
                else
                {
                    $cFileDec_s .= "        {   /* no code */                                                                                 \n".
                                   "            RBA_IOEXTFSCSRV_ROMSEQ_TST_NULL                                                               \n".
                                   "        },                                                                                                \n";
                    if ($DB_ph->{rules}{Silicon3325} eq "AC")
                    {
                        $cFileDec_s .= "        {   /* no OLD code */                                                                             \n".
                                       "            RBA_IOEXTFSCSRV_ROMSEQ_TST_NULL                                                               \n".
                                       "        },                                                                                                \n";
                    }
                }

                if( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s} )
                {
                    $cFileDec_s .= "        {                                                                                                 \n".
                                   "            &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_St".$ch_s."_00_cs,  /* ptr to first St channel */ \n".
                                   "            SpiConf_SpiSequence_rba_IoExtFscSrv_D".$dev_s."_St".$ch_s."     /* sequence id             */ \n".
                                   "        },                                                                                                \n";
                    $cFileDec_s .= "        {                                                                                                 \n".
                                   "            RBA_IOEXTFSCSRV_STARTREGC_TST_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType}."        \n".
                                   "        },                                                                                                \n";
                }
                else
                {
                    $cFileDec_s .= "        {   /* no start register access */                                                                \n".
                                   "            RBA_IOEXTFSCSRV_RAMSEQ_TST_NULL                                                               \n".
                                   "        },                                                                                                \n";
                    $cFileDec_s .= "        {   /* no start register access */                                                                \n".
                                   "            RBA_IOEXTFSCSRV_STARTREGC_TST_NULL                                                            \n".
                                   "        },                                                                                                \n";
                }
                $cFileDec_s .=     "    },                                                                                                    \n";
            }
            # remove trailing comma of last array element because of the CCecker
            $cFileDec_s =~ s/(.+),/$1 /s;

            $cFileDec_s .=     "};                                                                                                         \n".
                               "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                         \n".
                               "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                    \n\n";
        }

        #-----------------------------------------------------------------------------------------------------------
        # create rba_IoExtFscSrv_Device_cas
        #-----------------------------------------------------------------------------------------------------------
        # open variables declaration
        $hFileExt_s .=     "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                          \n".
                           "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                                        \n".
                           "extern const rba_IoExtFscSrv_DeviceC_tst  rba_IoExtFscSrv_P".$CfgIdx_s."_Device_cast[RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_DEV];\n".
                           "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                                           \n".
                           "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                                      \n\n";

        $cFileDec_s .=     "                                                                                                                             \n".
                           "/*--------------------------------------------------------------------*/                                                     \n".
                           "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                          \n".
                           "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                                        \n".
                           "const rba_IoExtFscSrv_DeviceC_tst  rba_IoExtFscSrv_P".$CfgIdx_s."_Device_cast[RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_DEV]=       \n".
                           "{                                                                                                                            \n";
        foreach my $dev_s ( sort keys%{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}})
        {
            $cFileDec_s .= "    { /*DEV".$dev_s." */                                                                                  \n".
                           "       {                                                                                                  \n".
                           "           &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Ver_00_cs,    /* ptr to first Ver channel  */      \n".
                           "           SpiConf_SpiSequence_rba_IoExtFscSrv_D".$dev_s."_Ver       /* sequence id               */      \n".
                           "       },                                                                                                 \n".
                           "       {                                                                                                  \n".
                           "           &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Reg_00_cs,    /* ptr to first Reg channel  */      \n".
                           "           SpiConf_SpiSequence_rba_IoExtFscSrv_D".$dev_s."_Reg       /* sequence id               */      \n".
                           "       },                                                                                                 \n";

            if ($DB_ph->{rules}{Silicon3325} eq "AC")
            {
                # needed to support both silicon of the 3325 at the same time
                # in case of 625 a identical entry is created - otherwise we cannot use the same data type
                my $age_s = "";
                if( "T1" eq $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType} )
                {
                    $age_s .= "OLD";
                }
                $cFileDec_s .= "       {                                                                                                  \n".
                               "           &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Reg". $age_s."_00_cs,    /* ptr to first Reg channel  */      \n".
                               "           SpiConf_SpiSequence_rba_IoExtFscSrv_D".$dev_s."_Reg". $age_s."       /* sequence id               */      \n".
                               "       },                                                                                                 \n";
            }
            $cFileDec_s .= "       {                                                                                                  \n".
                           "           &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Clk_00_cs,    /* ptr to first Clk channel  */      \n".
                           "           SpiConf_SpiSequence_rba_IoExtFscSrv_D".$dev_s."_Clk       /* sequence id               */      \n".
                           "       },                                                                                                 \n".
                           "       {                                                                                                  \n".
                           "           &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Exe_00_cs,    /* ptr to first Exe channel  */      \n".
                           "           SpiConf_SpiSequence_rba_IoExtFscSrv_D".$dev_s."_Exe       /* sequence id               */      \n".
                           "       },                                                                                                 \n".
                           "       {                                                                                                  \n".
                           "           &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Sta_00_cs,    /* ptr to first Sta channel  */      \n".
                           "           SpiConf_SpiSequence_rba_IoExtFscSrv_D".$dev_s."_Sta       /* sequence id               */      \n".
                           "       },                                                                                                 \n".
                           "       {                                                                                                  \n".
                           "           &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Isr_00_cs,    /* ptr to first Isr channel  */      \n".
                           "           SpiConf_SpiSequence_rba_IoExtFscSrv_D".$dev_s."_Isr       /* sequence id               */      \n".
                           "       },                                                                                                 \n".
                           "       {                                                                                                  \n".
                           "           &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Dve_00_cs,    /* ptr to first Dve channel  */      \n".
                           "           SpiConf_SpiSequence_rba_IoExtFscSrv_D".$dev_s."_Dve       /* sequence id               */      \n".
                           "       },                                                                                                 \n";
            if ($DB_ph->{rules}{RegMon} eq "enable")
            {
            $cFileDec_s .= "       {                                                                                                  \n".
                           "           &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_RegMon_00_cs, /* ptr to first RegMon channel */    \n".
                           "           SpiConf_SpiSequence_rba_IoExtFscSrv_D".$dev_s."_RegMon    /* sequence id                 */    \n".
                           "       },                                                                                                 \n";
            }
            $cFileDec_s .= "       &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_SetupSpiEb,       /* itf-ptr to setup spi stuff   */   \n".
                           "       &rba_IoExtFscSrv_D".$dev_s."_Isr_Ini,             /* itf-ptr to setup irq stuff   */   \n".
                           "       &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_IsrCallback_cs,   /* pointer to the ISR callbacks */   \n".
                           "       &rba_IoExtFscSrv_P".$CfgIdx_s."_D".$dev_s."_Channel_cast[0],  /* pointer to the Channel Const */   \n".
                           "       &rba_IoExtFscSrv_D".$dev_s."_Channel_ast[0],      /* pointer to the Channel Var   */   \n".
                           "       RBA_IOEXTFSCSRV_P".$CfgIdx_s."_D".$dev_s."_NUM_CHA,           /* number of channels           */   \n";

            if ($DB_ph->{rules}{PeriMon} eq "enable")
            {
            $cFileDec_s .= "       RBA_IOEXTFSCSRV_REGINI_P".$CfgIdx_s."_D".$dev_s."_SPI_CONFIG, /* expected value for SPIconfig reg - used for PeriMon */   \n";
            }

            # setup id for 3325 C-Silicon or 625 D-silicon
            $cFileDec_s .= "     ( RBA_IOEXTFSCSRV_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType}."_IDENT | RBA_IOEXTFSCSRV_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType}."_REVISION ), /* expected value for ident reg - used during INI */   \n";

            if ($DB_ph->{rules}{Silicon3325} eq "AC")
            {
                # needed to support both silicon of the 3325 at the same time
                # in case of 625 a identical entry is created - otherwise we cannot use the same data type
                my $age_s = "";
                if( "T1" eq $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType} )
                {
                    $age_s .= "OLD";
                }
               $cFileDec_s .= "     ( RBA_IOEXTFSCSRV_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType}."_IDENT | RBA_IOEXTFSCSRV_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType}."_REVISION".$age_s." ) /* expected value for ident reg - used during INI */   \n";
            }
            $cFileDec_s .= "    },                                                                                                    \n";
        }
        # remove trailing comma of last array element because of the CCecker
        $cFileDec_s =~ s/(.+),/$1 /s;

        $cFileDec_s .=     "};                                                                                                        \n".
                           "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                        \n".
                           "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                   \n\n";

    } # foreach my $CfgIdx_s (0..($DB_ph->{numCfg}-1))

    #-----------------------------------------------------------------------------------------------------------
    # create rba_IoExtFscSrv_Dx_Channel_as
    #-----------------------------------------------------------------------------------------------------------
    $hFileExt_s .= "#define RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED                               \n".
                   "#include \"rba_IoExtFscSrv_MemMap.h\"                                                   \n";
    $cFileDec_s .= "#define RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED                               \n".
                   "#include \"rba_IoExtFscSrv_MemMap.h\"                                                   \n";
    foreach my $dev_s ( sort keys %{$DB_ph->{maxCha}})
    {
        #-----------------------------------------------------------------------------------------------------------
        # create rba_IoExtFscSrv_Channel_ast
        #-----------------------------------------------------------------------------------------------------------
        $hFileExt_s .= "extern rba_IoExtFscSrv_Channel_tst  rba_IoExtFscSrv_D".$dev_s."_Channel_ast[];          \n";

        $cFileDec_s .= "rba_IoExtFscSrv_Channel_tst  rba_IoExtFscSrv_D".$dev_s."_Channel_ast[RBA_IOEXTFSCSRV_D".$dev_s."_ALL_NUM_CHA];     \n";
    }
    $hFileExt_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED                                \n".
                   "#include \"rba_IoExtFscSrv_MemMap.h\"                                                 \n\n";
    $cFileDec_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED                                \n".
                   "#include \"rba_IoExtFscSrv_MemMap.h\"                                                 \n\n";

    #-----------------------------------------------------------------------------------------------------------
    # create rba_IoExtFscSrv_Device_ast (once for all config sets with max device number)
    #-----------------------------------------------------------------------------------------------------------
    $cFileDec_s .= "#define RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED                               \n".
                   "#include \"rba_IoExtFscSrv_MemMap.h\"                                                   \n".
                   "rba_IoExtFscSrv_Device_tst  rba_IoExtFscSrv_Device_ast[RBA_IOEXTFSCSRV_ALL_NUM_DEV];    \n".
                   "#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED                                \n".
                   "#include \"rba_IoExtFscSrv_MemMap.h\"                                                   \n";

    #---------------------------------------------------------------------------------------
    #  add the interrupt code/defines to the files (once for all config set)
    #---------------------------------------------------------------------------------------
    foreach my $dev_s (sort keys %{$DB_ph->{isrHfile}})
    {
        $hFileCod_s .= $DB_ph->{isrHfile}{$dev_s};
    }
    foreach my $dev_s (sort keys %{$DB_ph->{isrCfile}})
    {
        $cFileCod_s .= $DB_ph->{isrCfile}{$dev_s};
    }

    ################################################################################################
    #
    #  IIIII  N    N   CCCC  L      U   U  DDD    EEEEE
    #    I    NN   N  C      L      U   U  D  D   E
    #    I    N N  N  C      L      U   U  D   D  E
    #    I    N N  N  C      L      U   U  D   D  EEEE
    #    I    N  N N  C      L      U   U  D   D  E
    #    I    N   NN  C      L      U   U  D  D   E
    #  IIIII  N    N   CCCC  LLLLL   UUU   DDD    EEEEE
    #
    ################################################################################################

    # write all required include files
    $cFileInc_s .= "/*-------------------------------------------------------------------------------------*/\n".
                   "/* additional include files placed here ( not needed before )                          */\n".
                   "/*-------------------------------------------------------------------------------------*/\n";
    foreach my $includeFileName_s (sort keys %{$DB_ph->{includeFiles}})
    {
        $cFileInc_s .= "/* ".$DB_ph->{includeFiles}{$includeFileName_s}." times needed */\n";
        $cFileInc_s .= "#include \"".$includeFileName_s."\"\n";
    }
    $cFileInc_s .= "\n";

    ################################################################################################
    ################################################################################################
    # collect all data for the generated files

    my $fileH_s .=               $hFileRB_s . $hFileMethod_s . $hFileSpiIni_s . $hFileTx_s . $hFileCh_s . $hFileExt_s . $hFileClb_s . $hFileCod_s;
    my $fileC_s .= $cFileInc_s . $cFileRB_s . $cFileMethod_s . $cFileSpiIni_s . $cFileTx_s . $cFileCh_s . $cFileDec_s . $cFileClb_s . $cFileCod_s;

    return($fileC_s , $fileH_s , $danger_s.$fileR_s );
}
