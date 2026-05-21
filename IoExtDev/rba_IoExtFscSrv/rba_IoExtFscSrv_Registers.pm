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
# %Register_h - hold all register stuff
#
# sub eval_register - main entry called by rba_IoExtFscSrv_EcucProc.pm
#
# sub hex2bin
# sub bin2hexvalue
# sub bin2hexmask
# sub bini2bin
# sub GetRegAddr               # get addreass of a register (type specific)
# sub GetRegDefault            # get default value of a register (type specific)
# sub GetUcodeRegDefines       # setup #defines for microcode which are device dependent and always needed
#####################################################################################################
package rba_IoExtFscSrv_Registers;
require Exporter;
use Data::Dumper;
use strict;

####################################################################################################
    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    my %Register_h =
    (
        # -------------------------------------------------------------------------------------------------
        # Device eMGS625
        #
        #  device hold 2 channels each with 2 sequencer
        #
        T0 =>
        {
            Channel =>
            {
            # -------------------------------------------------------------------------------------------------
            # Channel registers (exists for each channel)
            #   +------------------------------------+-------------------+
            #   | NAME (key)                         | "OFFSET"          |
            #   |                                    |                   |
            #   | name fo the register               | offset inside the |
            #   |                                    | channel spec. reg.|
            #   +------------------------------------+-------------------+
                flash_enable                    =>   {  "OFFSET" =>  0,  },
                ctrl_reg_seq0                   =>   {  "OFFSET" =>  1,  },
                ctrl_reg_seq1                   =>   {  "OFFSET" =>  2,  },
                unlock_reg                      =>   {  "OFFSET" =>  3,  },
                start_config_reg                =>   {  "OFFSET" =>  4,  },
                status_reg_seq0                 =>   {  "OFFSET" =>  5,  },
                status_reg_seq1                 =>   {  "OFFSET" =>  6,  },
                code_width                      =>   {  "OFFSET" =>  7,  },
                checksum_h                      =>   {  "OFFSET" =>  8,  },
                checksum_l                      =>   {  "OFFSET" =>  9,  },
                seq0_entry_point                =>   {  "OFFSET" => 10,  },
                seq1_entry_point                =>   {  "OFFSET" => 11,  },
                diag_routine_addr               =>   {  "OFFSET" => 12,  },
                driver_disable_routine_addr     =>   {  "OFFSET" => 13,  },
                sw_interrupt_routine_addr       =>   {  "OFFSET" => 14,  },
                seq0_irq_status                 =>   {  "OFFSET" => 15,  },
                seq1_irq_status                 =>   {  "OFFSET" => 16,  },
                counter34_prescaler             =>   {  "OFFSET" => 17,  },
                control_register_split          =>   {  "OFFSET" => 18,  },
            },

            Common =>
            {
            # -------------------------------------------------------------------------------------------------
            # Common registers (exists only 1x in the device)
            #  +-------------------------------------+---------------------+--------------------------+------------------+-----------------------+-----------------------+------------------+-----------------+-----------------------+-----------------------------+
            #  | NAME (key)                          | "ADDRESS"           | "DEFAULTVALUE"           | "MASK"           | "RESETVALUE"          | "CHANGEABLE" Bits     | "ACCESS"         | "LOCK"          | "CLASS"               | "MON"                       |
            #  |                                     |                     |                          |                  |                       |                       |                  |bits which are   | default value         | default configuration       |
            #  | name fo the register                |                     | value                    | configured bits  | reset value           |                       |                  |locked after ini |                       | for register monitoring     |
            #  |                                     |                     |                          |                  |                       | -- only for XML       | -- only for XML  | -- only for XML | -- only for XML       |                             |
            #  +-------------------------------------+---------------------+--------------------------+------------------+-----------------------+-----------------------+------------------+-----------------+-----------------------+-----------------------------+
                flash_enable_ch1                =>   { "ADDRESS" => 0x0100,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x005a, "ACCESS" => "r,w", "LOCK" => 0x005a, "CLASS" => "protected",  "MON" => "XXXXXXXXXIXIIXIX" },
                ctrl_reg_seq0_ch1               =>   { "ADDRESS" => 0x0101,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                ctrl_reg_seq1_ch1               =>   { "ADDRESS" => 0x0102,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                unlock_reg_ch1                  =>   { "ADDRESS" => 0x0103,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xbeef, "ACCESS" => "w",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                start_config_reg_ch1            =>   { "ADDRESS" => 0x0104,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                status_reg_seq0_ch1             =>   { "ADDRESS" => 0x0105,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                status_reg_seq1_ch1             =>   { "ADDRESS" => 0x0106,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                code_width_ch1                  =>   { "ADDRESS" => 0x0107,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                checksum_h_ch1                  =>   { "ADDRESS" => 0x0108,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                checksum_l_ch1                  =>   { "ADDRESS" => 0x0109,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                seq0_entry_point_ch1            =>   { "ADDRESS" => 0x010a,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0008, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                seq1_entry_point_ch1            =>   { "ADDRESS" => 0x010b,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0008, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                diag_routine_addr_ch1           =>   { "ADDRESS" => 0x010c,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                driver_disable_routine_addr_ch1 =>   { "ADDRESS" => 0x010d,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                sw_interrupt_routine_addr_ch1   =>   { "ADDRESS" => 0x010e,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                seq0_irq_status_ch1             =>   { "ADDRESS" => 0x010f,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                seq1_irq_status_ch1             =>   { "ADDRESS" => 0x0110,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                counter34_prescaler_ch1         =>   { "ADDRESS" => 0x0111,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                control_register_split_ch1      =>   { "ADDRESS" => 0x0112,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0003, "ACCESS" => "r,w", "LOCK" => 0x0003, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                flash_enable_ch2                =>   { "ADDRESS" => 0x0120,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x005a, "ACCESS" => "r,w", "LOCK" => 0x005a, "CLASS" => "protected",  "MON" => "XXXXXXXXXIXIIXIX" },
                ctrl_reg_seq0_ch2               =>   { "ADDRESS" => 0x0121,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                ctrl_reg_seq1_ch2               =>   { "ADDRESS" => 0x0122,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                unlock_reg_ch2                  =>   { "ADDRESS" => 0x0123,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xbeef, "ACCESS" => "w",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                start_config_reg_ch2            =>   { "ADDRESS" => 0x0124,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                status_reg_seq0_ch2             =>   { "ADDRESS" => 0x0125,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "parameter",  "MON" => "XXXXXXXXXXXXXXXX" },
                status_reg_seq1_ch2             =>   { "ADDRESS" => 0x0126,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "parameter",  "MON" => "XXXXXXXXXXXXXXXX" },
                code_width_ch2                  =>   { "ADDRESS" => 0x0127,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x01ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                checksum_h_ch2                  =>   { "ADDRESS" => 0x0128,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                checksum_l_ch2                  =>   { "ADDRESS" => 0x0129,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                seq0_entry_point_ch2            =>   { "ADDRESS" => 0x012a,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0008, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                seq1_entry_point_ch2            =>   { "ADDRESS" => 0x012b,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0008, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                diag_routine_addr_ch2           =>   { "ADDRESS" => 0x012c,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                driver_disable_routine_addr_ch2 =>   { "ADDRESS" => 0x012d,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                sw_interrupt_routine_addr_ch2   =>   { "ADDRESS" => 0x012e,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                seq0_irq_status_ch2             =>   { "ADDRESS" => 0x012f,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                seq1_irq_status_ch2             =>   { "ADDRESS" => 0x0130,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                counter34_prescaler_ch2         =>   { "ADDRESS" => 0x0131,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                control_register_split_ch2      =>   { "ADDRESS" => 0x0132,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0003, "ACCESS" => "r,w", "LOCK" => 0x0003, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                ls1_diag_config1                =>   { "ADDRESS" => 0x0140,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls1_diag_config2                =>   { "ADDRESS" => 0x0141,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls1_output_config               =>   { "ADDRESS" => 0x0142,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001E, "CHANGEABLE" => 0x001f, "ACCESS" => "r,w", "LOCK" => 0x001f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls2_diag_config1                =>   { "ADDRESS" => 0x0143,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls2_diag_config2                =>   { "ADDRESS" => 0x0144,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls2_output_config               =>   { "ADDRESS" => 0x0145,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001E, "CHANGEABLE" => 0x001f, "ACCESS" => "r,w", "LOCK" => 0x001f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls3_diag_config1                =>   { "ADDRESS" => 0x0146,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls3_diag_config2                =>   { "ADDRESS" => 0x0147,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls3_output_config               =>   { "ADDRESS" => 0x0148,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001E, "CHANGEABLE" => 0x001f, "ACCESS" => "r,w", "LOCK" => 0x001f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls4_diag_config1                =>   { "ADDRESS" => 0x0149,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls4_diag_config2                =>   { "ADDRESS" => 0x014a,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls4_output_config               =>   { "ADDRESS" => 0x014b,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001E, "CHANGEABLE" => 0x001f, "ACCESS" => "r,w", "LOCK" => 0x001f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls5_diag_config1                =>   { "ADDRESS" => 0x014c,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls5_diag_config2                =>   { "ADDRESS" => 0x014d,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls5_output_config               =>   { "ADDRESS" => 0x014e,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001E, "CHANGEABLE" => 0x001f, "ACCESS" => "r,w", "LOCK" => 0x001f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls6_diag_config1                =>   { "ADDRESS" => 0x014f,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls6_diag_config2                =>   { "ADDRESS" => 0x0150,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls6_output_config               =>   { "ADDRESS" => 0x0151,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001E, "CHANGEABLE" => 0x001f, "ACCESS" => "r,w", "LOCK" => 0x001f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls7_output_config               =>   { "ADDRESS" => 0x0152,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001E, "CHANGEABLE" => 0x001f, "ACCESS" => "r,w", "LOCK" => 0x001f, "CLASS" => "configured", "MON" => "XXXXXXXXXXXIIIII" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                hs1_diag_config1                =>   { "ADDRESS" => 0x0153,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs1_diag_config2                =>   { "ADDRESS" => 0x0154,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs1_output_config               =>   { "ADDRESS" => 0x0155,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001E, "CHANGEABLE" => 0x01ff, "ACCESS" => "r,w", "LOCK" => 0x01ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs2_diag_config1                =>   { "ADDRESS" => 0x0156,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs2_diag_config2                =>   { "ADDRESS" => 0x0157,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs2_output_config               =>   { "ADDRESS" => 0x0158,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001E, "CHANGEABLE" => 0x01ff, "ACCESS" => "r,w", "LOCK" => 0x01ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs3_diag_config1                =>   { "ADDRESS" => 0x0159,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs3_diag_config2                =>   { "ADDRESS" => 0x015a,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs3_output_config               =>   { "ADDRESS" => 0x015b,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001E, "CHANGEABLE" => 0x01ff, "ACCESS" => "r,w", "LOCK" => 0x01ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs4_diag_config1                =>   { "ADDRESS" => 0x015c,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs4_diag_config2                =>   { "ADDRESS" => 0x015d,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs4_output_config               =>   { "ADDRESS" => 0x015e,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001E, "CHANGEABLE" => 0x01ff, "ACCESS" => "r,w", "LOCK" => 0x01ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs5_diag_config1                =>   { "ADDRESS" => 0x015f,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs5_diag_config2                =>   { "ADDRESS" => 0x0160,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs5_output_config               =>   { "ADDRESS" => 0x0161,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001E, "CHANGEABLE" => 0x01ff, "ACCESS" => "r,w", "LOCK" => 0x01ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                err_seq0ch1_part1               =>   { "ADDRESS" => 0x0162,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH1_HS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ0CH1_HS1_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ0CH1_HS1_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ0CH1_HS2_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ0CH1_HS2_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ0CH1_HS2_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ0CH1_HS3_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ0CH1_HS3_VSRC" => 0x0080 ,
                                                                      "ERR_SEQ0CH1_HS3_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ0CH1_HS4_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ0CH1_HS4_VSRC" => 0x0400 ,
                                                                      "ERR_SEQ0CH1_HS4_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ0CH1_HS5_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ0CH1_HS5_VSRC" => 0x2000 ,
                                                                      "ERR_SEQ0CH1_HS5_CMD"  => 0x4000 ,
                                                                      "ERR_SEQ0CH1_LS1_VDS"  => 0x8000 ,
                                                                    }
                                                     },
                err_seq0ch1_part2               =>   { "ADDRESS" => 0x0163,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH1_LS1_CMD"  => 0x0001 ,
                                                                      "ERR_SEQ0CH1_LS2_VDS"  => 0x0002 ,
                                                                      "ERR_SEQ0CH1_LS2_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ0CH1_LS3_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ0CH1_LS3_CMD"  => 0x0010 ,
                                                                      "ERR_SEQ0CH1_LS4_VDS"  => 0x0020 ,
                                                                      "ERR_SEQ0CH1_LS4_CMD"  => 0x0040 ,
                                                                      "ERR_SEQ0CH1_LS5_VDS"  => 0x0080 ,
                                                                      "ERR_SEQ0CH1_LS5_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ0CH1_LS6_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ0CH1_LS6_CMD"  => 0x0400 ,
                                                                      "ERR_SEQ0CH1_LS7_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ0CH1_CKSYS"    => 0x1000 ,
                                                                    }
                                                     },
                err_seq1ch1_part1               =>   { "ADDRESS" => 0x0164,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH1_HS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ1CH1_HS1_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ1CH1_HS1_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ1CH1_HS2_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ1CH1_HS2_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ1CH1_HS2_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ1CH1_HS3_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ1CH1_HS3_VSRC" => 0x0080 ,
                                                                      "ERR_SEQ1CH1_HS3_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ1CH1_HS4_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ1CH1_HS4_VSRC" => 0x0400 ,
                                                                      "ERR_SEQ1CH1_HS4_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ1CH1_HS5_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ1CH1_HS5_VSRC" => 0x2000 ,
                                                                      "ERR_SEQ1CH1_HS5_CMD"  => 0x4000 ,
                                                                      "ERR_SEQ1CH1_LS1_VDS"  => 0x8000 ,
                                                                    }
                                                     },
                err_seq1ch1_part2               =>   { "ADDRESS" => 0x0165,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH1_LS1_CMD"  => 0x0001 ,
                                                                      "ERR_SEQ1CH1_LS2_VDS"  => 0x0002 ,
                                                                      "ERR_SEQ1CH1_LS2_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ1CH1_LS3_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ1CH1_LS3_CMD"  => 0x0010 ,
                                                                      "ERR_SEQ1CH1_LS4_VDS"  => 0x0020 ,
                                                                      "ERR_SEQ1CH1_LS4_CMD"  => 0x0040 ,
                                                                      "ERR_SEQ1CH1_LS5_VDS"  => 0x0080 ,
                                                                      "ERR_SEQ1CH1_LS5_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ1CH1_LS6_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ1CH1_LS6_CMD"  => 0x0400 ,
                                                                      "ERR_SEQ1CH1_LS7_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ1CH1_CKSYS"    => 0x1000 ,
                                                                    }
                                                     },
                err_seq0ch2_part1               =>   { "ADDRESS" => 0x0166,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH2_HS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ0CH2_HS1_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ0CH2_HS1_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ0CH2_HS2_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ0CH2_HS2_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ0CH2_HS2_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ0CH2_HS3_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ0CH2_HS3_VSRC" => 0x0080 ,
                                                                      "ERR_SEQ0CH2_HS3_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ0CH2_HS4_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ0CH2_HS4_VSRC" => 0x0400 ,
                                                                      "ERR_SEQ0CH2_HS4_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ0CH2_HS5_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ0CH2_HS5_VSRC" => 0x2000 ,
                                                                      "ERR_SEQ0CH2_HS5_CMD"  => 0x4000 ,
                                                                      "ERR_SEQ0CH2_LS1_VDS"  => 0x8000 ,
                                                                    }
                                                     },
                err_seq0ch2_part2               =>   { "ADDRESS" => 0x0167,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH2_LS1_CMD"  => 0x0001 ,
                                                                      "ERR_SEQ0CH2_LS2_VDS"  => 0x0002 ,
                                                                      "ERR_SEQ0CH2_LS2_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ0CH2_LS3_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ0CH2_LS3_CMD"  => 0x0010 ,
                                                                      "ERR_SEQ0CH2_LS4_VDS"  => 0x0020 ,
                                                                      "ERR_SEQ0CH2_LS4_CMD"  => 0x0040 ,
                                                                      "ERR_SEQ0CH2_LS5_VDS"  => 0x0080 ,
                                                                      "ERR_SEQ0CH2_LS5_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ0CH2_LS6_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ0CH2_LS6_CMD"  => 0x0400 ,
                                                                      "ERR_SEQ0CH2_LS7_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ0CH2_CKSYS"    => 0x1000 ,
                                                                    }
                                                     },
                err_seq1ch2_part1               =>   { "ADDRESS" => 0x0168,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH2_HS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ1CH2_HS1_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ1CH2_HS1_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ1CH2_HS2_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ1CH2_HS2_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ1CH2_HS2_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ1CH2_HS3_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ1CH2_HS3_VSRC" => 0x0080 ,
                                                                      "ERR_SEQ1CH2_HS3_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ1CH2_HS4_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ1CH2_HS4_VSRC" => 0x0400 ,
                                                                      "ERR_SEQ1CH2_HS4_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ1CH2_HS5_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ1CH2_HS5_VSRC" => 0x2000 ,
                                                                      "ERR_SEQ1CH2_HS5_CMD"  => 0x4000 ,
                                                                      "ERR_SEQ1CH2_LS1_VDS"  => 0x8000 ,
                                                                    }
                                                     },
                err_seq1ch2_part2               =>   { "ADDRESS" => 0x0169,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH2_LS1_CMD"  => 0x0001 ,
                                                                      "ERR_SEQ1CH2_LS2_VDS"  => 0x0002 ,
                                                                      "ERR_SEQ1CH2_LS2_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ1CH2_LS3_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ1CH2_LS3_CMD"  => 0x0010 ,
                                                                      "ERR_SEQ1CH2_LS4_VDS"  => 0x0020 ,
                                                                      "ERR_SEQ1CH2_LS4_CMD"  => 0x0040 ,
                                                                      "ERR_SEQ1CH2_LS5_VDS"  => 0x0080 ,
                                                                      "ERR_SEQ1CH2_LS5_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ1CH2_LS6_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ1CH2_LS6_CMD"  => 0x0400 ,
                                                                      "ERR_SEQ1CH2_LS7_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ1CH2_CKSYS"    => 0x1000 ,
                                                                    }
                                                     },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                fw_ext_req                      =>   { "ADDRESS" => 0x016a,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x001f, "ACCESS" => "r,w", "LOCK" => 0x001f, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                diagnosis_option                =>   { "ADDRESS" => 0x016b,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0001, "CHANGEABLE" => 0x0001, "ACCESS" => "r,w", "LOCK" => 0x0001, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                # default to setup more conservative setting - no feedback for nobody
                fbk_sens_seq0_ch1               =>   { "ADDRESS" => 0x0180, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x4403, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq1_ch1               =>   { "ADDRESS" => 0x0181, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x880C, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq0_ch2               =>   { "ADDRESS" => 0x0182, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x1030, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq1_ch2               =>   { "ADDRESS" => 0x0183, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x23C0, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                # default to setup more conservative setting - no access for nobody
                out_acc_seq0_ch1                =>   { "ADDRESS" => 0x0184, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0221, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                out_acc_seq1_ch1                =>   { "ADDRESS" => 0x0185, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0442, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                out_acc_seq0_ch2                =>   { "ADDRESS" => 0x0186, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0884, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                out_acc_seq1_ch2                =>   { "ADDRESS" => 0x0187, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0118, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                cur_block_access_part1          =>   { "ADDRESS" => 0x0188, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0041, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                cur_block_access_part2          =>   { "ADDRESS" => 0x0189, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0304, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                vds_threshold_hs                =>   { "ADDRESS" => 0x018a,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xefff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                # default to setup more conservative setting - 0b101 = 2,5V for each driver
                vsrc_threshold_hs               =>   { "ADDRESS" => 0x018b, "DEFAULTVALUE" => 0x5B6D,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xefff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                vds_threshold_ls_part1          =>   { "ADDRESS" => 0x018c, "DEFAULTVALUE" => 0x5B6D,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xefff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                vds_threshold_ls_part2          =>   { "ADDRESS" => 0x018d, "DEFAULTVALUE" => 0x0005,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                # default to setup more conservative setting - ??
                hs_slewrate                     =>   { "ADDRESS" => 0x018e, "DEFAULTVALUE" => 0x03FF,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xefff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls_slewrate                     =>   { "ADDRESS" => 0x018f, "DEFAULTVALUE" => 0xFFFF,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                offset_compensation1            =>   { "ADDRESS" => 0x0190,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                offset_compensation2            =>   { "ADDRESS" => 0x0191,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                offset_compensation3            =>   { "ADDRESS" => 0x0192,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                offset_compensation4            =>   { "ADDRESS" => 0x0193,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                adc1_result                     =>   { "ADDRESS" => 0x0194,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                adc2_result                     =>   { "ADDRESS" => 0x0195,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                adc3_result                     =>   { "ADDRESS" => 0x0196,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                adc4_result                     =>   { "ADDRESS" => 0x0197,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                # default to setup more conservative setting - decrease and 6us
                current_filter12                =>   { "ADDRESS" => 0x0198, "DEFAULTVALUE" => 0x0965,  "MASK" => 0x0000,  "RESETVALUE" => 0x0041, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                current_filter34l               =>   { "ADDRESS" => 0x0199, "DEFAULTVALUE" => 0x0825,  "MASK" => 0x0000,  "RESETVALUE" => 0x0041, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                current_filter4h4neg            =>   { "ADDRESS" => 0x019a, "DEFAULTVALUE" => 0x0960,  "MASK" => 0x0000,  "RESETVALUE" => 0x0041, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                boost_dac                       =>   { "ADDRESS" => 0x019b,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                # default to setup more conservative setting - no access for nobody
                boost_dac_access                =>   { "ADDRESS" => 0x019c, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                # default to setup more conservative setting - decrease and 300us
                boost_filter                    =>   { "ADDRESS" => 0x019d, "DEFAULTVALUE" => 0x112B,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x1fff, "ACCESS" => "r,w", "LOCK" => 0x1fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                dac1_value                      =>   { "ADDRESS" => 0x019e,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                dac2_value                      =>   { "ADDRESS" => 0x019f,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                dac3_value                      =>   { "ADDRESS" => 0x01a0,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                dac4l_value                     =>   { "ADDRESS" => 0x01a1,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                dac4h_value                     =>   { "ADDRESS" => 0x01a2,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                dac4neg_value                   =>   { "ADDRESS" => 0x01a3,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                bias_config                     =>   { "ADDRESS" => 0x01a4,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x1fff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                bootstrap_charged               =>   { "ADDRESS" => 0x01a5,                            "MASK" => 0x0000,  "RESETVALUE" => 0x001f, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                # default to setup more conservative setting - disable all ground reference
                hs12_ls_act                     =>   { "ADDRESS" => 0x01a6, "DEFAULTVALUE" => 0x8080,  "MASK" => 0x0000,  "RESETVALUE" => 0x7F7F, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs34_ls_act                     =>   { "ADDRESS" => 0x01a7, "DEFAULTVALUE" => 0x8080,  "MASK" => 0x0000,  "RESETVALUE" => 0x7F7F, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs5_ls_act                      =>   { "ADDRESS" => 0x01a8, "DEFAULTVALUE" => 0x0080,  "MASK" => 0x0000,  "RESETVALUE" => 0x007F, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                # default to setup more conservative setting - (0xe+4*tck)
                dac_settling_time               =>   { "ADDRESS" => 0x01a9, "DEFAULTVALUE" => 0x000E,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                oa_out1_config                  =>   { "ADDRESS" => 0x01aa,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                oa_out2_config                  =>   { "ADDRESS" => 0x01ab,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                meas_func1                      =>   { "ADDRESS" => 0x01ac,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x1fff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                meas_func2                      =>   { "ADDRESS" => 0x01ad,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                # default to have dual sequencer mode ( 6Mhz for each sequencer )
                Clock_Prescaler                 =>   { "ADDRESS" => 0x01c0, "DEFAULTVALUE" => 0x0003,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                Flags_Direction                 =>   { "ADDRESS" => 0x01c1,                            "MASK" => 0x0000,  "RESETVALUE" => 0x1FFF, "CHANGEABLE" => 0x1fff, "ACCESS" => "r,w", "LOCK" => 0x1fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                Flags_Polarity                  =>   { "ADDRESS" => 0x01c2,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x1fff, "ACCESS" => "r,w", "LOCK" => 0x1fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                Flags_source                    =>   { "ADDRESS" => 0x01c3,                            "MASK" => 0x0000,  "RESETVALUE" => 0x1207, "CHANGEABLE" => 0x01f8, "ACCESS" => "r,w", "LOCK" => 0x01f8, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                Offset_compensation_prescaler   =>   { "ADDRESS" => 0x01c4, "DEFAULTVALUE" => 0x0047,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                # default to setup more conservative setting - LS7ovr, OT
                Driver_Config                   =>   { "ADDRESS" => 0x01c5, "DEFAULTVALUE" => 0x2400,  "MASK" => 0x0000,  "RESETVALUE" => 0x6000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                # default to 24 Mhz no spread ( 24Mhz will be used at end of init - device start with 12 Mhz )
                PLL_config                      =>   { "ADDRESS" => 0x01c6, "DEFAULTVALUE" => 0x0003,  "MASK" => 0x0000,  "RESETVALUE" => 0x0001, "CHANGEABLE" => 0x0003, "ACCESS" => "r,w", "LOCK" => 0x0003, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                Backup_Clock_Status             =>   { "ADDRESS" => 0x01c7,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x01fe, "ACCESS" => "r,w", "LOCK" => 0x00fe, "CLASS" => "protected",  "MON" => "XXXXXXXXIIIIIIXX" },
                # default to setup more conservative setting - force bosch mode with minimum timout
                SPI_config                      =>   { "ADDRESS" => 0x01c8, "DEFAULTVALUE" => 0x0021,  "MASK" => 0x0000,  "RESETVALUE" => 0x000A, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                # default always on
                Cipher_config                   =>   { "ADDRESS" => 0x01c9, "DEFAULTVALUE" => 0x0001,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0001, "ACCESS" => "r,w", "LOCK" => 0x0001, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Trace_start                     =>   { "ADDRESS" => 0x01ca,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Trace_stop                      =>   { "ADDRESS" => 0x01cb,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Trace_config                    =>   { "ADDRESS" => 0x01cc,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x07ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                # default to setup more conservative setting - lock most registers after initialisation
                Device_lock                     =>   { "ADDRESS" => 0x01cd, "DEFAULTVALUE" => 0x0001,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0007, "ACCESS" => "r,w", "LOCK" => 0x0007, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                # default to setup more conservative setting - reset driver_status on read
                Reset_behaviour                 =>   { "ADDRESS" => 0x01ce, "DEFAULTVALUE" => 0x0001,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x01ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                Device_unlock                   =>   { "ADDRESS" => 0x01cf,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x1337, "ACCESS" => "w",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Global_reset_code_part_1        =>   { "ADDRESS" => 0x01d0,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xf473, "ACCESS" => "w",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Global_reset_code_part_2        =>   { "ADDRESS" => 0x01d1,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x57a1, "ACCESS" => "w",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Driver_Status                   =>   { "ADDRESS" => 0x01d2,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0020, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                SPI_error_code                  =>   { "ADDRESS" => 0x01d3,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Interrupt_register              =>   { "ADDRESS" => 0x01d4,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Identifier_revision             =>   { "ADDRESS" => 0x01d5,                            "MASK" => 0x0000,  "RESETVALUE" => 0x9d00, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Reset_source                    =>   { "ADDRESS" => 0x01d6,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Fuse_state                      =>   { "ADDRESS" => 0x01d7,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Fuse_address                    =>   { "ADDRESS" => 0x01d8,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Fuse_mirror_address             =>   { "ADDRESS" => 0x01d9,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Fuse_data                       =>   { "ADDRESS" => 0x01da,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Fuse_cell_param                 =>   { "ADDRESS" => 0x01db,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                BIST_interface                  =>   { "ADDRESS" => 0x01dc,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Test_reg1                       =>   { "ADDRESS" => 0x01dd,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Test_reg2                       =>   { "ADDRESS" => 0x01de,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0003, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
            }, # Common =>
        }, # eMGS625 =>
        # -------------------------------------------------------------------------------------------------
        # Device eMGS3325
        #
        #  device hold 3 channels each with 2 sequencer
        #
        T1 =>
        {
            Channel =>
            {
            # -------------------------------------------------------------------------------------------------
            # Channel registers (exists for each channel)
            #  +-------------------------------------+---------------------+
            #  | NAME (key)                          | "OFFSET"            |
            #  |                                     |                     |
            #  | name fo the register                | offset inside the   |
            #  |                                     | channel spec. reg.  |
            #  +-------------------------------------+---------------------+
                flash_enable                    =>   {  "OFFSET" =>  0,  },
                ctrl_reg_seq0                   =>   {  "OFFSET" =>  1,  },
                ctrl_reg_seq1                   =>   {  "OFFSET" =>  2,  },
                start_config_reg_part1          =>   {  "OFFSET" =>  3,  },
                start_config_reg_part2          =>   {  "OFFSET" =>  4,  },
                status_reg_seq0                 =>   {  "OFFSET" =>  5,  },
                status_reg_seq1                 =>   {  "OFFSET" =>  6,  },
                code_width                      =>   {  "OFFSET" =>  7,  },
                checksum_h                      =>   {  "OFFSET" =>  8,  },
                checksum_hOLD                      =>   {  "OFFSET" =>  8,  },
                checksum_l                      =>   {  "OFFSET" =>  9,  },
                checksum_lOLD                      =>   {  "OFFSET" =>  9,  },
                seq0_entry_point                =>   {  "OFFSET" => 10,  },
                seq1_entry_point                =>   {  "OFFSET" => 11,  },
                diag_routine_addr               =>   {  "OFFSET" => 12,  },
                driver_disable_routine_addr     =>   {  "OFFSET" => 13,  },
                sw_interrupt_routine_addr       =>   {  "OFFSET" => 14,  },
                seq0_irq_status                 =>   {  "OFFSET" => 15,  },
                seq1_irq_status                 =>   {  "OFFSET" => 16,  },
                counter34_prescaler             =>   {  "OFFSET" => 17,  },
                dac_rxtx_cr_config              =>   {  "OFFSET" => 18,  },
                unlock_word                     =>   {  "OFFSET" => 19,  },
            },

            Common =>
            {
            # -------------------------------------------------------------------------------------------------
            # Common registers (exists only 1x in the device)
            #  +-------------------------------------+---------------------+--------------------------+------------------+-----------------------+-----------------------+------------------+-----------------+-----------------------+-----------------------------+
            #  | NAME (key)                          | "ADDRESS"           | "DEFAULTVALUE"           | "MASK"           | "RESETVALUE"          | "CHANGEABLE" bits     | "ACCESS"         | "LOCK"          | "CLASS"               | "MON"                       |
            #  |                                     |                     |                          |                  |                       |                       |                  |bits which are   | default value         | default configuration       |
            #  | name fo the register                |                     | value                    | configured bits  | reset value           |                       |                  |locked after ini |                       | for register monitoring     |
            #  |                                     |                     |                          |                  |                       | -- only for XML       | -- only for XML  | -- only for XML | -- only for XML       |                             |
            #  +-------------------------------------+---------------------+--------------------------+------------------+-----------------------+-----------------------+------------------+-----------------+-----------------------+-----------------------------+
                flash_enable_ch1                =>   { "ADDRESS" => 0x0100,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x005a, "ACCESS" => "r,w", "LOCK" => 0x005a, "CLASS" => "protected",  "MON" => "XXXXXXXXXIXIIXIX" },
                ctrl_reg_seq0_ch1               =>   { "ADDRESS" => 0x0101,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                ctrl_reg_seq1_ch1               =>   { "ADDRESS" => 0x0102,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                start_config_reg_part1_ch1      =>   { "ADDRESS" => 0x0103,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                start_config_reg_part2_ch1      =>   { "ADDRESS" => 0x0104,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0003, "ACCESS" => "r,w", "LOCK" => 0x0003, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                status_reg_seq0_ch1             =>   { "ADDRESS" => 0x0105,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                status_reg_seq1_ch1             =>   { "ADDRESS" => 0x0106,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                code_width_ch1                  =>   { "ADDRESS" => 0x0107,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
             checksum_h_ch1                  =>   { "ADDRESS" => 0x0108,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
             checksum_h_ch1OLD               =>   { "ADDRESS" => 0x0108,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
             checksum_l_ch1                  =>   { "ADDRESS" => 0x0109,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
             checksum_l_ch1OLD               =>   { "ADDRESS" => 0x0109,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                seq0_entry_point_ch1            =>   { "ADDRESS" => 0x010a,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0008, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                seq1_entry_point_ch1            =>   { "ADDRESS" => 0x010b,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0008, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                diag_routine_addr_ch1           =>   { "ADDRESS" => 0x010c,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                driver_disable_routine_addr_ch1 =>   { "ADDRESS" => 0x010d,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                sw_interrupt_routine_addr_ch1   =>   { "ADDRESS" => 0x010e,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                seq0_irq_status_ch1             =>   { "ADDRESS" => 0x010f,                            "MASK" => 0x0000,  "RESETVALUE" => 0x03ff, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                seq1_irq_status_ch1             =>   { "ADDRESS" => 0x0110,                            "MASK" => 0x0000,  "RESETVALUE" => 0x03ff, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                counter34_prescaler_ch1         =>   { "ADDRESS" => 0x0111,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                dac_rxtx_cr_config_ch1          =>   { "ADDRESS" => 0x0112,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3f3f, "ACCESS" => "r,w", "LOCK" => 0x0003, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                unlock_reg_ch1                  =>   { "ADDRESS" => 0x0113,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xbeef, "ACCESS" => "w",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                flash_enable_ch2                =>   { "ADDRESS" => 0x0120,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x005a, "ACCESS" => "r,w", "LOCK" => 0x005a, "CLASS" => "protected",  "MON" => "XXXXXXXXXIXIIXIX" },
                ctrl_reg_seq0_ch2               =>   { "ADDRESS" => 0x0121,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                ctrl_reg_seq1_ch2               =>   { "ADDRESS" => 0x0122,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                start_config_reg_part1_ch2      =>   { "ADDRESS" => 0x0123,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                start_config_reg_part2_ch2      =>   { "ADDRESS" => 0x0124,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0003, "ACCESS" => "r,w", "LOCK" => 0x0003, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                status_reg_seq0_ch2             =>   { "ADDRESS" => 0x0125,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                status_reg_seq1_ch2             =>   { "ADDRESS" => 0x0126,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                code_width_ch2                  =>   { "ADDRESS" => 0x0127,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
             checksum_h_ch2                  =>   { "ADDRESS" => 0x0128,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
             checksum_h_ch2OLD               =>   { "ADDRESS" => 0x0128,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
             checksum_l_ch2                  =>   { "ADDRESS" => 0x0129,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
             checksum_l_ch2OLD               =>   { "ADDRESS" => 0x0129,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                seq0_entry_point_ch2            =>   { "ADDRESS" => 0x012a,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0008, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                seq1_entry_point_ch2            =>   { "ADDRESS" => 0x012b,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0008, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                diag_routine_addr_ch2           =>   { "ADDRESS" => 0x012c,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                driver_disable_routine_addr_ch2 =>   { "ADDRESS" => 0x012d,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                sw_interrupt_routine_addr_ch2   =>   { "ADDRESS" => 0x012e,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                seq0_irq_status_ch2             =>   { "ADDRESS" => 0x012f,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                seq1_irq_status_ch2             =>   { "ADDRESS" => 0x0130,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                counter34_prescaler_ch2         =>   { "ADDRESS" => 0x0131,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                dac_rxtx_cr_config_ch2          =>   { "ADDRESS" => 0x0132,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3f3f, "ACCESS" => "r,w", "LOCK" => 0x0003, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                unlock_reg_ch2                  =>   { "ADDRESS" => 0x0133,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xbeef, "ACCESS" => "w",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                flash_enable_ch3                =>   { "ADDRESS" => 0x0140,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x005a, "ACCESS" => "r,w", "LOCK" => 0x005a, "CLASS" => "protected",  "MON" => "XXXXXXXXXIXIIXIX" },
                ctrl_reg_seq0_ch3               =>   { "ADDRESS" => 0x0141,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                ctrl_reg_seq1_ch3               =>   { "ADDRESS" => 0x0142,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                start_config_reg_part1_ch3      =>   { "ADDRESS" => 0x0143,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                start_config_reg_part2_ch3      =>   { "ADDRESS" => 0x0144,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0003, "ACCESS" => "r,w", "LOCK" => 0x0003, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                status_reg_seq0_ch3             =>   { "ADDRESS" => 0x0145,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                status_reg_seq1_ch3             =>   { "ADDRESS" => 0x0146,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                code_width_ch3                  =>   { "ADDRESS" => 0x0147,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
             checksum_h_ch3                  =>   { "ADDRESS" => 0x0148,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
             checksum_h_ch3OLD               =>   { "ADDRESS" => 0x0148,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
             checksum_l_ch3                  =>   { "ADDRESS" => 0x0149,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
             checksum_l_ch3OLD               =>   { "ADDRESS" => 0x0149,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                seq0_entry_point_ch3            =>   { "ADDRESS" => 0x014a,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0008, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                seq1_entry_point_ch3            =>   { "ADDRESS" => 0x014b,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0008, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x03ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                diag_routine_addr_ch3           =>   { "ADDRESS" => 0x014c,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                driver_disable_routine_addr_ch3 =>   { "ADDRESS" => 0x014d,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0fff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                sw_interrupt_routine_addr_ch3   =>   { "ADDRESS" => 0x014e,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                seq0_irq_status_ch3             =>   { "ADDRESS" => 0x014f,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                seq1_irq_status_ch3             =>   { "ADDRESS" => 0x0150,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                counter34_prescaler_ch3         =>   { "ADDRESS" => 0x0151,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                dac_rxtx_cr_config_ch3          =>   { "ADDRESS" => 0x0152,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3f3f, "ACCESS" => "r,w", "LOCK" => 0x0003, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                unlock_reg_ch3                  =>   { "ADDRESS" => 0x0153,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xbeef, "ACCESS" => "w",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                fbk_sens_seq0_ch1_part1         =>   { "ADDRESS" => 0x0154, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x7f7f, "ACCESS" => "r,w", "LOCK" => 0x7f7f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq0_ch1_part2         =>   { "ADDRESS" => 0x0155, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq1_ch1_part1         =>   { "ADDRESS" => 0x0156, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x7f7f, "ACCESS" => "r,w", "LOCK" => 0x7f7f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq1_ch1_part2         =>   { "ADDRESS" => 0x0157, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq0_ch2_part1         =>   { "ADDRESS" => 0x0158, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x7f7f, "ACCESS" => "r,w", "LOCK" => 0x7f7f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq0_ch2_part2         =>   { "ADDRESS" => 0x0159, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq1_ch2_part1         =>   { "ADDRESS" => 0x015a, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x7f7f, "ACCESS" => "r,w", "LOCK" => 0x7f7f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq1_ch2_part2         =>   { "ADDRESS" => 0x015b, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq0_ch3_part1         =>   { "ADDRESS" => 0x015c, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x7f7f, "ACCESS" => "r,w", "LOCK" => 0x7f7f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq0_ch3_part2         =>   { "ADDRESS" => 0x015d, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq1_ch3_part1         =>   { "ADDRESS" => 0x015e, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x7f7f, "ACCESS" => "r,w", "LOCK" => 0x7f7f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                fbk_sens_seq1_ch3_part2         =>   { "ADDRESS" => 0x015f, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                out_acc_seq0_ch1                =>   { "ADDRESS" => 0x0160, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xff7f, "ACCESS" => "r,w", "LOCK" => 0xff7f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                out_acc_seq1_ch1                =>   { "ADDRESS" => 0x0161, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xff7f, "ACCESS" => "r,w", "LOCK" => 0xff7f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                out_acc_seq0_ch2                =>   { "ADDRESS" => 0x0162, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xff7f, "ACCESS" => "r,w", "LOCK" => 0xff7f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                out_acc_seq1_ch2                =>   { "ADDRESS" => 0x0163, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xff7f, "ACCESS" => "r,w", "LOCK" => 0xff7f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                out_acc_seq0_ch3                =>   { "ADDRESS" => 0x0164, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xff7f, "ACCESS" => "r,w", "LOCK" => 0xff7f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                out_acc_seq1_ch3                =>   { "ADDRESS" => 0x0165, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xff7f, "ACCESS" => "r,w", "LOCK" => 0xff7f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                cur_block_access_part1          =>   { "ADDRESS" => 0x0166, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                cur_block_access_part2          =>   { "ADDRESS" => 0x0167, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                cur_block_access_part3          =>   { "ADDRESS" => 0x0168, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                fw_link                         =>   { "ADDRESS" => 0x0169,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x797f, "ACCESS" => "r,w", "LOCK" => 0x797f, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                fw_ext_req                      =>   { "ADDRESS" => 0x016a,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x007f, "ACCESS" => "r,w", "LOCK" => 0x007f, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                vds_threshold_hs_part1          =>   { "ADDRESS" => 0x016b,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                vds_threshold_hs_part2          =>   { "ADDRESS" => 0x016c,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x7fff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                vsrc_threshold_hs_part1         =>   { "ADDRESS" => 0x016d, "DEFAULTVALUE" => 0x5555,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                vsrc_threshold_hs_part2         =>   { "ADDRESS" => 0x016e, "DEFAULTVALUE" => 0x0555,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x7fff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                vds_threshold_ls_part1          =>   { "ADDRESS" => 0x016f, "DEFAULTVALUE" => 0x5555,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                vds_threshold_ls_part2          =>   { "ADDRESS" => 0x0170, "DEFAULTVALUE" => 0x3355,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x7fff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                hs_slewrate                     =>   { "ADDRESS" => 0x0171, "DEFAULTVALUE" => 0x3FFF,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls_slewrate_part1               =>   { "ADDRESS" => 0x0172, "DEFAULTVALUE" => 0x0FFF,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0fff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls_slewrate_part2               =>   { "ADDRESS" => 0x0173, "DEFAULTVALUE" => 0x00FF,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                offset_compensation12           =>   { "ADDRESS" => 0x0174,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3f3f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                offset_compensation34           =>   { "ADDRESS" => 0x0175,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3f3f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                offset_compensation56           =>   { "ADDRESS" => 0x0176,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3f3f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                adc12_result                    =>   { "ADDRESS" => 0x0177,                            "MASK" => 0x0000,  "RESETVALUE" => 0x8080, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                adc34_result                    =>   { "ADDRESS" => 0x0178,                            "MASK" => 0x0000,  "RESETVALUE" => 0x8080, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                adc56_result                    =>   { "ADDRESS" => 0x0179,                            "MASK" => 0x0000,  "RESETVALUE" => 0x8080, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                current_filter12                =>   { "ADDRESS" => 0x017a, "DEFAULTVALUE" => 0x8585,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x9f9f, "ACCESS" => "r,w", "LOCK" => 0x9f9f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                current_filter34                =>   { "ADDRESS" => 0x017b, "DEFAULTVALUE" => 0x8585,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x9f9f, "ACCESS" => "r,w", "LOCK" => 0x9f9f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                current_filter5l5h              =>   { "ADDRESS" => 0x017c, "DEFAULTVALUE" => 0x8585,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xdfdf, "ACCESS" => "r,w", "LOCK" => 0xdfdf, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                current_filter6l6h              =>   { "ADDRESS" => 0x017d, "DEFAULTVALUE" => 0x8585,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xdfdf, "ACCESS" => "r,w", "LOCK" => 0xdfdf, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                current_filter5neg6neg          =>   { "ADDRESS" => 0x017e, "DEFAULTVALUE" => 0x8585,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x9f9f, "ACCESS" => "r,w", "LOCK" => 0x9f9f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                boost_dac                       =>   { "ADDRESS" => 0x017f,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                boost_dac_access                =>   { "ADDRESS" => 0x0180, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                boost_filter                    =>   { "ADDRESS" => 0x0181, "DEFAULTVALUE" => 0x112B,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x1fff, "ACCESS" => "r,w", "LOCK" => 0x1fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                vds7_dcdc_config                =>   { "ADDRESS" => 0x0182,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x07ff, "ACCESS" => "r,w", "LOCK" => 0x07ff, "CLASS" => "configured", "MON" => "XXIIIIIIIIIIIIII" },
                vds8_dcdc_config                =>   { "ADDRESS" => 0x0183,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x07ff, "ACCESS" => "r,w", "LOCK" => 0x07ff, "CLASS" => "configured", "MON" => "XXIIIIIIIIIIIIII" },
                batt_result                     =>   { "ADDRESS" => 0x0184,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                dac12_value                     =>   { "ADDRESS" => 0x0185,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                dac34_value                     =>   { "ADDRESS" => 0x0186,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                dac5l5h_value                   =>   { "ADDRESS" => 0x0187,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                dac5neg_value                   =>   { "ADDRESS" => 0x0188,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                dac6l6h_value                   =>   { "ADDRESS" => 0x0189,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                dac6neg_value                   =>   { "ADDRESS" => 0x018a,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                bias_config_part1               =>   { "ADDRESS" => 0x018b,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0a7f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                bias_config_part2               =>   { "ADDRESS" => 0x018c,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                bootstrap_charged               =>   { "ADDRESS" => 0x018d,                            "MASK" => 0x0000,  "RESETVALUE" => 0x007f, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                bootstrap_timer                 =>   { "ADDRESS" => 0x018e,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                hs1_ls_act                      =>   { "ADDRESS" => 0x018f, "DEFAULTVALUE" => 0x8000,  "MASK" => 0x0000,  "RESETVALUE" => 0x00ff, "CHANGEABLE" => 0x80ff, "ACCESS" => "r,w", "LOCK" => 0x80ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs2_ls_act                      =>   { "ADDRESS" => 0x0190, "DEFAULTVALUE" => 0x8000,  "MASK" => 0x0000,  "RESETVALUE" => 0x00ff, "CHANGEABLE" => 0x80ff, "ACCESS" => "r,w", "LOCK" => 0x80ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs3_ls_act                      =>   { "ADDRESS" => 0x0191, "DEFAULTVALUE" => 0x8000,  "MASK" => 0x0000,  "RESETVALUE" => 0x00ff, "CHANGEABLE" => 0x80ff, "ACCESS" => "r,w", "LOCK" => 0x80ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs4_ls_act                      =>   { "ADDRESS" => 0x0192, "DEFAULTVALUE" => 0x8000,  "MASK" => 0x0000,  "RESETVALUE" => 0x00ff, "CHANGEABLE" => 0x80ff, "ACCESS" => "r,w", "LOCK" => 0x80ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs5_ls_act                      =>   { "ADDRESS" => 0x0193, "DEFAULTVALUE" => 0x8000,  "MASK" => 0x0000,  "RESETVALUE" => 0x00ff, "CHANGEABLE" => 0x80ff, "ACCESS" => "r,w", "LOCK" => 0x80ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs6_ls_act                      =>   { "ADDRESS" => 0x0194, "DEFAULTVALUE" => 0x8000,  "MASK" => 0x0000,  "RESETVALUE" => 0x00ff, "CHANGEABLE" => 0x80ff, "ACCESS" => "r,w", "LOCK" => 0x80ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs7_ls_act                      =>   { "ADDRESS" => 0x0195, "DEFAULTVALUE" => 0x8000,  "MASK" => 0x0000,  "RESETVALUE" => 0x00ff, "CHANGEABLE" => 0x80ff, "ACCESS" => "r,w", "LOCK" => 0x80ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                dac_settling_time               =>   { "ADDRESS" => 0x0196, "DEFAULTVALUE" => 0x000E,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                oa_out1_config                  =>   { "ADDRESS" => 0x0197,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x007f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                oa_out2_config                  =>   { "ADDRESS" => 0x0198,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x007f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                oa_out3_config                  =>   { "ADDRESS" => 0x0199,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x007f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                meas_func1                      =>   { "ADDRESS" => 0x019a,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xcf77, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                meas_func2                      =>   { "ADDRESS" => 0x019b,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                meas_func3                      =>   { "ADDRESS" => 0x019c,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x033f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "configured", "MON" => "XXXXXXXXXXXXXXXX" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                Clock_Prescaler                 =>   { "ADDRESS" => 0x01a0, "DEFAULTVALUE" => 0x0003,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                Flags_Direction                 =>   { "ADDRESS" => 0x01a1,                            "MASK" => 0x0000,  "RESETVALUE" => 0xFFFF, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                Flags_Polarity                  =>   { "ADDRESS" => 0x01a2,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                Flags_source                    =>   { "ADDRESS" => 0x01a3,                            "MASK" => 0x0000,  "RESETVALUE" => 0xA01F, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0xffff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                Offset_compensation_prescaler   =>   { "ADDRESS" => 0x01a4, "DEFAULTVALUE" => 0x0047,  "MASK" => 0x0000,  "RESETVALUE" => 0x002f, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                # default to setup more conservative setting - OT
                Driver_Config_part1             =>   { "ADDRESS" => 0x01a5, "DEFAULTVALUE" => 0x1000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x1fff, "ACCESS" => "r,w", "LOCK" => 0x1fff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                Driver_Config_part2             =>   { "ADDRESS" => 0x01a6, "DEFAULTVALUE" => 0x0000,  "MASK" => 0x0000,  "RESETVALUE" => 0x8000, "CHANGEABLE" => 0x8003, "ACCESS" => "r,w", "LOCK" => 0x8003, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                # default to 24 Mhz no spread ( 24Mhz will be used at end of init - device start with 12 Mhz )
                PLL_config                      =>   { "ADDRESS" => 0x01a7, "DEFAULTVALUE" => 0x0003,  "MASK" => 0x0000,  "RESETVALUE" => 0x0001, "CHANGEABLE" => 0x0003, "ACCESS" => "r,w", "LOCK" => 0x0003, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                Backup_Clock_Status             =>   { "ADDRESS" => 0x01a8,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xc1ff, "ACCESS" => "r,w", "LOCK" => 0xc1ff, "CLASS" => "protected",  "MON" => "XXXXXXXXIIIIIIXX" },
                SPI_config                      =>   { "ADDRESS" => 0x01a9, "DEFAULTVALUE" => 0x0021,  "MASK" => 0x0000,  "RESETVALUE" => 0x000A, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                Trace_start                     =>   { "ADDRESS" => 0x01aa,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Trace_stop                      =>   { "ADDRESS" => 0x01ab,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x03ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Trace_config                    =>   { "ADDRESS" => 0x01ac,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x87ff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Device_lock                     =>   { "ADDRESS" => 0x01ad, "DEFAULTVALUE" => 0x0001,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Reset_behaviour                 =>   { "ADDRESS" => 0x01ae, "DEFAULTVALUE" => 0x8000,  "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xbf3f, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "IIIIIIIIIIIIIIII" },
                Device_unlock                   =>   { "ADDRESS" => 0x01af,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x1337, "ACCESS" => "w",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Global_reset_code_part_1        =>   { "ADDRESS" => 0x01b0,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xf473, "ACCESS" => "w",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Global_reset_code_part_2        =>   { "ADDRESS" => 0x01b1,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x57a1, "ACCESS" => "w",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Driver_Status                   =>   { "ADDRESS" => 0x01b2,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                SPI_error_code                  =>   { "ADDRESS" => 0x01b3,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Interrupt_register_part1        =>   { "ADDRESS" => 0x01b4,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Interrupt_register_part2        =>   { "ADDRESS" => 0x01b5,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Identifier_revision             =>   { "ADDRESS" => 0x01b6,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Reset_source                    =>   { "ADDRESS" => 0x01b7,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" },
                Fuse_state                      =>   { "ADDRESS" => 0x01b8,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Fuse_address                    =>   { "ADDRESS" => 0x01b9,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Fuse_mirror_address             =>   { "ADDRESS" => 0x01ba,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Fuse_data                       =>   { "ADDRESS" => 0x01bb,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Fuse_cell_param                 =>   { "ADDRESS" => 0x01bc,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                BIST_interface                  =>   { "ADDRESS" => 0x01bd,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Test_reg1                       =>   { "ADDRESS" => 0x01be,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0xffff, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                Test_reg2                       =>   { "ADDRESS" => 0x01bf,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0003, "ACCESS" => "r,w", "LOCK" => 0x0000, "CLASS" => "constant",   "MON" => "XXXXXXXXXXXXXXXX" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                ls1_diag_config1                =>   { "ADDRESS" => 0x01c0,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls1_diag_config2                =>   { "ADDRESS" => 0x01c1,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls1_output_config               =>   { "ADDRESS" => 0x01c2,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls2_diag_config1                =>   { "ADDRESS" => 0x01c3,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls2_diag_config2                =>   { "ADDRESS" => 0x01c4,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls2_output_config               =>   { "ADDRESS" => 0x01c5,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls3_diag_config1                =>   { "ADDRESS" => 0x01c6,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls3_diag_config2                =>   { "ADDRESS" => 0x01c7,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls3_output_config               =>   { "ADDRESS" => 0x01c8,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls4_diag_config1                =>   { "ADDRESS" => 0x01c9,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls4_diag_config2                =>   { "ADDRESS" => 0x01ca,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls4_output_config               =>   { "ADDRESS" => 0x01cb,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls5_diag_config1                =>   { "ADDRESS" => 0x01cc,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls5_diag_config2                =>   { "ADDRESS" => 0x01cd,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls5_output_config               =>   { "ADDRESS" => 0x01ce,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0x003f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls6_diag_config1                =>   { "ADDRESS" => 0x01cf,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls6_diag_config2                =>   { "ADDRESS" => 0x01d0,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls6_output_config               =>   { "ADDRESS" => 0x01d1,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0x803f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls7_diag_config1                =>   { "ADDRESS" => 0x01d2,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls7_diag_config2                =>   { "ADDRESS" => 0x01d3,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls7_output_config               =>   { "ADDRESS" => 0x01d4,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0x803f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls8_diag_config1                =>   { "ADDRESS" => 0x01d5,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls8_diag_config2                =>   { "ADDRESS" => 0x01d6,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x000f, "ACCESS" => "r,w", "LOCK" => 0x000f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                ls8_output_config               =>   { "ADDRESS" => 0x01d7,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0x803f, "ACCESS" => "r,w", "LOCK" => 0x003f, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                hs1_diag_config1                =>   { "ADDRESS" => 0x01d8,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs1_diag_config2                =>   { "ADDRESS" => 0x01d9,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs1_output_config               =>   { "ADDRESS" => 0x01da,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0x47ff, "ACCESS" => "r,w", "LOCK" => 0xc7ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs2_diag_config1                =>   { "ADDRESS" => 0x01db,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs2_diag_config2                =>   { "ADDRESS" => 0x01dc,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs2_output_config               =>   { "ADDRESS" => 0x01dd,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0x47ff, "ACCESS" => "r,w", "LOCK" => 0xc7ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs3_diag_config1                =>   { "ADDRESS" => 0x01de,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs3_diag_config2                =>   { "ADDRESS" => 0x01df,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs3_output_config               =>   { "ADDRESS" => 0x01e0,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0x47ff, "ACCESS" => "r,w", "LOCK" => 0xc7ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs4_diag_config1                =>   { "ADDRESS" => 0x01e1,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs4_diag_config2                =>   { "ADDRESS" => 0x01e2,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs4_output_config               =>   { "ADDRESS" => 0x01e3,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0x47ff, "ACCESS" => "r,w", "LOCK" => 0xc7ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs5_diag_config1                =>   { "ADDRESS" => 0x01e4,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs5_diag_config2                =>   { "ADDRESS" => 0x01e5,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs5_output_config               =>   { "ADDRESS" => 0x01e6,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0xc7ff, "ACCESS" => "r,w", "LOCK" => 0xc7ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs6_diag_config1                =>   { "ADDRESS" => 0x01e7,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs6_diag_config2                =>   { "ADDRESS" => 0x01e8,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs6_output_config               =>   { "ADDRESS" => 0x01e9,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0xc7ff, "ACCESS" => "r,w", "LOCK" => 0xc7ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs7_diag_config1                =>   { "ADDRESS" => 0x01ea,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x3fff, "ACCESS" => "r,w", "LOCK" => 0x3fff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs7_diag_config2                =>   { "ADDRESS" => 0x01eb,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x00ff, "ACCESS" => "r,w", "LOCK" => 0x00ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                hs7_output_config               =>   { "ADDRESS" => 0x01ec,                            "MASK" => 0x0000,  "RESETVALUE" => 0x003E, "CHANGEABLE" => 0xc7ff, "ACCESS" => "r,w", "LOCK" => 0xc7ff, "CLASS" => "configured", "MON" => "IIIIIIIIIIIIIIII" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                err_seq0ch1_part1               =>   { "ADDRESS" => 0x01ed,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH1_HS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ0CH1_HS1_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ0CH1_HS1_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ0CH1_HS2_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ0CH1_HS2_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ0CH1_HS2_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ0CH1_HS3_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ0CH1_HS3_VSRC" => 0x0080 ,
                                                                      "ERR_SEQ0CH1_HS3_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ0CH1_HS4_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ0CH1_HS4_VSRC" => 0x0400 ,
                                                                      "ERR_SEQ0CH1_HS4_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ0CH1_HS5_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ0CH1_HS5_VSRC" => 0x2000 ,
                                                                      "ERR_SEQ0CH1_HS5_CMD"  => 0x4000 ,
                                                                    }
                                                     },
                err_seq0ch1_part2               =>   { "ADDRESS" => 0x01ee,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH1_HS6_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ0CH1_HS6_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ0CH1_HS6_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ0CH1_HS7_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ0CH1_HS7_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ0CH1_HS7_CMD"  => 0x0020 ,
                                                                    }
                                                     },
                err_seq0ch1_part3               =>   { "ADDRESS" => 0x01ef,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH1_LS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ0CH1_LS1_CMD"  => 0x0002 ,
                                                                      "ERR_SEQ0CH1_LS2_VDS"  => 0x0004 ,
                                                                      "ERR_SEQ0CH1_LS2_CMD"  => 0x0008 ,
                                                                      "ERR_SEQ0CH1_LS3_VDS"  => 0x0010 ,
                                                                      "ERR_SEQ0CH1_LS3_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ0CH1_LS4_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ0CH1_LS4_CMD"  => 0x0080 ,
                                                                      "ERR_SEQ0CH1_LS5_VDS"  => 0x0100 ,
                                                                      "ERR_SEQ0CH1_LS5_CMD"  => 0x0200 ,
                                                                      "ERR_SEQ0CH1_LS6_VDS"  => 0x0400 ,
                                                                      "ERR_SEQ0CH1_LS6_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ0CH1_LS7_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ0CH1_LS7_CMD"  => 0x2000 ,
                                                                      "ERR_SEQ0CH1_LS8_VDS"  => 0x4000 ,
                                                                      "ERR_SEQ0CH1_LS8_CMD"  => 0x8000 ,
                                                                    }
                                                     },
                err_seq1ch1_part1               =>   { "ADDRESS" => 0x01f0,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH1_HS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ1CH1_HS1_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ1CH1_HS1_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ1CH1_HS2_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ1CH1_HS2_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ1CH1_HS2_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ1CH1_HS3_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ1CH1_HS3_VSRC" => 0x0080 ,
                                                                      "ERR_SEQ1CH1_HS3_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ1CH1_HS4_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ1CH1_HS4_VSRC" => 0x0400 ,
                                                                      "ERR_SEQ1CH1_HS4_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ1CH1_HS5_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ1CH1_HS5_VSRC" => 0x2000 ,
                                                                      "ERR_SEQ1CH1_HS5_CMD"  => 0x4000 ,
                                                                    }
                                                     },
                err_seq1ch1_part2               =>   { "ADDRESS" => 0x01f1,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH1_HS6_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ1CH1_HS6_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ1CH1_HS6_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ1CH1_HS7_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ1CH1_HS7_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ1CH1_HS7_CMD"  => 0x0020 ,
                                                                    }
                                                     },
                err_seq1ch1_part3               =>   { "ADDRESS" => 0x01f2,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH1_LS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ1CH1_LS1_CMD"  => 0x0002 ,
                                                                      "ERR_SEQ1CH1_LS2_VDS"  => 0x0004 ,
                                                                      "ERR_SEQ1CH1_LS2_CMD"  => 0x0008 ,
                                                                      "ERR_SEQ1CH1_LS3_VDS"  => 0x0010 ,
                                                                      "ERR_SEQ1CH1_LS3_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ1CH1_LS4_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ1CH1_LS4_CMD"  => 0x0080 ,
                                                                      "ERR_SEQ1CH1_LS5_VDS"  => 0x0100 ,
                                                                      "ERR_SEQ1CH1_LS5_CMD"  => 0x0200 ,
                                                                      "ERR_SEQ1CH1_LS6_VDS"  => 0x0400 ,
                                                                      "ERR_SEQ1CH1_LS6_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ1CH1_LS7_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ1CH1_LS7_CMD"  => 0x2000 ,
                                                                      "ERR_SEQ1CH1_LS8_VDS"  => 0x4000 ,
                                                                      "ERR_SEQ1CH1_LS8_CMD"  => 0x8000 ,
                                                                    }
                                                     },
                err_seq0ch2_part1               =>   { "ADDRESS" => 0x01f3,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH2_HS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ0CH2_HS1_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ0CH2_HS1_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ0CH2_HS2_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ0CH2_HS2_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ0CH2_HS2_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ0CH2_HS3_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ0CH2_HS3_VSRC" => 0x0080 ,
                                                                      "ERR_SEQ0CH2_HS3_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ0CH2_HS4_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ0CH2_HS4_VSRC" => 0x0400 ,
                                                                      "ERR_SEQ0CH2_HS4_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ0CH2_HS5_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ0CH2_HS5_VSRC" => 0x2000 ,
                                                                      "ERR_SEQ0CH2_HS5_CMD"  => 0x4000 ,
                                                                    }
                                                     },
                err_seq0ch2_part2               =>   { "ADDRESS" => 0x01f4,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH2_HS6_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ0CH2_HS6_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ0CH2_HS6_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ0CH2_HS7_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ0CH2_HS7_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ0CH2_HS7_CMD"  => 0x0020 ,
                                                                    }
                                                     },
                err_seq0ch2_part3               =>   { "ADDRESS" => 0x01f5,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH2_LS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ0CH2_LS1_CMD"  => 0x0002 ,
                                                                      "ERR_SEQ0CH2_LS2_VDS"  => 0x0004 ,
                                                                      "ERR_SEQ0CH2_LS2_CMD"  => 0x0008 ,
                                                                      "ERR_SEQ0CH2_LS3_VDS"  => 0x0010 ,
                                                                      "ERR_SEQ0CH2_LS3_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ0CH2_LS4_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ0CH2_LS4_CMD"  => 0x0080 ,
                                                                      "ERR_SEQ0CH2_LS5_VDS"  => 0x0100 ,
                                                                      "ERR_SEQ0CH2_LS5_CMD"  => 0x0200 ,
                                                                      "ERR_SEQ0CH2_LS6_VDS"  => 0x0400 ,
                                                                      "ERR_SEQ0CH2_LS6_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ0CH2_LS7_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ0CH2_LS7_CMD"  => 0x2000 ,
                                                                      "ERR_SEQ0CH2_LS8_VDS"  => 0x4000 ,
                                                                      "ERR_SEQ0CH2_LS8_CMD"  => 0x8000 ,
                                                                    }
                                                     },
                err_seq1ch2_part1               =>   { "ADDRESS" => 0x01f6,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH2_HS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ1CH2_HS1_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ1CH2_HS1_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ1CH2_HS2_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ1CH2_HS2_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ1CH2_HS2_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ1CH2_HS3_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ1CH2_HS3_VSRC" => 0x0080 ,
                                                                      "ERR_SEQ1CH2_HS3_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ1CH2_HS4_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ1CH2_HS4_VSRC" => 0x0400 ,
                                                                      "ERR_SEQ1CH2_HS4_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ1CH2_HS5_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ1CH2_HS5_VSRC" => 0x2000 ,
                                                                      "ERR_SEQ1CH2_HS5_CMD"  => 0x4000 ,
                                                                    }
                                                     },
                err_seq1ch2_part2               =>   { "ADDRESS" => 0x01f7,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH2_HS6_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ1CH2_HS6_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ1CH2_HS6_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ1CH2_HS7_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ1CH2_HS7_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ1CH2_HS7_CMD"  => 0x0020 ,
                                                                    }
                                                     },
                err_seq1ch2_part3               =>   { "ADDRESS" => 0x01f8,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH2_LS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ1CH2_LS1_CMD"  => 0x0002 ,
                                                                      "ERR_SEQ1CH2_LS2_VDS"  => 0x0004 ,
                                                                      "ERR_SEQ1CH2_LS2_CMD"  => 0x0008 ,
                                                                      "ERR_SEQ1CH2_LS3_VDS"  => 0x0010 ,
                                                                      "ERR_SEQ1CH2_LS3_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ1CH2_LS4_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ1CH2_LS4_CMD"  => 0x0080 ,
                                                                      "ERR_SEQ1CH2_LS5_VDS"  => 0x0100 ,
                                                                      "ERR_SEQ1CH2_LS5_CMD"  => 0x0200 ,
                                                                      "ERR_SEQ1CH2_LS6_VDS"  => 0x0400 ,
                                                                      "ERR_SEQ1CH2_LS6_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ1CH2_LS7_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ1CH2_LS7_CMD"  => 0x2000 ,
                                                                      "ERR_SEQ1CH2_LS8_VDS"  => 0x4000 ,
                                                                      "ERR_SEQ1CH2_LS8_CMD"  => 0x8000 ,
                                                                    }
                                                     },
                err_seq0ch3_part1               =>   { "ADDRESS" => 0x01f9,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH3_HS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ0CH3_HS1_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ0CH3_HS1_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ0CH3_HS2_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ0CH3_HS2_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ0CH3_HS2_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ0CH3_HS3_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ0CH3_HS3_VSRC" => 0x0080 ,
                                                                      "ERR_SEQ0CH3_HS3_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ0CH3_HS4_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ0CH3_HS4_VSRC" => 0x0400 ,
                                                                      "ERR_SEQ0CH3_HS4_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ0CH3_HS5_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ0CH3_HS5_VSRC" => 0x2000 ,
                                                                      "ERR_SEQ0CH3_HS5_CMD"  => 0x4000 ,
                                                                    }
                                                     },
                err_seq0ch3_part2               =>   { "ADDRESS" => 0x01fa,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH3_HS6_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ0CH3_HS6_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ0CH3_HS6_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ0CH3_HS7_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ0CH3_HS7_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ0CH3_HS7_CMD"  => 0x0020 ,
                                                                    }
                                                     },
                err_seq0ch3_part3               =>   { "ADDRESS" => 0x01fb,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ0CH3_LS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ0CH3_LS1_CMD"  => 0x0002 ,
                                                                      "ERR_SEQ0CH3_LS2_VDS"  => 0x0004 ,
                                                                      "ERR_SEQ0CH3_LS2_CMD"  => 0x0008 ,
                                                                      "ERR_SEQ0CH3_LS3_VDS"  => 0x0010 ,
                                                                      "ERR_SEQ0CH3_LS3_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ0CH3_LS4_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ0CH3_LS4_CMD"  => 0x0080 ,
                                                                      "ERR_SEQ0CH3_LS5_VDS"  => 0x0100 ,
                                                                      "ERR_SEQ0CH3_LS5_CMD"  => 0x0200 ,
                                                                      "ERR_SEQ0CH3_LS6_VDS"  => 0x0400 ,
                                                                      "ERR_SEQ0CH3_LS6_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ0CH3_LS7_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ0CH3_LS7_CMD"  => 0x2000 ,
                                                                      "ERR_SEQ0CH3_LS8_VDS"  => 0x4000 ,
                                                                      "ERR_SEQ0CH3_LS8_CMD"  => 0x8000 ,
                                                                    }
                                                     },
                err_seq1ch3_part1               =>   { "ADDRESS" => 0x01fc,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH3_HS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ1CH3_HS1_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ1CH3_HS1_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ1CH3_HS2_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ1CH3_HS2_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ1CH3_HS2_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ1CH3_HS3_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ1CH3_HS3_VSRC" => 0x0080 ,
                                                                      "ERR_SEQ1CH3_HS3_CMD"  => 0x0100 ,
                                                                      "ERR_SEQ1CH3_HS4_VDS"  => 0x0200 ,
                                                                      "ERR_SEQ1CH3_HS4_VSRC" => 0x0400 ,
                                                                      "ERR_SEQ1CH3_HS4_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ1CH3_HS5_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ1CH3_HS5_VSRC" => 0x2000 ,
                                                                      "ERR_SEQ1CH3_HS5_CMD"  => 0x4000 ,
                                                                    }
                                                     },
                err_seq1ch3_part2               =>   { "ADDRESS" => 0x01fd,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH3_HS6_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ1CH3_HS6_VSRC" => 0x0002 ,
                                                                      "ERR_SEQ1CH3_HS6_CMD"  => 0x0004 ,
                                                                      "ERR_SEQ1CH3_HS7_VDS"  => 0x0008 ,
                                                                      "ERR_SEQ1CH3_HS7_VSRC" => 0x0010 ,
                                                                      "ERR_SEQ1CH3_HS7_CMD"  => 0x0020 ,
                                                                    }
                                                     },
                err_seq1ch3_part3               =>   { "ADDRESS" => 0x01fe,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0000, "CHANGEABLE" => 0x0000, "ACCESS" => "r",   "LOCK" => 0x0000, "CLASS" => "protected",  "MON" => "XXXXXXXXXXXXXXXX" ,
                                                       "UCODEF"  => { "ERR_SEQ1CH3_LS1_VDS"  => 0x0001 ,
                                                                      "ERR_SEQ1CH3_LS1_CMD"  => 0x0002 ,
                                                                      "ERR_SEQ1CH3_LS2_VDS"  => 0x0004 ,
                                                                      "ERR_SEQ1CH3_LS2_CMD"  => 0x0008 ,
                                                                      "ERR_SEQ1CH3_LS3_VDS"  => 0x0010 ,
                                                                      "ERR_SEQ1CH3_LS3_CMD"  => 0x0020 ,
                                                                      "ERR_SEQ1CH3_LS4_VDS"  => 0x0040 ,
                                                                      "ERR_SEQ1CH3_LS4_CMD"  => 0x0080 ,
                                                                      "ERR_SEQ1CH3_LS5_VDS"  => 0x0100 ,
                                                                      "ERR_SEQ1CH3_LS5_CMD"  => 0x0200 ,
                                                                      "ERR_SEQ1CH3_LS6_VDS"  => 0x0400 ,
                                                                      "ERR_SEQ1CH3_LS6_CMD"  => 0x0800 ,
                                                                      "ERR_SEQ1CH3_LS7_VDS"  => 0x1000 ,
                                                                      "ERR_SEQ1CH3_LS7_CMD"  => 0x2000 ,
                                                                      "ERR_SEQ1CH3_LS8_VDS"  => 0x4000 ,
                                                                      "ERR_SEQ1CH3_LS8_CMD"  => 0x8000 ,
                                                                    }
                                                     },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  - - -- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                diagnosis_option                =>   { "ADDRESS" => 0x01ff,                            "MASK" => 0x0000,  "RESETVALUE" => 0x0001, "CHANGEABLE" => 0x0001, "ACCESS" => "r,w", "LOCK" => 0x0001, "CLASS" => "constant",   "MON" => "IIIIIIIIIIIIIIII" },
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            }, # Common =>
        }, # eMGS3325 =>
    ); # my %Register_h =
    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

#---------------------------------------------------------------------------------------------------
#
# eval_register
#
# Does everything that is required to generate the registers stuff for all config sets
#  - collect all register configuration from different sources
#  - merge the register config
#  - report the result
#
# \param    [0] [in]     $ECUC_ph     - address of config hash
#           [1] [in/out] $DB_ph - address of DeviceData array (hold also some register pushes from microcode)
#
# \return   $fileC_s,
#           $fileH_s,
#           $fileR_s
#
#---------------------------------------------------------------------------------------------------
# Some more files are created depending on the cleanup configuration:
#
# rba_IoExtFscSrv_CleanUp eq "no" :
#          -rba_IoExtFscSrv_[CfgIdx]_ReprotRegister.txt
#---------------------------------------------------------------------------------------------------
sub eval_register
{
    my ($ECUC_ph , $DB_ph) = @_;

    my %Func_h =
    (
        # -----------------------------------------------------------------------------------------------------------------------------
        # Device eMGS625
        #
        #  device hold 2 channels each with 2 sequencer
        #
        T0 =>
        {
            #--------------------------------------------------------+---------------------------------+---------------+----------------+
            # gug-string                                             | Register                        | value / Shift | mask           |
            #--------------------------------------------------------+---------------------------------+---------------+----------------+
            rba_IoExtFscSrv_SpiDriverStrength_slow                => { Reg => "SPI_config"             , Val =>  0x0000, Msk =>  0x0080 },
            rba_IoExtFscSrv_SpiDriverStrength_fast                => { Reg => "SPI_config"             , Val =>  0x0080, Msk =>  0x0080 },

            rba_IoExtFscSrv_Cipher_on                             => { Reg => "Cipher_config"          , Val =>  0x0001, Msk =>  0x0001 },
            rba_IoExtFscSrv_Cipher_off                            => { Reg => "Cipher_config"          , Val =>  0x0000, Msk =>  0x0001 },

            rba_IoExtFscSrv_RegLock_on                            => { Reg => "Device_lock"            , Val =>  0x0001, Msk =>  0x0007 },
            rba_IoExtFscSrv_RegLock_off                           => { Reg => "Device_lock"            , Val =>  0x0000, Msk =>  0x0007 },

            rba_IoExtFscSrv_PllSpread_on                          => { Reg => "PLL_config"             , Val =>  0x0000, Msk =>  0x0002 },
            rba_IoExtFscSrv_PllSpread_off                         => { Reg => "PLL_config"             , Val =>  0x0002, Msk =>  0x0002 },

            rba_IoExtFscSrv_SpiMode_A                             => { Reg => "SPI_config"             , Val =>  0x0000, Msk =>  0x0040 },
            rba_IoExtFscSrv_SpiMode_B                             => { Reg => "SPI_config"             , Val =>  0x0040, Msk =>  0x0040 },

            rba_IoExtFscSrv_ClkMissDrv_disable                    => { Reg => "Backup_Clock_Status"    , Val =>  0x0080, Msk =>  0x0080 },
            rba_IoExtFscSrv_ClkMissDrv_enable                     => { Reg => "Backup_Clock_Status"    , Val =>  0x0000, Msk =>  0x0080 },
        },
        # -------------------------------------------------------------------------------------------------------------------------------
        # Device eMGS3325
        #
        #  device hold 3 channels each with 2 sequencer
        #
        T1 =>
        {
            #--------------------------------------------------------+---------------------------------+---------------+----------------+
            # gug-string                                             | Register                        | value / Shift | mask           |
            #--------------------------------------------------------+---------------------------------+---------------+----------------+
            rba_IoExtFscSrv_SpiDriverStrength_slow                => { Reg => "SPI_config"             , Val =>  0x0000, Msk =>  0x0080 },
            rba_IoExtFscSrv_SpiDriverStrength_fast                => { Reg => "SPI_config"             , Val =>  0x0080, Msk =>  0x0080 },
            #--------------------------------------------------------+---------------------------------+---------------+----------------+

            #for 3325 chipher is always on  - therefore only a dummy register access is here to get the gug
            rba_IoExtFscSrv_Cipher_on                             => { Reg => "SPI_config"             , Val =>  0,      Msk =>  0      },
            # off not suported

            rba_IoExtFscSrv_RegLock_on                            => { Reg => "Device_lock"            , Val =>  0x0001, Msk =>  0x000F },
            rba_IoExtFscSrv_RegLock_off                           => { Reg => "Device_lock"            , Val =>  0x0000, Msk =>  0x000F },

            rba_IoExtFscSrv_PllSpread_on                          => { Reg => "PLL_config"             , Val =>  0x0000, Msk =>  0x0002 },
            rba_IoExtFscSrv_PllSpread_off                         => { Reg => "PLL_config"             , Val =>  0x0002, Msk =>  0x0002 },

            rba_IoExtFscSrv_SpiMode_A                             => { Reg => "SPI_config"             , Val =>  0x0000, Msk =>  0x0040 },
            rba_IoExtFscSrv_SpiMode_B                             => { Reg => "SPI_config"             , Val =>  0x0040, Msk =>  0x0040 },

            rba_IoExtFscSrv_ClkMissDrv_disable                    => { Reg => "Backup_Clock_Status"    , Val =>  0x4000, Msk =>  0x4000 },
            rba_IoExtFscSrv_ClkMissDrv_enable                     => { Reg => "Backup_Clock_Status"    , Val =>  0x0000, Msk =>  0x4000 },
        },
    );

    my $type_s;
    my $gug_s;

    my $regName_s;
    my $regVal_s;
    my $regMsk_s;
    my $regDesc_s;
    my $regClass_s;

    # ------------------------------------------------------------------------------------------
    # loop over all config sets
    #
    #
    # ------------------------------------------------------------------------------------------
    my $CfgIdx_s = 0;
    foreach my $currentCfg_ph (sort { $a->{rba_IoExtFscSrv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscSrv_ConfigSet__KEY}{content} } @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}})
    {
        my $report_s = "#-------------------------------------------------------------------------------------------------#\n".
                       "#                                                                                                 #\n".
                       "#    RRRR  EEEEE PPPP   OOO  RRRR  TTTTT     RRRR  EEEEE  GGGG III   SSSS TTTTT EEEEE RRRR        #\n".
                       "#    R   R E     P   P O   O R   R   T       R   R E     G      I   S       T   E     R   R       #\n".
                       "#    R   R E     P   P O   O R   R   T       R   R E     G      I   S       T   E     R   R       #\n".
                       "#    RRRR  EEE   PPPP  O   O RRRR    T       RRRR  EEE   G      I    SSS    T   EEE   RRRR        #\n".
                       "#    R R   E     P     O   O R R     T       R R   E     G  GG  I       S   T   E     R R         #\n".
                       "#    R  R  E     P     O   O R  R    T       R  R  E     G   G  I       S   T   E     R  R        #\n".
                       "#    R   R EEEEE P      OOO  R   R   T       R   R EEEEE  GGGG III  SSSS    T   EEEEE R   R       #\n".
                       "#                                                                                                 #\n".
                       "#-------------------------------------------------------------------------------------------------#\n".
                       "     ConfigSet         = [".$CfgIdx_s."] ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."                  \n".
                       "     Number of devices = ".( $DB_ph->{datCfg}{$CfgIdx_s}{maxDev} + 1 )."                           \n".
                       "#-------------------------------------------------------------------------------------------------#\n".
                       "                                                                                                   \n";

        #--------------------------------------------------------------------------------------------------#
        #                                                                                                  #
        #      CCC   OOO  L     L     EEEEE  CCC  TTTTT                                                    #
        #     C   C O   O L     L     E     C   C   T                                                      #
        #     C     O   O L     L     E     C       T                                                      #
        #     C     O   O L     L     EEE   C       T                                                      #
        #     C     O   O L     L     E     C       T                                                      #
        #     C   C O   O L     L     E     C   C   T                                                      #
        #      CCC   OOO  LLLLL LLLLL EEEEE  CCC    T                                                      #
        #                                                                                                  #
        #--------------------------------------------------------------------------------------------------#

        $report_s .= "#-------------------------------------------------------------------------------------------------------------\n".
                     "# collect the register configuration which is required for each device but configured once in general/rules   \n".
                     "#-------------------------------------------------------------------------------------------------------------\n";
        foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
        {
            $type_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};

            # ------------------------------------------------------------------------------------------
            # spi driver strength - general configuration
            # ------------------------------------------------------------------------------------------
            # rba_IoExtFscSrv_SpiDriverStrength_slow
            $gug_s = "rba_IoExtFscSrv_SpiDriverStrength_".$DB_ph->{general}{SpiDrvStrngth};

            if ( ! ( exists $Func_h{$type_s}{$gug_s}) )
            {
                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Register.pm) - general            \n". ### error
                                   "#                                                          \n". ### error
                                   "# Problem  : XML-Tag rba_IoExtFscSrv_SpiDrvStrngth         \n". ### error
                                   "#           - wrong content                                \n". ### error
                                   "#           - feature not supported by configured device   \n". ### error
                                   "#                                                          \n". ### error
                                   "# Gug       :".$gug_s."                                    \n". ### error
                                   "# Dev       :".$dev_s."                                    \n". ### error
                                   "# DeviceType:".$type_s."                                   \n". ### error
                                   "# CfgSet    :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."      \n". ### error
                                   "#                                                          \n"  ### error
                                  )  ;                                                              ### error
            }

            $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
            $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
            $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
            $regDesc_s   = "[G---] SPI driver strength = ".$DB_ph->{general}{SpiDrvStrngth}." ";
            $regClass_s  = "configured";

            push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                              VALUE   => $regVal_s,
                                                                              MASK    => $regMsk_s,
                                                                              STATUS  => "FILLED",
                                                                              DESC    => $regDesc_s,
                                                                              CLASS   => $regClass_s,
                                                                           )};
            $report_s .= sprintf("      %-36s => %16s (%9s) %s\n",  $regName_s, hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);

            # ------------------------------------------------------------------------------------------
            # cipher - rule force them to "ON"
            # ------------------------------------------------------------------------------------------
            # rba_IoExtFscSrv_Cipher_on
            $gug_s = "rba_IoExtFscSrv_Cipher_".$DB_ph->{rules}{Cipher};

            if ( ! ( exists $Func_h{$type_s}{$gug_s}) )
            {
                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Register.pm) - rule               \n". ### error
                                   "#                                                          \n". ### error
                                   "# Problem  : internal rule for Cipher                      \n". ### error
                                   "#           - wrong content                                \n". ### error
                                   "#           - feature not supported by configured device   \n". ### error
                                   "#                                                          \n". ### error
                                   "# Gug       :".$gug_s."                                    \n". ### error
                                   "# Dev       :".$dev_s."                                    \n". ### error
                                   "# DeviceType:".$type_s."                                   \n". ### error
                                   "# CfgSet    :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."      \n". ### error
                                   "#                                                          \n"  ### error
                                  )  ;                                                              ### error
            }

            $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
            $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
            $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
            $regDesc_s  = "[R---] ".$gug_s." (should be on)";
            $regClass_s = "protected";

             push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                               VALUE   => $regVal_s,
                                                                               MASK    => $regMsk_s,
                                                                               STATUS  => "FILLED",
                                                                               DESC    => $regDesc_s,
                                                                               CLASS   => $regClass_s,
                                                                            )};
            $report_s .= sprintf("      %-36s => %16s (%9s) %s\n",  $regName_s, hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);

            # ------------------------------------------------------------------------------------------
            # lock - rule force them to "ON"
            # ------------------------------------------------------------------------------------------
            # rba_IoExtFscSrv_Lock_on
            $gug_s = "rba_IoExtFscSrv_RegLock_".$DB_ph->{rules}{RegLock};

            if ( ! ( exists $Func_h{$type_s}{$gug_s}) )
            {
                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Register.pm) - rule               \n". ### error
                                   "#                                                          \n". ### error
                                   "# Problem  : internal rule for RegLock                     \n". ### error
                                   "#           - wrong content                                \n". ### error
                                   "#           - feature not supported by configured device   \n". ### error
                                   "#                                                          \n". ### error
                                   "# Gug       :".$gug_s."                                    \n". ### error
                                   "# Dev       :".$dev_s."                                    \n". ### error
                                   "# DeviceType:".$type_s."                                   \n". ### error
                                   "# CfgSet    :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."      \n". ### error
                                   "#                                                          \n"  ### error
                                  )  ;                                                              ### error
            }

            $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
            $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
            $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
            $regDesc_s  = "[R---] ".$gug_s." (should be on)";
            $regClass_s = "protected";

             push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                               VALUE   => $regVal_s,
                                                                               MASK    => $regMsk_s,
                                                                               STATUS  => "FILLED",
                                                                               DESC    => $regDesc_s,
                                                                               CLASS   => $regClass_s,
                                                                            )};
            $report_s .= sprintf("      %-36s => %16s (%9s) %s\n",  $regName_s, hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);

            # ------------------------------------------------------------------------------------------
            # PLL spread - rule forced them to "OFF"
            # ------------------------------------------------------------------------------------------
            # rba_IoExtFscSrv_PllSpread_on
            $gug_s = "rba_IoExtFscSrv_PllSpread_".$DB_ph->{rules}{ClkPllSpread};

            if ( ! ( exists $Func_h{$type_s}{$gug_s}) )
            {
                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Register.pm) - rule               \n". ### error
                                   "#                                                          \n". ### error
                                   "# Problem  : internal rule for PllSpread                   \n". ### error
                                   "#           - wrong content                                \n". ### error
                                   "#           - feature not supported by configured device   \n". ### error
                                   "#                                                          \n". ### error
                                   "# Gug       :".$gug_s."                                    \n". ### error
                                   "# Dev       :".$dev_s."                                    \n". ### error
                                   "# DeviceType:".$type_s."                                   \n". ### error
                                   "# CfgSet    :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."      \n". ### error
                                   "#                                                          \n"  ### error
                                  )  ;                                                              ### error
            }

            $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
            $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
            $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
            $regDesc_s   = "[R---] ".$gug_s." (should be off)";
            $regClass_s  = "protected";

             push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                               VALUE   => $regVal_s,
                                                                               MASK    => $regMsk_s,
                                                                               STATUS  => "FILLED",
                                                                               DESC    => $regDesc_s,
                                                                               CLASS   => $regClass_s,
                                                                            )};
            $report_s .= sprintf("      %-36s => %16s (%9s) %s\n",  $regName_s, hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);

            # ------------------------------------------------------------------------------------------
            # spi protocoll mode - rule force them to mode A
            # ------------------------------------------------------------------------------------------
            # rba_IoExtFscSrv_SpiMode_B
            $gug_s = "rba_IoExtFscSrv_SpiMode_".$DB_ph->{rules}{SpiProtocolMode};

            if ( ! ( exists $Func_h{$type_s}{$gug_s}) )
            {
                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Register.pm) - rule               \n". ### error
                                   "#                                                          \n". ### error
                                   "# Problem  : internal rule for Spi mode                    \n". ### error
                                   "#           - wrong content                                \n". ### error
                                   "#           - feature not supported by configured device   \n". ### error
                                   "#                                                          \n". ### error
                                   "# Gug       :".$gug_s."                                    \n". ### error
                                   "# Dev       :".$dev_s."                                    \n". ### error
                                   "# DeviceType:".$type_s."                                   \n". ### error
                                   "# CfgSet    :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."      \n". ### error
                                   "#                                                          \n"  ### error
                                  )  ;                                                              ### error
            }

            $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
            $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
            $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
            $regDesc_s   = "[R---] ".$gug_s." (should be B)";
            $regClass_s  = "protected";

            push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                              VALUE   => $regVal_s,
                                                                              MASK    => $regMsk_s,
                                                                              STATUS  => "FILLED",
                                                                              DESC    => $regDesc_s,
                                                                              CLASS   => $regClass_s,
                                                                           )};
            $report_s .= sprintf("      %-36s => %16s (%9s) %s\n",  $regName_s, hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);

            # ------------------------------------------------------------------------------------------
            # driver reaction in case of loss of clock
            # ------------------------------------------------------------------------------------------
            # rba_IoExtFscSrv_ClkMissDrv_disable
            $gug_s = "rba_IoExtFscSrv_ClkMissDrv_".$DB_ph->{rules}{ClkMissDrv};

            if ( ! ( exists $Func_h{$type_s}{$gug_s}) )
            {
                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Register.pm) - rule               \n". ### error
                                   "#                                                          \n". ### error
                                   "# Problem  : internal rule for Spi mode                    \n". ### error
                                   "#           - wrong content                                \n". ### error
                                   "#           - feature not supported by configured device   \n". ### error
                                   "#                                                          \n". ### error
                                   "# Gug       :".$gug_s."                                    \n". ### error
                                   "# Dev       :".$dev_s."                                    \n". ### error
                                   "# DeviceType:".$type_s."                                   \n". ### error
                                   "# CfgSet    :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."      \n". ### error
                                   "#                                                          \n"  ### error
                                  )  ;                                                              ### error
            }

            $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
            $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
            $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
            $regDesc_s   = "[R---] ".$gug_s." (disable)";
            $regClass_s  = "configured";

            push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                              VALUE   => $regVal_s,
                                                                              MASK    => $regMsk_s,
                                                                              STATUS  => "FILLED",
                                                                              DESC    => $regDesc_s,
                                                                              CLASS   => $regClass_s,
                                                                           )};
            $report_s .= sprintf("      %-36s => %16s (%9s) %s\n",  $regName_s, hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);

            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

            $report_s.= "\n";

        }

        $report_s .= "#-------------------------------------------------------------------------------------------------------------\n".
                     "# collect the register/mon configuration which is given for each sequencer                                    \n".
                     "#-------------------------------------------------------------------------------------------------------------\n";
        if ( exists $currentCfg_ph->{rba_IoExtFscSrv_Seq})
        {
            foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Seq}})
            {
                #---------------------------------------------------------------------------------------
                #  get name of configuration source
                #---------------------------------------------------------------------------------------
                my $module_s = "no_info";
                if (exists $currentSeq_ph->{Module})
                {
                    $module_s = $currentSeq_ph->{Module};
                }
                my $fileref_s = "no_info";
                if (exists $currentSeq_ph->{FileRef})
                {
                    $fileref_s = $currentSeq_ph->{FileRef};
                }

                #---------------------------------------------------------------------------------------
                #  get the sequencer name which is the key of this group
                #---------------------------------------------------------------------------------------
                if (!(exists $currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}))
                {
                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm)            \n". ### error
                                       "#                                                 \n". ### error
                                       "# XML-Tag rba_IoExtFscSrv_Seq__KEY is missing     \n". ### error
                                       "#                                                 \n". ### error
                                       "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." \n". ### error
                                       "# Module:".$module_s."                            \n". ### error
                                       "# File  :".$fileref_s."                           \n". ### error
                                       "#                                                 \n"  ### error
                                      );                                                       ### error
                }
                $report_s.= "Register contents for ".$currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content}."  :\n".
                            "#------------------------------------------------------------------#\n";

                my $dev_s;
                if ($currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content} =~ m/DEV(\d+)/)
                {
                    $dev_s = $1;
                }
                else
                {
                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm)              \n". ### error
                                       "#                                                   \n". ### error
                                       "# XML-Tag rba_IoExtFscSrv_Seq__KEY hold wrong value \n". ### error
                                       "#                                                   \n". ### error
                                       "# Value :".$currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content}."\n".
                                       "#                                                   \n". ### error
                                       "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}.  " \n". ### error
                                       "# Module:".$module_s."                              \n". ### error
                                       "# File  :".$fileref_s."                             \n". ### error
                                       "#                                                   \n"  ### error
                                      );                                                         ### error
                }

                my $devType_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};  # eg. to(eMGS625) or t1(eMGS3325)

                my $ch_s = 0;
                if ( $currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content} =~ m/DEV(\d+)CH(\d+)/ )
                {
                    $ch_s = $2;
                }

                #---------------------------------------------------------------------------------------
                #  get the register configuration
                #---------------------------------------------------------------------------------------
                if (exists $currentSeq_ph->{rba_IoExtFscSrv_Reg})
                {
                    foreach my $currentReg_ph (sort { $a->{rba_IoExtFscSrv_Reg__KEY}{content} cmp $b->{rba_IoExtFscSrv_Reg__KEY}{content} } @{$currentSeq_ph->{rba_IoExtFscSrv_Reg}})
                    {
                        #---------------------------------------------------------------------------------------
                        #  get the register name
                        #---------------------------------------------------------------------------------------
                        if ( !exists($currentReg_ph->{rba_IoExtFscSrv_Reg__KEY} ))
                        {
                            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm)               \n". ### error
                                               "#                                                    \n". ### error
                                               "# XML-Tag rba_IoExtFscSrv_Reg__KEY is missing        \n". ### error
                                               "#                                                    \n". ### error
                                               "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."    \n". ### error
                                               "# Module:".$module_s."                               \n". ### error
                                               "# File  :".$fileref_s."                              \n". ### error
                                               "#                                                    \n"  ### error
                                              );                                                          ### error
                        }
                        my $regName_s = $currentReg_ph->{rba_IoExtFscSrv_Reg__KEY}{content};

                        if ($regName_s =~ m/\s/)
                        {
                            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm)               \n". ### error
                                               "#                                                    \n". ### error
                                               "# XML-Tag rba_IoExtFscSrv_Reg__KEY holds blanks      \n". ### error
                                               "#                                                    \n". ### error
                                               "# wrong content >".$regName_s."<                     \n". ### error
                                               "#                                                    \n". ### error
                                               "# Seq.  :".$currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content}."\n".
                                               "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."    \n". ### error
                                               "# Module:".$module_s."                               \n". ### error
                                               "# File  :".$fileref_s."                              \n". ### error
                                               "#                                                    \n"  ### error
                                              );                                                          ### error
                        }

                        #---------------------------------------------------------------------------------------
                        #  add channel number to the register name if this is a channel specific registers
                        #---------------------------------------------------------------------------------------
                        if ( exists ( $Register_h{$devType_s}{Channel}{$regName_s} ))
                        {
                            # error in case of DEVx_NONE
                            if ($ch_s == 0)
                            {
                                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm)               \n". ### error
                                                   "#                                                    \n". ### error
                                                   "# XML-Tag rba_IoExtFscSrv_Reg__KEY wrong             \n". ### error
                                                   "# A channel specific register is configured          \n". ### error
                                                   "# inside a non channel specific config               \n". ### error
                                                   "#                                                    \n". ### error
                                                   "# Wrong register name :".$regName_s."                \n". ### error
                                                   "# Selected DevType    :".$devType_s."                \n". ### error
                                                   "#                                                    \n". ### error
                                                   "# Seq.  :".$currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content}."\n".
                                                   "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."    \n". ### error
                                                   "# Module:".$module_s."                               \n". ### error
                                                   "# File  :".$fileref_s."                              \n". ### error
                                                   "#                                                    \n"  ### error
                                                   );                                                         ### error
                            }
                            # add channel number to the register name
                            $regName_s .= "_ch".$ch_s;
                        }
                        #---------------------------------------------------------------------------------------
                        #  check if register is available for this device type
                        #---------------------------------------------------------------------------------------
                        if (!( exists ( $Register_h{$devType_s}{Common}{$regName_s} )))
                        {
                            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm)               \n". ### error
                                               "#                                                    \n". ### error
                                               "# XML-Tag rba_IoExtFscSrv_Reg__KEY wrong             \n". ### error
                                               "#                                                    \n". ### error
                                               "# Wrong register name :".$regName_s."                \n". ### error
                                               "# Selected DevType    :".$devType_s."                \n". ### error
                                               "#                                                    \n". ### error
                                               "#     --> register name wrong                        \n". ### error
                                               "#     --> wrong device type                          \n". ### error
                                               "#                                                    \n". ### error
                                               "# Seq.  :".$currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content}."\n".
                                               "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."    \n". ### error
                                               "# Module:".$module_s."                               \n". ### error
                                               "# File  :".$fileref_s."                              \n". ### error
                                               "#                                                    \n"  ### error
                                               );                                                         ### error
                        }

                        #---------------------------------------------------------------------------------------
                        #  get the register value (in binary format)
                        #---------------------------------------------------------------------------------------
                        if ( exists($currentReg_ph->{rba_IoExtFscSrv_RegValue} ))
                        {
                            foreach my $currentVal_ph (sort { $a->{rba_IoExtFscSrv_RegValue__KEY}{content} cmp $b->{rba_IoExtFscSrv_RegValue__KEY}{content} } @{$currentReg_ph->{rba_IoExtFscSrv_RegValue}})
                            {
                                if(! ($currentVal_ph->{rba_IoExtFscSrv_RegValue__KEY}{content} =~ m/([0|1|X|x]{16})/))
                                {
                                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm)                   \n". ### error
                                                       "#                                                        \n". ### error
                                                       "# rba_IoExtFscSrv_RegValue__KEY hold wrong value         \n". ### error
                                                       "#                                                        \n". ### error
                                                       "# Format error in binary expression                      \n". ### error
                                                       "# A binary expression must contain exactly 16 characters of 0, 1 or X   \n".
                                                       "# Example: >b_XXXX1010XXXX0001<                          \n". ### error
                                                       "#                                                        \n". ### error
                                                       "# register :".$regName_s."                               \n". ### error
                                                       "# binvalue :".$currentVal_ph->{rba_IoExtFscSrv_RegValue__KEY}{content}."\n".
                                                       "#                                                        \n". ### error
                                                       "# Seq.     :".$currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content}."\n".
                                                       "# CfgSet   :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                                       "# Module   :".$module_s."                                \n". ### error
                                                       "# File     :".$fileref_s."                               \n". ### error
                                                       "#                                                        \n"  ### error
                                                      );                                                              ### error
                                }
                                my $binVal_s = $1;

                                my $regVal_s = bin2hexvalue ($binVal_s,
                                                             "# ERROR (rba_IoExtFscSrv_Registers.pm)              \n". ### error
                                                             "#                                                   \n". ### error
                                                             "# rba_IoExtFscSrv_RegValue__KEY hold wrong value    \n". ### error
                                                             "# ->bin value cannot be translated to hex value     \n". ### error
                                                             "#                                                   \n". ### error
                                                             "# register :".$regName_s."                          \n". ### error
                                                             "# binvalue :".$binVal_s."                           \n". ### error
                                                             "#                                                   \n". ### error
                                                             "# Seq.     :".$currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content}."\n".
                                                             "# CfgSet   :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."\n". ### error
                                                             "# Module   :".$module_s."                           \n". ### error
                                                             "# File     :".$fileref_s."                          \n". ### error
                                                             "#                                                   \n"  ### error
                                                             );
                                my $regMsk_s  = bin2hexmask ($binVal_s,
                                                             "# ERROR (rba_IoExtFscSrv_Registers.pm)              \n". ### error
                                                             "#                                                   \n". ### error
                                                             "# rba_IoExtFscSrv_RegValue__KEY hold wrong value    \n". ### error
                                                             "# ->bin value cannot be translated to hex mask      \n". ### error
                                                             "#                                                   \n". ### error
                                                             "# register :".$regName_s."                          \n". ### error
                                                             "# binvalue :".$binVal_s."                           \n". ### error
                                                             "#                                                   \n". ### error
                                                             "# Seq.     :".$currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content}."\n".
                                                             "# CfgSet   :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."\n". ### error
                                                             "# Module   :".$module_s."                           \n". ### error
                                                             "# File     :".$fileref_s."                          \n". ### error
                                                             "#                                                   \n"  ### error
                                                           );
                                #---------------------------------------------------------------------------------------
                                #  get the optional description
                                #---------------------------------------------------------------------------------------
                                my $regDesc_s  = "";
                                if (exists($currentVal_ph->{rba_IoExtFscSrv_RegDesc} ))
                                {
                                    $regDesc_s  = $currentVal_ph->{rba_IoExtFscSrv_RegDesc}{content};
                                }
                                #---------------------------------------------------------------------------------------
                                #  get the optional classification
                                #---------------------------------------------------------------------------------------
                                my $regClass_s  = "unknown";
                                if (exists($currentVal_ph->{rba_IoExtFscSrv_RegClass} ))
                                {
                                    $regClass_s  = $currentVal_ph->{rba_IoExtFscSrv_RegClass}{content};
                                }
                                # ------------------------------------------------------------------------------------------
                                # push checked and translated data to the global database (sorted by device)
                                # ------------------------------------------------------------------------------------------
                                push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}},{( NAME   => $regName_s,
                                                                                                 VALUE  => $regVal_s,
                                                                                                 MASK   => $regMsk_s,
                                                                                                 STATUS => "FILLED",
                                                                                                 DESC   => $regDesc_s,
                                                                                                 CLASS  => $regClass_s,
                                                                                              )};
                                # add info the report file
                                $report_s .= sprintf("      %-36s => %16s (%9s) %s\n", $regName_s, $binVal_s, $regClass_s, $regDesc_s);

                            } # foreach my $currentVal_ph
                        } # if ( exists($currentReg_ph->{rba_IoExtFscSrv_RegValue} ))

                        #---------------------------------------------------------------------------------------
                        #  get the monitoring value (in binary format)
                        #---------------------------------------------------------------------------------------
                        if ( exists($currentReg_ph->{rba_IoExtFscSrv_RegMonValue} ))
                        {
                            foreach my $currentVal_ph (sort { $a->{rba_IoExtFscSrv_RegMonValue__KEY}{content} cmp $b->{rba_IoExtFscSrv_RegMonValue__KEY}{content} } @{$currentReg_ph->{rba_IoExtFscSrv_RegMonValue}})
                            {
                                if(! ($currentVal_ph->{rba_IoExtFscSrv_RegMonValue__KEY}{content} =~ m/([0|1|X|x|i|I|n|N]{16})/))
                                {
                                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm)                   \n". ### error
                                                       "#                                                        \n". ### error
                                                       "# rba_IoExtFscSrv_RegMonValue__KEY hold wrong value      \n". ### error
                                                       "#                                                        \n". ### error
                                                       "# Format error in binary expression                      \n". ### error
                                                       "# A binary expression must contain exactly 16 characters of 0, 1 or X or I  \n".
                                                       "# Example: >b_XXXX1010XIIX0001<                          \n". ### error
                                                       "#                                                        \n". ### error
                                                       "# register :".$regName_s."                               \n". ### error
                                                       "# binvalue :".$currentVal_ph->{rba_IoExtFscSrv_RegMonValue__KEY}{content}."\n".
                                                       "#                                                        \n". ### error
                                                       "# CfgSet   :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                                       "# Module   :".$module_s."                                \n". ### error
                                                       "# File     :".$fileref_s."                               \n". ### error
                                                       "#                                                        \n"  ### error
                                                      );                                                              ### error
                                }
                                my $binVal_s = $1;
                                #==============================================================================================
                                #  INFO:
                                #
                                #  the possible values for each bit are
                                #
                                #  0 = bit will be checked against the value 0
                                #
                                #  1 = bit will be checked against the value 1
                                #
                                #  i = bit will be checked against the init value.
                                #      The init value is available after merging the register contents.
                                #      Then the i will be replaced by 0 or 1
                                #
                                #  x = con't care - bit is not checked.
                                #      Typically used of the content is changed during runtime
                                #      This can be overruled by other configuration parts with 0,1,i
                                #
                                #  n = (not implemented yet)
                                #      Same as x but cannot be overruled
                                #
                                #==============================================================================================

                                #---------------------------------------------------------------------------------------
                                #  get the optional description
                                #---------------------------------------------------------------------------------------
                                my $regDesc_s  = "";
                                if (exists($currentVal_ph->{rba_IoExtFscSrv_RegMonDesc} ))
                                {
                                    $regDesc_s  = $currentVal_ph->{rba_IoExtFscSrv_RegMonDesc}{content};
                                }
                                # ------------------------------------------------------------------------------------------
                                # push checked and translated data to the globale database (sorted by device)
                                # ------------------------------------------------------------------------------------------
                                push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{REGMON_a}},{( NAME   => $regName_s,
                                                                                                 VALUE  => $binVal_s,
                                                                                                 STATUS => "FILLED",
                                                                                                 DESC   => $regDesc_s,
                                                                                              )};
                                # add info the report file
                                $report_s .= sprintf("RMON  %-36s  =>  %16s    (%9s)  \n", $regName_s, $binVal_s, $regDesc_s);

                            } # foreach my $currentVal_ph
                        } # if ( exists($currentReg_ph->{rba_IoExtFscSrv_RegMonValue} ))

                    } #foreach my $currentReg_ph (sort @{$currentSeq_ph->{rba_IoExtFscSrv_Reg}})
                } #if (exists $currentSeq_ph->{rba_IoExtFscSrv_Reg})

                $report_s.= "\n\n";

            } #foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Seq}})
        } #if ( exists $currentCfg_ph->{rba_IoExtFscSrv_Seq}))

        #--------------------------------------------------------------------------------------------------#
        #                                                                                                  #
        #     M   M EEEEE RRRR   GGGG  EEEEE                                                               #
        #     MM MM E     R   R G      E                                                                   #
        #     M M M E     R   R G      E                                                                   #
        #     M   M EEE   RRRR  G GGG  EEE                                                                 #
        #     M   M E     R R   G   G  E                                                                   #
        #     M   M E     R  R  G   G  E                                                                   #
        #     M   M EEEEE R   R  GGGG  EEEEE                                                               #
        #                                                                                                  #
        #--------------------------------------------------------------------------------------------------#

        # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
        # merge register values
        foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
        {
            my $devType_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};  # eg. t0(eMGS625) or t1(eMGS3325)
            # ------------------------------------------------------------------------------------------
            # initialise the register hash with the reset/default values of the configured device
            # This value is used as start value for each register
            # ------------------------------------------------------------------------------------------
            foreach my $regName_s ( keys ( %{$Register_h{$devType_s}{Common}} ) )
            {
                my $regVal_s = $Register_h{$devType_s}{Common}{$regName_s}{RESETVALUE};
                my $regSta_s = "RESET";

                if ( exists($Register_h{$devType_s}{Common}{$regName_s}{DEFAULTVALUE}) )
                {
                    $regVal_s = $Register_h{$devType_s}{Common}{$regName_s}{DEFAULTVALUE};
                    $regSta_s = "DEFAULT";
                }

                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{VALUE}    = $regVal_s;
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MASK}     = $Register_h{$devType_s}{Common}{$regName_s}{MASK};
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{STATUS}   = $regSta_s;
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{DESC}     = "";
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{ADDRESS}  = $Register_h{$devType_s}{Common}{$regName_s}{ADDRESS};
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{CLASS}    = $Register_h{$devType_s}{Common}{$regName_s}{CLASS};
            } # foreach my $regName_s ( keys ( %{$Register_h{$devType_s}{Common}} ) )

            # ------------------------------------------------------------------------------------------
            # loop over the configured values (hold also values pushed by other perl scripts)
            # ------------------------------------------------------------------------------------------
            foreach my $element_s ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}} )
            {
                # get one element from the array ( ..[$dev_s]{RegInput}}.. )
                my $regName_s  = $element_s->{NAME};
                my $regVal_s   = $element_s->{VALUE};
                my $regMsk_s   = $element_s->{MASK};
                my $regState_s = $element_s->{STATUS};
                my $regDesc_s  = $element_s->{DESC};
                my $regClass_s = $element_s->{CLASS};

                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                # merge to existing register value with the current register value
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                my $regValOld_s  = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{VALUE};
                my $regMskOld_s  = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MASK};
                my $overlapMsk_s = $regMsk_s & $regMskOld_s;

                if ( ($overlapMsk_s & $regVal_s ) != ($overlapMsk_s & $regValOld_s) )
                {
                    conf_process::Exit(   "# ERROR rba_IoExtFscSrv-Registers :  ERROR during register merge                                             \n".
                                          "#                                                                                                            \n".
                                          "# Bit conflict when trying to merge the contents for register >".$regName_s."<                               \n".
                                          "# database value >".sprintf("0x%04X",$regValOld_s)."<   database mask >".sprintf("0x%04X",$regMskOld_s)."<   \n".
                                          "# current  value >".sprintf("0x%04X",$regVal_s).   "<   database mask >".sprintf("0x%04X",$regMsk_s).   "<   \n".
                                          "#                                                                                                            \n".
                                          "# CfgSet  :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."                                                          \n".
                                          "#                                                                                                            \n".
                                          "# current element:                                                                                           \n".
                                          "#  NAME   :". $regName_s."                                                                                   \n".
                                          "#  VALUE  :". sprintf("0x%04X",$regVal_s)."                                                                  \n".
                                          "#  MASK   :". sprintf("0x%04X",$regMsk_s)."                                                                  \n".
                                          "#  STATUS :". $regState_s."                                                                                  \n".
                                          "#  DESC   :". $regDesc_s."                                                                                   \n".
                                          "#                                                                                                            \n".
                                          "# database element:                                                                                          \n".
                                          "#  NAME   :". $regName_s."                                                                                   \n".
                                          "#  ADDRESS:".                   $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{ADDRESS}."\n".
                                          "#  VALUE  :". sprintf("0x%04X", $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{VALUE} )."\n".
                                          "#  MASK   :". sprintf("0x%04X", $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MASK}  )."\n".
                                          "#  STATUS :".                   $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{STATUS}." \n".
                                          "#  DESC   :".                   $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{DESC}."   \n".
                                          "#                                                                                                            \n"
                                      );
                }
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                # merge the class of the register (considering the priority)
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                my $regClassOld_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{CLASS};

                if    ( $regClass_s    eq "unknown")
                {
                    $regClass_s = $regClassOld_s;
                }
                elsif ( $regClass_s    eq "parameter")
                {
                    $regClass_s = $regClass_s;
                }
                elsif ( $regClassOld_s eq "constant")
                {
                    $regClass_s = $regClass_s;
                }
                elsif (($regClass_s    eq "configured") && ( $regClassOld_s eq "protected"))
                {
                    $regClass_s = $regClass_s;
                }
                else
                {
                    $regClass_s = $regClassOld_s;
                }

                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                # merge the other tags and store all the merged values
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                # check if the description is still a part of the available description
                if ( $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{DESC} !~ m/\Q$regDesc_s\E/ )   # special because of []
                {
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{DESC} .= $regDesc_s;
                }

                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{VALUE}     &= ~$regMsk_s;
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{VALUE}     |= ( $regVal_s & $regMsk_s);
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MASK}      |= $regMsk_s;
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{CLASS}     = $regClass_s;

                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{STATUS}     = "MERGED";

            } # foreach my $element_s ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}} )
        } # foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})

        # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
        # merge monitoring values
        foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
        {
            my $devType_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};  # eg. to(eMGS625) or t1(eMGS3325)
            # ------------------------------------------------------------------------------------------
            # init the register hash with the default MON values of the configured device
            # This value is used as start value for each register
            #
            # !! THIS MUST BE DONE AFTER REGISTER MERGE BECAUSE THE REGISTER VALUE IS NEEDED
            # ------------------------------------------------------------------------------------------
            foreach my $regName_s ( keys ( %{$Register_h{$devType_s}{Common}} ) )
            {
                my $monVal_s = $Register_h{$devType_s}{Common}{$regName_s}{MON};

                my $binVal_s = bini2bin($monVal_s,
                                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{VALUE},
                                        "# ERROR (rba_IoExtFscSrv_Registers.pm)              \n". ### error
                                        "#                                                   \n". ### error
                                        "# rba_IoExtFscSrv_RegMonValue__KEY hold wrong value \n". ### error
                                        "# ->bin value cannot be translated to hex value     \n". ### error
                                        "#                                                   \n". ### error
                                        "# CfgSet   :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."\n". ### error
                                        "# register :".$regName_s."                          \n". ### error
                                        "# binvalue :".$monVal_s."                           \n". ### error
                                        "#                                                   \n"  ### error
                                        );

                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MONVAL} = bin2hexvalue($binVal_s,
                                                                                                  "# ERROR (rba_IoExtFscSrv_Registers.pm)              \n". ### error
                                                                                                  "#                                                   \n". ### error
                                                                                                  "# rba_IoExtFscSrv_RegMonValue__KEY hold wrong value \n". ### error
                                                                                                  "# ->bin value cannot be translated to hex value     \n". ### error
                                                                                                  "#                                                   \n". ### error
                                                                                                  "# CfgSet   :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."\n". ### error
                                                                                                  "# register :".$regName_s."                          \n". ### error
                                                                                                  "# binvalue :".$binVal_s."                           \n". ### error
                                                                                                  "#                                                   \n"  ### error
                                                                                                 );

                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MONMSK} = bin2hexmask($binVal_s,
                                                                                                 "# ERROR (rba_IoExtFscSrv_Registers.pm)              \n". ### error
                                                                                                 "#                                                   \n". ### error
                                                                                                 "# rba_IoExtFscSrv_RegMonValue__KEY hold wrong value \n". ### error
                                                                                                 "# ->bin value cannot be translated to hex value     \n". ### error
                                                                                                 "#                                                   \n". ### error
                                                                                                 "# CfgSet   :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."\n". ### error
                                                                                                 "# register :".$regName_s."                          \n". ### error
                                                                                                 "# binvalue :".$binVal_s."                           \n". ### error
                                                                                                 "#                                                   \n"  ### error
                                                                                                );
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MONDESC}   = "[SRV]";
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MONSTATUS} = "DEFAULT";

            } # foreach my $regName_s ( keys ( %{$Register_h{$devType_s}{Common}} ) )

            # ------------------------------------------------------------------------------------------
            # loop over the configured values (hold also values pushed by other perl scripts)
            #
            # push @{$DB_ph->{$CfgIdx_s}{$dev_s}{REGMON_a}},{( NAME   => $regName_s,
            #                                                  VALUE  => $binVal_s,
            #                                                  STATUS => "FILLED",
            #                                                  DESC   => $regDesc_s,
            #                                               )};
            # ------------------------------------------------------------------------------------------
            foreach my $element_s ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{REGMON_a}} )
            {
                # get one element from the array ( ..[$dev_s]{RegInput}}.. )
                my $monName_s  = $element_s->{NAME};
                my $monVal_s   = $element_s->{VALUE};
                my $monDesc_s  = $element_s->{DESC};
                my $monState_s = $element_s->{STATUS};

                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                # substitute the i placeholder by the real value
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                my $binVal_s = bini2bin($monVal_s,
                                        $DB_ph->{datCfg}{$CfgIdx_s}{datCfg}{$dev_s}{RegMerged}{$monName_s}{VALUE},
                                        "# ERROR (rba_IoExtFscSrv_Registers.pm)                  \n". ### error
                                        "#                                                       \n". ### error
                                        "# rba_IoExtFscSrv_RegMonValue__KEY hold wrong value     \n". ### error
                                        "# ->bin value cannot be translated to hex value         \n". ### error
                                        "#                                                       \n". ### error
                                        "# CfgSet   :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."    \n". ### error
                                        "# register :".$monName_s."                              \n". ### error
                                        "# binvalue :".$monVal_s."                               \n". ### error
                                        "#                                                       \n"  ### error
                                        );
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                # generate value and mask out of the bin value
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                my $value = bin2hexvalue($binVal_s,
                                         "# ERROR (rba_IoExtFscSrv_Registers.pm)                 \n". ### error
                                         "#                                                      \n". ### error
                                         "# rba_IoExtFscSrv_RegMonValue__KEY hold wrong value    \n". ### error
                                         "# ->bin value cannot be translated to hex value        \n". ### error
                                         "#                                                      \n". ### error
                                         "# CfgSet   :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."   \n". ### error
                                         "# register :".$monName_s."                             \n". ### error
                                         "# binvalue :".$binVal_s."                              \n". ### error
                                         "#                                                      \n"  ### error
                                        );

                my $mask = bin2hexmask($binVal_s,
                                       "# ERROR (rba_IoExtFscSrv_Registers.pm)                   \n". ### error
                                       "#                                                        \n". ### error
                                       "# rba_IoExtFscSrv_RegMonValue__KEY hold wrong value      \n". ### error
                                       "# ->bin value cannot be translated to hex value          \n". ### error
                                       "#                                                        \n". ### error
                                       "# CfgSet   :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                       "# register :".$monName_s."                               \n". ### error
                                       "# binvalue :".$binVal_s."                                \n". ### error
                                       "#                                                        \n"  ### error
                                      );

                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                # try to merge to existing register monitoring value with the new register monitoring value
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

                my $database_value = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{MONVAL};
                my $database_mask  = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{MONMSK};
                my $overlapmask    = $mask & $database_mask;

                if ( ($overlapmask & $value ) != ($overlapmask & $database_value) )
                {
                    conf_process::Exit(   "# ERROR rba_IoExtFscSrv-Registers :  ERROR during register merge                                               \n".
                                          "#                                                                                                              \n".
                                          "# Bit conflict when trying to merge the contents for register >".$monName_s."<                                 \n".
                                          "# database value >".sprintf("0x%04X",$database_value)."< database mask >".sprintf("0x%04X",$database_mask)."<  \n".
                                          "# current  value >".sprintf("0x%04X",$value).         "< database mask >".sprintf("0x%04X",$mask).         "<  \n".
                                          "#                                                                                                              \n".
                                          "# CfgSet   :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."                                                           \n".
                                          "#                                                                                                              \n".
                                          "# current element:                                                                                             \n".
                                          "#  NAME   :". $monName_s."                                                                                     \n".
                                          "#  VALUE  :". sprintf("0x%04X",$value)."  (<-".$monVal_s."                                                     \n".
                                          "#  MASK   :". sprintf("0x%04X",$mask)."                                                                        \n".
                                          "#  DESC   :". $monDesc_s."                                                                                     \n".
                                          "#  STATUS :". $monState_s."                                                                                    \n".
                                          "#                                                                                                              \n".
                                          "# database element:                                                                                            \n".
                                          "#  NAME   :". $monName_s."                                                                                     \n".
                                          "#  ADDRESS:".                   $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{ADDRESS}."  \n".
                                          "#  VALUE  :". sprintf("0x%04X", $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{MONVAL} )." \n".
                                          "#  MASK   :". sprintf("0x%04X", $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{MONMSK}  )."\n".
                                          "#  STATUS :".                   $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{MONSTATUS}."\n".
                                          "#  DESC   :".                   $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{MONDESC}."  \n".
                                          "#                                                                                                              \n"
                                      );
                }

                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                # store the new values of the register
                # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{MONVAL}   &= ~$mask;
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{MONVAL}   |= ( $value & $mask);
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{MONMSK}   |= $mask;
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{MONSTATUS} = "MERGED";
                if ( $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{MONDESC} !~ m/\Q$monDesc_s\E/ )   # special because of []
                {
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$monName_s}{MONDESC} .= $monDesc_s;
                }

            } # foreach my $element_s ( @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{REGMON_a}} )
        }

        #-------------------------------------------------------------------------------------------
        # increment the nbr of the configuration set
        #-------------------------------------------------------------------------------------------
        $CfgIdx_s++;
    } # foreach my $currentCfg_ph (sort { $a->{rba_IoExtFscSrv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscSrv_ConfigSet__KEY}{content} } @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}})

    #-----------------------------------------------------------------------------------------------------------------#
    #                                                                                                                 #
    #     X   X M   M L            FFFFF  III L     EEEEE                                                             #
    #     X   X MM MM L            F       I  L     E                                                                 #
    #      X X  M M M L            F       I  L     E                                                                 #
    #       X   M   M L      ===   FFFF    I  L     EEEE                                                              #
    #      X X  M   M L            F       I  L     E                                                                 #
    #     X   X M   M L            F       I  L     E                                                                 #
    #     X   X M   M LLLLL        F      III LLLLL EEEEE                                                             #
    #                                                                                                                 #
    #-----------------------------------------------------------------------------------------------------------------#

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    # generate xml file with the values for all registers (new file for each config set)
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        my $fileX_s = "        <REGISTERS>\n";
        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
        {
            my $devType_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};  # eg. to(eMGS625) or t1(eMGS3325)

            foreach my $regName_s( sort { $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$a}{ADDRESS} <=> $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$b}{ADDRESS} } keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}} )
            {
                $fileX_s .= "            <REG name=\"REG_dev".$dev_s."_".sprintf("0x%04X",$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{ADDRESS})."\">\n";
                $fileX_s .= "                <DESCRIPTION>".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{DESC}."</DESCRIPTION>\n";
                $fileX_s .= "                <NAME>".$regName_s."</NAME>\n";
                $fileX_s .= "                <DEVICE>".$dev_s."</DEVICE>\n";
                $fileX_s .= "                <ADDRESS>".sprintf("0x%04X",$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{ADDRESS})."</ADDRESS>\n";
                $fileX_s .= "                <ACCESS>".$Register_h{$devType_s}{Common}{$regName_s}{ACCESS}."</ACCESS>\n";
                $fileX_s .= "                <RESET_VALUE>".sprintf("0x%04X",$Register_h{$devType_s}{Common}{$regName_s}{RESETVALUE})."</RESET_VALUE> \n";
                $fileX_s .= "                <INIT_VALUE>".sprintf("0x%04X",$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{VALUE})."</INIT_VALUE>\n";
                $fileX_s .= "                <CLASSIFICATION>".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{CLASS}."</CLASSIFICATION>\n";
                $fileX_s .= "                <LIMIT_MASK>".sprintf("0x%04X",$Register_h{$devType_s}{Common}{$regName_s}{CHANGEABLE})."</LIMIT_MASK>\n";
                $fileX_s .= "                <LIMIT_MIN>"."0x0000"."</LIMIT_MIN>\n";
                $fileX_s .= "                <LIMIT_MAX>".sprintf("0x%04X",$Register_h{$devType_s}{Common}{$regName_s}{CHANGEABLE})."</LIMIT_MAX>\n";
                $fileX_s .= "            </REG>\n";
            }
        } # foreach my $dev_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}})

        # close xml tag
        $fileX_s .= "        </REGISTERS>\n";

        # save xml
        $DB_ph->{datCfg}{$CfgIdx_s}{xmlreg} = $fileX_s;

    } # foreach my $CfgIdx_s (sort keys %{$DB_ph->{datCfg}} )

    #--------------------------------------------------------------------------------------------------#
    #                                                                                                  #
    #     RRRR  EEEEE PPPP   OOO  RRRR  TTTTT                                                          #
    #     R   R E     P   P O   O R   R   T                                                            #
    #     R   R E     P   P O   O R   R   T                                                            #
    #     RRRR  EEEE  PPPP  O   O RRRR    T                                                            #
    #     R R   E     P     O   O R R     T                                                            #
    #     R  R  E     P     O   O R  R    T                                                            #
    #     R   R EEEEE P      OOO  R   R   T                                                            #
    #                                                                                                  #
    #--------------------------------------------------------------------------------------------------#
    my $fileR_s = "";

    foreach my $CfgIdx_s (sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}})
        {
            my $devType_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};  # eg. to(eMGS625) or t1(eMGS3325)

            $fileR_s .= "+--------------------------------------------------------------------------------------------------------------------------------------- \n".
                        "| Register Final Report                                                                                                                  \n".
                        "+--------------------------------------------------------------------------------------------------------------------------------------- \n".
                        "| ConfigSet   : [".$CfgIdx_s."] ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."                                                                 \n".
                        "| Device      : [".$dev_s."] Fsc_".$dev_s."                                                                                              \n".
                        "| Device Type : [".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType}."] ".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devName}."      \n".
                        "|                                                                                                                                        \n";
            my $addr_s = 0;
            my $infoCnt_s = 0; # force info line after 20 register lines for better usage of the report file
            foreach my $regName_s( sort { $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$a}{ADDRESS} <=> $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$b}{ADDRESS} } keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}} )
            {
                if (  (  ( $addr_s + 1 ) != $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{ADDRESS})
                    ||( $infoCnt_s > 20 )
                   )
                {
                    $infoCnt_s = 0;
                    # write a info line in cas of not sequence
                    $fileR_s .=  "| +-----+---+------+------+------+------+------+------+-------------------------------+------+------+-------+-------+----------+-------------------------------\n".
                                 "| | Addr|   |r-cmd |w-cmd |INIval|RESval|MONval|MONmsk| Registername                  |DEFval|CFGmsk|status |MONsta | class    | description                   \n".
                                 "| +-----+---+------+------+------+------+------+------+-------------------------------+------+------+-------+-------+----------+-------------------------------\n";
                }
                else
                {
                    $infoCnt_s++;
                }
                my $defVal_s = $Register_h{$devType_s}{Common}{$regName_s}{RESETVALUE};
                if (exists $Register_h{$devType_s}{Common}{$regName_s}{DEFAULTVALUE})
                {
                    $defVal_s = $Register_h{$devType_s}{Common}{$regName_s}{DEFAULTVALUE};
                }

                my $monVal_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MONVAL};
                if ( 0 == $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MONMSK} )
                {
                    $monVal_s = "      ";    # clear value to mark the not checked register
                }

                $fileR_s .= sprintf("| |0x%03X|%-3s|0x%04X|0x%04X|0x%04X|0x%04X|0x%04X|0x%04X|%-31s|0x%04X|0x%04X|%7s|%7s|%10s|%-8s\n",
                                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{ADDRESS},
                                    $Register_h{$devType_s}{Common}{$regName_s}{ACCESS},
                                    ($DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{ADDRESS} << 5)+0x8001,
                                    ($DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{ADDRESS} << 5)+0x0001,
                                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{VALUE},
                                    $Register_h{$devType_s}{Common}{$regName_s}{RESETVALUE},
                                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MONVAL},
                                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MONMSK},
                                    $regName_s,
                                    $defVal_s,
                                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MASK},
                                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{STATUS},
                                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MONSTATUS},
                                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{CLASS},
                                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{DESC}
#                                   $DB_ph->{$CfgIdx_s}{$dev_s}{RegMerged}{$regName_s}{MONDESC},
                                   );
                $addr_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{ADDRESS};
            }
            $fileR_s .= "| +-----+---+------+------+------+------+------+------+-------------------------------+------+------+-------+-------+----------+-------------------------------\n".
                        "+--------------------------------------------------------------------------------------------------------------------------------------------------------------\n\n";
        } # foreach my $dev_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}})
    } # foreach my $CfgIdx_s (sort keys %{$DB_ph->{datCfg}} )

    #---------------------------------------------------------------------------------------------------------#
    #                                                                                                         #
    #     PPPP  BBBB   CCC  FFFFF  GGG         CCC          /   PPPP  BBBB   CCC  FFFFF  GGG        H   H     #
    #     P   P B   B C   C F     G           C   C        /    P   P B   B C   C F     G           H   H     #
    #     P   P B   B C     F     G           C           /     P   P B   B C     F     G           H   H     #
    #     PPPP  BBBB  C     FFFF  G  GG       C          /      PPPP  BBBB  C     FFFF  G  GG       HHHHH     #
    #     P     B   B C     F     G   G       C         /       P     B   B C     F     G   G       H   H     #
    #     P     B   B C   C F     G   G       C   C    /        P     B   B C   C F     G   G       H   H     #
    #     R     BBBB   CCC  F      GGGG   #    CCC    /         R     BBBB   CCC  F      GGGG   #   H   H     #
    #                                                                                                         #
    #---------------------------------------------------------------------------------------------------------#
    my $fileC_s  = "";
    my $fileH_s  = "";

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    # first of all generate register offsets for all used device types out of the %Register_h
    foreach my $devType_s ( sort keys %{$DB_ph->{alldevType}} )
    {
        $fileH_s .= "/*---------------------------------------------------------------------------------*/ \n".
                    "/* Register offsets for the used device type ".$devType_s."                             */ \n".
                    "/*---------------------------------------------------------------------------------*/ \n";
        foreach my $regName_s ( sort {    $Register_h{$devType_s}{Common}{$a}{ADDRESS}
                                      <=> $Register_h{$devType_s}{Common}{$b}{ADDRESS}
                                     }
                                keys %{$Register_h{$devType_s}{Common}}
                              )
        {
            # e.g. #define RBA_IOEXTFSCSRV_T0_REGADDR_BIST_interface                    0x01DC
            $fileH_s  .= sprintf("#define RBA_IOEXTFSCSRV_%s_REGADDR_%-32s  0x%3Xu\n",
                                  $devType_s,
                                  uc $regName_s,
                                  $Register_h{$devType_s}{Common}{$regName_s}{ADDRESS}
                                );
        }
    }
    $fileH_s  .= "\n";

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    # generate the variables and values for the register monitoring
    if ( $DB_ph->{rules}{RegMon} eq "enable" )
    {
        foreach my $CfgIdx_s (sort keys %{$DB_ph->{datCfg}} )
        {
            my $numRegmon_s = 0;
            $fileC_s .= "                                                                                                                          \n".
                        "/*---------------------------------------------------------------------------------*/                                     \n".
                        "/* Register Monitoring                                                             */                                     \n".
                        "/*    ConfigSet         = [".$CfgIdx_s."] ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." */                                     \n".
                        "/*    Number of devices = ".( $DB_ph->{datCfg}{$CfgIdx_s}{maxDev} + 1 )."          */                                     \n".
                        "/*---------------------------------------------------------------------------------*/                                     \n".
                        "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                       \n".
                        "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                                     \n".
                        "const rba_IoExtFscSrv_RegMonC_tst  rba_IoExtFscSrv_P".$CfgIdx_s."_RegMon_cast[RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_REGMON]= \n".
                        "{                                                                                                                         \n";
            foreach my $dev_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}})
            {
                foreach my $regName_s( sort { $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$a}{ADDRESS} <=> $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$b}{ADDRESS} } keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}} )
                {
                    #monitor only register which has min 1 bit to monitor
                    if ($DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MONMSK} != 0 )
                    {
                        my $mask_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{MONMSK};
                        $fileC_s .= sprintf("    { %s , 0x%02X, 0x%04X , 0x%04X },   /*[%3s] [0x%3X] %-35s */ \n",
                                            $dev_s,
                                            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{ADDRESS} & 0xff, # only store low byte
                                            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{VALUE} & $mask_s,  # check only relevant bits
                                            $mask_s,
                                            $numRegmon_s,
                                            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{ADDRESS},
                                            $regName_s
                                           );
                        $numRegmon_s++;
                    }
                }
            } # foreach my $dev_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}})

            $fileC_s .= "};                                                       \n";
            # remove trailing comma because of the CCecker
            $fileC_s =~ s/(.+),/$1 /s;

            $fileC_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED       \n".
                        "#include \"rba_IoExtFscSrv_MemMap.h\"                    \n";

            $fileH_s .= "#define RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_REGMON  ".$numRegmon_s."                                                            \n".
                        "                                                                                                                               \n".
                        "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                            \n".
                        "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                                          \n".
                        "extern const rba_IoExtFscSrv_RegMonC_tst  rba_IoExtFscSrv_P".$CfgIdx_s."_RegMon_cast[RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_REGMON];\n".
                        "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                                             \n".
                        "#include \"rba_IoExtFscSrv_MemMap.h\"                                                                                          \n".
                        "                                                                                                                               \n";
        } # foreach my $CfgIdx_s (sort keys %{$DB_ph->{datCfg}} )
    } # if ( $DB_ph->{rules}{RegMon} eq "enable" )

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    # generate defines which hold init values for each register for each device
    foreach my $CfgIdx_s (sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}})
        {
            $fileH_s.= "/*------------------------------------------------------------------------------*/\n".
                       "/* Register Init Values for                                                     */\n".
                       "/* Config Set  [P".$CfgIdx_s."][".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."]       */\n".
                       "/* Device      [D".$dev_s."]                                                    */\n".
                       "/* Device Type [".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType}."]       */\n".
                       "/*------------------------------------------------------------------------------*/\n";
            foreach my $regName_s( sort { $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$a}{ADDRESS} <=> $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$b}{ADDRESS} } keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}} )
            {
                $fileH_s.= sprintf("#define  RBA_IOEXTFSCSRV_REGINI_%s_%s_%-36s  0x%04Xu\n",
                                   "P".$CfgIdx_s,
                                   "D".$dev_s,
                                   uc($regName_s),
                                   $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegMerged}{$regName_s}{VALUE},
                                  );
            }
            $fileH_s.= "\n";
        } # foreach my $dev_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}})
    } # foreach my $CfgIdx_s (sort keys %{$DB_ph->{datCfg}} )

    return($fileC_s, $fileH_s, $fileR_s);
}
#---------------------------------------------------------------------------------------------------
# end sub eval_register
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
#
# hex2bin   (required by all of the FSC modules)
#
# Generates a string of binary code from a value and a bitmask
# The mask defines which bits shall be "care" whereas "dont care" bits will be marked as "X"
# E.g. hex2bin(0xCAFE, 0x00FF) will return "XXXXXXXX11111110"
#
# \param   [0]  value (hex or dec or whatever)
# \param   [1]  bitmask
#
# \return  string with binary code
# \retval  string with binary code
#
#---------------------------------------------------------------------------------------------------
sub hex2bin
{
    my $hexvalue_s = $_[0];
    my $hexmask_s  = $_[1];
    #-----------------------------------------------------------------------------------------------
    my $bitmask_s = 0x00008000;
    my $result_s = "";
    #-----------------------------------------------------------------------------------------------
    for (my $i = 0; $i < 16; $i++)
    {
        if ( $hexmask_s & $bitmask_s )
        {
            if   ( $hexvalue_s & $bitmask_s ) { $result_s .= '1';}
            else                              { $result_s .= '0';}
        }
        else
        {
            $result_s .= 'X';
        }
        $bitmask_s >>= 1;
    }
    return( $result_s );
}

#---------------------------------------------------------------------------------------------------
#
# bin2hexvalue
#
# Generates a value from a binary string
# The binary string must be 16 bits long and may contain "0", "1" or "X" (for "dont care")
# "Dont care" bits will be interpreted as "0"
# E.g. bin2hexvalue("XXXXXXXX11111110") will return 0x00FE
#
# \param   [0]  string with binary code
# \param   [1]  additional info to be display in case of error
#
# \return  value from string
# \retval  value from string
#
#---------------------------------------------------------------------------------------------------
sub bin2hexvalue
{
    my $binstring_s = $_[0];
    my $errortext_s = $_[1];
    # ----------------------------------------------------------------------------------------------
    my @binarray_a  = split //,$binstring_s;
    # ----------------------------------------------------------------------------------------------
    if (scalar(@binarray_a) != 16)
    {
        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm - bin2hexvalue)                    \n". ### error
                           "#                                                                        \n". ### error
                           "# Format error in binary expression                                      \n". ### error
                           "# A binary expression must contain exactly 16 characters of 0, 1 or X    \n". ### error
                           "# Example: >XXXX1010XXXX0001<                                            \n". ### error
                           "#                                                                        \n". ### error
                           "# Wrong: >".$binstring_s."< --> ".scalar(@binarray_a)." characters       \n". ### error
                           "#                                                                        \n". ### error
                           "# ErrorDetails:                                                          \n". ### error
                           $errortext_s                                                                   ### error
                          );                                                                              ### error
    }
    # ----------------------------------------------------------------------------------------------
    my $bitmask_s = 0x00008000;
    my $result_s = 0;
    for (my $i = 0; $i < 16; $i++)
    {
        if    (  $binarray_a[$i] eq '1'    )  { $result_s |= $bitmask_s; }
        elsif (  $binarray_a[$i] eq '0'    )  {                          }    # nothing to do
        elsif ( ($binarray_a[$i] eq 'X') ||
                ($binarray_a[$i] eq 'x')   )  {                          }    # nothing to do
        else
        {
            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm - bin2hexvalue)                    \n". ### error
                               "#                                                                        \n". ### error
                               "# Format error in binary expression                                      \n". ### error
                               "# A binary expression must contain exactly 16 characters of 0, 1 or X    \n". ### error
                               "# Example: >XXXX1010XXXX0001<                                            \n". ### error
                               "#                                                                        \n". ### error
                               "# Wrong: >".$binstring_s."< --> wrong characters                         \n". ### error
                               "#                                                                        \n". ### error
                               "# ErrorDetails:                                                          \n". ### error
                               $errortext_s                                                                   ### error
                              );                                                                              ### error
        }
        $bitmask_s >>= 1;
    }
    return( $result_s );
}

#---------------------------------------------------------------------------------------------------
#
# bin2hexmask
#
# Generates a mask value from a binary string
# The binary string must be 16 bits long and may contain "0", "1" or "X" (for "dont care") or I (for Init value)
# "Dont care" bits ("X") will be interpreted as "0"
# "Care" bit ( all other character ) will be interpreted as "1"
# E.g. bin2hexvalue("XXXX0001XXXX001I") will return 0x0F0F
#
# \param   [0]  string with binary code
# \param   [1]  additional info to be display in case of error
#
# \return  value from string
# \retval  value from string
#
#---------------------------------------------------------------------------------------------------
sub bin2hexmask
{
    my $binstring_s = $_[0];
    my $errortext_s = $_[1];
    # ----------------------------------------------------------------------------------------------
    my @binarray_a  = split //,uc $binstring_s;
    # ----------------------------------------------------------------------------------------------
    if (scalar(@binarray_a) != 16)
    {
        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm - bin2hexmask)                     \n". ### error
                           "#    Format error in binary expression >".$binstring_s."<                \n". ### error
                           "#    A binary expression must contain exactly 16 characters of 0, 1 or X \n". ### error
                           "#                                                                        \n". ### error
                           "#    But this config hold ".scalar(@binarray_a)." characters             \n". ### error
                           "#                                                                        \n". ### error
                           "#    Example: >XXXX1010XXXX0001<                                         \n". ### error
                           $errortext_s                                                                   ### error
                          );                                                                              ### error
    }
    # ----------------------------------------------------------------------------------------------
    my $bitmask_s = 0x00008000;
    my $result_s = 0;
    for (my $i = 0; $i < 16; $i++)
    {
        if    (  $binarray_a[$i] ne 'X'     ) { $result_s |= $bitmask_s; }
        $bitmask_s >>= 1;
    }
    return( $result_s );
}

#---------------------------------------------------------------------------------------------------
#
# bini2bin
#
# Substitute the placeholder i with the bit value of rgister (0,1,x)
# E.g. bin2hexvalue("XXXXXXXXXXXX1II0",2,) will return "XXXXXXXXXXXX1010",
#
# \param   [0]  string with binary code
# \param   [1]  additional info to be display in case of error
#
# \return  string with binary code
# \retval  string with binary code
#
#---------------------------------------------------------------------------------------------------
sub bini2bin
{
    my $binstring_s = $_[0];
    my $regval_s    = $_[1];
    my $errortext_s = $_[2];

    # ----------------------------------------------------------------------------------------------
    my @binarray_a  = split //,uc $binstring_s;
    # ----------------------------------------------------------------------------------------------
    if (scalar(@binarray_a) != 16)
    {
        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm - bini2bin)                        \n". ### error
                           "#                                                                        \n". ### error
                           "# Format error in binary expression                                      \n". ### error
                           "# A binary expression must contain exactly 16 characters of 0, 1, X  or I\n". ### error
                           "# Example: >XXXXXXXXXXXX1II0<                                            \n". ### error
                           "#                                                                        \n". ### error
                           "# Wrong: >".$binstring_s."< --> ".scalar(@binarray_a)." characters       \n". ### error
                           "#                                                                        \n". ### error
                           "# ErrorDetails:                                                          \n". ### error
                           $errortext_s                                                                   ### error
                          );                                                                              ### error
    }
    # ----------------------------------------------------------------------------------------------
    my $bitmask_s = 0x00008000;
    my $result_s = "";
    for (my $i = 0; $i < 16; $i++)
    {
        if(  $binarray_a[$i] ne 'I' )    { $result_s .= $binarray_a[$i]; }
        else
        {
            if (  $regval_s & $bitmask_s){ $result_s .= "1"; }
            else                         { $result_s .= "0"; }
        }
        $bitmask_s >>= 1;
    }
    return( $result_s );
}

#---------------------------------------------------------------------------------------------------
#
# GetRegAddr
#
# return addrss of a register
#
#
# \param   [0]  device type
# \param   [1]  register name
#
# \return  register address
# \retval  register address
#
#---------------------------------------------------------------------------------------------------
sub GetRegAddr
{
    my $type_s = $_[0];
    my $name_s = $_[1];
    #-----------------------------------------------------------------------------------------------
    if ( ! ( exists  $Register_h{$type_s}{Common}{$name_s} ) )
    {
        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm - GetRegAddr)               \n". ### error
                           "#    unknown register name for adress evaluation                  \n". ### error
                           "#    wrong  >".$name_s."<                                         \n"  ### error
                          );                                                                       ### error
    }
    #-----------------------------------------------------------------------------------------------
    return( $Register_h{$type_s}{Common}{$name_s}{ADDRESS} );
}

#---------------------------------------------------------------------------------------------------
#
# GetRegDefault
#
# return default value of a register
#
#
# \param   [0]  device type
# \param   [1]  register name
#
# \return  register address
# \retval  register address
#
#---------------------------------------------------------------------------------------------------
sub GetRegDefault
{
    my $type_s = $_[0];
    my $name_s = $_[1];
    my $retval_s;

    #-----------------------------------------------------------------------------------------------
    if ( ! ( exists  $Register_h{$type_s}{Common}{$name_s} ) )
    {
        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Registers.pm - GetRegDefault)               \n". ### error
                           "#    unknown register name for adress evaluation                  \n". ### error
                           "#    wrong  >".$name_s."< devicetype ".$type_s."                  \n"  ### error
                          );                                                                       ### error
    }
    $retval_s = $Register_h{$type_s}{Common}{$name_s}{RESETVALUE};

    if ( exists $Register_h{$type_s}{Common}{$name_s}{DEFAULTVALUE} )
    {
        $retval_s = $Register_h{$type_s}{Common}{$name_s}{DEFAULTVALUE};
    }

    #-----------------------------------------------------------------------------------------------
    return( $retval_s );
}

#---------------------------------------------------------------------------------------------------
#
# GetUcodeRegDefines
#
# subroutine to generate #defines for microcode which are always needed but device type dependent
#
# \param   [0]  device type
#
# \retval  string which hold all #defines for the microcode
#
#---------------------------------------------------------------------------------------------------
sub GetUcodeRegDefines
{
    my $devType_s = $_[0];
    my $ucode_s   = "";

    # loop over all registers of the given device type ( sorted by register address)
    foreach my $regName_s ( sort {    $Register_h{$devType_s}{Common}{$a}{ADDRESS}
                                  <=> $Register_h{$devType_s}{Common}{$b}{ADDRESS}
                                 }
                           keys %{$Register_h{$devType_s}{Common}} )
    {
        # check if register hold defines
        if ( exists ($Register_h{$devType_s}{Common}{$regName_s}{UCODEF}) )
        {
            $ucode_s .= sprintf("* defines for register [%03Xh] %s\n", $Register_h{$devType_s}{Common}{$regName_s}{ADDRESS} , $regName_s);

            #loop over all defines of this register (sorted by value of bitmask)
            foreach my $define_s ( sort {    $Register_h{$devType_s}{Common}{$regName_s}{UCODEF}{$a}
                                         <=> $Register_h{$devType_s}{Common}{$regName_s}{UCODEF}{$b} }
                                   keys %{$Register_h{$devType_s}{Common}{$regName_s}{UCODEF}} )
            {
                $ucode_s .= sprintf("#define    RBA_IOEXTFSCSRV_%-35s%02Xh;\n", $define_s."_ADDR"   ,  0xFF &  $Register_h{$devType_s}{Common}{$regName_s}{ADDRESS}                );
                $ucode_s .= sprintf("#define    RBA_IOEXTFSCSRV_%-35s%02Xh;\n", $define_s."_LO_MSK" ,  0xFF &  $Register_h{$devType_s}{Common}{$regName_s}{UCODEF}{$define_s}     );
                $ucode_s .= sprintf("#define    RBA_IOEXTFSCSRV_%-35s%02Xh;\n", $define_s."_HI_MSK" ,  0xFF & ($Register_h{$devType_s}{Common}{$regName_s}{UCODEF}{$define_s}>>8) );
            }
            $ucode_s .= "\n";
        }
    }

    return( $ucode_s );
}
