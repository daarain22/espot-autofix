#<RBHead>
#************************************************************************
#                                                                       *
#                      ROBERT BOSCH GMBH                                *
#                          STUTTGART                                    *
#                                                                       *
#          Alle Rechte vorbehalten - All rights reserved                *
#                                                                       *
#************************************************************************
#
#************************************************************************
#    Administrative Information (automatically filled in by eASEE)      *
#************************************************************************
#
# $Filename__:$
#
# $Author____:$
#
# $Function__:$
#
#************************************************************************
# $Domain____:$
# $User______:$
# $Date______:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
# $Type______:$
# $State_____:$
# $Generated_:$
#************************************************************************
#
# $UniqueName:$
# $Component_:$
#
#
#************************************************************************
#</RBHead>

package rba_Emm_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

sub GetIfxIntVolMonConf
{
    my $IntVolMonConf_s = $_[0];

    my %IntVolMonConf_h =
    (
        'value5V594' =>
        {
            value => 244
        },
        'value5V571' =>
        {
            value => 243
        },
        'value5V548' =>
        {
            value => 242
        },

        'value5V525' =>
        {
            value => 241        # 0xF1
        },

        'value5V502' =>
        {
            value => 240
        },
        'value5V479' =>
        {
            value => 239
        },
        'value5V456' =>
        {
            value => 238
        },
        'value5V433' =>
        {
            value => 237
        },
        'value5V410' =>
        {
            value => 236
        },
        'value5V387' =>
        {
            value => 235
        },
#----------------------------------------------------------------------
        'value3V679' =>
        {
            value => 161
        },
        'value3V656' =>
        {
            value => 160
        },
        'value3V633' =>
        {
            value => 159
        },

        'value3V610' =>
        {
            value => 158        # 0x9E
        },

        'value3V587' =>
        {
            value => 157
        },
        'value3V564' =>
        {
            value => 156
        },
        'value3V541' =>
        {
            value => 155
        },
        'value3V518' =>
        {
            value => 154
        },
        'value3V495' =>
        {
            value => 153
        },
        'value3V472' =>
        {
            value => 152
        },
#----------------------------------------------------------------------
        'value1V44881' =>
        {
            value => 255
        },
        'value1V44304' =>
        {
            value => 254
        },
        'value1V43727' =>
        {
            value => 253
        },

        'value1V4315' =>
        {
            value => 252        # 0xFC
        },

        'value1V42573' =>
        {
            value => 251
        },
        'value1V41996' =>
        {
            value => 250
        },
        'value1V41419' =>
        {
            value => 249
        },
        'value1V40842' =>
        {
            value => 248
        },
        'value1V40265' =>
        {
            value => 247
        },
        'value1V39688' =>
        {
            value => 246
        }
    );

    return $IntVolMonConf_h{$IntVolMonConf_s}{value};       # reference to the anonymous hash (sub hash)
}

# --------------------------------------------------------------------------
# GetJdpReactionConf: This function return the action configuration.
#
# Parameters:
# $_[0]: action string
#
# returns the configuration for the chosen action
# --------------------------------------------------------------------------
sub GetJdpReactionConf
{
    my $RfStatusConf_s = $_[0];

    my %RfStatusConf_h =
    (
        NoActn =>
        {
            cf => 4,
            MachineType =>
            {
                MCU_RB_JDP_UC1_DEV3 => 1,       # could be relevant later...
            }
        },
        NMI =>
        {
            cf => 1,
            MachineType =>
            {
                MCU_RB_JDP_UC1_DEV3 => 1,
            }
        },
        Reset =>
        {
            cf => 2,
            MachineType =>
            {
                MCU_RB_JDP_UC1_DEV3 => 1,
            }
        },
        IRQ =>
        {
            cf => 3,
            IRQflag => "IRQ",
            MachineType =>
            {
                MCU_RB_JDP_UC1_DEV3 => 1,
            }
        }
    );

    return \%{$RfStatusConf_h{$RfStatusConf_s}};       # reference to the anonymous hash (sub hash)
}

# --------------------------------------------------------------------------
# GetIfxReactionConf: This function return the action configuration.
#
# Parameters:
# $_[0]: action string
#
# returns the configuration for the chosen action
# --------------------------------------------------------------------------
sub GetIfxReactionConf
{
    my $AlmGrpConf_s = $_[0];

#    print $AlmGrpConf_s . "\n";

    my %AlmGrpConf_h =
    (
        NoActn =>
        {
            cf0 => 0,
            cf1 => 0,
            cf2 => 0,
            MachineType =>
            {
                MCU_RB_IFX_UC1_DEV3 => 1,
            }
        },
        NMI =>
        {
            cf0 => 1,
            cf1 => 0,
            cf2 => 1,
            MachineType =>
            {
                MCU_RB_IFX_UC1_DEV3 => 1,
            }
        },
        Reset =>
        {
            cf0 => 0,
            cf1 => 1,
            cf2 => 1,
            MachineType =>
            {
                MCU_RB_IFX_UC1_DEV3 => 1,
            }
        },
        IRQ0 =>
        {
            cf0 => 0,
            cf1 => 1,
            cf2 => 0,
            IGCSflag => "IGCS0",
            MachineType =>
            {
                MCU_RB_IFX_UC1_DEV3 => 1,
            }
        },
        IRQ1 =>
        {
            cf0 => 1,
            cf1 => 1,
            cf2 => 0,
            IGCSflag => "IGCS1",
            MachineType =>
            {
                MCU_RB_IFX_UC1_DEV3 => 1,
            }
        },
        IRQ2 =>
        {
            cf0 => 0,
            cf1 => 0,
            cf2 => 1,
            IGCSflag => "IGCS2",
            MachineType =>
            {
                MCU_RB_IFX_UC1_DEV3 => 1,
            }
        }
    );

    #print $AlmGrpConf_h{$AlmGrpConf_s}{cf0};
    return \%{$AlmGrpConf_h{$AlmGrpConf_s}};       # reference to the anonymous hash (sub hash)
}

# approach for dev3+ eiger configuration
sub GetStErrorBitPos
{
    my %RfStatusSpec_h =
    (
        TEMP_ERROR
        {
            MachineType =>
            {
                # bit position device dependet
                MCU_RB_JDP_UC1_DEV3_ALL => 0,
                MCU_RB_ST_UC1_DEV3PLUS_C1 => 0,
            }
        }
        LVD_ERROR
        {
            MachineType =>
            {
                # bit position device dependet
                MCU_RB_JDP_UC1_DEV3_ALL => 1,
                MCU_RB_ST_UC1_DEV3PLUS_C1 => 1,
            }
        }
        HVD_ERROR
        {
            MachineType =>
            {
                # bit position device dependet
                MCU_RB_JDP_UC1_DEV3_ALL => 2,
                MCU_RB_ST_UC1_DEV3PLUS_C1 => 2,
            }
        }
        # and so on...
    )
}

# --------------------------------------------------------------------------
# GetJdpErrorBitPos: This functions returns the error bit position for the
#                    configuration build.
#
# Parameters:
# $_[0]: error group string
# $_[1]: error string
#
# returns the bit position of the given error string
# --------------------------------------------------------------------------
sub GetJdpErrorBitPos                   # JDP fault specifications
{
    my $RfStatus_s = $_[0];
    my $RfStatusError_s = $_[1];

    my %RfStatusSpec_h =
    (
        rba_Emm_RfStatus0 =>
        {
            rba_Emm_00_TempDetect =>
            {
                BitPos => 0,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_01_Lvd =>
            {
                BitPos => 1,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_02_Hvd =>
            {
                BitPos => 2,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_03_DPmcDcfSafetyErr =>
            {
                BitPos => 3,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_04_MemDcfSafetyErr =>
            {
                BitPos => 4,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_05_SscmXferErr =>
            {
                BitPos => 5,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_06_StcuUf =>
            {
                BitPos => 6,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_07_StcuRf =>
            {
                BitPos => 7,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_08_StcuLmbistUser =>
            {
                BitPos => 8,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_09_JtagNpcMon =>
            {
                BitPos => 9,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_10_Rccu0 =>
            {
                BitPos => 10,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_11_Rccu1 =>
            {
                BitPos => 11,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_12_Swt2ResetReq =>
            {
                BitPos => 12,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_13_Swt1ResetReq =>
            {
                BitPos => 13,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_14_Swt0InterruptReq =>
            {
                BitPos => 14,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_15_Swt0ResetReq =>
            {
                BitPos => 15,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_16_MemuRamCorErr =>
            {
                BitPos => 16,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_17_MemuRamUncorErr =>
            {
                BitPos => 17,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_18_MemuRamBuffOvf =>
            {
                BitPos => 18,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_19_MemuPerCorErr =>
            {
                BitPos => 19,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_20_MemuPerUncorErr =>
            {
                BitPos => 20,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_21_MemuPerBuffOvf =>
            {
                BitPos => 21,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_22_MemuFlsMemCorErr =>
            {
                BitPos => 22,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_23_MemuFlsMemUncorErr =>
            {
                BitPos => 23,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_24_MemuFlsMemBuffOvf =>
            {
                BitPos => 24,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_25_ImaR =>
            {
                BitPos => 25,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_26_ImaW =>
            {
                BitPos => 26,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_27_SarbWdg =>
            {
                BitPos => 27,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_28_SarNWdg =>
            {
                BitPos => 28,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_29_FmPll0 =>
            {
                BitPos => 29,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_30_FmPll1 =>
            {
                BitPos => 30,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_31_Cmu0Osc =>
            {
                BitPos => 31,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            }
        },

        rba_Emm_RfStatus1 =>
        {
            rba_Emm_32_Cmu0Pll =>
            {
                BitPos => 0,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_33_CmuCompSubsys =>
            {
                BitPos => 1,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_34_CmuOther =>
            {
                BitPos => 2,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_35_PeriphXbarTransMonMis =>
            {
                BitPos => 3,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_36_EdcEccFlash =>
            {
                BitPos => 4,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_37_EdcEccFlashC =>
            {
                BitPos => 5,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_38_EncErrFlash =>
            {
                BitPos => 6,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_39_AddrFdbkErrFlashC =>
            {
                BitPos => 7,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_40_CompXbarTransMonMis =>
            {
                BitPos => 8,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_41_OnCalRamErr =>
            {
                BitPos => 9,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_42_SafeCalErr =>
            {
                BitPos => 10,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_43_AddrFdbkErrPramRamLwbErr =>
            {
                BitPos => 11,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_44_MpuErr =>
            {
                BitPos => 12,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_45_EdcErrPram =>
            {
                BitPos => 13,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_46_Dft1 =>
            {
                BitPos => 14,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_47_Dft2 =>
            {
                BitPos => 15,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_48_Dft3 =>
            {
                BitPos => 16,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_49_Dft4 =>
            {
                BitPos => 17,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_50_SafetyCoreExcept =>
            {
                BitPos => 18,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_51_LockstepMode =>
            {
                BitPos => 19,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_52_SafeMode =>
            {
                BitPos => 20,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_53_CompensDisable =>
            {
                BitPos => 21,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_54_EinErr =>
            {
                BitPos => 22,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            },
            rba_Emm_55_Swt3ResetReq =>
            {
                BitPos => 23,
                MachineType =>
                {
                    MCU_RB_JDP_UC1_DEV3 => 1,
                }
            }
        }
    );

    #TODO: Error Handling (error exists, group exists, machine type exists)

    return $RfStatusSpec_h{$RfStatus_s}{$RfStatusError_s}{BitPos};
}

# --------------------------------------------------------------------------
# GetIfxErrorBitPos: This functions returns the error bit position for the
#                    configuration build.
#
# Parameters:
# $_[0]: error group string
# $_[1]: error string
#
# returns the bit position of the given error string
# --------------------------------------------------------------------------
sub GetIfxErrorBitPos                               # IFX fault specification
{
    my $AlmGrp_s = $_[0];
    my $AlmGrpError_s = $_[1];

    my %Result_h;

    my %AlmGrpSpec_h =
    (
        rba_Emm_AlmGrp0 =>
        {
            rba_Emm_00_Cpu0LockstepCmpErr =>
            {
                BitPos => 0,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                }
            },
            rba_Emm_01_Cpu0MpuErr =>
            {
                BitPos => 1,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_03_Cpu0PcacheTagramEccUncorrErr =>
            {
                BitPos => 3,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
               }
            },
            rba_Emm_04_Cpu0PcacheTagramAddrErr =>
            {
                BitPos => 4,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_05_Cpu0PcacheTagramAddrBuffOvf =>
            {
                BitPos => 5,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_06_Cpu0PsprEccSingleBitCorr =>
            {
                BitPos => 6,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_07_Cpu0PsprEccUncorrErr =>
            {
                BitPos => 7,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_08_Cpu0PsprAddrErr =>
            {
                BitPos => 8,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_09_Cpu0PsprAddrBuffOvf =>
            {
                BitPos => 9,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_10_Cpu0DsprEccSingleBitCorrNotif =>
            {
                BitPos => 10,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_11_Cpu0DsprEccUncorrErr =>
            {
                BitPos => 11,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_12_Cpu0DsprAddrErr =>
            {
                BitPos => 12,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_13_Cpu0DsprAddrBuffOvf =>
            {
                BitPos => 13,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_14_Cpu0DsprEccSingleBitCorrNotif =>
            {
                BitPos => 14,
                MachineType =>
                {


                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_15_Cpu0DsprEccUncorrErr =>
            {
                BitPos => 15,
                MachineType =>
                {


                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_16_Cpu0DsprAddrErr =>
            {
                BitPos => 16,
                MachineType =>
                {


                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_17_Cpu0DsprAddrBuffOvf =>
            {
                BitPos => 17,
                MachineType =>
                {


                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_18_Cpu0CombPmiSriAlarm =>
            {
                BitPos => 18,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_19_Cpu0CombDmiSriAlarm =>
            {
                BitPos => 19,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            }
        },

        rba_Emm_AlmGrp1 =>
        {
            rba_Emm_00_Cpu1LockstepCmpErr =>
            {
                BitPos => 0,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_01_Cpu1MpuErr =>
            {
                BitPos => 1,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_03_Cpu1PcacheTagramEccUncorrErr =>
            {
                BitPos => 3,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_04_Cpu1PcacheTagramAddrErr =>
            {
                BitPos => 4,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_05_Cpu1PcacheTagramAddrBuffOvf =>
            {
                BitPos => 5,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_06_Cpu1PsprEccSingleBitCorr =>
            {
                BitPos => 6,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_07_Cpu1PsprEccUncorrErr =>
            {
                BitPos => 7,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_08_Cpu1PsprAddrErr =>
            {
                BitPos => 8,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_09_Cpu1PsprAddrBuffOvf =>
            {
                BitPos => 9,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_10_Cpu1DsprEccSingleBitCorrNotif =>
            {
                BitPos => 10,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_11_Cpu1DsprEccUncorrErr =>
            {
                BitPos => 11,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_12_Cpu1DsprAddrErr =>
            {
                BitPos => 12,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_13_Cpu1DsprAddrBuffOvf =>
            {
                BitPos => 13,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_14_Cpu1DcacheAndTagramEccCorr =>
            {
                BitPos => 14,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_15_Cpu1DcacheAndTagramEccUncorrErr =>
            {
                BitPos => 15,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_16_Cpu1DcacheAndTagramAddrErr =>
            {
                BitPos => 16,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_17_Cpu1DcacheAndTagramAddrBuffOvf =>
            {
                BitPos => 17,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_18_Cpu1CombPmiSriAlarm =>
            {
                BitPos => 18,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_19_Cpu1CombDmiSriAlarm =>
            {
                BitPos => 19,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            }
        },
        rba_Emm_AlmGrp2 =>
        {
            rba_Emm_02_PmuPflashEccSingleBitCorrNotif =>
            {
                BitPos => 2,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_03_PmuPflashEccDoubleBitCorrNotif =>
            {
                BitPos => 3,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_04_PmuPflashEccNonCorrMultiBitAddrErr =>
            {
                BitPos => 4,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_05_PmuPflashAddrErr =>
            {
                BitPos => 5,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_06_PmuPflashAddrBuffOvf =>
            {
                BitPos => 6,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_07_PmuPflashEccMonitorErr =>
            {
                BitPos => 7,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_08_PmuPflashEdcCmpErr =>
            {
                BitPos => 8,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_15_LmuSramEccMonEccErr =>
            {
                BitPos => 15,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_16_LmuConfigAndMemAccessProtectErr =>
            {
                BitPos => 16,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_17_LmuSramEccSingleBitCorrNotif =>
            {
                BitPos => 17,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_18_LmuSramEccUnCorrErr =>
            {
                BitPos => 18,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_19_LmuSramAddrErr =>
            {
                BitPos => 19,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_20_LmuSramAddrBuffOvf =>
            {
                BitPos => 20,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_21_SriEccAddrPhaseErr =>
            {
                BitPos => 21,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_22_SriEccWritePhaseErr =>
            {
                BitPos => 22,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_23_SriEccReadPhaseErr =>
            {
                BitPos => 23,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_24_DmaIntDmaDataPathEdcErr =>
            {
                BitPos => 24,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_25_IrIntrptMon =>
            {
                BitPos => 25,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_26_IomPinMismatch =>
            {
                BitPos => 26,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_29_SmuRecovTimer0Timeout =>
            {
                BitPos => 29,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_30_SmuRecovTimer1Timeout =>
            {
                BitPos => 30,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_31_SmuFspFaultStateActiv =>
            {
                BitPos => 31,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
        },
        rba_Emm_AlmGrp3 =>
        {
            rba_Emm_00_ScuCguSysPllOscWdtOutOfRangeInputClk =>
            {
                BitPos => 0,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_01_ScuCguSysPllVcoLossOfLockEvent =>
            {
                BitPos => 1,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_02_ScuCguPllErayVcoLossOfLockEvent =>
            {
                BitPos => 2,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_03_ScuCguClkMonOutOfRangeFrequStm =>
            {
                BitPos => 3,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_04_ScuCguClkMonOutOfRangeFrequPllEray =>
            {
                BitPos => 4,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_05_ScuCguClkMonOutOfRangeFrequSysPll =>
            {
                BitPos => 5,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_06_ScuCguClkMonOutOfRangeFrequSri =>
            {
                BitPos => 6,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_07_ScuCguClkMonOutOfRangeFrequSpb =>
            {
                BitPos => 7,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_08_ScuCguClkMonOutOfRangeFrequCpu0 =>
            {
                BitPos => 8,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_09_ScuCguClkMonOutOfRangeFrequAdc =>
            {
                BitPos => 9,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_11_ScuEvr1V3DigitalUnderVoltage =>
            {
                BitPos => 11,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_12_ScuEvr1V3DigitalOverVoltage =>
            {
                BitPos => 12,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_13_ScuEvr3V3UnderVoltage =>
            {
                BitPos => 13,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_14_ScuEvr3V3OverVoltage =>
            {
                BitPos => 14,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_15_ScuEvrPri5VInSplyUnderVoltage =>
            {
                BitPos => 15,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_16_ScuEvrPri5VInSplyOverVoltage =>
            {
                BitPos => 16,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_17_ScuWdtsSafetyWdgTimeOut =>
            {
                BitPos => 17,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_18_ScuWdtcpu0WdgCpu0TimeOut =>
            {
                BitPos => 18,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_19_ScuWdtcpu1WdgCpu1TimeOut =>
            {
                BitPos => 19,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_20_ScuWdtcpu2WdgCpu2TimeOut =>
            {
                BitPos => 20,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_21_ScuWdtAnyWdgTimeOut =>
            {
                BitPos => 21,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_22_SpbPeriphRegAccProtAccEnErr =>
            {
                BitPos => 22,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_25_ScuDtsDieTempSensorUnderflow =>
            {
                BitPos => 25,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_26_ScuDtsDieTempSensorOvf =>
            {
                BitPos => 26,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_27_RegisterMonErrDetection =>
            {
                BitPos => 27,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_28_ScuLscuScuConfigErr =>
            {
                BitPos => 28,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_29_ScuExtEmgcyStopEvent =>
            {
                BitPos => 29,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_30_SriSharedResInterconnBusErr =>
            {
                BitPos => 30,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_31_SpbSysPeriphBusErr =>
            {
                BitPos => 31,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            }
        },
        rba_Emm_AlmGrp4 =>
        {
            rba_Emm_00_GtmSramSingleBitCorr =>
            {
                BitPos => 0,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_01_GtmSramNonCorrErr =>
            {
                BitPos => 1,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_02_GtmSramAddrErr =>
            {
                BitPos => 2,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_03_GtmSramAddrBuffOvf =>
            {
                BitPos => 3,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_04_CanSramSingleBitCorr =>
            {
                BitPos => 4,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_05_CanSramUncorrErr =>
            {
                BitPos => 5,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_06_CanSramAddrErr =>
            {
                BitPos => 6,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_07_CanSramAddrBuffOvf =>
            {
                BitPos => 7,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_08_FlexraySramEccSingleBitCorr =>
            {
                BitPos => 8,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_09_FlexraySramEccUncorrErr =>
            {
                BitPos => 9,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_10_FlexraySramAddrErr =>
            {
                BitPos => 10,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_11_FlexraySramAddrBuffOvf =>
            {
                BitPos => 11,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_12_EmemSramEccSingleBitCorr =>
            {
                BitPos => 12,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_13_EmemSramEccUncorrErr =>
            {
                BitPos => 13,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_15_EmemSramAddrBuffOvf =>
            {
                BitPos => 15,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_16_MiscSramEccSingleBitCorr =>
            {
                BitPos => 16,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_17_MiscSramEccUncorrErr =>
            {
                BitPos => 17,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_18_MiscSramAddrErr =>
            {
                BitPos => 18,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_19_MiscSramAddrBuffOvf =>
            {
                BitPos => 19,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            }
        },
        rba_Emm_AlmGrp5 =>
        {
            rba_Emm_00_SoftwareAlarm0 =>
            {
                BitPos => 0,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_01_SoftwareAlarm1 =>
            {
                BitPos => 1,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_02_SoftwareAlarm2 =>
            {
                BitPos => 2,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_03_SoftwareAlarm3 =>
            {
                BitPos => 3,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_04_SoftwareAlarm4 =>
            {
                BitPos => 4,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_05_SoftwareAlarm5 =>
            {
                BitPos => 5,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_06_SoftwareAlarm6 =>
            {
                BitPos => 6,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_07_SoftwareAlarm7 =>
            {
                BitPos => 7,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_08_SoftwareAlarm8 =>
            {
                BitPos => 8,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_09_SoftwareAlarm9 =>
            {
                BitPos => 9,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_10_SoftwareAlarm10 =>
            {
                BitPos => 10,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_11_SoftwareAlarm11 =>
            {
                BitPos => 11,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_12_SoftwareAlarm12 =>
            {
                BitPos => 12,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_13_SoftwareAlarm13 =>
            {
                BitPos => 13,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_14_SoftwareAlarm14 =>
            {
                BitPos => 14,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_15_SoftwareAlarm15 =>
            {
                BitPos => 15,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV2_ALL => 1,
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            }
        },
        #16-31 reserved
        rba_Emm_AlmGrp6 =>
        {
            rba_Emm_01_Cpu2MpuErr =>
            {
                BitPos => 1,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_02_Cpu2PcacheTagramEccCorr =>
            {
                BitPos => 2,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_03_Cpu2PcacheTagramEccUncorrErr =>
            {
                BitPos => 3,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_04_Cpu2PcacheTagramAddrErr =>
            {
                BitPos => 4,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_05_Cpu2PcacheTagramAddrBuffOvf =>
            {
                BitPos => 5,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_06_Cpu2PsprEccSingleBitCorr =>
            {
                BitPos => 6,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_07_Cpu2PsprEccUncorrErr =>
            {
                BitPos => 7,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_08_Cpu2PsprAddrErr =>
            {
                BitPos => 8,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_09_Cpu2PsprAddrBuffOvf =>
            {
                BitPos => 9,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_10_Cpu2DcacheAndTagramEccCorr =>
            {
                BitPos => 10,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_11_Cpu2DcacheAndTagramEccUncorrErr =>
            {
                BitPos => 11,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_12_Cpu2DcacheAndTagramAddrErr =>
            {
                BitPos => 12,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_13_Cpu2DcacheAndTagramAddrBuffOvf =>
            {
                BitPos => 13,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_14_Cpu2DsprEccSingleBitCorrNotif =>
            {
                BitPos => 14,
                MachineType =>
                {

                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_15_Cpu2DsprEccUncorrErr =>
            {
                BitPos => 15,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_16_Cpu2DsprAddrErr =>
            {
                BitPos => 16,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_17_Cpu2DsprAddrBuffOvf =>
            {
                BitPos => 17,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_18_Cpu2CombPmiSriAlarm =>
            {
                BitPos => 18,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            },
            rba_Emm_19_Cpu2CombDmiSriAlarm =>
            {
                BitPos => 19,
                MachineType =>
                {
                    MCU_RB_IFX_UC1_DEV3_ALL => 1,
                    MCU_RB_IFX_UC1_DEV4_ALL => 1,
                }
            }
            #20-31 reserved
        }
    );

    if(exists $AlmGrpSpec_h{$AlmGrp_s}{$AlmGrpError_s})
    {
        if(exists $AlmGrpSpec_h{$AlmGrp_s}{$AlmGrpError_s}{MachineType}{GetMcuMachineInfo("MachineDev")})
        {
            $Result_h{BitPos} = $AlmGrpSpec_h{$AlmGrp_s}{$AlmGrpError_s}{BitPos};
            $Result_h{Exists} = 1
        }
        else
        {
            $Result_h{BitPos} = $AlmGrpSpec_h{$AlmGrp_s}{$AlmGrpError_s}{BitPos};
            $Result_h{Exists} = 0
        }
    }
    else
    {
        conf_process::Exit("ERROR: error alarm group $AlmGrp_s or alarm $AlmGrpError_s invalid" );
    }

    return \%Result_h;
}

# --------------------------------------------------------------------------
# GetCpuType: This function reads the machine type information and
#             returns it as an hash.
#
# returns an hash with the machine type informations
# --------------------------------------------------------------------------
sub GetCpuType
{
  my $xMcu_ph;
  my %xCpuType_h;
  $xMcu_ph = conf_process::Pop("Mcu");

  # read Mcu information and fill hash
  #define MCU_RB_MACHINE_FAM             MCU_RB_IFX_UC1
  #define MCU_RB_MACHINE_TYPE            MCU_RB_IFX_UC1_DEV3
  #define MCU_RB_MACHINE_SUBTYPE         MCU_RB_IFX_UC1_DEV3_PRE
                                                                                                # example output
#  $xCpuType_h{FullString} = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};      # MCU_RB_JDP_UC1_DEV3_LQFP
  $xCpuType_h{Family}     = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};          # MCU_RB_JDP_UC1
  $xCpuType_h{Device}     = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineDev}{content};          # MCU_RB_JDP_UC1
  $xCpuType_h{Type}       = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content};         # MCU_RB_JDP_UC1_DEV3
#  $xCpuType_h{SubType}    = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};      # MCU_RB_JDP_UC1_DEV3_LQFP

#  $xCpuType_h{FullString} = "MCU_RB_JDP_UC1_DEV2_LQFP";
#  $xCpuType_h{Family}     = "MCU_RB_JDP_UC1";
#  $xCpuType_h{Type}       = "MCU_RB_JDP_UC1_DEV2";
#  $xCpuType_h{SubType}    = "MCU_RB_JDP_UC1_DEV2_LQFP";

#  $xCpuType_h{FullString} = "MCU_RB_JDP_UC1_DEV4_LQFP";
#  $xCpuType_h{Family}     = "MCU_RB_JDP_UC1";
#  $xCpuType_h{Type}       = "MCU_RB_JDP_UC1_DEV4";
#  $xCpuType_h{SubType}    = "MCU_RB_JDP_UC1_DEV4_LQFP";

  # return complete hash
  return %xCpuType_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetMcuMachineInfo: Read the Machine Type information form Mcu hash
# This function can not be called in the Validate step
#
# Parameters:
# $_[0]: Type of information which sould be returned (MachineFam, MachineType, MachineSubType)
#----------------------------------------------------------------------------------------------------------------------
sub GetMcuMachineInfo
{
    my $InfoType   = $_[0];
    my $McuEcuc_ph = conf_process::Pop("Mcu");

    if (defined $McuEcuc_ph)
    {
        if(defined $McuEcuc_ph->{'McuRbCpuInformation'})
        {
            if($InfoType eq "MachineFam")
            {
                return $McuEcuc_ph->{'McuRbCpuInformation'}{'McuRbMachineFam'}{'content'};
            }
            elsif($InfoType eq "MachineDev")
            {
                return $McuEcuc_ph->{'McuRbCpuInformation'}{'McuRbMachineDev'}{'content'};
            }
            elsif($InfoType eq "MachineType")
            {
                return $McuEcuc_ph->{'McuRbCpuInformation'}{'McuRbMachineType'}{'content'};
            }
            elsif($InfoType eq "MachineSubType")
            {
                return $McuEcuc_ph->{'McuRbCpuInformation'}{'McuRbMachineSubType'}{'content'};
            }
            else
            {
                conf_process::Exit("ERROR: Invalid parameter for GetMcuMachineInfo (valid ones are MachineFam, MachineDev, MachineType, MachineSubType)");
            }
        }
        else
        {
            conf_process::Exit("ERROR: McuRbCpuInformation is not available (GetMcuMachineInfo() can not be called in Mcu_Validate)");
        }
    }
    else
    {
        conf_process::Exit("ERROR: Mcu configuration not available");
    }
}


#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate
{
    my $path_csources_s = $_[1][0];
    my $path_headers_s  = $_[1][1];
    my $path_reports_s  = $_[1][6];
    my $path_scripts_s  = $_[2];

    my $rba_Emm_Configuration_pa;# one configuration array for all
    my $rba_Emm_IrqCfg_ph = undef;

    my $errorPinReport_pa;
    my $errorGroupReport_ph;
    my $intTempMonReport_ph;
    my $intClockMonReport_ph;
    my $intVolMonReport_ph;
    my $postbuildReportData_ph;
    my $portReportData_ph;
    my $dioReportData_ph;

    my $rba_Emm_PesEnable_s;
    my $rba_Emm_AccEnable_s;

    my $rba_Emm_ErrorPinMode_s;

    conf_process::Log("Start " . WhoAmI() . " script");

    # ---------------------------------------------------
    # Get the ECUC values for this module
    # ---------------------------------------------------
    my $emm_ph = conf_process::Pop("rba_Emm");

    my %xCpuType_ch;        # machine typeinformation

    my $rba_Emm_IntTempMonCfg_s;
    my $rba_Emm_IntClockMonCfg_s;
    my $rba_Emm_IntVolMonCfg_s;

    # ---------------------------------------------------
    # get machine type information
    # ---------------------------------------------------
    %xCpuType_ch = GetCpuType();

    # Debug output of CPU HASH
#    print Dumper( \$emm_ph );

    ($rba_Emm_IntTempMonCfg_s, $intTempMonReport_ph) = GetIntTempMonCfg($emm_ph, \%xCpuType_ch);

    ($rba_Emm_IntClockMonCfg_s, $intClockMonReport_ph) = GetIntClockMonCfg($emm_ph, \%xCpuType_ch);

    ($rba_Emm_IntVolMonCfg_s, $intVolMonReport_ph) = GetIntVolMonCfg($emm_ph, \%xCpuType_ch);

#    print Dumper (\$intClockMonReport_ph);

    # ---------------------------------------------------
    # get error pin configuration (push-pull or open-drain)
    # ---------------------------------------------------
    ($rba_Emm_ErrorPinMode_s, $errorPinReport_pa) = GetErrorPinCfg($emm_ph);
#    print "Error Pin mode: " . $rba_Emm_ErrorPinMode_s . "\n";

    # ---------------------------------------------------
    # JDP specific stuff (FCCU)
    # ---------------------------------------------------
    #if($xCpuType_ch{"Type"} eq "MCU_RB_JDP_UC1_DEV3")
    if($xCpuType_ch{"Family"} eq "MCU_RB_JDP_UC1")
    {

        $rba_Emm_PesEnable_s = $emm_ph->{"rba_EmmGeneralJdpCfgDataSet"}{"rba_Emm_PesCfg"}{"rba_Emm_00_PesEnable"}{content};

        ($rba_Emm_Configuration_pa, $errorGroupReport_ph) = GetJdpCfg($emm_ph);

#       print Dumper ( \@{$rba_Emm_Configuration_pa} );

        # get FCCU config here
    }

    # ---------------------------------------------------
    # IFX specific stuff (SMU)
    # ---------------------------------------------------
#    if(($xCpuType_ch{"Type"} eq "MCU_RB_IFX_UC1_DEV3") || ($xCpuType_ch{"Type"} eq "MCU_RB_IFX_UC1_DEV3_B"))
    if($xCpuType_ch{"Family"} eq "MCU_RB_IFX_UC1")
    {
        $rba_Emm_PesEnable_s = $emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_PesCfg"}{"rba_Emm_00_PesEnable"}{content};

        $rba_Emm_AccEnable_s = GetIfxAccEnCfg($emm_ph);

#       print "PES config is: " . $rba_Emm_PesEnable_s . "\n";

#       print $emm_ph->{"rba_EmmIfxCfgDataSet"}{"rba_Emm_AlmGrp1"}{"rba_Emm_09_Cpu0PsprAddrBuffOvf_ErrActn"}{"content"};
        ($rba_Emm_Configuration_pa, $rba_Emm_IrqCfg_ph, $errorGroupReport_ph) = GetIfxCfg($emm_ph);

#        print Dumper ( \@{$rba_Emm_Configuration_pa} );
    }

#    print Dumper( \$emm_ph );

    ($postbuildReportData_ph, $portReportData_ph, $dioReportData_ph) = GenerateCfgC($path_scripts_s,
                 $path_csources_s,
                 $rba_Emm_Configuration_pa,
                 $rba_Emm_PesEnable_s,
                 $rba_Emm_AccEnable_s,
                 $rba_Emm_ErrorPinMode_s,
                 \%xCpuType_ch,
                 $rba_Emm_IrqCfg_ph,
                 $rba_Emm_IntVolMonCfg_s,
                 $rba_Emm_IntClockMonCfg_s,
                 $rba_Emm_IntTempMonCfg_s);

    ForwardGeneralResetCfg();


    GenerateReport($path_reports_s,
                   $errorPinReport_pa,
                   $errorGroupReport_ph,
                   $intTempMonReport_ph,
                   $intClockMonReport_ph,
                   $intVolMonReport_ph,
                   $postbuildReportData_ph,
                   $portReportData_ph,
                   $dioReportData_ph);

}

# --------------------------------------------------------------------------
# GenerateCfgC: This function creates with the ParamDef values and the
#               template file the C configuration file.
#
# Parameters:
# $_[0]: Path to this ECUC processor [IN]
# $_[1]: Destination path for generated C file [IN]
# $_[2]: configuration array with the EMM configuration values [IN]
# $_[3]: value for the PES configuration [IN]
# $_[4]: value for the Access Enable configuration (only for IFX) [IN]
# $_[5]: ErrorPin mode if defined else error string [IN]
# $_[6]: Cpu type hash [IN]
# $_[7]: IRQ configuration [IN]
# $_[8]: internal voltage monitor configuration
# $_[9]: internal clock monitor configuration
# $_[10]:internal temperature monitor configuration
#
# --------------------------------------------------------------------------
sub GenerateCfgC
{
    # ---------------------------------------------------
    # Store supplied information
    # ---------------------------------------------------
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $rba_Emm_Configuration_pa       = $_[2];
    my $rba_Emm_PesEnable_s            = $_[3];
    my $rba_Emm_AccEnable_s            = $_[4];
    my $rba_Emm_ErrorPinMode_s         = $_[5];
    my $xCpuType_ch                    = $_[6];
    my $rba_Emm_IrqCfg_ph              = $_[7];
    my $rba_Emm_IntVolMonCfg_s         = $_[8];
    my $rba_Emm_IntClockMonCfg_s       = $_[9];
    my $rba_Emm_IntTempMonCfg_s        = $_[10];

#    print Dumper (($xCpuType_ch));

    my $nameAction_s                   = (caller(1))[3] . "->" . (caller(0))[3];
    my $nameTemplateFile_s             = 'rba_Emm_Cfg.ct';
    my $nameGenFile_s                  = 'rba_Emm_Cfg.c';
    my $contentsGenFile_s              = '';

    my $rba_Emm_ErrorConfig_s           = '';       # alternate for device independence
    my $rba_Emm_ErrorConfigCall_s       = '';       # alternate for device independence

    # JDP specific
    my $FccuGrpIndex_s      = 0;
    my $FccuBitPosition_s   = 0;
    my $FccuNmiCfg_s        = 0;
    my $FccuResetCfg_s      = 0;
    my $FccuIrqCfg_s        = 0;
    my $FccuNoReactionCfg_s = 0;

    my $FccuErrorPinCfg_s   = 0;

    # IFX specific
    my $AlmGrpIndex_s       = 0;
    my $AlmGrpBitPosition_s = 0;
    my $AlmGrpCf0_s         = 0;
    my $AlmGrpCf1_s         = 0;
    my $AlmGrpCf2_s         = 0;
    my $AlmGrpErrorPin_s    = 0;

    my $IGCS0Flag_s = "false";
    my $IGCS1Flag_s = "false";
    my $IGCS2Flag_s = "false";

    my $rba_Emm_ConfigurationLength_s;

    my $rba_Emm_ErrorPinFlag_s = "false";

    my $rba_Emm_PesEnCfg_s = '';
    my $rba_Emm_AccEnCfg_s = '';
    my $rba_Emm_AccEnableTmp_s;

    my @errorArray_a;

    my $postbuildReportData_ph;
    my $portReportData_ph;
    my $dioReportData_ph;

    # ---------------------------------------------------
    # get the configuration length
    # ---------------------------------------------------
    $rba_Emm_ConfigurationLength_s = @{$rba_Emm_Configuration_pa};

#    print Dumper ($rba_Emm_Configuration_pa);

    # ---------------------------------------------------
    # creates the type specific JDP .c config File
    # ---------------------------------------------------
    #if($xCpuType_ch{"Type"} eq "MCU_RB_JDP_UC1_DEV3")
    if($xCpuType_ch->{"Family"} eq "MCU_RB_JDP_UC1")
    {
        if($rba_Emm_ConfigurationLength_s > 0x0)
        {
            $rba_Emm_ErrorConfigCall_s .= <<EOT;
    rba_Emm_ErrorReactionCfg_tst rba_Emm_ErrorReactionCfg_st;
    Mcu_Rb_ChipId_tst ChipId_st;

    Mcu_Rb_GetChipId(&ChipId_st);
    (void)ChipId_st;

EOT
        }

        foreach my $ErrorGrp_pa (@{$rba_Emm_Configuration_pa})      # walk through all error groups
        {
    #       print $#$ecuc_pa, "\n";       # last index
            if (defined @{$ErrorGrp_pa})
            {
                if(defined @{$ErrorGrp_pa}[0] == 0x0)       # Bit position
                {
                    $FccuBitPosition_s = "0x00000000u";
                }
                else
                {
                    $FccuBitPosition_s = sprintf("%#10.8X", @{$ErrorGrp_pa}[0]);
                    $FccuBitPosition_s =~ tr/X/x/;
                    $FccuBitPosition_s .= "u";
                }
                if(defined @{$ErrorGrp_pa}[1] == 0x0)       # NMI cfg
                {
                    $FccuNmiCfg_s = "0x00000000u";
                }
                else
                {
                    $FccuNmiCfg_s = sprintf("%#10.8X", @{$ErrorGrp_pa}[1]);
                    $FccuNmiCfg_s =~ tr/X/x/;
                    $FccuNmiCfg_s .= "u";
                }
                if(defined @{$ErrorGrp_pa}[2] == 0x0)       # Reset cfg
                {
                    $FccuResetCfg_s = "0x00000000u";
                }
                else
                {
                    $FccuResetCfg_s = sprintf("%#10.8X", @{$ErrorGrp_pa}[2]);
                    $FccuResetCfg_s =~ tr/X/x/;
                    $FccuResetCfg_s .= "u";
                }
                if(defined @{$ErrorGrp_pa}[3] == 0x0)       # IRQ cfg
                {
                    $FccuIrqCfg_s = "0x00000000u";
                }
                else
                {
                    $FccuIrqCfg_s = sprintf("%#10.8X", @{$ErrorGrp_pa}[3]);
                    $FccuIrqCfg_s =~ tr/X/x/;
                    $FccuIrqCfg_s .= "u";

                }
                if(defined @{$ErrorGrp_pa}[4] == 0x0)       # no action cfg ???
                {
                    $FccuNoReactionCfg_s = "0x00000000u";
                }
                else
                {
                    $FccuNoReactionCfg_s = sprintf("%#10.8X", @{$ErrorGrp_pa}[4]);
                    $FccuNoReactionCfg_s =~ tr/X/x/;
                    $FccuNoReactionCfg_s .= "u";
                }

                if(defined @{$ErrorGrp_pa}[5])              # ErrorPin cfg
                {
                    $FccuErrorPinCfg_s = sprintf("%#10.8X", @{$ErrorGrp_pa}[5]);
                    $FccuErrorPinCfg_s =~ tr/X/x/;
                    $FccuErrorPinCfg_s .= "u";
                    $rba_Emm_ErrorPinFlag_s = "true";
                }
                else
                {
                    $FccuErrorPinCfg_s = "0x00000000u";
                }

                # example for the struct filling
                $rba_Emm_ErrorConfigCall_s .= <<EOT;
    rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     = $FccuBitPosition_s;
    rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          = $FccuNmiCfg_s;
    rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        = $FccuResetCfg_s;
    rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          = $FccuIrqCfg_s;
    rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   = $FccuNoReactionCfg_s;
    rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     = $FccuErrorPinCfg_s;
    rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32        = ${FccuGrpIndex_s}u;

EOT

        if($FccuGrpIndex_s == 0)
        {
            $rba_Emm_ErrorConfigCall_s .= <<EOT;
    /* disable RCCU_0 and RCCU_1 (error 10 and 11) error reaction for debugging */
    if((Mcu_Rb_DetectDebugger() == TRUE) && (rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32 == 0x0u))
    {
        rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     |= 0x00000C00uL;
        rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          &= ~0x00000C00uL;
        rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        &= ~0x00000C00uL;
        rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          &= ~0x00000C00uL;
        rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   |= 0x00000C00uL;
        rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     &= ~0x00000C00uL;
    }

EOT
        }

        # chip ID detection needed for JDP Dev4 2.0A
        if(($FccuGrpIndex_s == 0) && ($xCpuType_ch->{"Type"} eq "MCU_RB_JDP_UC1_DEV4_C2"))
        {
            $rba_Emm_ErrorConfigCall_s .= <<EOT;
    /* disable RCCU1 error reaction for JDP Dev4 Cut2.0A */
    if(((ChipId_st.MIDR1.MAJOR_MASK == 0x1u) && (ChipId_st.MIDR1.MINOR_MASK == 0x0u)) && (rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32 == 0x0u))
    {
        /* disable the error reaction for JDP Dev4 Cut2.0A */
        rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     |= 0x00000800uL;
        rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          &= ~0x00000800uL;
        rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        &= ~0x00000800uL;
        rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          &= ~0x00000800uL;
        rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   |= 0x00000800uL;
        rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     &= ~0x00000800uL;
    }

EOT
        }

        if($FccuGrpIndex_s == 1)
        {
          $rba_Emm_ErrorConfigCall_s .= <<EOT;
    /* disable Lockstep mode error reaction for debugging */
    if((Mcu_Rb_DetectDebugger() == TRUE) && (rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32 == 0x1u))
    {
        /* disable lockstep core and XBIC error (error 35 and 40) if debugger is connected */
        rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     |= 0x000C0108uL;
        rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          &= ~0x000C0108uL;
        rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        &= ~0x000C0108uL;
        rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          &= ~0x000C0108uL;
        rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   |= 0x000C0108uL;
        rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     &= ~0x000C0108uL;
    }

EOT
        }

        $rba_Emm_ErrorConfigCall_s .= <<EOT;
    rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the Error group configuration

EOT
            }
            $FccuGrpIndex_s++;
        }

        # ---------------------------------------------------
        # checks the configuration for the error pin exists
        # ---------------------------------------------------
        if($xCpuType_ch->{"Type"} ne "MCU_RB_ST_UC1_DEV3PLUS_C1")
        {

        }
        else
        {
            $rba_Emm_ErrorPinFlag_s = "true";
            $rba_Emm_ErrorPinMode_s = "RBA_EMM_OPENDRAIN";
            $portReportData_ph = '';
            $dioReportData_ph = '';
        }

        if ($rba_Emm_ErrorPinFlag_s eq "true")
        {
            if(($rba_Emm_ErrorPinMode_s eq "RBA_EMM_PUSHPULL") || ($rba_Emm_ErrorPinMode_s eq "RBA_EMM_OPENDRAIN"))
            {
                ($postbuildReportData_ph, $portReportData_ph, $dioReportData_ph) = Forward($rba_Emm_ErrorPinMode_s);       # pushes the error pin configuration

                $rba_Emm_ErrorConfigCall_s .= <<EOT;
    /* Pin B.11 connect to the FCCU */
    rba_Emm_LatchErrorPinConf($rba_Emm_ErrorPinMode_s);
EOT
            }
            else
            {
                my $errorString_s = "Error: mode of the Error Pin is wrong or not defined (push-pull or open-drain)". "\n";
                push (@errorArray_a, $errorString_s);
            }
        }
    }
#    print Dumper ( $rba_Emm_ErrorConfigCall_s );
    #----------------------------------------------------

    # ---------------------------------------------------
    # creates the type specific IFX .c config File
    # ---------------------------------------------------
    if($xCpuType_ch->{"Family"} eq "MCU_RB_IFX_UC1")
    {
        if($rba_Emm_ConfigurationLength_s > 0x0)
        {
            $rba_Emm_ErrorConfigCall_s .= <<EOT;
    rba_Emm_ErrorReactionCfg_tst rba_Emm_ErrorReactionCfg_st;

EOT
        }

        if(defined $rba_Emm_AccEnable_s)        # IFX specific
        {
            if(defined $rba_Emm_AccEnable_s > 0x0)
            {
                $rba_Emm_AccEnableTmp_s = sprintf("%#10.8X", $rba_Emm_AccEnable_s);
                $rba_Emm_AccEnableTmp_s =~ tr/X/x/;
                $rba_Emm_AccEnableTmp_s .= "u";
                $rba_Emm_AccEnCfg_s .= <<EOT;
    rba_Emm_AccEnConfiguration($rba_Emm_AccEnableTmp_s);
EOT
            }
        }

        foreach my $AlmGrp_pa (@{$rba_Emm_Configuration_pa})        # walk through all error groups
        {
    #       print $#$ecuc_pa, "\n";       # last index
            if (defined @{$AlmGrp_pa})
            {

                # c code generation           rba_Emm_SetBitValues(uint32 indexAG, uint32 bitPositions, uint32 cf0, uint32 cf1, uint32 cf2, uint32 errorPins);

                if(@{$AlmGrp_pa}[3] == 0x0)     # IFX specific
                {
                    $AlmGrpBitPosition_s = "0x00000000u";
                }
                else
                {
                    $AlmGrpBitPosition_s = sprintf("%#10.8X", @{$AlmGrp_pa}[3]);
                    $AlmGrpBitPosition_s =~ tr/X/x/;
                    $AlmGrpBitPosition_s .= "u";
                }
                if(@{$AlmGrp_pa}[0] == 0x0)
                {
                    $AlmGrpCf0_s = "0x00000000u";
                }
                else
                {
                    $AlmGrpCf0_s = sprintf("%#10.8X", @{$AlmGrp_pa}[0]);
                    $AlmGrpCf0_s =~ tr/X/x/;
                    $AlmGrpCf0_s .= "u";
                }
                if(@{$AlmGrp_pa}[1] == 0x0)
                {
                    $AlmGrpCf1_s = "0x00000000u";
                }
                else
                {
                    $AlmGrpCf1_s = sprintf("%#10.8X", @{$AlmGrp_pa}[1]);
                    $AlmGrpCf1_s =~ tr/X/x/;
                    $AlmGrpCf1_s .= "u";
                }
                if(@{$AlmGrp_pa}[2] == 0x0)
                {
                    $AlmGrpCf2_s = "0x00000000u";
                }
                else
                {
                    $AlmGrpCf2_s = sprintf("%#10.8X", @{$AlmGrp_pa}[2]);
                    $AlmGrpCf2_s =~ tr/X/x/;
                    $AlmGrpCf2_s .= "u";
                }

                if(defined @{$AlmGrp_pa}[4])
                {
                    $AlmGrpErrorPin_s = sprintf("%#10.8X", @{$AlmGrp_pa}[4]);
                    $AlmGrpErrorPin_s =~ tr/X/x/;
                    $AlmGrpErrorPin_s .= "u";
                    $rba_Emm_ErrorPinFlag_s = "true";
                }
                else
                {
                    $AlmGrpErrorPin_s = "0x00000000u";
                }

                $rba_Emm_ErrorConfigCall_s .= <<EOT;
    rba_Emm_ErrorReactionCfg_st.almGrpBitPosition_u32   = $AlmGrpBitPosition_s;
    rba_Emm_ErrorReactionCfg_st.almGrpCf0_u32           = $AlmGrpCf0_s;
    rba_Emm_ErrorReactionCfg_st.almGrpCf1_u32           = $AlmGrpCf1_s;
    rba_Emm_ErrorReactionCfg_st.almGrpCf2_u32           = $AlmGrpCf2_s;
    rba_Emm_ErrorReactionCfg_st.almGrpErrorPin_u32      = $AlmGrpErrorPin_s;
    rba_Emm_ErrorReactionCfg_st.almGrpIndex_u32         = ${AlmGrpIndex_s}u;

EOT
        if($AlmGrpIndex_s == 3)
        {
          $rba_Emm_ErrorConfigCall_s .= <<EOT;
    /* disable System Peripheral Bus error reaction for debugging */
    if((Mcu_Rb_DetectDebugger() == TRUE) && (rba_Emm_ErrorReactionCfg_st.almGrpIndex_u32 == 3u))
    {
        rba_Emm_ErrorReactionCfg_st.almGrpBitPosition_u32   |= 0x80000000uL;
        rba_Emm_ErrorReactionCfg_st.almGrpCf0_u32           &= ~0x80000000uL;
        rba_Emm_ErrorReactionCfg_st.almGrpCf1_u32           &= ~0x80000000uL;
        rba_Emm_ErrorReactionCfg_st.almGrpCf2_u32           &= ~0x80000000uL;
        rba_Emm_ErrorReactionCfg_st.almGrpErrorPin_u32      &= ~0x80000000uL;
    }

EOT
        }

        $rba_Emm_ErrorConfigCall_s .= <<EOT;
    rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the ALM group configuration

EOT


                # ---------------------------------------------------
                # checks the configuration for the the different IRQ's (0..2)
                # ---------------------------------------------------
#                print Dumper (@{$AlmGrp_pa});
#                if (defined @{$AlmGrp_pa}[5])
#                {
#                    if (@{$AlmGrp_pa}[5] eq "IGCS0")
#                    {
#                        $IGCS0Flag_s = "true";
#                    }
#                    if (@{$AlmGrp_pa}[5] eq "IGCS1")
#                    {
#                        $IGCS1Flag_s = "true";
#                    }
#                    if (@{$AlmGrp_pa}[5] eq "IGCS2")
#                    {
#                        $IGCS2Flag_s = "true";
#                    }
#                }
            }
            $AlmGrpIndex_s++;
        }

        if($rba_Emm_IrqCfg_ph->{'IRQ0'} == 1)
        {
            $rba_Emm_ErrorConfigCall_s .= <<EOT;
    rba_Emm_EnableIGCSx(RBA_EMM_AGC_IGCS0_ISR0);    // RBA_EMM_AGC_IGCS0

EOT
        }
        if($rba_Emm_IrqCfg_ph->{'IRQ1'} == 1)
        {
            $rba_Emm_ErrorConfigCall_s .= <<EOT;
    rba_Emm_EnableIGCSx(RBA_EMM_AGC_IGCS1_ISR1);    // RBA_EMM_AGC_IGCS1

EOT
        }
        if($rba_Emm_IrqCfg_ph->{'IRQ2'} == 1)
        {
            $rba_Emm_ErrorConfigCall_s .= <<EOT;
    rba_Emm_EnableIGCSx(RBA_EMM_AGC_IGCS2_ISR2);    // RBA_EMM_AGC_IGCS2

EOT
        }

        # ---------------------------------------------------
        # checks the configuration for the error pin exists
        # ---------------------------------------------------
        if ($rba_Emm_ErrorPinFlag_s eq "true")
        {
            if(($rba_Emm_ErrorPinMode_s eq "RBA_EMM_PUSHPULL") || ($rba_Emm_ErrorPinMode_s eq "RBA_EMM_OPENDRAIN"))
            {
                ($postbuildReportData_ph, $portReportData_ph, $dioReportData_ph) = Forward($rba_Emm_ErrorPinMode_s);       # pushes the error pin configuration

                $rba_Emm_ErrorConfigCall_s .= <<EOT;
    /* Pin 33.8 connect to the SMU */
    rba_Emm_LatchErrorPinConf($rba_Emm_ErrorPinMode_s);
EOT
            }
            else
            {
                my $errorString_s = "Error: mode of the Error Pin is wrong or not defined (push-pull or open-drain)". "\n";
                push (@errorArray_a, $errorString_s);
            }

        }
    }
    #----------------------------------------------------


    # ---------------------------------------------------
    # Error output with script exit
    # ---------------------------------------------------
    my $arrayLength_s = scalar(@errorArray_a);
#    print "Error messages length: ". $arrayLength_s ."\n";

    if ($arrayLength_s > 0)
    {
       my $tmpOutput_s;
       # error output
       foreach my $ReadErrors_s (@errorArray_a)
       {
          $tmpOutput_s .= $ReadErrors_s . "\n";
          print $ReadErrors_s . "\n";
       }
       conf_process::Exit("Start " . WhoAmI() . " " . $tmpOutput_s );          # exit function with error string output
    }

    # ---------------------------------------------------
    # Load the template file
    # ---------------------------------------------------
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    $contentsGenFile_s = conf_process::GetFileContent('rba_Emm', $dirSource_s . $nameTemplateFile_s);

    # ---------------------------------------------------
    # Insert the generated configuration into template
    # ---------------------------------------------------
    if($xCpuType_ch->{"Family"} eq "MCU_RB_JDP_UC1")
    {
        $contentsGenFile_s =~ s/<\/RBA_EMM_FCCU_PESEN_CONFIG\/>/$rba_Emm_PesEnCfg_s/;
    }
    if($xCpuType_ch->{"Family"} eq "MCU_RB_IFX_UC1")
    {
        $contentsGenFile_s =~ s/<\/RBA_EMM_SMU_PESEN_CONFIG\/>/$rba_Emm_PesEnCfg_s/;
    }

    # ---------------------------------------------------
    # Insert the generated configuration into template
    # ---------------------------------------------------
    if($xCpuType_ch->{"Family"} eq "MCU_RB_IFX_UC1")
    {
        $contentsGenFile_s =~ s/<\/RBA_EMM_SMU_ACCEN_CONFIG\/>/$rba_Emm_AccEnCfg_s/;
    }

    # ---------------------------------------------------
    # Insert the generated configuration into template
    # ---------------------------------------------------
    if($xCpuType_ch->{"Family"} eq "MCU_RB_JDP_UC1")
    {
        if($xCpuType_ch->{"Type"} ne "MCU_RB_ST_UC1_DEV3PLUS_C1")
        {
            $contentsGenFile_s =~ s/<\/RBA_EMM_FCCU_INIT_CONFIG\/>/$rba_Emm_ErrorConfigCall_s/;
        }
        else
        {
        # eiger dev3+ first implementation --> static configuration
# *********************************************************************************************************************

            $rba_Emm_ErrorConfigCall_s = '';    # clear the config and set a static for first implementation eiger 3+

            $rba_Emm_ErrorConfigCall_s .= <<EOT;
    rba_Emm_ErrorReactionCfg_tst rba_Emm_ErrorReactionCfg_st;

    rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     = 0xB6DE0020u;
    rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          = 0xB6DE0020u;
    rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     = 0xB6DE0020u;
    rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32        = 0u;

    rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the Error group configuration

    rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     = 0xFF0FBFFFu;
    rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          = 0xFF0FBFFFu;
    rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     = 0xFF0FBFFFu;
    rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32        = 1u;

    rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the Error group configuration

    rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     = 0x00003FFFu;
    rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          = 0x00003FFFu;
    rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     = 0x00003FFFu;
    rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32        = 2u;

    rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the Error group configuration

    rba_Emm_ErrorReactionCfg_st.fccuBitPosition_u32     = 0x00000001u;
    rba_Emm_ErrorReactionCfg_st.fccuNmiCfg_u32          = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.fccuResetCfg_u32        = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.fccuIrqCfg_u32          = 0x00000000u;
    rba_Emm_ErrorReactionCfg_st.fccuNoReactionCfg_u32   = 0x00000001u;
    rba_Emm_ErrorReactionCfg_st.fccuErrorPinCfg_u32     = 0x00000001u;
    rba_Emm_ErrorReactionCfg_st.fccuGrpIndex_u32        = 3u;

    rba_Emm_SetBitValues(&rba_Emm_ErrorReactionCfg_st);          // set the Error group configuration

    /* Pin B.11 connect to the FCCU */
    rba_Emm_LatchErrorPinConf(RBA_EMM_OPENDRAIN);
EOT

            $contentsGenFile_s =~ s/<\/RBA_EMM_FCCU_INIT_CONFIG\/>/$rba_Emm_ErrorConfigCall_s/;
# *********************************************************************************************************************
        }

    }
    if($xCpuType_ch->{"Family"} eq "MCU_RB_IFX_UC1")
    {
        $contentsGenFile_s =~ s/<\/RBA_EMM_SMU_INIT_CONFIG\/>/$rba_Emm_ErrorConfigCall_s/;
    }

    # ---------------------------------------------------
    # Insert the generated configuration into template
    # ---------------------------------------------------
    if($xCpuType_ch->{"Family"} eq "MCU_RB_JDP_UC1")
    {
        if($xCpuType_ch->{"Type"} ne "MCU_RB_ST_UC1_DEV3PLUS_C1")
        {
            $contentsGenFile_s =~ s/<\/RBA_EMM_INT_TEMP_MON_CONFIG_JDP\/>/$rba_Emm_IntTempMonCfg_s/;
        }
        else
        {
            # eiger dev3+ disable temperature monitoring for the first implementation
            $rba_Emm_IntTempMonCfg_s = '';
            $contentsGenFile_s =~ s/<\/RBA_EMM_INT_TEMP_MON_CONFIG_JDP\/>/$rba_Emm_IntTempMonCfg_s/;
        }
    }
    if($xCpuType_ch->{"Family"} eq "MCU_RB_IFX_UC1")
    {
        $contentsGenFile_s =~ s/<\/RBA_EMM_INT_TEMP_MON_CONFIG_IFX\/>/$rba_Emm_IntTempMonCfg_s/;
    }

    # ---------------------------------------------------
    # Insert the generated configuration into template
    # ---------------------------------------------------
    if($xCpuType_ch->{"Family"} eq "MCU_RB_JDP_UC1")
    {
        if($xCpuType_ch->{"Type"} ne "MCU_RB_ST_UC1_DEV3PLUS_C1")
        {
            $contentsGenFile_s =~ s/<\/RBA_EMM_INT_CLOCK_MON_CONFIG_JDP\/>/$rba_Emm_IntClockMonCfg_s/;
        }
        else
        {
            # eiger dev3+ disable clock monitoring for the first implementation
            $rba_Emm_IntClockMonCfg_s = '';
            $contentsGenFile_s =~ s/<\/RBA_EMM_INT_CLOCK_MON_CONFIG_JDP\/>/$rba_Emm_IntClockMonCfg_s/;
        }
    }
    if($xCpuType_ch->{"Family"} eq "MCU_RB_IFX_UC1")
    {
        $contentsGenFile_s =~ s/<\/RBA_EMM_INT_CLOCK_MON_CONFIG_IFX\/>/$rba_Emm_IntClockMonCfg_s/;
    }

    # ---------------------------------------------------
    # Insert the generated configuration into template
    # ---------------------------------------------------
    if($xCpuType_ch->{"Family"} eq "MCU_RB_JDP_UC1")
    {
        if($xCpuType_ch->{"Type"} ne "MCU_RB_ST_UC1_DEV3PLUS_C1")
        {
            $contentsGenFile_s =~ s/<\/RBA_EMM_INT_VOL_MON_CONFIG_JDP\/>/$rba_Emm_IntVolMonCfg_s/;
        }
        else
        {
            # eiger dev3+ disable voltage monitoring for the first implementation
            $rba_Emm_IntVolMonCfg_s = '';
            $contentsGenFile_s =~ s/<\/RBA_EMM_INT_VOL_MON_CONFIG_JDP\/>/$rba_Emm_IntVolMonCfg_s/;
        }
    }
    if($xCpuType_ch->{"Family"} eq "MCU_RB_IFX_UC1")
    {
        $contentsGenFile_s =~ s/<\/RBA_EMM_INT_VOL_MON_CONFIG_IFX\/>/$rba_Emm_IntVolMonCfg_s/;
    }

    # ---------------------------------------------------
    # Write the filled out template to the output file
    # ---------------------------------------------------
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);

    return ($postbuildReportData_ph, $portReportData_ph, $dioReportData_ph);
}

# --------------------------------------------------------------------------
# GetIfxAccEnCfg: Creates a Access Enable configuration for the SMU with
#                 the given configuration from the ParamDef
#
# Parameters:
# $_[0]: EMM configuration values from EcucValues
#
# returns the Access Enable Cfg for the SMU
# --------------------------------------------------------------------------
sub GetIfxAccEnCfg
{
    my $emm_ph      = $_[0];
    my $rba_Emm_AccEnCfg_s;

    if(defined $emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_AccessEnableCfg"})
    {
        if($emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_AccessEnableCfg"}{"rba_Emm_00_Cpu0AccessEnable"}{content} eq "true")
        {
            $rba_Emm_AccEnCfg_s += 0x00000003;
        }

        if($emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_AccessEnableCfg"}{"rba_Emm_01_Cpu1AccessEnable"}{content} eq "true")
        {
            $rba_Emm_AccEnCfg_s += 0x0000000C;
        }

        if($emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_AccessEnableCfg"}{"rba_Emm_02_Cpu2AccessEnable"}{content} eq "true")
        {
            $rba_Emm_AccEnCfg_s += 0x00000030;
        }

        if($emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_AccessEnableCfg"}{"rba_Emm_03_DmaAccessEnable"}{content} eq "true")
        {
            $rba_Emm_AccEnCfg_s += 0x000007C0;
        }

        if($emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_AccessEnableCfg"}{"rba_Emm_04_HsslAccessEnable"}{content} eq "true")
        {
            $rba_Emm_AccEnCfg_s += 0x00000800;
        }

        if($emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_AccessEnableCfg"}{"rba_Emm_05_EthernetAccessEnable"}{content} eq "true")
        {
            $rba_Emm_AccEnCfg_s += 0x00001000;
        }

        if($emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_AccessEnableCfg"}{"rba_Emm_06_HsmAccessEnable"}{content} eq "true")
        {
            $rba_Emm_AccEnCfg_s += 0x00002000;
        }

        if($emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_AccessEnableCfg"}{"rba_Emm_07_DamAccessEnable"}{content} eq "true")
        {
            $rba_Emm_AccEnCfg_s += 0x01000000;
        }
    }

    # Debug output of CPU HASH
#    print "ACCEN: " . $rba_Emm_AccEnCfg_s ."\n";

    return $rba_Emm_AccEnCfg_s;
}

# --------------------------------------------------------------------------
# GetErrorPinCfg: Checks the ErrorPin configuration for the EMM and returns
#                 the chosen mode.
#
# Parameters:
# $_[0]: EMM configuration values from EcucValues
#
# returns a define string or a error
# --------------------------------------------------------------------------
sub GetErrorPinCfg
{
    my $emm_ph      = $_[0];
    my $returnValue_s;

    my %reportData_h;

    if(exists $emm_ph->{"rba_EmmGeneralJdpCfgDataSet"}{"rba_Emm_ErrorPinCfg"}{"rba_Emm_00_ErrorPinMode"}{content})
    {
        if($emm_ph->{"rba_EmmGeneralJdpCfgDataSet"}{"rba_Emm_ErrorPinCfg"}{"rba_Emm_00_ErrorPinMode"}{content} eq "PushPull")
        {
            $returnValue_s = "RBA_EMM_PUSHPULL";

            $reportData_h{"ErrorPin"}{"Mode"} = "PushPull";
        }
        elsif($emm_ph->{"rba_EmmGeneralJdpCfgDataSet"}{"rba_Emm_ErrorPinCfg"}{"rba_Emm_00_ErrorPinMode"}{content} eq "OpenDrain")
        {
            $returnValue_s = "RBA_EMM_OPENDRAIN";

            $reportData_h{"ErrorPin"}{"Mode"} = "OpenDrain";
        }
        else
        {
            # ERROR
            #print $returnValue_s . "\n";
            $returnValue_s = "ERROR";
        }
    }
    elsif(exists $emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_ErrorPinCfg"}{"rba_Emm_00_ErrorPinMode"}{content})
    {
        if($emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_ErrorPinCfg"}{"rba_Emm_00_ErrorPinMode"}{content} eq "PushPull")
        {
            $returnValue_s = "RBA_EMM_PUSHPULL";

            $reportData_h{"ErrorPin"}{"Mode"} = "PushPull";
        }
        elsif($emm_ph->{"rba_EmmGeneralIfxCfgDataSet"}{"rba_Emm_ErrorPinCfg"}{"rba_Emm_00_ErrorPinMode"}{content} eq "OpenDrain")
        {
            $returnValue_s = "RBA_EMM_OPENDRAIN";

            $reportData_h{"ErrorPin"}{"Mode"} = "OpenDrain";
        }
        else
        {
            # ERROR
            #print $returnValue_s . "\n";
            $returnValue_s = "ERROR";
        }
    }
    else
    {
        $returnValue_s = "ERROR";
    }

    return ($returnValue_s, \%reportData_h);
}

# --------------------------------------------------------------------------
# GetIntTempMonCfg: Create internal temperature monitor configuration
#
# Parameters:
# $_[0]: EMM configuration values from EcucValues
# $_[1]: machine type hash
#
# returns a define string or a error
# --------------------------------------------------------------------------
sub GetIntTempMonCfg
{
    my $emm_ph      = $_[0];
    my $xCpuType_ch = $_[1];
    my $rba_Emm_IntTempMonCfg_s = '';

    my @errorArray_a;

    my %reportData_h;

    my $rba_Emm_LowerValue_s;
    my $rba_Emm_UpperValue_s;
    my $rba_Emm_Result_s;
    my $tmp_s;


    if($xCpuType_ch->{"Family"} eq "MCU_RB_JDP_UC1")
    {
        $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* FCCU Event Enable Register --> disable all  */
    PMCDIG.FEE_TD &= ~((uint32)RBA_EMM_INTTEMPMON_TEMP0 + (uint32)RBA_EMM_INTTEMPMON_TEMP2 + (uint32)RBA_EMM_INTTEMPMON_TEMP3);    // 0 = disable FCCU event

    /* Reset Event Enable Register --> disable all */
    PMCDIG.REE_TD &= ~((uint32)RBA_EMM_INTTEMPMON_TEMP0 + (uint32)RBA_EMM_INTTEMPMON_TEMP2 + (uint32)RBA_EMM_INTTEMPMON_TEMP3);    // 0 = disable system reset
    /* ******************************************************************************************************* */

EOT

        if(exists $emm_ph->{"rba_EmmJdpMonIntTempCfgDataSet"}{"rba_Emm_IntTempMonTemp0"}{content})
        {
            $tmp_s = $emm_ph->{"rba_EmmJdpMonIntTempCfgDataSet"}{"rba_Emm_IntTempMonTemp0"}{content};

            $reportData_h{"rba_Emm_IntTempMonTemp0"}{"Action"} = $tmp_s;

            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* Reset Event Select Register */
    PMCDIG.RES_TD &= ~((uint32)RBA_EMM_INTTEMPMON_TEMP0);    // 0 = destructive reset; 1 = functional reset

EOT

            if($tmp_s eq "FccuEvent")
            {
            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* FCCU Event Enable Register */
    PMCDIG.FEE_TD |= (uint32)RBA_EMM_INTTEMPMON_TEMP0;       // 1 = enable FCCU event

EOT
            }
            elsif($tmp_s eq "DestructiveReset")
            {
            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_TD |= (uint32)RBA_EMM_INTTEMPMON_TEMP0;    // 0 = disable system reset; 1 = enable system reset

EOT
            }
            elsif($tmp_s eq "NoEvent")
            {
                # not needed anymore because all disabled before
            }
            else
            {
                my $errorString_s = "Error: " . $tmp_s . " unsupported tag\n";
                push (@errorArray_a, $errorString_s);
            }

            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* Event Pending Register */
    PMCDIG.EPR_TD = (uint32)RBA_EMM_INTTEMPMON_TEMP0;     // write 1 to clear the status flag
    /* ******************************************************************************************************* */

EOT
        }

        if(exists $emm_ph->{"rba_EmmJdpMonIntTempCfgDataSet"}{"rba_Emm_IntTempMonTemp2"}{content})
        {
            $tmp_s = $emm_ph->{"rba_EmmJdpMonIntTempCfgDataSet"}{"rba_Emm_IntTempMonTemp2"}{content};

            $reportData_h{"rba_Emm_IntTempMonTemp2"}{"Action"} = $tmp_s;

            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* Reset Event Select Register */
    PMCDIG.RES_TD &= ~((uint32)RBA_EMM_INTTEMPMON_TEMP2);    // 0 = destructive reset; 1 = functional reset

EOT

            if($tmp_s eq "FccuEvent")
            {
            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* FCCU Event Enable Register */
    PMCDIG.FEE_TD |= (uint32)RBA_EMM_INTTEMPMON_TEMP2;       // 1 = enable FCCU event

EOT
            }
            elsif($tmp_s eq "DestructiveReset")
            {
            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_TD |= (uint32)RBA_EMM_INTTEMPMON_TEMP2;    // 0 = disable system reset; 1 = enable system reset

EOT
            }
            elsif($tmp_s eq "NoEvent")
            {
                # not needed anymore because all disabled before
            }
            else
            {
                my $errorString_s = "Error: " . $tmp_s . " unsupported tag\n";
                push (@errorArray_a, $errorString_s);
            }

            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* Event Pending Register */
    PMCDIG.EPR_TD = (uint32)RBA_EMM_INTTEMPMON_TEMP2;     // write 1 to clear the status flag
    /* ******************************************************************************************************* */

EOT
        }

        if(exists $emm_ph->{"rba_EmmJdpMonIntTempCfgDataSet"}{"rba_Emm_IntTempMonTemp3"}{content})
        {
            $tmp_s = $emm_ph->{"rba_EmmJdpMonIntTempCfgDataSet"}{"rba_Emm_IntTempMonTemp3"}{content};

            $reportData_h{"rba_Emm_IntTempMonTemp3"}{"Action"} = $tmp_s;

            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* Reset Event Select Register */
    PMCDIG.RES_TD &= ~((uint32)RBA_EMM_INTTEMPMON_TEMP3);    // 0 = destructive reset; 1 = functional reset

EOT

            if($tmp_s eq "FccuEvent")
            {
            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* FCCU Event Enable Register */
    PMCDIG.FEE_TD |= (uint32)RBA_EMM_INTTEMPMON_TEMP3;       // 1 = enable FCCU event

EOT
            }
            elsif($tmp_s eq "DestructiveReset")
            {
            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_TD |= (uint32)RBA_EMM_INTTEMPMON_TEMP3;       // 0 = disable system reset; 1 = enable system reset

EOT
            }
            elsif($tmp_s eq "NoEvent")
            {
                # not needed anymore because all disabled before
            }
            else
            {
                my $errorString_s = "Error: " . $tmp_s . " unsupported tag\n";
                push (@errorArray_a, $errorString_s);
            }

            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* Event Pending Register */
    PMCDIG.EPR_TD = (uint32)RBA_EMM_INTTEMPMON_TEMP3;         // write 1 to clear the status flag
    /* ******************************************************************************************************* */
EOT
        }
    }

    if($xCpuType_ch->{"Family"} eq "MCU_RB_IFX_UC1")
    {
        if((exists $emm_ph->{"rba_EmmIfxMonIntTempCfgDataSet"}{"rba_Emm_00TempMonLowerLimit"}{content}) &&
           (exists $emm_ph->{"rba_EmmIfxMonIntTempCfgDataSet"}{"rba_Emm_00TempMonUpperLimit"}{content}) &&
           (exists $emm_ph->{"rba_EmmIfxMonIntTempCfgDataSet"}{"rba_Emm_01TempMonUpperLimit"}{content}) &&
           (exists $emm_ph->{"rba_EmmIfxMonIntTempCfgDataSet"}{"rba_Emm_01TempMonLowerLimit"}{content}))
        {
            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* start the temperature monitor */
    SCU.DTSCON &= ~(0x00000001uL);    // The DTS is powered

    /* HW Erratum: DTS_TC.002 workaround */
    if((SCU.DTSCON & 0x00000FF0uL) == 0x00000FF0uL)
    {
        /* if DTSCON.[11:4] = 0xFF, overwrite it to DTSCON.[11:4] = 0xFE */
        SCU.DTSCON &= ~(0x00000010uL);
    }

    /* measure first two times before set the upper and lower temperature limit         */
    /* Note: The first measurement after the DTS was powered delivers a result without  */
    /* calibration adjustment and should be ignored therefore.                          */
    rba_Emm_IntTempMonTriggerMeasurement();

    /* second measurement for a valid temperature */
    rba_Emm_IntTempMonTriggerMeasurement();

EOT

            # 00 config
            $rba_Emm_LowerValue_s = $emm_ph->{"rba_EmmIfxMonIntTempCfgDataSet"}{"rba_Emm_00TempMonLowerLimit"}{content};
            $rba_Emm_UpperValue_s = $emm_ph->{"rba_EmmIfxMonIntTempCfgDataSet"}{"rba_Emm_00TempMonUpperLimit"}{content};

            $reportData_h{"rba_Emm_00TempMonLowerLimit"}{"RawValue"} = $rba_Emm_LowerValue_s;
            $reportData_h{"rba_Emm_00TempMonUpperLimit"}{"RawValue"} = $rba_Emm_UpperValue_s;

            $rba_Emm_Result_s = $rba_Emm_LowerValue_s + ($rba_Emm_UpperValue_s << 16);

            $rba_Emm_Result_s = sprintf("%#10.8X", $rba_Emm_Result_s);
            $rba_Emm_Result_s =~ tr/X/x/;
            $rba_Emm_Result_s .= "u";
#            print $rba_Emm_Result_s  . "\n";

            $rba_Emm_LowerValue_s = ($rba_Emm_LowerValue_s - 607)/2.13;
            $rba_Emm_LowerValue_s = sprintf("%.1f", $rba_Emm_LowerValue_s);
            $rba_Emm_UpperValue_s = ($rba_Emm_UpperValue_s - 607)/2.13;
            $rba_Emm_UpperValue_s = sprintf("%.1f", $rba_Emm_UpperValue_s);
#            print $rba_Emm_LowerValue_s  . "\n";
#            print $rba_Emm_UpperValue_s  . "\n";

            $reportData_h{"rba_Emm_00TempMonLowerLimit"}{"Value"} = $rba_Emm_LowerValue_s;
            $reportData_h{"rba_Emm_00TempMonUpperLimit"}{"Value"} = $rba_Emm_UpperValue_s;

            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* SCU_DTSCON[30:29] == 00 */
    if((SCU.DTSCON & 0x60000000uL) == 0x00000000uL)
    {
        if((SCU.DTSLIM & 0x40000000uL) == 0x00000000uL)
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            SCU.DTSLIM = $rba_Emm_Result_s;    // upper limit: $rba_Emm_UpperValue_s centigrade; lower limit: $rba_Emm_LowerValue_s centigrade

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();
        }
        else
        {
            // HSM has locked this register!
        }
    }
EOT

            # 01 config
            $rba_Emm_LowerValue_s = $emm_ph->{"rba_EmmIfxMonIntTempCfgDataSet"}{"rba_Emm_01TempMonLowerLimit"}{content};
            $rba_Emm_UpperValue_s = $emm_ph->{"rba_EmmIfxMonIntTempCfgDataSet"}{"rba_Emm_01TempMonUpperLimit"}{content};

            $reportData_h{"rba_Emm_01TempMonLowerLimit"}{"RawValue"} = $rba_Emm_LowerValue_s;
            $reportData_h{"rba_Emm_01TempMonUpperLimit"}{"RawValue"} = $rba_Emm_UpperValue_s;

            $rba_Emm_Result_s = $rba_Emm_LowerValue_s + ($rba_Emm_UpperValue_s << 16);

            $rba_Emm_Result_s = sprintf("%#10.8X", $rba_Emm_Result_s);
            $rba_Emm_Result_s =~ tr/X/x/;
            $rba_Emm_Result_s .= "u";
#            print $rba_Emm_Result_s  . "\n";

            $rba_Emm_LowerValue_s = ($rba_Emm_LowerValue_s - 646)/2.11;
            $rba_Emm_LowerValue_s = sprintf("%.1f", $rba_Emm_LowerValue_s);
            $rba_Emm_UpperValue_s = ($rba_Emm_UpperValue_s - 646)/2.11;
            $rba_Emm_UpperValue_s = sprintf("%.1f", $rba_Emm_UpperValue_s);
#            print $rba_Emm_LowerValue_s  . "\n";
#            print $rba_Emm_UpperValue_s  . "\n";

            $reportData_h{"rba_Emm_01TempMonLowerLimit"}{"Value"} = $rba_Emm_LowerValue_s;
            $reportData_h{"rba_Emm_01TempMonUpperLimit"}{"Value"} = $rba_Emm_UpperValue_s;

            $rba_Emm_IntTempMonCfg_s .= <<EOT;
    /* SCU_DTSCON[30:29] == 01 */
    if((SCU.DTSCON & 0x60000000uL) == 0x20000000uL)
    {
        if((SCU.DTSLIM & 0x40000000uL) == 0x00000000uL)
        {
            /* Reset Safety ENDINIT */
            Mcu_Rb_ResetEndInitSfty();

            SCU.DTSLIM = $rba_Emm_Result_s;    // upper limit: $rba_Emm_UpperValue_s centigrade; lower limit: $rba_Emm_LowerValue_s centigrade

            /* Set ENDINIT */
            Mcu_Rb_SetEndInitSfty();
        }
        else
        {
            // HSM has locked this register!
        }
    }
EOT

        }
    }

    my $arrayLength_s = scalar(@errorArray_a);
#     print "Error messages length: ". $arrayLength_s ."\n";

    if ($arrayLength_s > 0)
    {
        my $tmpOutput_s;
        # error output
        foreach my $ReadErrors_s (@errorArray_a)
        {
           $tmpOutput_s .= $ReadErrors_s . "\n";
           print $ReadErrors_s . "\n";
        }
        conf_process::Exit("Start " . WhoAmI() . " " . $tmpOutput_s );          # exit function with error string output
    }

#    print Dumper( "$rba_Emm_IntTempMonCfg_s" );

    return ($rba_Emm_IntTempMonCfg_s, \%reportData_h);
}

# --------------------------------------------------------------------------
# GetIntClockMonCfg: Create internal clock monitor configuration
#
# Parameters:
# $_[0]: EMM configuration values from EcucValues
# $_[1]: machine type hash
#
# returns a define string or a error
# --------------------------------------------------------------------------
sub GetIntClockMonCfg
{
    my $emm_ph      = $_[0];
    my $xCpuType_ch = $_[1];
    my $rba_Emm_IntClockMonCfg_s = '';
    my %rba_Emm_ClockConfig_h;
    my $tmp_s;
    my $result_s;
    my $upperLimit_s;
    my $lowerLimit_s;
    my $registerValue_s;
    my $valueCCUCON3_s;
    my $valueCCUCON4_s;
    my $valueCCUCON9_s;

    my %reportData_h;

    %rba_Emm_ClockConfig_h = GetClockConfig(".*");
    #print Dumper( \%rba_Emm_ClockConfig_h );

    # JDP stuff
    if($xCpuType_ch->{"Family"} eq "MCU_RB_JDP_UC1")
    {
        if(exists $emm_ph->{"rba_EmmJdpMonIntClockCfgDataSet"}{"rba_Emm_ClockMonCfg"}{content})
        {
            if($emm_ph->{"rba_EmmJdpMonIntClockCfgDataSet"}{"rba_Emm_ClockMonCfg"}{content} eq "true")
            {
                if(exists ($rba_Emm_ClockConfig_h{"F_SXBAR_CLK"}))
                {
                    #print $rba_Emm_ClockConfig_h{"F_SXBAR_CLK"};

                    # F_SXBAR_CLK
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_SXBAR_CLK"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_SXBAR_CLK"}{"MHz"} = $tmp_s;
                    $tmp_s = $tmp_s*4;
                    $result_s = $tmp_s / 10;

                    # round up and down
                    $upperLimit_s = $tmp_s + $result_s;
                    $upperLimit_s = int($upperLimit_s + 0.999);
                    $lowerLimit_s = $tmp_s - $result_s;
                    $lowerLimit_s = int($lowerLimit_s);

                    $reportData_h{"F_SXBAR_CLK"}{"UpperLimit"} = ($upperLimit_s / 4);
                    $reportData_h{"F_SXBAR_CLK"}{"LowerLimit"} = ($lowerLimit_s / 4);

                    $upperLimit_s = sprintf("%#10.8X", $upperLimit_s);
                    $upperLimit_s =~ tr/X/x/;
                    $upperLimit_s .= "u";
                    $lowerLimit_s = sprintf("%#10.8X", $lowerLimit_s);
                    $lowerLimit_s =~ tr/X/x/;
                    $lowerLimit_s .= "u";

                    if($result_s == int($result_s))
                    {
                        $rba_Emm_IntClockMonCfg_s .= <<EOT;
    CMU_SXBAR.HFREFR = $upperLimit_s;
    CMU_SXBAR.LFREFR = $lowerLimit_s;
    CMU_SXBAR.CSR = 0x00000001u;         // CLKMN1 monitor is enabled

EOT
                    }
                }

                if(exists ($rba_Emm_ClockConfig_h{"F_SD_CLK"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_SD_CLK"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_SD_CLK"}{"MHz"} = $tmp_s;
                    $tmp_s = $tmp_s*4;
                    $result_s = $tmp_s / 10;

                    # round up and down
                    $upperLimit_s = $tmp_s + $result_s;
                    $upperLimit_s = int($upperLimit_s + 0.999);
                    $lowerLimit_s = $tmp_s - $result_s;
                    $lowerLimit_s = int($lowerLimit_s);

                    $reportData_h{"F_SD_CLK"}{"UpperLimit"} = ($upperLimit_s / 4);
                    $reportData_h{"F_SD_CLK"}{"LowerLimit"} = ($lowerLimit_s / 4);

                    $upperLimit_s = sprintf("%#10.8X", $upperLimit_s);
                    $upperLimit_s =~ tr/X/x/;
                    $upperLimit_s .= "u";
                    $lowerLimit_s = sprintf("%#10.8X", $lowerLimit_s);
                    $lowerLimit_s =~ tr/X/x/;
                    $lowerLimit_s .= "u";

                    if($result_s == int($result_s))
                    {
                        $rba_Emm_IntClockMonCfg_s .= <<EOT;
    CMU_ADCSD.HFREFR = $upperLimit_s;
    CMU_ADCSD.LFREFR = $lowerLimit_s;
    CMU_ADCSD.CSR = 0x00000001u;         // CLKMN1 monitor is enabled

EOT
                    }
                }

                if(exists ($rba_Emm_ClockConfig_h{"F_PBRIDGE_A"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_PBRIDGE_A"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_PBRIDGE_A"}{"MHz"} = $tmp_s;
                    $tmp_s = $tmp_s*4;
                    $result_s = $tmp_s / 10;

                    # round up and down
                    $upperLimit_s = $tmp_s + $result_s;
                    $upperLimit_s = int($upperLimit_s + 0.999);
                    $lowerLimit_s = $tmp_s - $result_s;
                    $lowerLimit_s = int($lowerLimit_s);

                    $reportData_h{"F_PBRIDGE_A"}{"UpperLimit"} = ($upperLimit_s / 4);
                    $reportData_h{"F_PBRIDGE_A"}{"LowerLimit"} = ($lowerLimit_s / 4);

                    $upperLimit_s = sprintf("%#10.8X", $upperLimit_s);
                    $upperLimit_s =~ tr/X/x/;
                    $upperLimit_s .= "u";
                    $lowerLimit_s = sprintf("%#10.8X", $lowerLimit_s);
                    $lowerLimit_s =~ tr/X/x/;
                    $lowerLimit_s .= "u";

                    if($result_s == int($result_s))
                    {
                        $rba_Emm_IntClockMonCfg_s .= <<EOT;
    CMU_PBRIDGE.HFREFR = $upperLimit_s;
    CMU_PBRIDGE.LFREFR = $lowerLimit_s;
    CMU_PBRIDGE.CSR = 0x00000001u;       // CLKMN1 monitor is enabled

EOT
                    }
                }
                elsif(exists ($rba_Emm_ClockConfig_h{"F_PBRIDGE_B"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_PBRIDGE_B"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_PBRIDGE_B"}{"MHz"} = $tmp_s;
                    $tmp_s = $tmp_s*4;
                    $result_s = $tmp_s / 10;

                    # round up and down
                    $upperLimit_s = $tmp_s + $result_s;
                    $upperLimit_s = int($upperLimit_s + 0.999);
                    $lowerLimit_s = $tmp_s - $result_s;
                    $lowerLimit_s = int($lowerLimit_s);

                    $reportData_h{"F_PBRIDGE_B"}{"UpperLimit"} = ($upperLimit_s / 4);
                    $reportData_h{"F_PBRIDGE_B"}{"LowerLimit"} = ($lowerLimit_s / 4);

                    $upperLimit_s = sprintf("%#10.8X", $upperLimit_s);
                    $upperLimit_s =~ tr/X/x/;
                    $upperLimit_s .= "u";
                    $lowerLimit_s = sprintf("%#10.8X", $lowerLimit_s);
                    $lowerLimit_s =~ tr/X/x/;
                    $lowerLimit_s .= "u";

                    if($result_s == int($result_s))
                    {
                        $rba_Emm_IntClockMonCfg_s .= <<EOT;
    CMU_PBRIDGE.HFREFR = $upperLimit_s;
    CMU_PBRIDGE.LFREFR = $lowerLimit_s;
    CMU_PBRIDGE.CSR = 0x00000001u;       // CLKMN1 monitor is enabled

EOT
                    }
                }
                else
                {

                }

                # what about PLL1?
                if(exists ($rba_Emm_ClockConfig_h{"F_PLL0"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_PLL0"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_PLL0"}{"MHz"} = $tmp_s;
                    $tmp_s = $tmp_s*4;
                    $result_s = $tmp_s / 10;

                    # round up and down
                    $upperLimit_s = $tmp_s + $result_s;
                    $upperLimit_s = int($upperLimit_s + 0.999);
                    $lowerLimit_s = $tmp_s - $result_s;
                    $lowerLimit_s = int($lowerLimit_s);

                    $reportData_h{"F_PLL0"}{"UpperLimit"} = ($upperLimit_s / 4);
                    $reportData_h{"F_PLL0"}{"LowerLimit"} = ($lowerLimit_s / 4);

                    $upperLimit_s = sprintf("%#10.8X", $upperLimit_s);
                    $upperLimit_s =~ tr/X/x/;
                    $upperLimit_s .= "u";
                    $lowerLimit_s = sprintf("%#10.8X", $lowerLimit_s);
                    $lowerLimit_s =~ tr/X/x/;
                    $lowerLimit_s .= "u";

                    if($result_s == int($result_s))
                    {
                        $rba_Emm_IntClockMonCfg_s .= <<EOT;
    CMU_PLL.HFREFR = $upperLimit_s;
    CMU_PLL.LFREFR = $lowerLimit_s;
    CMU_PLL.CSR = 0x00000001u;           // CLKMN1 monitor is enabled

EOT
                    }
                }

                if(exists ($rba_Emm_ClockConfig_h{"F_CPU1"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_CPU1"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_CPU1"}{"MHz"} = $tmp_s;
                    $tmp_s = $tmp_s*4;
                    $result_s = $tmp_s / 10;

                    # round up and down
                    $upperLimit_s = $tmp_s + $result_s;
                    $upperLimit_s = int($upperLimit_s + 0.999);
                    $lowerLimit_s = $tmp_s - $result_s;
                    $lowerLimit_s = int($lowerLimit_s);

                    $reportData_h{"F_CPU1"}{"UpperLimit"} = ($upperLimit_s / 4);
                    $reportData_h{"F_CPU1"}{"LowerLimit"} = ($lowerLimit_s / 4);

                    $upperLimit_s = sprintf("%#10.8X", $upperLimit_s);
                    $upperLimit_s =~ tr/X/x/;
                    $upperLimit_s .= "u";
                    $lowerLimit_s = sprintf("%#10.8X", $lowerLimit_s);
                    $lowerLimit_s =~ tr/X/x/;
                    $lowerLimit_s .= "u";

                    if($result_s == int($result_s))
                    {
                        $rba_Emm_IntClockMonCfg_s .= <<EOT;
#if ((MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV3_ALL) && (MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV2_ALL) && (MCU_RB_MACHINE_DEV != MCU_RB_ST_UC1_DEV3PLUS_ALL))
    CMU_CORE.HFREFR = $upperLimit_s;
    CMU_CORE.LFREFR = $lowerLimit_s;
    CMU_CORE.CSR = 0x00000001u;          // CLKMN1 monitor is enabled
#endif

EOT
                    }
                }
                elsif(exists ($rba_Emm_ClockConfig_h{"F_CPU2"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_CPU2"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_CPU2"}{"MHz"} = $tmp_s;
                    $tmp_s = $tmp_s*4;
                    $result_s = $tmp_s / 10;

                    # round up and down
                    $upperLimit_s = $tmp_s + $result_s;
                    $upperLimit_s = int($upperLimit_s + 0.999);
                    $lowerLimit_s = $tmp_s - $result_s;
                    $lowerLimit_s = int($lowerLimit_s);

                    $reportData_h{"F_CPU2"}{"UpperLimit"} = ($upperLimit_s / 4);
                    $reportData_h{"F_CPU2"}{"LowerLimit"} = ($lowerLimit_s / 4);

                    $upperLimit_s = sprintf("%#10.8X", $upperLimit_s);
                    $upperLimit_s =~ tr/X/x/;
                    $upperLimit_s .= "u";
                    $lowerLimit_s = sprintf("%#10.8X", $lowerLimit_s);
                    $lowerLimit_s =~ tr/X/x/;
                    $lowerLimit_s .= "u";

                    if($result_s == int($result_s))
                    {
                        $rba_Emm_IntClockMonCfg_s .= <<EOT;
#if ((MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV3_ALL) && (MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV2_ALL) && (MCU_RB_MACHINE_DEV != MCU_RB_ST_UC1_DEV3PLUS_ALL))
    CMU_CORE.HFREFR = $upperLimit_s;
    CMU_CORE.LFREFR = $lowerLimit_s;
    CMU_CORE.CSR = 0x00000001u;          // CLKMN1 monitor is enabled
#endif

EOT
                    }
                }
                else
                {

                }

                if(exists ($rba_Emm_ClockConfig_h{"F_FXBAR_CLK"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_FXBAR_CLK"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_FXBAR_CLK"}{"MHz"} = $tmp_s;
                    $tmp_s = $tmp_s*4;
                    $result_s = $tmp_s / 10;

                    # round up and down
                    $upperLimit_s = $tmp_s + $result_s;
                    $upperLimit_s = int($upperLimit_s + 0.999);
                    $lowerLimit_s = $tmp_s - $result_s;
                    $lowerLimit_s = int($lowerLimit_s);

                    $reportData_h{"F_FXBAR_CLK"}{"UpperLimit"} = ($upperLimit_s / 4);
                    $reportData_h{"F_FXBAR_CLK"}{"LowerLimit"} = ($lowerLimit_s / 4);

                    $upperLimit_s = sprintf("%#10.8X", $upperLimit_s);
                    $upperLimit_s =~ tr/X/x/;
                    $upperLimit_s .= "u";
                    $lowerLimit_s = sprintf("%#10.8X", $lowerLimit_s);
                    $lowerLimit_s =~ tr/X/x/;
                    $lowerLimit_s .= "u";

                    if($result_s == int($result_s))
                    {
                        $rba_Emm_IntClockMonCfg_s .= <<EOT;
    CMU_FXBAR.HFREFR = $upperLimit_s;
    CMU_FXBAR.LFREFR = $lowerLimit_s;
    CMU_FXBAR.CSR = 0x00000001u;         // CLKMN1 monitor is enabled

EOT
                    }
                }

                if(exists ($rba_Emm_ClockConfig_h{"F_SENT_CLK"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_SENT_CLK"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_SENT_CLK"}{"MHz"} = $tmp_s;
                    $tmp_s = $tmp_s*4;
                    $result_s = $tmp_s / 10;

                    # round up and down
                    $upperLimit_s = $tmp_s + $result_s;
                    $upperLimit_s = int($upperLimit_s + 0.999);
                    $lowerLimit_s = $tmp_s - $result_s;
                    $lowerLimit_s = int($lowerLimit_s);

                    $reportData_h{"F_SENT_CLK"}{"UpperLimit"} = ($upperLimit_s / 4);
                    $reportData_h{"F_SENT_CLK"}{"LowerLimit"} = ($lowerLimit_s / 4);

                    $upperLimit_s = sprintf("%#10.8X", $upperLimit_s);
                    $upperLimit_s =~ tr/X/x/;
                    $upperLimit_s .= "u";
                    $lowerLimit_s = sprintf("%#10.8X", $lowerLimit_s);
                    $lowerLimit_s =~ tr/X/x/;
                    $lowerLimit_s .= "u";

                    if($result_s == int($result_s))
                    {
                        $rba_Emm_IntClockMonCfg_s .= <<EOT;
    CMU_SENT.HFREFR = $upperLimit_s;
    CMU_SENT.LFREFR = $lowerLimit_s;
    CMU_SENT.CSR = 0x00000001u;          // CLKMN1 monitor is enabled

EOT
                    }
                }

                if(exists ($rba_Emm_ClockConfig_h{"F_SAR_CLK"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_SAR_CLK"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_SAR_CLK"}{"MHz"} = $tmp_s;
                    $tmp_s = $tmp_s*4;
                    $result_s = $tmp_s / 10;

                    # round up and down
                    $upperLimit_s = $tmp_s + $result_s;
                    $upperLimit_s = int($upperLimit_s + 0.999);
                    $lowerLimit_s = $tmp_s - $result_s;
                    $lowerLimit_s = int($lowerLimit_s);

                    $reportData_h{"F_SAR_CLK"}{"UpperLimit"} = ($upperLimit_s / 4);
                    $reportData_h{"F_SAR_CLK"}{"LowerLimit"} = ($lowerLimit_s / 4);

                    $upperLimit_s = sprintf("%#10.8X", $upperLimit_s);
                    $upperLimit_s =~ tr/X/x/;
                    $upperLimit_s .= "u";
                    $lowerLimit_s = sprintf("%#10.8X", $lowerLimit_s);
                    $lowerLimit_s =~ tr/X/x/;
                    $lowerLimit_s .= "u";

                    $rba_Emm_IntClockMonCfg_s .= <<EOT;
    CMU_ADCSAR.HFREFR = $upperLimit_s;
    CMU_ADCSAR.LFREFR = $lowerLimit_s;
    CMU_ADCSAR.CSR = 0x00000001u;        // CLKMN1 monitor is enabled

EOT
                }

                if(exists ($rba_Emm_ClockConfig_h{"F_PER_CLK"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_PER_CLK"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_PER_CLK"}{"MHz"} = $tmp_s;
                    $tmp_s = $tmp_s*4;
                    $result_s = $tmp_s / 10;

                    # round up and down
                    $upperLimit_s = $tmp_s + $result_s;
                    $upperLimit_s = int($upperLimit_s + 0.999);
                    $lowerLimit_s = $tmp_s - $result_s;
                    $lowerLimit_s = int($lowerLimit_s);

                    $reportData_h{"F_PER_CLK"}{"UpperLimit"} = ($upperLimit_s / 4);
                    $reportData_h{"F_PER_CLK"}{"LowerLimit"} = ($lowerLimit_s / 4);

                    $upperLimit_s = sprintf("%#10.8X", $upperLimit_s);
                    $upperLimit_s =~ tr/X/x/;
                    $upperLimit_s .= "u";
                    $lowerLimit_s = sprintf("%#10.8X", $lowerLimit_s);
                    $lowerLimit_s =~ tr/X/x/;
                    $lowerLimit_s .= "u";

                    if($result_s == int($result_s))
                    {
                        $rba_Emm_IntClockMonCfg_s .= <<EOT;
    CMU_PER.HFREFR = $upperLimit_s;
    CMU_PER.LFREFR = $lowerLimit_s;
    CMU_PER.CSR = 0x00000001u;           // CLKMN1 monitor is enabled

EOT
                    }
                }

                # can not be monitored
                $rba_Emm_IntClockMonCfg_s .= <<EOT;
    // not supported monitors
    // CMU_PSI5_F125
    // CMU_PSI5_F189
    // CMU_PSI5_1US

EOT

            }
        }
    }


    # IFX stuff
    if($xCpuType_ch->{"Family"} eq "MCU_RB_IFX_UC1")
    {
        if(exists $emm_ph->{"rba_EmmIfxMonIntClockCfgDataSet"}{"rba_Emm_ClockMonCfg"}{content})
        {
            if($emm_ph->{"rba_EmmIfxMonIntClockCfgDataSet"}{"rba_Emm_ClockMonCfg"}{content} eq "true")
            {
                $result_s = 0;
                $registerValue_s = 0;
                if(exists ($rba_Emm_ClockConfig_h{"F_PLL"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_PLL"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_PLL"}{"MHz"} = $tmp_s;
                    $result_s = $tmp_s / 5;

                    #abrunden ??? oder abbrechen?
                    $result_s = int($result_s);
                    $reportData_h{"F_PLL"}{"Value"} = $result_s;

                    $registerValue_s |= ($result_s << 0);

                }

                if(exists ($rba_Emm_ClockConfig_h{"F_PLL_ERAY"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_PLL_ERAY"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_PLL_ERAY"}{"MHz"} = $tmp_s;
                    $result_s = $tmp_s / 5;

                    #abrunden ??? oder abbrechen?
                    $result_s = int($result_s);
                    $reportData_h{"F_PLL_ERAY"}{"Value"} = $result_s;

                    $registerValue_s |= ($result_s << 8);

                }

                if(exists ($rba_Emm_ClockConfig_h{"F_SRI"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_SRI"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_SRI"}{"MHz"} = $tmp_s;
                    $result_s = $tmp_s / 5;

                    #abrunden ??? oder abbrechen?
                    $result_s = int($result_s);
                    $reportData_h{"F_SRI"}{"Value"} = $result_s;

                    $registerValue_s |= ($result_s << 16);

                }
                $valueCCUCON3_s = sprintf("%#10.8X", $registerValue_s);
                $valueCCUCON3_s =~ tr/X/x/;
                $valueCCUCON3_s .= "u";

                #print $valueCCUCON3_s . "\n";


                $result_s = 0;
                $registerValue_s = 0;
                if(exists ($rba_Emm_ClockConfig_h{"F_SPB"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_SPB"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_SPB"}{"MHz"} = $tmp_s;
                    $result_s = $tmp_s / 5;

                    #abrunden ??? oder abbrechen?
                    $result_s = int($result_s);
                    $reportData_h{"F_SPB"}{"Value"} = $result_s;

                    $registerValue_s |= ($result_s << 0);

                }

                if(exists ($rba_Emm_ClockConfig_h{"F_STM"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_STM"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_STM"}{"MHz"} = $tmp_s;
                    $result_s = $tmp_s / 5;

                    #abrunden ??? oder abbrechen?
                    $result_s = int($result_s);
                    $reportData_h{"F_STM"}{"Value"} = $result_s;

                    $registerValue_s |= ($result_s << 8);

                }

                if(exists ($rba_Emm_ClockConfig_h{"F_GTM"}))
                {
                    $tmp_s = $rba_Emm_ClockConfig_h{"F_GTM"};
                    $tmp_s = $tmp_s / 1000000;
                    $reportData_h{"F_GTM"}{"MHz"} = $tmp_s;
                    $result_s = $tmp_s / 5;

                    #abrunden ??? oder abbrechen?
                    $result_s = int($result_s);
                    $reportData_h{"F_GTM"}{"Value"} = $result_s;

                    $registerValue_s |= ($result_s << 16);

                }
                $valueCCUCON4_s = sprintf("%#10.8X", $registerValue_s);
                $valueCCUCON4_s =~ tr/X/x/;
                $valueCCUCON4_s .= "u";

                #print $valueCCUCON4_s . "\n";

                $rba_Emm_IntClockMonCfg_s .= <<EOT;
    /* Reset Safety ENDINIT */
    Mcu_Rb_ResetEndInitSfty();

    /* 5MHz ranges for clock monitoring             */
    /* Select 5 MHz as reference clock for compare  */
    /* example: 160MHz / 32 = 5MHz                  */

    /* PLL: $rba_Emm_ClockConfig_h{"F_PLL"}Hz; ERAY PLL: $rba_Emm_ClockConfig_h{"F_PLL_ERAY"}Hz; SRI clock: $rba_Emm_ClockConfig_h{"F_SRI"}Hz */
    SCU.CCUCON3 = $valueCCUCON3_s;

    /* SPB clock: $rba_Emm_ClockConfig_h{"F_SPB"}Hz; STM clock: $rba_Emm_ClockConfig_h{"F_STM"}Hz; GTM clock: $rba_Emm_ClockConfig_h{"F_GTM"}Hz */
    SCU.CCUCON4 = $valueCCUCON4_s;

    /* Update Request: This bit triggers the update for the CCU, beside CCUCON3.PLLERAY. Please note that setting this *
     * bit request a CCU update based on both registers (CCUCON3 and CCUCON4), so only one UP bit have to be set.      */
    SCU.CCUCON4 |= 0x40000000u;

    /* Set ENDINIT */
    Mcu_Rb_SetEndInitSfty();
EOT
            }
        }
    }

#    print Dumper( "$rba_Emm_IntClockMonCfg_s" );

    return ($rba_Emm_IntClockMonCfg_s, \%reportData_h);
}

# --------------------------------------------------------------------------
# GetIntClockMonCfg: Create internal voltage monitor configuration
#
# Parameters:
# $_[0]: EMM configuration values from EcucValues
# $_[1]: machine type hash
#
# returns a define string or a error
# --------------------------------------------------------------------------
sub GetIntVolMonCfg
{
    my $emm_ph      = $_[0];
    my $xCpuType_ch = $_[1];
    my $rba_Emm_IntVolMonCfg_s = '';
    my @errorArray_a;
    my $tmp_s;

    my %reportData_h;

    # IFX stuff
    if($xCpuType_ch->{"Family"} eq "MCU_RB_IFX_UC1")
    {
        my $value5000mV_s;
        my $value3300mV_s;
        my $value1300mV_s;
        my $valueFinal_s = 0;

        if((exists $emm_ph->{"rba_EmmIfxMonIntVolCfgDataSet"}{"rba_Emm_13VolSuppCfg"}{"rba_Emm_13OverVolLimit"}{content}) ||
           (exists $emm_ph->{"rba_EmmIfxMonIntVolCfgDataSet"}{"rba_Emm_33VolSuppCfg"}{"rba_Emm_33OverVolLimit"}{content}) ||
           (exists $emm_ph->{"rba_EmmIfxMonIntVolCfgDataSet"}{"rba_Emm_50VolSuppCfg"}{"rba_Emm_50OverVolLimit"}{content}))
        {
            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    uint32 tmpValue_u32;

    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((SCU.EVROVMON & (1uL << RBA_REG_SCU_EVROVMON_LCK_POS)) == (1uL << RBA_REG_SCU_EVROVMON_LCK_POS))
    {
        ;
    }

    tmpValue_u32 = SCU.EVROVMON;

EOT
        }

        if(exists $emm_ph->{"rba_EmmIfxMonIntVolCfgDataSet"}{"rba_Emm_13VolSuppCfg"}{"rba_Emm_13OverVolLimit"}{content})
        {
            $tmp_s = $emm_ph->{"rba_EmmIfxMonIntVolCfgDataSet"}{"rba_Emm_13VolSuppCfg"}{"rba_Emm_13OverVolLimit"}{content};

            my $ModifiedValue_s = $tmp_s;
            $ModifiedValue_s =~ s/value//;
            $ModifiedValue_s =~ tr/V/./;
            $reportData_h{"rba_Emm_13OverVolLimit"}{"VoltageLimit"} = $ModifiedValue_s;

#            print $tmp_s . "\n";
            $tmp_s = GetIfxIntVolMonConf($tmp_s);
            $ModifiedValue_s = sprintf("%#0.2X", $tmp_s);
            $ModifiedValue_s =~ tr/X/x/;
            $ModifiedValue_s .= "u";
            $reportData_h{"rba_Emm_13OverVolLimit"}{"HexValue"} = $ModifiedValue_s;

            if(defined $tmp_s)
            {
#                print $tmp_s . "\n";
                $tmp_s = ($tmp_s << 0);             # shift the value to the right position
                if($tmp_s != 0x0)     # IFX specific
                {
                    $tmp_s = sprintf("%#10.8X", $tmp_s);
                    $tmp_s =~ tr/X/x/;
                    $tmp_s .= "u";
#                    print $tmp_s . "\n";
                    $rba_Emm_IntVolMonCfg_s .= <<EOT;
    tmpValue_u32 &= ~(0x000000FFuL);      // 1.3V
    tmpValue_u32 |= $tmp_s;         // 1.3V

EOT
                }
            }
            else
            {
                my $errorString_s = "Error: " . $tmp_s . " unsupported tag\n";
                push (@errorArray_a, $errorString_s);
            }
        }

        if(exists $emm_ph->{"rba_EmmIfxMonIntVolCfgDataSet"}{"rba_Emm_33VolSuppCfg"}{"rba_Emm_33OverVolLimit"}{content})
        {
            $tmp_s = $emm_ph->{"rba_EmmIfxMonIntVolCfgDataSet"}{"rba_Emm_33VolSuppCfg"}{"rba_Emm_33OverVolLimit"}{content};

            my $ModifiedValue_s = $tmp_s;
            $ModifiedValue_s =~ s/value//;
            $ModifiedValue_s =~ tr/V/./;
            $reportData_h{"rba_Emm_33OverVolLimit"}{"VoltageLimit"} = $ModifiedValue_s;

#            print $tmp_s . "\n";
            $tmp_s = GetIfxIntVolMonConf($tmp_s);
            $ModifiedValue_s = sprintf("%#0.2X", $tmp_s);
            $ModifiedValue_s =~ tr/X/x/;
            $ModifiedValue_s .= "u";
            $reportData_h{"rba_Emm_33OverVolLimit"}{"HexValue"} = $ModifiedValue_s;

            if(defined $tmp_s)
            {
#                print $tmp_s . "\n";
                $tmp_s = ($tmp_s << 8);             # shift the value to the right position
                if($tmp_s != 0x0)     # IFX specific
                {
                    $tmp_s = sprintf("%#10.8X", $tmp_s);
                    $tmp_s =~ tr/X/x/;
                    $tmp_s .= "u";
#                    print $tmp_s . "\n";
                    $rba_Emm_IntVolMonCfg_s .= <<EOT;
    tmpValue_u32 &= ~(0x0000FF00uL);      // 3.3V
    tmpValue_u32 |= $tmp_s;         // 3.3V

EOT
                }
            }
            else
            {
                my $errorString_s = "Error: " . $tmp_s . " unsupported tag\n";
                push (@errorArray_a, $errorString_s);
            }
        }

        if(exists $emm_ph->{"rba_EmmIfxMonIntVolCfgDataSet"}{"rba_Emm_50VolSuppCfg"}{"rba_Emm_50OverVolLimit"}{content})
        {
            $tmp_s = $emm_ph->{"rba_EmmIfxMonIntVolCfgDataSet"}{"rba_Emm_50VolSuppCfg"}{"rba_Emm_50OverVolLimit"}{content};

            my $ModifiedValue_s = $tmp_s;
            $ModifiedValue_s =~ s/value//;
            $ModifiedValue_s =~ tr/V/./;
            $reportData_h{"rba_Emm_50OverVolLimit"}{"VoltageLimit"} = $ModifiedValue_s;

#            print $tmp_s . "\n";
            $tmp_s = GetIfxIntVolMonConf($tmp_s);
            $ModifiedValue_s = sprintf("%#0.2X", $tmp_s);
            $ModifiedValue_s =~ tr/X/x/;
            $ModifiedValue_s .= "u";
            $reportData_h{"rba_Emm_50OverVolLimit"}{"HexValue"} = $ModifiedValue_s;

            if(defined $tmp_s)
            {
#                print $tmp_s . "\n";
                $tmp_s = ($tmp_s << 16);             # shift the value to the right position
                if($tmp_s != 0x0)     # IFX specific
                {
                    $tmp_s = sprintf("%#10.8X", $tmp_s);
                    $tmp_s =~ tr/X/x/;
                    $tmp_s .= "u";
#                    print $tmp_s . "\n";
                    $rba_Emm_IntVolMonCfg_s .= <<EOT;
    tmpValue_u32 &= ~(0x00FF0000uL);      // 5.0V
    tmpValue_u32 |= $tmp_s;         // 5.0V

EOT
                }
            }
            else
            {
                my $errorString_s = "Error: " . $tmp_s . " unsupported tag\n";
                push (@errorArray_a, $errorString_s);
            }
        }

        if((exists $emm_ph->{"rba_EmmIfxMonIntVolCfgDataSet"}{"rba_Emm_13VolSuppCfg"}{"rba_Emm_13OverVolLimit"}{content}) ||
           (exists $emm_ph->{"rba_EmmIfxMonIntVolCfgDataSet"}{"rba_Emm_33VolSuppCfg"}{"rba_Emm_33OverVolLimit"}{content}) ||
           (exists $emm_ph->{"rba_EmmIfxMonIntVolCfgDataSet"}{"rba_Emm_50VolSuppCfg"}{"rba_Emm_50OverVolLimit"}{content}))
        {
            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Safety ENDINIT */
    Mcu_Rb_ResetEndInitSfty();
    /* Over-voltage Configuration Register */
    SCU.EVROVMON = tmpValue_u32;      // 5V; 3.3V; 1.3V
    /* Set Safety ENDINIT */
    Mcu_Rb_SetEndInitSfty();

    /* EVR 1.3V digital over voltage */
    if((((SMU.AGCF[3].CF[0] & 0x00001000u) == 0x00000000u) && ((SMU.AGCF[3].CF[1] & 0x00001000u) == 0x00000000u) && ((SMU.AGCF[3].CF[2] & 0x00001000u) == 0x00000000u)))      // no action
    {
        /* do not a reset here */
    }
    else
    {
        /* This bit is set if EVR13 secondary voltage monitor recognizes a 1.3 V over-voltage event. */         /* EVR 1.3V digital over voltage */
        if(((SCU.EVRSTAT & (1uL << RBA_REG_SCU_EVRSTAT_OV13_POS)) == (1uL << RBA_REG_SCU_EVRSTAT_OV13_POS)) || ((SMU.AG[3] & 0x00001000u) == 0x00001000u))
        {
            /* trigger a reset with an unique reset ID */
            rba_Reset_Request(RBA_EMM_RESET_GROUP, RBA_EMM_EVR13CFG_ERROR_RESET, 0u);
        }
    }

    /* EVR 3.3V over voltage */
    if((((SMU.AGCF[3].CF[0] & 0x00004000u) == 0x00000000u) && ((SMU.AGCF[3].CF[1] & 0x00004000u) == 0x00000000u) && ((SMU.AGCF[3].CF[2] & 0x00004000u) == 0x00000000u)))      // no action
    {
        /* do not a reset here */
    }
    else
    {
        /* This bit is set if EVR33 secondary voltage monitor recognizes a 3.3 V over-voltage event. */         /* EVR 3.3V over voltage */
        if(((SCU.EVRSTAT & (1uL << RBA_REG_SCU_EVRSTAT_OV33_POS)) == (1uL << RBA_REG_SCU_EVRSTAT_OV33_POS)) || ((SMU.AG[3] & 0x00004000u) == 0x00004000u))
        {
            /* trigger a reset with an unique reset ID */
            rba_Reset_Request(RBA_EMM_RESET_GROUP, RBA_EMM_EVR33CFG_ERROR_RESET, 0u);
        }
    }

    /* External Supply over voltage */
    if((((SMU.AGCF[3].CF[0] & 0x00010000u) == 0x00000000u) && ((SMU.AGCF[3].CF[1] & 0x00010000u) == 0x00000000u) && ((SMU.AGCF[3].CF[2] & 0x00010000u) == 0x00000000u)))     // no action
    {
        /* do not a reset here */
    }
    else
    {
        /* This bit is set if VEXT secondary voltage monitor recognizes an (5.0V) over-voltage event. */        /* External Supply over voltage */
        if(((SCU.EVRSTAT & (1uL << RBA_REG_SCU_EVRSTAT_OVSWD_POS)) == (1uL << RBA_REG_SCU_EVRSTAT_OVSWD_POS)) || ((SMU.AG[3] & 0x00010000u) == 0x00010000u))
        {
            /* trigger a reset with an unique reset ID */
            rba_Reset_Request(RBA_EMM_RESET_GROUP, RBA_EMM_EVR50CFG_ERROR_RESET, 0u);
        }
    }
EOT
        }

    }
    #------------------------------------------------------------------------------------------------------------------

    # JDP stuff
    if($xCpuType_ch->{"Family"} eq "MCU_RB_JDP_UC1")
    {

        if(exists $emm_ph->{"rba_EmmJdpMonIntVolCfgDataSet"}{"rba_Emm_50VolSuppCfg"}{"rba_Emm_600UnderVolAdcSupp"}{content})
        {
            $tmp_s = $emm_ph->{"rba_EmmJdpMonIntVolCfgDataSet"}{"rba_Emm_50VolSuppCfg"}{"rba_Emm_600UnderVolAdcSupp"}{content};

            $reportData_h{"HVD600_A"}{"Action"} = $tmp_s;

        $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Event Pending Register */
    PMCDIG.EPR_VD15 = (uint32)RBA_EMM_INTVOLMON_HVD600_A;     // write 1 to clear the status flag

    /* Reset Event Select Register */
    PMCDIG.RES_VD15 &= ~((uint32)RBA_EMM_INTVOLMON_HVD600_A);    // 0 = destructive reset; 1 = functional reset

EOT

            if($tmp_s eq "FccuEvent")
            {
            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD15 &= ~((uint32)RBA_EMM_INTVOLMON_HVD600_A);    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD15 |= (uint32)RBA_EMM_INTVOLMON_HVD600_A;    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
            }
            elsif($tmp_s eq "DestructiveReset")
            {
            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD15 |= (uint32)RBA_EMM_INTVOLMON_HVD600_A;    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD15 &= ~((uint32)RBA_EMM_INTVOLMON_HVD600_A);    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
            }
            elsif($tmp_s eq "NoEvent")
            {
            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD15 &= ~((uint32)RBA_EMM_INTVOLMON_HVD600_A);    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD15 &= ~((uint32)RBA_EMM_INTVOLMON_HVD600_A);    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
            }
            else
            {
                my $errorString_s = "Error: " . $tmp_s . " unsupported tag\n";
                push (@errorArray_a, $errorString_s);
            }
        }

        if(exists $emm_ph->{"rba_EmmJdpMonIntVolCfgDataSet"}{"rba_Emm_50VolSuppCfg"}{"rba_Emm_600UnderVolPmcSupp"}{content})
        {
            $tmp_s = $emm_ph->{"rba_EmmJdpMonIntVolCfgDataSet"}{"rba_Emm_50VolSuppCfg"}{"rba_Emm_600UnderVolPmcSupp"}{content};

            $reportData_h{"HVD600_C"}{"Action"} = $tmp_s;

        $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Event Pending Register */
    PMCDIG.EPR_VD15 = (uint32)RBA_EMM_INTVOLMON_HVD600_C;     // write 1 to clear the status flag

    /* Reset Event Select Register */
    PMCDIG.RES_VD15 &= ~((uint32)RBA_EMM_INTVOLMON_HVD600_C);    // 0 = destructive reset; 1 = functional reset

EOT

            if($tmp_s eq "FccuEvent")
            {
            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD15 &= ~((uint32)RBA_EMM_INTVOLMON_HVD600_C);    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD15 |= (uint32)RBA_EMM_INTVOLMON_HVD600_C;    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
            }
            elsif($tmp_s eq "DestructiveReset")
            {
            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD15 |= (uint32)RBA_EMM_INTVOLMON_HVD600_C;    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD15 &= ~((uint32)RBA_EMM_INTVOLMON_HVD600_C);    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
            }
            elsif($tmp_s eq "NoEvent")
            {
            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD15 &= ~((uint32)RBA_EMM_INTVOLMON_HVD600_C);    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD15 &= ~((uint32)RBA_EMM_INTVOLMON_HVD600_C);    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
            }
            else
            {
                my $errorString_s = "Error: " . $tmp_s . " unsupported tag\n";
                push (@errorArray_a, $errorString_s);
            }
        }

        # not available on device 2
        if(($xCpuType_ch->{"Type"} ne "MCU_RB_JDP_UC1_DEV2") && ($xCpuType_ch->{"Type"} ne "MCU_RB_JDP_UC1_DEV2_C2"))
        {
            if(exists $emm_ph->{"rba_EmmJdpMonIntVolCfgDataSet"}{"rba_Emm_33VolSuppCfg"}{"rba_Emm_360OverVolFlashSupp"}{content})
            {
                $tmp_s = $emm_ph->{"rba_EmmJdpMonIntVolCfgDataSet"}{"rba_Emm_33VolSuppCfg"}{"rba_Emm_360OverVolFlashSupp"}{content};

                $reportData_h{"HVD360_F"}{"Action"} = $tmp_s;

            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Event Pending Register */
    PMCDIG.EPR_VD12 = (uint32)RBA_EMM_INTVOLMON_HVD360_F;     // write 1 to clear the status flag

    /* Reset Event Select Register */
    PMCDIG.RES_VD12 &= ~((uint32)RBA_EMM_INTVOLMON_HVD360_F);    // 0 = destructive reset; 1 = functional reset

EOT

                if($tmp_s eq "FccuEvent")
                {
                $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD12 &= ~((uint32)RBA_EMM_INTVOLMON_HVD360_F);    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD12 |= (uint32)RBA_EMM_INTVOLMON_HVD360_F;    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
                }
                elsif($tmp_s eq "DestructiveReset")
                {
                $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD12 |= (uint32)RBA_EMM_INTVOLMON_HVD360_F;    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD12 &= ~((uint32)RBA_EMM_INTVOLMON_HVD360_F);    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
                }
                elsif($tmp_s eq "NoEvent")
                {
                $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD12 &= ~((uint32)RBA_EMM_INTVOLMON_HVD360_F);    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD12 &= ~((uint32)RBA_EMM_INTVOLMON_HVD360_F);    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
                }
                else
                {
                    my $errorString_s = "Error: " . $tmp_s . " unsupported tag\n";
                    push (@errorArray_a, $errorString_s);
                }
            }
        }

        # not available on device 3 cut1
        if(($xCpuType_ch->{"Type"} ne "MCU_RB_JDP_UC1_DEV3"))
        {
            if(exists $emm_ph->{"rba_EmmJdpMonIntVolCfgDataSet"}{"rba_Emm_13VolSuppCfg"}{"rba_Emm_145OverVolFlashSupp"}{content})
            {
                $tmp_s = $emm_ph->{"rba_EmmJdpMonIntVolCfgDataSet"}{"rba_Emm_13VolSuppCfg"}{"rba_Emm_145OverVolFlashSupp"}{content};

                $reportData_h{"HVD145_F"}{"Action"} = $tmp_s;

            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Event Pending Register */
    PMCDIG.EPR_VD8 = (uint32)RBA_EMM_INTVOLMON_HVD145_F;     // write 1 to clear the status flag

    /* Reset Event Select Register */
    PMCDIG.RES_VD8 &= ~((uint32)RBA_EMM_INTVOLMON_HVD145_F);    // 0 = destructive reset; 1 = functional reset

EOT

                if($tmp_s eq "FccuEvent")
                {
                $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD8 &= ~((uint32)RBA_EMM_INTVOLMON_HVD145_F);    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD8 |= (uint32)RBA_EMM_INTVOLMON_HVD145_F;    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
                }
                elsif($tmp_s eq "DestructiveReset")
                {
                $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD8 |= (uint32)RBA_EMM_INTVOLMON_HVD145_F;    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD8 &= ~((uint32)RBA_EMM_INTVOLMON_HVD145_F);    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
                }
                elsif($tmp_s eq "NoEvent")
                {
                $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD8 &= ~((uint32)RBA_EMM_INTVOLMON_HVD145_F);    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD8 &= ~((uint32)RBA_EMM_INTVOLMON_HVD145_F);    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
                }
                else
                {
                    my $errorString_s = "Error: " . $tmp_s . " unsupported tag\n";
                    push (@errorArray_a, $errorString_s);
                }
            }

            if(exists $emm_ph->{"rba_EmmJdpMonIntVolCfgDataSet"}{"rba_Emm_13VolSuppCfg"}{"rba_Emm_145OverVolCoreSupp"}{content})
            {
                $tmp_s = $emm_ph->{"rba_EmmJdpMonIntVolCfgDataSet"}{"rba_Emm_13VolSuppCfg"}{"rba_Emm_145OverVolCoreSupp"}{content};

                $reportData_h{"HVD145_C"}{"Action"} = $tmp_s;

            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Event Pending Register */
    PMCDIG.EPR_VD8 = (uint32)RBA_EMM_INTVOLMON_HVD145_C;     // write 1 to clear the status flag

    /* Reset Event Select Register */
    PMCDIG.RES_VD8 &= ~((uint32)RBA_EMM_INTVOLMON_HVD145_C);    // 0 = destructive reset; 1 = functional reset

EOT

                if($tmp_s eq "FccuEvent")
                {
                $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD8 &= ~((uint32)RBA_EMM_INTVOLMON_HVD145_C);    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD8 |= (uint32)RBA_EMM_INTVOLMON_HVD145_C;    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
                }
                elsif($tmp_s eq "DestructiveReset")
                {
                $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD8 |= (uint32)RBA_EMM_INTVOLMON_HVD145_C;    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD8 &= ~((uint32)RBA_EMM_INTVOLMON_HVD145_C);    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
                }
                elsif($tmp_s eq "NoEvent")
                {
                $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD8 &= ~((uint32)RBA_EMM_INTVOLMON_HVD145_C);    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD8 &= ~((uint32)RBA_EMM_INTVOLMON_HVD145_C);    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
                }
                else
                {
                    my $errorString_s = "Error: " . $tmp_s . " unsupported tag\n";
                    push (@errorArray_a, $errorString_s);
                }
            }
        }


        if(exists $emm_ph->{"rba_EmmJdpMonIntVolCfgDataSet"}{"rba_Emm_13VolSuppCfg"}{"rba_Emm_140OverVolCoreSupp"}{content})
        {
            $tmp_s = $emm_ph->{"rba_EmmJdpMonIntVolCfgDataSet"}{"rba_Emm_13VolSuppCfg"}{"rba_Emm_140OverVolCoreSupp"}{content};

            $reportData_h{"HVD140_C"}{"Action"} = $tmp_s;

        $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Event Pending Register */
    PMCDIG.EPR_VD7 = (uint32)RBA_EMM_INTVOLMON_HVD140_C;     // write 1 to clear the status flag

    /* Reset Event Select Register */
    PMCDIG.RES_VD7 &= ~((uint32)RBA_EMM_INTVOLMON_HVD140_C);    // 0 = destructive reset; 1 = functional reset

EOT

            if($tmp_s eq "FccuEvent")
            {
            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD7 &= ~((uint32)RBA_EMM_INTVOLMON_HVD140_C);    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD7 |= (uint32)RBA_EMM_INTVOLMON_HVD140_C;    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
            }
            elsif($tmp_s eq "DestructiveReset")
            {
            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD7 |= (uint32)RBA_EMM_INTVOLMON_HVD140_C;    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD7 &= ~((uint32)RBA_EMM_INTVOLMON_HVD140_C);    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
            }
            elsif($tmp_s eq "NoEvent")
            {
            $rba_Emm_IntVolMonCfg_s .= <<EOT;
    /* Reset Event Enable Register */
    PMCDIG.REE_VD7 &= ~((uint32)RBA_EMM_INTVOLMON_HVD140_C);    // 0 = disable system reset; 1 = enable system reset

    /* FCCU Event Enable Register */
    PMCDIG.FEE_VD7 &= ~((uint32)RBA_EMM_INTVOLMON_HVD140_C);    // 0 = disable FCCU event; 1 = enable FCCU event
    /* ******************************************************************************************************* */

EOT
            }
            else
            {
                my $errorString_s = "Error: " . $tmp_s . " unsupported tag\n";
                push (@errorArray_a, $errorString_s);
            }
        }

    }
    #------------------------------------------------------------------------------------------------------------------

#    print Dumper( "$rba_Emm_IntVolMonCfg_s" );

    my $arrayLength_s = scalar(@errorArray_a);
#     print "Error messages length: ". $arrayLength_s ."\n";

    if ($arrayLength_s > 0)
    {
        my $tmpOutput_s;
        # error output
        foreach my $ReadErrors_s (@errorArray_a)
        {
           $tmpOutput_s .= $ReadErrors_s . "\n";
           print $ReadErrors_s . "\n";
        }
        conf_process::Exit("Start " . WhoAmI() . " " . $tmpOutput_s );          # exit function with error string output
    }

    return ($rba_Emm_IntVolMonCfg_s, \%reportData_h);
}

# --------------------------------------------------------------------------
# GetJdpCfg: Reads the hash from the EMM ParamDef and
#            create a FCCU configuration.
#
# Parameters:
# $_[0]: EMM configuration values from EcucValues
#
# returns an array with the FCCU configuraation values
# --------------------------------------------------------------------------
sub GetJdpCfg
{
    my $emm_ph      = $_[0];
    my @rba_Emm_RfStatus_a;
    my @errorArray_a;

    my %reportData_h;

    my $isIRQactivated_s;

    # ---------------------------------------------------
    # run through all RF Status groups
    # ---------------------------------------------------
    foreach my $RfStatusGrps_s (sort(keys(%{$emm_ph->{"rba_EmmJdpCfgDataSet"}})))
    {
        my $RfStatusGrpNr_s;
        if ($RfStatusGrps_s =~ /.*?(\d+)$/) #find out group number
        {
            $RfStatusGrpNr_s = $1;
        }

        next if ($RfStatusGrps_s =~ /__KEY$/);

        # ---------------------------------------------------
        # run through all errors from this group
        # ---------------------------------------------------
        foreach my $RfStatusGrpsError_s (sort(keys(%{$emm_ph->{"rba_EmmJdpCfgDataSet"}{$RfStatusGrps_s}})))
        {
            next if ($RfStatusGrpsError_s =~ /__KEY$/);

            my $error_s = $emm_ph->{"rba_EmmJdpCfgDataSet"}{$RfStatusGrps_s}{$RfStatusGrpsError_s}{content};

            # ---------------------------------------------------
            # all keys from the xml hash with the ending "_ErrActn"
            # ---------------------------------------------------
            if ($RfStatusGrpsError_s =~ /_ErrActn$/)
            {
                my $rfStatusGrpConf_ph = GetJdpReactionConf($error_s);
                my $valueToModify_s = $RfStatusGrpsError_s;
                my $bitPos_s;

                $valueToModify_s =~ s/_ErrActn//;                                   # cut "_ErrActn"
                $bitPos_s = GetJdpErrorBitPos($RfStatusGrps_s, $valueToModify_s);     # get bit position

                $reportData_h{"$RfStatusGrpNr_s"}{"$bitPos_s"}{"ShortName"} = $valueToModify_s;
                $reportData_h{"$RfStatusGrpNr_s"}{"$bitPos_s"}{"Action"} = $error_s;
                $reportData_h{"$RfStatusGrpNr_s"}{"$bitPos_s"}{"Active"} = 1;       # maybe needed for different error sets on different devices

                $valueToModify_s = $valueToModify_s . "_ErrPin";                    # set "_ErrPin"

                if(exists $emm_ph->{"rba_EmmJdpCfgDataSet"}{$RfStatusGrps_s}{$valueToModify_s})
                {
                    $rba_Emm_RfStatus_a[$RfStatusGrpNr_s][0] |= 1 << $bitPos_s;           # bit pos
                    $rba_Emm_RfStatus_a[$RfStatusGrpNr_s][$rfStatusGrpConf_ph->{cf}] |= 1 << $bitPos_s;
                }
                else
                {
                    my $errorString_s = "Error: " . $valueToModify_s . " NOT exists\n";
                    push (@errorArray_a, $errorString_s);
                }
            }
            # ---------------------------------------------------
            # all keys from the xml hash with the ending "_ErrPin"
            # ---------------------------------------------------
            elsif ($RfStatusGrpsError_s =~ /_ErrPin$/)
            {
                my $valueToModify_s = $RfStatusGrpsError_s;
                my $bitPos_s;
                my $tmpError_s;

                $valueToModify_s =~ s/_ErrPin//;                                  # cut "_ErrPin"
                $bitPos_s = GetJdpErrorBitPos($RfStatusGrps_s, $valueToModify_s);            # get bit position

                $valueToModify_s = $valueToModify_s . "_ErrActn";                   # set "_ErrActn"

                $reportData_h{"$RfStatusGrpNr_s"}{"$bitPos_s"}{"ErrorPin"} = $error_s;

#                print Dumper ($emm_ph->{"rba_EmmJdpCfgDataSet"}{$RfStatusGrps_s});

                if(exists $emm_ph->{"rba_EmmJdpCfgDataSet"}{$RfStatusGrps_s}{$valueToModify_s})
                {
                    $tmpError_s = $emm_ph->{"rba_EmmJdpCfgDataSet"}{$RfStatusGrps_s}{$valueToModify_s}{content};

                    if ($error_s eq "true")
                    {
                        $rba_Emm_RfStatus_a[$RfStatusGrpNr_s][5] |= 1 << $bitPos_s;        # error pin (EOUT conf)
                    }
                    elsif ($tmpError_s eq "Reset")
                    {
                        my $errorString_s = "Error: Reset is configured but no ErrorPin is set for " . $valueToModify_s . "\n";
                        push (@errorArray_a, $errorString_s);
                    }
                }
                else
                {
                    my $errorString_s = "Error: " . $valueToModify_s . " NOT exists\n";
                    push (@errorArray_a, $errorString_s);
                }
            }
            else
            {
                my $errorString_s = "Error: " . $RfStatusGrpsError_s . " unsupported tag\n";
                push (@errorArray_a, $errorString_s);
            }
        }
    }

    # function call in generate or something else
#   print Dumper ( \@rba_Emm_RfStatus_a );

    my $arrayLength_s = scalar(@errorArray_a);
#     print "Error messages length: ". $arrayLength_s ."\n";

    if ($arrayLength_s > 0)
    {
        my $tmpOutput_s;
        # error output
        foreach my $ReadErrors_s (@errorArray_a)
        {
           $tmpOutput_s .= $ReadErrors_s . "\n";
           print $ReadErrors_s . "\n";
        }
        conf_process::Exit("Start " . WhoAmI() . " " . $tmpOutput_s );          # exit function with error string output
    }

    return (\@rba_Emm_RfStatus_a, \%reportData_h);
}

# --------------------------------------------------------------------------
# GetIfxCfg: Reads the hash from the EMM ParamDef and
#            create a SMU configuration.
#
# Parameters:
# $_[0]: EMM configuration values from EcucValues
#
# returns an array with the SMU configuraation values
# --------------------------------------------------------------------------
sub GetIfxCfg
{
    my $emm_ph      = $_[0];
    my @rba_Emm_AGxCFy_a;
    my %rba_Emm_IrqCfg_h;
    my @errorArray_a;

    my %reportData_h;

    my $isIGCS0activated_s;
    my $isIGCS1activated_s;
    my $isIGCS2activated_s;

    $rba_Emm_IrqCfg_h{'IRQ0'} = 0;
    $rba_Emm_IrqCfg_h{'IRQ1'} = 0;
    $rba_Emm_IrqCfg_h{'IRQ2'} = 0;

#    print Dumper (%{$emm_ph->{"rba_EmmIfxCfgDataSet"}});

     foreach my $AlmGrps_s (sort(keys(%{$emm_ph->{"rba_EmmIfxCfgDataSet"}})))
     {
         my $AlmGrpNr_s;

         if ($AlmGrps_s =~ /.*?(\d+)$/) #find out group number
         {
            $AlmGrpNr_s = $1;
         }


         next if ($AlmGrps_s =~ /__KEY$/);
#         print $AlmGrps_s . "\n";
         foreach my $AlmGrpsErrors_s (sort(keys(%{$emm_ph->{"rba_EmmIfxCfgDataSet"}{$AlmGrps_s}})))
         {
            next if ($AlmGrpsErrors_s =~ /__KEY$/);
#            print "$AlmGrpsErrors_s \n";

            my $error_s = $emm_ph->{"rba_EmmIfxCfgDataSet"}{$AlmGrps_s}{$AlmGrpsErrors_s}{content};
#            print "Error: " . $error_s . "\n";        # error action

            if ($AlmGrpsErrors_s =~ /_ErrActn$/)                               # all keys from the xml hash with the ending "_ErrActn"
            {
                my $almGrpConf_ph = GetIfxReactionConf($error_s);                   # get the alarm group configuration from sub hash define
                my $valueToModify_s = $AlmGrpsErrors_s;
                my $bitPos_s;
                my $ErrorBit_ph;

                $valueToModify_s =~ s/_ErrActn//;                                # cut "_ErrActn"
                $ErrorBit_ph = GetIfxErrorBitPos($AlmGrps_s, $valueToModify_s);           # get bit position
                $bitPos_s = $ErrorBit_ph->{BitPos};

                $reportData_h{"$AlmGrpNr_s"}{"$bitPos_s"}{"ShortName"} = $valueToModify_s;
                $reportData_h{"$AlmGrpNr_s"}{"$bitPos_s"}{"Action"} = $error_s;
                $reportData_h{"$AlmGrpNr_s"}{"$bitPos_s"}{"Active"} = $ErrorBit_ph->{Exists};

#                print $bitPos_s . "\n";

                $valueToModify_s = $valueToModify_s . "_ErrPin";                   # set "_ErrPin"

                if($ErrorBit_ph->{Exists} == 1)
                {
#                    print $bitPos_s . "\n";
                    if(exists $emm_ph->{"rba_EmmIfxCfgDataSet"}{$AlmGrps_s}{$valueToModify_s})
                    {
    #                   print $bitPos . "\n";
                        $rba_Emm_AGxCFy_a[$AlmGrpNr_s][0] |= $almGrpConf_ph->{cf0} << $bitPos_s;
                        $rba_Emm_AGxCFy_a[$AlmGrpNr_s][1] |= $almGrpConf_ph->{cf1} << $bitPos_s;
                        $rba_Emm_AGxCFy_a[$AlmGrpNr_s][2] |= $almGrpConf_ph->{cf2} << $bitPos_s;

                        $rba_Emm_AGxCFy_a[$AlmGrpNr_s][3] |= 1 << $bitPos_s;           # bit pos

    #                    $rba_Emm_AGxCFy_a[$AlmGrpNr_s][5] = $almGrpConf_ph->{IGCSflag};           # IGCS config Flag

                        if(exists $almGrpConf_ph->{IGCSflag})
                        {
                            $rba_Emm_IrqCfg_h{'IRQ0'} = 1 if($almGrpConf_ph->{IGCSflag} eq "IGCS0");
                            $rba_Emm_IrqCfg_h{'IRQ1'} = 1 if($almGrpConf_ph->{IGCSflag} eq "IGCS1");
                            $rba_Emm_IrqCfg_h{'IRQ2'} = 1 if($almGrpConf_ph->{IGCSflag} eq "IGCS2");
                        }

    #                    print Dumper ($rba_Emm_AGxCFy_a[$AlmGrpNr_s]);

    #                    print $rba_Emm_AGxCFy_a[$AlmGrpNr_s][5] . "\n";
                    }
                    else
                    {
                        my $errorString_s = "Error: " . $valueToModify_s . " NOT exists\n";
                        push (@errorArray_a, $errorString_s);
                    }
                }

            }
            elsif ($AlmGrpsErrors_s =~ /_ErrPin$/)                              # all keys from the xml hash wit the ending "_ErrPin"
            {
                my $valueToModify_s = $AlmGrpsErrors_s;
                my $bitPos_s;
                my $tmpError_s;
                my $ErrorBit_ph;

                $valueToModify_s =~ s/_ErrPin//;                                  # cut "_ErrPin"
                $ErrorBit_ph = GetIfxErrorBitPos($AlmGrps_s, $valueToModify_s);            # get bit position
                $bitPos_s = $ErrorBit_ph->{BitPos};

                $valueToModify_s = $valueToModify_s . "_ErrActn";                   # set "_ErrActn"

                $reportData_h{"$AlmGrpNr_s"}{"$bitPos_s"}{"ErrorPin"} = $error_s;

#                print "tmpError: " . $tmpError_s . "\n";

                if($ErrorBit_ph->{Exists} == 1)
                {
                    if(exists $emm_ph->{"rba_EmmIfxCfgDataSet"}{$AlmGrps_s}{$valueToModify_s})
                    {
                        $tmpError_s = $emm_ph->{"rba_EmmIfxCfgDataSet"}{$AlmGrps_s}{$valueToModify_s}{content};

                        if ($error_s eq "true")
                        {
                            $rba_Emm_AGxCFy_a[$AlmGrpNr_s][4] |= 1 << $bitPos_s;        # error pin (FSP conf)
                        }
                        elsif ($tmpError_s eq "Reset")
                        {
                            my $errorString_s = "Error: Reset is configured but no ErrorPin is set for " . $valueToModify_s . "\n";
                            push (@errorArray_a, $errorString_s);
                        }
                    }
                    else
                    {
                        my $errorString_s = "Error: " . $valueToModify_s . " NOT exists\n";
                        push (@errorArray_a, $errorString_s);
                    }
                }
            }
            else
            {
                my $errorString_s = "Error: " . $AlmGrpsErrors_s . " unsupported tag\n";
                push (@errorArray_a, $errorString_s);
            }
         }

     }

     my $arrayLength_s = scalar(@errorArray_a);
#     print "Error messages length: ". $arrayLength_s ."\n";

     if ($arrayLength_s > 0)
     {
        my $tmpOutput_s;
        # error output
        foreach my $ReadErrors_s (@errorArray_a)
        {
           $tmpOutput_s .= $ReadErrors_s . "\n";
           print $ReadErrors_s . "\n";
        }
        conf_process::Exit("Start " . WhoAmI() . " " . $tmpOutput_s );          # exit function with error string output
     }


     # debug output
#     print "------------------------------\n";
#     print "AGxCF0: " . $rba_Emm_AGxCFy_a[0][0] ."\n";
#     print "AGxCF1: " . $rba_Emm_AGxCFy_a[0][1] ."\n";
#     print "AGxCF2: " . $rba_Emm_AGxCFy_a[0][2] ."\n";
#     print "BitPositions: " . $rba_Emm_AGxCFy_a[0][3] ."\n";
#     print "AGxFSP: " . $rba_Emm_AGxCFy_a[0][4] ."\n";
#     print "------------------------------\n";

#    print Dumper (\@rba_Emm_AGxCFy_a);
#     print Dumper (\%reportData_h);
     return (\@rba_Emm_AGxCFy_a, \%rba_Emm_IrqCfg_h, \%reportData_h);
}



#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[1][0]: Path to C source files
# $_[1][1]: Path to C header files
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
    my $rba_Emm_ErrorPinMode_s = $_[0];

    # Create initial log entry
    my $nameAction_s = 'rba_Emm_Forward';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $emm_ph = conf_process::Pop('rba_Emm');
#    print Dumper(GetPostBuildVariants());

    my %xCpuType_ch;        # machine type information

    # ---------------------------------------------------
    # get machine type information
    # ---------------------------------------------------
    %xCpuType_ch = GetCpuType();

    my @postBuildCfg_a = GetPostBuildVariants();        # returns _4Cyl or _6Cyl for example
    my $numberOfPostBuilds_s = scalar(@postBuildCfg_a);

    my $DioChannelKey_s =   "rba_Emm_ErrorPin";

    my $rbHwPort_s =        "";
    my $rbHwPin_s =         "";
    my $rbHwPinDio_s =      "";

    my $portPinKey_s                        = "";
    my $portPinDirection_s                  = "";
    my $portPinDirectionChangeable_s        = "";
    my $portPinInitialMode_s                = "";
    my $portPinLevelValue_s                 = "";
    my @portPinModeList_a                   = ();
    my $portPinModeChangeable_s             = "";
    my $portPinRbCharacteristicInput_s      = "";
    my $portPinRbCharacteristicOutput_s     = "";
    my @portPinRbFeature_a                  = ();
    my $portPinStrength_s                   = "";

    my %postbuildReportData_h;
    my %portReportData_h;
    my %dioReportData_h;

    # device dependent
    if($xCpuType_ch{"Family"} eq "MCU_RB_JDP_UC1")
    {
        $rbHwPort_s =       "B";
        $rbHwPin_s =        "11";
        $rbHwPinDio_s =     "11";

        $portPinKey_s                       = "rba_Emm_ErrorPin";
#        $portPinDirection_s                 = "PORT_PIN_DIRECTION_OUT";
#        $portPinDirectionChangeable_s       = "true";
#        $portPinInitialMode_s               = "PORT_PIN_MODE_OUTPUT_EMM_MSCR27_SSS5";
#        $portPinLevelValue_s                = "PORT_PIN_LEVEL_LOW";
        @portPinModeList_a                  = ( {'content' => "PORT_PIN_MODE_OUTPUT_EMM_MSCR27_SSS5"} );
        $portPinModeChangeable_s            = "true";
#        $portPinRbCharacteristicInput_s     = "PORT_PIN_CHARACTERISTIC_INPUT_PULLUP";

        if($rba_Emm_ErrorPinMode_s eq "RBA_EMM_PUSHPULL")
        {
            $portPinRbCharacteristicOutput_s    = "PORT_PIN_CHARACTERISTIC_OUTPUT_PUSHPULL";
        }
        elsif($rba_Emm_ErrorPinMode_s eq "RBA_EMM_OPENDRAIN")
        {
            $portPinRbCharacteristicOutput_s    = "PORT_PIN_CHARACTERISTIC_OUTPUT_OPENDRAIN";
        }
        $portPinStrength_s                  = "PORT_PIN_STRENGTH_STRONG";
        @portPinRbFeature_a                 = ( {'content' => "PORT_PIN_FEATURE_NO_INIT"} );


        #-------------------------------------------------------------------------------------------------
        if($numberOfPostBuilds_s > 0)
        {
            foreach my $postBuildCfgID_s (@postBuildCfg_a)
            {

                $postbuildReportData_h{"ID".$postBuildCfgID_s}{"PostBuildID"} = $postBuildCfgID_s;
                $postbuildReportData_h{"ID".$postBuildCfgID_s}{"DioName"} = 'rba_IoMcuDio_ConfigSet'.$postBuildCfgID_s;
                $postbuildReportData_h{"ID".$postBuildCfgID_s}{"PortName"} = 'PortConfigSet'.$postBuildCfgID_s;

                # IoMcuDio Push
                # push configuration for act post build dataset
                my %dioPushData_h = (
                                        'rba_IoMcuDio__KEY' => { 'content' => 'rba_IoMcuDio' },
                                        'rba_IoMcuDio_ConfigSet' =>
                                        {
                                            'rba_IoMcuDio_ConfigSet__KEY' => { 'content' => 'rba_IoMcuDio_ConfigSet'.$postBuildCfgID_s },
                                            'rba_IoMcuDio_SignalDio' =>
                                            [
                                                #0
                                                {
                                                    'rba_IoMcuDio_Connector' => [
                                                                                {
                                                                                    'content' => 'DIO_B_11'
                                                        }
                                                    ]
                                                    ,
                                                    'rba_IoMcuDio_Direction' => {
                                                            'content' => 'Output'
                                                    }
                                                    ,
                                                    'rba_IoMcuDio_DirectionChangeable' => {
                                                            'content' => 'true'
                                                    }
                                                    ,
                                                    'rba_IoMcuDio_InitState' => {
                                                            'content' => 'Idle'
                                                    }
                                                    ,
                                                    'rba_IoMcuDio_SignalDio__KEY' => {
                                                            'content' => 'rba_Emm_ErrorPin'
                                                    }
                                                },
                                            ]
                                        },
                                    );

                conf_process::Push("rba_Emm",
                                   ["rba_IoMcuDio"],
                                   [\%dioPushData_h],
                                   '/RB/RBA/rba_IoMcuDio/EcucModuleDefs'
                );

#                push(@dioReportData_a, %dioPushData_h);
                %dioReportData_h = %dioPushData_h;
#                print Dumper ( \%dioReportData_h );


                # Port Push
                # Create hash for mandatory parameters of this signal

                my %pushData_h = (
                    'Port__KEY'     => {'content' => 'Port'},
                    'PortConfigSet' => {
                        'PortConfigSet__KEY' => {'content' => 'PortConfigSet'.$postBuildCfgID_s},
                        'PortContainer'      => {
                            'PortContainer__KEY' => {'content' => "Port_".$rbHwPort_s},
                            # PortNumberOfPortPins will be calculated by the Port module.
                            'PortPin'            => {
                                'PortPin__KEY'                  => {'content' => $portPinKey_s},
                                # PortPinRbCharacteristicInput must be set manually in the PORT module.
                                # PortPinRbCharacteristicOutput must be set manually in the PORT module.
                                #'PortPinDirection'              => {'content' => $portPinDirection_s},
                                #'PortPinDirectionChangeable'    => {'content' => $portPinDirectionChangeable_s},
                                # 'PortPinId' will be calculated by the PORT module.
                                #'PortPinInitialMode'            => {'content' => $portPinInitialMode_s},
                                #'PortPinLevelValue'             => {'content' => $portPinLevelValue_s},
                                'PortPinMode'                   => [@portPinModeList_a],
                                'PortPinModeChangeable'         => {'content' => $portPinModeChangeable_s},
                                #'PortPinRbCharacteristicInput'  => {'content' => $portPinRbCharacteristicInput_s},
                                'PortPinRbCharacteristicOutput' => {'content' => $portPinRbCharacteristicOutput_s},
                                # PortPinModes will be calculated by the PORT module.
                                # PortPinModeChangeable must be set manually in the PORT module.
                                # PortPinStrength must be set manually in the PORT module.
                                'PortPinRbFeature'              => [@portPinRbFeature_a],
                                'PortPinRbHwConnector'          => {'content' => 'PORT_' . $rbHwPort_s . '_' . $rbHwPin_s},
                                'PortPinStrength'               => {'content' => $portPinStrength_s}
                           }
                        }
                    }
                );

                # Forward the signal's configuration
                conf_process::Push("rba_Emm",
                                   ["Port"],
                                   [\%pushData_h],
                                   '/AUTOSAR_Port/EcucModuleDefs'
                );

#                push(@portReportData_a, %pushData_h);
                %portReportData_h = %pushData_h;
#                print Dumper ( \%portReportData_h );

#                print Dumper ( \%pushData_h );
            }
        }
        #-------------------------------------------------------------------------------------------------




    }
    if($xCpuType_ch{"Family"} eq "MCU_RB_IFX_UC1")
    {
        $rbHwPort_s =       "33";
        $rbHwPin_s =        "08";
        $rbHwPinDio_s =     "8";

        $portPinKey_s                       = "rba_Emm_ErrorPin";
        $portPinDirection_s                 = "PORT_PIN_DIRECTION_OUT";
        $portPinDirectionChangeable_s       = "true";
        $portPinInitialMode_s               = "PORT_PIN_MODE_OUTPUT_DIO";
        $portPinLevelValue_s                = "PORT_PIN_LEVEL_LOW";
        @portPinModeList_a                  = ( {'content' => "PORT_PIN_MODE_OUTPUT_DIO"}, {'content' => "PORT_PIN_MODE_INPUT_DIO"} );
        $portPinRbCharacteristicInput_s     = "PORT_PIN_CHARACTERISTIC_INPUT_NOPULL"; #"PORT_PIN_CHARACTERISTIC_INPUT_DIO"; #"PORT_PIN_MODE_INPUT_DIO";
        if($rba_Emm_ErrorPinMode_s eq "RBA_EMM_PUSHPULL")
        {
            $portPinRbCharacteristicOutput_s    = "PORT_PIN_CHARACTERISTIC_OUTPUT_PUSHPULL";
        }
        elsif($rba_Emm_ErrorPinMode_s eq "RBA_EMM_OPENDRAIN")
        {
            $portPinRbCharacteristicOutput_s    = "PORT_PIN_CHARACTERISTIC_OUTPUT_OPENDRAIN";
        }
        #$portPinRbCharacteristicOutput_s   = $rba_Emm_ErrorPinMode_s;              #"PORT_PIN_CHARACTERISTIC_OUTPUT_PUSHPULL"; #PORT_PIN_CHARACTERISTIC_OUTPUT_OPENDRAIN
        @portPinRbFeature_a                   = ( {'content' => "PORT_PIN_FEATURE_INPUT_TTL"} );
        $portPinStrength_s                  = "PORT_PIN_STRENGTH_STRONG";

        #-------------------------------------------------------------------------------------------------

        if($numberOfPostBuilds_s > 0)
        {
            foreach my $postBuildCfgID_s (@postBuildCfg_a)
            {

                $postbuildReportData_h{"ID".$postBuildCfgID_s}{"PostBuildID"} = $postBuildCfgID_s;
                $postbuildReportData_h{"ID".$postBuildCfgID_s}{"DioName"} = 'DioConfig'.$postBuildCfgID_s;
                $postbuildReportData_h{"ID".$postBuildCfgID_s}{"PortName"} = 'PortConfigSet'.$postBuildCfgID_s;


                # Dio Push
                my %dioPushData_h = (
                                    'Dio__KEY'  => {'content' => 'Dio'},
                                        'DioConfig' => {
                                            'DioConfig__KEY' => {'content' => 'DioConfig'.$postBuildCfgID_s},
                                            'DioPort'        => {
                                                'DioPort__KEY' => {'content' => "Port_".$rbHwPort_s},
                                                # DioPortId will be calculated by the Dio module.
                                                'DioRbHwPort'  => {'content' => $rbHwPort_s},
                                                'DioChannel'   => {
                                                    'DioChannel__KEY' => {'content' => $DioChannelKey_s},
                                                    # DioChannelId will be calculated by the Dio module.
                                                    'DioRbHwPin'      => {'content' => $rbHwPinDio_s},
                                                },
                                            },
                                        },
                        );
                conf_process::Push("rba_Emm",
                                   ["Dio"],
                                   [\%dioPushData_h],
                                   '/AUTOSAR_Dio/EcucModuleDefs'
                );

                %dioReportData_h = %dioPushData_h;

                # Port Push
                # Create hash for mandatory parameters of this signal

                my %pushData_h = (
                    'Port__KEY'     => {'content' => 'Port'},
                    'PortConfigSet' => {
                        'PortConfigSet__KEY' => {'content' => 'PortConfigSet'.$postBuildCfgID_s},
                        'PortContainer'      => {
                            'PortContainer__KEY' => {'content' => "Port_".$rbHwPort_s},
                            # PortNumberOfPortPins will be calculated by the Port module.
                            'PortPin'            => {
                                'PortPin__KEY'                  => {'content' => $portPinKey_s},
                                # PortPinRbCharacteristicInput must be set manually in the PORT module.
                                # PortPinRbCharacteristicOutput must be set manually in the PORT module.
                                'PortPinDirection'              => {'content' => $portPinDirection_s},
                                'PortPinDirectionChangeable'    => {'content' => $portPinDirectionChangeable_s},
                                # 'PortPinId' will be calculated by the PORT module.
                                'PortPinInitialMode'            => {'content' => $portPinInitialMode_s},
                                'PortPinLevelValue'             => {'content' => $portPinLevelValue_s},
                                'PortPinMode'                   => [@portPinModeList_a],
                                #'PortPinModeChangeable'         => {'content' => $portPinModeChangeable_s},
                                'PortPinRbCharacteristicInput'  => {'content' => $portPinRbCharacteristicInput_s},
                                'PortPinRbCharacteristicOutput' => {'content' => $portPinRbCharacteristicOutput_s},
                                # PortPinModes will be calculated by the PORT module.
                                # PortPinModeChangeable must be set manually in the PORT module.
                                # PortPinStrength must be set manually in the PORT module.
                                'PortPinRbFeature'              => [@portPinRbFeature_a],
                                'PortPinRbHwConnector'          => {'content' => 'PORT_' . $rbHwPort_s . '_' . $rbHwPin_s},
                                'PortPinStrength'               => {'content' => $portPinStrength_s}
                           }
                        }
                    }
                );

                # Forward the signal's configuration
                conf_process::Push("rba_Emm",
                                   ["Port"],
                                   [\%pushData_h],
                                   '/AUTOSAR_Port/EcucModuleDefs'
                );

                %portReportData_h = %pushData_h;

#                push(@portReportData_a, %pushData_h);
#                print Dumper ( \@portReportData_a );
            }
        }
        #-------------------------------------------------------------------------------------------------
    }

    return (\%postbuildReportData_h, \%portReportData_h, \%dioReportData_h);
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardGeneralResetCfg: Pushes resets to rba_Reset which are required to map
#
# Parameters: none
#----------------------------------------------------------------------------------------------------------------------
sub ForwardGeneralResetCfg
{

    # RBA_EMM_INVALID_STAT_RESET push for invalid BootCtrl status register values
    conf_process::Push(
        "rba_Emm",
        ["rba_Reset"],
        {
            rba_Reset__KEY      => {content => "rba_Reset"},
            rba_Reset_Config    => {
                rba_Reset_Config__KEY   => {content => "rba_Reset_Config"},
                rba_Reset_ConfData      => [
                    (
                        {
                            rba_Reset_ConfData__KEY => {content => "RBA_EMM_INVALID_STAT_RESET"},
                                rba_Reset_DemVis        => {content => "RBA_RESET_DEM_0"},
                                rba_Reset_Desc          => {content => "rba_Emm Module reset for invalid Status register values"},
                                rba_Reset_GrpId         => {content => "RBA_EMM_RESET_GROUP"},
                                rba_Reset_HistBufVis    => {content => "true"},
                                rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"},
                        }
                    )
                ]
            },
        },
        "/RB/RBA/rba_Reset/EcucModuleDefs"
    );

    # RBA_EMM_EVR13CFG_ERROR_RESET push for EVR 1.3V over voltage monitor configuration problems
    conf_process::Push(
        "rba_Emm",
        ["rba_Reset"],
        {
            rba_Reset__KEY      => {content => "rba_Reset"},
            rba_Reset_Config    => {
                rba_Reset_Config__KEY   => {content => "rba_Reset_Config"},
                rba_Reset_ConfData      => [
                    (
                        {
                            rba_Reset_ConfData__KEY => {content => "RBA_EMM_EVR13CFG_ERROR_RESET"},
                                rba_Reset_DemVis        => {content => "RBA_RESET_DEM_0"},
                                rba_Reset_Desc          => {content => "rba_Emm Module reset for EVR 1.3V over voltage detected"},
                                rba_Reset_GrpId         => {content => "RBA_EMM_RESET_GROUP"},
                                rba_Reset_HistBufVis    => {content => "true"},
                                rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"},
                        }
                    )
                ]
            },
        },
        "/RB/RBA/rba_Reset/EcucModuleDefs"
    );

    # RBA_EMM_EVR33CFG_ERROR_RESET push for EVR 3.3V over voltage monitor configuration problems
    conf_process::Push(
        "rba_Emm",
        ["rba_Reset"],
        {
            rba_Reset__KEY      => {content => "rba_Reset"},
            rba_Reset_Config    => {
                rba_Reset_Config__KEY   => {content => "rba_Reset_Config"},
                rba_Reset_ConfData      => [
                    (
                        {
                            rba_Reset_ConfData__KEY => {content => "RBA_EMM_EVR33CFG_ERROR_RESET"},
                                rba_Reset_DemVis        => {content => "RBA_RESET_DEM_0"},
                                rba_Reset_Desc          => {content => "rba_Emm Module reset for EVR 3.3V over voltage detected"},
                                rba_Reset_GrpId         => {content => "RBA_EMM_RESET_GROUP"},
                                rba_Reset_HistBufVis    => {content => "true"},
                                rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"},
                        }
                    )
                ]
            },
        },
        "/RB/RBA/rba_Reset/EcucModuleDefs"
    );

    # RBA_EMM_EVR50CFG_ERROR_RESET push for EVR 5.0V over voltage monitor configuration problems
    conf_process::Push(
        "rba_Emm",
        ["rba_Reset"],
        {
            rba_Reset__KEY      => {content => "rba_Reset"},
            rba_Reset_Config    => {
                rba_Reset_Config__KEY   => {content => "rba_Reset_Config"},
                rba_Reset_ConfData      => [
                    (
                        {
                            rba_Reset_ConfData__KEY => {content => "RBA_EMM_EVR50CFG_ERROR_RESET"},
                                rba_Reset_DemVis        => {content => "RBA_RESET_DEM_0"},
                                rba_Reset_Desc          => {content => "rba_Emm Module reset for EVR 5.0V over voltage detected"},
                                rba_Reset_GrpId         => {content => "RBA_EMM_RESET_GROUP"},
                                rba_Reset_HistBufVis    => {content => "true"},
                                rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"},
                        }
                    )
                ]
            },
        },
        "/RB/RBA/rba_Reset/EcucModuleDefs"
    );

}

#----------------------------------------------------------------------------------------------------------------------
# GetClockConfig: Reads frequency of the given clock symbol
#
# Parameters:
# $_[0]: Clock symbol (Name of the clock source)
#----------------------------------------------------------------------------------------------------------------------
sub GetClockConfig
{
    my $SearchString_s = $_[0];
    my $ecucMcu_ph     = conf_process::Pop("Mcu");
    my %EqualChk_h;

    foreach my $ecucPbCfg_ph (@{$ecucMcu_ph->{McuModuleConfiguration}})
    {
        foreach my $ecucMcuClkCfg_ph (@{$ecucPbCfg_ph->{McuClockSettingConfig}})
        {
            foreach my $ecucMcuClkRefPnt_ph (@{$ecucMcuClkCfg_ph->{McuClockReferencePoint}})
            {
                if ($ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} =~ m/$SearchString_s/)
                {
                    # check if it exist already
                    if (exists $EqualChk_h{$ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content}})
                    {
                        # check if it is not equal to the current one if unequal abort here
                        if($EqualChk_h{$ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content}} != $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content})
                        {
                            conf_process::Exit(
                                "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                                "# " . Where() . "\n" .
                                "#\n" .
                                "# Found differing configurations for $ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} in MCU clock settings config.\n" .
                                "# Mcu currently only supports one $ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} setting accross all PB variants.\n"
                            );
                        }
                    }
                    else
                    {
                        # store frequency information
                        $EqualChk_h{$ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content}} = $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content};
                    }
                }
            }
        }
    }

    return %EqualChk_h;
}

# --------------------------------------------------------------------------
# GetPostBuildVariants: Reads the postbuild variants for pushing.
#
# returns an array with _4Cyl or _6Cyl for example
# --------------------------------------------------------------------------
sub GetPostBuildVariants
{
    my $emm_ph = conf_process::Pop('EcuM');
    my @result_a = ();

    if (defined $emm_ph)
    {
        foreach my $EcuMConfiguration_ph (@{$emm_ph->{"EcuMConfiguration"}})
        {
            if($EcuMConfiguration_ph->{"EcuMConfiguration__KEY"}{"content"} =~ m/EcuMConfiguration_(.*)/)   # if one or more postbuild
            {
                push(@result_a, "_" . $1);
            }
            elsif($EcuMConfiguration_ph->{"EcuMConfiguration__KEY"}{"content"} =~ m/^EcuMConfiguration$/)   # if only one postbuild
            {
                push(@result_a, "");
            }
            else
            {
                conf_process::Exit( WhoAmI() . " Unable to get postbuild variants form EcuM" );
            }
        }
    }
    else
    {
        conf_process::Exit( WhoAmI() . " Unable to get EcuM configuration");
    }

    return sort(@result_a);
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Creates a txt report file for the EMM configuration
#
# Parameters:
# $_[0]: Path to report directory                       [IN]
# $_[1]: error pin report data
# $_[2]: error group report data
# $_[3]: internal temperature monitor report data
# $_[4]: internal clock monitor report data
# $_[5]: internal voltage monitor report data
# $_[6]: all postbuild variants for report output
# $_[7]: pushed Port configuration report data
# $_[8]: pushed Dio/IoMcuDio configuration report data
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{
    my $path_reports_s = $_[0];
    my $errorPinReport_ph = $_[1];
    my $errorGroupReport_ph = $_[2];
    my $intTempMonReport_ph = $_[3];
    my $intClockMonReport_ph = $_[4];
    my $intVolMonReport_ph = $_[5];
    my $postbuildReportData_ph = $_[6];
    my $portReportData_ph = $_[7];
    my $dioReportData_ph = $_[8];

    my $reportString_s = '';
    my $scriptname_s   = __PACKAGE__ . ".pm";

    my %xCpuType_ch;        # machine type information

    # ---------------------------------------------------
    # get machine type information
    # ---------------------------------------------------
    %xCpuType_ch = GetCpuType();

    $reportString_s .= <<EOT;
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
#
####################################################################################################



Report file for the rba_Emm MCAL
====================================================================================================
(auto generated by configuration script $scriptname_s)

Processor Family         : $xCpuType_ch{"Family"}
Processor Type           : $xCpuType_ch{"Type"}

EOT

    foreach my $group_s (sort(keys(%{$errorGroupReport_ph})))
    {
        my @TableData_a;

        $reportString_s .= <<EOT;
************************************************************************************************************************
| Error Group $group_s
************************************************************************************************************************
EOT

        push(@TableData_a,
            [
                "Bit Pos. ", "Short Name ", "Action ", "ErrorPin ", "State "
            ]
        );

        foreach my $bitPos_s (sort ({$a <=> $b} keys(%{$errorGroupReport_ph->{$group_s}})))
        {
            my $ShortName_s = $errorGroupReport_ph->{$group_s}{$bitPos_s}{"ShortName"};
            my $Action_s = $errorGroupReport_ph->{$group_s}{$bitPos_s}{"Action"};
            my $ErrorPin_s = $errorGroupReport_ph->{$group_s}{$bitPos_s}{"ErrorPin"};

            my $Active_s = $errorGroupReport_ph->{$group_s}{$bitPos_s}{"Active"};

            if($Active_s == 0)
            {
                $Active_s = "inactive";
            }
            else
            {
                $Active_s = "active";
            }

            push(@TableData_a, [$bitPos_s, $ShortName_s, $Action_s , $ErrorPin_s, $Active_s]);
        }

         $reportString_s .= GenerateASCIITable(\@TableData_a) . "\n";
    }


    # device dependent
    if($xCpuType_ch{"Family"} eq "MCU_RB_IFX_UC1")
    {
        my @TableData_a;
        $reportString_s .= <<EOT;
************************************************************************************************************************
| Temperature Monitoring (this moinitor is only active for trimmed devices)
************************************************************************************************************************
EOT

        push(@TableData_a,
            [
                "Short Name ", "Configured Value ", "Temperature Limit "
            ]
        );

        foreach my $TempName_s (sort (keys(%{$intTempMonReport_ph})))
        {
            my $ShortName_s = $TempName_s;
            my $RawValue_s = $intTempMonReport_ph->{$TempName_s}{"RawValue"};
            my $Value_s = $intTempMonReport_ph->{$TempName_s}{"Value"} . " degC";

            push(@TableData_a, [$ShortName_s, $RawValue_s, $Value_s]);

#            print values %{$intTempMonReport_ph->{$TempName_s}};
        }

        $reportString_s .= GenerateASCIITable(\@TableData_a) . "\n";

        $reportString_s .= <<EOT;
************************************************************************************************************************
| Clock Monitoring (this moinitor is only active for trimmed devices)
************************************************************************************************************************
EOT
        @TableData_a = ();
        push(@TableData_a,
            [
                "Clock ", "Frequency ", "Configured Factor "
            ]
        );

        foreach my $ClockName_s (sort (keys(%{$intClockMonReport_ph})))
        {
            my $Frequency_s = $intClockMonReport_ph->{"$ClockName_s"}{"MHz"} . " MHz";
            my $Value_s = $intClockMonReport_ph->{"$ClockName_s"}{"Value"};

            push(@TableData_a, [$ClockName_s, $Frequency_s, $Value_s]);
        }

        $reportString_s .= GenerateASCIITable(\@TableData_a) . "\n";


        $reportString_s .= <<EOT;
************************************************************************************************************************
| Voltage Monitoring (this moinitor is only active for trimmed devices)
************************************************************************************************************************
EOT
        @TableData_a = ();
        push(@TableData_a,
            [
                "Short Name ", "Voltage Limit ", "Hex Value "
            ]
        );

        foreach my $VoltageName_s (sort (keys(%{$intVolMonReport_ph})))
        {
            my $VoltageLimit_s = $intVolMonReport_ph->{$VoltageName_s}{"VoltageLimit"} . "V";
            my $HexValue_s = $intVolMonReport_ph->{$VoltageName_s}{"HexValue"};

            push(@TableData_a, [$VoltageName_s, $VoltageLimit_s, $HexValue_s]);
        }

        $reportString_s .= GenerateASCIITable(\@TableData_a) . "\n";

    }



    # device dependent
    if($xCpuType_ch{"Family"} eq "MCU_RB_JDP_UC1")
    {
        my @TableData_a;
        $reportString_s .= <<EOT;
************************************************************************************************************************
| Temperature Monitoring
************************************************************************************************************************
EOT

        push(@TableData_a,
            [
                "Temperature ", "Action "
            ]
        );

        if(exists $intTempMonReport_ph->{"rba_Emm_IntTempMonTemp0"})
        {
            my $Temperature_s = "-40°C";
            my $Action_s = $intTempMonReport_ph->{"rba_Emm_IntTempMonTemp0"}{"Action"};

            push(@TableData_a, [$Temperature_s, $Action_s]);
        }
        if(exists $intTempMonReport_ph->{"rba_Emm_IntTempMonTemp2"})
        {
            my $Temperature_s = "150°C";
            my $Action_s = $intTempMonReport_ph->{"rba_Emm_IntTempMonTemp2"}{"Action"};

            push(@TableData_a, [$Temperature_s, $Action_s]);
        }
        if(exists $intTempMonReport_ph->{"rba_Emm_IntTempMonTemp3"})
        {
            my $Temperature_s = "165°C";
            my $Action_s = $intTempMonReport_ph->{"rba_Emm_IntTempMonTemp3"}{"Action"};

            push(@TableData_a, [$Temperature_s, $Action_s]);
        }

        $reportString_s .= GenerateASCIITable(\@TableData_a) . "\n";

        $reportString_s .= <<EOT;
************************************************************************************************************************
| Clock Monitoring
************************************************************************************************************************
EOT
        @TableData_a = ();
        push(@TableData_a,
            [
                "Clock ", "LowerLimit ", "Frequency ", "UpperLimit "
            ]
        );

        foreach my $ClockName_s (sort (keys(%{$intClockMonReport_ph})))
        {
            my $LowerLimit_s = $intClockMonReport_ph->{"$ClockName_s"}{"LowerLimit"}  . " MHz";
            my $Frequency_s = $intClockMonReport_ph->{"$ClockName_s"}{"MHz"}  . " MHz";
            my $UpperLimit_s = $intClockMonReport_ph->{"$ClockName_s"}{"UpperLimit"}  . " MHz";

            push(@TableData_a, [$ClockName_s, $LowerLimit_s, $Frequency_s, $UpperLimit_s]);
        }

        $reportString_s .= GenerateASCIITable(\@TableData_a) . "\n";

        $reportString_s .= <<EOT;
************************************************************************************************************************
| Voltage Monitoring
************************************************************************************************************************
EOT
        @TableData_a = ();
        push(@TableData_a,
            [
                "Voltage ", "Action "
            ]
        );

        foreach my $VoltageName_s (sort (keys(%{$intVolMonReport_ph})))
        {
            my $Action_s = $intVolMonReport_ph->{"$VoltageName_s"}{"Action"};

            push(@TableData_a, [$VoltageName_s, $Action_s]);
        }

        $reportString_s .= GenerateASCIITable(\@TableData_a) . "\n";
    }


    if(defined $postbuildReportData_ph)
    {
        my @TableData_a;

        $reportString_s .= <<EOT;
************************************************************************************************************************
| Pushed to PostBuild Variants
************************************************************************************************************************
EOT

        push(@TableData_a,
            [
                "Post Build ID ", "Dio/IoMcuDio Name ", "Port Name "
            ]
        );


        foreach my $postBuildId_s (sort(keys(%{$postbuildReportData_ph})))
        {
#            print $postBuildId_s . "\n";

            my $PostBuildId_s = $postbuildReportData_ph->{$postBuildId_s}{"PostBuildID"};
            my $DioName_s = $postbuildReportData_ph->{$postBuildId_s}{"DioName"};
            my $PortName_s = $postbuildReportData_ph->{$postBuildId_s}{"PortName"};

            push(@TableData_a, [$PostBuildId_s, $DioName_s, $PortName_s]);
        }

        $reportString_s .= GenerateASCIITable(\@TableData_a) . "\n";
    }


    if(exists $portReportData_ph->{"PortConfigSet"}{"PortContainer"})
    {
        my @TableData_a;

        $reportString_s .= <<EOT;
************************************************************************************************************************
| Pushed Port Configuration
************************************************************************************************************************
EOT

        push(@TableData_a,
            [
                "Short Name ", "Value "
            ]
        );

        foreach my $PortPin_s (keys(%{$portReportData_ph->{"PortConfigSet"}{"PortContainer"}{"PortPin"}}))
        {
#            print "x${PortPin_s}x" . "\n";

            my $ShortName_s = $PortPin_s;

#            print "$PortPin_s" . ref($portReportData_ph->{"PortConfigSet"}{"PortContainer"}{"PortPin"}{$PortPin_s}) ."\n";

            if( ref($portReportData_ph->{"PortConfigSet"}{"PortContainer"}{"PortPin"}{$PortPin_s}) eq "HASH" )
            {
                my $ShortNameValue_s = $portReportData_ph->{"PortConfigSet"}{"PortContainer"}{"PortPin"}{$PortPin_s}{content};

                push(@TableData_a, [$ShortName_s, $ShortNameValue_s]);
            }
            elsif ( ref($portReportData_ph->{"PortConfigSet"}{"PortContainer"}{"PortPin"}{$PortPin_s}) eq "ARRAY" )
            {


                my $ShortNameValue_s = join(", ", map { $_->{content} } @{$portReportData_ph->{"PortConfigSet"}{"PortContainer"}{"PortPin"}{$PortPin_s}});

                push(@TableData_a, [$ShortName_s, $ShortNameValue_s]);
            }
        }

        $reportString_s .= GenerateASCIITable(\@TableData_a) . "\n";
    }

    if((exists $dioReportData_ph->{"rba_IoMcuDio_ConfigSet"}{"rba_IoMcuDio_SignalDio"}) || (exists $dioReportData_ph->{"DioConfig"}{"DioPort"}))
    {
        my @TableData_a;

        $reportString_s .= <<EOT;
************************************************************************************************************************
| Pushed Dio/IoMcuDio Configuration
************************************************************************************************************************
EOT

        push(@TableData_a,
            [
                "Short Name ", "Value "
            ]
        );

        if($xCpuType_ch{"Family"} eq "MCU_RB_IFX_UC1")
        {
            foreach my $DioSignal_s (keys(%{$dioReportData_ph->{"DioConfig"}{"DioPort"}}))
            {
                if(exists $dioReportData_ph->{"DioConfig"}{"DioPort"}{$DioSignal_s}{content})
                {
                    my $ShortName_s = $DioSignal_s;
                    my $ShortNameValue_s = $dioReportData_ph->{"DioConfig"}{"DioPort"}{$DioSignal_s}{content};

                    push(@TableData_a, [$ShortName_s, $ShortNameValue_s]);
                }
                else
                {
                    foreach my $DioChannel_s (keys(%{$dioReportData_ph->{"DioConfig"}{"DioPort"}{$DioSignal_s}}))
                    {
                        my $ShortName_s = $DioChannel_s;
                        my $ShortNameValue_s = $dioReportData_ph->{"DioConfig"}{"DioPort"}{$DioSignal_s}{$DioChannel_s}{content};

                        push(@TableData_a, [$ShortName_s, $ShortNameValue_s]);
                    }
                }
            }
        }

        if($xCpuType_ch{"Family"} eq "MCU_RB_JDP_UC1")
        {

            foreach my $DioSignal_s (keys(%{$dioReportData_ph->{"rba_IoMcuDio_ConfigSet"}{"rba_IoMcuDio_SignalDio"}[0]}))
            {
    #            print Dumper (\$DioSignal_s);

                my $ShortName_s = $DioSignal_s;

                if( ref($dioReportData_ph->{"rba_IoMcuDio_ConfigSet"}{"rba_IoMcuDio_SignalDio"}[0]{$DioSignal_s}) eq "HASH" )
                {
                    my $ShortNameValue_s = $dioReportData_ph->{"rba_IoMcuDio_ConfigSet"}{"rba_IoMcuDio_SignalDio"}[0]{$DioSignal_s}{content};

                    push(@TableData_a, [$ShortName_s, $ShortNameValue_s]);
                }
                elsif ( ref($dioReportData_ph->{"rba_IoMcuDio_ConfigSet"}{"rba_IoMcuDio_SignalDio"}[0]{$DioSignal_s}) eq "ARRAY" )
                {


                    my $ShortNameValue_s = join(", ", map { $_->{content} } @{$dioReportData_ph->{"rba_IoMcuDio_ConfigSet"}{"rba_IoMcuDio_SignalDio"}[0]{$DioSignal_s}});

                    push(@TableData_a, [$ShortName_s, $ShortNameValue_s]);
                }
            }
        }

        $reportString_s .= GenerateASCIITable(\@TableData_a) . "\n";
    }


#    print Dumper (\$errorPinReport_ph);
#    print Dumper (\$intTempMonReport_ph);
#    print Dumper (\$intClockMonReport_ph);
#    print Dumper (\$intVolMonReport_ph);
#    print Dumper (\$postbuildReportData_ph);
#    print Dumper (\$portReportData_ph);
#    print Dumper (\$dioReportData_ph);

    if($reportString_s eq '')
    {
        $reportString_s = "No EMM configuration present!";
    }

    if($xCpuType_ch{"Type"} ne "MCU_RB_ST_UC1_DEV3PLUS_C1")
    {
        conf_process::GenerateFile($path_reports_s . "rba_Emm_Report.txt", $reportString_s);
    }
    else
    {
        $reportString_s = "No EMM configuration present!";
        conf_process::GenerateFile($path_reports_s . "rba_Emm_Report.txt", $reportString_s);
    }





#    print $reportString_s
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateASCIITable: Generates an ASCII matrix of each signal with each Postbuild config
#
# Parameters:
# $_[0]: Reference of table array [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateASCIITable
{
    my $TableData_pa = $_[0];
    my @ColWidthMax_a;
    my @SprintfVarString_s;
    my $SprintfString_s;
    my $SprintfFormatString_s = '';
    my $SprintfLineString_s   = '';
    my $ReturnStr_s           = '';

    # Get max width of all rows and store them seperatly
    foreach my $row_pa (@{$TableData_pa})
    {
        my $ColIdx_s = 0;
        foreach my $cell_s (@{$row_pa})
        {
            # Pre-init possibly undefined value
            $ColWidthMax_a[$ColIdx_s] = 0 if (!defined $ColWidthMax_a[$ColIdx_s]);
            if (length($cell_s) > $ColWidthMax_a[$ColIdx_s])
            {
                $ColWidthMax_a[$ColIdx_s] = length($cell_s);
            }
            $ColIdx_s++;
        }
    }

    # Generate width format string for sprintf
    foreach my $RowWidth (@ColWidthMax_a)
    {
        $SprintfFormatString_s .= "|%-${RowWidth}s";
        $SprintfLineString_s   .= "+%-${RowWidth}s";
    }
    # Add newline to both srings
    $SprintfFormatString_s .= "|\\n";
    $SprintfLineString_s   .= "+\\n";

    # Generate the whole ASCII table
    foreach my $row_pa (@{$TableData_pa})
    {
        # Create data part for sprintf
        foreach my $row_s (@{$row_pa})
        {
            push(@SprintfVarString_s, "\"$row_s\"");
        }

        # Genertate line delimiter
        $SprintfString_s = "sprintf(\"$SprintfLineString_s\", " . join(",", map {"\"-\" x $_"} @ColWidthMax_a) . ")";
        $ReturnStr_s .= eval $SprintfString_s;

        # Generate data line
        $SprintfString_s = "sprintf(\"$SprintfFormatString_s\", " . join(",", @SprintfVarString_s) . ")";
        $ReturnStr_s .= eval $SprintfString_s;

        # Delete array for next loop run
        @SprintfVarString_s = ();
    }

    # Genertate last line delimiter
    $SprintfString_s = "sprintf(\"$SprintfLineString_s\", " . join(",", map {"\"-\" x $_"} @ColWidthMax_a) . ")";

    $ReturnStr_s .= eval $SprintfString_s;
}

#----------------------------------------------------------------------------------------------------------------------
# Where: Returns the call stack with linenumber and subroutine name
#
# Parameters: None
#----------------------------------------------------------------------------------------------------------------------
sub Where()
{
    my $i      = 0;
    my $line_s = 0;

    my $package_s;
    my $filename_s;
    my $subroutine_s;

    my @result_a = ();

    do
    {
        my $LastLine_s = $line_s;

        ($package_s, $filename_s, $line_s, $subroutine_s) = caller($i);

        push(@result_a, "$subroutine_s (Line: $LastLine_s)") if ($i != 0);

        $i++;
    }while($filename_s !~ m/conf_process/i);

    return "In " . join(" called by ", @result_a);
}

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    # ToDo since BCT dos not print the path to file where the error occured it might be usefull to have the full path available here
    #use File::Basename;
    # return name of component file
    #return basename(__FILE__)
    return __FILE__;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}

#<RBHead>
#***********************************************************************************************************************
# $History$
#***********************************************************************************************************************
#</RBHead>
