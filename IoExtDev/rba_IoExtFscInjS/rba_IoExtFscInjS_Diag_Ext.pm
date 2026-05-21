#! /usr/bin/perl -w
####################################################################################################
#   __   __   ___  ___
#  /_ / /  / /__  /    /__ /
# /__/ /__/ __ / /__  /   /
#
# ROBERT BOSCH GMBH
# STUTTGART
#
# Alle Rechte vorbehalten - All rights reserved
####################################################################################################

package rba_IoExtFscInjS_Diag;

use conf_process;
use strict;
use warnings;

####################################################################################################
# DIAG Submodule
####################################################################################################

# Correction values for EOC calculation (microcode)
use constant SCHSLS_HSONMIN_OFS => 5;
use constant SCHSLS_CURRISETIMMAX_OFS => 0;
use constant SCBAT1_ACTTIMMAX_OFS => 0;
use constant SCBAT2_BREAKTIME_OFS => 12;
use constant SCBAT2_ACTTIMMAX_OFS => 1;
use constant SCGND1_ACTTIMMIN_OFS => 3;
use constant SCGND1_ACTTIMMAX_OFS => 2;
use constant SCGND2_MEASTIMMAX_OFS => 3;

# Correction values for reference timing values in C-code
use constant SCBAT1_CURRISETIMMAX_SCLS_OFS => -1;
use constant SCBAT1_CURRISETIMMIN_SCHS_OFS => -1;
use constant SCBAT1_CURRISETIMMAX_SCHS_OFS => -1;
use constant SCBAT2_CURRISETIMMIN_SCHS_OFS => 1;
use constant SCGND1_TIMMIN_SCLS_OFS => 0;
use constant SCGND2_TIMMAX_SCHS_OFS => 2;

# Test actuation gain, which must always be the most precise gain!
use constant SCBAT_GAIN => "gain19.25";
use constant SCHSLS_GAIN => "gain19.25";

####################################################################################################
#
# GenerateDiagConf
#
# Handles the configuration for FscInjS diagnosis:
# Configuration hash -> auto_conf.c/h, microcode macros/variants, register values
#
# \param   $_[0]    Pointer to configuration hash of <FSCINJS_DIAG>
# \param   $_[1]    Pointer to bank array
# \param   $_[2]    Pointer to array of injector configurations
# \param   $_[3]    Resistance of the LS shunt
# \param   $_[4]    Name of component in CamelCase
# \param   $_[5]    Pointer to hash of FscSrv push data
# \param   $_[6]    Pointer to variant hash
# \param   $_[7]    Pointer to C-macros for diagnosis
# \param   $_[8]    Pointer to write PDPSTM value to the scope of main perl script
# \param   $_[9]    Pointer to microcode configuration string for diagnosis

# \return   -
# \retval   -
#
####################################################################################################
  # rba_IoExtFscInjS_Diag::GenerateDiagConf
  # (
    # $inp_ph,                                                    # IN  (ref)
    # $cfg_ph->{CFG_BANK},                                        # IN  (ref)
    # $cfg_ph->{CFG_INJECTOR},                                    # IN  (ref)
    # $cfg_ph->{LOC_PARA_IN}{"CurrCompResistance"}{INTVAL},       # IN  (ref)
    # $cfg_ph->{COMP_CC},                                         # IN  (ref)
    # $cfg_ph->{PUSH_SRV},                                        # OUT (ref)
    # $cfg_ph->{CFG_FNCVAR},                                      # OUT (ref)
    # $out_ph->{C_DEFINES}{INJS_DIAG_CONF_DEFINES},               # OUT (ref)
    # \$cfg_ph->{LOC_PARA_IN}{"PDPSTM"},                          # OUT (ref)
    # \$out_ph->{UCODE_GEN}{INJS_UCODE_DIAG},                     # OUT (ref)
  # );

sub GenerateDiagConf
{
    # This hash (ref) holds input data + output data + states of the conf parser
    my $diag_ph = {};

    $diag_ph->{DIAG_NODE}               = $_[0];    # hashref
    $diag_ph->{DIAG_BANK}               = $_[1];    # arrayref
    $diag_ph->{DIAG_INJECTORS}          = $_[2];    # arrayref
    $diag_ph->{DIAG_RSHUNT}             = $_[3];    # scalar (string)
    $diag_ph->{DIAG_COMP_CC}            = $_[4];    # scalar (string)
    $diag_ph->{DIAG_PUSH_SRV}           = $_[5];    # hashref
    $diag_ph->{DIAG_VARFUNC}            = $_[6];    # hashref
    $diag_ph->{DIAG_C_HEADER_DEFINES}   = $_[7];    # hashref
    my $paraPDPSTM_ph                   = $_[8];    # hashref
    my $diagUCode_ps                    = $_[9];    # scalarref (string)
    $$diagUCode_ps                      = "";       # init with empty string

    # init temp output data
    $diag_ph->{DIAG_UCODE_OUT}          = {};       # Configuration of microcode for all used sequencers:
                                                    # $hash{devchseq/All}{macroname} = macrovalue
    $diag_ph->{DIAG_HS_VDS_DEFAULT}     = [];       # Default value of HS-Vds threshold for each bank

    # init temp data for conf parser
    $diag_ph->{DIAG_PARSER_PTR}         =           # Points to the configuration data of respective tags:
        [$diag_ph->{DIAG_NODE}{rba_IoExtFscInjS_Diag}];
    $diag_ph->{DIAG_PARSER_TAGNAME}     = [""];     # Contains the names of the configuration tags for diagnosis
    $diag_ph->{DIAG_PARSER_LEVEL}       = 0;        # Nesting level of the current configuration tag
    $diag_ph->{DIAG_PARSER_CURTAGNAME}  = "";       # Name of current configuration tag
    $diag_ph->{DIAG_PARSER_KEYEDGROUP}  = {};       # Elements of current keyed group

    # read the data from config set without parser, since it is above root-node rba_IoExtFscInjS_Diag
    my $diaSetSel_s = $diag_ph->{DIAG_NODE}{rba_IoExtFscInjS_Sel}{rba_IoExtFscInjS_SelDiag}{content};
    my $tacSetSel_s = $diag_ph->{DIAG_NODE}{rba_IoExtFscInjS_Sel}{rba_IoExtFscInjS_SelTac}{content};

    # Walk through FSCDIAG configuration

    ################################################################
    # Functions for selecting a required or optional (keyed) group #
    ################################################################
    # ReqGroup(x)          adds _x to the tag name and proceeds with this required GROUP
    # SetGroup(x)          adds _x to the tag name and proceeds with this optional GROUP if available
    # ReqKeyedGroup(x,y)   adds _x to the tag name and proceeds with this required KEYED_GROUP
    #                      adds _y to the tag name to get the key name
    # SetKeyedGroupElem(x) proceeds with the keyed group element named x


    ##################################################################################
    # Functions for reading and converting required or optional configuration values #
    ##################################################################################
    # ReqContent(x)         adds _x to the tag name and gets the required configuration string
    # GetContent(x)         adds _x to the tag name and gets the optional configuration string if available
    # ReqBoolValue(x)       adds _x to the tag name and gets the required boolean configuration value
    # GetBoolValue(x,d)     adds _x to the tag name and gets the optional boolean configuration value;
    #                       uses the default value d if not configured
    # ReqDecValue(x,y,z)    adds _x to the tag name, gets the required decimal configuration value
    #                       and limits it to [y,z]
    # GetDecValue(x,y,z,d)  adds _x to the tag name, gets the optional decimal configuration value
    #                       and limits it to [y,z]; uses the default value d if not configured
    # ReqTickValue(x,y,z)   adds _x to the tag name, converts the required timing value to ticks
    #                       and limits it to [y,z]
    # GetTickValue(x,y,z,d) adds _x to the tag name, converts the optional timing value to ticks
    #                       and limits it to [y,z]; uses the default value d if not configured
    # ReqDACValue(x,y,z)    adds _x to the tag name, converts the required current to a DAC value
    #                       and limits it to [y,z]
    # GetDACValue(x,y,z)    adds _x to the tag name, converts the optional current to a DAC value
    #                       and limits it to [y,z]; uses the default value d if not configured


    ########################################################
    # Functions for the output of the configuration macros #
    ########################################################
    # SetConf(x,y,z)     generates a C-macro or a 8- or 16-bit assembler macro (depending on z)
    #                    with the suffix _x and the given value y
    # SetVoltLevels(x)   generates the assembler macros for the feedback thresholds for
    #                    autodiagnosis (AUTO), prediagnosis (PRED) or bias diagnosis (DIAG)
    # SetVoltLevel       generates the assembler macro for a specific feedback threshold
    #


    # Parser is initialised at rba_IoExtFscInjS_Diag

    # Update periods of diagnostic status for OK- and fault case
    SetConf($diag_ph,"UPDPEROK",
            ReqDecValue($diag_ph,"rba_IoExtFscInjS_DiagUpdPerOk",  0, 65535),
            "C");
    SetConf($diag_ph,"UPDPERFLT",
            ReqDecValue($diag_ph,"rba_IoExtFscInjS_DiagUpdPerFlt", 0, 65535),
            "C");

    # Set test actuation gain
    SetConf($diag_ph,"SCBAT_GAIN",  SCBAT_GAIN,  "M");
    SetConf($diag_ph,"SCHSLS_GAIN", SCHSLS_GAIN, "M");

    ####################################
    # Get selected diagnostic data set #
    ####################################

    # The braces { ... } below are not necessary.. the intent is to show the grouping and to increase readability
    ReqKeyedGroup($diag_ph,"rba_IoExtFscInjS_DiagSet", "__KEY");
    {
        # Step into keyed group element of selected diagnostic data set
        rba_IoExtFscInjS_EcucProc::Exit('# Selected diagnostic data set "'.$diaSetSel_s."\" doesn't exist!\n")
            if not SetKeyedGroupElem($diag_ph,$diaSetSel_s);
        {
            # Autodiagnosis
            ###############
            ReqGroup($diag_ph,"Ad");
            {
              # Configuration of voltage feedbacks (thresholds, error table, filter settings)
              # for autodiagnosis for all FETs
              ReqKeyedGroup($diag_ph,"Fdbk", "__KEY");
              {
                  SetVoltLevels($diag_ph,"AUTO");
                  $diag_ph->{DIAG_PARSER_LEVEL}--;
              }
              $diag_ph->{DIAG_PARSER_LEVEL}--;
            }

            # Prediagnosis
            ##############
            ReqGroup($diag_ph,"Pd");
            {
              # Generate variant for prediagnosis (default: 1 = ENABLE)
              $diag_ph->{DIAG_VARFUNC}->{"FSCINJS_FNCVAR_PREDIAG"} =
                  GetBoolValue($diag_ph,"Enable", 1) eq 0  ? "DISABLE" : "ENABLE";

              # Minimum times for release of prediagnosis
              # Minimum time since last actuation
              my $mintimAct_s = ReqTickValue($diag_ph,"MintimAct",  0, 65535);
              SetConf($diag_ph,"PDPSTM", $mintimAct_s, "M16");
              # Increased EOC value if there was a CVO measurement =
              # minimum time since bias on + minimum time since last actuation
              my $mintimBias_s = ReqTickValue($diag_ph,"MintimBias", 0, 65535);
              SetConf($diag_ph,"PDMEAS", $mintimAct_s + $mintimBias_s, "M16");

              # Store in parameter hash for comparison with prerun length
              my $pdMinTimAct_s = ReqContent($diag_ph,"MintimAct");
              $paraPDPSTM_ph->{"SETVAL"} = $pdMinTimAct_s;

              # Voltage feedback thresholds for prediagnosis for all FETs
              ReqKeyedGroup($diag_ph,"Fdbk", "__KEY");
              {
                  SetVoltLevels($diag_ph,"PRED");
                  $diag_ph->{DIAG_PARSER_LEVEL}--;
              }
              $diag_ph->{DIAG_PARSER_LEVEL}--;
            }
            $diag_ph->{DIAG_PARSER_LEVEL}--;
        }
        $diag_ph->{DIAG_PARSER_LEVEL}--;
    }

    ########################################
    # Get selected test actuation data set #
    ########################################

    ReqKeyedGroup($diag_ph,"rba_IoExtFscInjS_TacSet", "__KEY");
    {
        # Step into keyed group element of selected test actuation data set
        rba_IoExtFscInjS_EcucProc::Exit('# Selected test actuation data set "'.$tacSetSel_s."\" doesn't exist!\n")
            if not SetKeyedGroupElem($diag_ph,$tacSetSel_s);
        {
            # Voltage feedback thresholds for bias diagnosis before test actuation for all FETs (optional)
            # First check, if group exists
            if (SetGroup($diag_ph,"Fdbk"))
            {
              # Group exists -> Leave group again and do a ReqKeyedGroup
              $diag_ph->{DIAG_PARSER_LEVEL}--;
              ReqKeyedGroup($diag_ph,"Fdbk", "__KEY");
              SetVoltLevels($diag_ph,"DIAG");
              $diag_ph->{DIAG_PARSER_LEVEL}--;
            }
        }

        # Short circuit to ground configuration
        #######################################
        ReqGroup($diag_ph,"SCGnd1");
        {
            # Corrected EOC value for minimum actuation time SCGND1
            SetConf($diag_ph,"SCGND1_ACTTIMMIN",
                    ReqTickValue($diag_ph,"ActTimMin", 0, 255) - SCGND1_ACTTIMMIN_OFS,
                    "M");
            # Corrected EOC value for maximum actuation time SCGND1
            SetConf($diag_ph,"SCGND1_ACTTIMMAX",
                    ReqTickValue($diag_ph,"ActTimMax", 0, 65535) - SCGND1_ACTTIMMAX_OFS,
                    "M16");

            # Get voltage threshold for HS-Vds (default = 500 mV)
            my $valueVds_s = GetContent($diag_ph,"ThresVdsHS");
            $valueVds_s = 500 if not defined $valueVds_s;

            # Get voltage threshold for HS-Vds with diode (default = 2000 mV)
            my $valueVdsD_s = GetContent($diag_ph,"ThresVdsHSD");
            $valueVdsD_s = 2000 if not defined $valueVdsD_s;

            # Set voltage thresholds for HS-Vds for all banks
            foreach my $idxBank_s (0..(@{$diag_ph->{DIAG_BANK}}-1))
            {
                if ($diag_ph->{DIAG_BANK}[$idxBank_s]{"BSTYPE"} eq "LS")
                {
                    # 3 cylinder 3 bank 1 asic project: uses LS predriver to drive BS FET
                    # Compared to other banks, there is an additional diode between UBatt and HS FET
                    # This diode adds a voltage drop, which is relevant for test actuations
                    # As we have to be downward compatible with older versions, we decided
                    # - not to make the TAC config FET / Bank / Injector dependend (microcode size & time constraints)
                    # - to add new parameter ThresVdsHSD which is used for this special bank
                    SetVoltLevel($diag_ph,"SCGND1", "HS", "VDS",  $idxBank_s, $valueVdsD_s);
                }
                else
                {
                    SetVoltLevel($diag_ph,"SCGND1", "HS", "VDS",  $idxBank_s, $valueVds_s);
                }
            }

            # Get voltage threshold for LS-Vds (default = 3500 mV)
            $valueVds_s = GetContent($diag_ph,"ThresVdsLS");
            $valueVds_s = 3500 if not defined $valueVds_s;

            # Set voltage thresholds for LS-Vds for all injectors
            my $idxFet = 0;
            SetVoltLevel($diag_ph,"SCGND1", "LS", "VDS", $idxFet++, $valueVds_s) foreach (@{$diag_ph->{DIAG_INJECTORS}});

            # Corrected reference value for minimum current rise time LS
            SetConf($diag_ph,"SCGND1_TIMMIN_SCLS",
                    ReqTickValue($diag_ph,"RiseTimMinLS", 0, 65535) - SCGND1_TIMMIN_SCLS_OFS,
                    "C");
            $diag_ph->{DIAG_PARSER_LEVEL}--;
        }

        # SCGnd2 test is optional
        if(SetGroup($diag_ph,"SCGnd2"))
        {
            # Corrected EOC value for maximum SCGND2 measurement time
            SetConf($diag_ph,"SCGND2_MEASTIMMAX",
                    ReqTickValue($diag_ph,"MeasTimMax", 0, 255) - SCGND2_MEASTIMMAX_OFS,
                    "M");

            # Get voltage threshold for HS-Vsrc (default = 500 mV)
            my $valueVds_s = GetContent($diag_ph,"ThresVsrcHS");
            $valueVds_s = 500 if not defined $valueVds_s;

            # Set voltage thresholds for HS-Vsrc for all banks
            SetVoltLevel($diag_ph,"SCGND2", "HS", "VSRC",  $_, $valueVds_s) foreach (0..(@{$diag_ph->{DIAG_BANK}}-1));

            # Corrected reference value for maximum HS-Vsrc decay time (default: maximum measurement time)
            SetConf($diag_ph,"SCGND2_TIMMAX_SCHS",
                    GetTickValue($diag_ph,"DecayTimMaxHS", 0, 255, ReqTickValue($diag_ph,"MeasTimMax", 0, 255))
                        - SCGND2_TIMMAX_SCHS_OFS,
                    "C");
            $diag_ph->{DIAG_PARSER_LEVEL}--;
        }
        else
        {
            # SCGND2 is not configured

            # Disable check in C-code by setting reference value to 0
            SetConf($diag_ph,"SCGND2_TIMMAX_SCHS", 0, "C");
            # Disable variant for SCGND2 in microcode
            $diag_ph->{DIAG_VARFUNC}->{"FSCINJS_FNCVAR_SCGND2"} = "DISABLE";
        }

        # Short circuit to battery configuration
        ########################################
        ReqGroup($diag_ph,"SCBat1");
        {
            # Corrected EOC value for maximum SCBAT1 measurement time
            SetConf($diag_ph,"SCBAT1_ACTTIMMAX",
                    ReqTickValue($diag_ph,"ActTimMax", 0, 65535) - SCBAT1_ACTTIMMAX_OFS,
                    "M16");
            # DAC value for SCGND1 current threshold
            SetConf($diag_ph,"SCBAT1_DAC",
                    ReqDACValue($diag_ph,"ThresCurr", 0, 255),
                    "M");
            # Corrected reference value for maximum current rise time SCBAT-LS detection
            SetConf($diag_ph,"SCBAT1_CURRISETIMMAX_SCLS",
                    ReqTickValue($diag_ph,"CurRiseTimMaxLS", 0, 65535) - SCBAT1_CURRISETIMMAX_SCLS_OFS,
                    "C");
            # Corrected reference value for minimum current rise time SCBAT-HS detection
            # (default: maximum current rise time SCBAT-LS detection)
            SetConf($diag_ph,"SCBAT1_CURRISETIMMIN_SCHS",
                    GetTickValue($diag_ph,"CurRiseTimMinHS", 0, 65535, ReqTickValue($diag_ph,"CurRiseTimMaxLS", 0, 65535))
                        - SCBAT1_CURRISETIMMIN_SCHS_OFS,
                    "C");
            # Corrected reference value for maximum current rise time SCBAT-HS detection
            # (default: maximum SCBAT1 measurement time)
            SetConf($diag_ph,"SCBAT1_CURRISETIMMAX_SCHS",
                    GetTickValue($diag_ph,"CurRiseTimMaxHS", 0, 65535, ReqTickValue($diag_ph,"ActTimMax", 0, 65535))
                        - SCBAT1_CURRISETIMMAX_SCHS_OFS,
                    "C");

            $diag_ph->{DIAG_PARSER_LEVEL}--;
        }

        # SCBat2 is optional
        if(SetGroup($diag_ph,"SCBat2"))
        {
            # Corrected EOC value for break time between SCBAT1 and SCBAT2 test
            SetConf($diag_ph,"SCBAT2_BREAKTIME",
                    ReqTickValue($diag_ph,"BrkTim", 0, 255) - SCBAT2_BREAKTIME_OFS,
                    "M");
            # Corrected EOC value for maximum SCBAT2 measurement time
            SetConf($diag_ph,"SCBAT2_ACTTIMMAX",
                    ReqTickValue($diag_ph,"ActTimMax", 0, 65535) - SCBAT2_ACTTIMMAX_OFS,
                    "M16");
            # DAC value for SCGND2 current threshold
            SetConf($diag_ph,"SCBAT2_DAC",
                    ReqDACValue($diag_ph,"ThresCurr", 0, 255),
                    "M");
            # Corrected reference value for minimum current rise time SCBAT-HS detection
            SetConf($diag_ph,"SCBAT2_CURRISETIMMIN_SCHS",
                    ReqTickValue($diag_ph,"CurRiseTimMinHS", 0, 65535) - SCBAT2_CURRISETIMMIN_SCHS_OFS,
                    "C");

            $diag_ph->{DIAG_PARSER_LEVEL}--;
        }
        else
        {
            # SCBAT2 is not configured
            # Disable check in C-code by setting reference value to 0
            SetConf($diag_ph,"SCBAT2_CURRISETIMMIN_SCHS", 0, "C");

            # Disable variant for SCBAT2 in microcode
            $diag_ph->{DIAG_VARFUNC}->{"FSCINJS_FNCVAR_SCBAT2"} = "DISABLE";
        }

        # Short circuit HS-LS configuration
        ###################################
        ReqGroup($diag_ph,"SCHSLS");
        {
            # Corrected EOC value for minimum actuation time SCHSLS
            SetConf($diag_ph,"SCHSLS_HSONMIN",
                    ReqTickValue($diag_ph,"ActTimMin", 0, 255) - SCHSLS_HSONMIN_OFS,
                    "M");

            # Get HS-Vds voltage threshold
            my $valueVds_s = GetContent($diag_ph,"ThresVdsHS");
            foreach my $idxBank_s (0..(@{$diag_ph->{DIAG_BANK}}-1))
            {
              # Use configured value if available
              if (defined $valueVds_s)
              {
                  SetVoltLevel($diag_ph,"SCHSLS", "HS", "VDS",  $idxBank_s, $valueVds_s);
              }
              # else take the default value which is the auto diagnose setting of the bank
              elsif (defined $diag_ph->{DIAG_HS_VDS_DEFAULT}[$idxBank_s])
              {
                  SetVoltLevel($diag_ph,"SCHSLS", "HS", "VDS",  $idxBank_s, $diag_ph->{DIAG_HS_VDS_DEFAULT}[$idxBank_s]);
              }
              else
              {
                  rba_IoExtFscInjS_EcucProc::Exit("# There is no VDS threshold for SCHSLS test actuation!\n");
              }
            }

            # DAC value for SCHSLS current threshold
            SetConf($diag_ph,"SCHSLS_DAC",
                    ReqDACValue($diag_ph,"ThresCurr", 0, 255),
                    "M");

            # Corrected EOC value for maximum current rise time SCHSLS
            SetConf($diag_ph,"SCHSLS_ACTTIMMAX",
                    ReqTickValue($diag_ph,"CurRiseTimMax", 0, 255) - SCHSLS_CURRISETIMMAX_OFS,
                    "M");

            $diag_ph->{DIAG_PARSER_LEVEL}--;
        }
    }

#=======================================================================================================================

    #######################################################################
    # Check that all used predrivers were configured by ProcessDiagConfig #
    #######################################################################

    # Check HS- and BS-FET of each bank
    foreach my $ph (@{$diag_ph->{DIAG_BANK}})
    {
        CheckDiagConfig($diag_ph,"HS", $ph);
        CheckDiagConfig($diag_ph,"BS", $ph);
    }
    # Check LS-FET of each injector
    foreach my $ph (@{$diag_ph->{DIAG_INJECTORS}})
    {
        CheckDiagConfig($diag_ph,"LS", $ph);
    }

    ########################################
    # Generate configuration for microcode #
    ########################################

    $$diagUCode_ps .= "\n\n".
        "*---------------------------------------------------------------------------------------------------\n".
        "* FscDiag configuration\n".
        "*---------------------------------------------------------------------------------------------------\n\n";

    # Write configuration for all sequencers
    foreach my $devChSeq_s (sort(keys(%{$diag_ph->{DIAG_UCODE_OUT}})))
    {
        # Consider sequencer specific variants
        $$diagUCode_ps .= "#variant begin FSCINJS_ABSVAR_$devChSeq_s\n" if $devChSeq_s ne "All";

        # Generate macros
        foreach my $Conf (sort(keys(%{$diag_ph->{DIAG_UCODE_OUT}{$devChSeq_s}})))
        {
            $$diagUCode_ps .= sprintf("#define %-50s%8s;\n", $Conf, $diag_ph->{DIAG_UCODE_OUT}{$devChSeq_s}{$Conf});
        }

        $$diagUCode_ps .= "#variant end   FSCINJS_ABSVAR_$devChSeq_s\n" if $devChSeq_s ne "All";
    }

    # Check if all voltage threshold for bias dignosis before test actuation match with the
    # the values configured for pre-diagnosis
    foreach my $devChSeq_s (keys %{$diag_ph->{DIAG_PUSH_SRV}{Seq_KG}})
    {
        my $name_ph = $diag_ph->{DIAG_PUSH_SRV}{Seq_KG}{$devChSeq_s}{Code_KG}{LEADIN}{CodeDefine_KG};
        foreach my $name_s (keys %{$name_ph})
        {
            if($name_s =~ /^VTHRS_PRED_(.*)$/)
            {
                my $dname_s = "VTHRS_DIAG_".$1;
                if(exists $name_ph->{$dname_s})
                {
                    if($name_ph->{$dname_s}{CodeDefineValue} ne $name_ph->{$name_s}{CodeDefineValue})
                    {
                        rba_IoExtFscInjS_EcucProc::Exit(
                            "# Voltage thresholds for pre-diagnosis and bias diagnosis before test actuation must be equal:\n".
                            "# ".$name_s. " is configured to ".$name_ph->{$name_s}{CodeDefineValue}.", whereas\n".
                            "# ".$dname_s." is configured to ".$name_ph->{$dname_s}{CodeDefineValue}." !\n");
                    }
                }
            }
        }
    }
}

####################################################################################################
#
# ConfTagMissing
#
# Generates an error message for the currently processed configuration tag and exits the perl script
#
# \param   $_[0]    Pointer to central config structure
#
# \return   Does not return
# \retval   -
#
####################################################################################################
sub ConfTagMissing
{
    my $diag_ph = $_[0];
    rba_IoExtFscInjS_EcucProc::Exit("# Configuration tag \"$diag_ph->{DIAG_PARSER_CURTAGNAME}\" required but not existing!\n")
}

####################################################################################################
#
# ReqKeyedGroup
#
# Sets the given keyed group and reads the name of its keys. The perl script is left with an error
# message if the requested group does not exist.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix to generate the tag for the requested group
# \param   $_[2]    Suffix to generate the tag for the key name of the requested group
#
# \return   -
# \retval   -
#
####################################################################################################
sub ReqKeyedGroup
{
    my $diag_ph = $_[0];
    my $groupTag_s = $_[1]; # Suffic of group tag
    my $keyTag_s = $_[2];   # Suffix of key tag
    my $keyName_s;          # Name of key
    my $confPointer_pa;     # Pointer to array of group elements

    # Initialize hash of key names
    $diag_ph->{DIAG_PARSER_KEYEDGROUP} = {};

    # Step into requested group
    ReqGroup($diag_ph,$groupTag_s);

    # Get pointer to array of group elements
    $confPointer_pa = $diag_ph->{DIAG_PARSER_PTR}[$diag_ph->{DIAG_PARSER_LEVEL}];

    # Use the same tag name for the array (needed to generate the names of the subordinate tags)
    $diag_ph->{DIAG_PARSER_TAGNAME}[$diag_ph->{DIAG_PARSER_LEVEL}+1] =
        $diag_ph->{DIAG_PARSER_TAGNAME}[$diag_ph->{DIAG_PARSER_LEVEL}];
    # Go to array of group elements
    $diag_ph->{DIAG_PARSER_LEVEL}++;

    # Loop through all elements of the keyed group
    foreach (@$confPointer_pa)
    {
        # Point to current element
        $diag_ph->{DIAG_PARSER_PTR}[$diag_ph->{DIAG_PARSER_LEVEL}] = $_;
        # Get key name of current element
        $keyName_s = GetContent($diag_ph,$keyTag_s);
        # Save key name in hash
        $diag_ph->{DIAG_PARSER_KEYEDGROUP}{$keyName_s} = $_ if defined $keyName_s;
    }

    # Return to group hash
    $diag_ph->{DIAG_PARSER_LEVEL}--;
}

####################################################################################################
#
# SetKeyedGroupElem
#
# Steps into requested element of keyed group
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Name of keyed group
#
# \return  bool
# \retval  1: Success / 0: Requested element does not exist
#
####################################################################################################
sub SetKeyedGroupElem
{
    my $diag_ph = $_[0];
    my $keyGroupElem_s = $_[1];     # Name of keyed group

    # Return 0 if element does not exist
    return 0 if not exists $diag_ph->{DIAG_PARSER_KEYEDGROUP}{$keyGroupElem_s};

    # Step into requested element (tag name has already been set in ReqKeyedGroup)
    $diag_ph->{DIAG_PARSER_LEVEL}++;
    $diag_ph->{DIAG_PARSER_PTR}[$diag_ph->{DIAG_PARSER_LEVEL}] = $diag_ph->{DIAG_PARSER_KEYEDGROUP}{$keyGroupElem_s};

    return 1;
}

####################################################################################################
#
# ReqGroup
#
# Steps into the given group. The perl script is left with an error message if the requested group
# does not exist.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix to generate the tag for the requested group
#
# \return  -
# \retval  -
#
####################################################################################################
sub ReqGroup
{
    my $diag_ph = $_[0];
    ConfTagMissing($diag_ph,) if not SetGroup($diag_ph,$_[1]);
}

####################################################################################################
#
# SetGroup
#
# Steps into the given group
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix to generate the tag for the requested group
#
# \return  bool
# \retval  1: Success / 0: Requested group does not exist
#
####################################################################################################
sub SetGroup
{
    my $diag_ph = $_[0];
    my $groupTag_s = $_[1];     # Suffic of group tag

    # Get pointer to current tag
    my $confPointer_ph = $diag_ph->{DIAG_PARSER_PTR}[$diag_ph->{DIAG_PARSER_LEVEL}];
    # Generate tag name of given group
    $diag_ph->{DIAG_PARSER_CURTAGNAME} = $diag_ph->{DIAG_PARSER_TAGNAME}[$diag_ph->{DIAG_PARSER_LEVEL}].$groupTag_s;
    # Return 0 if group does not exist
    return 0 if not exists $confPointer_ph->{$diag_ph->{DIAG_PARSER_CURTAGNAME}};

    # Step into given group
    $diag_ph->{DIAG_PARSER_LEVEL}++;
    $diag_ph->{DIAG_PARSER_PTR}[$diag_ph->{DIAG_PARSER_LEVEL}] = $confPointer_ph->{$diag_ph->{DIAG_PARSER_CURTAGNAME}};
    $diag_ph->{DIAG_PARSER_TAGNAME}[$diag_ph->{DIAG_PARSER_LEVEL}] = $diag_ph->{DIAG_PARSER_CURTAGNAME};

    return 1;
}

####################################################################################################
#
# ReqTickValue
#
# Reads the configured value of the given tag and converts it from ns to ticks. The return value
# is limited to the given values. The perl script is left with an error message if the requested
# configuration tag does not exist.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix to generate the name for the requested configuration tag
# \param   $_[2]    Lower limit for the converted value
# \param   $_[3]    Upper limit for the converted value
#
# \return  Integer
# \retval  Configured time in ticks
#
####################################################################################################
sub ReqTickValue
{
    my $diag_ph = $_[0];
    my $value_s = GetTickValue($diag_ph,$_[1], $_[2], $_[3]);
    ConfTagMissing($diag_ph,) if not defined $value_s;
    return $value_s;
}

####################################################################################################
#
# GetTickValue
#
# Reads the configured value of the given tag and converts it from ns to ticks. The return value
# is limited to the given values. If the configuration tag does not exist the default value is
# returned instead.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix to generate the tag for the requested configuration tag
# \param   $_[2]    Lower limit for the converted value
# \param   $_[3]    Upper limit for the converted value
# \param   $_[4]    Default value in ticks
#
# \return  Integer
# \retval  Configured time in ticks
#
####################################################################################################
sub GetTickValue
{
    my $diag_ph = $_[0];
    my $value_s = GetContent($diag_ph,$_[1]);    # Get content of requested tag
    my $minVal_s = $_[2];               # Lower limit
    my $maxVal_s = $_[3];               # Upper limit
    my $defVal_s = $_[4];               # Default value

    if(defined $value_s)
    {
        # Exit if the configuration value is not a decimal number
        rba_IoExtFscInjS_EcucProc::Exit("# \"$diag_ph->{DIAG_PARSER_CURTAGNAME}\" is expected to contain a decimal value!\n")
            if not $value_s =~ /^-?\d+$/;

        # Convert from ns to ticks
        $value_s = rba_IoExtFscSrv_Library::us2TimerTicks($value_s / 1000);

        # Exit if the converted value is out of range
        rba_IoExtFscInjS_EcucProc::Exit("# \"$diag_ph->{DIAG_PARSER_CURTAGNAME}\" is out of range:\n".
                           "# Resulting tick value $value_s doesn't lie within [$minVal_s, $maxVal_s]!\n")
            if not ($value_s >= $minVal_s and $value_s <= $maxVal_s);
    }
    else
    {
        # Return default value if tag does not exist
        $value_s = $defVal_s;
    }
    return $value_s;
}

####################################################################################################
#
# ReqDACValue
#
# Reads the configured value of the given tag and converts it from Ampere to a DAC value.
# The return value is limited to the given values. The perl script is left with an error message
# if the requested configuration tag does not exist.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix to generate the name for the requested configuration tag
# \param   $_[2]    Lower limit for the converted value
# \param   $_[3]    Upper limit for the converted value
#
# \return  Integer
# \retval  DAC value for the configured current
#
####################################################################################################
sub ReqDACValue
{
    my $diag_ph = $_[0];
    my $value_s = GetDACValue($diag_ph,$_[1], $_[2], $_[3]);
    ConfTagMissing($diag_ph,) if not defined $value_s;
    return $value_s;
}

####################################################################################################
#
# GetDACValue
#
# Reads the configured value of the given tag and converts it from Ampere to a DAC value.
# The return value is limited to the given values. If the configuration tag does not exist the
# default value is returned instead.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix to generate the name for the requested configuration tag
# \param   $_[2]    Lower limit for the converted value
# \param   $_[3]    Upper limit for the converted value
# \param   $_[4]    Default DAC value
#
# \return  Integer
# \retval  DAC value for the configured current
#
####################################################################################################
sub GetDACValue
{
    my $diag_ph = $_[0];
    my $value_s = GetContent($diag_ph,$_[1]);    # Get content of requested tag
    my $minVal_s = $_[2];               # Lower limit
    my $maxVal_s = $_[3];               # Upper limit
    my $defVal_s = $_[4];               # Default value

    if(defined $value_s)
    {
        # Exit if the configuration value is not a decimal number
        rba_IoExtFscInjS_EcucProc::Exit("# \"$diag_ph->{DIAG_PARSER_CURTAGNAME}\" is expected to contain a decimal value!\n")
            if not $value_s =~ /^-?\d+$/;

        # Convert from Ampere to DAC value. The maximum gain of 19.25 is used for the calculation
        $value_s = rba_IoExtFscSrv_Library::Ampere2Dac8Val($value_s / 1000, $diag_ph->{DIAG_RSHUNT}, 19.25);

        # Exit if the converted value is out of range
        rba_IoExtFscInjS_EcucProc::Exit("# \"$diag_ph->{DIAG_PARSER_CURTAGNAME}\" is out of range:\n".
                           "# Resulting DAC value $value_s doesn't lie within [$minVal_s, $maxVal_s]!\n")
            if not ($value_s >= $minVal_s and $value_s <= $maxVal_s);
    }
    else
    {
        # Return default value if tag does not exist
        $value_s = $defVal_s;
    }
    return $value_s;
}

####################################################################################################
#
# ReqBoolValue
#
# Reads the configured boolean value of the given tag. The perl script is left with an error message
# if the requested configuration tag does not exist.
#
# \param   $_[1]    Pointer to central config structure
# \param   $_[0]    Suffix to generate the name for the requested configuration tag
#
# \return  Bool
# \retval  Configured value
#
####################################################################################################
sub ReqBoolValue
{
    my $diag_ph = $_[0];
    my $value_s = GetBoolValue($diag_ph,$_[1]);
    ConfTagMissing($diag_ph,) if not defined $value_s;
    return $value_s;
}

####################################################################################################
#
# GetBoolValue
#
# Reads the configured boolean value of the given tag. If the configuration tag does not exist the
# default value is returned instead.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix to generate the name for the requested configuration tag
# \param   $_[2]    Default value
#
# \return  Bool
# \retval  Configured value
#
####################################################################################################
sub GetBoolValue
{
    my $diag_ph = $_[0];
    my $value_s = GetContent($diag_ph,$_[1]);    # Get content of requested tag
    my $defVal_s = $_[2];               # Default value

    if(defined $value_s)
    {
        # In AUTOSAR a boolean can be 0 or 1 or true or false! Handle this here.
        $value_s = 0 if $value_s =~ /^false$/i; # not case sensitive
        $value_s = 1 if $value_s =~ /^true$/i;  # not case sensitive

        # Exit if the configuration value is not a boolean value
        rba_IoExtFscInjS_EcucProc::Exit("# \"$diag_ph->{DIAG_PARSER_CURTAGNAME}\" is expected to contain a boolean value!\n")
            if not ($value_s eq "0" | $value_s eq "1"); # $value_s could be a non decimal string, use eq to compare
    }
    else
    {
        $value_s = $defVal_s;
    }
    return $value_s;
}

####################################################################################################
#
# ReqDecValue
#
# Reads the configured decimal value of the given tag. The return value is limited to the given
# values. The perl script is left with an error message if the requested configuration tag does
# not exist.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix to generate the name for the requested configuration tag
# \param   $_[2]    Lower limit for the decimal value
# \param   $_[3]    Upper limit for the decimal value
#
# \return  Integer
# \retval  Configured value
#
####################################################################################################
sub ReqDecValue
{
    my $diag_ph = $_[0];
    my $value_s = GetDecValue($diag_ph,$_[1], $_[2], $_[3]);
    ConfTagMissing($diag_ph,) if not defined $value_s;
    return $value_s;
}

####################################################################################################
#
# GetDecValue
#
# Reads the configured decimal value of the given tag. The return value is limited to the given
# values. If the configuration tag does not exist the default value is returned instead.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix to generate the name for the requested configuration tag
# \param   $_[2]    Lower limit for the decimal value
# \param   $_[3]    Upper limit for the decimal value
# \param   $_[4]    Default value
#
# \return  Integer
# \retval  Configured value
#
####################################################################################################
sub GetDecValue
{
    my $diag_ph = $_[0];
    my $value_s = GetContent($diag_ph,$_[1]);    # Get content of requested tag
    my $minVal_s = $_[2];               # Lower limit
    my $maxVal_s = $_[3];               # Upper limit
    my $defVal_s = $_[4];               # Default value

    if(defined $value_s)
    {
        # Exit if the configuration value is not a decimal number
        rba_IoExtFscInjS_EcucProc::Exit("# \"$diag_ph->{DIAG_PARSER_CURTAGNAME}\" is expected to contain a decimal value!\n")
            if not $value_s =~ /^-?\d+$/;

        # Exit if the converted value is out of range
        rba_IoExtFscInjS_EcucProc::Exit("# \"$diag_ph->{DIAG_PARSER_CURTAGNAME}\" is out of range:\n".
                           "# $value_s doesn't lie within [$minVal_s, $maxVal_s]!\n")
            if not ($value_s >= $minVal_s and $value_s <= $maxVal_s);
    }
    else
    {
        # Return default value if tag does not exist
        $value_s = $defVal_s;
    }
    return $value_s;
}

####################################################################################################
#
# ReqContent
#
# Returns the content of the given tag. The perl script is left with an error message if the
# requested configuration tag does not exist.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix to generate the name for the requested configuration tag
#
# \return  String
# \retval  Content of configuration tag
#
####################################################################################################
sub ReqContent
{
    my $diag_ph = $_[0];
    my $content_s =  GetContent($diag_ph,$_[1]);
    ConfTagMissing($diag_ph,) if not defined $content_s;
    return $content_s;
}

####################################################################################################
#
# GetContent
#
# Returns the content of the given tag. The perl script is left with an error message if the
# configuration tag does not have a content.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix to generate the name for the requested configuration tag
#
# \return  Scalar
# \retval  Content of configuration tag
#
####################################################################################################
sub GetContent
{
    my $diag_ph = $_[0];
    my $tagName_s = $_[1];

    # Pointer to current configuration group
    my $confPointer_ph = $diag_ph->{DIAG_PARSER_PTR}[$diag_ph->{DIAG_PARSER_LEVEL}];
    my $content_s;

    # Generate name of the configuration tag
    $diag_ph->{DIAG_PARSER_CURTAGNAME} = $diag_ph->{DIAG_PARSER_TAGNAME}[$diag_ph->{DIAG_PARSER_LEVEL}].$tagName_s;

    # Return undef if configuration tag does not exist
    return undef if not exists $confPointer_ph->{$diag_ph->{DIAG_PARSER_CURTAGNAME}};

    # Exit if there is no content
    rba_IoExtFscInjS_EcucProc::Exit("# \"$diag_ph->{DIAG_PARSER_CURTAGNAME}\" is expected to have a content!\n")
        if not exists $confPointer_ph->{$diag_ph->{DIAG_PARSER_CURTAGNAME}}{content};

    # Read content
    $content_s = $confPointer_ph->{$diag_ph->{DIAG_PARSER_CURTAGNAME}}{content};
    # Remove leading and trailing white spaces
    $content_s =~ s/^\s*(.*?)\s*$/$1/;

    return $content_s;
}

####################################################################################################
#
# SetConf
#
# Store name and value of the given configuration constant for microcode or C-code.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Suffix of the name of the macro
# \param   $_[2]    Constant value
# \param   $_[3]    Type of constant:
#                   C:   Macro for C-code
#                   M:   8-Bit macro for microcode
#                   M16: 16-bit macro for microcode
# \param   $_[4]    Restriction to a certain DevChSeq for a microcode macro
#
# \return  -
# \retval  -
#
####################################################################################################
sub SetConf
{
    my $diag_ph = $_[0];
    my $suffix_s = $_[1];       # Suffix of the name of the macro
    my $value_s = $_[2];        # Constant value
    my $constType_s = $_[3];    # Type of macro definition
    my $devChSeq_s = $_[4];     # Device, channel and sequencer the configuration shall be set for

    # Limit negative values to 0
    $value_s = 0 if $value_s =~ /^-\d+$/;

    if($constType_s =~ /M/)
    {
        # Microcode macro

        # Add suffix to macro name
        my $name_s = "FSCINJS_CONST_DIAG_".$suffix_s;

        # If no restriction is given the macro is valid for all sequencers
        $devChSeq_s = "All" if not defined $devChSeq_s;

        # In case of a 16-bit macro additionally generate macros for low- and high-byte
        if($constType_s eq "M16")
        {
            # Limit value to 16-bit
            $value_s = 65535 if $value_s > 65535;

            $diag_ph->{DIAG_UCODE_OUT}{$devChSeq_s}{$name_s."_LO"} = $value_s & 0xFF;
            $diag_ph->{DIAG_UCODE_OUT}{$devChSeq_s}{$name_s."_HI"} = $value_s >> 8;
        }
        else
        {
            # Limit value to 8-bit
            $value_s = 255 if $value_s =~ /^\d+$/ and $value_s > 255;
        }

        # Store macro in hash
        $diag_ph->{DIAG_UCODE_OUT}{$devChSeq_s}{$name_s} = $value_s;
    }
    if($constType_s =~ /C/)
    {
        # C-macro

        # Add suffix to macro name and store it in hash
        $diag_ph->{DIAG_C_HEADER_DEFINES}{uc($diag_ph->{DIAG_COMP_CC})."_DIAG_".$suffix_s} = $value_s;
    }
}

####################################################################################################
#
# SetVoltLevels
#
# Configuration of voltages thresholds for autodiagnosis, prediagnosis and bias diagnosis before
# test actuation. In case of autodiagnosis also get the configuration for error tables and filter
# settings.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    AUTO: autodiagnosis
#                   PRED: prediagnosis
#                   DIAG: test actuation
#
# \return  -
# \retval  -
#
####################################################################################################
sub SetVoltLevels
{
    my $diag_ph = $_[0];
    my $fetType_s;          # Type of FET (BS/HS/LS)
    my $idxBank_s;          # Bank index of BS/HS FET
    my $idxSig_s;           # Signal index of LS FET
    my $fetName_s;          # Name of FET
    my $confName_s = $_[1]; # Name of configuration group

    # Loop through all configured FETs
    foreach my $fet_s (sort(keys(%{$diag_ph->{DIAG_PARSER_KEYEDGROUP}})))
    {
        # Get type of FET (BS/HS/LS) and name/number of specific FET (if provided)
        #   "BS", "BSBank0", "BSBank1", "BSBank2", "BSBank3"
        #   "HS", "HSBank0", "HSBank1", "HSBank2", "HSBank3"
        #   "LS", "LSInj0", "LSInj1", "LSInj2", "LSInj3", "LSInj4", "LSInj5", "LSInj6", "LSInj7"
        ($fetType_s, $fetName_s, $idxBank_s) = $fet_s =~ /^([HB]S)(Bank([0-3]))?$/;
        ($fetType_s, $fetName_s, $idxSig_s)  = $fet_s =~ /^(LS)(Inj([0-7]))?$/ if not defined $fetType_s;

        # Exit if FET is unknown
        rba_IoExtFscInjS_EcucProc::Exit("# Unknown FET \"$fet_s\"!\n") if not defined $fetType_s;

        # Set the keyed group of the current FET
        if(SetKeyedGroupElem($diag_ph,$fet_s))
        {
            my $idxStart_s = 0; # Start index for looping through all FETs of same type
            my $idxEnd_s;       # End index for looping through all FETs of same type

            if($fetType_s eq "LS")
            {
                # Get index of last injector of the bank for global LS FET configuration
                $idxEnd_s = (@{$diag_ph->{DIAG_INJECTORS}}) - 1;
            }
            else
            {
                # Get highest bank index for global HS/BS configuration
                $idxEnd_s = (@{$diag_ph->{DIAG_BANK}}) - 1;
            }

            # If this is a specific LS FET, only consider this FET in the loop
            if(defined $idxSig_s)
            {
                # Exit if configured FET does not exist in selected configuration set
                rba_IoExtFscInjS_EcucProc::Exit("# Unknown Signal Inj\"$idxSig_s\"!\n") if ($idxSig_s > $idxEnd_s);

                $idxStart_s = $idxEnd_s = $idxSig_s; # just one injector
            }
            # If this is a specific HS/BS FET, only consider this FET in the loop
            elsif(defined $idxBank_s)
            {
                # Exit if configured FET does not exist in selected configuration set
                rba_IoExtFscInjS_EcucProc::Exit("# Unknown Bank Bank\"$idxBank_s\"!\n") if ($idxBank_s > $idxEnd_s);

                $idxStart_s = $idxEnd_s = $idxBank_s; # just one bank
            }

            # Get configured VDS and VSRC voltage thresholds
            my $valueVds_s = GetContent($diag_ph,"ThresVds");
            my $valueVsrc_s = GetContent($diag_ph,"ThresVsrc");

            # Loop through all FETs of same type or handle specific FET
            for(my $ct = $idxStart_s; $ct <= $idxEnd_s; $ct++)
            {
                # Save default value for HS-Vds threshold (= configured AD-value)
                $diag_ph->{DIAG_HS_VDS_DEFAULT}[$ct] = $valueVds_s if $confName_s eq "AUTO" and $fetType_s eq "HS";
                # Set configured voltage levels
                SetVoltLevel($diag_ph,$confName_s, $fetType_s, "VDS",  $ct, $valueVds_s);
                SetVoltLevel($diag_ph,$confName_s, $fetType_s, "VSRC", $ct, $valueVsrc_s);

                # Get configuration for diagnosis registers (error tables / filter settings)
                ProcessDiagConfig($diag_ph,$confName_s, $fetType_s, $ct);
            }

            $diag_ph->{DIAG_PARSER_LEVEL}--;
        }
    }
}

####################################################################################################
#
# SetVoltLevel
#
# Store configuration of given voltage threshold.
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Name of configuation value (e.g. AUTO, PRED, DIAG, SCGND1, ...)
# \param   $_[2]    Type of FET (BS/HS/LS)
# \param   $_[3]    Type of voltage threshold (VDS/VSRC)
# \param   $_[4]    Index of FET
# \param   $_[5]    Level of voltage threshold (1..12)
#
# \return  -
# \retval  -
#
####################################################################################################
sub SetVoltLevel
{
    my $diag_ph = $_[0];
    my $confName_s = $_[1];     # Name of configuration
    my $fetType_s = $_[2];      # Type of FET
    my $comparator_s = $_[3];   # Type of voltage threshold
    my $idxFet_s = $_[4];       # Index of FET
    my $value_s = $_[5];        # Level of voltage threshold
    my $ph;                     # Pointer to configuration hash of FET
    my $sigName_s;              # Signal name (in case of LS FET)

    if(defined $value_s)
    {
        if($fetType_s eq "LS")
        {
            # LS FET => Get pointer to configuration of given injector
            $ph = @{$diag_ph->{DIAG_INJECTORS}}[$idxFet_s];
            # Generate name of signal Sig0 ... Sig7
            $sigName_s = "Sig".$ph->{SIGNAL};
        }
        else
        {
            # BS/HS FET => Get pointer to configuration of given bank
            $ph = @{$diag_ph->{DIAG_BANK}}[$idxFet_s];
            # No signal name for BS/HS FETs
            $sigName_s = "";
        }

        # Push volt level to Srv
        # Value: 0,100,200,300,400,500,1000,1500,2000,2500,3000,3500 [mV] depending on device type
        # Name:  VTHRS_[AUTO/PRED/DIAG/...]_SEQ[x][BS/HS/SIG[y]LS]_[VDS/VSRC]
        my $name_s = "VTHRS_".uc($confName_s)."_SEQ".$ph->{SEQ}.uc($sigName_s.$fetType_s."_".$comparator_s);
        my $devchseq_s = $ph->{DEVCHSEQ};
        my $define_ph = $diag_ph->{DIAG_PUSH_SRV}{Seq_KG}{$devchseq_s}{Code_KG}{LEADIN}{CodeDefine_KG}{$name_s} //= {}; # only if not defined..
        $define_ph->{CodeDefineAction} = "threshold_v_gen";
        $define_ph->{CodeDefineValue} = $value_s;
    }
}

#=======================================================================================================================

###################################
# Handling of diagnosis registers #
###################################

####################################################################################################
#
# ProcessDiagConfig
#
# Process configuration values for diagnosis registers
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Type of config "AUTO", "PRED", "DIAG"
# \param   $_[2]    Type of FET (BS/HS/LS)
# \param   $_[3]    Index of FET
#
# \return  -
# \retval  -
#
####################################################################################################
sub ProcessDiagConfig
{
    my $diag_ph = $_[0];
    my $confName_s = $_[1]; # "AUTO", "PRED", "DIAG"
    my $fetType_s = $_[2];  # Type of FET
    my $idxFet_s = $_[3];   # Index of FET
    my $ph;                 # Pointer to configuration hash of FET

    # Get pointer to configuration hash dependent on type of FET
    if($fetType_s eq "LS")
    {
        $ph = @{$diag_ph->{DIAG_INJECTORS}}[$idxFet_s];
    }
    else
    {
        $ph = @{$diag_ph->{DIAG_BANK}}[$idxFet_s];
    }

    # Get DEVCHSEQ string for push data
    my $devchseq_s = $ph->{DEVCHSEQ};

    # $fetType_s = BS, LS, HS, $ph->{$fetType_s} = LSx or HSx
    # -> $fetType might be BS, but $ph->{"BS"} might be LSx, in this case lsx register has to be configured
    # Generate name of FET: HSx/LSx
    my $fetName_s = $ph->{$fetType_s};

    my $driver_ph = $diag_ph->{DIAG_PUSH_SRV}{Seq_KG}{$devchseq_s}{Driver_KG}{$fetName_s} //= {}; # only if not defined..

    if ( $confName_s eq "AUTO" )
    {
      # Check AD disable window is limited to supported values, $dsblWinTicks_s not used
      my $dsblWinTicks_s = GetTickValue($diag_ph,"DsblWin",   4, 131);

      # Get the original value for generating push data
      my $dsblWin_s = GetContent($diag_ph,"DsblWin");
      if ( defined $dsblWin_s )
      {
        # Save LS DisableWindow in injector array, BS/HS DisableWindow in bank array
        # Used as FscDcdc push data
        $ph->{DSBLWINLS} = $dsblWin_s if($fetType_s eq "LS");
        $ph->{DSBLWINBS} = $dsblWin_s if($fetType_s eq "BS");
        $ph->{DSBLWINHS} = $dsblWin_s if($fetType_s eq "HS");

        $driver_ph->{DriverDiagDsblWin} = $dsblWin_s;
      }

      # Check feedback signal filter length is limited to supported values
      my $filterLen_s = GetTickValue($diag_ph,"FilterLen", 1,  64);
      # Get the original value for generating push data
      $filterLen_s = GetContent($diag_ph,"FilterLen");
      $driver_ph->{DriverDiagFilterLength} = $filterLen_s if defined $filterLen_s;

      # Get feedback signal filter type (will be checked by FscSrv)
      my $filterType_s = GetContent($diag_ph,"FilterTyp");
      $driver_ph->{DriverDiagFilterType} = $filterType_s if defined $filterType_s;

      # Generate VDS/VSRC auto diagnosis error table for this predriver
      # e.g. DriverDiagSetAdFdbkVdsErrtabOnAT
      foreach my $bit_s ("OnAT", "OnBT", "OffAT", "OffBT")
      {
        my $valVds_s = ReqBoolValue($diag_ph,"VdsErrtab".$bit_s);
        my $valVsrc_s = GetBoolValue($diag_ph,"VsrcErrtab".$bit_s);
        $driver_ph->{"DriverDiagSetAdFdbkVdsErrtab".$bit_s} = $valVds_s;
        $driver_ph->{"DriverDiagSetAdFdbkVsrcErrtab".$bit_s} = $valVsrc_s if ( defined $valVsrc_s);
      }
    }

    # Init values for thresholds pushed to SRV; needed to set the feedback sense register
    # Either 2500 mV or PRED level has to be used as the default value; see R-ID-G1-INJS-1005
    # If there is no PRED level (e.g. for HS) we use 2500 mV, but only for those FETs which are actually used
    my $valueVds_s = ReqContent($diag_ph,"ThresVds");
    if ( ( $confName_s eq "PRED" || not defined $driver_ph->{DriverThresholdVds} ) )
    {
      $valueVds_s = 2500 if ($confName_s ne "PRED");
      $driver_ph->{DriverThresholdVds} = $valueVds_s;
    }
    if($fetType_s ne "LS")
    {
      my $valueVsrc_s = ReqContent($diag_ph,"ThresVsrc");
      if ( ( $confName_s eq "PRED" || not defined $driver_ph->{DriverThresholdVsrc} ) )
      {
        $valueVsrc_s = 2500 if ($confName_s ne "PRED");
        $driver_ph->{DriverThresholdVsrc} = $valueVsrc_s;
      }
    }
}

####################################################################################################
#
# CheckDiagConfig
#
# Check that given predriver (BS/HS/LS) was configured by ProcessDiagConfig
#
# \param   $_[0]    Pointer to central config structure
# \param   $_[1]    Type of FET (BS/HS/LS)
# \param   $_[2]    Pointer to configuration hash of FET
#
# \return  -
# \retval  -
#
####################################################################################################
sub CheckDiagConfig
{
    my $diag_ph = $_[0];
    my $fetType_s = $_[1];  # Type of FET
    my $ph = $_[2];         # Pointer to configuration hash of FET

    # $fetType_s = BS, LS, HS, $ph->{$fetType_s} = LSx or HSx
    # -> $FetType might be BS, but $ph->{"BS"} might be LSx, in this case lsx register has to be configured
    # Generate name of FET: HSx/LSx
    my $fetName_s = $ph->{$fetType_s};

    # Get DEVCHSEQ string for accessing push data
    my $devchseq_s = $ph->{DEVCHSEQ};

    my $driver_ph = $diag_ph->{DIAG_PUSH_SRV}{Seq_KG}{$devchseq_s}{Driver_KG}{$fetName_s} //= {}; # only if not defined..

    # Check if mandatory configurations exist
    rba_IoExtFscInjS_EcucProc::Exit("# Configuration of disable window for ".$fetName_s." is missing!\n")
        if not exists $driver_ph->{DriverDiagDsblWin};

    rba_IoExtFscInjS_EcucProc::Exit("# Configuration of filter length for ".$fetName_s." is missing!\n")
        if not exists $driver_ph->{DriverDiagFilterLength};

    rba_IoExtFscInjS_EcucProc::Exit("# Configuration of filter type for ".$fetName_s." is missing!\n")
        if not exists $driver_ph->{DriverDiagFilterType};
}

####################################################################################################
# anonymous function
####################################################################################################
return 1;
