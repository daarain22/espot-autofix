#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************

package Port_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dump qw(dump);                    # Generation of test-pattern
$Data::Dump::Sortkeys = 1;
use Compress::Zlib;                         # Compression of test-pattern
use Data::Dumper;
$Data::Dumper::Indent = 3;
$Data::Dumper::Sortkeys = 1;

my $PORT_DEBUG_PRINT_LEVEL = 0;             # Debug information level:
                                            #   0: no printouts
                                            #   1: manual printouts activated
                                            #   2: some printouts activated (Default for DebugPrint w/o level)
                                            #   3..: more printouts activated

my $PORT_DEBUG_FILE_LEVEL = 3;              # Debug Dump File information level:
                                            #   0: No dump file
                                            #   1: manual printouts activated
                                            #   2: some printouts activated (Default for DebugPrint w/o level)
                                            #   3..: more printouts activated

my $PORT_DEBUG_TIMES = 5;                   # Multiple Debug Output:
                                            #   0: No boundary, print all instances of each information
                                            #   1..: Printout limited to X times

my $path_log_s;                             # Path to log folder
my $path_report_s;                          # Path to report folder
my $path_dump_s;                            # Path to dump folder
my $reportFileName_s = "Port_Report.txt";   # Name of Report file
my $debugLogFileName_s = "Port_Log.txt";    # Name of Debug Log file
my $FILEOUT;                                # Log file handle

our %debugPrint_info =                      # Debugging presets:
(                                           #   "debug info" => ( L => <debug level>, T => <#printouts> )
    #"HwConnector naming convention:" => {L => 3},
);
my $debug_s;

our @problem_a;


#----------------------------------------------------------------------------------------------------------------------
# Sort function, sorting by HwConnector (Port & Pin) and ShortName
#----------------------------------------------------------------------------------------------------------------------
sub SortByPortPin
{
    return ($a->{'PortPinHwConnector'} cmp $b->{'PortPinHwConnector'}) ||
           ($a->{'PortPinShortName'} cmp $b->{'PortPinShortName'});
};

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
    my $path_scripts_s  = $_[2];
    my $path_logs_s     = $_[1][5]; # [5]: Log files  [6]: Report files  [7]: Dump files
    my $path_reports_s  = $_[1][6];
    my $path_dumps_s    = $_[1][7];

    my ($signal_Pa, $signal_ignore_Pa);     # List of used and ignored signals
    my ($intSig_Pa, $intSig_ignore_Pa);     # List of used and ignored port internal signals (e.g. for multiplexer & pre-ini)
    my $regTable_Pa;                        # Pointer to Register value table
    my $machineSubType_Ps;                  # Machine Subtype string
    my $machineReg_Ph;                      # Machine Register value hash
    my $machineDesc_Ph;                     # Machine Description hash
    my $machineBaseAddress_Ph;              # Machine Port Base Address hash
    my $machineExtIntReq_Ph;                # Machine External Interrupt Request Connection hash
    my @portPinData_a;                      # Table storing PortPin data needed for runtime API's
    my $pinUsage_Ph;                        # Hash of used Signals per Pin resource
    my $bootCtrlForward_Ph;                 # BootCtrl Forward hash

    $path_log_s = $path_logs_s;
    $path_report_s = $path_reports_s;
    $path_dump_s = $path_dumps_s;
    conf_process::Log("Start " . WhoAmI() . " script");

    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("BEGIN at", $debug_s, "L2 T0");

    #-------------------------------------------------------------------------------------------------------------------
    # Get the ECUC values for this module

    my $ecucValues_Ph = conf_process::Pop("Port");

    #-------------------------------------------------------------------------------------------------------------------
    # Enable the below lines to be able to debug customer script problems on your own development PC
    # HowTo:
    # - Enable the conf_process::GenerateFile line in the customer team software build
    # - Copy Port_PerlHashData.pl form log folder to your PC's log folder
    # - Run BCT with the machine type of the customer on your PC
    # - Enable only the read in lines
    # - Run partial BCT with only Setup, Port_Generate and Teardown
    # - Now the customer team problem should occure on your PC
    if(0)
    {
        print("Save Perl hash to " . $path_logs_s . "Port_PerlHashData.pl\n");
        conf_process::GenerateFile($path_logs_s . "Port_PerlHashData.pl", Data::Dumper->Dump([$ecucValues_Ph], [qw($ecucValues_Ph)]));
    }


    if(0)
    {
        print("Retrieve Perl hash from " . $path_logs_s . "Port_PerlHashData.pl\n");
        print("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        print("!! ATTENTION !!! replacing \$ecucValues_Ph with Port_PerlHashData.pl       !!\n");
        print("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        #my $dump = conf_process::GetFileContent('Port', 'B:\workspace\Mx18_Make\Port_PerlHashData.pl');

        my $dump = conf_process::GetFileContent('Port', $path_logs_s . 'Port_PerlHashData.pl');
        eval $dump;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # Get machine specific information

    ($machineSubType_Ps, $machineReg_Ph, $machineDesc_Ph, $machineBaseAddress_Ph, $machineExtIntReq_Ph) = Initialize(\$path_scripts_s);

    # Process Port configuration if available
    my $pbDataSetInfo_Ph;
    if(defined $ecucValues_Ph)
    {
        # Extract the ECUC values from the General container
        my $generalConfig_Ph = GetGeneral($ecucValues_Ph);

        #-------------------------------------------------------------------------------------------------------------------
        # Extract the ECUC values from the Port containers

            ($signal_Pa,
             $signal_ignore_Pa,
             $intSig_Pa,
             $intSig_ignore_Pa,
             $pbDataSetInfo_Ph) = GetConfig($ecucValues_Ph);

        #-------------------------------------------------------------------------------------------------------------------
        # Validate the Port configuration

        Validate($machineSubType_Ps,
                 $signal_Pa,
                 $signal_ignore_Pa,
                 $intSig_Pa,
                 $intSig_ignore_Pa,
                 $pbDataSetInfo_Ph,
                 $machineDesc_Ph,
                 $machineBaseAddress_Ph,
                 $machineExtIntReq_Ph,
                 \@portPinData_a);

        #-------------------------------------------------------------------------------------------------------------------
        # Generate PortPinId

        (my $genH_PinDefine_Ps,
         my $maxPortPinId_Ps) = GeneratePortPinId($signal_Pa,
                                                  $pbDataSetInfo_Ph);

        #-------------------------------------------------------------------------------------------------------------------
        # Calculate Port SFR register settings

        # Call to device specific SFR value calculation function
        ($regTable_Pa,
         $pinUsage_Ph,
         $bootCtrlForward_Ph) = Calculate($machineSubType_Ps,
                                          $signal_Pa,
                                          $intSig_Pa,
                                          $pbDataSetInfo_Ph,
                                          $machineReg_Ph,
                                          $machineBaseAddress_Ph,
                                          $machineExtIntReq_Ph,
                                          \@portPinData_a);

        #-------------------------------------------------------------------------------------------------------------------
        # Generate parts for auto generated H & C files

        (my $genC_PbConfigSet_Ps,
         my $genH_PbConfigSet_Ps,
         my $genC_PbNumPorts_Ps,
         my $genC_PbMaxPortPinId_Ps,
         my $genC_PbRegInitCfg_Ps,
         my $genC_FeatureCode_Ps,
         my $genH_FeatureCode_Ps,
         my $genC_PbPortPinCfg_Ps,
         my $genC_PortAddress_Ps,
         my $genH_PortAddress_Ps,
         my $portAddress_Ph,
         my $genC_DirChg_Ps,
         my $genH_DirChg_Ps) = GenerateConfigData($signal_Pa,
                                                  $signal_ignore_Pa,
                                                  $intSig_Pa,
                                                  $intSig_ignore_Pa,
                                                  $pbDataSetInfo_Ph,
                                                  $maxPortPinId_Ps,
                                                  $machineSubType_Ps,
                                                  $machineReg_Ph,
                                                  $machineDesc_Ph,
                                                  $regTable_Pa,
                                                  $machineBaseAddress_Ph,
                                                  \@portPinData_a,
                                                  $pinUsage_Ph);

        #-------------------------------------------------------------------------------------------------------------------
        # Generate Test pattern

        my $genH_TestPattern_Ph = GenerateTestPattern($generalConfig_Ph,
                                                      $signal_Pa,
                                                      $pbDataSetInfo_Ph);

        #-------------------------------------------------------------------------------------------------------------------
        # Invoke the actual generator methods

        GenerateCfgH(\$path_scripts_s,
                     \$path_headers_s,
                     $generalConfig_Ph,
                     $genH_PinDefine_Ps,
                     $genH_PortAddress_Ps,
                     $genH_FeatureCode_Ps,
                     $genH_PbConfigSet_Ps,
                     $genH_TestPattern_Ph,
                     $genH_DirChg_Ps);

        GenerateCfgC(\$path_scripts_s,
                     \$path_csources_s,
                     $genC_PortAddress_Ps,
                     $genC_PbNumPorts_Ps,
                     $genC_PbMaxPortPinId_Ps,
                     $genC_PbPortPinCfg_Ps,
                     $genC_PbRegInitCfg_Ps,
                     $genC_FeatureCode_Ps,
                     $genC_PbConfigSet_Ps,
                     $genC_DirChg_Ps);

        #-------------------------------------------------------------------------------------------------------------------
        # Push BootCtrlForward information triples (address, mask, value) to BootCtrl

        ForwardBootCtrl($bootCtrlForward_Ph,
                        $machineSubType_Ps,
                        $portAddress_Ph,
                        $machineReg_Ph,
                        $machineBaseAddress_Ph,
                        $pbDataSetInfo_Ph);

        conf_process::Log("File generation finished.");
    }
    else
    {
        # ToDo: Es sollten leere auto c und h config dateien erstellt werden !!!
        print("No Port configuration present. Exiting.\n");
        conf_process::Log("No Port configuration present. Exiting.");
    }

    #-------------------------------------------------------------------------------------------------------------------
    # Notify user of found problems
    my ($summary_Ps, $exit_Ps) = ProblemNotify($signal_Pa, $signal_ignore_Pa, $pbDataSetInfo_Ph);

    #-------------------------------------------------------------------------------------------------------------------
    # Generate Report

    GenerateReport($summary_Ps, $signal_Pa, $signal_ignore_Pa, $intSig_Pa, $intSig_ignore_Pa, $pbDataSetInfo_Ph, $machineDesc_Ph, $pinUsage_Ph);

    #-------------------------------------------------------------------------------------------------------------------
    # Generate Log Output

    DebugPrint("\$pbDataSetInfo_Ph =", $pbDataSetInfo_Ph, "L3");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$pbDataSetInfo_Ph ^^^ at", $debug_s, "L3");

    DebugPrint("\$signal_Pa", $signal_Pa, "L3");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$signal_Pa ^^^ at", $debug_s, "L3");

    DebugPrint("\$intSig_Pa", $intSig_Pa, "L3");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$intSig_Pa ^^^ at", $debug_s, "L3");

    DebugPrint("---", "\n", "L2 T0");

    # Debug output of Port hash
    DebugPrint("Backlog:", "\n", "L4 T0");

    DebugPrint("\$bootCtrlForward_Ph =", $bootCtrlForward_Ph, "L4");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$bootCtrlForward_Ph ^^^ at", $debug_s, "L4");

    DebugPrint("\$ecucValues_Ph", $ecucValues_Ph, "L4");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$ecucValues_Ph ^^^ at", $debug_s, "L4");

    # Reminder for usage of Port internal debug settings
    if ($PORT_DEBUG_PRINT_LEVEL > 0)
    {
        print <<"CONTENT";


                     \\|||/
                     (o o)
+---------------oooO--(_)--------------------------------------------+
|                                                                    |
| PAY ATTENTION - PORT INTERNAL DEBUG SWITCHES ARE STILL ACTIVATED!  |
|                                                                    |
+--------------------------Ooo---------------------------------------+
                    |__|__|
                     || ||
                    ooO Ooo
CONTENT
    }

    close $FILEOUT if (defined $FILEOUT);
    conf_process::Exit($$exit_Ps) if (defined $$exit_Ps);
}

#---------------------------------------------------------------------------------------------------
#
# ProblemNotify
#
#---------------------------------------------------------------------------------------------------
## @fn void ProblemNotify($signal_Pa, $signal_ignore_Pa, $pbDataSetInfo_Ph)
# Notify user of found errors and warnings
#
# @param [IN] Reference to Signal array
sub ProblemNotify
{
    my $signal_Pa = shift;                  # Signal array
    my $signal_ignore_Pa = shift;           # Ignored signal array
    my $pbDataSetInfo_Ph = shift;           # PostBuild Data Set hash

    my $exit_s;
    my $summary_s = "";
    my $num_info_s = 0;
    my $num_warn_s = 0;
    my $num_error_s = 0;

    my %num_info_h;
    my %num_warn_h;
    my %num_error_h;

    foreach my $pb_idx (keys %$pbDataSetInfo_Ph)
    {
        $num_info_h{$pb_idx} = 0;
        $num_warn_h{$pb_idx} = 0;
        $num_error_h{$pb_idx} = 0;
    }

    if (scalar(@problem_a) > 0)
    {
        my %sig_problem_h;
        my %sig_info_h;
        my %sig_ignore_h;
        my $warn30_s = 0;                           # Counter for warning suppression
        my $warn31_s = 0;                           # Counter for warning suppression

        # Print list of problems
        foreach my $problem_Ph (sort { $a->{'PortPinHwConnector'} cmp $b->{'PortPinHwConnector'} ||
                                       $a->{'PbCfgIdx'} cmp $b->{'PbCfgIdx'} ||
                                       $a->{'Level'} cmp $b->{'Level'} } @problem_a)
        {
            my $problem_s = $problem_Ph->{'Message'};
            # Suppress warnings #W30 and #W31
            if ($problem_Ph->{'Level'} =~ /WARN Port #W30/)
            {
                if ($warn30_s < 1)
                {
                    print($problem_s . "\n\n");
                }
                elsif ($warn30_s == 1)
                {
                    print("# WARN Port #W30 - more warnings exist --> see Port_Report.txt!\n\n\n");
                }
                # Port_EcucProc::DebugPrint("\n$problem_s", "", "L3 T0");
                $warn30_s++;
            }
            elsif ($problem_Ph->{'Level'} =~ /WARN Port #W31/)
            {
                if ($warn31_s < 1)
                {
                    print($problem_s . "\n\n");
                }
                elsif ($warn31_s == 1)
                {
                    print("# WARN Port #W31 - more warnings exist --> see Port_Report.txt!\n\n\n");
                }
                # Port_EcucProc::DebugPrint("\n$problem_s", "", "L3 T0");
                $warn31_s++;
            }
            elsif ($problem_Ph->{'Level'} =~ /INFO/)
            {
                # Port_EcucProc::DebugPrint("\n$problem_s", "", "L3 T0");
            }
            else
            {
                print($problem_s . "\n\n");
                # Port_EcucProc::DebugPrint("\n$problem_s", "", "L3 T0");
            }

            # Postbuild Container Problem
            if ($problem_Ph->{'PortContainerShortName'} =~ m/^Configuration data set /)
            {
                $num_error_s++;
                next;
            }

            if ($problem_Ph->{'Level'} =~ /ERROR/)
            {
                $num_error_s++;
                $num_error_h{$problem_Ph->{'PbCfgIdx'}}++;
                # Communicate first found Error to Confprocess Exit
                $exit_s = $problem_s if (!defined($exit_s));

                # Update signal ignore hash
                $problem_Ph->{'Level'} =~ m/(#.*)/;
                $signal_ignore_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'}{$1} = 0 if (!defined $signal_ignore_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'}{$1});
                $signal_ignore_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'}{$1}++;
            }
            elsif ($problem_Ph->{'Level'} =~ /WARN/)
            {
                $num_warn_s++;
                $num_warn_h{$problem_Ph->{'PbCfgIdx'}}++;

                # Update signal hash
                $problem_Ph->{'Level'} =~ m/(#.*)/;
                $signal_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'}{$1} = 0 if (!defined $signal_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'}{$1});
                $signal_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'}{$1}++;
            }
            else    # Level = INFO
            {
                $num_info_s++;
                $num_info_h{$problem_Ph->{'PbCfgIdx'}}++;

                # Update signal hash
                $problem_Ph->{'Level'} =~ m/(#.*)/;
                $signal_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'}{$1} = 0 if (!defined $signal_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'}{$1});
                $signal_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'}{$1}++;
            }
        }

        # Generate list of ignored signals
        # Loop over all PB variants with ignored signals
        foreach my $signal_ignore_Ph (@$signal_ignore_Pa)
        {
            foreach my $shortName_s (keys %$signal_ignore_Ph)
            {
                $sig_ignore_h{$signal_ignore_Ph->{$shortName_s}{'PbCfgIdx'}}{$shortName_s} = 1;
            }
        }

        # Add problem level information & Mark ignored signals
        foreach my $problem_Ph (sort { $a->{'PortPinHwConnector'} cmp $b->{'PortPinHwConnector'} ||
                                       $a->{'PbCfgIdx'} cmp $b->{'PbCfgIdx'} ||
                                       $a->{'Level'} cmp $b->{'Level'} } @problem_a)
        {
            my $value_s;
            my $problems_Ph;
            my $allProblems_s = "";
            my $allInfos_s = "";

            # Add problem level information
            if (exists $sig_ignore_h{$problem_Ph->{'PbCfgIdx'}}{$problem_Ph->{'PortPinShortName'}})
            {
                if (defined $signal_ignore_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'})
                {
                    $problems_Ph = $signal_ignore_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'};
                }
            }
            elsif (defined $signal_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'})
            {
                $problems_Ph = $signal_Pa->[$problem_Ph->{'PbCfgIdx'}]{$problem_Ph->{'PortPinShortName'}}{'PortPinProblems'};
            }
            if (defined $problems_Ph)
            {
                my @problemList_a = ();
                my @infoList_a = ();
                foreach my $problem_s (sort keys %$problems_Ph)
                {
                    if ($problem_s =~ /#I/)
                    {
                        push(@infoList_a, $problem_s);
                    }
                    else
                    {
                        push(@problemList_a, $problem_s);
                    }
                }
                if (scalar(@infoList_a) > 0)
                {
                    $allInfos_s = "   (" . join(", ", @infoList_a) . ")";
                }
                if (scalar(@problemList_a) > 0)
                {
                    $allProblems_s = "   (" . join(", ", @problemList_a) . ")";
                }
            }

            if ($problem_Ph->{'Level'} =~ /INFO/)
            {
                $value_s = "  [Info]    ";
                $value_s .= sprintf("$pbDataSetInfo_Ph->{$problem_Ph->{'PbCfgIdx'}} -> $problem_Ph->{'PortContainerShortName'}" .
                                    " -> %-10s   %-38s %s", $problem_Ph->{'PortPinHwConnector'}, "\"$problem_Ph->{'PortPinShortName'}\"", $allInfos_s);
                $sig_info_h{$problem_Ph->{'PbCfgIdx'}}{$problem_Ph->{'PortPinShortName'}} = $value_s;
            }
            else
            {
                # Mark ignored signals
                if (exists $sig_ignore_h{$problem_Ph->{'PbCfgIdx'}}{$problem_Ph->{'PortPinShortName'}})
                {
                    $value_s = "  [IGNORED] ";
                }
                else
                {
                    $value_s = "  [Warning] ";
                }
                $value_s .= sprintf("$pbDataSetInfo_Ph->{$problem_Ph->{'PbCfgIdx'}} -> $problem_Ph->{'PortContainerShortName'}" .
                                    " -> %-10s   %-38s %s", $problem_Ph->{'PortPinHwConnector'}, "\"$problem_Ph->{'PortPinShortName'}\"", $allProblems_s);
                $sig_problem_h{$problem_Ph->{'PbCfgIdx'}}{$problem_Ph->{'PortPinShortName'}} = $value_s;
            }
        }

        # Generate list of signals with problems and infos
        my %pbNotify_h;
        foreach my $pb_idx (keys %sig_problem_h, keys %sig_info_h)
        {
            $pbNotify_h{$pb_idx} = 1;
        }
        foreach my $pb_idx (sort keys %pbNotify_h)
        {
            my $sig_configured_num_s = scalar keys %{$signal_Pa->[$pb_idx]};
            my $sig_ignored_num_s = scalar keys %{$signal_ignore_Pa->[$pb_idx]};
            my $num_problem_s = scalar keys %{$sig_problem_h{$pb_idx}};
            my @sig_problem_a = sort values %{$sig_problem_h{$pb_idx}};
            my @sig_info_a = sort values %{$sig_info_h{$pb_idx}};

            $summary_s .= "\n+" . "-" x 119 . "\n" .
                          "| Summary for PostBuild Configuration: $pbDataSetInfo_Ph->{$pb_idx}\n" .
                          "+" . "-" x 119 . "\n\n" .
                          sprintf("Number of signals: %3u          (Configured: %3u / Ignored: %3u)\n", ($sig_configured_num_s + $sig_ignored_num_s), $sig_configured_num_s, $sig_ignored_num_s);
            if ( (exists $num_warn_h{$pb_idx} && $num_warn_h{$pb_idx}) ||
                 (exists $num_error_h{$pb_idx} && $num_error_h{$pb_idx}) )
            {
                $summary_s .= sprintf("\nList of signals with problems:  (Warnings:   %3u / Errors:  %3u)\n", $num_warn_h{$pb_idx}, $num_error_h{$pb_idx}) .
                              join("\n", @sig_problem_a) ."\n";
            }
            if ( (exists $num_info_h{$pb_idx} && $num_info_h{$pb_idx}) )
            {
                $summary_s .= sprintf("\nList of signals with infos:     (Infos:      %3u)\n", $num_info_h{$pb_idx}) .
                              join("\n", @sig_info_a) ."\n";
            }
        }
    }
    # Generate 'warnings and errors summary'
    $summary_s .= "\n+" . "-" x 119 . "\n" .
                  "| Summary of Warnings and Errors\n" .
                  "+" . "-" x 119 . "\n\n" .
                  "CORE-I-SUM: $num_info_s\n" .
                  "CORE-W-SUM: $num_warn_s\n" .
                  "CORE-E-SUM: $num_error_s\n";

    # Print summary
    print($summary_s) if ( ($num_warn_s + $num_error_s) > 0);
    return (\$summary_s, \$exit_s);
}

#---------------------------------------------------------------------------------------------------
#
# GenerateConfigData
#
#---------------------------------------------------------------------------------------------------
## @fn void GenerateConfigData($signal_Pa, $signal_ignore_Pa, $intSig_Pa, $intSig_ignore_Pa, $pbDataSetInfo_Ph, $maxPortPinId_Ps, $machineSubType_Ps, $machineReg_Ph, $machineDesc_Ph, $regTable_Pa, $machineBaseAddress_Ph, \@portPinData_a)
# Generate the content for auto generated H & C files
#
# @param [IN] Reference to Signal array
# @param [IN] Reference to Ignored Signal array
# @param [IN] Reference to Port internal signal array
# @param [IN] Reference to Ignored Port internal signal array
# @param [IN] Reference to PostBuild Data Set Info hash
# @param [IN] Reference to Highest PortPinId
# @param [IN] Reference to Machine Subtype
# @param [IN] Reference to Machine Register value hash
# @param [IN] Reference to Machine Description hash
# @param [IN] Reference to PortPin mode hash
# @param [IN] Reference to Register value table
# @param [IN] Reference to Machine base address hash
# @param [IN] Reference to PortPin data table
sub GenerateConfigData
{
    my $signal_Pa = shift;                  # Signal array
    my $signal_ignore_Pa = shift;           # Ignored signal array
    my $intSig_Pa = shift;                  # Port internal signal array
    my $intSig_ignore_Pa = shift;           # Ignored Port internal signal array
    my $pbDataSetInfo_Ph = shift;           # PostBuild Data Set hash
    my $maxPortPinId_Ps = shift;            # Highest PortPinId
    my $machineSubType_Ps = shift;          # Machine Subtype string
    my $machineReg_Ph = shift;              # Machine Register value hash
    my $machineDesc_Ph = shift;             # Machine description hash
    my $regTable_Pa = shift;                # Register value table
    my $machineBaseAddress_Ph = shift;      # Machine Port Base Address hash
    my $portPinData_Pa = shift;             # Table storing PortPin data needed for runtime API's
    my $pinUsage_Ph = shift;

    my $genC_PortAddress_s    = '';         # Generated code parts
    my $genC_PbPortPinCfg_s   = '';
    my $genC_PbNumPorts_s     = '';
    my $genC_PbMaxPortPinId_s = '';
    my $genC_PbConfigSet_s    = '';
    my $genH_PortAddress_s    = '';
    my $genH_PbConfigSet_s    = '';
    my $genC_PbRegInitCfg_Ps;
    my $genC_FeatureCode_Ps;
    my $genH_FeatureCode_Ps;
    my $genC_DirChg_s ='';
    my $genH_DirChg_s ='';

    my $pbSignal_Ph;                        # Used to store all hashes of one PB configuration of $signal_Pa
    my $pbIntSig_Ph;                        # Used to store all hashes of one PB configuration of $intSig_Pa
    my $maxPort_s;                          # Highest Port number used over all PB configurations
    my $port_s;                             # current Port number
    my $pb_idx;                             # PB index
    my $port_idx;                           # Port index

    my %maxPbPortPinId_h;                   # Store maximum PortPinId for each PostBuild variant
    my %portAddress_h;                      # Helper hash containing all used ports
    my %portInitCfg_h;                      # Helper hash over all PB configurations, which contain all used
                                            # ports of this PB configuration
    my %pbNumPorts_h;                       # Number of used Ports per PB configuration
    my %DirChgSignals_h;

    #----------------------------------------------------------------------------------------------------------------------
    # Anonymous sort function, sorting by PortPinId
    #
    #----------------------------------------------------------------------------------------------------------------------
    my $sortByPortPinId = sub {
        return $pbSignal_Ph->{$a}{'PortPinId'} <=> $pbSignal_Ph->{$b}{'PortPinId'};
    };

    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("BEGIN at", $debug_s, "L2 T0");

    #
    # Build help hashes %portAddress_h and %portInitCfg_h
    #
    $maxPort_s = 0;
    # Loop over all PB configurations
    foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        #---------------------------------------------------------------------------------------------------------------
        # Process signal requests

        my $numPbPorts_s = 0;
        # Get all signals in this PB configuration
        $pbSignal_Ph = \%{$signal_Pa->[$pb_idx]};
        # Loop over all signals (sorted by Port and Pin)
        foreach my $sig_s (sort { ($pbSignal_Ph->{$a}{'PortPinHwConnector'} cmp $pbSignal_Ph->{$b}{'PortPinHwConnector'}) ||
                                  ($pbSignal_Ph->{$a}{'PortPinShortName'} cmp $pbSignal_Ph->{$b}{'PortPinShortName'}) } (keys %$pbSignal_Ph))
        {
            my $hwPort_s = $pbSignal_Ph->{$sig_s}{'PortPinHwPort'};

            if($$machineSubType_Ps =~ /^MCU_RB_IFX_UC1_/)
            {
                if($pbSignal_Ph->{$sig_s}{PortPinDirectionChangeable})
                {
                   $DirChgSignals_h{$pbSignal_Ph->{$sig_s}{PortPinShortName}} = $pbSignal_Ph->{$sig_s}{PortPinId};
                }
            }

            if (!defined $portAddress_h{$hwPort_s})
            {
                # Remember each used Port in PB invariant help hash %portAddress_h
                # and PB dependant help hash %portInitCfg_h
                $portAddress_h{$hwPort_s}{'Idx'} = 1;
                $portAddress_h{$hwPort_s}{'Name'} = $pbSignal_Ph->{$sig_s}{'PortPinHwPortName'};

                for ($$machineSubType_Ps)
                {
                    if    (/IFX_UC1_/)
                    {
                        # As %machineBaseAddress_h is empty and not needed for IFX simply take the Base Address stored in the signal hash
                        $portAddress_h{$hwPort_s}{'BaseAddress'} = $pbSignal_Ph->{$sig_s}{'PortPinHwPortBaseReg'};
                    }
                    elsif (/(JDP|ST)_UC1_/)
                    {
                        # Base Address cannot simply taken from signal hash because due to the JDP Dev4 MSCR deviation
                        # signals on the same Port e.g. X_00, X_01, X_02 have to use different Base Addresses
                        # Therefore use the Base Address stored in the %machineBaseAddress_h
                        $portAddress_h{$hwPort_s}{'BaseAddress'} = sprintf("SIUL2_PD.MSCR[%u]", $machineBaseAddress_Ph->{$pbSignal_Ph->{$sig_s}{'PortPinHwPortName'}});
                    }
                    else
                    {
                        # Machine type not supported
                    }
                }

                $numPbPorts_s++;
                # Update maximum Port number
                $maxPort_s = $hwPort_s if ($hwPort_s > $maxPort_s);
            }
            $portInitCfg_h{$pb_idx}{$hwPort_s} = 1 if (!defined $portInitCfg_h{$pb_idx}{$hwPort_s});
        }

        #---------------------------------------------------------------------------------------------------------------
        # Process internal requests

        # Get all signals in this PB configuration
        $pbIntSig_Ph = \%{$intSig_Pa->[$pb_idx]};
        # Loop over all multiplexer signal requests
        foreach my $sigKey_s (sort (keys %$pbIntSig_Ph))
        {
            # Remember each used Port in PB dependant help hash %portInitCfg_h
            $port_s = $pbIntSig_Ph->{$sigKey_s}{'PortMuxHwPort'};
            if (!defined($portInitCfg_h{$pb_idx}{$port_s}))
            {
                # Update %portInitCfg_h
                # (Hint: $portAddress_h is later filled by GetRegInitStructure [ => if ($regNum >= 512)])
                $portInitCfg_h{$pb_idx}{$port_s} = 1;
                $numPbPorts_s++;
                # Update maximum Port number
                $maxPort_s = $port_s if ($port_s > $maxPort_s);
            }
        }

        # Store number of configured/used ports for this PostBuild configuration
        $pbNumPorts_h{$pb_idx} = $numPbPorts_s;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # Create Register Init Config Array

    # Call to machine type specific function
    ($genC_PbRegInitCfg_Ps,
     $genC_FeatureCode_Ps,
     $genH_FeatureCode_Ps) = GetRegInitStructure($machineSubType_Ps,
                                                 $signal_Pa,
                                                 $pbDataSetInfo_Ph,
                                                 \%portInitCfg_h,
                                                 \%portAddress_h,
                                                 \%pbNumPorts_h,
                                                 \$maxPort_s,
                                                 $regTable_Pa,
                                                 $machineReg_Ph,
                                                 $machineBaseAddress_Ph
                                                );

    #-------------------------------------------------------------------------------------------------------------------
    # Create Port Address Table
    {
        #
        # Get Real Port Base Address from rba_Reg module
        #

        # Get rba_Reg Base Address information
        # (Hint: These addresse are later used for BootCtrl Forward [Tag: BootCtrlForward])
        my $xReg_ph = conf_process::Pop("rba_Reg");
        my %baseAddress_h;
        my $baseAdr_s;

        # Extract used Base Addresses from rba_Reg information
        for ($$machineSubType_Ps)
        {
            if    (/IFX_UC1_/)
            {
                # Create Lookup Hash for Port Base Address Names
                foreach my $port_s (keys %portAddress_h)
                {
                    $baseAddress_h{$portAddress_h{$port_s}{'BaseAddress'}} = $port_s;
                }
                # Loop over all modules provided from rba_Reg
                foreach my $regMod_s (@{$xReg_ph->{rba_Reg_Module}})
                {
                    my $portName_s = $regMod_s->{rba_Reg_Module__KEY}->{content};
                    if (exists $baseAddress_h{$portName_s})
                    {
                        # For IFX the Port Base Address can be taken from rba_Reg data in BDOM
                        $baseAdr_s = hex($regMod_s->{rba_Reg_Module_BaseAddr}->{content});
                        $baseAdr_s =~ s/0X|0x//;
                        $portAddress_h{$baseAddress_h{$portName_s}}{'Address'} = $baseAdr_s;
                    }
                }
            }
            elsif (/(JDP|ST)_UC1_/)
            {
                # Loop over all modules provided from rba_Reg
                foreach my $regMod_s (@{$xReg_ph->{rba_Reg_Module}})
                {
                    if ($regMod_s->{rba_Reg_Module__KEY}->{content} eq 'SIUL2_PD')
                    {
                        # For JDP only the SIUL2 Base Address can be taken from rba_Reg data in BDOM
                        # (Hint: Correct by 4 because address is given as 0xFFFC0004 from rba_Reg)
                        $baseAdr_s = hex($regMod_s->{rba_Reg_Module_BaseAddr}->{content}) - 4;
                        $baseAdr_s =~ s/0X|0x//;
                    }
                }
                foreach my $port_s (keys %portAddress_h)
                {
                    if ($portAddress_h{$port_s}{'BaseAddress'} =~ m/\[(\d+)\]/)
                    {
                        my $regNum_s = $1;
                        if ($regNum_s >= 512)
                        {
                            # Store MSCR[0] as Base Address
                            #print "DEBUG 1: $portAddress_h{$port_s}{'BaseAddress'} " . sprintf("base: 0x%X   offset: 0x%X   \n", $baseAdr_s, $machineReg_Ph->{'MSCR_OUT'}{'OFFSET'});
                            $portAddress_h{$port_s}{'Address'} = $baseAdr_s +
                                                                 $machineReg_Ph->{'MSCR_OUT'}{'OFFSET'};
                        }
                        else
                        {
                            # Store Pin 0 of this Port as Base Address
                            # (Note: MSCR[0] Address is not sufficient because of the MSCR numbering deviations)
                            $portAddress_h{$port_s}{'Address'} = $baseAdr_s +
                                                                 $machineReg_Ph->{'MSCR_OUT'}{'OFFSET'} +
                                                                 ($regNum_s * 4);       # Each MSCR register is 4 Byte wide
                        }
                    }
                }
            }
            else
            {
                # Machine type not supported
            }
        }

        #
        # Create C struct
        #
        $genC_PortAddress_s .= <<EOT;
#define  PORT_START_SEC_NORMAL_CONST_32
#include "Port_Cfg_MemMap.h"

Port_Prv_Address_tpo const Port_Prv_Address_acpo[] = {
/*  Address                           Description  */
EOT

        # Loop over all signals
        $port_idx = 0;
        foreach $port_s (sort {$a <=> $b} keys %portAddress_h)
        {
            my $typeCast_s = "";
            if ($$machineSubType_Ps =~ /IFX_UC1_/)
            {
                $typeCast_s = "(void*) ";
            }
            if ( ($$machineSubType_Ps =~ /(JDP|ST)_UC1_/) && ($portAddress_h{$port_s}{'BaseAddress'} eq "SIUL2_PD") )
            {
                $typeCast_s = "/* MR12 RULE 11.4, 11.6 VIOLATION: Cast is needed here by design */\n";
                $typeCast_s .= "    (Port_Prv_Address_tpo)(uint32)";           # Typecast needed to remove compiler warning. void cast also satisfies MISRA/QAC
            }
            my $baseAddressName_s = $portAddress_h{$port_s}{'Name'};
            if ($baseAddressName_s !~ m/^(MSCR|SIUL|SCU)/)
            {
                $baseAddressName_s = "PORT_" . $baseAddressName_s;
            }
            $genC_PortAddress_s .= sprintf("    %s  // Index %2u  %s\n",
                                           sprintf("%-29s", "$typeCast_s&$portAddress_h{$port_s}{'BaseAddress'},"), # Port
                                           $port_idx,                                                               # Index
                                           $baseAddressName_s);                                                     # Port Name
            # Write Port Index into Address helper hash
            $portAddress_h{$port_s}{'Idx'} = $port_idx++;
        }
        $genC_PortAddress_s =~ s/,( +\/\/.*){0,1}$/ $1/;    # ISO-C: Delete last comma but retain comment
        $genC_PortAddress_s .= <<EOT;
};

#define  PORT_STOP_SEC_NORMAL_CONST_32
#include "Port_Cfg_MemMap.h"

EOT
        DebugPrint("\%portAddress_h", \%portAddress_h, "L2");

        # Create H define
        my @header = ("key", "val");            # Header names defining columns of define table
        my @data;                               # Array buffer containing data for defines
        # Define for maximum PB port number
        @data = (["PORT_MAX_PORT_NUM", $maxPort_s]);
        $genH_PortAddress_s .= conf_process::GetCDefine("Define for maximum port number",
                                                        \@header,
                                                        \@data);
    }

    #-------------------------------------------------------------------------------------------------------------------
    # Create PortPin Config Array
    {
        my @pbSignal_a;
        $genC_PbPortPinCfg_s .= <<EOT;
#define  PORT_START_SEC_NORMAL_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"
/* MR12 RULE 1.1, 18.5 VIOLATION: more than 2 levels of indirection and compound literals are needed her by design */
const uint8* const * const * const Port_Prv_Pb_PortPinCfg_cpcpcpcu8 = (const uint8* const * const [])
{
EOT

        # Loop over all PB configurations
        foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
        {
            $genC_PbPortPinCfg_s .= "    // Port Pin configuration for PostBuild variant $pbDataSetInfo_Ph->{$pb_idx}\n"
                                  . "    (const uint8* const []) {\n"
                                  . "        //                  { Pin[, PortIdx, Bitmap, Data] }   Description\n"
                                  . "        /* MISRA RULE 1.1 VIOLATION: C99 language element compound literal has been used */\n";

            # Get all signals in this PB configuration
            $pbSignal_Ph = \%{$signal_Pa->[$pb_idx]};
            # Get all signal ShortNames sorted by PortPinId
            my @pbSignal_a = sort( $sortByPortPinId (keys %$pbSignal_Ph));
            if ((scalar @pbSignal_a) == 0)
            {
                $maxPbPortPinId_h{$pb_idx} = -1;
                next;
            }

            # Get maximum PortPinId of this PB configuration
            $maxPbPortPinId_h{$pb_idx} = $pbSignal_Ph->{$pbSignal_a[-1]}{'PortPinId'};
            foreach my $id_s (0 .. $maxPbPortPinId_h{$pb_idx})
            {
                if ($id_s == $pbSignal_Ph->{$pbSignal_a[0]}{'PortPinId'})
                {
                    # Initialise Data Bitmap
                    my @data_a;
                    my $bitmap_s = 0;
                    my @mux_a = ();
                    my $mode_cnt = 0;

                    # Add Characteristic data if available
                    if ( @$portPinData_Pa &&
                         @$portPinData_Pa[$pb_idx] &&
                         exists($portPinData_Pa->[$pb_idx][$id_s]) &&
                         defined($portPinData_Pa->[$pb_idx][$id_s]{'CHAR'}) )
                    {
                        # Set bit PORT_PIN_IDX_CHARACTERISTIC (0)
                        $bitmap_s |= 1 << 0;
                        # Store Characteristic byte
                        push(@data_a, sprintf("0x%02X", $portPinData_Pa->[$pb_idx][$id_s]{'CHAR'}));
                    }
                    # Add Output Mode data if available
                    if ( @$portPinData_Pa &&
                         @$portPinData_Pa[$pb_idx] &&
                         exists($portPinData_Pa->[$pb_idx][$id_s]) &&
                         defined($portPinData_Pa->[$pb_idx][$id_s]{'OUTPUT_MODE'}) )
                    {
                        # Store upto 7 modes (check in device specific Validate() function)
                        # (Possible Alternative: Reserve PORT_PIN_IDX_MUX_MAX = 7, for DIO OUTPUT because Mux setting is always 0)
                        $mode_cnt = 1;
                        foreach my $key_s (sort keys %{$portPinData_Pa->[$pb_idx][$id_s]{'OUTPUT_MODE'}})
                        {
                            # Set next pin mode bit for PORT_PIN_IDX_MUX_ARRAY (1-7)
                            $bitmap_s |= 1 << $mode_cnt++;
                            # Store pin mode in PORT_PIN_DATA_MUX_ARRAY (n)
                            push(@mux_a, sprintf("0x%02X", $key_s));
                            # Store corresponding Mux setting in PORT_PIN_DATA_MUX_ARRAY (n+1)
                            push(@mux_a, sprintf("0x%02X", $portPinData_Pa->[$pb_idx][$id_s]{'OUTPUT_MODE'}{$key_s}));
                        }
                    }
                    # Get Port & Pin
                    my $pin_s = sprintf("%2d", $pbSignal_Ph->{$pbSignal_a[0]}{'PortPinHwPin'});
                    my $portIdx_s = sprintf("%2d", $portAddress_h{$pbSignal_Ph->{$pbSignal_a[0]}{'PortPinHwPort'}}{'Idx'});
                    # Store Pin, PortIdx and Bitmap of additional data bytes in front of data array
                    unshift(@data_a, ($pin_s, $portIdx_s, sprintf("0x%02X", $bitmap_s)));
                    # Store Multiplexer data in data array
                    push(@data_a, @mux_a);
                    # Handle QAC/MISRA warnings
                    my $misra_s = "";
                    my $init_s = sprintf("(const uint8[]) { %s },",
                                         join(', ', @data_a));                                  # Pin, PortIdx, Data Bitmap[, Characteristic, Mux Array (pairs of mode & value)]
                    my $compareAnchor_s = $pbSignal_Ph->{$pbSignal_a[0]}{'PortPinHwConnector'}; # // HwConnector
                    my $desc_s = sprintf("// Index %2d %-6s  Data Bitmap %08b  \"%s\"",
                                         $id_s,                                                 # // Index
                                         sprintf("(0x%X)",$id_s),                               # // Index hexadecimal
                                         $bitmap_s,                                             # // Bitmap of available additional data bytes
                                         $pbSignal_a[0]);                                       # // ShortName
                    $genC_PbPortPinCfg_s .= sprintf("        %s/* %-10s */ %-42s %s\n", $misra_s, $compareAnchor_s, $init_s, $desc_s);
                    shift(@pbSignal_a);
                }
                else
                {
                    my $init_s = sprintf("(const uint8[]) { %s },",
                                         "0xFF");                                            # Invalid Pin
                    my $desc_s = sprintf("// Index %2d %-6s  - Not configured in this PostBuild configuration",
                                         $id_s,                                                 # // Index
                                         sprintf("(0x%X)",$id_s));                              # // Index hexadecimal
                    $genC_PbPortPinCfg_s .= sprintf("        %-59s %s\n", $init_s, $desc_s);
                }
            }
            # Close inner array
            $genC_PbPortPinCfg_s =~ s/,( +\/\/.*).$/ $1/;     # ISO-C: Delete last comma (but retain comment)
            $genC_PbPortPinCfg_s .= "    },\n";
        }
        # Close outer array
        $genC_PbPortPinCfg_s =~ s/,$//;         # ISO-C: Delete last comma
        $genC_PbPortPinCfg_s .= <<EOT;
};

#define  PORT_STOP_SEC_NORMAL_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"
EOT

    }
    DebugPrint("\%maxPbPortPinId_h", \%maxPbPortPinId_h, "L3");

    #-------------------------------------------------------------------------------------------------------------------
    # Create Number of used Ports array
    {
        $genC_PbNumPorts_s .= <<EOT;
#define  PORT_START_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

const uint8 Port_Prv_Pb_NumPorts_acu8[Port_Cfg_NrPbCfg_e] =
{
EOT
        # Loop over all PB configurations
        foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
        {
            $genC_PbNumPorts_s .= sprintf("    %2u,\n", $pbNumPorts_h{$pb_idx});
        }
        $genC_PbNumPorts_s =~ s/,$//;           # ISO-C: Delete last comma
        $genC_PbNumPorts_s .= <<EOT;
};

#define  PORT_STOP_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

EOT

    }

    #-------------------------------------------------------------------------------------------------------------------
    # Create Maximum PortPinId array
    {
        $genC_PbMaxPortPinId_s .= <<EOT;
#define  PORT_START_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

const uint16 Port_Prv_Pb_MaxPortPinId_acu16[Port_Cfg_NrPbCfg_e] =
{
EOT

        # Loop over all PB configurations
        foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
        {
            $genC_PbMaxPortPinId_s .= sprintf("    %2d,\n", $maxPbPortPinId_h{$pb_idx});
        }
        $genC_PbMaxPortPinId_s =~ s/,$//;       # ISO-C: Delete last comma
        $genC_PbMaxPortPinId_s .= <<EOT;
};

#define  PORT_STOP_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

EOT

    }

    #-------------------------------------------------------------------------------------------------------------------
    # Create Port_ConfigType container
    {
        my @pbIdxList_a;
        my $genH_PbConfigReDef_s   = "";
        my $genH_PbConfigSetEnum_s = "typedef enum\n"
                                   . "{\n";

        $genH_PbConfigSet_s .= <<EOT;
#define  PORT_START_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"

EOT

        $genC_PbConfigSet_s .= <<EOT;
#define  PORT_START_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"

EOT

        # Get list of all PB indexes
        @pbIdxList_a = sort(keys %$pbDataSetInfo_Ph);

        # Loop over all PB configurations
        foreach $pb_idx (@pbIdxList_a)
        {
            my $pbName_s = $pbDataSetInfo_Ph->{$pb_idx};

            $genH_PbConfigSetEnum_s .= "    Port_Cfg_${pbName_s}_e,\n";
            $genH_PbConfigSet_s .= "extern const Port_ConfigType ${pbName_s};\n";
            $genC_PbConfigSet_s .= "const Port_ConfigType ${pbName_s} = Port_Cfg_${pbName_s}_e;\n";

            if (scalar(@pbIdxList_a) > 1)
            {
                $genH_PbConfigReDef_s .= CreateDefine("Port_Config" . ExtractPostBuildName($pbName_s), $pbName_s);
            }
            else
            {
                # Special treatment in case only one PB variant is present
                $genH_PbConfigReDef_s .= CreateDefine("Port_Config", $pbName_s);
            }
        }

        $genH_PbConfigSetEnum_s .= "    Port_Cfg_NrPbCfg_e\n"
                                 . "} Port_ConfigType;\n\n";

        $genH_PbConfigSet_s .= <<EOT;

#define  PORT_STOP_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"

EOT

        $genC_PbConfigSet_s .= <<EOT;

#define  PORT_STOP_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"

EOT

        $genH_PbConfigReDef_s .= "\n";

        $genH_PbConfigSet_s = $genH_PbConfigSetEnum_s . $genH_PbConfigReDef_s . $genH_PbConfigSet_s;
    }

    if (($$machineSubType_Ps =~ /IFX_UC1_/) && (scalar(keys(%DirChgSignals_h)) > 0))
    {
        #-------------------------------------------------------------------------------------------------------------------
        # Create DirChg Workaround C Arrays and external decleration
        my %OutputModeLookUp_h;

        foreach my $DirChgSignal_s (sort(keys(%DirChgSignals_h)))
        {
            foreach my $HwConnector_s (keys(%{$pinUsage_Ph}))
            {
                foreach my $PBidx_s (keys(%{$pinUsage_Ph->{$HwConnector_s}}))
                {
                    if ($pinUsage_Ph->{$HwConnector_s}{$PBidx_s}{Init}{PortPinDirectionChangeable} == 1)
                    {
                        if($DirChgSignal_s eq $pinUsage_Ph->{$HwConnector_s}{$PBidx_s}{Init}{PortPinShortName})
                        {
                            # there must be at least one output since direction changeable enforces an input and an output mode
                            if (scalar(keys(%{$pinUsage_Ph->{$HwConnector_s}{$PBidx_s}{Init}{PortPinModes}{Output}})) == 1)
                            {
                                my $FirstKey_s = (keys(%{$pinUsage_Ph->{$HwConnector_s}{$PBidx_s}{Init}{PortPinModes}{Output}}))[0];

                                $OutputModeLookUp_h{$DirChgSignal_s}{$PBidx_s} = $pinUsage_Ph->{$HwConnector_s}{$PBidx_s}{Init}{PortPinModes}{Output}{$FirstKey_s}
                            }
                            else
                            {
                                # sort to have stable output
                                my $FirstKey_s = (sort(keys(%{$pinUsage_Ph->{$HwConnector_s}{$PBidx_s}{Init}{PortPinModes}{Output}})))[0];

                                $OutputModeLookUp_h{$DirChgSignal_s}{$PBidx_s} = $pinUsage_Ph->{$HwConnector_s}{$PBidx_s}{Init}{PortPinModes}{Output}{$FirstKey_s}
                            }
                        }
                    }
                }
            }
        }

        $genC_DirChg_s .=  <<EOT;

#define  PORT_START_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

EOT

        $genC_DirChg_s .= "const uint8 Port_Prv_DirChgInit [" . scalar(keys(%{$pbDataSetInfo_Ph})) . "][" . scalar(keys(%OutputModeLookUp_h)) . "] =\n{\n";

        for (my $i=0; $i < scalar(keys(%{$pbDataSetInfo_Ph})); $i++)
        {
            $genC_DirChg_s .= "    {\n";
            foreach my $ShortName_s (sort(keys(%OutputModeLookUp_h)))
            {
                if (exists($OutputModeLookUp_h{$ShortName_s}{$i}))
                {
                    $genC_DirChg_s .= sprintf( "        %-4s %s\n", "$OutputModeLookUp_h{$ShortName_s}{$i}, ", "// $ShortName_s");
                }
                else
                {
                    $genC_DirChg_s .= sprintf( "        %-4s %s\n", "0, ", "// Not used in this PostBuild configuration");
                }
            }
            $genC_DirChg_s .= "    },\n";
        }
        $genC_DirChg_s .= "};\n";

        $genC_DirChg_s .=  <<EOT;

#define  PORT_STOP_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

#define PORT_START_SEC_NORMAL_RAM_CLEARED_8
#include "Port_Cfg_MemMap.h"

EOT

        $genC_DirChg_s .= "uint8 Port_Prv_DirChg[". scalar(keys(%OutputModeLookUp_h)) . "];\n";

        $genC_DirChg_s .=  <<EOT;

#define  PORT_STOP_SEC_NORMAL_RAM_CLEARED_8
#include "Port_Cfg_MemMap.h"


#define  PORT_START_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

EOT

        $genC_DirChg_s .= "const Port_PinType Port_Prv_DirChgShortnameLookup_auo[" . scalar(keys(%DirChgSignals_h)) .  "] =\n{\n";

        $genC_DirChg_s .= join(",\n", map("    PortConf_PortPin_" . $_,  sort(keys(%DirChgSignals_h)))) . "\n";

        $genC_DirChg_s .=  <<EOT;
};

#define  PORT_STOP_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

EOT

        # External declaration and #defines
        $genH_DirChg_s .= "#define PORT_NUM_DIR_CHG_SIG " . scalar(keys(%OutputModeLookUp_h)) . "u\n";

        $genH_DirChg_s .=  <<EOT;

#define  PORT_START_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

EOT

        $genH_DirChg_s .= "extern const uint8 Port_Prv_DirChgInit[" . scalar(keys(%{$pbDataSetInfo_Ph})) . "][" . scalar(keys(%OutputModeLookUp_h)) . "];\n";

        $genH_DirChg_s .=  <<EOT;

#define  PORT_STOP_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

EOT

        $genH_DirChg_s .=  <<EOT;
#define PORT_START_SEC_NORMAL_RAM_CLEARED_8
#include "Port_Cfg_MemMap.h"

EOT

        $genH_DirChg_s .= "extern uint8 Port_Prv_DirChg[". scalar(keys(%OutputModeLookUp_h)) . "];\n";

        $genH_DirChg_s .=  <<EOT;

#define  PORT_STOP_SEC_NORMAL_RAM_CLEARED_8
#include "Port_Cfg_MemMap.h"

EOT

        $genH_DirChg_s .=  <<EOT;

#define  PORT_START_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

EOT

        $genH_DirChg_s .= "extern const Port_PinType Port_Prv_DirChgShortnameLookup_auo[" . scalar(keys(%DirChgSignals_h)) .  "];\n";

        $genH_DirChg_s .=  <<EOT;

#define  PORT_STOP_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

EOT
    }
    else
    {
        $genC_DirChg_s  = "/* Not needed for JDP or no direction changeable signals configured for IFX */\n";
        $genH_DirChg_s  = "/* Not needed for JDP or no direction changeable signals configured for IFX */\n";
        $genH_DirChg_s .= "#define PORT_NUM_DIR_CHG_SIG 0u\n";
    }

    DebugPrint("\n\$genC_PortAddress_s:", $genC_PortAddress_s, "L3");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$genC_PortAddress_s ^^^ at", $debug_s, "L3");

    DebugPrint("\$genC_PbRegInitCfg_Ps:", $$genC_PbRegInitCfg_Ps, "L3");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$genC_PbRegInitCfg_Ps ^^^ at", $debug_s, "L3");

    DebugPrint("\$genC_FeatureCode_Ps:", $$genC_FeatureCode_Ps, "L3");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$genC_FeatureCode_Ps ^^^ at", $debug_s, "L3");

    DebugPrint("\$genC_PbPortPinCfg_s", $genC_PbPortPinCfg_s, "L3");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$genC_PbPortPinCfg_s ^^^ at", $debug_s, "L3");

    DebugPrint("\$genC_PbConfigSet_s:", $genC_PbConfigSet_s, "L3");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$genC_PbConfigSet_s ^^^ at", $debug_s, "L3");

    DebugPrint("\$genH_PbConfigSet_s:", $genH_PbConfigSet_s, "L3");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$genH_PbConfigSet_s ^^^ at", $debug_s, "L3");

    DebugPrint("---", "\n", "L2 T0");

    return (\$genC_PbConfigSet_s,
            \$genH_PbConfigSet_s,
            \$genC_PbNumPorts_s,
            \$genC_PbMaxPortPinId_s,
            $genC_PbRegInitCfg_Ps,
            $genC_FeatureCode_Ps,
            $genH_FeatureCode_Ps,
            \$genC_PbPortPinCfg_s,
            \$genC_PortAddress_s,
            \$genH_PortAddress_s,
            \%portAddress_h,
            \$genC_DirChg_s,
            \$genH_DirChg_s);
}

#---------------------------------------------------------------------------------------------------
#
# GenerateTestPattern
#
#---------------------------------------------------------------------------------------------------
sub GenerateTestPattern
{
    my $generalConfig_Ph = shift;
    my $signal_Pa = shift;
    my $pbDataSetInfo_Ph = shift;

    my %genH_TestPattern_h;
    my %testPattern_h;
    my $pbSignal_Ph;

    # Loop over all PB configurations
    foreach my $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        # Get all signals in this PB configuration
        $pbSignal_Ph = \%{$signal_Pa->[$pb_idx]};
        # Loop over all signals (sorted by Port and Pin)
        foreach my $sigName_s (sort { ($pbSignal_Ph->{$a}{'PortPinHwConnector'} cmp $pbSignal_Ph->{$b}{'PortPinHwConnector'}) ||
                                      ($pbSignal_Ph->{$a}{'PortPinShortName'} cmp $pbSignal_Ph->{$b}{'PortPinShortName'}) } (keys %$pbSignal_Ph))
        {
            # Use only test signals and ignore Input signals
            # (Avoid TestBoardLed signal because direction is likely to change during test)
            next if ( ($sigName_s !~ /temp|test/i) ||
                      ($sigName_s =~ /O_D_TestBoardLed/i) ||
                      ($pbSignal_Ph->{$sigName_s}{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_IN/) );

            my $dirChangeable_s = $pbSignal_Ph->{$sigName_s}{'PortPinDirectionChangeable'};
            my $modeChangeable_s = $pbSignal_Ph->{$sigName_s}{'PortPinModeChangeable'};
            my $hwPort_s = $pbSignal_Ph->{$sigName_s}{'PortPinHwPort'};
            my $hwPin_s = $pbSignal_Ph->{$sigName_s}{'PortPinHwPin'};

            # Find test signals for SetPinDirection
            # (positive test case: direction must be changeable)
            # (negative test case: direction must not be changeable)
            if (!defined $testPattern_h{$pb_idx}{'SetPinDirection'}[0])
            {
                if ($dirChangeable_s)
                {
                    $testPattern_h{$pb_idx}{'SetPinDirection'}[0]{'Name'} = $sigName_s;
                    $testPattern_h{$pb_idx}{'SetPinDirection'}[0]{'Id'} = $pbSignal_Ph->{$sigName_s}{'PortPinId'};
                }
            }
            if (!defined $testPattern_h{$pb_idx}{'SetPinDirection'}[1])
            {
                if (!$dirChangeable_s)
                {
                    $testPattern_h{$pb_idx}{'SetPinDirection'}[1]{'Name'} = $sigName_s;
                    $testPattern_h{$pb_idx}{'SetPinDirection'}[1]{'Id'} = $pbSignal_Ph->{$sigName_s}{'PortPinId'};
                }
            }

            # Find test signal for SetPinMode, GetPinMode & ResetPinMode
            # (positive test case: mode must be changeable)
            # (negative test case: mode must not be changeable)
            #  [--> otherwise mode info would be available in PortPinCfg])
            if (!defined $testPattern_h{$pb_idx}{'SetPinMode'}[0])
            {
                if ( ( $modeChangeable_s &&
                       exists($pbSignal_Ph->{$sigName_s}{'PortPinModes'}{'Output'}) &&
                       exists($pbSignal_Ph->{$sigName_s}{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_DIO'}) &&
                       exists($pbSignal_Ph->{$sigName_s}{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_GTM'}) &&
                       defined($pbSignal_Ph->{$sigName_s}{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_DIO'}) &&
                       defined($pbSignal_Ph->{$sigName_s}{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_GTM'}) )
                     ||
                     ( $modeChangeable_s &&
                       exists($pbSignal_Ph->{$sigName_s}{'PortPinModes'}{'Output'}) &&
                       exists($pbSignal_Ph->{$sigName_s}{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_DIO'}) &&
                       exists($pbSignal_Ph->{$sigName_s}{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_GTM_MSCR240_SSS8'}) &&
                       defined($pbSignal_Ph->{$sigName_s}{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_DIO'}) &&
                       defined($pbSignal_Ph->{$sigName_s}{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_GTM_MSCR240_SSS8'}) ) )
                {
                    $testPattern_h{$pb_idx}{'SetPinMode'}[0]{'Name'} = $sigName_s;
                    $testPattern_h{$pb_idx}{'SetPinMode'}[0]{'Id'} = $pbSignal_Ph->{$sigName_s}{'PortPinId'};
                    $testPattern_h{$pb_idx}{'Rb_GetPinMode'}[0]{'Name'} = $sigName_s;
                    $testPattern_h{$pb_idx}{'Rb_GetPinMode'}[0]{'Id'} = $pbSignal_Ph->{$sigName_s}{'PortPinId'};
                    $testPattern_h{$pb_idx}{'Rb_ResetPinMode'}[0]{'Name'} = $sigName_s;
                    $testPattern_h{$pb_idx}{'Rb_ResetPinMode'}[0]{'Id'} = $pbSignal_Ph->{$sigName_s}{'PortPinId'};
                }
            }
            if (!defined $testPattern_h{$pb_idx}{'SetPinMode'}[1])
            {
                if (!$modeChangeable_s && !$dirChangeable_s)
                {
                    $testPattern_h{$pb_idx}{'SetPinMode'}[1]{'Name'} = $sigName_s;
                    $testPattern_h{$pb_idx}{'SetPinMode'}[1]{'Id'} = $pbSignal_Ph->{$sigName_s}{'PortPinId'};
                    $testPattern_h{$pb_idx}{'Rb_GetPinMode'}[1]{'Name'} = $sigName_s;
                    $testPattern_h{$pb_idx}{'Rb_GetPinMode'}[1]{'Id'} = $pbSignal_Ph->{$sigName_s}{'PortPinId'};
                    $testPattern_h{$pb_idx}{'Rb_ResetPinMode'}[1]{'Name'} = $sigName_s;
                    $testPattern_h{$pb_idx}{'Rb_ResetPinMode'}[1]{'Id'} = $pbSignal_Ph->{$sigName_s}{'PortPinId'};
                }
            }

            # Find test signal for RefreshPortDirection
            # (positive test case: direction must not be changeable because otherwise
            #                      PORT_PIN_IDX_CHARACTERISTIC is set in PortPinCfg Bitmap)
            # (negative test case: direction must be changeable)
            if ( ($$generalConfig_Ph{'PortRefreshPortDirectionApi'} != 0) &&
                 (!defined $testPattern_h{$pb_idx}{'RefreshPortDirection'}[0]) )
            {
                if (!$dirChangeable_s)
                {
                    $testPattern_h{$pb_idx}{'RefreshPortDirection'}[0]{'Name'} = $sigName_s;
                    $testPattern_h{$pb_idx}{'RefreshPortDirection'}[0]{'Id'} = $pbSignal_Ph->{$sigName_s}{'PortPinId'};
                }
            }
            if ( ($$generalConfig_Ph{'PortRefreshPortDirectionApi'} != 0) &&
                 (!defined $testPattern_h{$pb_idx}{'RefreshPortDirection'}[1]) )
            {
                if ($dirChangeable_s)
                {
                    $testPattern_h{$pb_idx}{'RefreshPortDirection'}[1]{'Name'} = $sigName_s;
                    $testPattern_h{$pb_idx}{'RefreshPortDirection'}[1]{'Id'} = $pbSignal_Ph->{$sigName_s}{'PortPinId'};
                }
            }
        }
    }

    # Dump Perl hash into String
    my $genTestPatternCode_Perl_s = dump(%testPattern_h);
    $genTestPatternCode_Perl_s = "  %Port_TestPattern_h = " . $genTestPatternCode_Perl_s . ";\n";

    # Compress test pattern
    my $genTestPatternCodeCompressed_s = compress($genTestPatternCode_Perl_s, Z_BEST_COMPRESSION);
    my @genTestPatternCodeCompressed_a = unpack('C*', $genTestPatternCodeCompressed_s);

    # Generate C-define from compressed test pattern
    my $genTestPatternCode_C_s = "";
    my $cnt = 0;
    foreach my $byte (@genTestPatternCodeCompressed_a)
    {
        $genTestPatternCode_C_s .= ", "   if($cnt > 0);
        $genTestPatternCode_C_s .= "\\\n" if( ($cnt % 16) == 0 );
        $genTestPatternCode_C_s .= "    " if( ($cnt % 8) == 0 );
        $genTestPatternCode_C_s .= sprintf("0x%02lX", $byte);
        $cnt++;
    }

    $genH_TestPattern_h{'Uncompressed'} = $genTestPatternCode_Perl_s;
    $genH_TestPattern_h{'Compressed'} = $genTestPatternCode_C_s;
    return (\%genH_TestPattern_h);
}

#---------------------------------------------------------------------------------------------------
#
# ForwardBootCtrl
#
#---------------------------------------------------------------------------------------------------
sub ForwardBootCtrl
{
    my $bootCtrlForward_Ph = shift;         # BootCtrl Forward hash
    my $machineSubType_Ps = shift;          # Machine Subtype string
    my $portAddress_Ph = shift;             # Port Address information hash
    my $machineReg_Ph = shift;              # Machine Register value hash
    my $machineBaseAddress_Ph = shift;      # Machine Port Base Address hash
    my $pbDataSetInfo_Ph = shift;           # PostBuild Data Set hash

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("BEGIN at", $debug_s, "L2 T0");

    my %pushContent_h;
    my $pushCounter_s = 1;
    my $baseAdr_s;
    # Get number of PB configuration sets
    my $numPBcfg_s = scalar(keys %$pbDataSetInfo_Ph);
    foreach my $sigName_s (sort keys %$bootCtrlForward_Ph)
    {
        my $flagInconsistent_s = 0;
        # Only Push information to BootCtrl which is PB independent
        if (scalar(keys %{$bootCtrlForward_Ph->{$sigName_s}}) != $numPBcfg_s)
        {
            $flagInconsistent_s = 1;
        }
        else
        {
            # Check consistent Pin configuration
            my @pbName_a = sort keys %{$bootCtrlForward_Ph->{$sigName_s}};
            foreach my $pbName_s (sort keys %{$bootCtrlForward_Ph->{$sigName_s}})
            {
                next if ($pbName_s eq $pbName_a[0]);
                foreach my $regName_s (sort keys %{$bootCtrlForward_Ph->{$sigName_s}{$pbName_s}})
                {
                    if ( ($bootCtrlForward_Ph->{$sigName_s}{$pbName_s}{$regName_s}{'Mask'}  != $bootCtrlForward_Ph->{$sigName_s}{$pbName_a[0]}{$regName_s}{'Mask'}) ||
                         ($bootCtrlForward_Ph->{$sigName_s}{$pbName_s}{$regName_s}{'Value'} != $bootCtrlForward_Ph->{$sigName_s}{$pbName_a[0]}{$regName_s}{'Value'}) )
                    {
                        $flagInconsistent_s = 1;
                    }
                }
            }

            if (!$flagInconsistent_s)
            {
                # Configuration data for this Signal is PB independent and can be forwared to BootCtrl
                foreach my $regName_s (sort keys %{$bootCtrlForward_Ph->{$sigName_s}{$pbName_a[0]}})
                {
                    # Calculate Address of each register
                    my $pin_Ph = $bootCtrlForward_Ph->{$sigName_s}{$pbName_a[0]}{$regName_s}{'PinRef'};
                    # Get Port Base Address (Hex) from portAddress_Ph
                    $baseAdr_s = $portAddress_Ph->{$pin_Ph->{'PortPinHwPort'}}{'Address'};
                    for ($$machineSubType_Ps)
                    {
                        if    (/IFX_UC1_/)
                        {
                            # Add Register offset
                            $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pbName_a[0]}{$regName_s}{'Address'} = $baseAdr_s + $machineReg_Ph->{$regName_s}{'OFFSET'};
                            #print "DEBUG 1: $regName_s " . sprintf("base: 0x%X   offset: 0x%X\n",$baseAdr_s, $machineReg_Ph->{$regName_s}{'OFFSET'});
                            DebugPrint(sprintf("%-32s %-10s   ", $pin_Ph->{'PortPinShortName'}, "$pin_Ph->{'PortPinHwPortBaseReg'}.$regName_s"), sprintf("Adr: 0x%-8X  Mask: 0x%-8X  Val: 0x%-8X",
                                                                                             $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pbName_a[0]}{$regName_s}{'Address'},
                                                                                             $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pbName_a[0]}{$regName_s}{'Mask'},
                                                                                             $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pbName_a[0]}{$regName_s}{'Value'}), "L3");
                        }
                        elsif (/(JDP|ST)_UC1_/)
                        {
                            my $regNum_s;
                            # Create helping hash with MSCR number as key and memory address (from $portAddress_Ph) as content
                            my %mscrAddress_h;
                            foreach my $port_s (keys %{$portAddress_Ph})
                            {
                                if ($portAddress_Ph->{$port_s}{'BaseAddress'} =~ m/\[(\d+)\]/)
                                {
                                    my $baseMscr_s = $1;
                                    $mscrAddress_h{$baseMscr_s} = { 'Port' => $port_s, 'Address' => $portAddress_Ph->{$port_s}{'Address'} };
                                }
                            }
                            $regName_s =~ m/^[A-Z]+(\d+)/;                # Match e.g. "MSCR0533"
                            $regNum_s = $1;
                            if ($regNum_s >= 512)
                            {
                                my $baseMscr_s = $regNum_s - ($regNum_s % 16);
                                # Lookup memory address for base MSCR and
                                # Add MSCR number as offset
                                #print "DEBUG 2: $regName_s " . sprintf("base: 0x%X   offset: 0x%X   \n", $mscrAddress_h{$baseMscr_s}{'Address'}, ($regNum_s * 4));
                                $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pbName_a[0]}{$regName_s}{'Address'} = $mscrAddress_h{$baseMscr_s}{'Address'} +
                                                                                                                            ($regNum_s * 4);
                            }
                            else
                            {
                                # Add Pin number as offset
                                #print "DEBUG 3: $regName_s " . sprintf("base: 0x%X   offset: 0x%X   \n", $baseAdr_s, ($pin_Ph->{'PortPinHwPin'} * 4));
                                $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pbName_a[0]}{$regName_s}{'Address'} = $baseAdr_s + ($pin_Ph->{'PortPinHwPin'} * 4);
                            }
                            DebugPrint(sprintf("%-32s %-10s   ", $pin_Ph->{'PortPinShortName'}, "$regName_s"), sprintf("Adr: 0x%-8X  Mask: 0x%-8X  Val: 0x%-8X",
                                                                                             $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pbName_a[0]}{$regName_s}{'Address'},
                                                                                             $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pbName_a[0]}{$regName_s}{'Mask'},
                                                                                             $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pbName_a[0]}{$regName_s}{'Value'}), "L3");
                        }
                        else
                        {
                            # Machine type not supported
                        }
                    }
                    $pushContent_h{"rba_BootCtrl_ScComPort" . sprintf("%02d", $pushCounter_s) . "Adr"} = {'content' => $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pbName_a[0]}{$regName_s}{'Address'}};
                    $pushContent_h{"rba_BootCtrl_ScComPort" . sprintf("%02d", $pushCounter_s) . "Msk"} = {'content' => $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pbName_a[0]}{$regName_s}{'Mask'}};
                    $pushContent_h{"rba_BootCtrl_ScComPort" . sprintf("%02d", $pushCounter_s) . "Val"} = {'content' => $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pbName_a[0]}{$regName_s}{'Value'}};
                    $pushCounter_s++;
                }
            }
        }

        if ($flagInconsistent_s)
        {
            # BOOTCTRL_FORWARD tag is not consistently applied to all PB variants
            my @pbName_a = sort keys %{$bootCtrlForward_Ph->{$sigName_s}};
            my @regName_a = sort keys %{$bootCtrlForward_Ph->{$sigName_s}{$pbName_a[0]}};
            # Get hash from reference to Pin hash
            my $pin_Ph = $bootCtrlForward_Ph->{$sigName_s}{$pbName_a[0]}{$regName_a[0]}{'PinRef'};
            # Update Problem array
            my $problemLevel_s = 'WARN Port #W10';
            my %problem_h =
            (
                'Level' => $problemLevel_s,
                'Message' => "#\n" .
                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   Warning \"$pin_Ph->{'PortPinShortName'}\" with tag \"BootCtrlForward\" is not cosistent over all PB variants\n" .
                    "#   and therefore not forwarded to BootCtrl!\n" .
                    "#   (This means there is at least on tag different between the PB variants)" .
                    "#\n" .
                    "#   Apply Signal configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) to all other PB variants\n" .
                    "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                    "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                    "#\n" .
                    "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                    "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                    "#\n",
                'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
            );
            push(@Port_EcucProc::problem_a, \%problem_h);
        }
    }

    # Forward collected data to rba_BootCtrl
    $pushContent_h{'rba_BootCtrl_ScComCfg__KEY'} = {'content' => 'rba_BootCtrl_ScComCfg'};
    #print "DEBUG 3: " . Dumper(\%pushContent_h);
    conf_process::Push(
        "Port",
        ["rba_BootCtrl"],
        {
            'rba_BootCtrl__KEY' => {'content' => 'rba_BootCtrl'},
            'rba_BootCtrl_ScComCfg' => { %pushContent_h },
        },
        '/RB/RBA/rba_BootCtrl/EcucModuleDefs'
    );

    DebugPrint("---", "\n", "L2 T0");
}

#---------------------------------------------------------------------------------------------------
#
# GenerateReport
#
#---------------------------------------------------------------------------------------------------
sub GenerateReport
{
    my $summary_Ps = shift;                 # CORE-E, CORE-W summary
    my $signal_Pa = shift;                  # Signal array
    my $signal_ignore_Pa = shift;           # Ignored Signal array
    my $intSig_Pa = shift;                  # Internal Signal array
    my $intSig_ignore_Pa = shift;           # Ignored Internal Signal array
    my $pbDataSetInfo_Ph = shift;           # PostBuild Data Set hash
    my $machineDesc_Ph = shift;             # Machine description hash
    my $pinUsage_Ph = shift;                # Hash of used Signals per Pin resource

    my $scriptname_s = __PACKAGE__ . ".pm";
    my $strReport_s;
    my $ReportProblem_s = "";
    my $ReportInfo_s = "";
    my $ReportOverview_s = "";
    my $ReportDetailed_s = "";
    my $ReportPinConfig_s = "";

    my $pb_idx;                             # PB index
    my %pinHw_h;                            # Hash of HW Pin resources
    my %Signal_h;                           # Help hash holding the same data as $signal_Pa but ordered first after
                                            # Signal name (and not with PB index first)

    #-------------------------------------------------------------------------------------------------------------------
    # Generate Problem and Info list

    # Get list of problems
    foreach my $problem_Ph (sort { $a->{'PortPinHwConnector'} cmp $b->{'PortPinHwConnector'} ||
                                   $a->{'PbCfgIdx'} cmp $b->{'PbCfgIdx'} ||
                                   $a->{'Level'} cmp $b->{'Level'} } @problem_a)
    {
        if ($problem_Ph->{'Level'} =~ /INFO/)
        {
            $ReportInfo_s .= $problem_Ph->{'Message'} . "\n";
        }
        else
        {
            $ReportProblem_s .= $problem_Ph->{'Message'} . "\n";
        }
    }

    $ReportProblem_s = "<None>\n" if ($ReportProblem_s eq "");
    $ReportInfo_s = "<None>\n" if ($ReportInfo_s eq "");

    #-------------------------------------------------------------------------------------------------------------------
    # Generate Short Signal overview table

    my @TableData_a;
    my @Heading_a;
    my $pbSignal_Ph;

    # Add first part of table heading
    push(@Heading_a, "Signal", "Cust. Name");

    # Add names of PostBuild configurations to table heading
    foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        push(@Heading_a, $pbDataSetInfo_Ph->{$pb_idx});
    }

    # Add problem column
    push(@Heading_a, "Problems");

    # Add complete heading to table
    push(@TableData_a, [@Heading_a]);

    #
    # Build signal hash
    #

    # Loop over all PB configurations
    foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        # Get all signals in this PB configuration
        $pbSignal_Ph = \%{$signal_Pa->[$pb_idx]};
        # Loop over all signals
        foreach my $sigName_s (keys %$pbSignal_Ph)
        {
            # Add pointer to Pin Info Hash
            $Signal_h{$sigName_s}{$pb_idx} = $pbSignal_Ph->{$sigName_s};
        }
    }

    # Loop over signal hash
    foreach my $signal_s (sort keys %Signal_h)
    {
        my @RowData_a;
        my $pinInfo_Ph;

        # Add signal name to row
        push(@RowData_a, $signal_s);
        push(@RowData_a, "");   # Pre-init customer specific name

        # Prepare data row entry: Customer specific name
        # Loop over all PB configurations
        foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
        {
            my $CustName_s = "";
            $CustName_s = $Signal_h{$signal_s}{$pb_idx}{'PortPinCustSpecName'} if (defined $Signal_h{$signal_s}{$pb_idx});
            $CustName_s = "-" if ($CustName_s eq "");
            $pinInfo_Ph->{$pb_idx}{'CustSpecName'} = $CustName_s;
            if (!defined $pinInfo_Ph->{'All'}{'CustSpecName'})
            {
                $pinInfo_Ph->{'All'}{'CustSpecName'} = $CustName_s;
            }
            elsif ($pinInfo_Ph->{'All'}{'CustSpecName'} ne $CustName_s)
            {
                $pinInfo_Ph->{'All'}{'CustSpecName'} = "PB dependent";
            }
        }

        # Add customer specific name to row
        if ($pinInfo_Ph->{'All'}{'CustSpecName'} ne "PB dependent")
        {
            $RowData_a[1] = $pinInfo_Ph->{'All'}{'CustSpecName'};
        }
        else
        {
            my @CustName_a = ();
            foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
            {
                push(@CustName_a, $pinInfo_Ph->{$pb_idx}{'CustSpecName'});
            }
            $RowData_a[1] = join (" / ", @CustName_a);
        }
        $RowData_a[1] = "" if ($RowData_a[1] eq "-");

        # Add HwConnector per PB variant to row
        # Loop over all PB configurations
        foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
        {
            if (defined $Signal_h{$signal_s}{$pb_idx})
            {
                # Add Direction & HwConnector to row
                my $dir_s = $Signal_h{$signal_s}{$pb_idx}{'PortPinDirection'};
                $dir_s =~ s/^PORT_PIN_DIRECTION_//;
                my $hwConn_s = $Signal_h{$signal_s}{$pb_idx}{'PortPinHwConnector'};
                $hwConn_s =~ s/^PORT_//;
                push(@RowData_a, sprintf("%-3s  %s", $dir_s, $hwConn_s));
            }
            else
            {
                push(@RowData_a, "-");
            }
        }

        # Add Problem info
        # Loop over all PB configurations
        foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
        {
            if ( (defined $Signal_h{$signal_s}{$pb_idx}) && (defined $Signal_h{$signal_s}{$pb_idx}{'PortPinProblems'}) )
            {
                foreach my $problem_s (keys %{$Signal_h{$signal_s}{$pb_idx}{'PortPinProblems'}})
                {
                    $pinInfo_Ph->{'All'}{'Problems'}{$problem_s} = 0 if (!defined $pinInfo_Ph->{'All'}{'Problems'}{$problem_s});
                    $pinInfo_Ph->{'All'}{'Problems'}{$problem_s}++;
                }
            }
        }
        push(@RowData_a, join(", ", sort keys %{$pinInfo_Ph->{'All'}{'Problems'}}));

        # Add complete row to table
        push (@TableData_a, [@RowData_a])
    }

    $ReportOverview_s = GenerateASCIITable(\@TableData_a);

    #-------------------------------------------------------------------------------------------------------------------
    # Generate List of effective pin configuration

    my %pinList_h;

    # Build hash of available HW pins
    foreach my $padNr (keys %$machineDesc_Ph)
    {
        $pinHw_h{$machineDesc_Ph->{$padNr}{'HwConnector'}} = 1;
    }

    # Workaround for JDP until Device pin list is available
    my $numPinHw_s = keys %pinHw_h;
    my $numPinUsed_s = keys %$pinUsage_Ph;
    if ($numPinHw_s > $numPinUsed_s)
    {
        %pinList_h = %pinHw_h;
    }
    else
    {
        %pinList_h = %$pinUsage_Ph;
    }

    # Loop over all pins
    my $port_s = -1;
    my $portShort_s;
    foreach my $pin_s (sort keys %pinList_h)
    {
        #
        # Draw Port
        #
        $pin_s =~ /PORT_(\w+)_(\w+)/;
        my $pinPort_s = $1;
        my $pinShort_s = $2;
        my $pinAlt_s;
        # Detect next Port
        if ($pinPort_s ne $port_s)
        {
            $port_s = $pinPort_s;
            # Remove leading zero
            $portShort_s = $pinPort_s;
            $portShort_s =~ s/^0//;
            $ReportPinConfig_s .= <<"CONTENT";
|-------------|
  Port_$pinPort_s (P$pinPort_s)
|-------------|
       |
CONTENT
        }

        #
        # Draw Pin
        #

        # Remove leading zero
        $pinShort_s =~ s/^0//;
        $pinAlt_s = sprintf("%-7s", "(P$portShort_s.$pinShort_s)");
        if (! defined $pinUsage_Ph->{$pin_s})
        {
            # Draw unused pin
            $ReportPinConfig_s .= <<"CONTENT";
       |_ $pin_s $pinAlt_s - free
       |
CONTENT
        }
        else
        {
            # Draw used pin
            $ReportPinConfig_s .= <<"CONTENT";
       |_ $pin_s $pinAlt_s
CONTENT

            # Build pin info over all PB configurations
            my $pinInfo_Ph = {};                        # Anonymous hash for the Pin information
            my $infoPB_s = "";
            my $infoDir_s = "";

            # Loop over all PB configurations
            foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
            {
                # Build Pin info if defined in this PB variant
                if (defined $pinUsage_Ph->{$pin_s}{$pb_idx})
                {
                    BuildPinInfo($pinInfo_Ph, $pinUsage_Ph->{$pin_s}{$pb_idx}{'Init'}, $pb_idx);

                    # Generate passive signal info
                    my $dir_s = $pinInfo_Ph->{$pb_idx}{'01-Direction'};
                    my $passiveSig_s = "";
                    if ($dir_s =~ /^OUT/)
                    {
                        $passiveSig_s = " (passive IN)" if (scalar @{$pinUsage_Ph->{$pin_s}{$pb_idx}{'Input'}});
                    }
                    else
                    {
                        $passiveSig_s = " (passive OUT)" if (scalar @{$pinUsage_Ph->{$pin_s}{$pb_idx}{'Output'}});
                    }
                    if ($passiveSig_s ne "")
                    {
                        # Add passive signal info to Pin info hash
                        $dir_s .= $passiveSig_s;
                        $pinInfo_Ph->{$pb_idx}{'01-Direction'} = $dir_s;
                    }

                    # Generate passive signal names
                    my $sigName_s = $pinInfo_Ph->{$pb_idx}{'02-Signal'};
                    my $passiveSigName_s = "";
                    my @sigOut_a;
                    my @sigIn_a;
                    my @sigDirChangeable_a;
                    my @sigModeChangeable_a;
                    foreach my $pin_Ph (@{$pinUsage_Ph->{$pin_s}{$pb_idx}{'Output'}})
                    {
                        next if ($pin_Ph->{'PortPinShortName'} eq $sigName_s);
                        push(@sigOut_a, $pin_Ph->{'PortPinShortName'});
                        push(@sigDirChangeable_a, $pin_Ph->{'PortPinShortName'}) if ( (defined $pin_Ph->{'PortPinDirectionChangeable'}) && ($pin_Ph->{'PortPinDirectionChangeable'} == 1) );
                        push(@sigModeChangeable_a, $pin_Ph->{'PortPinShortName'}) if ( (defined $pin_Ph->{'PortPinModeChangeable'}) && ($pin_Ph->{'PortPinModeChangeable'} == 1) );
                    }
                    foreach my $pin_Ph (sort @{$pinUsage_Ph->{$pin_s}{$pb_idx}{'Input'}})
                    {
                        next if ($pin_Ph->{'PortPinShortName'} eq $sigName_s);
                        push(@sigIn_a, $pin_Ph->{'PortPinShortName'});
                        push(@sigDirChangeable_a, $pin_Ph->{'PortPinShortName'}) if ( (defined $pin_Ph->{'PortPinDirectionChangeable'}) && ($pin_Ph->{'PortPinDirectionChangeable'} == 1) );
                        push(@sigModeChangeable_a, $pin_Ph->{'PortPinShortName'}) if ( (defined $pin_Ph->{'PortPinModeChangeable'}) && ($pin_Ph->{'PortPinModeChangeable'} == 1) );
                    }
                    if (scalar @sigOut_a + scalar @sigIn_a)
                    {
                        my @passiveSigName_a;
                        push(@passiveSigName_a, "Out: " . join(", ", sort @sigOut_a)) if (scalar @sigOut_a);
                        push(@passiveSigName_a, "In: " . join(", ", sort @sigIn_a)) if (scalar @sigIn_a);
                        $passiveSigName_s = " (" . join(", ", @passiveSigName_a) . ")";
                    }
                    if ($passiveSigName_s ne "")
                    {
                        # Add passive signal names to Pin info hash
                        $pinInfo_Ph->{$pb_idx}{'02-Signal'} .= $passiveSigName_s;

                        # If direction is not changeable, check if a passive Signal is direction changeable
                        if ( ($pinInfo_Ph->{$pb_idx}{'01-Direction'} !~ / (changeable)/) && (scalar @sigDirChangeable_a) )
                        {
                            # Add direction changeable info
                            my $dirChangeable_s = " (changeable via: " . join(", ", @sigDirChangeable_a) . ")";
                            $pinInfo_Ph->{$pb_idx}{'01-Direction'} =~ s/(IN|OUT)(.*)/$1$dirChangeable_s$2/;
                        }

                        # If mode is not changeable, check if a passive Signal is mode changeable
                        if ( ($pinInfo_Ph->{$pb_idx}{'05-Mode initial'} !~ / (changeable)/) && (scalar @sigModeChangeable_a) )
                        {
                            # Add mode changeable info
                            $pinInfo_Ph->{$pb_idx}{'05-Mode initial'} .= " (changeable via: " . join(", ", @sigModeChangeable_a) . ")";
                        }
                    }
                }
            }


            # Determine which tags of this pin are PB dependent
            # 1. Accumulate common information
            foreach my $infoPBidx_s (sort keys %$pinInfo_Ph)
            {
                foreach my $infoKey_s (keys %{$pinInfo_Ph->{$infoPBidx_s}})
                {
                    my $infoVal_s = $pinInfo_Ph->{$infoPBidx_s}{$infoKey_s};
                    if (!defined $pinInfo_Ph->{'All'}{$infoKey_s}{$infoVal_s})
                    {
                        $pinInfo_Ph->{'All'}{$infoKey_s}{$infoVal_s} = 1;
                    }
                    else
                    {
                        $pinInfo_Ph->{'All'}{$infoKey_s}{$infoVal_s}++;
                    }
                }
            }
            # 2. Consolidate common information
            my $numAllPBvariants_s = keys %$pbDataSetInfo_Ph;
            foreach my $infoKey_s (keys %{$pinInfo_Ph->{'All'}})
            {
                foreach my $infoVal_s (keys %{$pinInfo_Ph->{'All'}{$infoKey_s}})
                {
                    delete $pinInfo_Ph->{'All'}{$infoKey_s}{$infoVal_s} if ($pinInfo_Ph->{'All'}{$infoKey_s}{$infoVal_s} < $numAllPBvariants_s)
                }
                if (scalar keys %{$pinInfo_Ph->{'All'}{$infoKey_s}} == 0)
                {
                    delete $pinInfo_Ph->{'All'}{$infoKey_s};
                }
                else
                {
                    # Convert hash value into string
                    my @infoVal_a = keys %{$pinInfo_Ph->{'All'}{$infoKey_s}};
                    my $infoVal_s = "@infoVal_a";
                    delete $pinInfo_Ph->{'All'}{$infoKey_s};
                    $pinInfo_Ph->{'All'}{$infoKey_s} = $infoVal_s;
                }
            }

            # Generate intermediate processing info how many tags are PB specific
            my %PBvariants_h;
            # Loop over all PB variants of this (init) Signal
            foreach my $infoPBidx_s (keys %$pinInfo_Ph)
            {
                next if ($infoPBidx_s eq "All");
                foreach my $infoKey_s (keys %{$pinInfo_Ph->{$infoPBidx_s}})
                {
                    if (!defined $pinInfo_Ph->{'All'}{$infoKey_s})
                    {
                        # Set key if PB specific tag exists
                        $PBvariants_h{$infoPBidx_s}{$infoKey_s} = 1;
                    }
                }
            }
            my $numCommonKeys_s = 0;
            $numCommonKeys_s = keys %{$pinInfo_Ph->{'All'}} if (defined $pinInfo_Ph->{'All'});
            my $numPBvariants_s = (keys %PBvariants_h);

            # Build pin info part equal for all PB variants
            if ($numCommonKeys_s > 0)
            {
                my $infoPBidx_s = "All";
                if ($numPBvariants_s)
                {
                    $ReportPinConfig_s .= <<"CONTENT";
       |       |_ valid for ALL PB variants
CONTENT
                }
                foreach my $infoKey_s (sort keys %{$pinInfo_Ph->{'All'}})
                {
                    # Skip tags not relevant for this signal
                    next if (SkipTag(\$infoKey_s, $pinInfo_Ph, $infoPBidx_s));
                    next if ($infoKey_s eq '06-Mode change List');
                    next if ($infoKey_s eq '11-Register');

                    # Print current tag
                    $infoKey_s =~ /-(.+)$/;
                    my $xKey_s = "$1:";
                    my $xString_s = sprintf("%-20s %s", $xKey_s, $pinInfo_Ph->{$infoPBidx_s}{$infoKey_s});
                    if ($numPBvariants_s)
                    {
                    $ReportPinConfig_s .= <<"CONTENT";
       |       |       |_ $xString_s
CONTENT
                    }
                    else
                    {
                    $ReportPinConfig_s .= <<"CONTENT";
       |               |_ $xString_s
CONTENT
                    }
                }
            }

            # Insert empty line
            if ($numPBvariants_s)
            {
                $ReportPinConfig_s .= <<"CONTENT";
       |       |
CONTENT
            }
            else
            {
                $ReportPinConfig_s .= <<"CONTENT";
       |
CONTENT
            }

            # Build pin info part for each PB variant
            foreach my $infoPBidx_s (sort keys %PBvariants_h)
            {
                next if ($infoPBidx_s eq "All");
                $ReportPinConfig_s .= <<"CONTENT";
       |       |_ valid for PB variant [ $pbDataSetInfo_Ph->{$infoPBidx_s} ]
CONTENT
                $numPBvariants_s--;
                foreach my $infoKey_s (sort keys %{$PBvariants_h{$infoPBidx_s}})
                {
                    # Skip tags not relevant for this signal
                    next if (SkipTag(\$infoKey_s, $pinInfo_Ph, $infoPBidx_s));
                    next if ($infoKey_s eq '06-Mode change List');
                    next if ($infoKey_s eq '11-Register');

                    # Print current tag
                    $infoKey_s =~ /-(.+)$/;
                    my $xKey_s = "$1:";
                    my $xString_s = sprintf("%-20s %s", $xKey_s, $pinInfo_Ph->{$infoPBidx_s}{$infoKey_s});
                    if ($numPBvariants_s)
                    {
                        $ReportPinConfig_s .= <<"CONTENT";
       |       |       |_ $xString_s
CONTENT
                    }
                    else
                    {
                        $ReportPinConfig_s .= <<"CONTENT";
       |               |_ $xString_s
CONTENT
                    }
                }

                # Insert empty line
                if ($numPBvariants_s)
                {
                    $ReportPinConfig_s .= <<"CONTENT";
       |       |
CONTENT
                }
                else
                {
                    $ReportPinConfig_s .= <<"CONTENT";
       |
CONTENT
                }
            }

        }
    }
    $ReportPinConfig_s .= <<"CONTENT";
 ______|______
CONTENT

    #-------------------------------------------------------------------------------------------------------------------
    # Generate Detailed Signal overview list

    # Loop over all PB configurations
    foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        # Add also ignored signal to the pinUsage Hash
        # (in order to be able to list them in the Detailed Signal overview list)

        # Get all ignored signals in this PB configuration
        $pbSignal_Ph = \%{$signal_ignore_Pa->[$pb_idx]};
        # Loop over all ignored signals
        foreach my $sigName_s (keys %$pbSignal_Ph)
        {
            if ($pbSignal_Ph->{$sigName_s}{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_IN/)
            {
                push(@{$pinUsage_Ph->{$pbSignal_Ph->{$sigName_s}{'PortPinHwConnector'}}{$pb_idx}{'Input'}}, $pbSignal_Ph->{$sigName_s});
            }
            else
            {
                push(@{$pinUsage_Ph->{$pbSignal_Ph->{$sigName_s}{'PortPinHwConnector'}}{$pb_idx}{'Output'}}, $pbSignal_Ph->{$sigName_s});
            }
        }

        $ReportDetailed_s .= "\nSignal information for PB variant [ $pbDataSetInfo_Ph->{$pb_idx} ]\n";
        foreach my $pin_s (sort keys %$pinUsage_Ph)
        {
            if (defined $pinUsage_Ph->{$pin_s}{$pb_idx})
            {
                my @sigList_a;
                push(@sigList_a, @{$pinUsage_Ph->{$pin_s}{$pb_idx}{'Output'}}) if (defined @{$pinUsage_Ph->{$pin_s}{$pb_idx}{'Output'}});
                push(@sigList_a, sort { SortByPortPin } @{$pinUsage_Ph->{$pin_s}{$pb_idx}{'Input'}}) if (defined @{$pinUsage_Ph->{$pin_s}{$pb_idx}{'Input'}});
                foreach my $sig_Ph (@sigList_a)
                {
                    my $pinInfo_Ph = {};
                    BuildPinInfo($pinInfo_Ph, $sig_Ph, $pb_idx);

                    foreach my $infoKey_s (sort keys %{$pinInfo_Ph->{$pb_idx}})
                    {
                        # Skip tags not relevant for this signal
                        next if (SkipTag(\$infoKey_s, $pinInfo_Ph, $pb_idx));
                        next if ($infoKey_s eq '02-Signal');

                        if ($infoKey_s eq '01-Direction')
                        {
                            if (exists $signal_ignore_Pa->[$pb_idx]{$sig_Ph->{'PortPinShortName'}})
                            {
                                $ReportDetailed_s .= sprintf('-'x100 . "\n" .
                                                             "%s             %-16s           Ignored Signal: %s\n",
                                                             $sig_Ph->{'PortPinHwConnector'},
                                                             $pinInfo_Ph->{$pb_idx}{$infoKey_s},
                                                             $sig_Ph->{'PortPinShortName'});
                            }
                            else
                            {
                                $ReportDetailed_s .= sprintf('-'x100 . "\n" .
                                                             "%s             %-16s                   Signal: %s\n",
                                                             $sig_Ph->{'PortPinHwConnector'},
                                                             $pinInfo_Ph->{$pb_idx}{$infoKey_s},
                                                             $sig_Ph->{'PortPinShortName'});
                            }
                        }
                        else
                        {
                            # Print current tag
                            $infoKey_s =~ /-(.+)$/;
                            my $xKey_s = "$1:";
                            $ReportDetailed_s .= sprintf("    %-20s %s\n", $xKey_s, $pinInfo_Ph->{$pb_idx}{$infoKey_s});
                        }
                    }
                }
            }
        }
        foreach my $multiplexer_s (sort keys %{$intSig_Pa->[$pb_idx]})
        {
            my $intSig_Ph = $intSig_Pa->[$pb_idx]{$multiplexer_s};
            $intSig_Ph->{'PortMuxSource'} =~ /MSCR(\d+)/;
            my $function_s = $intSig_Ph->{'PortMuxFunction'};
            my $register_s = "SIUL.MSCR[$1] ($function_s)";
            $ReportDetailed_s .= sprintf('-'x100 . "\n" .
                                         "%-22s %-16s              Mux Target: %s\n",
                                         $intSig_Ph->{'PortMuxSource'},
                                         $intSig_Ph->{'PortMuxFunction'},
                                         $multiplexer_s);
            $ReportDetailed_s .= sprintf("    %-20s %s\n", "Signal Desc", $intSig_Ph->{'PortMuxSignalDesc'});
            $ReportDetailed_s .= sprintf("    %-20s %s\n", "Register", $register_s);
            $ReportDetailed_s .= sprintf("    %-20s %s\n", "FileRef", $intSig_Ph->{'PortIntReq_FileRef'});
        }
        foreach my $multiplexer_s (sort keys %{$intSig_ignore_Pa->[$pb_idx]})
        {
            my $intSig_Ph = $intSig_ignore_Pa->[$pb_idx]{$multiplexer_s};
            $intSig_Ph->{'PortMuxSource'} =~ /MSCR(\d+)/;
            my $function_s = $intSig_Ph->{'PortMuxFunction'};
            my $register_s = "SIUL.MSCR[$1] ($function_s)";
            $ReportDetailed_s .= sprintf('-'x100 . "\n" .
                                         "%-22s %-21s Ignored Mux Target: %s\n",
                                         $intSig_Ph->{'PortMuxSource'},
                                         $intSig_Ph->{'PortMuxFunction'},
                                         $multiplexer_s);
            $ReportDetailed_s .= sprintf("    %-20s %s\n", "Signal Desc", $intSig_Ph->{'PortMuxSignalDesc'});
            $ReportDetailed_s .= sprintf("    %-20s %s\n", "Register", $register_s);
            $ReportDetailed_s .= sprintf("    %-20s %s\n", "FileRef", $intSig_Ph->{'PortIntReq_FileRef'});
        }
    }

    $strReport_s .= <<EOT;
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



Report file for the Port MCAL
====================================================================================================
(auto generated by configuration script $scriptname_s)
$$summary_Ps

Errors and Warnings:
====================

$ReportProblem_s

Infos:
======

$ReportInfo_s

Short Signal overview:
======================

(alphabetically sorted)
$ReportOverview_s

Detailed Channel overview:
==========================

(sorted by HwConnector)
$ReportDetailed_s

Effective pin configuration overview:
=====================================

$ReportPinConfig_s
EOT

    conf_process::GenerateFile($path_report_s . $reportFileName_s, $strReport_s);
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

#---------------------------------------------------------------------------------------------------
#
# Validate
#
#---------------------------------------------------------------------------------------------------
## @fn array Validate($integer)
# This routine delegates the validation of the port pin configuration to a device specific routine
#
# @param [IN] Parameter array for routing to device specific routine
# @return Void
sub Validate
{
    my $machineSubType_Ps = $_[0];
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    for ($$machineSubType_Ps)
    {
        if    (/IFX_UC1_/)
        {
            Port_IfxDev::Validate(@_);
        }
        elsif (/(JDP|ST)_UC1_/)
        {
            Port_JdpDev::Validate(@_);
        }
        else
        {
            conf_process::Exit(
                "#\n" .
                "# ERROR Port in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Machine Type $$machineSubType_Ps is not supported\n" .
                "#\n");
        }
    }
}

#---------------------------------------------------------------------------------------------------
#
# GetValidModeList
#
#---------------------------------------------------------------------------------------------------
## @fn array GetValidModeList($machine_Ph, $direction_s, $mode_Ps)
# Helper function called by Validate()
#
# @param [IN] Pointer to BGA Pin in Machine description hash
# @param [IN] Port Pin Direction
# @param [IN] (Optional) Reference to configured mode
# @return Reference to list of valid modes
sub GetValidModeList
{
    my $machine_Ph = shift;
    my $direction_s = shift;
    my $mode_Ps = shift;

    my $modeDirValidList_s = "";

    if (scalar keys %{$machine_Ph->{$direction_s}} > 0)
    {
        my @tmpValidMode_a;
        if ($direction_s eq "Output")
        {
            my $altMuxMode_s = $1 if (defined $mode_Ps && $$mode_Ps =~ m/^PORT_PIN_MODE_OUTPUT_(ALT\d+)/);
            @tmpValidMode_a = map {
                                    uc(sprintf("%-28s", "PORT_PIN_MODE_" . $direction_s . "_" . $_) .
                                       "(ALT" . join(", ALT", values(%{$machine_Ph->{$direction_s}{$_}})) . ")" .
                                       " [" . join(", ", keys(%{$machine_Ph->{$direction_s}{$_}})) . "]")
                                  } keys(%{$machine_Ph->{$direction_s}});
            if (defined $altMuxMode_s)
            {
                # Find line with matching ALTx value
                my @grepList_a = grep(/ALT$altMuxMode_s/, @tmpValidMode_a);
                $$mode_Ps = $grepList_a[0];
                # Remove part after Port pin mode name
                $$mode_Ps =~ s/(\w+) .*/$1/;
            }
        }
        else
        {
            # No multiplexer settings for IFX input pins
            @tmpValidMode_a = map {
                                    uc(sprintf("%-28s", "PORT_PIN_MODE_" . $direction_s . "_" . $_) .
                                       "[" . $machine_Ph->{$direction_s}{$_} . "]")
                                  } keys(%{$machine_Ph->{$direction_s}});
        }
        $modeDirValidList_s .= "#     " . join("\n#     ", @tmpValidMode_a) . "\n";
    }
    else
    {
        $modeDirValidList_s = "<no $direction_s modes>";
    }
    return \$modeDirValidList_s;
}

#---------------------------------------------------------------------------------------------------
#
# GetBestMatchingMuxFunctionName
#
#---------------------------------------------------------------------------------------------------
## @fn scalar GetBestMatchingMuxFunctionName($pin_Ph, \@validMode_a)
# Helper function called by Validate()
# Heuristic algorithm will select one Mode function based on PortPinModeFunction tag & Pin Shortname
#
# @param [IN] Pointer to Pin hash
# @param [IN] Reference to array of valid Mode functions for the selected Output mode of this pin
# @return Best matching Mode function name
sub GetBestMatchingMuxFunctionName
{
    my $pin_Ph = shift;                                         # PortPin hash
    my $functionName_Pa = shift;                                # Array of Multiplexer function names

    my $pinModeFunction_s = $pin_Ph->{'PortPinModeFunction'};   # PortPinModeFunction for 1st comparison
    my $pinShortName_s = $pin_Ph->{'PortPinShortName'};         # PortPinShortName for 2nd comparison
    my $maxRatedFunction_s = @$functionName_Pa[0];              # Store best matching function name
    my $maxRatedValue_s = -1;                                   # Store max rated score

    my $arrayPos_s;
    my $idx_s;

    my @pinShortName_a;
    my @pinModeFunction_a;

    my %result_h;

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];  # Parent % Self function name

    # Split ShortName and PinModeFunction by '_' (sorted last part first)
    @pinShortName_a = reverse(split('_', $pinShortName_s));
    if (defined $pinModeFunction_s)
    {
        @pinModeFunction_a = reverse(split('_', $pinModeFunction_s));
    }

    # bypass rating in case PortPinRbModeFunction has an exact match
    # -> overcome a problem where PortPinRbModeFunction = MSC0_FCLN leads to a selection of MSC0_FCLND below
    if ((defined $pinModeFunction_s) && ($pinModeFunction_s ne ""))
    {
        # loop over all available function modes (alternate functions) of the current pin and direction
        foreach my $mode_s (@{$functionName_Pa})
        {
            # if an exact match is found ...
            if ($pinModeFunction_s eq $mode_s)
            {
                # ... return that match
                return($mode_s);
            }
        }
    }

    # Evaluate ShortName <=> FunctionName
    # Loop over all possible function names
    foreach $arrayPos_s (0..$#{$functionName_Pa})
    {
        $idx_s = 0;
        # Loop over all parts of ShortName (beginning from the end, due to the reverse operation)
        foreach my $subStr_s (@pinShortName_a)
        {
            if ($functionName_Pa->[$arrayPos_s] =~ /$subStr_s/i)
            {
                $result_h{$arrayPos_s}{'ShortName'} = 0 if (!defined $result_h{$arrayPos_s}{'ShortName'});
                # Add rating points for each substring match depending on the index of the substring
                $result_h{$arrayPos_s}{'ShortName'} += (($idx_s + 1) * 10);
            }
            $idx_s++;
        }
    }

    # Evaluate PinModeFunction <=> FunctionName
    # Loop over all possible function names
    foreach $arrayPos_s (0..$#{$functionName_Pa})
    {
        # Loop over all parts of ShortName (beginning from the end, due to the reverse operation)
        foreach my $subStr_s (@pinModeFunction_a)
        {
            if ($functionName_Pa->[$arrayPos_s] =~ /$subStr_s/i)
            {
                $result_h{$arrayPos_s}{'PinModeFunction'} = 0 if (!defined $result_h{$arrayPos_s}{'PinModeFunction'});
                # Add rating points for each substring match depending on the index of the substring
                $result_h{$arrayPos_s}{'PinModeFunction'} += (($idx_s + 1) * 100);
            }
        }
    }

    # Select the pin mode function which gained the highest rating
    foreach $arrayPos_s (keys %result_h)
    {
        if (defined $result_h{$arrayPos_s}{'ShortName'})
        {
            if ($result_h{$arrayPos_s}{'ShortName'} > $maxRatedValue_s)
            {
                $maxRatedValue_s = $result_h{$arrayPos_s}{'ShortName'};
                $maxRatedFunction_s = @$functionName_Pa[$arrayPos_s];
            }
        }
        if (defined $result_h{$arrayPos_s}{'PinModeFunction'})
        {
            if ($result_h{$arrayPos_s}{'PinModeFunction'} > $maxRatedValue_s)
            {
                $maxRatedValue_s = $result_h{$arrayPos_s}{'PinModeFunction'};
                $maxRatedFunction_s = @$functionName_Pa[$arrayPos_s];
            }
        }
    }

    if ( (scalar @$functionName_Pa > 1) && ($maxRatedValue_s == -1) )
    {
        # Ambiguous mode function selection
        # Update Problem array
        my $problemLevel_s = 'WARN Port #W25';
        my %problem_h =
        (
            'Level' => $problemLevel_s,
            'Message' => "#\n" .
                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Ambiguous multiplexer mode function selection!\n" .
                "#     $maxRatedFunction_s\n" .
                "#\n" .
                "#   Available functions are:\n" .
                "#     " . join("\n#     ", @$functionName_Pa) . "\n" .
                "#\n" .
                "#   Either PortPinShortName should reflect desired pin mode function\n" .
                "#   Or use tag PortPinRbModeFunction to savely select a function out of these ambiguous Modes!\n" .
                "#\n" .
                "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                "#\n" .
                "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                "#\n",
            'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
            'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
            'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
            'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
        );
        push(@Port_EcucProc::problem_a, \%problem_h);
    }

    return $maxRatedFunction_s;
}

#---------------------------------------------------------------------------------------------------
#
# Calculate
#
#---------------------------------------------------------------------------------------------------
## @fn array Calculate($integer)
# This routine delegates the calculation of the SFR register values to a device specific routine
#
# @param [IN] Parameter array for routing to device specific routine
# @return Reference to Port SFR Register Value Table
sub Calculate
{
    my $machineSubType_Ps = $_[0];

    my $regTable_Pa;                        # Pointer to Register value table
    my $pinUsage_Ph;                        # Hash of used Signals per Pin resource
    my $bootCtrlForward_Ph;                 # BootCtrl Forward information hash

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    for ($$machineSubType_Ps)
    {
        if    (/IFX_UC1_/)
        {
            ($regTable_Pa, $pinUsage_Ph, $bootCtrlForward_Ph) = Port_IfxDev::Calculate(@_);
        }
        elsif (/(JDP|ST)_UC1_/)
        {
            ($regTable_Pa, $pinUsage_Ph, $bootCtrlForward_Ph) = Port_JdpDev::Calculate(@_);
        }
        else
        {
            # Machine type not supported
        }
    }
    return ($regTable_Pa, $pinUsage_Ph, $bootCtrlForward_Ph);
}

#---------------------------------------------------------------------------------------------------
#
# GetInitSignal
#
#---------------------------------------------------------------------------------------------------
# Returns one out of possibly multiple signal's using one HwPin depending on Init priority
# ( General problem: Effective configuration should be visible when looking at the configuration of a single signal
#                    This means no warning/info message only when BidirIn or BidirOut is applied to every signal
#                    using the same port pin
#  General rule:     - Output wins over input but generates Info message
#                    - BidirIn only effective when applied to all signals using this port pin
#                    - BidirOut not applied to all signals (Input & Output) generates Info message)
#  Init priority:    Bidir, Output, Input
sub GetInitSignal
{
    my $hwPinInfo_Ph = shift;               # Container for all signal's using one HwPin

    my $pin_Ph;                             # Pointer into Pin info hash
    my $numInSig_s = 0;                     # Number of Input signals
    my $numOutSig_s = 0;                    # Number of Output signals
    my $numSig_s;
    my $bidirIn = 0;
    my $bidirInPin_Ph = undef;
    my $bidirInAckPin_Ph = undef;
    my @bidirInMissing_a;
    my @bidirInAckMissing_a;
    my $bidirOut = 0;
    my $bidirOutPin_Ph = undef;
    my $bidirOutAck = 0;
    my $bidirOutAckPin_Ph = undef;
    my @bidirOutAckMissing_a;
    # (NOTE: Intended difference between device families)
    my %passiveSig_h;                       # Passive signals are returned via this hash

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];  # Parent % Self function name

    # Prefill hash of passive signals with all signals using this HW pin
    foreach $pin_Ph (@{$hwPinInfo_Ph->{'Input'}}, @{$hwPinInfo_Ph->{'Output'}})
    {
        $passiveSig_h{$pin_Ph->{'PortPinShortName'}} = $pin_Ph;
    }

    $numInSig_s = scalar(@{$hwPinInfo_Ph->{'Input'}}) if (defined($hwPinInfo_Ph->{'Input'}));
    $numOutSig_s = scalar(@{$hwPinInfo_Ph->{'Output'}}) if (defined($hwPinInfo_Ph->{'Output'}));
    $numSig_s = $numInSig_s + $numOutSig_s;

    # Search for BidirIn and BidirOut Signal pairs
    foreach $pin_Ph (sort { SortByPortPin } @{$hwPinInfo_Ph->{'Input'}})
    {
        # Search for Bidir_In setting
        if (defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BIDIR_INIT_INPUT'}))
        {
            $bidirIn++;
            $bidirInPin_Ph = $pin_Ph;
        }
        else
        {
            push(@bidirInMissing_a, $pin_Ph)
        }

        # Search for Bidir_Out acknowledge setting
        if (defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BIDIR_INIT_OUTPUT'}))
        {
            $bidirOutAck++;
            $bidirOutAckPin_Ph = $pin_Ph;
        }
        else
        {
            push(@bidirOutAckMissing_a, $pin_Ph)
        }
    }

    foreach $pin_Ph (@{$hwPinInfo_Ph->{'Output'}})
    {
        # Search for Bidir_Out setting
        if (defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BIDIR_INIT_OUTPUT'}))
        {
            $bidirOut++;
            $bidirOutPin_Ph = $pin_Ph;
        }

        # Search for Bidir_In acknowledge setting
        if (defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BIDIR_INIT_INPUT'}))
        {
            $bidirInAckPin_Ph = $pin_Ph;
        }
        else
        {
            push(@bidirInAckMissing_a, $pin_Ph)
        }
    }

    # Check if BidirOut Tag is missing on an Input signal
    if ( ($bidirOut > 0) && (($bidirOutAck < $numInSig_s) || ($numInSig_s == 0)) )
    {
        $pin_Ph = $bidirOutPin_Ph;
        # Update Problem array
        my $problemLevel_s = 'INFO Port #I02';
        my $message_s = "#\n" .
                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Notification that Feature tag BidirOut for Output signal \"$pin_Ph->{'PortPinShortName'}\"\n" .
                "#   is configured but not applied to all Input signals of this pin!\n" .
                "#\n" .
                "#   BidirOut configuration missing on the following $pin_Ph->{'PortPinHwConnector'} Input signals:\n";
        foreach my $sigPin_Ph (@bidirOutAckMissing_a)
        {
            $message_s .= "#\n" .
                "#     * Signal \"$sigPin_Ph->{'PortPinShortName'}\"\n" .
                "#          --> PortConfigSet       \"$sigPin_Ph->{'PbCfgShortName'}\"\n" .
                "#              +--> PortContainer  \"$sigPin_Ph->{'PortContainerShortName'}\"\n" .
                "#\n" .
                "#       configuration file: $sigPin_Ph->{'PortContainer_FileRef'}\n" .
                "#       module description: $sigPin_Ph->{'PortContainer_Module'}\n";
        }
        if ($numInSig_s == 0)   # or: (scalar @bidirOutAckMissing_a == 0)
        {
            $message_s .= "#   <no Input configured>\n";
        }
        $message_s .= "#\n" .
                "#\n" .
                "#   BidirOut signal configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" in\n" .
                "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                "#\n" .
                "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                "#\n";

        my %problem_h =
        (
            'Level' => $problemLevel_s,
            'Message' => $message_s,
            'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
            'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
            'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
            'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
        );
        push(@Port_EcucProc::problem_a, \%problem_h);
    }

    # Check if BidirOut Tag is missing on the Output signal
    if ( ($bidirOut == 0) && defined($bidirOutAckPin_Ph) )
    {
        $pin_Ph = $bidirOutAckPin_Ph;
        # Update Problem array
        my $problemLevel_s = 'INFO Port #I03';
        my $message_s = "#\n" .
                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Notification that Feature tag BidirOut for Input signal \"$pin_Ph->{'PortPinShortName'}\"\n" .
                "#   is configured but not applied to the Output signal of this pin!\n" .
                "#\n" .
                "#   Configured Output signal for $pin_Ph->{'PortPinHwConnector'}:\n";
        foreach my $sigPin_Ph (@{$hwPinInfo_Ph->{'Output'}})
        {
            $message_s .= "#\n" .
                "#     * Signal \"$sigPin_Ph->{'PortPinShortName'}\"\n" .
                "#          --> PortConfigSet       \"$sigPin_Ph->{'PbCfgShortName'}\"\n" .
                "#              +--> PortContainer  \"$sigPin_Ph->{'PortContainerShortName'}\"\n" .
                "#\n" .
                "#       configuration file: $sigPin_Ph->{'PortContainer_FileRef'}\n" .
                "#       module description: $sigPin_Ph->{'PortContainer_Module'}\n";
        }
        if (scalar @{$hwPinInfo_Ph->{'Output'}} == 0)
        {
            $message_s .= "#   <none>\n";
        }
        $message_s .= "#\n" .
                "#\n" .
                "#   BidirOut signal configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" in\n" .
                "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                "#\n" .
                "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                "#\n";

        my %problem_h =
        (
            'Level' => $problemLevel_s,
            'Message' => $message_s,
            'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
            'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
            'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
            'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
        );
        push(@Port_EcucProc::problem_a, \%problem_h);
    }

    # Check if BidirIn Tag is missing on the Output signal
    if ( ($bidirIn > 0) && !defined($bidirInAckPin_Ph) )
    {
        # BidirIn must be applied to all signals using this port pin
        # -> Don't allow partly configured BiDirIn situation
        $bidirIn = 0;
        $pin_Ph = $bidirInPin_Ph;
        # Update Problem array
        my $problemLevel_s = 'WARN Port #W07';
        my $message_s = "#\n" .
                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Notification that Feature tag BidirIn for Input signal \"$pin_Ph->{'PortPinShortName'}\"\n" .
                "#   is only effective when also applied to the Output signal of this pin!\n" .
                "#\n" .
                "#   BidirIn configuration missing on the $pin_Ph->{'PortPinHwConnector'} Output signal:\n";
        foreach my $sigPin_Ph (@bidirInAckMissing_a)
        {
            $message_s .= "#\n" .
                "#     * Output signal \"$sigPin_Ph->{'PortPinShortName'}\"\n" .
                "#          --> PortConfigSet       \"$sigPin_Ph->{'PbCfgShortName'}\"\n" .
                "#              +--> PortContainer  \"$sigPin_Ph->{'PortContainerShortName'}\"\n" .
                "#\n" .
                "#       configuration file: $sigPin_Ph->{'PortContainer_FileRef'}\n" .
                "#       module description: $sigPin_Ph->{'PortContainer_Module'}\n";
        }
        if (scalar @bidirInAckMissing_a == 0)
        {
            $message_s .= "#   <no Output configured>\n";
        }
        $message_s .= "#\n" .
                "#\n" .
                "#   BidirIn signal configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" in\n" .
                "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                "#\n" .
                "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                "#\n";

        my %problem_h =
        (
            'Level' => $problemLevel_s,
            'Message' => $message_s,
            'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
            'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
            'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
            'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
        );
        push(@Port_EcucProc::problem_a, \%problem_h);
    }

    # Check if BidirIn Tag is missing on the Input signal
    if ( (($bidirIn == 0) || ($bidirIn < $numInSig_s)) && defined($bidirInAckPin_Ph) )
    {
        # BidirIn must be applied to all signals using this port pin
        # -> Don't allow partly configured BiDirIn situation
        $bidirIn = 0;
        $pin_Ph = $bidirInAckPin_Ph;
        # Update Problem array
        my $problemLevel_s = 'WARN Port #W08';
        my $message_s = "#\n" .
                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Notification that Feature tag BidirIn for Output signal \"$pin_Ph->{'PortPinShortName'}\"\n" .
                "#   is only effective when also applied to all Input signals of this pin!\n" .
                "#\n" .
                "#   BidirIn configuration missing on the following $pin_Ph->{'PortPinHwConnector'} Input signals:\n";
        foreach my $sigPin_Ph (@bidirInMissing_a)
        {
            $message_s .= "#\n" .
                "#     * Signal \"$sigPin_Ph->{'PortPinShortName'}\"\n" .
                "#          --> PortConfigSet       \"$sigPin_Ph->{'PbCfgShortName'}\"\n" .
                "#              +--> PortContainer  \"$sigPin_Ph->{'PortContainerShortName'}\"\n" .
                "#\n" .
                "#       configuration file: $sigPin_Ph->{'PortContainer_FileRef'}\n" .
                "#       module description: $sigPin_Ph->{'PortContainer_Module'}\n";
        }
        if (scalar @{$hwPinInfo_Ph->{'Input'}} == 0)
        {
            $message_s .= "#   <no Input configured>\n";
        }
        $message_s .= "#\n" .
                "#   BidirIn signal configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" in\n" .
                "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                "#\n" .
                "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                "#\n";

        my %problem_h =
        (
            'Level' => $problemLevel_s,
            'Message' => $message_s,
            'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
            'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
            'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
            'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
        );
        push(@Port_EcucProc::problem_a, \%problem_h);
    }

    # Check for conflicting BidirIn & BidirOut Tags
    if ( ($bidirIn > 0) && ($bidirOut > 0) )
    {
        $bidirIn = 0;
        $bidirOut = 0;
        $pin_Ph = $bidirInPin_Ph;
        # Update Problem array
        my $problemLevel_s = 'WARN Port #W09';
        my $message_s = "#\n" .
                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Remove conflicting Feature tags BidirIn and BidirOut for signals on \"$pin_Ph->{'PortPinHwConnector'}\"!\n" .
                "#\n" .
                "#   BidirIn configuration found for:\n";
                "#     * Input signal \"$bidirInPin_Ph->{'PortPinShortName'}\"\n" .
                "#          --> PortConfigSet       \"$bidirInPin_Ph->{'PbCfgShortName'}\"\n" .
                "#              +--> PortContainer  \"$bidirInPin_Ph->{'PortContainerShortName'}\"\n" .
                "#\n" .
                "#       configuration file: $bidirInPin_Ph->{'PortContainer_FileRef'}\n" .
                "#       module description: $bidirInPin_Ph->{'PortContainer_Module'}\n" .
                "#\n" .
                "#   BidirOut configuration found for:\n";
                "#     * Output signal \"$bidirOutPin_Ph->{'PortPinShortName'}\"\n" .
                "#          --> PortConfigSet       \"$bidirOutPin_Ph->{'PbCfgShortName'}\"\n" .
                "#              +--> PortContainer  \"$bidirOutPin_Ph->{'PortContainerShortName'}\"\n" .
                "#\n" .
                "#       configuration file: $bidirOutPin_Ph->{'PortContainer_FileRef'}\n" .
                "#       module description: $bidirOutPin_Ph->{'PortContainer_Module'}\n" .
                "#\n";

        my %problem_h =
        (
            'Level' => $problemLevel_s,
            'Message' => $message_s,
            'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
            'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
            'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
            'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
        );
        push(@Port_EcucProc::problem_a, \%problem_h);
    }

    # --------------------------------------------------------------------------------------------------------------
    # Determine Init signal

    # Priority 1: Prefer BidirIn config
    if ($bidirIn)
    {
        $pin_Ph = $bidirInPin_Ph;
        Port_EcucProc::DebugPrint("[$pin_Ph->{'PbCfgIdx'}] Init $pin_Ph->{'PortPinHwConnector'} as Bidir_In Input for $pin_Ph->{'PortPinShortName'}", "(In $numInSig_s/Out $numOutSig_s)", "L3 T0") if ($numSig_s > 1);
    }
    # Priority 2: Prefer BidirOut over Output
    elsif ($bidirOut)
    {
        $pin_Ph = $bidirOutPin_Ph;
        Port_EcucProc::DebugPrint("[$pin_Ph->{'PbCfgIdx'}] Init $pin_Ph->{'PortPinHwConnector'} as Bidir_Out Output for $pin_Ph->{'PortPinShortName'}", "(In $numInSig_s/Out $numOutSig_s)", "L3 T0") if ($numSig_s > 1);
    }
    # Priority 3: Prefer Output over Input
    elsif($numOutSig_s != 0)
    {
        $pin_Ph = \%{@{$hwPinInfo_Ph->{'Output'}}[0]};
        Port_EcucProc::DebugPrint("[$pin_Ph->{'PbCfgIdx'}] Init $pin_Ph->{'PortPinHwConnector'} as Output for $pin_Ph->{'PortPinShortName'}", "(In $numInSig_s/Out $numOutSig_s)", "L3 T0") if ($numSig_s > 1);
        # Check if there are Input signals besides the Output signal
        if ($numInSig_s > 0)
        {
            # Input and Output configured for one HW Pin, but no BidirIn or BidirOut setting
            # Update Problem array
            my $problemLevel_s = 'INFO Port #I01';
            my $message_s = "#\n" .
                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   Notification that Output signal \"$pin_Ph->{'PortPinShortName'}\" overrides Input signals!\n" .
                    "#\n" .
                    "#   List of configured Input signals for $pin_Ph->{'PortPinHwConnector'}:\n";
            foreach my $inputPin_Ph (sort { SortByPortPin } @{$hwPinInfo_Ph->{'Input'}})
            {
                $message_s .= "#\n" .
                    "#     * Input signal \"$inputPin_Ph->{'PortPinShortName'}\"\n" .
                    "#          --> PortConfigSet       \"$inputPin_Ph->{'PbCfgShortName'}\"\n" .
                    "#              +--> PortContainer  \"$inputPin_Ph->{'PortContainerShortName'}\"\n" .
                    "#\n" .
                    "#       configuration file: $inputPin_Ph->{'PortContainer_FileRef'}\n" .
                    "#       module description: $inputPin_Ph->{'PortContainer_Module'}\n";
            }
            $message_s .= "#\n" .
                    "#   This info can be suppressed by explicitely marking all Input signals and the Output signal with feature tag \"BidirOut\".\n" .
                    "#   Or the Input signal can be used for initialization by marking an Input and the Output signal with feature tag \"BidirIn\".\n" .
                    "#\n" .
                    "#   Output signal configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" in\n" .
                    "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                    "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                    "#\n" .
                    "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                    "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                    "#\n",

            my %problem_h =
            (
                'Level' => $problemLevel_s,
                'Message' => $message_s,
                'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
            );
            push(@Port_EcucProc::problem_a, \%problem_h);
        }
    }
    # Priority 4: Else init input signal
    else
    {
        $pin_Ph = \%{(sort { SortByPortPin } @{$hwPinInfo_Ph->{'Input'}})[0]};
        Port_EcucProc::DebugPrint("[$pin_Ph->{'PbCfgIdx'}] Init $pin_Ph->{'PortPinHwConnector'} as Input for $pin_Ph->{'PortPinShortName'}", "(In $numInSig_s/Out $numOutSig_s)", "L3 T0") if ($numSig_s > 1);
    }

    # (NOTE: Intended difference between device families)
    # Remove Init signal from hash of passive signals
    delete $passiveSig_h{$pin_Ph->{'PortPinShortName'}};

    return ($pin_Ph, \%passiveSig_h);
}

#---------------------------------------------------------------------------------------------------
#
# GetRegInitStructure
#
#---------------------------------------------------------------------------------------------------
## @fn string GetRegInitStructure(@paramArray)
# This routine delegates the creation of the machine type specific initialisation structure
# to a device specific routine
#
# @param [IN] Parameter array for routing to device specific routine
# @return Reference to Port Register Init Structure
sub GetRegInitStructure
{
    my $machineSubType_Ps = $_[0];

    my $pbRegInitCfg_Ps;
    my $genC_FeatureCode_Ps;
    my $genH_FeatureCode_Ps;

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    for ($$machineSubType_Ps)
    {
        if    (/IFX_UC1_/)
        {
            ($pbRegInitCfg_Ps, $genC_FeatureCode_Ps, $genH_FeatureCode_Ps) = Port_IfxDev::GetRegInitStructure(@_);
        }
        elsif (/(JDP|ST)_UC1_/)
        {
            ($pbRegInitCfg_Ps, $genC_FeatureCode_Ps, $genH_FeatureCode_Ps) = Port_JdpDev::GetRegInitStructure(@_);
        }
        else
        {
            # Machine type not supported
        }
    }
    return ($pbRegInitCfg_Ps, $genC_FeatureCode_Ps, $genH_FeatureCode_Ps);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the PostBuild config header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated c-file [IN]
# $_[2]: Reference to PortAddress Array [IN]
# $_[3]: Reference to NumPorts Array [IN]
# $_[4]: Reference to MaxPortPinId Array [IN]
# $_[5]: Reference to PortPinCfg Array [IN]
# $_[6]: Reference to RegInitCfg Array [IN]
# $_[7]: Reference to Code for extra features (like PES, EIRQ) [IN]
# $_[8]: Reference to Port ConfigSet Containers [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
    my $dirSource_Ps = shift;
    my $dirCFiles_ps = shift;
    my $genC_PortAddress_Ps = shift;
    my $genC_PbNumPorts_Ps = shift;
    my $genC_PbMaxPortPinId_Ps = shift;
    my $genC_PbPortPinCfg_Ps = shift;
    my $genC_PbRegInitCfg_Ps = shift;
    my $genC_FeatureCode_Ps = shift;
    my $genC_PbConfigSet_Ps = shift;
    my $genC_DirChg_Ps = shift;

    my $nameTemplateFile_s = 'Port_PBcfg.ct';
    my $nameGenFile_s      = 'Port_PBcfg.c';
    my $contentsGenFile_s  = '';
    my $nameAction_s       = (caller(1))[3] . "->" . (caller(0))[3];

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    open(TEMPLATE, '<' . $$dirSource_Ps . $nameTemplateFile_s) or conf_process::Exit(
        "#\n" .
        "# ERROR Port #E01 in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   Template file \"$nameTemplateFile_s\" not found." .
        "#\n");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    #
    # Insert the generated configuration into template
    #

    # Write Port Address Array
    #   const Port_Prv_Address_tpo Port_Prv_Address_acpo[]
    $contentsGenFile_s =~ s/<\/PORT_ADDRESS_ARRAY\/>/$$genC_PortAddress_Ps/;
    # Write PostBuild NumPorts Array
    #   const uint8 Port_Prv_Pb_NumPorts_acu8[]
    $contentsGenFile_s =~ s/<\/PORT_NUMPORTS_ARRAY\/>/$$genC_PbNumPorts_Ps/;
    # Write PostBuild MaxPortPinId Array
    #   const uint16 Port_Prv_Pb_MaxPortPinId_acu16[]
    $contentsGenFile_s =~ s/<\/PORT_MAXPORTPINID_ARRAY\/>/$$genC_PbMaxPortPinId_Ps/;
    # Write PostBuild PortPinCfg Array
    #   const uint8* const * const * const Port_Prv_Pb_PortPinCfg_cpcpcpcu8
    # which contains one of these pointers for each PB variant
    #   const uint8* const * const Port_Prv_PortPinCfg_pcpcu8
    $contentsGenFile_s =~ s/<\/PORT_PORTPINCFG_ARRAY\/>/$$genC_PbPortPinCfg_Ps/;
    # Write Register Init array
    #   const Port_Prv_RegInitCfg_tst* const * const Port_Prv_Pb_RegInitCfg_cpcpcst
    # which contains one of these pointers for each PB variant
    #   const Port_Prv_RegInitCfg_tst* const Port_Prv_PortPinCfg_pcpcu8
    $contentsGenFile_s =~ s/<\/PORT_REGINITCFG_ARRAY\/>/$$genC_PbRegInitCfg_Ps/;
    # Write PostBuild ConfigSet Containers
    #   const Port_ConfigType PortConfigSet_<PBCONFIGNAME>
    $contentsGenFile_s =~ s/<\/PORT_CONFIGSET_CONTAINER\/>/$$genC_PbConfigSet_Ps/;
    # Write Additional code for extra features (e.g. like PES & EIRQ)
    #   void Port_Prv_Wrapper_CALLBACK_FUNCTION_ISR(void)
    $contentsGenFile_s =~ s/<\/PORT_FEATURE_CODE\/>/$$genC_FeatureCode_Ps/;
    # Write Direction Changeable Signals Lookup array
    $contentsGenFile_s =~ s/<\/PORT_DIR_CHG_LOOKUP_ARRAY\/>/$$genC_DirChg_Ps/;


    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($$dirCFiles_ps . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to general configuration [IN]
# $_[3]: Reference to Pin Define Macros [IN]
# $_[4]: Reference to PortAddress Array [IN]
# $_[5]: Reference to Defines for extra features (like PES, EIRQ) [IN]
# $_[6]: Reference to Port ConfigSet Containers [IN]
# $_[7]: Reference to ITF Test Pattern Array [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    # Store supplied information
    my $dirSource_Ps = shift;
    my $dirDestination_Ps = shift;
    my $generalConfig_Ph = shift;
    my $genH_PinDefine_Ps = shift;
    my $genH_PortAddress_Ps = shift;
    my $genH_FeatureCode_Ps = shift;
    my $genH_PbConfigSet_Ps = shift;
    my $genH_TestPattern_Ph = shift;
    my $genH_DirChg_Ps = shift;

    my $nameTemplateFile_s   = 'Port_Cfg.ht';
    my $nameGenFile_s        = 'Port_Cfg.h';
    my $contentsGenFile_s    = '';
    my $genH_GeneralConfig_s = '';
    my $nameAction_s         = (caller(1))[3] . "->" . (caller(0))[3];

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    open(TEMPLATE, '<' . $$dirSource_Ps . $nameTemplateFile_s) or conf_process::Exit(
        "#\n" .
        "# ERROR Port #E02 in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   Template file \"$nameTemplateFile_s\" not found." .
        "#\n");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    #
    # Fill out the Port_General settings
    #
    my @header = ("key", "val");            # Header names defining columns of define table
    my @data;                               # Array buffer containing data for defines

    # Build strings containing AUTOSAR API settings for 'Port_cfg.h'
    # Define for PORT_CFG_VERSION_INFO_API
    @data = (["PORT_VERSION_INFO_API",
             (($$generalConfig_Ph{'PortVersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF')]);
    $genH_GeneralConfig_s .= conf_process::GetCDefine("Define for PORT_VERSION_INFO_API",
                                                      \@header,
                                                      \@data);

    # Define for PORT_SET_PIN_DIRECTION_API
    @data = (["PORT_SET_PIN_DIRECTION_API",
             (($$generalConfig_Ph{'PortSetPinDirectionApi'} != 0) ? 'STD_ON' : 'STD_OFF')]);
    $genH_GeneralConfig_s .= conf_process::GetCDefine("Define for PORT_SET_PIN_DIRECTION_API",
                                                      \@header,
                                                      \@data);

    # Define for PORT_SET_PIN_MODE_API
    @data = (["PORT_SET_PIN_MODE_API",
             (($$generalConfig_Ph{'PortSetPinModeApi'} != 0) ? 'STD_ON' : 'STD_OFF')]);
    $genH_GeneralConfig_s .= conf_process::GetCDefine("Define for PORT_SET_PIN_MODE_API",
                                                      \@header,
                                                      \@data);

    # Define for PORT_REFRESH_PORT_DIRECTION_API
    @data = (["PORT_REFRESH_PORT_DIRECTION_API",
             (($$generalConfig_Ph{'PortRefreshPortDirectionApi'} != 0) ? 'STD_ON' : 'STD_OFF')]);
    $genH_GeneralConfig_s .= conf_process::GetCDefine("Define for PORT_REFRESH_PORT_DIRECTION_API",
                                                      \@header,
                                                      \@data);

    # Define for PORT_DEV_ERROR_DETECT
    @data = (["PORT_DEV_ERROR_DETECT",
             (($$generalConfig_Ph{'PortDevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF')]);
    $genH_GeneralConfig_s .= conf_process::GetCDefine("Define for PORT_DEV_ERROR_DETECT",
                                                      \@header,
                                                      \@data);

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/PORT_GENERAL_CONFIG\/>/$genH_GeneralConfig_s/;
    $contentsGenFile_s =~ s/<\/PORT_FEATURE_DEFINES\/>/$$genH_FeatureCode_Ps/;
    $contentsGenFile_s =~ s/<\/PORT_PIN_DEFINES\/>/$$genH_PinDefine_Ps/;
    $contentsGenFile_s =~ s/<\/PORT_PB_CONFIGSET_EXTERN_DECLARATION\/>/$$genH_PbConfigSet_Ps/;
    $contentsGenFile_s =~ s/<\/PORT_DIR_CHG_EXTERN_DECLARATION\/>/$$genH_DirChg_Ps/;
    $contentsGenFile_s =~ s/<\/TEST_PATTERN\/>/$$genH_TestPattern_Ph{'Uncompressed'}/;
    $contentsGenFile_s =~ s/<\/COMPRESSED_TEST_PATTERN\/>/$$genH_TestPattern_Ph{'Compressed'}/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($$dirDestination_Ps . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# Initialize: Detect machine type and load required modules
#
# Parameters:
# $_[0]: path to the directory where the machine specific scripts reside [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Initialize
{
    my $path_scripts_Ps = shift;

    my $xMcu_ph;
    my $machineSubType_s;
    my $machineFam_s;
    my ($machineReg_Ph, $machineDesc_Ph, $machineBaseAddress_Ph, $machineExtIntReq_Ph);
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # Detect machine type and load required modules
    # get MachineSubType string from MCU configuration (e.g. MCU_RB_IFX_UC1_DEV3_BGA_292 or MCU_RB_IFX_UC1_DEV3_LQFP)
    $xMcu_ph = conf_process::Pop("Mcu");
    $machineSubType_s = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};
    $machineFam_s     = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};
    $machineSubType_s = "<undefined>" if (!defined $machineSubType_s);
    DebugPrint("Detected machine type: ", $machineSubType_s, "L3");
    for ($machineSubType_s)
    {
        ### IFX
        if (/MCU_RB_IFX_UC1_DEV2_B_LQFP_144$/)
        {
            require "$$path_scripts_Ps\\Port_IfxDev.pm";
            require "$$path_scripts_Ps\\Port_IfxDev2_B_LQFP_144.pm";
        }
        elsif (/MCU_RB_IFX_UC1_DEV3_LQFP$/)
        {
            require "$$path_scripts_Ps\\Port_IfxDev.pm";
            require "$$path_scripts_Ps\\Port_IfxDev3_LQFP.pm";
        }
        elsif (/MCU_RB_IFX_UC1_DEV3_B_LQFP_176$/)
        {
            require "$$path_scripts_Ps\\Port_IfxDev.pm";
            require "$$path_scripts_Ps\\Port_IfxDev3_B_LQFP_176.pm";
        }
        elsif (/MCU_RB_IFX_UC1_DEV3_C_LQFP_176$/)
        {
            require "$$path_scripts_Ps\\Port_IfxDev.pm";
            require "$$path_scripts_Ps\\Port_IfxDev3_C_LQFP_176.pm";
        }
        elsif (/MCU_RB_IFX_UC1_DEV3_D_LQFP_176$/)
        {
            require "$$path_scripts_Ps\\Port_IfxDev.pm";
            require "$$path_scripts_Ps\\Port_IfxDev3_C_LQFP_176.pm";
        }
        elsif (/MCU_RB_IFX_UC1_DEV3_BGA_292$/)
        {
            require "$$path_scripts_Ps\\Port_IfxDev.pm";
            require "$$path_scripts_Ps\\Port_IfxDev3_BGA_292.pm";
        }
        elsif (/MCU_RB_IFX_UC1_DEV3_B_BGA_292$/)
        {
            require "$$path_scripts_Ps\\Port_IfxDev.pm";
            require "$$path_scripts_Ps\\Port_IfxDev3_B_BGA_292.pm";
        }
        elsif (/MCU_RB_IFX_UC1_DEV3_C_BGA_292$/)
        {
            require "$$path_scripts_Ps\\Port_IfxDev.pm";
            require "$$path_scripts_Ps\\Port_IfxDev3_C_BGA_292.pm";
        }
        elsif (/MCU_RB_IFX_UC1_DEV3_D_BGA_292$/)
        {
            require "$$path_scripts_Ps\\Port_IfxDev.pm";
            require "$$path_scripts_Ps\\Port_IfxDev3_C_BGA_292.pm";
        }
        elsif (/MCU_RB_IFX_UC1_DEV4_BGA_416$/)
        {
            require "$$path_scripts_Ps\\Port_IfxDev.pm";
            require "$$path_scripts_Ps\\Port_IfxDev4_BGA_416.pm";
        }
        elsif (/MCU_RB_IFX_UC1_DEV4_B_BGA_416$/)
        {
            require "$$path_scripts_Ps\\Port_IfxDev.pm";
            require "$$path_scripts_Ps\\Port_IfxDev4_B_BGA_416.pm";
        }
        elsif (/MCU_RB_IFX_UC1_DEV4_B_BGA_516$/)
        {
            require "$$path_scripts_Ps\\Port_IfxDev.pm";
            require "$$path_scripts_Ps\\Port_IfxDev4_B_BGA_516.pm";
        }

        ### JDP   !!! All tables are empty up to now. Will be fixed with config validation for JDP !!!
        elsif (/MCU_RB_JDP_UC1_DEV1_LQFP_80$/)                  # Table is empty up to now
        {
            require "$$path_scripts_Ps\\Port_JdpDev.pm";
            require "$$path_scripts_Ps\\Port_JdpDev1_LQFP_80.pm";
        }
        elsif (/MCU_RB_JDP_UC1_DEV2_LQFP_144$/)                 # Table is empty up to now
        {
            require "$$path_scripts_Ps\\Port_JdpDev.pm";
            require "$$path_scripts_Ps\\Port_JdpDev2_LQFP_144.pm";
        }
        elsif (/MCU_RB_JDP_UC1_DEV2_C2_LQFP_144$/)              # Table is empty up to now
        {
            require "$$path_scripts_Ps\\Port_JdpDev.pm";
            require "$$path_scripts_Ps\\Port_JdpDev3_BGA_292.pm"; # ToDo Dummy
        }
        elsif (/MCU_RB_JDP_UC1_DEV2_C2_LQFP_176$/)              # Table is empty up to now
        {
            require "$$path_scripts_Ps\\Port_JdpDev.pm";
            require "$$path_scripts_Ps\\Port_JdpDev3_BGA_292.pm"; # ToDo Dummy
        }
        elsif (/MCU_RB_JDP_UC1_DEV3_LQFP$/)                     # Table is empty up to now
        {
            require "$$path_scripts_Ps\\Port_JdpDev.pm";
            require "$$path_scripts_Ps\\Port_JdpDev3_BGA_292.pm";
        }
        elsif (/MCU_RB_JDP_UC1_DEV3_C2_LQFP_176$/)              # Table is empty up to now
        {
            require "$$path_scripts_Ps\\Port_JdpDev.pm";
            require "$$path_scripts_Ps\\Port_JdpDev3_BGA_292.pm"; # ToDo Dummy
        }
        elsif (/MCU_RB_JDP_UC1_DEV3_C2_BGA_292$/)              # Table is empty up to now
        {
            require "$$path_scripts_Ps\\Port_JdpDev.pm";
            require "$$path_scripts_Ps\\Port_JdpDev3_BGA_292.pm"; # ToDo Dummy
        }
        elsif (/MCU_RB_JDP_UC1_DEV4_BGA_416$/)                  # Table is empty up to now
        {
            require "$$path_scripts_Ps\\Port_JdpDev.pm";
            require "$$path_scripts_Ps\\Port_JdpDev4_BGA_416.pm";
        }
        elsif (/MCU_RB_JDP_UC1_DEV4_C2_BGA_416$/)               # Table is empty up to now
        {
            require "$$path_scripts_Ps\\Port_JdpDev.pm";
            require "$$path_scripts_Ps\\Port_JdpDev4_BGA_416.pm"; # ToDo Dummy
        }
        elsif (/MCU_RB_JDP_UC1_DEV4_C2_BGA_516$/)               # Table is empty up to now
        {
            require "$$path_scripts_Ps\\Port_JdpDev.pm";
            require "$$path_scripts_Ps\\Port_JdpDev4_BGA_416.pm"; # ToDo Dummy
        }
        ### ST
        elsif (/MCU_RB_ST_UC1_DEV3PLUS_C1_LQFP_176$/)              # Table is empty up to now
        {
            require "$$path_scripts_Ps\\Port_JdpDev.pm";
            require "$$path_scripts_Ps\\Port_JdpDev3_BGA_292.pm"; # ToDo Dummy
        }
        elsif (/MCU_RB_ST_UC1_DEV3PLUS_C1_BGA_292$/)               # Table is empty up to now
        {
            require "$$path_scripts_Ps\\Port_JdpDev.pm";
            require "$$path_scripts_Ps\\Port_JdpDev3_BGA_292.pm"; # ToDo Dummy
        }
        elsif (/<undefined>/)
        {
            conf_process::Exit(
                "#\n" .
                "# ERROR Port #U01 in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Internal Error: Machine type not set! Mcu_Generate action did not run before.\n" .
                "#\n");
        }
        else
        {
            conf_process::Exit(
                "#\n" .
                "# ERROR Port #U01 in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Internal Error: Machine type \"$machineSubType_s\" not supported!\n" .
                "#\n");
        }

        # Load all the machine type specific data
        ($machineReg_Ph, $machineDesc_Ph, $machineBaseAddress_Ph, $machineExtIntReq_Ph) = Port_PackageDB::Initialize();

        # For IFX check if all possible pad types form package specific perl module is handled correct
        # below the if elsif structure is a copy from Port_IfxDev.pm where the PDR register is calculated
        if($machineFam_s eq "MCU_RB_IFX_UC1")
        {
            foreach my $PinName_s (sort(keys(%{$machineDesc_Ph})))
            {
                if    ($machineDesc_Ph->{$PinName_s}{PadType} =~ /MP\+|MPR|A2/) {}
                elsif ($machineDesc_Ph->{$PinName_s}{PadType} =~ /MP/)          {}
                elsif ($machineDesc_Ph->{$PinName_s}{PadType} =~ /LP/)          {}
                elsif ($machineDesc_Ph->{$PinName_s}{PadType} =~ /F/)           {}
                elsif ($machineDesc_Ph->{$PinName_s}{PadType} =~ /(?<!LVD)S/)   {}
                else
                {
                    # We can directly exit here since it will never occure at customer teams
                    conf_process::Exit(
                        "#\n" .
                        "# Unsupported Pad Type detected in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "# PinName: $PinName_s\n" .
                        "# PadType: $machineDesc_Ph->{$PinName_s}{PadType} is an invalid pad specification !\n" .
                        "#\n"
                    );
                }
            }
        }
    }

    return (\$machineSubType_s, $machineReg_Ph, $machineDesc_Ph, $machineBaseAddress_Ph, $machineExtIntReq_Ph);
}

#----------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of the PortConfig configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#
# Returns following hash:
#{
#    PortPinHwConnector => [
#                        #0   --- PBcfg 0
#                        {
#                            PbCfgShortName => '',
#                            PbCfg_FileRef => '',
#                            PbCfg_Module => '',
#                            PbCfgIdx => '',
#                            PortContainerShortName => '',
#                            PortContainer_FileRef => '',
#                            PortContainer_Module => '',
#                            PortPinShortName => '',
#                            PortPin_FileRef => '',
#                            PortPin_Module => '',
#                            PortPinRbCharacteristicInput => '',
#                            PortPinRbCharacteristicOutput => '',
#                            PortPinDirection => '',
#                            PortPinLevelValue => '',
#                            PortPinDirectionChangeable => '',
#                            PortPinId => '',
#                            PortPinModeChangeable => '',
#                            PortPinInitialMode' => '',
#                            PortPinHwPort => '',
#                            PortPinHwPin => '',
#                            PortPinHwConnector => '',
#                            PortPinStrength => '',
#                            PortPinModes => [],
#                            PortPinRbModeFunction => '',
#                            PortPinFeatures => '',
#                        }
#                        #1   --- PBcfg 1
#                        {
#                            ...
#                        }
#   ]
#}
#----------------------------------------------------------------------------------------------------------------------
sub GetConfig
{
    my $ecucValues_Ph = shift;              # Port configuration Hash

    my @pin_a;                              # Array of used pins
    my @signal_a;                           # Array of signals
    my @signal_ignore_a;                    # Array of ignored signals
    my @intSig_a;                           # Array of port internal signals (e.g. for multiplexer & pre-ini)
    my @intSig_ignore_a;                    # Array of ignored port internal signals
    my %pbDataSetInfo_h;                    # PB DataSet Info Hash
    my $pb_idx;                             # PB index
    my $signal_ignore_s;                    # Ignore signal flag

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # Get ConfigSet information from ECUC values
    my $PortEcucConfigSet_Pa = $ecucValues_Ph->{'PortConfigSet'};

    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("BEGIN at", $debug_s, "L2 T0");

    # Debug output of $PortEcucConfigSet_Pa
    DebugPrint("\$PortEcucConfigSet_Pa", $PortEcucConfigSet_Pa, "L5");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$PortEcucConfigSet_Pa ^^^ at", $debug_s, "L5");

    #
    # Loop over all available PostBuild configurations
    #

    # Build help hash in order to sort PB configs by Key
    my $i = 0;
    my %pb_Sort_h;
    foreach $i (0..(scalar(@$PortEcucConfigSet_Pa) - 1))
    {
        if (defined $PortEcucConfigSet_Pa->[$i]{'PortConfigSet__KEY'}{'content'})
        {
            $pb_Sort_h{$i} = $PortEcucConfigSet_Pa->[$i]{'PortConfigSet__KEY'}{'content'}
        }
    }
    $pb_idx = 0;
    foreach $i (sort { $pb_Sort_h{$a} cmp $pb_Sort_h{$b} } keys %pb_Sort_h)
    {
        my $ecucPostBuildConfig_Ph = $PortEcucConfigSet_Pa->[$i];
        DebugPrint("PbConfig: $pb_idx  \$ecucPostBuildConfig_Ph", $ecucPostBuildConfig_Ph, "L5");
        $debug_s = __FILE__ . " line " . __LINE__ . ".";
        DebugPrint("\$ecucPostBuildConfig_Ph ^^^ at", $debug_s, "L5");

        my $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_Ph->{'PortConfigSet__KEY'}{'content'};
        my $ecucPbCfg_Module_s    = $ecucPostBuildConfig_Ph->{'Module'};
        my $ecucPbCfg_FileRef_s   = $ecucPostBuildConfig_Ph->{'FileRef'};

        # Default Module to "N/A"
        if ($ecucPbCfg_Module_s =~ /^,*$/)
        {
            $ecucPbCfg_Module_s = "N/A";
        }

        # PostBuild Container ShortName check
        if ( $ecucPbCfg_ShortName_s !~ m/^PortConfigSet_.+|^PortConfigSet$/ )
        {
            # Update Problem array
            my $problemLevel_s = 'ERROR Port #E03';
            my %problem_h =
            (
                'Level' => $problemLevel_s,
                'Message' => "#\n" .
                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   Ignoring PostBuild container due to illegal ShortName!\n" .
                    "#\n" .
                    "#   PostBuild variants must begin with \"PortConfigSet_\"\n" .
                    "#   while the Common data set must be \"PortConfigSet\"\n" .
                    "#\n" .
                    "#   Change container ShortName \"$ecucPbCfg_ShortName_s\"\n" .
                    "#\n" .
                    "#   configuration file: $ecucPbCfg_FileRef_s\n" .
                    "#   module description: $ecucPbCfg_Module_s\n" .
                    "#\n",
                'PbCfgIdx' => $pb_idx,
                'PbCfgShortName' => $ecucPbCfg_ShortName_s,
                'PortContainerShortName' => "Configuration data set \"$ecucPbCfg_ShortName_s\"",
                'PortPinHwConnector' => "N/A       ",
                'PortPinShortName' => "N/A"
            );
            push(@problem_a, \%problem_h);
            # Ignore this PostBuild container
            next;
        }

        #
        # Loop over all available PortInternal request configurations
        #

        # NOTE:
        # In this implementation only JDP Multiplexer Requests are supported as PortInternal Request Type

        # foreach my $ecucPortInt_Ph (@{$ecucPostBuildConfig_Ph->{'PortRbIntContainer'}})
        # {
        # }

        # Loop over all available PortRbMuxContainer configurations
        foreach my $ecucPortMux_Ph (@{$ecucPostBuildConfig_Ph->{'PortRbMuxContainer'}})
        {
            $signal_ignore_s = 0;

            #-------------------------------------------------------------------------------------------------------------------
            # Fill internal data representation from Port Multiplexer Config Hash
            my $ecucPortMuxContainerShortName_s = $ecucPortMux_Ph->{'PortRbMuxContainer__KEY'}{'content'};
            my $ecucPortMuxContainer_FileRef_s  = $ecucPortMux_Ph->{'FileRef'};
            my $ecucPortMuxContainer_Module_s   = $ecucPortMux_Ph->{'Module'};
            my $ecucPortMuxSignalDesc_s         = $ecucPortMux_Ph->{'PortRbMuxSignalDesc'}{'content'};
            my $ecucPortMuxSource_s             = $ecucPortMux_Ph->{'PortRbMuxSource'}{'content'};
            my $ecucPortMuxFunction_s           = $ecucPortMux_Ph->{'PortRbMuxSourceFunction'}{'content'};

            # Default Module to "N/A"
            if ($ecucPortMuxContainer_Module_s =~ /^,*$/)
            {
                $ecucPortMuxContainer_Module_s = "N/A";
            }

            # Default Multiplexer Source to "<unknown device>"
            if (!defined $ecucPortMuxSource_s)
            {
                $ecucPortMuxSource_s = "<unknown device>";
            }

            # Default Multiplexer Source Function to "<unknown function>"
            if (!defined $ecucPortMuxFunction_s)
            {
                $ecucPortMuxFunction_s = "<unknown function>";
            }

            # Default Signal Description to "<Signal desc N/A>"
            if (!defined $ecucPortMuxSignalDesc_s)
            {
                $ecucPortMuxSignalDesc_s = "<Signal desc N/A>";
            }

            # Port Multiplexer Container ShortName naming convention check
            if ( $ecucPortMuxContainerShortName_s !~ m/^(\w+?)_         (?# Module name)
                                                       (\w+)            (?# Module function)
                                                      /x)
            {
                $signal_ignore_s = 1;
                # Update Problem array
                my $problemLevel_s = 'ERROR Port #E04';
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   Ignoring Port Multiplexer Container due to illegal ShortName!\n" .
                        "#\n" .
                        "#   The shortname must be the Generic HW name of the Multiplexer Target\n" .
                        "#   (Must match rule \"<DEVICE>_<FUNCTION>\")\n" .
                        "#\n" .
                        "#   Change container ShortName \"$ecucPortMuxContainerShortName_s\" in\n" .
                        "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                        "#\n" .
                        "#   configuration file: $ecucPortMuxContainer_FileRef_s\n" .
                        "#   module description: $ecucPortMuxContainer_Module_s\n" .
                        "#\n",
                    'PbCfgIdx' => $pb_idx,
                    'PbCfgShortName' => $ecucPbCfg_ShortName_s,
                    'PortContainerShortName' => "PortRbMuxContainer \"$ecucPortMuxContainerShortName_s\"",
                    'PortPinHwConnector' => $ecucPortMuxSource_s . "_" . $ecucPortMuxFunction_s,
                    'PortPinShortName' => $ecucPortMuxSignalDesc_s
                );
                push(@problem_a, \%problem_h);
            }

            # Port Multiplexer Container Source tag missing check
            if ( $ecucPortMuxSource_s eq "<unknown device>")
            {
                $signal_ignore_s = 1;
                my $problemLevel_s = 'ERROR Port #E05';
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   PortRbMuxSource tag missing in multiplexer configuration!\n" .
                        "#\n" .
                        "#   Add Multiplexer source in configuration of Multiplexer \"$ecucPortMuxContainerShortName_s\" in\n" .
                        "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                        "#\n" .
                        "#   configuration file: $ecucPortMuxContainer_FileRef_s\n" .
                        "#   module description: $ecucPortMuxContainer_Module_s\n" .
                        "#\n",
                    'PbCfgIdx' => $pb_idx,
                    'PbCfgShortName' => $ecucPbCfg_ShortName_s,
                    'PortContainerShortName' => "PortRbMuxContainer \"$ecucPortMuxContainerShortName_s\"",
                    'PortPinHwConnector' => $ecucPortMuxSource_s . "_" . $ecucPortMuxFunction_s,
                    'PortPinShortName' => $ecucPortMuxSignalDesc_s
                );
                push(@problem_a, \%problem_h);
            }
            # check if Port Multiplexer Container Source tag is valid
            elsif( $ecucPortMuxSource_s !~ /^MSCR\d+$/ )
            {
                $signal_ignore_s = 1;
                my $problemLevel_s = 'ERROR Port #E05_1';
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   PortRbMuxSource tag is invalid in multiplexer configuration!\n" .
                        "#\n" .
                        "#   PortRbMuxSource: $ecucPortMuxSource_s\n" .
                        "#\n" .
                        "#   Valid PortRbMuxSource configuration is MSCR<decimal number 512 to 1023> \n" .
                        "#\n" .
                        "#   configuration file: $ecucPortMuxContainer_FileRef_s\n" .
                        "#   module description: $ecucPortMuxContainer_Module_s\n" .
                        "#\n",
                    'PbCfgIdx' => $pb_idx,
                    'PbCfgShortName' => $ecucPbCfg_ShortName_s,
                    'PortContainerShortName' => "PortRbMuxContainer \"$ecucPortMuxContainerShortName_s\"",
                    'PortPinHwConnector' => $ecucPortMuxSource_s . "_" . $ecucPortMuxFunction_s,
                    'PortPinShortName' => $ecucPortMuxSignalDesc_s
                );
                push(@problem_a, \%problem_h);
            }
            # check is MSCR number is in valid range for Input multiplexer (valid range 512 -> 1023)
            elsif( $ecucPortMuxSource_s =~ /^MSCR(\d+)$/ )
            {
                if($1 < 512 || $1 > 1023)
                {
                    $signal_ignore_s = 1;
                    my $problemLevel_s = 'ERROR Port #E05_2';
                    my %problem_h =
                    (
                        'Level' => $problemLevel_s,
                        'Message' => "#\n" .
                            "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                            "#\n" .
                            "#   PortRbMuxSource MSCR number is invalid in multiplexer configuration !\n" .
                            "#\n" .
                            "#   PostBuild Variant       : $ecucPbCfg_ShortName_s\n" .
                            "#   Mux Container ShortName : $ecucPortMuxContainerShortName_s\n" .
                            "#   Configured MSCR number  : $1\n" .
                            "#\n" .
                            "#   Valid MSCR numbers are from 512 to 1023\n" .
                            "#\n" .
                            "#   configuration file: $ecucPortMuxContainer_FileRef_s\n" .
                            "#   module description: $ecucPortMuxContainer_Module_s\n" .
                            "#\n",
                        'PbCfgIdx' => $pb_idx,
                        'PbCfgShortName' => $ecucPbCfg_ShortName_s,
                        'PortContainerShortName' => "PortRbMuxContainer \"$ecucPortMuxContainerShortName_s\"",
                        'PortPinHwConnector' => $ecucPortMuxSource_s . "_" . $ecucPortMuxFunction_s,
                        'PortPinShortName' => $ecucPortMuxSignalDesc_s
                    );
                    push(@problem_a, \%problem_h);
                }
            }

            # Port Multiplexer Container Source function tag missing check
            if ( $ecucPortMuxFunction_s eq "<unknown function>")
            {
                $signal_ignore_s = 1;
                my $problemLevel_s = 'ERROR Port #E06';
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   PortRbMuxSourceFunction tag missing in multiplexer configuration!\n" .
                        "#\n" .
                        "#   Add Multiplexer source function in configuration of Multiplexer \"$ecucPortMuxContainerShortName_s\" in\n" .
                        "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                        "#\n" .
                        "#   configuration file: $ecucPortMuxContainer_FileRef_s\n" .
                        "#   module description: $ecucPortMuxContainer_Module_s\n" .
                        "#\n",
                    'PbCfgIdx' => $pb_idx,
                    'PbCfgShortName' => $ecucPbCfg_ShortName_s,
                    'PortContainerShortName' => "PortRbMuxContainer \"$ecucPortMuxContainerShortName_s\"",
                    'PortPinHwConnector' => $ecucPortMuxSource_s . "_" . $ecucPortMuxFunction_s,
                    'PortPinShortName' => $ecucPortMuxSignalDesc_s
                );
                push(@problem_a, \%problem_h);
            }
            # Check if Port Multiplexer Container Source function is valid
            elsif( $ecucPortMuxFunction_s !~ /SSS\d+/ )
            {
                $signal_ignore_s = 1;
                my $problemLevel_s = 'ERROR Port #E06_1';
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   PortRbMuxSourceFunction tag is invalid in multiplexer configuration!\n" .
                        "#\n" .
                        "#   PortRbMuxSourceFunction: $ecucPortMuxFunction_s\n" .
                        "#\n" .
                        "#   Valid PortRbMuxSourceFunction configuration is SSS<decimal number> \n" .
                        "#\n" .
                        "#   configuration file: $ecucPortMuxContainer_FileRef_s\n" .
                        "#   module description: $ecucPortMuxContainer_Module_s\n" .
                        "#\n",
                    'PbCfgIdx' => $pb_idx,
                    'PbCfgShortName' => $ecucPbCfg_ShortName_s,
                    'PortContainerShortName' => "PortRbMuxContainer \"$ecucPortMuxContainerShortName_s\"",
                    'PortPinHwConnector' => $ecucPortMuxSource_s . "_" . $ecucPortMuxFunction_s,
                    'PortPinShortName' => $ecucPortMuxSignalDesc_s
                );
                push(@problem_a, \%problem_h);
            }

            #-------------------------------------------------------------------------------------------------------------------
            # Create signal hash

            my %intSignal_h =
            (
                'PbCfgShortName'               => $ecucPbCfg_ShortName_s,
                'PbCfg_FileRef'                => $ecucPbCfg_FileRef_s,
                'PbCfg_Module'                 => $ecucPbCfg_Module_s,
                'PbCfgIdx'                     => $pb_idx,

                'PortIntReqType'               => "SIUL Multiplexer Request",
                'PortIntReqShortName'          => $ecucPortMuxContainerShortName_s,
                'PortIntReq_FileRef'           => $ecucPortMuxContainer_FileRef_s,
                'PortIntReq_Module'            => $ecucPortMuxContainer_Module_s,

                'PortMuxSignalDesc'            => $ecucPortMuxSignalDesc_s,
                'PortMuxSource'                => $ecucPortMuxSource_s,
                'PortMuxFunction'              => $ecucPortMuxFunction_s,
            );

            if (!$signal_ignore_s)
            {
                # Add to signal array
                $intSig_a[$pb_idx]{$ecucPortMuxContainerShortName_s} = \%intSignal_h;
            }
            else
            {
                # Add to signal ignore array
                $intSig_ignore_a[$pb_idx]{$ecucPortMuxContainerShortName_s} = \%intSignal_h;
            }
        }

        #
        # Loop over all available PortContainer configurations
        #
        foreach my $ecucPortContainer_Ph (@{$ecucPostBuildConfig_Ph->{'PortContainer'}})
        {
            my $ecucPortContainerShortName_s = $ecucPortContainer_Ph->{'PortContainer__KEY'}{'content'};
            my $ecucPortContainer_FileRef_s  = $ecucPortContainer_Ph->{'FileRef'};
            my $ecucPortContainer_Module_s   = $ecucPortContainer_Ph->{'Module'};

            # Default Module to "N/A"
            if ($ecucPortContainer_Module_s =~ /^,*$/)
            {
                $ecucPortContainer_Module_s = "N/A";
            }

            # Port Container ShortName naming convention check
            if ( $ecucPortContainerShortName_s !~ m/^Port_(\d{2}|[A-Z])$/ )
            {
                # Update Problem array
                my $problemLevel_s = 'ERROR Port #E07';
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   Illegal Port container ShortName detected!\n" .
                        "#\n" .
                        "#   It must follow one of the following conventions:\n" .
                        "#      IFX: \"Port_xx\"   where \"xx\" are at least 2 digits (i.e. use leading zeroes)\n" .
                        "#      JDP: \"Port_X\"    where \"X\" is a character between A and Z\n" .
                        "#\n" .
                        "#   Change container ShortName \"$ecucPortContainerShortName_s\" in\n" .
                        "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                        "#\n" .
                        "#   configuration file: $ecucPortContainer_FileRef_s\n" .
                        "#   module description: $ecucPortContainer_Module_s\n" .
                        "#\n",
                    'PbCfgIdx' => $pb_idx,
                    'PortContainerShortName' => $ecucPortContainerShortName_s,
                    'PortPinHwConnector' => "N/A       ",
                    'PortPinShortName' => "N/A"
                );
                push(@problem_a, \%problem_h);
                # Ignore this Port container
                next;
            }

            #
            # Loop over all available PortPin configurations
            #
            foreach my $ecucPortPin_ph (@{$ecucPortContainer_Ph->{'PortPin'}})
            {
                $signal_ignore_s = 0;

                #-------------------------------------------------------------------------------------------------------
                # Fill internal data representation from Port Config Hash
                my $ecucPortPinShortName_s             = $ecucPortPin_ph->{'PortPin__KEY'}{'content'};
                my $ecucPortPinCustSpecName_s          = $ecucPortPin_ph->{'PortPinRbCustSpecName'}{'content'};
                my $ecucPortPinHwConnector_s           = $ecucPortPin_ph->{'PortPinRbHwConnector'}{'content'};
                my $ecucPortPinId_s                    = $ecucPortPin_ph->{'PortPinId'}{'content'};
                my $ecucPortPinDirection_s             = $ecucPortPin_ph->{'PortPinDirection'}{'content'};
                my $ecucPortPinDirectionChangeable_s   = $ecucPortPin_ph->{'PortPinDirectionChangeable'}{'content'};
                my $ecucPortPinStrength_s              = $ecucPortPin_ph->{'PortPinStrength'}{'content'};
                my $ecucPortPinCharacteristicInput_s   = $ecucPortPin_ph->{'PortPinRbCharacteristicInput'}{'content'};
                my $ecucPortPinCharacteristicOutput_s  = $ecucPortPin_ph->{'PortPinRbCharacteristicOutput'}{'content'};
                my $ecucPortPinLevelValue_s            = $ecucPortPin_ph->{'PortPinLevelValue'}{'content'};
                my $ecucPortPinModeChangeable_s        = $ecucPortPin_ph->{'PortPinModeChangeable'}{'content'};
                my $ecucPortPinCallbackISRDefinition_s = $ecucPortPin_ph->{'PortPinRbCallbackISRDefinition'}{'content'};
                my %ecucPortPinInitialMode_h;
                # If InitalMode is defined, then create hash with InitalMode as Key (Value is initialised with undef)
                %ecucPortPinInitialMode_h = ( $ecucPortPin_ph->{'PortPinInitialMode'}{'content'} => undef ) if (defined $ecucPortPin_ph->{'PortPinInitialMode'}{'content'});
                my $ecucPortPinModeFunction_s          = $ecucPortPin_ph->{'PortPinRbModeFunction'}{'content'};
                my $ecucPortPin_FileRef_s              = $ecucPortPin_ph->{'FileRef'};
                my $ecucPortPin_Module_s               = $ecucPortPin_ph->{'Module'};

                #-------------------------------------------------------------------------------------------------------
                # Default Module to "N/A" & cleanup
                $ecucPortPin_Module_s =~ s/^,|,$//g;
                if ($ecucPortPin_Module_s =~ /^,*$/)
                {
                    $ecucPortPin_Module_s = "N/A";
                }

                #-------------------------------------------------------------------------------------------------------
                # Cleanup empty Callback definition
                if (defined($ecucPortPinCallbackISRDefinition_s) && ($ecucPortPinCallbackISRDefinition_s eq ""))
                {
                    $ecucPortPinCallbackISRDefinition_s = undef;
                }

                #-------------------------------------------------------------------------------------------------------
                # Make list of file references unique
                my @fileList_a = split(',', $ecucPortPin_FileRef_s);
                my @uniqList_a;
                my %seen = ();
                foreach my $file_s (@fileList_a) {
                    push(@uniqList_a, $file_s) unless $seen{$file_s}++;
                }
                $ecucPortPin_FileRef_s = join(',', @uniqList_a);

                #-------------------------------------------------------------------------------------------------------
                # Set Customer specific name to a defined value
                if ( !defined($ecucPortPinCustSpecName_s) || $ecucPortPinCustSpecName_s eq $ecucPortPinShortName_s)
                {
                    $ecucPortPinCustSpecName_s = "";
                }

                #-------------------------------------------------------------------------------------------------------
                # Set PortPinModeFunction to a defined value
                $ecucPortPinModeFunction_s = "" if (!defined($ecucPortPinModeFunction_s));

                #-------------------------------------------------------------------------------------------------------
                # Collect PortPinModes in a hash
                my %ecucPortPinModeHash_h;
                foreach my $mode_ph (@{$ecucPortPin_ph->{'PortPinMode'}})
                {
                    for ($mode_ph->{'content'})
                    {
                        if ( /^PORT_PIN_MODE_INPUT/ )
                        {
                            $ecucPortPinModeHash_h{'Input'}{$mode_ph->{'content'}} = undef if (!exists($ecucPortPinModeHash_h{$mode_ph->{'content'}}));
                        }
                        elsif ( /^PORT_PIN_MODE_OUTPUT/ )
                        {
                            $ecucPortPinModeHash_h{'Output'}{$mode_ph->{'content'}} = undef if (!exists($ecucPortPinModeHash_h{$mode_ph->{'content'}}));
                        }
                        else
                        {
                            # Wrong PortPinMode tag name
                            # Update Problem array
                            my $problemLevel_s = 'WARN Port #W01';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   PortPinMode tag ignored!\n" .
                                    "#     $mode_ph->{'content'}\n" .
                                    "#\n" .
                                    "#   PortPinMode tag must begin with either PORT_PIN_MODE_INPUT_ or PORT_PIN_MODE_OUTPUT_\n" .
                                    "#\n" .
                                    "#   Correct configuration of PortPin \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                                    "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                                    "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                                    "#\n" .
                                    "#   configuration file: $ecucPortPin_FileRef_s\n" .
                                    "#   module description: $ecucPortPin_Module_s\n" .
                                    "#\n",
                                'PbCfgIdx' => $pb_idx,
                                'PortContainerShortName' => $ecucPortContainerShortName_s,
                                'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                                'PortPinShortName' => $ecucPortPinShortName_s
                            );
                            push(@problem_a, \%problem_h);
                        }
                    }
                }

                #-------------------------------------------------------------------------------------------------------
                # Collect PortPinFeatures in a hash
                my $cntFeature_s = 1;
                my %ecucPortPinFeatureHash_h;
                foreach my $feature_ph (@{$ecucPortPin_ph->{'PortPinRbFeature'}})
                {
                    $ecucPortPinFeatureHash_h{$feature_ph->{'content'}} = $cntFeature_s++ if (!exists($ecucPortPinFeatureHash_h{$feature_ph->{'content'}}));
                }

                # Check if feature tag conatines an exclusive combination of tags
                # PORT_PIN_FEATURE_INPUT_CMOS, PORT_PIN_FEATURE_INPUT_TTL, PORT_PIN_FEATURE_INPUT_AUTOMOTIVE
                # only one of them is allowed
                {
                    my @InputLvl_a = grep(
                        /(PORT_PIN_FEATURE_INPUT_TTL|PORT_PIN_FEATURE_INPUT_CMOS|PORT_PIN_FEATURE_INPUT_AUTOMOTIVE|PORT_PIN_FEATURE_INPUT_LVDS)/,
                        keys(%ecucPortPinFeatureHash_h)
                    );

                    if(scalar(@InputLvl_a) > 1)
                    {
                        my $ExclusiveFeatureTags_s = join(", ", @InputLvl_a);
                        my $problemLevel_s = 'ERROR Port #E57';
                        my %problem_h =
                        (
                            'Level' => $problemLevel_s,
                            'Message' => "#\n" .
                                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                "#\n" .
                                "#   PortPinRbFeature tag containes an exclusive tag combination.\n" .
                                "#   PortPinRbFeature contains: $ExclusiveFeatureTags_s\n" .
                                "#\n" .
                                "#   Only one of the following tags is allowed:\n" .
                                "#   PORT_PIN_FEATURE_INPUT_TTL\n" .
                                "#   PORT_PIN_FEATURE_INPUT_CMOS\n" .
                                "#   PORT_PIN_FEATURE_INPUT_AUTOMOTIVE\n" .
                                "#   PORT_PIN_FEATURE_INPUT_LVDS\n" .
                                "#\n" .
                                "#   Correct configuration of PortPin \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                                "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                                "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                                "#\n" .
                                "#   configuration file: $ecucPortPin_FileRef_s\n" .
                                "#   module description: $ecucPortPin_Module_s\n" .
                                "#\n",
                            'PbCfgIdx' => $pb_idx,
                            'PortContainerShortName' => $ecucPortContainerShortName_s,
                            'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                            'PortPinShortName' => $ecucPortPinShortName_s
                        );
                        push(@problem_a, \%problem_h);
                    }
                }

                # Check if feature tag conatines an exclusive combination of tags
                # PORT_PIN_FEATURE_BIDIR_INIT_INPUT, PORT_PIN_FEATURE_BIDIR_INIT_OUTPUT
                # only one of them is allowed
                {
                    my @BiDirInit_a = grep(
                        /(PORT_PIN_FEATURE_BIDIR_INIT_INPUT|PORT_PIN_FEATURE_BIDIR_INIT_OUTPUT)/,
                        keys(%ecucPortPinFeatureHash_h)
                    );

                    if(scalar(@BiDirInit_a) > 1)
                    {
                        my $ExclusiveFeatureTags_s = join(", ", @BiDirInit_a);
                        my $problemLevel_s = 'ERROR Port #E58';
                        my %problem_h =
                        (
                            'Level' => $problemLevel_s,
                            'Message' => "#\n" .
                                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                "#\n" .
                                "#   PortPinRbFeature tag containes an exclusive tag combination.\n" .
                                "#   PortPinRbFeature contains: $ExclusiveFeatureTags_s\n" .
                                "#\n" .
                                "#   Only one of the following tags is allowed:\n" .
                                "#   PORT_PIN_FEATURE_BIDIR_INIT_INPUT\n" .
                                "#   PORT_PIN_FEATURE_BIDIR_INIT_OUTPUT\n" .
                                "#\n" .
                                "#   Correct configuration of PortPin \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                                "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                                "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                                "#\n" .
                                "#   configuration file: $ecucPortPin_FileRef_s\n" .
                                "#   module description: $ecucPortPin_Module_s\n" .
                                "#\n",
                            'PbCfgIdx' => $pb_idx,
                            'PortContainerShortName' => $ecucPortContainerShortName_s,
                            'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                            'PortPinShortName' => $ecucPortPinShortName_s
                        );
                        push(@problem_a, \%problem_h);
                    }
                }

                # Check if feature tag conatines an exclusive combination of tags
                # PORT_PIN_FEATURE_BOOTCTRL_FORWARD, PORT_PIN_FEATURE_NO_INIT
                # only one of them is allowed.
                # If PORT_PIN_FEATURE_NO_INIT is set it can be a problem if it is forwarded to BootCtrl
                # since then BootCtrl can change the reset value of the register which is not allowed
                {
                    my @Search_a = grep(
                        /(PORT_PIN_FEATURE_BOOTCTRL_FORWARD|PORT_PIN_FEATURE_NO_INIT)/,
                        keys(%ecucPortPinFeatureHash_h)
                    );

                    if(scalar(@Search_a) > 1)
                    {
                        my $ExclusiveFeatureTags_s = join(", ", @Search_a);
                        my $problemLevel_s = 'ERROR Port #E59';
                        my %problem_h =
                        (
                            'Level' => $problemLevel_s,
                            'Message' => "#\n" .
                                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                "#\n" .
                                "#   PortPinRbFeature tag containes an exclusive tag combination.\n" .
                                "#   PortPinRbFeature contains: $ExclusiveFeatureTags_s\n" .
                                "#\n" .
                                "#   Only one of the following tags is allowed:\n" .
                                "#   PORT_PIN_FEATURE_BOOTCTRL_FORWARD\n" .
                                "#   PORT_PIN_FEATURE_NO_INIT\n" .
                                "#\n" .
                                "#   Correct configuration of PortPin \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                                "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                                "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                                "#\n" .
                                "#   configuration file: $ecucPortPin_FileRef_s\n" .
                                "#   module description: $ecucPortPin_Module_s\n" .
                                "#\n",
                            'PbCfgIdx' => $pb_idx,
                            'PortContainerShortName' => $ecucPortContainerShortName_s,
                            'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                            'PortPinShortName' => $ecucPortPinShortName_s
                        );
                        push(@problem_a, \%problem_h);
                    }
                }

                #-------------------------------------------------------------------------------------------------------
                # Pre-initialise Pin & Port with illegal values
                my $ecucPortPinHwPort_s = -1;
                my $ecucPortPinHwPin_s  = -1;

                #-------------------------------------------------------------------------------------------------------
                # Store Boolean value for PortPinDirectionChangeable and default to '0'
                if (defined($ecucPortPinDirectionChangeable_s))
                {
                    my $context_s = "PortPinDirectionChangeable in PortContainer \'$ecucPortContainerShortName_s\' -> PortPinContainer \'$ecucPortPinShortName_s\' (file: $ecucPortPin_FileRef_s)";
                    $ecucPortPinDirectionChangeable_s = conf_process::GetBoolean($ecucPortPinDirectionChangeable_s, $context_s);
                }
                else
                {
                    # PortPinDirectionChangeable defaults to 'false'
                    $ecucPortPinDirectionChangeable_s = 0;
                }

                #-------------------------------------------------------------------------------------------------------
                # Store Boolean value for PortPinModeChangeable and default to '0'
                if (defined($ecucPortPinModeChangeable_s))
                {
                    my $context_s = "PortPinModeChangeable in PortContainer \'$ecucPortContainerShortName_s\' -> PortPinContainer \'$ecucPortPinShortName_s\' (file: $ecucPortPin_FileRef_s)";
                    $ecucPortPinModeChangeable_s = conf_process::GetBoolean($ecucPortPinModeChangeable_s, $context_s);
                }
                else
                {
                    # PortPinModeChangeable defaults to 'false'
                    $ecucPortPinModeChangeable_s = 0;
                }

                #-------------------------------------------------------------------------------------------------------
                # Parse HW Connector tag

                # Generic HW name (PORT_xx_yy)
                my $ecucPortPinHwPortName_s = "";
                if (defined($ecucPortPinHwConnector_s))
                {
                    # PortPin Container HwConnector naming convention check
                    # ToDo: Do not ignore the NULL pin, but handle it as a dummy pin
                    if ($ecucPortPinHwConnector_s =~ m/^(?:PORT|NULL)_  (?# starting with 'PORT_' or 'NULL_')
                                                       (\d{2}|[A-Z])    (?# port number or port character)
                                                       _                (?# _)
                                                       (\d{2})$         (?# ending with pin number)
                                                      /x)
                    {
                        DebugPrint("PortPin:", $ecucPortPinHwConnector_s, "L5 T0");
                        # Store original port name
                        $ecucPortPinHwPortName_s = $1;
                        # Store port and pin
                        $ecucPortPinHwPort_s = $1;
                        $ecucPortPinHwPin_s  = int($2);
                        # Convert to Integer for IFX ports
                        $ecucPortPinHwPort_s = int($ecucPortPinHwPort_s) if ($ecucPortPinHwPort_s =~ m/\d+/);
                        # Convert to Integer for JDP ports
                        if ($ecucPortPinHwPort_s =~ m/[A-Z]/)
                        {
                            $ecucPortPinHwPort_s = ord($ecucPortPinHwPort_s) - 65;
                            # Reduce Port number by 2 because "O" & "P" are left out for JDP devices
                            my $correction_s = 0;
                            $correction_s += 2 if ($ecucPortPinHwPort_s >= 16);
                            # Reduce Port number by 1 because "U" is left out for JDP devices
                            $correction_s += 1 if ($ecucPortPinHwPort_s >= 21);
                            $ecucPortPinHwPort_s -= $correction_s;
                        }

                        # Check if the HwConnector links to the NULL device
                        # (and therefore is considered as a Dummy PortPin)
                        if ($ecucPortPinHwConnector_s =~ m/^NULL/)
                        {
                            # Update Problem array
                            $signal_ignore_s = 1;
                            my $problemLevel_s = 'WARN Port #W02';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   PortPin ignored cause of routing to NULL device in HwConnector tag!\n" .
                                    "#\n" .
                                    "#   PortPin \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                                    "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                                    "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                                    "#\n" .
                                    "#   configuration file: $ecucPortPin_FileRef_s\n" .
                                    "#   module description: $ecucPortPin_Module_s\n" .
                                    "#\n",
                                'PbCfgIdx' => $pb_idx,
                                'PortContainerShortName' => $ecucPortContainerShortName_s,
                                'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                                'PortPinShortName' => $ecucPortPinShortName_s
                            );
                            push(@problem_a, \%problem_h);
                        }
                        # Omit this check for Dummy PortPin's
                        else
                        {
                            #-------------------------------------------------------------------------------------------
                            # Validate HwConnector against PortContainer ShortName

                            # Check if HwPort of this PortPin is same as the Port mentioned in the PortContainer ShortName
                            $ecucPortContainerShortName_s =~ m/^Port_(\d{2}|[A-Z])$/;
                            my $PortContainer_Port_s = $1;
                            $ecucPortPinHwConnector_s =~ m/^\w+_(\d{2}|[A-Z])_/;
                            if ($PortContainer_Port_s ne $1 )
                            {
                                # Update Problem array
                                $signal_ignore_s = 1;
                                my $problemLevel_s = 'ERROR Port #E08';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   Illegal HwConnector tag in this PortContainer!\n" .
                                        "#\n" .
                                        "#   PortContainer \"$ecucPortContainerShortName_s\" can only contain Pin's connected to this Port (\"PORT_" . $PortContainer_Port_s . "_xx\")!\n" .
                                        "#\n" .
                                        "#   Remove or correct PortPin container \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                                        "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                                        "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                                        "#\n" .
                                        "#   configuration file: $ecucPortPin_FileRef_s\n" .
                                        "#   module description: $ecucPortPin_Module_s\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pb_idx,
                                    'PortContainerShortName' => $ecucPortContainerShortName_s,
                                    'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                                    'PortPinShortName' => $ecucPortPinShortName_s
                                );
                                push(@problem_a, \%problem_h);
                            }
                        } #end else
                    } #end if
                } #end if
                else
                # Error in case of missing HwConnector
                {
                    # Set HwConnector to N/A
                    $ecucPortPinHwConnector_s = "N/A";
                    # Update Problem array
                    $signal_ignore_s = 1;
                    my $problemLevel_s = 'ERROR Port #E09';
                    my %problem_h =
                    (
                        'Level' => $problemLevel_s,
                        'Message' => "#\n" .
                            "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                            "#\n" .
                            "#   HwConnector tag missing in pin configuration!\n" .
                            "#\n" .
                            "#   Add HwConnector in configuration of PortPin \"$ecucPortPinShortName_s\" in\n" .
                            "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                            "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                            "#\n" .
                            "#   configuration file: $ecucPortPin_FileRef_s\n" .
                            "#   module description: $ecucPortPin_Module_s\n" .
                            "#\n",
                        'PbCfgIdx' => $pb_idx,
                        'PortContainerShortName' => $ecucPortContainerShortName_s,
                        'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                        'PortPinShortName' => $ecucPortPinShortName_s
                    );
                    push(@problem_a, \%problem_h);
                }

                #-------------------------------------------------------------------------------------------------------
                # Warning in case PortPinId tag is not empty

                if (defined($ecucPortPinId_s))
                {
                    # Update Problem array
                    my $problemLevel_s = 'WARN Port #W03';
                    my %problem_h =
                    (
                      'Level' => $problemLevel_s,
                      'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   PortPinId is not empty! This tag is subject to automatic Port driver configuration!\n" .
                        "#\n" .
                        "#   Remove PortPinId \"$ecucPortPinId_s\" configuration of PortPin \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                        "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                        "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                        "#\n" .
                        "#   configuration file: $ecucPortContainer_FileRef_s\n" .
                        "#   module description: $ecucPortContainer_Module_s\n" .
                        "#\n",
                      'PbCfgIdx' => $pb_idx,
                      'PortContainerShortName' => $ecucPortContainerShortName_s,
                      'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                      'PortPinShortName' => $ecucPortPinShortName_s
                    );
                    push(@problem_a, \%problem_h);
                }

                DebugPrint("\$ecucPortPinHwConnector_s", "$ecucPortPinHwConnector_s, \t(PortPinContainer: $ecucPortPinShortName_s)", "L5 T0");

                #-------------------------------------------------------------------------------------------------------
                # Default for PortPinLevelValue
                if (!defined($ecucPortPinLevelValue_s))
                {
                    #Todo: Final check shall ensure that someone sets an output pin level in case it is a GPIO output
                    $ecucPortPinLevelValue_s = "PORT_PIN_LEVEL_LOW_DEFAULT";
                }

                #-------------------------------------------------------------------------------------------------------
                # Default for PortPinStrength
                if (!defined($ecucPortPinStrength_s))
                {
                    $ecucPortPinStrength_s = "PORT_PIN_STRENGTH_WEAK_DEFAULT";
                }

                #-------------------------------------------------------------------------------------------------------
                # Default for PortPinChararacteristicInput
                if (!defined($ecucPortPinCharacteristicInput_s))
                {
                    $ecucPortPinCharacteristicInput_s = "PORT_PIN_CHARACTERISTIC_INPUT_PULLUP_DEFAULT";
                }

                #-------------------------------------------------------------------------------------------------------
                # Default for PortPinChararacteristicOutput
                if (!defined($ecucPortPinCharacteristicOutput_s))
                {
                    $ecucPortPinCharacteristicOutput_s = "PORT_PIN_CHARACTERISTIC_OUTPUT_PUSHPULL_DEFAULT";
                }

                #-------------------------------------------------------------------------------------------------------
                # Check if PortPin ShortName is already used in this PostBuild configuration

                if ( exists($signal_a[$pb_idx]{$ecucPortPinShortName_s}) && defined($signal_a[$pb_idx]{$ecucPortPinShortName_s}) )
                {
                    # Update Problem array
                    my $stored_signal_Ph = $signal_a[$pb_idx]{$ecucPortPinShortName_s};
                    $signal_ignore_s = 1;
                    my $problemLevel_s = 'ERROR Port #E10';
                    my %problem_h =
                    (
                        'Level' => $problemLevel_s,
                        'Message' => "#\n" .
                            "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                            "#\n" .
                            "#   Double usage of PortPin ShortName in same PostBuild configuration is not supported!\n" .
                            "#\n" .
                            "#   Change either configuration of PortPin \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                            "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                            "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                            "#\n" .
                            "#   configuration file: $ecucPortPin_FileRef_s\n" .
                            "#   module description: $ecucPortPin_Module_s\n" .
                            "#\n" .
                            "#   or change configuration of PortPin \"$stored_signal_Ph->{'PortPinShortName'}\" ($stored_signal_Ph->{'PortPinHwConnector'}) in\n" .
                            "#      --> PortConfigSet       \"$stored_signal_Ph->{'PbCfgShortName'}\"\n" .
                            "#          +--> PortContainer  \"$stored_signal_Ph->{'PortContainerShortName'}\"\n" .
                            "#\n" .
                            "#   configuration file: $stored_signal_Ph->{'PortPin_FileRef'}\n" .
                            "#   module description: $stored_signal_Ph->{'PortPin_Module'}\n" .
                            "#\n",
                        'PbCfgIdx' => $pb_idx,
                        'PortContainerShortName' => $ecucPortContainerShortName_s,
                        'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                        'PortPinShortName' => $ecucPortPinShortName_s
                    );
                    push(@problem_a, \%problem_h);
                }

                #-------------------------------------------------------------------------------------------------------
                # Plausibility checks for PortPinDirection

                $ecucPortPinDirection_s = "" if (!defined($ecucPortPinDirection_s));
                for ($ecucPortPinDirection_s)
                {
                    if ( /^PORT_PIN_DIRECTION_IN$/ )
                    {
                        # Todo: Evaluate if the following check is necessary here: Check if another Input signal is already using this Port Pin
                        #       Not neccessary for IFX but for JDP, because there is an Input multiplexer. Would then be incompatible to current IFX solution,
                        #       where multiple input signals with different modes ae allowed...

                        # Check whether this signal is already ignored due to errors
                        if (!$signal_ignore_s)
                        {
                            # Add Input signal to hardware pin hash
                            push(@{$pin_a[$pb_idx]{$ecucPortPinHwConnector_s}{'Input'}}, $ecucPortPinShortName_s);
                        }
                    } #end if
                    elsif ( /^PORT_PIN_DIRECTION_OUT$/ )
                    {
                        # Check if another Output signal is already using this Port Pin
                        if ( !$signal_ignore_s && defined($pin_a[$pb_idx]{$ecucPortPinHwConnector_s}{'Output'}) )
                        {
                            # Output direction must only be used exclusivly by one signal:
                            # Update Problem array
                            my $stored_signal_s = $pin_a[$pb_idx]{$ecucPortPinHwConnector_s}{'Output'};
                            $signal_ignore_s = 1;
                            my $problemLevel_s = 'ERROR Port #E11';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   Only one Output signal is allowed per HwConnector!\n" .
                                    "#\n" .
                                    "#   Change either direction configuration of PortPin \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                                    "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                                    "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                                    "#\n" .
                                    "#   configuration file: $ecucPortPin_FileRef_s\n" .
                                    "#   module description: $ecucPortPin_Module_s\n" .
                                    "#\n" .
                                    "#   or change direction configuration of \"$stored_signal_s\" ($signal_a[$pb_idx]{$stored_signal_s}->{'PortPinHwConnector'}) in\n" .
                                    "#      --> PortConfigSet       \"$signal_a[$pb_idx]{$stored_signal_s}->{'PbCfgShortName'}\"\n" .
                                    "#          +--> PortContainer  \"$signal_a[$pb_idx]{$stored_signal_s}->{'PortContainerShortName'}\"\n" .
                                    "#\n" .
                                    "#   configuration file: $signal_a[$pb_idx]{$stored_signal_s}->{'PortPin_FileRef'}\n" .
                                    "#   module description: $signal_a[$pb_idx]{$stored_signal_s}->{'PortPin_Module'}\n" .
                                    "#\n",
                                'PbCfgIdx' => $pb_idx,
                                'PortContainerShortName' => $ecucPortContainerShortName_s,
                                'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                                'PortPinShortName' => $ecucPortPinShortName_s
                            );
                            push(@problem_a, \%problem_h);
                        }
                        else
                        {
                            if (!$signal_ignore_s)
                            {
                                # Add Output signal to hardware pin hash
                                $pin_a[$pb_idx]{$ecucPortPinHwConnector_s}{'Output'} = $ecucPortPinShortName_s;
                            }
                        }
                    } #end if
                    else
                    {
                        # Update Problem array
                        if ($ecucPortPinDirection_s eq "")
                        {
                            my $problemLevel_s = 'WARN Port #W04';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   Missing PortPinDirection tag in pin configuration!\n" .
                                    "#   Using Default of PORT_PIN_DIRECTION_IN_DEFAULT!\n" .
                                    "#\n" .
                                    "#   Supported directions are:\n" .
                                    "#     PORT_PIN_DIRECTION_IN\n" .
                                    "#     PORT_PIN_DIRECTION_OUT\n" .
                                    "#\n" .
                                    "#   Add PortPinDirection to configuration of \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                                    "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                                    "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                                    "#\n" .
                                    "#   configuration file: $ecucPortPin_FileRef_s\n" .
                                    "#   module description: $ecucPortPin_Module_s\n" .
                                    "#\n",
                                'PbCfgIdx' => $pb_idx,
                                'PortContainerShortName' => $ecucPortContainerShortName_s,
                                'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                                'PortPinShortName' => $ecucPortPinShortName_s
                            );
                            push(@problem_a, \%problem_h);
                        }
                        else
                        {
                            my $problemLevel_s = 'WARN Port #W05';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   Unsupported PortPinDirection \"$ecucPortPinDirection_s\"!\n" .
                                    "#   Using Default of PORT_PIN_DIRECTION_IN_DEFAULT!\n" .
                                    "#\n" .
                                    "#   Supported directions are:\n" .
                                    "#     PORT_PIN_DIRECTION_IN\n" .
                                    "#     PORT_PIN_DIRECTION_OUT\n" .
                                    "#\n" .
                                    "#   Correct configuration of PortPin \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                                    "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                                    "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                                    "#\n" .
                                    "#   configuration file: $ecucPortPin_FileRef_s\n" .
                                    "#   module description: $ecucPortPin_Module_s\n" .
                                    "#\n",
                                'PbCfgIdx' => $pb_idx,
                                'PortContainerShortName' => $ecucPortContainerShortName_s,
                                'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                                'PortPinShortName' => $ecucPortPinShortName_s
                            );
                            push(@problem_a, \%problem_h);
                        }
                        # Set default pin direction
                        $ecucPortPinDirection_s = "PORT_PIN_DIRECTION_IN_DEFAULT";
                    } #end else path
                } #end for (PinDirection)

                #-------------------------------------------------------------------------------------------------------
                # Default for PortPinInitialMode

                my $initialMode_s;
                if (scalar keys %ecucPortPinInitialMode_h == 0)
                {
                    for ($ecucPortPinDirection_s)
                    {
                        if (/PORT_PIN_DIRECTION_IN/)
                        {
                            $initialMode_s = "PORT_PIN_MODE_INPUT_DIO_DEFAULT";
                            %ecucPortPinInitialMode_h = ( $initialMode_s => undef );
                        }
                        elsif (/PORT_PIN_DIRECTION_OUT/)
                        {
                            $initialMode_s = "PORT_PIN_MODE_OUTPUT_DIO_DEFAULT";
                            %ecucPortPinInitialMode_h = ( $initialMode_s => undef );
                        }
                    }
                }
                else
                {
                    # Extract PortPinIntialMode string from hash
                    my @initialMode_a = keys %ecucPortPinInitialMode_h;
                    $initialMode_s = "@initialMode_a";
                    # Check whether PortPinInitialMode is matching for the choosen PortPinDirection
                    if ( ($initialMode_s =~ m/PORT_PIN_MODE_INPUT/ &&
                          $ecucPortPinDirection_s !~ m/PORT_PIN_DIRECTION_IN/)
                         ||
                         ($initialMode_s =~ m/PORT_PIN_MODE_OUTPUT/ &&
                          $ecucPortPinDirection_s !~ m/PORT_PIN_DIRECTION_OUT/) )
                    {
                        $signal_ignore_s = 1;
                        # Update Problem array
                        my $problemLevel_s = 'ERROR Port #E12';
                        my %problem_h =
                        (
                            'Level' => $problemLevel_s,
                            'Message' => "#\n" .
                                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                "#\n" .
                                "#   PortPinInitialMode incompatible to PortPinDirection!\n" .
                                "#\n" .
                                "#     PortPinDirection   $ecucPortPinDirection_s vs.\n" .
                                "#     PortPinInitialMode $initialMode_s\n" .
                                "#\n" .
                                "#   Change configuration of PortPin \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                                "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                                "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                                "#\n" .
                                "#   configuration file: $ecucPortPin_FileRef_s\n" .
                                "#   module description: $ecucPortPin_Module_s\n" .
                                "#\n",
                            'PbCfgIdx' => $pb_idx,
                            'PortContainerShortName' => $ecucPortContainerShortName_s,
                            'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                            'PortPinShortName' => $ecucPortPinShortName_s
                        );
                        push(@Port_EcucProc::problem_a, \%problem_h);
                    }
                }

                #-------------------------------------------------------------------------------------------------------
                # Parse PortPinRbCallbackISRDefinition tag
                if ( defined($ecucPortPinCallbackISRDefinition_s) && ($ecucPortPinCallbackISRDefinition_s ne "") )
                {
                    # PortPin Container CallbackISRDefinition naming convention check
                    if ($ecucPortPinCallbackISRDefinition_s !~ m/^([A-Za-z0-9_]+)\/  (?# Module name)
                                                                  ([A-Za-z0-9_]+)\/  (?# Callback function)
                                                                  (RISE|FALL|EDGE)$  (?# Trigger mode)
                                                                /x)
                    {
                        # Wrong PortPinRbCallbackISRDefinition tag
                        # Update Problem array
                        my $problemLevel_s = 'WARN Port #W06';
                        my %problem_h =
                        (
                            'Level' => $problemLevel_s,
                            'Message' => "#\n" .
                                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                "#\n" .
                                "#   PortPinRbCallbackISRDefinition tag ignored!\n" .
                                "#     $ecucPortPinCallbackISRDefinition_s\n" .
                                "#\n" .
                                "#   PortPinRbCallbackISRDefinition tag must follow this rule:\n" .
                                "#     MODULE/CALLBACKFUNCTION/[RISE|FALL|EDGE]\n" .
                                "#\n" .
                                "#   Correct configuration of PortPin \"$ecucPortPinShortName_s\" ($ecucPortPinHwConnector_s) in\n" .
                                "#      --> PortConfigSet       \"$ecucPbCfg_ShortName_s\"\n" .
                                "#          +--> PortContainer  \"$ecucPortContainerShortName_s\"\n" .
                                "#\n" .
                                "#   configuration file: $ecucPortPin_FileRef_s\n" .
                                "#   module description: $ecucPortPin_Module_s\n" .
                                "#\n",
                            'PbCfgIdx' => $pb_idx,
                            'PortContainerShortName' => $ecucPortContainerShortName_s,
                            'PortPinHwConnector' => $ecucPortPinHwConnector_s,
                            'PortPinShortName' => $ecucPortPinShortName_s
                        );
                        push(@problem_a, \%problem_h);
                        # Set default value
                        $ecucPortPinCallbackISRDefinition_s = "MODULE/CALLBACKFUNCTION/RISE";
                    }
                }

                #-------------------------------------------------------------------------------------------------------
                # Create signal hash

                my %signal_h =
                (
                    'PbCfgShortName'               => $ecucPbCfg_ShortName_s,
                    'PbCfg_FileRef'                => $ecucPbCfg_FileRef_s,
                    'PbCfg_Module'                 => $ecucPbCfg_Module_s,
                    'PbCfgIdx'                     => $pb_idx,

                    'PortContainerShortName'       => $ecucPortContainerShortName_s,
                    'PortContainer_FileRef'        => $ecucPortContainer_FileRef_s,
                    'PortContainer_Module'         => $ecucPortContainer_Module_s,

                    'PortPinShortName'             => $ecucPortPinShortName_s,
                    'PortPinCustSpecName'          => $ecucPortPinCustSpecName_s,
                    'PortPinHwConnector'           => $ecucPortPinHwConnector_s,
                    'PortPin_FileRef'              => $ecucPortPin_FileRef_s,
                    'PortPin_Module'               => $ecucPortPin_Module_s,

                    'PortPinId'                    => "",     # later filled by GeneratePortPinId()
                    'PortPinHwPortBaseReg'         => "",     # later filled by Calculate()
                    'PortPinHwPortName'            => $ecucPortPinHwPortName_s,
                    'PortPinHwPort'                => $ecucPortPinHwPort_s,
                    'PortPinHwPin'                 => $ecucPortPinHwPin_s,
                    'PortPinDirection'             => $ecucPortPinDirection_s,
                    'PortPinDirectionChangeable'   => $ecucPortPinDirectionChangeable_s,
                    'PortPinStrength'              => $ecucPortPinStrength_s,
                    'PortPinCharacteristicInput'   => $ecucPortPinCharacteristicInput_s,
                    'PortPinCharacteristicOutput'  => $ecucPortPinCharacteristicOutput_s,
                    'PortPinLevelValue'            => $ecucPortPinLevelValue_s,
                    'PortPinInitialMode'           => \%ecucPortPinInitialMode_h,
                    'PortPinModeFunction'          => $ecucPortPinModeFunction_s,
                    'PortPinModeChangeable'        => $ecucPortPinModeChangeable_s,
                    'PortPinModes'                 => \%ecucPortPinModeHash_h,
                    'PortPinFeatures'              => \%ecucPortPinFeatureHash_h,
                    'PortPinCallbackISRDefinition' => $ecucPortPinCallbackISRDefinition_s,
                );

                if (!$signal_ignore_s)
                {
                    # Add to signal array
                    $signal_a[$pb_idx]{$ecucPortPinShortName_s} = \%signal_h;
                }
                else
                {
                    # Add to signal ignore array
                    $signal_ignore_a[$pb_idx]{$ecucPortPinShortName_s} = \%signal_h;
                }
            } #end foreach (PortPin)
        } #end foreach (PortContainer)
        # Update PB configuration counter if at least one valid PortPin configuration was found
        my $numPins = keys(%{$signal_a[$pb_idx]});
        if ($numPins > 0)
        {
            # Build PB DataSet Info Hash
            $pbDataSetInfo_h{$pb_idx} = $ecucPbCfg_ShortName_s;
            $pb_idx++;
        }
    } #end foreach (PostBuildConfig)

    DebugPrint("---", "\n", "L2 T0");

    return (\@signal_a, \@signal_ignore_a, \@intSig_a, \@intSig_ignore_a, \%pbDataSetInfo_h);
}

#---------------------------------------------------------------------------------------------------
#
# GeneratePortPinId
#
#---------------------------------------------------------------------------------------------------
## @fn void GeneratePortPinId($signal_Pa, $pbDataSetInfo_Ph)
# Generate PortPinId values for each PortPinContainer
#
# @param [IN] Reference to Signal array
# @param [IN] Reference to PostBuild Data Set Info hash
sub GeneratePortPinId
{
    my $signal_Pa = shift;
    my $pbDataSetInfo_Ph = shift;

    my @header = ("key", "val");            # Header names defining columns of define table
    my @data;                               # Array buffer containing data for defines
    my $pbSignal_Ph;
    my $pb_idx;
    my $portPinId = 0;
    my $maxPortPinId_s;
    my %pinId_h;
    my $genH_PinDefine_s = '';
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("BEGIN at", $debug_s, "L2 T0");

    # Loop over all PB configurations
    foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        DebugPrint("PbConfig: ", "$pb_idx", "L2");
        # Get all signals in this PB configuration
        $pbSignal_Ph = \%{$signal_Pa->[$pb_idx]};
        # Loop over all signals
        DebugPrint("Number of signals: ", scalar keys %$pbSignal_Ph, "L2");
        foreach my $pin_s (sort { ($pbSignal_Ph->{$a}{'PortPinHwConnector'} cmp $pbSignal_Ph->{$b}{'PortPinHwConnector'}) ||
                                  ($pbSignal_Ph->{$a}{'PortPinShortName'} cmp $pbSignal_Ph->{$b}{'PortPinShortName'}) } (keys %$pbSignal_Ph))
        {
            # Check if PortPinId exists for ShortName
            if (!defined($pinId_h{$pin_s}))
            {
                $pinId_h{$pin_s} = $portPinId++;
            }
            # Assign PortPinId to signal hash
            my $id_s = $pinId_h{$pin_s};
            $pbSignal_Ph->{$pin_s}{'PortPinId'} = $id_s;
            DebugPrint("[$pb_idx] Id =", sprintf("%2u  for (%s) %s", $pinId_h{$pin_s}, $pbSignal_Ph->{$pin_s}{'PortPinHwConnector'}, $pin_s), "L2 T0");
            # Create PortPin #define's
            @data = (["PortConf_PortPin_$pin_s",
                      $id_s]);
            $genH_PinDefine_s .= conf_process::GetCDefine(sprintf("Define for Index %2u %-6s  $pin_s", $id_s, sprintf("(0x%X)",$id_s)),
                                                          \@header,
                                                          \@data);
        }
    }
    # Create #define for maximum PortPin ID
    $maxPortPinId_s = $portPinId - 1;
    @data = (["PORT_PIN_MAX_ID",
              $maxPortPinId_s]);
    $genH_PinDefine_s .= conf_process::GetCDefine("Define for maximum PortPin ID",
                                                  \@header,
                                                  \@data);
    DebugPrint("PORT_PIN_MAX_ID:", $maxPortPinId_s, "L2");

    DebugPrint("---", "\n", "L2 T0");
    return (\$genH_PinDefine_s,
            \$maxPortPinId_s);
}

#---------------------------------------------------------------------------------------------------
#
# GetGeneral
#
#---------------------------------------------------------------------------------------------------
## @fn void GetGeneral($ecucValues_Ph)
# Checks the validity of the general configuration data and stores it in a more efficient structure
#
# @param [IN] Reference to the (complete) configuration hash
sub GetGeneral
{
    # Store supplied information and declare result hash
    my $ecucValues_Ph  = $_[0];
    my %PortGeneralConfig_h;

    # Get general information from ECUC values
    my $ecucGeneral_ph = $ecucValues_Ph->{'PortGeneral'};

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    DebugPrint("\$ecucGeneral_ph", $ecucGeneral_ph, "L3");
    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    DebugPrint("\$ecucGeneral_ph ^^^ at", $debug_s, "L3");

    if (!defined($ecucGeneral_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR Port #E13 in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No PortGeneral section found in ECU configuration parameters!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }

    # Validate and store the PortDevErrorDetect switch
    my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'PortDevErrorDetect'};
    if (!defined($ecucDevErrorDetect_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR Port #E14 in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No PortGeneral->PortDevErrorDetect setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $PortGeneralConfig_h{'PortDevErrorDetect'} = conf_process::GetBoolean($ecucDevErrorDetect_ph->{'content'}, 'PortGeneral->PortDevErrorDetect');

    # Validate and store the PortVersionInfoApi switch
    my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'PortVersionInfoApi'};
    if (!defined($ecucVersionInfoApi_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR Port #E15 in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No PortGeneral->PortVersionInfoApi setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $PortGeneralConfig_h{'PortVersionInfoApi'} = conf_process::GetBoolean($ecucVersionInfoApi_ph->{'content'}, 'PortGeneral->PortVersionInfoApi');

    # Validate and store the PortSetPinDirectionApi switch
    my $ecucSetPinDirectionApi_ph = $ecucGeneral_ph->{'PortSetPinDirectionApi'};
    if (!defined($ecucSetPinDirectionApi_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR Port #E16 in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No PortGeneral->PortSetPinDirectionApi setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $PortGeneralConfig_h{'PortSetPinDirectionApi'} = conf_process::GetBoolean($ecucSetPinDirectionApi_ph->{'content'}, 'PortGeneral->PortSetPinDirectionApi');

    # Validate and store the PortSetPinModeApi switch
    my $ecucSetPinModeApi_ph = $ecucGeneral_ph->{'PortSetPinModeApi'};
    if (!defined($ecucSetPinModeApi_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR Port #E17 in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No PortGeneral->PortSetPinModeApi setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $PortGeneralConfig_h{'PortSetPinModeApi'} = conf_process::GetBoolean($ecucSetPinModeApi_ph->{'content'}, 'PortGeneral->PortSetPinModeApi');

    # Validate and store the PortRefreshPortDirectionApi switch
    my $ecucRefreshPortDirectionApi_ph = $ecucGeneral_ph->{'PortRefreshPortDirectionApi'};
    if (!defined($ecucRefreshPortDirectionApi_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR Port #E18 in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No PortGeneral->PortRefreshPortDirectionApi setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $PortGeneralConfig_h{'PortRefreshPortDirectionApi'} = conf_process::GetBoolean($ecucRefreshPortDirectionApi_ph->{'content'}, 'PortGeneral->PortRefreshPortDirectionApi');

    return \%PortGeneralConfig_h;
}

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    # Filter path names and make them relative
    my $fname_s = __FILE__;
    conf_process::MakePathRelative($fname_s);
    $fname_s =~ s|\/\/|\/|g;
    return $fname_s;
}

#----------------------------------------------------------------------------------------------------------------------
# DebugPrint: Print debugging information
#----------------------------------------------------------------------------------------------------------------------
sub DebugPrint
{
    my $info_s = shift;
    my $data_ref = shift;
    my $level_times_s = shift;

    # Load general default settings
    my $level = 0;                              # Default debug level
    my $times = $PORT_DEBUG_TIMES;              # Number of printouts

    my $nameAction_s = (caller(1))[3] . "()";

    sub openFile
    {
        open ($FILEOUT, "> $path_log_s$debugLogFileName_s") or Exit("cannot open $debugLogFileName_s!\n");
        $FILEOUT->autoflush(1);
    }

    if (!defined $info_s)
    {
        print("# ERROR Port #U10: DebugPrint() $nameAction_s\n" .
              "# Info string needed as Input\n");
    }
    $data_ref = "" if (!defined $data_ref);

    if ( ($PORT_DEBUG_PRINT_LEVEL > 0) || ($PORT_DEBUG_FILE_LEVEL > 0) )
    {
        # Load actual settings
        if (defined $level_times_s)
        {
            $level = $1 if ($level_times_s =~ m/L(\d+)/);
            $times = $1 if ($level_times_s =~ m/T(\d+)/);
            print("[DEBUG-ERROR] Unsupported parameter \"$level_times_s\"\n") if ($level_times_s !~ m/L(\d+)|T(\d+)/);
        }
        # Load settings from DebugPrint Info hash
        $level = $debugPrint_info{$info_s}{'L'} if (defined $debugPrint_info{$info_s}{'L'});
        $times = $debugPrint_info{$info_s}{'T'} if (defined $debugPrint_info{$info_s}{'T'});
        if ( ($level <= $PORT_DEBUG_PRINT_LEVEL) || ($level <= $PORT_DEBUG_FILE_LEVEL) )
        {
            # Increment counter
            my $current_times = 0;
            $current_times = $debugPrint_info{$info_s}{'counter'} if (defined $debugPrint_info{$info_s}{'counter'});
            $current_times++;
            $debugPrint_info{$info_s}{'counter'} = $current_times;

            # Check if repeated print out limit is not yet reached
            if ( ($times == 0) ||
                 ($current_times <= $times) )
            {
                my $reftype = ref($data_ref);
                if (defined $reftype && $reftype =~ /ARRAY|HASH/)
                {
                    if ($level <= $PORT_DEBUG_PRINT_LEVEL)
                    {
                        print("[DEBUG] $nameAction_s $info_s=\n" . Dumper($data_ref));
                    }
                    if ($level <= $PORT_DEBUG_FILE_LEVEL)
                    {
                        openFile() if (!defined $FILEOUT);
                        print $FILEOUT ("$nameAction_s $info_s=\n" . Dumper($data_ref));
                    }
                }
                else
                {
                    # Set List separator
                    $" = '';
                    $data_ref = "\n$data_ref" if ($data_ref =~ m/\n.+/);
                    if ($level <= $PORT_DEBUG_PRINT_LEVEL)
                    {
                        print("[DEBUG] $nameAction_s $info_s $data_ref\n");
                    }
                    if ($level <= $PORT_DEBUG_FILE_LEVEL)
                    {
                        openFile() if (!defined $FILEOUT);
                        # No line numbers in Dump file
                        if ($info_s =~ m/ at$/ && $data_ref =~ m/ line \d+\.$/)
                        {
                            $info_s =~ s/ at$//;
                            $data_ref = "";
                        }
                        print $FILEOUT ("$nameAction_s $info_s $data_ref\n");
                    }
                }
            }
            elsif ( ($times != 0) && ($current_times == $times + 1) )
            {
                # Limit is reached
                if ($level <= $PORT_DEBUG_PRINT_LEVEL)
                {
                    print("[DEBUG] $nameAction_s $info_s <<< Output limit $times reached!\n");
                }
                if ($level <= $PORT_DEBUG_FILE_LEVEL)
                {
                    openFile() if (!defined $FILEOUT);
                    print $FILEOUT ("$nameAction_s $info_s <<< Output limit $times reached!\n");
                }
            }
        } #end if ($level)
    }
}

#----------------------------------------------------------------------------------------------------------------------
# GetDebugLevel()
#
# Returns the current Debug level
#----------------------------------------------------------------------------------------------------------------------
sub GetDebugLevel
{
    return ($PORT_DEBUG_PRINT_LEVEL > $PORT_DEBUG_FILE_LEVEL)?$PORT_DEBUG_PRINT_LEVEL:$PORT_DEBUG_FILE_LEVEL;
}

#-------------------------------------------------------------------------------------------------------------------
# Add pin details to pinInfo hash
sub BuildPinInfo
{
    my $pinInfo_Ph = shift;
    my $pin_Ph = shift;
    my $pb_idx = shift;

    # Direction
    my $dir_s = $pin_Ph->{'PortPinDirection'};
    $dir_s =~ s/PORT_PIN_DIRECTION_//;
    # Generate direction changeable info
    if ( (defined $pin_Ph->{'PortPinDirectionChangeable'}) && ($pin_Ph->{'PortPinDirectionChangeable'} == 1) )
    {
        # Add direction changeable info
        $dir_s .= " (changeable)";
    }
    $pinInfo_Ph->{$pb_idx}{'01-Direction'} = $dir_s;

    # Signal name
    $pinInfo_Ph->{$pb_idx}{'02-Signal'} = $pin_Ph->{'PortPinShortName'};

    # Output Level
    my $level_s = $pin_Ph->{'PortPinLevelValue'};
    $level_s =~ s/PORT_PIN_LEVEL_//;
    $pinInfo_Ph->{$pb_idx}{'03-Level'} = $level_s;

    # Driver strength
    my $strength_s = $pin_Ph->{'PortPinStrength'};
    $strength_s =~ s/PORT_PIN_STRENGTH_//;
    $pinInfo_Ph->{$pb_idx}{'04-Strength'} = $strength_s;

    # Initial mode
    # Extract PortPinIntialMode string from hash
    my @initialMode_a = keys %{$pin_Ph->{'PortPinInitialMode'}};
    my $initialMode_s = "@initialMode_a";
    $initialMode_s =~ s/PORT_PIN_MODE_//;
    # - Add mode changeable info
    my $modeChangeable_s = $pin_Ph->{'PortPinModeChangeable'};
    $initialMode_s .= " (changeable)" if ( (defined $modeChangeable_s) && ($modeChangeable_s == 1) );
    $pinInfo_Ph->{$pb_idx}{'05-Mode initial'} = $initialMode_s;

    # Additional modes
    # Extract PortPinModes from hash
    my @Mode_a = keys %{$pin_Ph->{'PortPinModes'}{'Output'}};
    push(@Mode_a, keys %{$pin_Ph->{'PortPinModes'}{'Input'}});
    my $Mode_s = join(", ", sort @Mode_a);
    $Mode_s =~ s/PORT_PIN_MODE_//g;
    $pinInfo_Ph->{$pb_idx}{'06-Mode change List'} = $Mode_s;

    # Input characteristic
    my $inputChar_s = $pin_Ph->{'PortPinCharacteristicInput'};
    $inputChar_s =~ s/PORT_PIN_CHARACTERISTIC_INPUT_//;
    $pinInfo_Ph->{$pb_idx}{'07-Characteristic In'} = $inputChar_s;

    # Output characteristic
    my $outputChar_s = $pin_Ph->{'PortPinCharacteristicOutput'};
    $outputChar_s =~ s/PORT_PIN_CHARACTERISTIC_OUTPUT_//;
    $pinInfo_Ph->{$pb_idx}{'08-Characteristic Out'} = $outputChar_s;

    # Feature List
    # Extract PortPinFeatures from hash
    my @features_a = keys %{$pin_Ph->{'PortPinFeatures'}};
    my $features_s = join(", ",@features_a);
    if ($features_s ne "")
    {
        $features_s =~ s/PORT_PIN_//g;
        $pinInfo_Ph->{$pb_idx}{'09-Features'} = $features_s;
    }

    # Callback
    my $callback_s = $pin_Ph->{'PortPinCallbackISRDefinition'};
    if (defined $callback_s)
    {
        $pinInfo_Ph->{$pb_idx}{'10-Callback'} = $callback_s;
    }

    # Port Pin SFR HW register
    my $register_s = $pin_Ph->{'PortPinHwPortBaseReg'};
    my $pin_s = $pin_Ph->{'PortPinHwPin'};
    if ($register_s =~ /^P\d+$/)
    {
        # Determine IOCRx register responsible for current pin
        my $numIOCR = "";
        for ($pin_s)
        {
            if    ($_ ~~ [0..3])   { $numIOCR = 0; }
            elsif ($_ ~~ [4..7])   { $numIOCR = 4; }
            elsif ($_ ~~ [8..11])  { $numIOCR = 8; }
            elsif ($_ ~~ [12..15]) { $numIOCR = 12; }
        }
        $register_s = "$register_s.IOCR$numIOCR";
    }
    elsif ($register_s =~ /^(.*)\[(\d+)\]$/)
    {
        # Add pin number to Base MSCR register number
        $pin_s += $2;
        $register_s = "SIUL.MSCR[$pin_s]";
    }
    $pinInfo_Ph->{$pb_idx}{'11-Register'} = $register_s;

    # File reference
    $pinInfo_Ph->{$pb_idx}{'12-FileRef'} = $pin_Ph->{'PortPin_FileRef'};

    # Module
    $pinInfo_Ph->{$pb_idx}{'13-Module'} = $pin_Ph->{'PortPin_Module'};
}

#-------------------------------------------------------------------------------------------------------------------
# This function defines which tags can be left out for the report
sub SkipTag
{
    my $tag_Ps = shift;
    my $pinInfo_Ph = shift;
    my $infoPBidx_s = shift;

    my $retVal_s = 0;

    # Skip tags not relevant for Inputs
    # (If direction is changeable then don't skip these tags)
    if ( defined($pinInfo_Ph->{$infoPBidx_s}{'01-Direction'}) && ($pinInfo_Ph->{$infoPBidx_s}{'01-Direction'} eq "IN") )
    {
        $retVal_s = 1 if ($$tag_Ps =~ /03-Level|04-Strength|08-Characteristic Out/);
    }

    # Skip tags not relevant for Outputs
    # (If direction is changeable then don't skip these tags)
    if ( defined($pinInfo_Ph->{$infoPBidx_s}{'01-Direction'}) && ($pinInfo_Ph->{$infoPBidx_s}{'01-Direction'} eq "OUT") )
    {
        $retVal_s = 1 if ($$tag_Ps =~ /07-Characteristic In/);
    }

    # Skip tags with default values
    $retVal_s = 1 if ( ($$tag_Ps =~ /06-Mode change List/) && ($pinInfo_Ph->{$infoPBidx_s}{'06-Mode change List'} =~ /^$pinInfo_Ph->{$infoPBidx_s}{'05-Mode initial'}$|^$/) );
    $retVal_s = 1 if ( ($$tag_Ps =~ /13-Module/) && ($pinInfo_Ph->{$infoPBidx_s}{'13-Module'} eq "N/A") );

    return $retVal_s;
}

#----------------------------------------------------------------------------------------------------------------------
# ExtractPostBuildName: Extracts the individual name from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: post build dataset name [IN]
#
# Example:
# Input:   "PortConfigSet_4cyl" or "PortConfigSet"
# Returns: The name suffix or "" if name is correct, otherwise conf process exits.
#----------------------------------------------------------------------------------------------------------------------
sub ExtractPostBuildName
{
  my $DataSetName_s  = $_[0];
  my $PBName_s;

  if ($DataSetName_s =~ /^PortConfigSet$/)
  {
      $PBName_s = "";
  }
  elsif ($DataSetName_s =~ /^PortConfigSet(_.+)$/)
  {
      $PBName_s = $1;
  }
  else
  {
      conf_process::Exit( "ERROR: $DataSetName_s is not a valid PostBuild configuration name!\n".
                          "Valid names are: PortConfigSet or PortConfigSet_<PostbuildName>");
  }

  return $PBName_s;
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to generate a #define
#
# Parameters:
# $_[0]: Name of the define to be generated
# $_[1]: Value which should be assigned to the define
#----------------------------------------------------------------------------------------------------------------------
sub CreateDefine {
    my $name_s  = shift();
    my $value_s = shift();

    return sprintf( "#define %-51s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}
