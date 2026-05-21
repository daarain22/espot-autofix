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
#   sub eval_code - main entry called by rba_IoExtFscSrv_EcucProc.pm
#
####################################################################################################
package rba_IoExtFscSrv_Microcode;
require Exporter;

use strict;
use Data::Dumper;
#---------------------------------------------------------------------------------------------------
#
# eval_Code - collect the code parts over all code container
#
#                 rba_IoExtFscSrv_Code
#                 rba_IoExtFscSrv_CodeDesc
#                 rba_IoExtFscSrv_CodeEntry
#                 rba_IoExtFscSrv_CodeString
#                 (rba_IoExtFscSrv_CodeFile)
#                 rba_IoExtFscSrv_CodeTriggerEvent
#
#           first collect all the config data over all sequencer
#           second check and generate out of the internal DB
#
# \param   [0] [in]     $ECUC_ph     - address of config hash
#          [1] [in/out] $DB_ph       - address of internal database
#
#---------------------------------------------------------------------------------------------------
sub eval_Code
{
    my ($ECUC_ph, $DB_ph) = @_;
    my $fileH_s = "";
    my $fileC_s = "";
    my $fileR_s = "eval_Code\n";
    my $smartR_s = "";
    my $sourceR_s = "";
    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    my %Func_h =
    (
        ucodeTypes =>
        {
            LEADIN => "LEADIN",
            DIAG   => "INT",
            ERROR  => "INT",
            SW     => "INT",
            MAIN   => "MAIN",
            LIB    => "LIB",
        },
        # -----------------------------------------------------------------------------------------------------------------------------
        # Device eMGS625
        #
        #  device hold 2 channels each with 2 sequencer
        #
        T0 =>
        {
            #--------------------------------------------------------+------------------------------------------+---------------+----------------+
            # gug-string                                             | Register                                 | value / Shift | mask           |
            #-T0-----------------------------------------------------+------------------------------------------+---------------+----------------+
            rba_IoExtFscSrv_CodeTriggerEvent_SW_rising_C1S0       => { Reg => "sw_interrupt_routine_addr_ch1"   , Val =>  0x1000, Msk =>  0x1000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_falling_C1S0      => { Reg => "sw_interrupt_routine_addr_ch1"   , Val =>  0x2000, Msk =>  0x2000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_rising_C1S1       => { Reg => "sw_interrupt_routine_addr_ch1"   , Val =>  0x4000, Msk =>  0x4000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_falling_C1S1      => { Reg => "sw_interrupt_routine_addr_ch1"   , Val =>  0x8000, Msk =>  0x8000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_rising_C2S0       => { Reg => "sw_interrupt_routine_addr_ch2"   , Val =>  0x1000, Msk =>  0x1000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_falling_C2S0      => { Reg => "sw_interrupt_routine_addr_ch2"   , Val =>  0x2000, Msk =>  0x2000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_rising_C2S1       => { Reg => "sw_interrupt_routine_addr_ch2"   , Val =>  0x4000, Msk =>  0x4000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_falling_C2S1      => { Reg => "sw_interrupt_routine_addr_ch2"   , Val =>  0x8000, Msk =>  0x8000 },
            #-T0-----------------------------------------------------+------------------------------------------+---------------+----------------+
            rba_IoExtFscSrv_CodeEntry_MAIN_C1S0                   => { Reg => "seq0_entry_point_ch1"            , Val => 0      , Msk =>  0x03FF },
            rba_IoExtFscSrv_CodeEntry_MAIN_C1S1                   => { Reg => "seq1_entry_point_ch1"            , Val => 0      , Msk =>  0x03FF },
            rba_IoExtFscSrv_CodeEntry_DIAG_C1S0                   => { Reg => "diag_routine_addr_ch1"           , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_DIAG_C1S1                   => { Reg => "diag_routine_addr_ch1"           , Val => 6      , Msk =>  0x0FC0 },
            rba_IoExtFscSrv_CodeEntry_ERROR_C1S0                  => { Reg => "driver_disable_routine_addr_ch1" , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_ERROR_C1S1                  => { Reg => "driver_disable_routine_addr_ch1" , Val => 6      , Msk =>  0x0FC0 },
            rba_IoExtFscSrv_CodeEntry_SW_C1S0                     => { Reg => "sw_interrupt_routine_addr_ch1"   , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_SW_C1S1                     => { Reg => "sw_interrupt_routine_addr_ch1"   , Val => 6      , Msk =>  0x0FC0 },

            rba_IoExtFscSrv_CodeEntry_MAIN_C2S0                   => { Reg => "seq0_entry_point_ch2"            , Val => 0      , Msk =>  0x03FF },
            rba_IoExtFscSrv_CodeEntry_MAIN_C2S1                   => { Reg => "seq1_entry_point_ch2"            , Val => 0      , Msk =>  0x03FF },
            rba_IoExtFscSrv_CodeEntry_DIAG_C2S0                   => { Reg => "diag_routine_addr_ch2"           , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_DIAG_C2S1                   => { Reg => "diag_routine_addr_ch2"           , Val => 6      , Msk =>  0x0FC0 },
            rba_IoExtFscSrv_CodeEntry_ERROR_C2S0                  => { Reg => "driver_disable_routine_addr_ch2" , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_ERROR_C2S1                  => { Reg => "driver_disable_routine_addr_ch2" , Val => 6      , Msk =>  0x0FC0 },
            rba_IoExtFscSrv_CodeEntry_SW_C2S0                     => { Reg => "sw_interrupt_routine_addr_ch2"   , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_SW_C2S1                     => { Reg => "sw_interrupt_routine_addr_ch2"   , Val => 6      , Msk =>  0x0FC0 },
            #-T0-----------------------------------------------------+------------------------------------------+---------------+----------------+
            rba_IoExtFscSrv_CodeEnable_C1S0                       => { Reg => "flash_enable_ch1"                , Val => 0x001A , Msk =>  0x005A },
            rba_IoExtFscSrv_CodeEnable_C1S1                       => { Reg => "flash_enable_ch1"                , Val => 0x001A , Msk =>  0x005A },
            rba_IoExtFscSrv_CodeEnable_C2S0                       => { Reg => "flash_enable_ch2"                , Val => 0x001A , Msk =>  0x005A },
            rba_IoExtFscSrv_CodeEnable_C2S1                       => { Reg => "flash_enable_ch2"                , Val => 0x001A , Msk =>  0x005A },
            #-T0-----------------------------------------------------+------------------------------------------+---------------+----------------+
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_0          => {                                            Val => "lv1"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_500        => {                                            Val => "lv2"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_1000       => {                                            Val => "lv3"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_1500       => {                                            Val => "lv4"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_2000       => {                                            Val => "lv5"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_2500       => {                                            Val => "lv6"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_3000       => {                                            Val => "lv7"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_3500       => {                                            Val => "lv8"                   },
            #- T0- - - - - - - - - - - - - - - - - - - - - - - - - - +- - - - - - - - - - - - - - - - - - - - - +- - - - - - - -+- - - - - - - - +
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq0_vsense1  => {                                            Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq0_vsense2  => {                                            Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq0_vsense3  => {                                            Val => "ssoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq0_vsense4  => {                                            Val => "osoc"                  },

            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq1_vsense1  => {                                            Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq1_vsense2  => {                                            Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq1_vsense3  => {                                            Val => "osoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq1_vsense4  => {                                            Val => "ssoc"                  },

            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq0_vsense1  => {                                            Val => "ssoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq0_vsense2  => {                                            Val => "osoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq0_vsense3  => {                                            Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq0_vsense4  => {                                            Val => "ossc"                  },

            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq1_vsense1  => {                                            Val => "osoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq1_vsense2  => {                                            Val => "ssoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq1_vsense3  => {                                            Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq1_vsense4  => {                                            Val => "sssc"                  },
            #- T0- - - - - - - - - - - - - - - - - - - - - - - - - - +- - - - - - - - - - - - - - - - - - - - - +- - - - - - - -+- - - - - - - - +
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq0_vsense1  => {                                            Val => "dac_sssc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq0_vsense2  => {                                            Val => "dac_ossc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq0_vsense3  => {                                            Val => "dac_ssoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq0_vsense4  => {                                            Val => "dac_osoc"              },

            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq1_vsense1  => {                                            Val => "dac_ossc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq1_vsense2  => {                                            Val => "dac_sssc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq1_vsense3  => {                                            Val => "dac_osoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq1_vsense4  => {                                            Val => "dac_ssoc"              },

            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq0_vsense1  => {                                            Val => "dac_ssoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq0_vsense2  => {                                            Val => "dac_osoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq0_vsense3  => {                                            Val => "dac_sssc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq0_vsense4  => {                                            Val => "dac_ossc"              },

            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq1_vsense1  => {                                            Val => "dac_osoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq1_vsense2  => {                                            Val => "dac_ssoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq1_vsense3  => {                                            Val => "dac_ossc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq1_vsense4  => {                                            Val => "dac_sssc"              },
            #- T0- - - - - - - - - - - - - - - - - - - - - - - - - - +- - - - - - - - - - - - - - - - - - - - - +- - - - - - - -+- - - - - - - - +
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag0_high        => {                                            Val => "f0"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag0_low         => {                                            Val => "_f0"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag1_high        => {                                            Val => "f1"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag1_low         => {                                            Val => "_f1"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag2_high        => {                                            Val => "f2"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag2_low         => {                                            Val => "_f2"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag3_high        => {                                            Val => "f3"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag3_low         => {                                            Val => "_f3"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag4_high        => {                                            Val => "f4"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag4_low         => {                                            Val => "_f4"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag5_high        => {                                            Val => "f5"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag5_low         => {                                            Val => "_f5"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag6_high        => {                                            Val => "f6"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag6_low         => {                                            Val => "_f6"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag7_high        => {                                            Val => "f7"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag7_low         => {                                            Val => "_f7"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag8_high        => {                                            Val => "f8"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag8_low         => {                                            Val => "_f8"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag9_high        => {                                            Val => "f9"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag9_low         => {                                            Val => "_f9"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag10_high       => {                                            Val => "f10"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag10_low        => {                                            Val => "_f10"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag11_high       => {                                            Val => "f11"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag11_low        => {                                            Val => "_f11"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag12_high       => {                                            Val => "f12"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag12_low        => {                                            Val => "_f12"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag13_high       => {                                            Val => "f13"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag13_low        => {                                            Val => "_f13"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag14_high       => {                                            Val => "f14"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag14_low        => {                                            Val => "_f14"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag15_high       => {                                            Val => "f15"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag15_low        => {                                            Val => "_f15"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_count1            => {                                            Val => "tc1"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_count2            => {                                            Val => "tc2"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_count3            => {                                            Val => "tc3"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_count4            => {                                            Val => "tc4"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_start_high        => {                                            Val => "start"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_start_low         => {                                            Val => "_start"                },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds1_high      => {                                            Val => "sc1v"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds1_low       => {                                            Val => "_sc1v"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_src1_low       => {                                            Val => "_sc1s"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds2_high      => {                                            Val => "sc2v"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds2_low       => {                                            Val => "_sc2v"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_src2_low       => {                                            Val => "_sc2s"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds3_high      => {                                            Val => "sc3v"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds3_low       => {                                            Val => "_sc3v"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_src3_low       => {                                            Val => "_sc3s"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds4_high      => {                                            Val => "sc4v"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds4_low       => {                                            Val => "_sc4v"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_src4_low       => {                                            Val => "_sc4s"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_boost_high        => {                                            Val => "vb"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_boost_low         => {                                            Val => "_vb"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac1_high         => {                                            Val => "cur1"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac1_low          => {                                            Val => "_cur1"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac2_high         => {                                            Val => "cur2"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac2_low          => {                                            Val => "_cur2"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac3_high         => {                                            Val => "cur3"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac3_low          => {                                            Val => "_cur3"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac4_high         => {                                            Val => "cur4l"                 }, ## use 4l
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac4_low          => {                                            Val => "_cur4l"                }, ## use 4l
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac4l_high        => {                                            Val => "cur4l"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac4l_low         => {                                            Val => "_cur4l"                },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac4h_high        => {                                            Val => "cur4l"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac4h_low         => {                                            Val => "_cur4l"                },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac4n_high        => {                                            Val => "cur4l"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac4n_low         => {                                            Val => "_cur4l"                },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dacown_high       => {                                            Val => "ocur"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dacown_low        => {                                            Val => "_ocur"                 },
            #- T0- - - - - - - - - - - - - - - - - - - - - - - - - - +- - - - - - - - - - - - - - - - - - - - - +- - - - - - - -+- - - - - - - - +
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq0_ch1seq0 => {                                         Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq0_ch1seq1 => {                                         Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq0_ch2seq0 => {                                         Val => "ssoc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq0_ch2seq1 => {                                         Val => "osoc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq1_ch1seq0 => {                                         Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq1_ch1seq1 => {                                         Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq1_ch2seq0 => {                                         Val => "osoc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq1_ch2seq1 => {                                         Val => "ssoc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq0_ch1seq0 => {                                         Val => "ssoc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq0_ch1seq1 => {                                         Val => "osoc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq0_ch2seq0 => {                                         Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq0_ch2seq1 => {                                         Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq1_ch1seq0 => {                                         Val => "osoc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq1_ch1seq1 => {                                         Val => "ssoc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq1_ch2seq0 => {                                         Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq1_ch2seq1 => {                                         Val => "sssc"                  },
            #- T0- - - - - - - - - - - - - - - - - - - - - - - - - - +- - - - - - - - - - - - - - - - - - - - - +- - - - - - - -+- - - - - - - - +

        },
        # --------------------------------------------------------------------------------------------------------------------------------------
        # Device eMGS3325
        #
        #  device hold 3 channels each with 2 sequencer
        #
        T1 =>
        {
            #--------------------------------------------------------+------------------------------------------+---------------+----------------+
            # gug-string                                             | Register                                 | value / Shift | mask           |
            #--T1----------------------------------------------------+------------------------------------------+---------------+----------------+
            rba_IoExtFscSrv_CodeTriggerEvent_SW_rising_C1S0       => { Reg => "sw_interrupt_routine_addr_ch1"   , Val =>  0x1000, Msk =>  0x1000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_falling_C1S0      => { Reg => "sw_interrupt_routine_addr_ch1"   , Val =>  0x2000, Msk =>  0x2000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_rising_C1S1       => { Reg => "sw_interrupt_routine_addr_ch1"   , Val =>  0x4000, Msk =>  0x4000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_falling_C1S1      => { Reg => "sw_interrupt_routine_addr_ch1"   , Val =>  0x8000, Msk =>  0x8000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_rising_C2S0       => { Reg => "sw_interrupt_routine_addr_ch2"   , Val =>  0x1000, Msk =>  0x1000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_falling_C2S0      => { Reg => "sw_interrupt_routine_addr_ch2"   , Val =>  0x2000, Msk =>  0x2000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_rising_C2S1       => { Reg => "sw_interrupt_routine_addr_ch2"   , Val =>  0x4000, Msk =>  0x4000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_falling_C2S1      => { Reg => "sw_interrupt_routine_addr_ch2"   , Val =>  0x8000, Msk =>  0x8000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_rising_C3S0       => { Reg => "sw_interrupt_routine_addr_ch3"   , Val =>  0x1000, Msk =>  0x1000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_falling_C3S0      => { Reg => "sw_interrupt_routine_addr_ch3"   , Val =>  0x2000, Msk =>  0x2000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_rising_C3S1       => { Reg => "sw_interrupt_routine_addr_ch3"   , Val =>  0x4000, Msk =>  0x4000 },
            rba_IoExtFscSrv_CodeTriggerEvent_SW_falling_C3S1      => { Reg => "sw_interrupt_routine_addr_ch3"   , Val =>  0x8000, Msk =>  0x8000 },
            #--T1----------------------------------------------------+------------------------------------------+---------------+----------------+
            rba_IoExtFscSrv_CodeEntry_MAIN_C1S0                   => { Reg => "seq0_entry_point_ch1"            , Val => 0      , Msk =>  0x03FF },
            rba_IoExtFscSrv_CodeEntry_MAIN_C1S1                   => { Reg => "seq1_entry_point_ch1"            , Val => 0      , Msk =>  0x03FF },
            rba_IoExtFscSrv_CodeEntry_DIAG_C1S0                   => { Reg => "diag_routine_addr_ch1"           , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_DIAG_C1S1                   => { Reg => "diag_routine_addr_ch1"           , Val => 6      , Msk =>  0x0FC0 },
            rba_IoExtFscSrv_CodeEntry_ERROR_C1S0                  => { Reg => "driver_disable_routine_addr_ch1" , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_ERROR_C1S1                  => { Reg => "driver_disable_routine_addr_ch1" , Val => 6      , Msk =>  0x0FC0 },
            rba_IoExtFscSrv_CodeEntry_SW_C1S0                     => { Reg => "sw_interrupt_routine_addr_ch1"   , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_SW_C1S1                     => { Reg => "sw_interrupt_routine_addr_ch1"   , Val => 6      , Msk =>  0x0FC0 },

            rba_IoExtFscSrv_CodeEntry_MAIN_C2S0                   => { Reg => "seq0_entry_point_ch2"            , Val => 0      , Msk =>  0x03FF },
            rba_IoExtFscSrv_CodeEntry_MAIN_C2S1                   => { Reg => "seq1_entry_point_ch2"            , Val => 0      , Msk =>  0x03FF },
            rba_IoExtFscSrv_CodeEntry_DIAG_C2S0                   => { Reg => "diag_routine_addr_ch2"           , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_DIAG_C2S1                   => { Reg => "diag_routine_addr_ch2"           , Val => 6      , Msk =>  0x0FC0 },
            rba_IoExtFscSrv_CodeEntry_ERROR_C2S0                  => { Reg => "driver_disable_routine_addr_ch2" , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_ERROR_C2S1                  => { Reg => "driver_disable_routine_addr_ch2" , Val => 6      , Msk =>  0x0FC0 },
            rba_IoExtFscSrv_CodeEntry_SW_C2S0                     => { Reg => "sw_interrupt_routine_addr_ch2"   , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_SW_C2S1                     => { Reg => "sw_interrupt_routine_addr_ch2"   , Val => 6      , Msk =>  0x0FC0 },

            rba_IoExtFscSrv_CodeEntry_MAIN_C3S0                   => { Reg => "seq0_entry_point_ch3"            , Val => 0      , Msk =>  0x03FF },
            rba_IoExtFscSrv_CodeEntry_MAIN_C3S1                   => { Reg => "seq1_entry_point_ch3"            , Val => 0      , Msk =>  0x03FF },
            rba_IoExtFscSrv_CodeEntry_DIAG_C3S0                   => { Reg => "diag_routine_addr_ch3"           , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_DIAG_C3S1                   => { Reg => "diag_routine_addr_ch3"           , Val => 6      , Msk =>  0x0FC0 },
            rba_IoExtFscSrv_CodeEntry_ERROR_C3S0                  => { Reg => "driver_disable_routine_addr_ch3" , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_ERROR_C3S1                  => { Reg => "driver_disable_routine_addr_ch3" , Val => 6      , Msk =>  0x0FC0 },
            rba_IoExtFscSrv_CodeEntry_SW_C3S0                     => { Reg => "sw_interrupt_routine_addr_ch3"   , Val => 0      , Msk =>  0x003F },
            rba_IoExtFscSrv_CodeEntry_SW_C3S1                     => { Reg => "sw_interrupt_routine_addr_ch3"   , Val => 6      , Msk =>  0x0FC0 },
            #--T1----------------------------------------------------+------------------------------------------+---------------+----------------+
            rba_IoExtFscSrv_CodeEnable_C1S0                       => { Reg => "flash_enable_ch1"                , Val => 0x001A , Msk =>  0x005A },
            rba_IoExtFscSrv_CodeEnable_C1S1                       => { Reg => "flash_enable_ch1"                , Val => 0x001A , Msk =>  0x005A },
            rba_IoExtFscSrv_CodeEnable_C2S0                       => { Reg => "flash_enable_ch2"                , Val => 0x001A , Msk =>  0x005A },
            rba_IoExtFscSrv_CodeEnable_C2S1                       => { Reg => "flash_enable_ch2"                , Val => 0x001A , Msk =>  0x005A },
            rba_IoExtFscSrv_CodeEnable_C3S0                       => { Reg => "flash_enable_ch3"                , Val => 0x001A , Msk =>  0x005A },
            rba_IoExtFscSrv_CodeEnable_C3S1                       => { Reg => "flash_enable_ch3"                , Val => 0x001A , Msk =>  0x005A },
            #--T1----------------------------------------------------+------------------------------------------+---------------+----------------+
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_0          => {                                            Val => "lv1"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_500        => {                                            Val => "lv2"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_1000       => {                                            Val => "lv3"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_1500       => {                                            Val => "lv4"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_2000       => {                                            Val => "lv5"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_2500       => {                                            Val => "lv6"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_3000       => {                                            Val => "lv7"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_3500       => {                                            Val => "lv8"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_100        => {                                            Val => "lv9"                   },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_200        => {                                            Val => "lv10"                  },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_300        => {                                            Val => "lv11"                  },
            rba_IoExtFscSrv_CodeDefine_threshold_v_gen_400        => {                                            Val => "lv12"                  },
            #- T1- - - - - - - - - - - - - - - - - - - - - - - - - - +- - - - - - - - - - - - - - - - - - - - - +- - - - - - - -+- - - - - - - - +
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq0_vsense1  => {                                            Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq0_vsense2  => {                                            Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq0_vsense3  => {                                            Val => "ssoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq0_vsense4  => {                                            Val => "osoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq0_vsense5  => {                                            Val => "ssoc"                  }, # oc dac sel seq0 = 1
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq0_vsense6  => {                                            Val => "osoc"                  }, # oc dac sel seq0 = 1

            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq1_vsense1  => {                                            Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq1_vsense2  => {                                            Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq1_vsense3  => {                                            Val => "osoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq1_vsense4  => {                                            Val => "ssoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq1_vsense5  => {                                            Val => "osoc"                  }, # oc dac sel seq1 = 1
            rba_IoExtFscSrv_CodeDefine_dactarget_ch1seq1_vsense6  => {                                            Val => "ssoc"                  }, # oc dac sel seq1 = 1

            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq0_vsense1  => {                                            Val => "ssoc"                  }, # oc dac sel seq0 = 1
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq0_vsense2  => {                                            Val => "osoc"                  }, # oc dac sel seq0 = 1
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq0_vsense3  => {                                            Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq0_vsense4  => {                                            Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq0_vsense5  => {                                            Val => "ssoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq0_vsense6  => {                                            Val => "osoc"                  },

            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq1_vsense1  => {                                            Val => "osoc"                  }, # oc dac sel seq1 = 1
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq1_vsense2  => {                                            Val => "ssoc"                  }, # oc dac sel seq1 = 1
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq1_vsense3  => {                                            Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq1_vsense4  => {                                            Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq1_vsense5  => {                                            Val => "osoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch2seq1_vsense6  => {                                            Val => "ssoc"                  },

            rba_IoExtFscSrv_CodeDefine_dactarget_ch3seq0_vsense1  => {                                            Val => "ssoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch3seq0_vsense2  => {                                            Val => "osoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch3seq0_vsense3  => {                                            Val => "ssoc"                  }, # oc dac sel seq0 = 1
            rba_IoExtFscSrv_CodeDefine_dactarget_ch3seq0_vsense4  => {                                            Val => "osoc"                  }, # oc dac sel seq0 = 1
            rba_IoExtFscSrv_CodeDefine_dactarget_ch3seq0_vsense5  => {                                            Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch3seq0_vsense6  => {                                            Val => "ossc"                  },

            rba_IoExtFscSrv_CodeDefine_dactarget_ch3seq1_vsense1  => {                                            Val => "osoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch3seq1_vsense2  => {                                            Val => "ssoc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch3seq1_vsense3  => {                                            Val => "osoc"                  }, # oc dac sel seq1 = 1
            rba_IoExtFscSrv_CodeDefine_dactarget_ch3seq1_vsense4  => {                                            Val => "ssoc"                  }, # oc dac sel seq1 = 1
            rba_IoExtFscSrv_CodeDefine_dactarget_ch3seq1_vsense5  => {                                            Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_dactarget_ch3seq1_vsense6  => {                                            Val => "sssc"                  },
            #- T1- - - - - - - - - - - - - - - - - - - - - - - - - - +- - - - - - - - - - - - - - - - - - - - - +- - - - - - - -+- - - - - - - - +
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq0_vsense1  => {                                            Val => "dac_sssc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq0_vsense2  => {                                            Val => "dac_ossc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq0_vsense3  => {                                            Val => "dac_ssoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq0_vsense4  => {                                            Val => "dac_osoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq0_vsense5  => {                                            Val => "dac_ssoc"              }, # oc dac sel seq0 = 1
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq0_vsense6  => {                                            Val => "dac_osoc"              }, # oc dac sel seq0 = 1

            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq1_vsense1  => {                                            Val => "dac_ossc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq1_vsense2  => {                                            Val => "dac_sssc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq1_vsense3  => {                                            Val => "dac_osoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq1_vsense4  => {                                            Val => "dac_ssoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq1_vsense5  => {                                            Val => "dac_osoc"              }, # oc dac sel seq1 = 1
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch1seq1_vsense6  => {                                            Val => "dac_ssoc"              }, # oc dac sel seq1 = 1

            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq0_vsense1  => {                                            Val => "dac_ssoc"              }, # oc dac sel seq0 = 1
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq0_vsense2  => {                                            Val => "dac_osoc"              }, # oc dac sel seq0 = 1
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq0_vsense3  => {                                            Val => "dac_sssc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq0_vsense4  => {                                            Val => "dac_ossc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq0_vsense5  => {                                            Val => "dac_ssoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq0_vsense6  => {                                            Val => "dac_osoc"              },

            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq1_vsense1  => {                                            Val => "dac_osoc"              }, # oc dac sel seq1 = 1
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq1_vsense2  => {                                            Val => "dac_ssoc"              }, # oc dac sel seq1 = 1
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq1_vsense3  => {                                            Val => "dac_ossc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq1_vsense4  => {                                            Val => "dac_sssc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq1_vsense5  => {                                            Val => "dac_osoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch2seq1_vsense6  => {                                            Val => "dac_ssoc"              },

            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch3seq0_vsense1  => {                                            Val => "dac_ssoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch3seq0_vsense2  => {                                            Val => "dac_osoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch3seq0_vsense3  => {                                            Val => "dac_ssoc"              }, # oc dac sel seq0 = 1
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch3seq0_vsense4  => {                                            Val => "dac_osoc"              }, # oc dac sel seq0 = 1
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch3seq0_vsense5  => {                                            Val => "dac_sssc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch3seq0_vsense6  => {                                            Val => "dac_ossc"              },

            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch3seq1_vsense1  => {                                            Val => "dac_osoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch3seq1_vsense2  => {                                            Val => "dac_ssoc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch3seq1_vsense3  => {                                            Val => "dac_osoc"              }, # oc dac sel seq1 = 1
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch3seq1_vsense4  => {                                            Val => "dac_ssoc"              }, # oc dac sel seq1 = 1
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch3seq1_vsense5  => {                                            Val => "dac_ossc"              },
            rba_IoExtFscSrv_CodeDefine_dacregsrc_ch3seq1_vsense6  => {                                            Val => "dac_sssc"              },
            #- T1- - - - - - - - - - - - - - - - - - - - - - - - - - +- - - - - - - - - - - - - - - - - - - - - +- - - - - - - -+- - - - - - - - +
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag0_high        => {                                            Val => "f0"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag0_low         => {                                            Val => "_f0"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag1_high        => {                                            Val => "f1"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag1_low         => {                                            Val => "_f1"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag2_high        => {                                            Val => "f2"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag2_low         => {                                            Val => "_f2"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag3_high        => {                                            Val => "f3"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag3_low         => {                                            Val => "_f3"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag4_high        => {                                            Val => "f4"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag4_low         => {                                            Val => "_f4"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag5_high        => {                                            Val => "f5"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag5_low         => {                                            Val => "_f5"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag6_high        => {                                            Val => "f6"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag6_low         => {                                            Val => "_f6"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag7_high        => {                                            Val => "f7"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag7_low         => {                                            Val => "_f7"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag8_high        => {                                            Val => "f8"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag8_low         => {                                            Val => "_f8"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag9_high        => {                                            Val => "f9"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag9_low         => {                                            Val => "_f9"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag10_high       => {                                            Val => "f10"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag10_low        => {                                            Val => "_f10"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag11_high       => {                                            Val => "f11"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag11_low        => {                                            Val => "_f11"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag12_high       => {                                            Val => "f12"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag12_low        => {                                            Val => "_f12"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag13_high       => {                                            Val => "f13"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag13_low        => {                                            Val => "_f13"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag14_high       => {                                            Val => "f14"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag14_low        => {                                            Val => "_f14"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag15_high       => {                                            Val => "f15"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_flag15_low        => {                                            Val => "_f15"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_count1            => {                                            Val => "tc1"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_count2            => {                                            Val => "tc2"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_count3            => {                                            Val => "tc3"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_count4            => {                                            Val => "tc4"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_start_high        => {                                            Val => "start"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_start_low         => {                                            Val => "_start"                },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds1_high      => {                                            Val => "sc1v"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds1_low       => {                                            Val => "_sc1v"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_src1_low       => {                                            Val => "_sc1s"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds2_high      => {                                            Val => "sc2v"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds2_low       => {                                            Val => "_sc2v"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_src2_low       => {                                            Val => "_sc2s"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds3_high      => {                                            Val => "sc3v"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds3_low       => {                                            Val => "_sc3v"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_src3_low       => {                                            Val => "_sc3s"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds4_high      => {                                            Val => "sc4v"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_vds4_low       => {                                            Val => "_sc4v"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_sc_src4_low       => {                                            Val => "_sc4s"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_boost_high        => {                                            Val => "vb"                    },
            rba_IoExtFscSrv_CodeDefine_jumpcond_boost_low         => {                                            Val => "_vb"                   },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac1_high         => {                                            Val => "cur1"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac1_low          => {                                            Val => "_cur1"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac2_high         => {                                            Val => "cur2"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac2_low          => {                                            Val => "_cur2"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac3_high         => {                                            Val => "cur3"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac3_low          => {                                            Val => "_cur3"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac4_high         => {                                            Val => "cur4"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac4_low          => {                                            Val => "_cur4"                 },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac5_high         => {                                            Val => "cur56l"                }, ## use 56l
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac5_low          => {                                            Val => "_cur56l"               }, ## use 56l
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac6_high         => {                                            Val => "cur56l"                }, ## use 56l
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac6_low          => {                                            Val => "_cur56l"               }, ## use 56l
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac56l_high       => {                                            Val => "cur56l"                },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac56l_low        => {                                            Val => "_cur56l"               },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac56h_high       => {                                            Val => "cur56l"                },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac56h_low        => {                                            Val => "_cur56l"               },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac56n_high       => {                                            Val => "cur56l"                },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dac56n_low        => {                                            Val => "_cur4l"                },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dacown_high       => {                                            Val => "ocur"                  },
            rba_IoExtFscSrv_CodeDefine_jumpcond_dacown_low        => {                                            Val => "_ocur"                 },
            #- T0- - - - - - - - - - - - - - - - - - - - - - - - - - +- - - - - - - - - - - - - - - - - - - - - +- - - - - - - -+- - - - - - - - +
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq0_ch1seq0 => {                                         Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq0_ch1seq1 => {                                         Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq0_ch2seq0 => {                                         Val => "ssnc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq0_ch2seq1 => {                                         Val => "osnc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq0_ch3seq0 => {                                         Val => "sspc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq0_ch3seq1 => {                                         Val => "ospc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq1_ch1seq0 => {                                         Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq1_ch1seq1 => {                                         Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq1_ch2seq0 => {                                         Val => "osnc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq1_ch2seq1 => {                                         Val => "ssnc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq1_ch3seq0 => {                                         Val => "ospc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch1seq1_ch3seq1 => {                                         Val => "sspc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq0_ch1seq0 => {                                         Val => "sspc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq0_ch1seq1 => {                                         Val => "ospc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq0_ch2seq0 => {                                         Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq0_ch2seq1 => {                                         Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq0_ch3seq0 => {                                         Val => "ssnc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq0_ch3seq1 => {                                         Val => "osnc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq1_ch1seq0 => {                                         Val => "ospc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq1_ch1seq1 => {                                         Val => "sspc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq1_ch2seq0 => {                                         Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq1_ch2seq1 => {                                         Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq1_ch3seq0 => {                                         Val => "ssnc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch2seq1_ch3seq1 => {                                         Val => "ssnc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch3seq0_ch1seq0 => {                                         Val => "ssnc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch3seq0_ch1seq1 => {                                         Val => "osnc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch3seq0_ch2seq0 => {                                         Val => "sspc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch3seq0_ch2seq1 => {                                         Val => "ospc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch3seq0_ch3seq0 => {                                         Val => "sssc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch3seq0_ch3seq1 => {                                         Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch3seq1_ch1seq0 => {                                         Val => "osnc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch3seq1_ch1seq1 => {                                         Val => "ssnc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch3seq1_ch2seq0 => {                                         Val => "ospc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch3seq1_ch2seq1 => {                                         Val => "sspc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch3seq1_ch3seq0 => {                                         Val => "ossc"                  },
            rba_IoExtFscSrv_CodeDefine_communication_ch3seq1_ch3seq1 => {                                         Val => "sssc"                  },
            #- T0- - - - - - - - - - - - - - - - - - - - - - - - - - +- - - - - - - - - - - - - - - - - - - - - +- - - - - - - -+- - - - - - - - +
        },
    );

    # ------------------------------------------------------------------------------------------
    # rba_IoExtFscSrv_Code : loop over all config sets and sequencer
    # ------------------------------------------------------------------------------------------
    my $CfgIdx_s = 0;
    foreach my $currentCfg_ph (sort { $a->{rba_IoExtFscSrv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscSrv_ConfigSet__KEY}{content} } @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}})
    {
        my $cfgName_s = $DB_ph->{datCfg}{$CfgIdx_s}{CfgName};

        #---------------------------------------------------------------------------------------
        #  collect the common leadins
        #---------------------------------------------------------------------------------------
        if ( exists  $currentCfg_ph->{rba_IoExtFscSrv_CommonLeadin} )
        {
            foreach my $currentLeadin_ph ( sort { length ($a->{content}) <=> length ($b->{content}) } @{$currentCfg_ph->{rba_IoExtFscSrv_CommonLeadin}} )
            {
                $DB_ph->{datCfg}{$CfgIdx_s}{microcode} .= $currentLeadin_ph->{content} . "\n";
            }
        }

        #---------------------------------------------------------------------------------------
        #  collect the code parts
        #---------------------------------------------------------------------------------------
        if ( exists $currentCfg_ph->{rba_IoExtFscSrv_Seq} )
        {
            foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Seq}})
            {
                my $DevChSeq_s = uc $currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content};

                if ( exists $currentSeq_ph->{rba_IoExtFscSrv_Code} )
                {
                    foreach my $currentCode_ph (sort { $a->{rba_IoExtFscSrv_Code__KEY}{content} cmp $b->{rba_IoExtFscSrv_Code__KEY}{content} } @{$currentSeq_ph->{rba_IoExtFscSrv_Code}})
                    {
                        my $gug_s;     # gug string to acces %Func_h

                        my $regName_s;
                        my $regVal_s;
                        my $regMsk_s;
                        my $regDesc_s;
                        my $regClass_s;

                        #---------------------------------------------------------------------------------------
                        #  get name of configuration source
                        #---------------------------------------------------------------------------------------
                        my $module_s = "no_info";
                        if (exists $currentCode_ph->{Module})
                        {
                            $module_s = $currentCode_ph->{Module};
                        }
                        my  $fileref_s = "no_info";
                        if (exists $currentCode_ph->{FileRef})
                        {
                             $fileref_s = $currentCode_ph->{FileRef};
                        }

                        #---------------------------------------------------------------------------------------
                        #  get the sequencer name
                        #---------------------------------------------------------------------------------------
                        my $DevChSeq_s = uc $currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content};

                        my $type_s = "";
                        my $dev_s  = 0;
                        my $ch_s   = 0;
                        my $seq_s  = 0;

                        if ($DevChSeq_s =~ m/DEV(\d+)CH(\d)SEQ(\d)/)
                        {
                            $dev_s  = $1;
                            $ch_s   = $2;
                            $seq_s  = $3;
                            $type_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};
                        }
                        elsif ($DevChSeq_s =~ m/DEV(\d+)_NONE/)
                        {
                                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Microcode.pm)  - eval_Code()       \n". ### error
                                                   "#                                                           \n". ### error
                                                   "# Problem  : XML-Tag rba_IoExtFscSrv_Seq__KEY               \n". ### error
                                                   "#            not allowed inside none specific sequencer     \n". ### error
                                                   "#            (use sequencer specific format e.g.DEV0CH1SEQ0)\n".# error
                                                   "#                                                           \n". ### error
                                                   "# DevChSeq :".$DevChSeq_s."   <--error                      \n". ### error
                                                   "#                                                           \n". ### error
                                                   "# CfgSet   : [".$CfgIdx_s."] ".$cfgName_s."                 \n". ### error
                                                   "# Module   :".$module_s."                                   \n". ### error
                                                   "# File     :".$fileref_s."                                  \n". ### error
                                                   "#                                                           \n"  ### error
                                                  )  ;                                                               ### error
                        }
                        else
                        {
                                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Microcode.pm)  - eval_Code()       \n". ### error
                                                   "#                                                           \n". ### error
                                                   "# Problem  : XML-Tag rba_IoExtFscSrv_Seq__KEY               \n". ### error
                                                   "#           - wrong content                                 \n". ### error
                                                   "#            (use sequencer specific format e.g.DEV0CH1SEQ0)\n".# error
                                                   "#                                                           \n". ### error
                                                   "# DevChSeq :".$DevChSeq_s."   <--error                      \n". ### error
                                                   "#                                                           \n". ### error
                                                   "# CfgSet   : [".$CfgIdx_s."] ".$cfgName_s."                 \n". ### error
                                                   "# Module   :".$module_s."                                   \n". ### error
                                                   "# File     :".$fileref_s."                                  \n". ### error
                                                   "#                                                           \n"  ### error
                                                  )  ;                                                               ### error
                        }
                        # ------------------------------------------------------------------------------------------
                        # rba_IoExtFscSrv_Code
                        # ------------------------------------------------------------------------------------------
                        my $codetype_s = $currentCode_ph->{rba_IoExtFscSrv_Code__KEY}{content};

                        if ( ! ( exists $Func_h{ucodeTypes}{$codetype_s}) )
                        {
                            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Microcode.pm)  - eval_Code()    \n". ### error
                                               "#                                                        \n". ### error
                                               "# Problem  : XML-Tag rba_IoExtFscSrv_Code__KEY           \n". ### error
                                               "#           - wrong content                              \n". ### error
                                               "#             use LEADIN                                 \n". ### error
                                               "#                 DIAG,SW,ERROR                          \n". ### error
                                               "#                 MAIN                                   \n". ### error
                                               "#                 LIB                                    \n". ### error
                                               "#                                                        \n". ### error
                                               "# DevChSeq :".$DevChSeq_s."                              \n". ### error
                                               "# CodeType :".$codetype_s."    <--error                  \n". ### error
                                               "#                                                        \n". ### error
                                               "# CfgSet   : [".$CfgIdx_s."] ".$cfgName_s."              \n". ### error
                                               "# Module   :".$module_s."                                \n". ### error
                                               "# File     :".$fileref_s."                               \n". ### error
                                               "#                                                        \n"  ### error
                                              )  ;                                                            ### error
                        }

                        # ------------------------------------------------------------------------------------------
                        # rba_IoExtFscSrv_CodeDesc - optional
                        # ------------------------------------------------------------------------------------------
                        my $desc_s = "no_info";
                        if ( exists $currentCode_ph->{rba_IoExtFscSrv_CodeDesc})
                        {
                            $desc_s = $currentCode_ph->{rba_IoExtFscSrv_CodeDesc}{content};
                        }

                        # ------------------------------------------------------------------------------------------
                        # rba_IoExtFscSrv_CodeEntry (store only in case of real code parts not for LEADIN or LIB)
                        # ------------------------------------------------------------------------------------------
                        if (   ( exists $currentCode_ph->{rba_IoExtFscSrv_CodeEntry} )
                            && (  ("INT"  eq $Func_h{ucodeTypes}{$codetype_s})
                                ||("MAIN" eq $Func_h{ucodeTypes}{$codetype_s})
                               )
                           )
                        {
                            my $codeentry_s = $currentCode_ph->{rba_IoExtFscSrv_CodeEntry}{content};

                            # check if there was a codeentry configured for this code part before
                            if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry} )
                            {
                                if ( $codeentry_s ne $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry} )
                                {
                                    conf_process::Exit( "# ERROR (rba_IoExtFscSrv_Microcode.pm)  - eval_Code()                                       \n".### error
                                                        "#                                                                                           \n".### error
                                                        "# rba_IoExtFscSrv_CodeEntry conflict.                                                       \n".### error
                                                        "# --> different code entries for the same code part                                         \n".### error
                                                        "#                                                                                           \n".### error
                                                        "# current element:                                                                          \n".### error
                                                        "#   Code      :".$codetype_s."                                                              \n".### error
                                                        "#   DevChSeq  :".$DevChSeq_s."                                                              \n".### error
                                                        "#   Entry     :".$codeentry_s."    <-- error                                                \n".### error
                                                        "#   Module    :".$module_s."                                                                \n".### error
                                                        "#   File      :".$fileref_s."                                                               \n".### error
                                                        "#                                                                                           \n".### error
                                                        "# CfgSet      : [".$CfgIdx_s."] ".$cfgName_s."                                              \n". ### error
                                                        "#                                                                                           \n".### error
                                                        "# database element:                                                                         \n".### error
                                                        "#   Code      :".$codetype_s."                                                              \n".### error
                                                        "#   Entry     :".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry}." \n".### error
                                                        "#   Module    :".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{module}."\n".### error
                                                        "#   File      :".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{file}."  \n".### error
                                                        "#                                                                                           \n" ### error
                                                      );
                                }
                            }
                            else
                            {   # code entry new
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry} = $codeentry_s;
                            }
                        }

                        # ------------------------------------------------------------------------------------------
                        # rba_IoExtFscSrv_CodeString
                        # ------------------------------------------------------------------------------------------
                        if ( exists $currentCode_ph->{rba_IoExtFscSrv_CodeString} )
                        {
                            my $codestring_s = $currentCode_ph->{rba_IoExtFscSrv_CodeString}{content};

                            # check if the codestring was configured before
                            if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codestring} )
                            {
                                if ( $codestring_s ne $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codestring} )
                                {
                                    conf_process::Exit( "# ERROR (rba_IoExtFscSrv_Microcode.pm)  - eval_Code()                                       \n".### error
                                                        "#                                                                                           \n".### error
                                                        "# rba_IoExtFscSrv_CodeString conflict.                                                      \n".### error
                                                        "# --> different code strings for the same code part                                         \n".### error
                                                        "#                                                                                           \n".### error
                                                        "# current element:                                                                          \n".### error
                                                        "#   Code      :".$codetype_s."                                                              \n".### error
                                                        "#   DevChSeq  :".$DevChSeq_s."                                                              \n".### error
                                                        "#   Module    :".$module_s."                                                                \n".### error
                                                        "#   File      :".$fileref_s."                                                               \n".### error
                                                        "#                                                                                           \n".### error
                                                        "# CfgSet      : [".$CfgIdx_s."] ".$cfgName_s."                                              \n". ### error
                                                        "#                                                                                           \n".### error
                                                        "# database element:                                                                         \n".### error
                                                        "#   Code      :".$codetype_s."                                                              \n".### error
                                                        "#   Module    :".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{module}."\n".### error
                                                        "#   File      :".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{file}."  \n".### error
                                                        "#                                                                                           \n" ### error
                                                      );
                                }
                            }

                            # codestring valid so expand the makros her which are device dependent
                            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codestring} = expandMacro($codestring_s , $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType} );
                        }

                        #-------------------------------------------------------------------------------
                        # rba_IoExtFscSrv_CodeTriggerEvent (rising/falling)
                        #-------------------------------------------------------------------------------
                        if (exists $currentCode_ph->{rba_IoExtFscSrv_CodeTriggerEvent})
                        {
                            foreach my $currentTriggerEvent_ph (sort { $a->{content} cmp $b->{content} } @{$currentCode_ph->{rba_IoExtFscSrv_CodeTriggerEvent}})
                            {
                                # generate gug string rba_IoExtFscSrv_CodeTriggerEvent_SW_rising_C1S0
                                $gug_s = "rba_IoExtFscSrv_CodeTriggerEvent_".$codetype_s."_".$currentTriggerEvent_ph->{content}."_C".$ch_s."S".$seq_s;
                                if ( exists $Func_h{$type_s}{$gug_s} )
                                {
                                    $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
                                    $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
                                    $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
                                    $regDesc_s  = "[".$CfgIdx_s.$dev_s.$ch_s.$seq_s."][".$module_s."]";
                                    $regClass_s = "configured";

                                    push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                                                      VALUE   => $regVal_s,
                                                                                                      MASK    => $regMsk_s,
                                                                                                      STATUS  => "FILLED",
                                                                                                      DESC    => $regDesc_s,
                                                                                                      CLASS   => $regClass_s,
                                                                                                   )};
                                    $fileR_s .= sprintf("[%d%d%d%d] %-36s => %16s (%9s) %s\n", $CfgIdx_s,$dev_s,$ch_s,$seq_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);
                                }
                            }
                        }

                        #-------------------------------------------------------------------------------
                        # rba_IoExtFscSrv_CodeDefine
                        #-------------------------------------------------------------------------------
                        if (exists $currentCode_ph->{rba_IoExtFscSrv_CodeDefine})
                        {
                            foreach my $currentCodeDefine_ph (sort { $a->{rba_IoExtFscSrv_CodeDefine__KEY}{content} cmp $b->{rba_IoExtFscSrv_CodeDefine__KEY}{content} } @{$currentCode_ph->{rba_IoExtFscSrv_CodeDefine}})
                            {
                                #-------------------------------------------------------------------------------
                                # rba_IoExtFscSrv_CodeDefine__KEY
                                my $codedefinename_s   = $currentCodeDefine_ph->{rba_IoExtFscSrv_CodeDefine__KEY}{content};
                                my $codedefineaction_s = $currentCodeDefine_ph->{rba_IoExtFscSrv_CodeDefineAction}{content};
                                my $codedefinevalue_s  = $currentCodeDefine_ph->{rba_IoExtFscSrv_CodeDefineValue}{content};

                                # generate gug string rba_IoExtFscSrv_CodeDefine_threshold_v_gen_0
                                $gug_s = "rba_IoExtFscSrv_CodeDefine_".$codedefineaction_s."_".$codedefinevalue_s;
                                if ( ! ( exists $Func_h{$type_s}{$gug_s} ) )
                                {
                                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Microcode.pm)   eval_code      \n". ### error
                                                       "#                                                       \n". ### error
                                                       "# Codefine request hold wrong input                     \n". ### error
                                                       "# check content of  <rba_IoExtFscSrv_CodeDefineAction>  \n". ### error
                                                       "#               and <rba_IoExtFscSrv_CodeDefineValue>   \n". ### error
                                                       "#                                                       \n". ### error
                                                       "# Gug          :".$gug_s."                              \n". ### error
                                                       "# Dev          :".$dev_s."                              \n". ### error
                                                       "# Channel      :".$ch_s."                               \n". ### error
                                                       "# Seq          :".$seq_s."                              \n". ### error
                                                       "# Codepart     :".$codetype_s."                         \n". ### error
                                                       "#                                                       \n". ### error
                                                       "# define name  :".$codedefinename_s."                   \n". ### error
                                                       "# define action:".$codedefineaction_s."                 \n". ### error
                                                       "# define value :".$codedefinevalue_s."                  \n". ### error
                                                       "#                                                       \n". ### error
                                                       "# CfgSet       : [".$CfgIdx_s."] ".$cfgName_s."         \n". ### error
                                                       "# Module       :".$module_s."                           \n". ### error
                                                       "# File         :".$fileref_s."                          \n". ### error
                                                       "#                                                       \n"  ### error
                                                     );                                                              ### error
                                }

                                # add define request to database (based on channel - not sequencer)
                                # this will alos delete doble defines because ot he used hash
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDefine}{$codedefinename_s} = $Func_h{$type_s}{$gug_s}{Val};
                            }
                        }

                        # ------------------------------------------------------------------------------------------
                        # bring the current code to the database
                        # ------------------------------------------------------------------------------------------
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{module} = " ".$module_s;
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{file}   = " ".$fileref_s;
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{desc}   = " ".$desc_s;

                    } # foreach my $currentCode_ph (sort { $a->{rba_IoExtFscSrv_Code__KEY}{content} cmp $b->{rba_IoExtFscSrv_Code__KEY}{content} } @{$currentSeq_ph->{rba_IoExtFscSrv_Code}})
                } # if ( exists $currentSeq_ph->{rba_IoExtFscSrv_Code} )
            } # foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Seq}})
        } # if ( exists($currentCfg_ph->{rba_IoExtFscSrv_Seq}) )

        #-------------------------------------------------------------------------------------------
        # increment the nbr of the configuration set
        #-------------------------------------------------------------------------------------------
        $CfgIdx_s++;
    } # foreach my $currentCfg_ph (sort { $a->{rba_IoExtFscSrv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscSrv_ConfigSet__KEY}{content} } @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}})

    # ------------------------------------------------------------------------------------------
    # add define requests to leadin of the channel ( collect them over all sequencer of the channel)
    # ------------------------------------------------------------------------------------------
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
        {
            foreach my $ch_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}} )
            {
                if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDefine} )
                {
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcode} .= "*----------------------------------------------------------------------------\n".
                                                                                            "* start define requests                                                      \n";
                    foreach my $codedefinename_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDefine}} )
                    {
                        # add block defines to microcode leadin of the channel
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcode} .= sprintf ("#define RBA_IOEXTFSCSRV_%-45s %5s; \n",
                                                                                                          $codedefinename_s,
                                                                                                          $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDefine}{$codedefinename_s}
                                                                                                        )
                    }
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcode} .= "* end define requests                                                        \n".
                                                                                            "*----------------------------------------------------------------------------\n";
                }
            }
        }
    }

    # ------------------------------------------------------------------------------------------
    # check if entry name is already used by other different code part on the same channel
    # ------------------------------------------------------------------------------------------
    foreach my $CfgIdx_s ( sort keys %{ $DB_ph->{datCfg} } )
    {
        my $cfgName_s = $DB_ph->{datCfg}{$CfgIdx_s}{CfgName};

        foreach my $dev_s ( sort keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev} } )
        {
            my $type_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};

            foreach my $ch_s ( sort keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh} } )
            {
                my %avoidDoubleUsedCodeEntry_s = () ;
                # always 2 sequencer per channel
                foreach my $seq_s (0,1)
                {
                    foreach my $codetype_s (keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}} )
                    {
                        if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry} )
                        {
                            my $entry_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry};

                            # check if entry alreday known
                            if ( exists $avoidDoubleUsedCodeEntry_s{$entry_s} )
                            {
                                # check if the same codestring is used for the same entry
                                if ( $avoidDoubleUsedCodeEntry_s{$entry_s}{codestring} ne $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codestring} )
                                {
                                    conf_process::Exit( "# ERROR (rba_IoExtFscSrv_Microcode.pm)  - eval_Code()                                       \n".### error
                                                        "#                                                                                           \n".### error
                                                        "# different code parts use same entry name                                                  \n".### error
                                                        "#   Entry     :".$entry_s."                                                                 \n".### error
                                                        "#   CfgSet    : [".$CfgIdx_s."] ".$cfgName_s."                                              \n".### error
                                                        "#   Device    : [".$dev_s."] ".$type_s."                                                    \n".### error
                                                        "#   Channel   : [".$ch_s."]                                                                 \n".### error
                                                        "#                                                                                           \n".### error
                                                        "#  used by                                                                                  \n".### error
                                                        "#   Sequencer :".$seq_s."                                                                   \n".### error
                                                        "#   Codetype  :".$codetype_s."                                                              \n".### error
                                                        "#   Module    :".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{module}."\n".### error
                                                        "#   File      :".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{file}."  \n".### error
                                                        "#                                                                                           \n".### error
                                                        "#  and by                                                                                   \n".### error
                                                        "#   Sequencer :".$avoidDoubleUsedCodeEntry_s{$entry_s}{seq}."                               \n".### error
                                                        "#   Codetype  :".$avoidDoubleUsedCodeEntry_s{$entry_s}{codetype}."                          \n".### error
                                                        "#   Module    :".$avoidDoubleUsedCodeEntry_s{$entry_s}{module}."                            \n".### error
                                                        "#   File      :".$avoidDoubleUsedCodeEntry_s{$entry_s}{file}."                              \n".### error
                                                        "#                                                                                           \n".### error
                                                        "#                                                                                           \n" ### error
                                                      );
                                }
                            }
                            else
                            {
                                # store entry and codestring
                                $avoidDoubleUsedCodeEntry_s{$entry_s}{codestring} = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codestring};
                                $avoidDoubleUsedCodeEntry_s{$entry_s}{codetype}   = $codetype_s;
                                $avoidDoubleUsedCodeEntry_s{$entry_s}{seq}        = $seq_s;
                                $avoidDoubleUsedCodeEntry_s{$entry_s}{module}     = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{module};
                                $avoidDoubleUsedCodeEntry_s{$entry_s}{file}       = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{file};
                            }
                        }
                    }
                }

            } # foreach my $ch_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh} )
        } # foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
    } # foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )

    # ------------------------------------------------------------------------------------------
    # fill the not configured code parts with dummy code to setup all entry register to a defined state
    #
    # add codesize to all code types
    # ------------------------------------------------------------------------------------------
    foreach my $CfgIdx_s ( sort keys %{ $DB_ph->{datCfg} } )
    {
        foreach my $dev_s ( sort keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev} } )
        {
            foreach my $ch_s ( sort keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh} } )
            {
                # always 2 sequencer per channel
                foreach my $seq_s (0,1)
                {
                    foreach my $codetype_s (keys %{$Func_h{ucodeTypes}} )
                    {
                        # check if isr or main type
                        if (  ("INT"  eq $Func_h{ucodeTypes}{$codetype_s})
                            ||("MAIN" eq $Func_h{ucodeTypes}{$codetype_s})
                           )
                        {
                            # handle only the isr and main parts
                            if ( ! ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s} ) )
                            {
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codestring} = "rba_IoExtFscSrv_not_used: jmpr    rba_IoExtFscSrv_not_used;\n";
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry}      = "rba_IoExtFscSrv_not_used";
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{module}     = "rba_IoExtFscSrv";
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{file}       = "rba_IoExtFscSrv_Microcode";
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{desc}       = "dummy for not configuraed code part ".$codetype_s;
                            }
                        }
                        # get code size of all available code parts ( LIB probably not configured )
                        if    ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s} )
                        {
                            my $codesize_s = rba_IoExtFscSrv_Library::GetCodeSize( \$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codestring} );
                            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codesize} = $codesize_s;
                        }
                    }
                }
            } # foreach my $ch_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh} )
        } # foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
    } # foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )

    # ------------------------------------------------------------------------------------------
    # copy the microcode compilersuite
    # ------------------------------------------------------------------------------------------
    my %hashCompilerFiles  = (  # source_file_names                           # destination_file_names
                                "rba_IoExtFscSrv_Asiccompiler.exe"            => "rba_IoExtFscSrv_AsicCompiler.exe",
                                "rba_IoExtFscSrv_Syntax_T0.xml"               => "rba_IoExtFscSrv_Syntax_T0.xml",
                                "rba_IoExtFscSrv_Syntax_T1.xml"               => "rba_IoExtFscSrv_Syntax_T1.xml",
                             );

    $fileR_s .= "                                                                               \n".
                "+------------------------------------------------------------------------------\n".
                "| Setup Microcode Compilersuite                                                \n";
    my $copyIndex = 0;
    foreach my $file_s (keys %hashCompilerFiles)
    {
        my $dumpFileSuffix_s = $DB_ph->{dir}{csources}."rba_IoExtFscSrv_Dump_Code_Copy".$copyIndex;
        my $copy_cmd_s       = "copy ".$DB_ph->{dir}{scripts}.$file_s." ".$DB_ph->{dir}{csources}.$hashCompilerFiles{$file_s};

        system( "$copy_cmd_s 1>${dumpFileSuffix_s}_stdout.txt 2>${dumpFileSuffix_s}_stderr.txt ");

        my $exitVal = $? >> 8;

        my $stdout_details_s = conf_process::GetFileContent( "rba_IoExtFscSrv", $dumpFileSuffix_s."_stdout.txt" );
        my $stderr_details_s = conf_process::GetFileContent( "rba_IoExtFscSrv", $dumpFileSuffix_s."_stderr.txt" );

        $fileR_s .= sprintf("%-40s -> %-40s : %s",
                            $file_s,
                            $hashCompilerFiles{$file_s},
                            $stdout_details_s);

        if($exitVal != 0)
        {
            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Microcode.pm)   eval_code  \n". ### error
                               "#                                                   \n". ### error
                               "# Error setup compiling suite                       \n". ### error
                               "#                                                   \n". ### error
                               "# Copy of file is not done:                         \n". ### error
                               $copy_cmd_s."                                        \n". ### error
                               "#                                                   \n". ### error
                               "# -- STDOUT ----------------------------------------\n". ### error
                               $stdout_details_s."                                  \n". ### error
                               "# -- STDERR ----------------------------------------\n". ### error
                               $stderr_details_s."                                  \n". ### error
                               "# --------------------------------------------------\n"  ### error
                              );                                                         ### error

        }

        if ($DB_ph->{rules}{CleanUp} eq "full")
        {
            # remove the temporarely files
            unlink $dumpFileSuffix_s."_stdout.txt";
            unlink $dumpFileSuffix_s."_stderr.txt";
        }

        $copyIndex++;
    }

    # ------------------------------------------------------------------------------------------
    #
    # generate, compile and evaluate the Microcode files ( per channel )
    #
    # ------------------------------------------------------------------------------------------
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        #-----------------------------------------------------------------------------------------------------------------#
        #    open tag </UCODE_REFS> of the xml                                                                            #
        #-----------------------------------------------------------------------------------------------------------------#
        my $fileX_s = "        <UCODE_REFS base_path=\"".$DB_ph->{dir}{csources}."\">\n";

        my $cfgName_s = $DB_ph->{datCfg}{$CfgIdx_s}{CfgName};

        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
        {
            my $type_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};

            foreach my $ch_s ( sort keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh} } )
            {
                #-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#
                # collect file content
                #-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#
                my @mfile_a = () ;

                # ------------------------------------------------------------------------------------------
                # add generic LEADIN which is given over all - from the rba_IoExtFscSrv itself
                push @mfile_a , {( before  => "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n",
                                   content => conf_process::GetFileContent("rba_IoExtFscSrv",$DB_ph->{dir}{scripts}."/rba_IoExtFscSrv_ucHeader.ct"),
                                   behind  => "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n",
                                )};

                # ------------------------------------------------------------------------------------------
                # add the always needed device dependent register defines
                # ------------------------------------------------------------------------------------------
                push @mfile_a , {( before  => "*                                                                                                    \n".
                                              "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                              "*%%%   Begin of >LEADIN< always needed but device dependent                                          \n".
                                              "*%%%   Device      ".$dev_s."   device Type[".$type_s."]                                             \n".
                                              "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                              "*                                                                                                    \n",
                                   content => rba_IoExtFscSrv_Registers::GetUcodeRegDefines ($type_s),
                                   behind  => "*                                                                                                    \n".
                                              "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                              "*%%%   End   of >LEADIN<  always needed but device dependent                                         \n".
                                              "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                              "*                                                                                                    \n",
                                )};
                # ------------------------------------------------------------------------------------------
                # add generic LEADIN which is given per config set - can be configured with <rba_IoExtFscSrv_CommonLeadin>
                if ( exists ( $DB_ph->{datCfg}{$CfgIdx_s}{microcode} ) )
                {
                    push @mfile_a , {( before  => "*                                                                                                    \n".
                                                  "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                  "*%%%   Begin of >LEADIN< per config set                                                              \n".
                                                  "*%%%   Configset   ".$cfgName_s."                                                                    \n".
                                                  "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                  "*                                                                                                    \n",
                                       content => $DB_ph->{datCfg}{$CfgIdx_s}{microcode},
                                       behind  => "*                                                                                                    \n".
                                                  "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                  "*%%%   End   of >LEADIN< per config set                                                              \n".
                                                  "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                  "*                                                                                                    \n",
                                    )};
                }

                # ------------------------------------------------------------------------------------------
                # add generic LEADIN which is per device - typically created out of flags, measfunc, oa
                if ( exists ( $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{microcode} ) )
                {
                    push @mfile_a , {( before  => "*                                                                                                    \n".
                                                  "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                  "*%%%   Begin of >LEADIN< per device                                                                  \n".
                                                  "*%%%   Device      ".$dev_s."   device Type[".$type_s."]                                             \n".
                                                  "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                  "*                                                                                                    \n",
                                       content => $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{microcode},
                                       behind  => "*                                                                                                    \n".
                                                  "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                  "*%%%   End   of >LEADIN< per device                                                                  \n".
                                                  "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                  "*                                                                                                    \n",
                                    )};
                }

                # ------------------------------------------------------------------------------------------
                # add generic LEADIN which is per channel - typically created out of dram
                if ( exists ( $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcode} ) )
                {
                    push @mfile_a , {( before  => "*                                                                                                    \n".
                                                  "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                  "*%%%   Begin of >LEADIN< per channel                                                                 \n".
                                                  "*%%%   Device      ".$dev_s."   device Type[".$type_s."]                                             \n".
                                                  "*%%%   Channel     ".$ch_s."                                                                         \n".
                                                  "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                  "*                                                                                                    \n",
                                       content => $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcode},
                                       behind  => "*                                                                                                    \n".
                                                  "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                  "*%%%   End   of >LEADIN< per channel                                                                 \n".
                                                  "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                  "*                                                                                                    \n",
                                    )};
                }

                # ------------------------------------------------------------------------------------------
                # add the configured LEADIN parts
                my $codetype_s = "LEADIN";
                foreach my $seq_s (0,1)
                {
                    if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s} )
                    {
                        my $codepart_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codestring};

                        # check if code is already part of the file
                        my $found_s = "no";
                        foreach my $filepart_ph ( @mfile_a )
                        {
                            if ( $filepart_ph->{content} eq $codepart_s )
                            {
                                #leave the search loop
                                $found_s = "yes";
                                last;
                            }
                        }
                        # if code part is new than add them to file
                        if ( "no" eq $found_s )
                        {
                            push @mfile_a , {( before  => "*                                                                                                    \n".
                                                          "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                          "*%%%   Begin of >".$codetype_s."< per sequencer                                                      \n".
                                                          "*%%%   Configset   ".$cfgName_s."                                                                    \n".
                                                          "*%%%   Device      ".$dev_s."   device Type[".$type_s."]                                             \n".
                                                          "*%%%   Channel     ".$ch_s."                                                                         \n".
                                                          "*%%%   Sequencer   ".$seq_s."                                                                        \n".
                                                          "*%%%   Codesize    ".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codesize}."\n".
                                                          "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                          "*                                                                                                    \n",
                                               content => $codepart_s,
                                               behind  => "*                                                                                                    \n".
                                                          "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                          "*%%%   End   of >".$codetype_s."< per channel                                                        \n".
                                                          "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                          "*                                                                                                    \n",
                                            )};
                        }
                    }
                }

                # ------------------------------------------------------------------------------------------
                # create a list of available interrupt code parts an the corresponding size
                my %intlist_h = ();

                foreach my $codetype_s ( "SW" , "ERROR" , "DIAG" )
                {
                    foreach my $seq_s (0,1)
                    {
                        # store interrupt code together with the size
                        $intlist_h{$codetype_s."_".$seq_s} = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codesize};
                    }
                }

                # ------------------------------------------------------------------------------------------
                # add the configured interrupt sorted by size
                foreach my $int_s ( sort {$intlist_h{$a} <=> $intlist_h{$b}} keys %intlist_h )
                {
                    $int_s =~ m/(.*)_(\d)/;
                    my $codetype_s = $1;
                    my $seq_s      = $2;

                    my $codepart_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codestring};

                    # check if code is already part of the file
                    my $found_s = "no";
                    foreach my $filepart_ph ( @mfile_a )
                    {
                        if ( $filepart_ph->{content} eq $codepart_s )
                        {
                            #leave the search loop
                            $found_s = "yes";
                            last;
                        }
                    }
                    # if code part is new than add them to file
                    if ( "no" eq $found_s )
                    {
                        push @mfile_a , {( before  => "*                                                                                                    \n".
                                                      "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                      "*%%%   Begin of >".$codetype_s."< per channel                                                        \n".
                                                      "*%%%   Configset   ".$cfgName_s."                                                                    \n".
                                                      "*%%%   Device      ".$dev_s."   device Type[".$type_s."]                                             \n".
                                                      "*%%%   Channel     ".$ch_s."                                                                         \n".
                                                      "*%%%   Sequencer   ".$seq_s."                                                                        \n".
                                                      "*%%%   Codesize    ".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codesize}."\n".
                                                      "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                      "*                                                                                                    \n",
                                           content => $codepart_s,
                                           behind  => "*                                                                                                    \n".
                                                      "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                      "*%%%   End   of >".$codetype_s."< per channel                                                        \n".
                                                      "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                      "*                                                                                                    \n",
                                        )};
                    }

                }

                # ------------------------------------------------------------------------------------------
                # now add the configured MAIN LIB
                foreach my $codetype_s ( "MAIN" , "LIB")
                {
                    foreach my $seq_s (0,1)
                    {
                        if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s} )
                        {
                            my $codepart_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codestring};

                            # check if code is already part of the file
                            my $found_s = "no";
                            foreach my $filepart_ph ( @mfile_a )
                            {
                                if ( $filepart_ph->{content} eq $codepart_s )
                                {
                                    #leave the search loop
                                    $found_s = "yes";
                                    last;
                                }
                            }
                            # if code part is new than add them to file
                            if ( "no" eq $found_s )
                            {
                                push @mfile_a , {( before  => "*                                                                                                    \n".
                                                              "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                              "*%%%   Begin of >".$codetype_s."< per channel                                                        \n".
                                                              "*%%%   Configset   ".$cfgName_s."                                                                    \n".
                                                              "*%%%   Device      ".$dev_s."   device Type[".$type_s."]                                             \n".
                                                              "*%%%   Channel     ".$ch_s."                                                                         \n".
                                                              "*%%%   Sequencer   ".$seq_s."                                                                        \n".
                                                              "*%%%   Codesize    ".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codesize}."\n".
                                                              "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                              "*                                                                                                    \n",
                                                   content => $codepart_s,
                                                   behind  => "*                                                                                                    \n".
                                                              "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                              "*%%%   End   of >".$codetype_s."< per channel                                                        \n".
                                                              "*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n".
                                                              "*                                                                                                    \n",
                                                )};
                            }
                        }

                    }
                }

                #-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#
                # generate files and compile microcode file
                #-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#

                # select the cypher id depending the device type e.g.rba_IoExtFscSrv_Syntax_T1.xml
                my %Compiler_h =
                (
                    #---625 D-silicon-------------------------------------
                    T0    => { cipherId => 1 , syntaxfile => "rba_IoExtFscSrv_Syntax_T0.xml" , compilerfile => "rba_IoExtFscSrv_AsicCompiler.exe" }
                    #--3325 A-silicon-------------------------------------
                    #T1OLD => { cipherId => 0 , syntaxfile => "rba_IoExtFscSrv_Syntax_T1.xml" , compilerfile => "rba_IoExtFscSrv_AsicCompiler.exe" },
                    #--3325 D-silicon-------------------------------------
                    #T1    => { cipherId => 3 , syntaxfile => "rba_IoExtFscSrv_Syntax_T1.xml" , compilerfile => "rba_IoExtFscSrv_AsicCompiler.exe" },
                );

                # In case we have a device type T1=3325 we must provide two different hexfiles for two incompatible silicon revisions.
                # During ini phase the currently build in silicon is detected and the correct hex file is selected
                # This requires a lot of FLASH resources but it is needed for compatible reason during a transition period of 1 year
                my @age_a = ( "" ); # array initialised with one element "" always needed
                if("T1" eq $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType})
                {
                    if ($DB_ph->{rules}{Silicon3325} eq "A")
                    {
                        # only support A silicon with old cipher
                        $Compiler_h{T1} = {( cipherId => 0 , syntaxfile => "rba_IoExtFscSrv_Syntax_T1.xml" , compilerfile => "rba_IoExtFscSrv_AsicCompiler.exe" )},
                    }
                    if ($DB_ph->{rules}{Silicon3325} eq "C")
                    {
                        # only support C silicon with new cipher
                        $Compiler_h{T1} = {( cipherId => 3 , syntaxfile => "rba_IoExtFscSrv_Syntax_T1.xml" , compilerfile => "rba_IoExtFscSrv_AsicCompiler.exe" )},

                    }
                    if ($DB_ph->{rules}{Silicon3325} eq "AC")
                    {
                        # in case we support two silicon type is parallel a second compiler run is needed
                        # - A using the be OLD extension
                        # - C is using the no extension
                        push @age_a, "OLD";   # add "OLD" element in case of 3325

                        $Compiler_h{T1OLD} = {( cipherId => 0 , syntaxfile => "rba_IoExtFscSrv_Syntax_T1.xml" , compilerfile => "rba_IoExtFscSrv_AsicCompiler.exe" )},
                        $Compiler_h{T1}    = {( cipherId => 3 , syntaxfile => "rba_IoExtFscSrv_Syntax_T1.xml" , compilerfile => "rba_IoExtFscSrv_AsicCompiler.exe" )},
                    }
                }

                foreach my $age_s ( @age_a)
                {
                    # ------------------------------------------------------------------------------------------
                    # setup file suffix - path and filename without file extension
                    # e.g. C:\_temp\project\rba_IoExtFscSrv_P0D0C1........
                    # P = Post build variant
                    # D = Device number  beginning with 0
                    # C = Channel number beginning with 1
                    # in case we handle a 3325 "OLD" will be added at the end of the suffix for the 3325-A-silicon
                    my $filesuffix_s = $DB_ph->{dir}{csources}."rba_IoExtFscSrv_P".$CfgIdx_s."D".$dev_s."C".$ch_s.$age_s;

                    # ------------------------------------------------------------------------------------------
                    # generate ... .mgs file (microcode file)
                    # ------------------------------------------------------------------------------------------
                    my $mgsFileContent_s = "";

                    foreach my $filepart_ph ( @mfile_a )
                    {
                        $mgsFileContent_s .= $filepart_ph->{before};
                        $mgsFileContent_s .= $filepart_ph->{content};
                        $mgsFileContent_s .= $filepart_ph->{behind};
                    }

                    conf_process::GenerateFile($filesuffix_s.".mgs", $mgsFileContent_s );
                    my $codesize_s       = rba_IoExtFscSrv_Library::GetCodeSize( \$mgsFileContent_s );

                    # ------------------------------------------------------------------------------------------
                    # generate ..._labels.xml ( entry lables of the microcode)
                    # ------------------------------------------------------------------------------------------
                    my $labelsFileContent_s = "<?xml version=\"1.0\" encoding=\"utf-8\" ?> \n".
                                              "<RelevantLabels>                            \n";

                    foreach my $seq_s ( keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq} } )
                    {
                        foreach my $codetype_s ( keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode} } )
                        {
                            if  ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry} )
                            {
                                $labelsFileContent_s .= "  <Label name=\"".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry}."\"/>\n";
                            }
                        }
                    }
                    $labelsFileContent_s   .= "</RelevantLabels>\n";

                    # Write the local labels file
                    conf_process::GenerateFile($filesuffix_s."_labels.xml", $labelsFileContent_s);

                    # ------------------------------------------------------------------------------------------
                    # generate .... .bat ( batch file to compile the microcode)
                    # ------------------------------------------------------------------------------------------
                    my $batchFileCcontent_s = "\""    . $DB_ph->{dir}{csources} . $Compiler_h{$type_s.$age_s}{compilerfile}.            "\" ". # "compiler"
                                              "\""    . $filesuffix_s                                                      .        ".mgs\" ". # "ucode file"
                                              "\/s \"". $DB_ph->{dir}{csources} . $Compiler_h{$type_s.$age_s}{syntaxfile}  .            "\" ". # /s "syntaxfile"
                                              "\/l \"". $filesuffix_s                                                      . "_labels.xml\" ". # /l "labels file"
                                              "\/c "  . $Compiler_h{$type_s.$age_s}{cipherId}                              .             "\n"; # /c cypher id

                    # Write the local batch file
                    conf_process::GenerateFile($filesuffix_s.".bat", $batchFileCcontent_s);

                    # ------------------------------------------------------------------------------------------
                    # delete always further hex file to be sure that we get a new one
                    # ------------------------------------------------------------------------------------------
                    if (-f $filesuffix_s.".cip.hex" )
                    {
                        unlink $filesuffix_s.".cip.hex";
                    }
                    if (-f $filesuffix_s.".hex" )
                    {
                        unlink $filesuffix_s.".hex";
                    }

                    # ------------------------------------------------------------------------------------------
                    # compile the microcode files ( use the three generated files )
                    # ------------------------------------------------------------------------------------------
                    $fileR_s .= "                                                                               \n".
                                "+------------------------------------------------------------------------------\n".
                                "| Compile ".$filesuffix_s.".mgs                                               -\n";

                    system( "$filesuffix_s.bat" , "1>${filesuffix_s}_stdout.txt" , "2>${filesuffix_s}_stderr.txt");
                    my $exitVal = $? >> 8;

                    my $stdout_details_s = conf_process::GetFileContent( "rba_IoExtFscSrv", $filesuffix_s."_stdout.txt" );
                    my $stderr_details_s = conf_process::GetFileContent( "rba_IoExtFscSrv", $filesuffix_s."_stderr.txt" );

                    if($exitVal != 0)
                    {
                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Microcode.pm)   eval_code  \n". ### error
                                           "#                                                   \n". ### error
                                           "# Error during compiling the microcode              \n". ### error
                                           "#                                                   \n". ### error
                                           "# batchfile to compile microcode by hand:           \n". ### error
                                           "# filename   : ".$filesuffix_s.".bat                \n". ### error
                                           "#                                                   \n". ### error
                                           "# configset  : [".$CfgIdx_s."] ".$cfgName_s."       \n". ### error
                                           "# dev        : [".$dev_s."] ".$type_s."             \n". ### error
                                           "# ch         : [".$ch_s.$age_s."]                   \n". ### error
                                           "#                                                   \n". ### error
                                           "# -- CODESIZE --------------------------------------\n". ### error
                                           $codesize_s."  <- must not exceed 1024               \n". ### error
                                           "# -- STDOUT ----------------------------------------\n". ### error
                                           $stdout_details_s."                                  \n". ### error
                                           "# -- STDERR ----------------------------------------\n". ### error
                                           $stderr_details_s."                                  \n". ### error
                                           "# --------------------------------------------------\n"  ### error
                                          );                                                         ### error

                    }

                    if ($DB_ph->{rules}{CleanUp} eq "full")
                    {
                        # remove the temporarily files
                        unlink $filesuffix_s."_stdout.txt";
                        unlink $filesuffix_s."_stderr.txt";
                    }

                    #-------------------------------------------------------------------------------
                    # generate destination hex file ( which is referenced inside the parameter.xml file )
                    #-------------------------------------------------------------------------------
                    my $srcHexFileName_s   = $filesuffix_s;
                    if ( $DB_ph->{rules}{Cipher} eq "on" )
                    {   #  ....\rba_IoExtFscSrv_Microcode_D0C0[OLD]_4Cyl.cip.hex
                        $srcHexFileName_s .= ".cip.hex";
                    }
                    else
                    {   #  ....\rba_IoExtFscSrv_Microcode_D0C0[OLD]_4Cyl.hex
                        $srcHexFileName_s .= ".hex";
                    }

                    # destination hex file name without path
                    my $dstHexFileName_s = "rba_IoExtFscSrv_Microcode_D".$dev_s."C".$ch_s.$age_s.$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}.".hex";

                    my @srcHexFile_a = split( /\n/,conf_process::GetFileContent( "rba_IoExtFscSrv", $srcHexFileName_s ) );
                    my @HexValues_a  = ();
                    # read all hex values out of the source hex file
                    foreach my $line_s (@srcHexFile_a)
                    {
                        while ($line_s =~ m/(0x[0-9ABCDEF]{4})/g)
                        {
                            push @HexValues_a , $1;
                        }
                    }

                    # write all hex values into the destination hex file
                    my $dstHexFileContent_s = "";
                    my $dstLine_s = "";
                    foreach my $HexValue_s( @HexValues_a )
                    {
                        $dstLine_s .= $HexValue_s.", ";

                        if ( 60 < length($dstLine_s) )
                        {
                            # copy line to file
                            $dstHexFileContent_s .= $dstLine_s."\n";

                            #reset line
                            $dstLine_s = "";
                        }
                    }
                    $dstHexFileContent_s .= $dstLine_s."\n";

                    # remove trailing comma because of the elegancy
                    $dstHexFileContent_s =~ s/(.+),/$1/s;

                    if ( $DB_ph->{action} eq "GENERATE" )
                    {
                        # write the destination file
                        conf_process::GenerateFile($DB_ph->{dir}{csources}.$dstHexFileName_s , $dstHexFileContent_s);
                        conf_process::RegisterDynamicArtifact($dstHexFileName_s);
                    }

                    #-------------------------------------------------------------------------------
                    # generate complete spi code sequence out of the hex file
                    #-------------------------------------------------------------------------------
                    my @hexFile_a = split( /\n/,conf_process::GetFileContent( "rba_IoExtFscSrv", $srcHexFileName_s ) );

                    # push the code page selection and the coderam-write in front of the SPI buffer
                    push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{spi}{"Co".$ch_s.$age_s}{TxVal}},"RBA_IOEXTFSCSRV_".$type_s."_WR_SELECTION" ;
                    push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{spi}{"Co".$ch_s.$age_s}{TxVal}},"RBA_IOEXTFSCSRV_".$type_s."_SELECTION_CRAM_CH".$ch_s ;
                    push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{spi}{"Co".$ch_s.$age_s}{TxVal}},"RBA_IOEXTFSCSRV_WR_CRAM" ;

                    foreach my $line_s (@hexFile_a)
                    {
                        while ($line_s =~ m/(0x[0-9ABCDEF]{4})/g)
                        {
                            push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{spi}{"Co".$ch_s.$age_s}{TxVal}},$1 ;
                        }
                    }
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{spi}{"Co".$ch_s.$age_s}{usage} = "iniTime";
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{spi}{"Co".$ch_s.$age_s}{TxLoc} = "ROM";
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{spi}{"Co".$ch_s.$age_s}{RxLoc} = "NO";
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{spi}{"Co".$ch_s.$age_s}{Prio}  = 0;     # force normal prio

                    #-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#
                    # evaluate the compiler output REP file
                    #-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#-#

                    #-------------------------------------------------------------------------------
                    # generate register values out of the report file
                    #
                    #   CRC32 hex
                    #   0FC300A5
                    #   CRC32 bin
                    #   0000111111000011
                    #   0000000010100101
                    #   The label FscInjS_ISR_ADiag is at code line: 24
                    #   The label FscInjS_ISR_ADiag is at code line: 24
                    #   The label FscInjS_ISR_Clock is at code line: 0
                    #   The label FscInjS_ISR_Clock is at code line: 0
                    #   The label FscInjS_Main is at code line: 49
                    #   The label FscInjS_Main is at code line: 49
                    #   The label FscInjS_ISR_SoftW is at code line: 1
                    #   The label FscInjS_ISR_SoftW is at code line: 1
                    #
                    #   Code width Hex
                    #   0320
                    #   Code width Dec
                    #   800
                    #
                    #-------------------------------------------------------------------------------
                    my @repFileZeilen_a = split( /\n/,conf_process::GetFileContent( "rba_IoExtFscSrv", $filesuffix_s.".rep" ) );

                    my $regName_s;
                    my $regVal_s;
                    my $regMsk_s;
                    my $regDesc_s;
                    my $regClass_s;

                    $fileR_s .= "                                                                               \n".
                                "+------------------------------------------------------------------------------\n".
                                "| Register DEV".$dev_s."CH".$ch_s.$age_s."                                    -\n";
                    foreach my $i  ( 0 .. (scalar @repFileZeilen_a -1) )
                    {
                        #------------------------------------------------------------------------------
                        # line content is code checksum - checksum depends on cipher
                        if ($repFileZeilen_a[$i] =~ m/CRC32 hex/ )
                        {
                            $repFileZeilen_a[$i+1] =~ m/([0-9ABCDEF]{4})([0-9ABCDEF]{4})/;
                            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodecrc} = $1.$2;

                            $regName_s  = "checksum_h_ch".$ch_s.$age_s; # <-----------------different in case of 3325 A and C silicon
                            $regVal_s   = hex($1);
                            $regMsk_s   = 0xFFFF;
                            $regDesc_s  = "[FscSrv] Checksum-high for ".$type_s.$age_s;
                            $regClass_s = "PROTECTED";

                            push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}},{( NAME    => $regName_s,
                                                                                             VALUE   => $regVal_s,
                                                                                             MASK    => $regMsk_s,
                                                                                             STATUS  => "FILLED",
                                                                                             DESC    => $regDesc_s,
                                                                                             CLASS   => $regClass_s,
                                                                                          )};
                            $fileR_s .= sprintf("[%d%d%d-] %-36s => %16s (%9s) %s\n", $CfgIdx_s,$dev_s,$ch_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);

                            $regName_s  = "checksum_l_ch".$ch_s.$age_s; # <-----------------different in case of 3325 A and C silicon
                            $regVal_s   = hex($2);
                            $regMsk_s   = 0xFFFF;
                            $regDesc_s  = "[FscSrv] Checksum-low for ".$type_s.$age_s;
                            $regClass_s = "PROTECTED";

                            push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}},{( NAME    => $regName_s,
                                                                                             VALUE   => $regVal_s,
                                                                                             MASK    => $regMsk_s,
                                                                                             STATUS  => "FILLED",
                                                                                             DESC    => $regDesc_s,
                                                                                             CLASS   => $regClass_s,
                                                                                          )};
                            $fileR_s .= sprintf("[%d%d%d-] %-36s => %16s (%9s) %s\n", $CfgIdx_s,$dev_s,$ch_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);
                        }
                        #------------------------------------------------------------------------------
                        # line content is codewidth
                        if ($repFileZeilen_a[$i] =~ m/Code width Dec/ )
                        {
                            $repFileZeilen_a[$i+1] =~ m/(\d+)/;
                            my $codesize_s = $1;

                            if ( $codesize_s == 0 )
                            {
                                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Microcode.pm)   eval_code    \n". ### error
                                                   "#                                                     \n". ### error
                                                   "# Codelength >0< detected                             \n". ### error
                                                   "# Code is for Device >".$dev_s."< Channel >".$ch_s."< \n". ### error
                                                   "#                                                     \n". ### error
                                                   "# Root cause:                                         \n". ### error
                                                   "# - channel has no valid code                         \n". ### error
                                                   "# or                                                  \n". ### error
                                                   "# - channel hold code but contain a syntax error      \n". ### error
                                                   "#   Please look to the report file if there is a      \n". ### error
                                                   "#   microcode compiler error                          \n". ### error
                                                   "#                                                     \n". ### error
                                                   "# configset    : [".$CfgIdx_s."] ".$cfgName_s."       \n". ### error
                                                   "# dev          : [".$dev_s."] ".$type_s."             \n". ### error
                                                   "# ch           : [".$ch_s."]                          \n". ### error
                                                   "#                                                     \n"  ### error
                                                 );                                                            ### error
                            }
                            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodesize} = $codesize_s;

                            $regName_s  = "code_width_ch".$ch_s;
                            $regVal_s   = $codesize_s;
                            $regMsk_s   = 0xFFFF;
                            $regDesc_s  = "[FscSrv] CodeSize";
                            $regClass_s = "PROTECTED";

                            push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}},{( NAME    => $regName_s,
                                                                                             VALUE   => $regVal_s,
                                                                                             MASK    => $regMsk_s,
                                                                                             STATUS  => "FILLED",
                                                                                             DESC    => $regDesc_s,
                                                                                             CLASS   => $regClass_s,
                                                                                          )};
                            $fileR_s .= sprintf("[%d%d%d-] %-36s => %16s (%9s) %s\n", $CfgIdx_s,$dev_s,$ch_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);
                        }
                        #------------------------------------------------------------------------------
                        # line content is entrylabel
                        if ($repFileZeilen_a[$i] =~ m/The label (.*) is at code line: (\d+)/ )
                        {
                            # store offset for the codeentry
                            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry}{$1} = $2;
                        }
                    }

                    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                    # check if all codeentries are available in the REP file
                    foreach my $seq_s ( keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq} } )
                    {
                        foreach my $codetype_s ( keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode} } )
                        {
                            # check if the codepart hold e entry
                            if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry} )
                            {
                                my $codeentry_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry};

                                # check if the entry is available in the report file
                                if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry}{$codeentry_s} )
                                {
                                    my $gug_s;     # gug string to access %Func_h

                                    my $regName_s;
                                    my $regVal_s;
                                    my $regMsk_s;
                                    my $regDesc_s;
                                    my $regClass_s;

                                    my $offset_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry}{$codeentry_s};

                                    # store offset in sequencer based data
                                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{microcodeentry}{$codeentry_s}{offset} = $offset_s;

                                    # rba_IoExtFscSrv_CodeEntry_MAIN_C1S0
                                    $gug_s = "rba_IoExtFscSrv_CodeEntry_".$codetype_s."_C".$ch_s."S".$seq_s;

                                    if ( ! ( exists $Func_h{$type_s}{$gug_s}) )
                                    {
                                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Microcode.pm)   eval_code      \n". ### error
                                                           "#                                                       \n". ### error
                                                           "# Entry label not valid or not supported on this device \n". ### error
                                                           "#                                                       \n". ### error
                                                           "# Gug          :".$gug_s.":                             \n". ### error
                                                           "# Entry label  :".$codeentry_s.":                       \n". ### error
                                                           "#                                                       \n". ### error
                                                           "# configset    : [".$CfgIdx_s."] ".$cfgName_s."         \n". ### error
                                                           "# dev          : [".$dev_s."] ".$type_s."               \n". ### error
                                                           "# ch           : [".$ch_s."]                            \n". ### error
                                                           "# Seq          : [".$seq_s."]                           \n". ### error
                                                           "#                                                       \n"  ### error
                                                         );                                                              ### error
                                    }

                                    # create register push to setup the entry register
                                    $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
                                    $regVal_s   = $offset_s << $Func_h{$type_s}{$gug_s}{Val};
                                    $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
                                    $regDesc_s  = "[FscSrv] ".sprintf("(0x%04X)", $offset_s << $Func_h{$type_s}{$gug_s}{Val});
                                    $regClass_s = "PROTECTED";

                                    push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}},{( NAME    => $regName_s,
                                                                                                     VALUE   => $regVal_s,
                                                                                                     MASK    => $regMsk_s,
                                                                                                     STATUS  => "FILLED",
                                                                                                     DESC    => $regDesc_s,
                                                                                                     CLASS   => $regClass_s,
                                                                                                  )};
                                    $fileR_s .= sprintf("[%d%d%d%d] %-36s => %16s (%9s) %s\n", $CfgIdx_s,$dev_s,$ch_s,$seq_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);

                                    # rba_IoExtFscSrv_CodeEnable_C1S0
                                    $gug_s = "rba_IoExtFscSrv_CodeEnable_C".$ch_s."S".$seq_s;

                                    if (   ( exists $Func_h{$type_s}{$gug_s} )
                                        && ( 3 < $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodesize})
                                       )
                                    {
                                        # create register push to setup the entry register
                                        $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
                                        $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
                                        $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
                                        $regDesc_s  = "[FscSrv]";
                                        $regClass_s = "PROTECTED";

                                        # create register push to activate channel code
                                        push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}},{( NAME    => $regName_s,
                                                                                                         VALUE   => $regVal_s,
                                                                                                         MASK    => $regMsk_s,
                                                                                                         STATUS  => "FILLED",
                                                                                                         DESC    => $regDesc_s,
                                                                                                         CLASS   => $regClass_s,
                                                                                                      )};
                                        $fileR_s .= sprintf("[%d%d%d%d] %-36s => %16s (%9s) %s\n", $CfgIdx_s,$dev_s,$ch_s,$seq_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);
                                    }

                                }
                                else
                                {
                                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Microcode.pm)   eval_code    \n". ### error
                                                       "#                                                     \n". ### error
                                                       "# Entry label not available in REP file               \n". ### error
                                                       "#                                                     \n". ### error
                                                       "# Entry label  :".$codeentry_s."                      \n". ### error
                                                       "# Codetype     :".$codetype_s."                       \n". ### error
                                                       "# configset    : [".$CfgIdx_s."] ".$cfgName_s."       \n". ### error
                                                       "# dev          : [".$dev_s."] ".$type_s."             \n". ### error
                                                       "# ch           : [".$ch_s."]                          \n". ### error
                                                       "# Sequencer    : [".$seq_s."]                         \n". ### error
                                                       "#                                                     \n". ### error
                                                       "# Root cause:                                         \n". ### error
                                                       "# - microcode file corrupt                            \n". ### error
                                                       "# or                                                  \n". ### error
                                                       "# - channel hold code but contain a syntax error      \n". ### error
                                                       "#   Please look to the report file if there is a      \n". ### error
                                                       "#   microcode compiler error                          \n". ### error
                                                       "#                                                     \n"  ### error
                                                     );                                                            ### error
                                }

                            } # if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry} )
                        } # foreach my $codetype_s ( keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode} } )
                    } # foreach my $seq_s ( keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq} } )

                    # ------------------------------------------------------------------------------------------
                    # Clean up the AsicCompiler output files otherwise the files must be registered in the tool chain
                    # ------------------------------------------------------------------------------------------
                    if ($DB_ph->{rules}{CleanUp} eq "full")
                    {
                        # cleanup all the microcode output
                        unlink $DB_ph->{dir}{csources}."log.txt";
                        unlink $filesuffix_s.".t32";
                        unlink $filesuffix_s.".cip.t32";
                        unlink $filesuffix_s.".trace.dat";
                        unlink $filesuffix_s.".cip.bin";
                        unlink $filesuffix_s.".bin";
                        unlink $filesuffix_s.".hex";
                        unlink $filesuffix_s.".cip.hex";
                        unlink $filesuffix_s.".xml";
                        unlink $filesuffix_s.".bat";
                        unlink $filesuffix_s."_labels.xml";
                        unlink $filesuffix_s.".mgs";
                        unlink $filesuffix_s.".rep";
                    }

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
                    my $detail_smart_s =  "+------------------------------------------------------------------------------------- \n".
                                          "| overview                                                                             \n".
                                          "+------------------------------------------------------------------------------------- \n".
                                          "| ConfigSet   : [".$CfgIdx_s."] ".$cfgName_s."                                         \n".
                                          "| Device      : [".$dev_s."] Fsc_".$dev_s."  --> DeviceType [".$type_s.$age_s."] ".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devName}."\n".
                                          "| Channel     : [".$ch_s."]                                                            \n".
                                          "| Size        : [".sprintf("0x%04X",$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodesize})."]\n".
                                          "| CRC         : ["."0x".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodecrc}."]\n".
                                          "| +--------+---------------------------+                                               \n".
                                          "| | Addr   | Entry Lables              |                                               \n".
                                          "| +--------+---------------------------+                                               \n";
                    foreach my $codeentry_s ( sort {    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry}{$a}
                                                    <=> $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry}{$b}
                                                   }
                                              keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry} } )
                    {
                        $detail_smart_s .= sprintf("| | 0x%04X ",$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry}{$codeentry_s});
                        $detail_smart_s .= sprintf("| %-26s",   $codeentry_s);
                        $detail_smart_s .= "|\n";
                    }
                    $detail_smart_s.= "| +--------+---------------------------+                                         \n";

                    # ------------------------------------------------------------------------------------------
                    # report the final code handling result
                    # ------------------------------------------------------------------------------------------
                    foreach my $seq_s ( sort keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq} } )
                    {
                        $detail_smart_s .= "|                                                                           \n".
                                           "| Sequencer   : [".$seq_s."]                                                \n".
                                           "| +------------------+--------+---------------------------+------+          \n".
                                           "| | used CodeRam     | Type   | Entry                     | SIZE |          \n".
                                           "| +------------------+--------+---------------------------+------+          \n";
                        foreach my $codetype_s ( sort {    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry}{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$a}{entry} }
                                                       <=> $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry}{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$b}{entry} }
                                                      }
                                                      ("SW" ,"ERROR" ,"DIAG", "MAIN" ) )
                        {
                            # check if isr or main type
                            if (   ("INT"  eq $Func_h{ucodeTypes}{$codetype_s})
                                || ("MAIN" eq $Func_h{ucodeTypes}{$codetype_s})
                               )
                            {
                                my $codeentry_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry};
                                $detail_smart_s .= sprintf("| | 0x%04X ",$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry}{$codeentry_s});
                                $detail_smart_s .= sprintf(".. 0x%04X ",($DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry}{$codeentry_s}
                                                                         +$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codesize})-1);
                                $detail_smart_s .= sprintf("| %-6s " , $codetype_s);
                                $detail_smart_s .= sprintf("| %-25s ", $codeentry_s);
                                $detail_smart_s .= sprintf("| %4d ",   $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{codesize} );
                                $detail_smart_s .= "|\n";
                            }
                        }
                        $detail_smart_s.= "| +------------------+--------+---------------------------+------+\n";
                    }
                    $detail_smart_s.= "+-------------------------------------------------------------------------------------\n\n";

                    # generate detail report for each channel - needed for microcode code coverage
                    if ($DB_ph->{rules}{CleanUp} eq "no")
                    {
                        if ( $DB_ph->{action} eq "GENERATE" )
                        {
                            conf_process::GenerateFile($DB_ph->{dir}{reports}."rba_IoExtFscSrv_P".$CfgIdx_s."D".$dev_s."C".$ch_s.$age_s.".smart", $detail_smart_s);
                        }
                    }

                    # copy the detail to the overall smart report
                    $smartR_s  .= $detail_smart_s;

                    $sourceR_s .= "+------------------------------------------------------------------------------------- \n".
                                  "| source_file_start                                                                    \n".
                                  "+------------------------------------------------------------------------------------- \n".
                                  "| ConfigSet   : [".$CfgIdx_s."] ".$cfgName_s."                                         \n".
                                  "| Device      : [".$dev_s."] Fsc_".$dev_s."  --> DeviceType [".$type_s.$age_s."] ".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devName}."\n".
                                  "| Channel     : [".$ch_s."]                                                            \n".
                                  "+------------------------------------------------------------------------------------- \n".
                                  $mgsFileContent_s.
                                  "+------------------------------------------------------------------------------------- \n".
                                  "| source_file_end                                                                      \n".
                                  "+------------------------------------------------------------------------------------- \n\n";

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
                    #    the start tag <UCODE_REFS> and close tag </UCODE_REFS> of the xml part is outside this block                 #
                    #-----------------------------------------------------------------------------------------------------------------#
                    $fileX_s .= "            <UCODE name=\"ucode_dev".$dev_s."_ch".$ch_s."\">\n";
                    $fileX_s .= "                <FILE>".$dstHexFileName_s."</FILE>\n"; # file name must be without path information - path in tag UCODE_REFS
                    $fileX_s .= "                <SILICON>".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devName}.$age_s."</SILICON>\n";
                    $fileX_s .= "                <DEVICE>".$dev_s."</DEVICE>\n";
                    $fileX_s .= "                <CHANNEL>".$ch_s."</CHANNEL>\n";
                    $fileX_s .= "                <LENGTH>".sprintf("0x%04X",$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodesize})."</LENGTH>\n";
                    $fileX_s .= "                <CRC>"."0x".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodecrc}."</CRC>\n";
                    foreach my $seq_s ( sort keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq} } )
                    {
                        $fileX_s .= "                <SEQ name=\"SEQ_dev".$dev_s."_ch".$ch_s."_seq".$seq_s."\">\n";
                        $fileX_s .= "                     <SEQUENCER>".$seq_s."</SEQUENCER>\n";
                        my $assoSignals_s = "";
                        if(exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{assosignal})
                        {
                            $assoSignals_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{assosignal};
                        }
                        $fileX_s .= "                     <OWNER>".$assoSignals_s."</OWNER>\n";

                        foreach my $codetype_s ( sort keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode} } )
                        {
                            if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry} )
                            {
                                my $codeentry_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{datMicrocode}{$codetype_s}{entry};
                                $fileX_s .= "                     <ENTRY name=\"".$codetype_s."\">\n";
                                $fileX_s .= "                         <ADDRESS>".sprintf("0x%04X",$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcodeentry}{$codeentry_s})."</ADDRESS>\n";
                                $fileX_s .= "                     </ENTRY>\n";
                            }
                        }
                        $fileX_s .= "                </SEQ>\n";
                    }
                    $fileX_s .= "            </UCODE>\n";

                } # foreach my $age_s ( @age_a)
            } # foreach my $ch_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh} )
        } # foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )

        #-----------------------------------------------------------------------------------------------------------------#
        #    close tag </UCODE_REFS> of the xml                                                                           #
        #-----------------------------------------------------------------------------------------------------------------#
        # close xml block
        $fileX_s .= "        </UCODE_REFS>  \n";
        # store the xml part per configset
        $DB_ph->{datCfg}{$CfgIdx_s}{xmlcode} = $fileX_s;

    } # foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )

    # ------------------------------------------------------------------------------------------
    # cleanup compiler suite
    # ------------------------------------------------------------------------------------------
    if ($DB_ph->{rules}{CleanUp} eq "full")
    {
        foreach my $file_s (keys %hashCompilerFiles)
        {
            unlink $DB_ph->{dir}{csources}.$hashCompilerFiles{$file_s};
        }
    }

    return( $fileC_s."\n", $fileH_s."\n", $smartR_s.$sourceR_s.$fileR_s );

}

#---------------------------------------------------------------------------------------------------
#
# expandMacro - expand the makros insode the code snippet
#
#
# \param   [0] [in]     $code_s  - code sting
#
# \return  $code_s  - expande code string
#
#---------------------------------------------------------------------------------------------------
sub expandMacro
{
    my $in_string_s = $_[0];
    my $type_s      = $_[1];
    my $out_string_s;

    my %Macro_h =
    (
        # -----------------------------------------------------------------------------------------------------------------------------
        # macros for Device eMGS625
        #
        #  device hold 2 channels each with 2 sequencer
        #
        T0 =>
        {
            # -------------------------------------------------------------------------------------------------------------------------------
            # READADC_xxx  : read dac value to the lower byte of the ir register (during action the ir is overwritten)
            # -------------------------------------------------------------------------------------------------------------------------------
            READADC_DAC1     => { string => "                        ldirl 94h    _rst;      * Load address low byte                                 \n".
                                            "                        cp    ir    spi_add;    * Copy address to SPI address register                  \n".
                                            "                        rdspi;                  * Start SPI read                                        \n".
                                            "                        jmpr  1;                * Wait for SPI read to finish                           \n".
                                            "                        cp    spi_data  ir;     * Copy result to ir register - result is in lower 8 bit \n",
                                },
            READADC_DAC2     => { string => "                        ldirl 95h    _rst;      * Load address low byte                                 \n".
                                            "                        cp    ir    spi_add;    * Copy address to SPI address register                  \n".
                                            "                        rdspi;                  * Start SPI read                                        \n".
                                            "                        jmpr  1;                * Wait for SPI read to finish                           \n".
                                            "                        cp    spi_data  ir;     * Copy result to ir register - result is in lower 8 bit \n",
                                },
            READADC_DAC3     => { string => "                        ldirl 96h    _rst;      * Load address low byte                                 \n".
                                            "                        cp    ir    spi_add;    * Copy address to SPI address register                  \n".
                                            "                        rdspi;                  * Start SPI read                                        \n".
                                            "                        jmpr  1;                * Wait for SPI read to finish                           \n".
                                            "                        cp    spi_data  ir;     * Copy result to ir register - result is in lower 8 bit \n",
                                },
            READADC_DAC4     => { string => "                        ldirl 97h    _rst;      * Load address low byte                                 \n".
                                            "                        cp    ir    spi_add;    * Copy address to SPI address register                  \n".
                                            "                        rdspi;                  * Start SPI read                                        \n".
                                            "                        jmpr  1;                * Wait for SPI read to finish                           \n".
                                            "                        cp    spi_data  ir;     * Copy result to ir register - result is in lower 8 bit \n",
                                },
        },
        # -------------------------------------------------------------------------------------------------------------------------------
        # macros for Device eMGS3325
        #
        #  device hold 3 channels each with 2 sequencer
        #
        T1 =>
        {
            # -------------------------------------------------------------------------------------------------------------------------------
            # READADC_xxx  : read dac value to the lower byte of the ir register (during action the ir is overwritten)
            # -------------------------------------------------------------------------------------------------------------------------------
            READADC_DAC1     => { string => "                        ldirl 77h    _rst;      * Load address low byte                                 \n".
                                            "                        cp    ir    spi_add;    * Copy address to SPI address register                  \n".
                                            "                        rdspi;                  * Start SPI read                                        \n".
                                            "                        jmpr  1;                * Wait for SPI read to finish                           \n".
                                            "                        cp    spi_data  ir;     * Copy result to ir register - result is in lower 8 bit \n",
                                },
            READADC_DAC2     => { string => "                        ldirl 77h    _rst;      * Load address low byte                                 \n".
                                            "                        cp    ir    spi_add;    * Copy address to SPI address register                  \n".
                                            "                        rdspi;                  * Start SPI read                                        \n".
                                            "                        jmpr  1;                * Wait for SPI read to finish                           \n".
                                            "                        cp    spi_data  ir;     * Copy result to ir register - result is in lower 8 bit \n".
                                            "                        shr8  ir;               * Shift right 8 bits  - result is in lower 8 bit        \n",
                                },
            READADC_DAC3     => { string => "                        ldirl 78h    _rst;      * Load address low byte                                 \n".
                                            "                        cp    ir    spi_add;    * Copy address to SPI address register                  \n".
                                            "                        rdspi;                  * Start SPI read                                        \n".
                                            "                        jmpr  1;                * Wait for SPI read to finish                           \n".
                                            "                        cp    spi_data  ir;     * Copy result to ir register - result is in lower 8 bit \n",
                                },
            READADC_DAC4     => { string => "                        ldirl 78h    _rst;      * Load address low byte                                 \n".
                                            "                        cp    ir    spi_add;    * Copy address to SPI address register                  \n".
                                            "                        rdspi;                  * Start SPI read                                        \n".
                                            "                        jmpr  1;                * Wait for SPI read to finish                           \n".
                                            "                        cp    spi_data  ir;     * Copy result to ir register - result is in lower 8 bit \n".
                                            "                        shr8  ir;               * Shift right 8 bits  - result is in lower 8 bit        \n",
                                },
            READADC_DAC5     => { string => "                        ldirl 79h    _rst;      * Load address low byte                                 \n".
                                            "                        cp    ir    spi_add;    * Copy address to SPI address register                  \n".
                                            "                        rdspi;                  * Start SPI read                                        \n".
                                            "                        jmpr  1;                * Wait for SPI read to finish                           \n".
                                            "                        cp    spi_data  ir;     * Copy result to ir register - result is in lower 8 bit \n",
                                },
            READADC_DAC6     => { string => "                        ldirl 79h    _rst;      * Load address low byte                                 \n".
                                            "                        cp    ir    spi_add;    * Copy address to SPI address register                  \n".
                                            "                        rdspi;                  * Start SPI read                                        \n".
                                            "                        jmpr  1;                * Wait for SPI read to finish                           \n".
                                            "                        cp    spi_data  ir;     * Copy result to ir register - result is in lower 8 bit \n".
                                            "                        shr8  ir;               * Shift right 8 bits  - result is in lower 8 bit        \n",
                                },
        }
    );

    # Parse the whole text file char by char and look for a keyword MACRO
    while($in_string_s =~ m~((MACRO:)|.)~gs)
    {
        my $read_s = $1;
        if ( $read_s eq 'MACRO:' ) # Check if a keyword MACRO was found
        {
            $in_string_s =~ m~([^\n]*)~gs; # Extract all text in a [% %] block
            my $macro_s   = $1;
            if($macro_s)
            {
                # get macro name and parameter (upt to 2 parameter possible
                #                ( $1)   ($2 )   ($3 )
                $macro_s =~ m~\W*(\w+)\W*(\w*)\W*(\w*)~gs;
                # check if the macro name is known
                my $macro_name_s = $1;
                my $macro_par1_s = $2 if $2;
                my $macro_par2_s = $3 if $3;

                if ( exists $Macro_h{$type_s}{$macro_name_s})
                {
                    my $macrostring_s = $Macro_h{$type_s}{$macro_name_s}{string};
                    $macrostring_s =~ s~${Macro_h{$type_s}{$macro_name_s}{par1}}~$macro_par1_s~ if exists $Macro_h{$type_s}{$macro_name_s}{par1};
                    $macrostring_s =~ s~${Macro_h{$type_s}{$macro_name_s}{par2}}~$macro_par2_s~ if exists $Macro_h{$type_s}{$macro_name_s}{par2};

                    $out_string_s   .= "* ##################################################################################################\n".
                                       "* makro expansion [".$type_s."]: >".$macro_s."<\n";
                    $out_string_s   .= "* ##################################################################################################\n";
                    $out_string_s   .= $macrostring_s;
                    $out_string_s   .= "* ##################################################################################################\n";
                }
            }
        }
        else
        {
          $out_string_s .= $read_s; # We found a char different to the keyword
        }
    }


    return $out_string_s;
}


#---------------------------------------------------------------------------------------------------
# END eval_Code
#---------------------------------------------------------------------------------------------------

