#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:BASD$
# $Namespace_:\Comp\rba_Dme$
# $Class_____:PM$
# $Name______:rba_Dme_EcucProc$
# $Variant___:AR40.4.0.0$
# $Revision__:1$
#**********************************************************************************************************************
#</BASDKey>

package rba_Dme_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

my $opt_debug = 0;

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
    my $path_report_s   = $_[1][6];
    my $path_scripts_s  = $_[2];

    ###################################################
    # Create Paths to all generated files and inputfiles
    ###################################################
    my $Dme_CfgH_FileName_s    = $path_headers_s. 'rba_Dme_Cfg.h';
    my $Dme_ht_FileName_s      = $path_scripts_s. 'rba_Dme_Cfg.ht';
    #my $Dme_report_FileName_s  = $path_report_s.  'rba_Dme_Report.txt';

    # Get current function name
    my $nameAction_s = (caller(0))[3];
    my $ecucGeneral_ph;

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop("rba_Dme");

    # Check if there is rba_Dme configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        $ecucGeneral_ph = GetGeneralConfig($ecuc_ph);
    }
    else
    {
        conf_process::Exit("No Dme configuration present existing.");
    }

    debug(\$ecuc_ph,'$ecuc_ph');
    debug(\$ecucGeneral_ph,'$ecucGeneral_ph');
    ###################################################
    # Write the filled out template to the output file
    ###################################################
    conf_process::GenerateFile($Dme_CfgH_FileName_s,   GenerateCfgH  ( $Dme_ht_FileName_s, $ecucGeneral_ph ));
    #conf_process::GenerateFile($Dme_report_FileName_s, GenerateReport( $Dme_rt_FileName_s, $ecucGeneral_ph ));

    conf_process::Log("File generation finished.");

    return;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneralConfig: Generates the pre-compile time header file
#
# Parameters: [0]: Configuration from ecuc_values
# $_[0]: $ecuc_ph -> reference to ECUC-values which are provided via pop::conf_process [IN]
#
# return:  Reference to general configuration  [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneralConfig
{
    my ($ecuc_ph) = @_;

    my %GeneralConfig_h;  # return value

    # rba_Dme_AmuSupport
    $GeneralConfig_h{AmuSupport} = conf_process::GetBoolean($$ecuc_ph{rba_Dme_General}{rba_Dme_AmuSupport}{content});

    # rba_Dme_DisableByTprot
    $GeneralConfig_h{DisableByTprot} = conf_process::GetBoolean($$ecuc_ph{rba_Dme_General}{rba_Dme_DisableByTprot}{content});

    # rba_Dme_TprotIsOptional
    if ((exists $$ecuc_ph{rba_Dme_General}{rba_Dme_TprotIsOptional}))
    {
        $GeneralConfig_h{TprotIsOptional} = conf_process::GetBoolean($$ecuc_ph{rba_Dme_General}{rba_Dme_TprotIsOptional}{content});
    }
    else
    {
        # TPROT is required by default ( = not optional)
        $GeneralConfig_h{TprotIsOptional} = 0;
    }

    # It is assumed, that rba_Etks.h is available if module Etks is present.
    $GeneralConfig_h{EtksPresent} = conf_process::IsModuleExistent("rba_Etks");

    # rba_Dme_UnsortedVectTab
    if ((exists $$ecuc_ph{rba_Dme_General}{rba_Dme_UnsortedVectTab}))
    {
        $GeneralConfig_h{UnsortedVectTab} = conf_process::GetBoolean($$ecuc_ph{rba_Dme_General}{rba_Dme_UnsortedVectTab}{content});
    }
    else
    {
        $GeneralConfig_h{UnsortedVectTab} = 0;
    }


    # process list of user names
    if ( exists $$ecuc_ph{rba_Dme_User})
    {
        my @UserName_a;

        # Collect the user names into an array. Convert to upper case.
        foreach my $User (@{$$ecuc_ph{rba_Dme_User}})
        {
            push @UserName_a, uc($$User{rba_Dme_User__KEY}{content});
        }

        # ensure that user id fits in a uint8 variable
        if (scalar(@UserName_a) > 255)
        {
            conf_process::Exit("Maximum of 255 DME users exceeded");
        }

        # Sort the array and forward only non duplicate entries.
        @UserName_a = sort @UserName_a;
        my $previous_entry = "";
        foreach my $entry (@UserName_a)
        {
            if (length($entry) > 20)
            {
                conf_process::Exit("User name is longer than 20 characters: ".$entry);
            }
            if( $entry ne $previous_entry )
            {
                push @{$GeneralConfig_h{UserName}}, $entry;
            }
            $previous_entry = $entry;
        }
    }
    else
    {
        # add dummy user
        push @{$GeneralConfig_h{UserName}}, "DO_NOT_USE";
    }


    return \%GeneralConfig_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    my ($ht_FileName_s, $ecucGeneral_ph) = @_;

    my $CfgH_s       = '';
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    my $defines_s .="#define RBA_DME_CFG_PRV_GENERATED\n";

    # Create #defines for rba_Dme
    $defines_s .="\n/* RBA_DME_CFG_AMU_ENABLE must be defined to provide support for consistent AMU data. */";
    if ($$ecucGeneral_ph{AmuSupport})
    {
        $defines_s .="\n#define RBA_DME_CFG_AMU_ENABLE\n";
    }
    else
    {
        $defines_s .="\n//RBA_DME_CFG_AMU_ENABLE is not defined !!\n";
    }

    $defines_s .="\n/* RBA_DME_CFG_DISABLE_BY_TPROT must be defined to check for tuning protection before enabling calibration support. */";
    if ($$ecucGeneral_ph{DisableByTprot})
    {
        $defines_s .="\n#define RBA_DME_CFG_DISABLE_BY_TPROT\n";
    }
    else
    {
        $defines_s .="\n//RBA_DME_CFG_DISABLE_BY_TPROT is not defined !!\n";
    }

    $defines_s .="\n/* RBA_DME_CFG_TPROT_OPTIONAL enables calibration support even if ECUSECUSRV0 block is not present at runtime.".
                 "\n   This enables compatibility to early prototype ECUs without ECUSECUSRV. */";
    if ($$ecucGeneral_ph{TprotIsOptional})
    {
        $defines_s .="\n#define RBA_DME_CFG_TPROT_OPTIONAL\n";
    }
    else
    {
        $defines_s .="\n//RBA_DME_CFG_TPROT_OPTIONAL is not defined !!\n";
    }

    $defines_s .="\n/* RBA_DME_CFG_ETKS_ENABLE must be defined for resource sharing if ETKS component is present and enabled in Distab. */";
    if ($$ecucGeneral_ph{EtksPresent})
    {
        $defines_s .="\n#define RBA_DME_CFG_ETKS_ENABLE\n";
    }
    else
    {
        $defines_s .="\n//RBA_DME_CFG_ETKS_ENABLE is not defined !!\n";
    }

    $defines_s .="\n/* RBA_DME_CFG_UNSORTED_VECTTAB enables support for unsorted PTA/DSERAP Vector table. CAUTION: requires a lot of runtime on big datasets if enabled! */";
    if ($$ecucGeneral_ph{UnsortedVectTab})
    {
        $defines_s .="\n#define RBA_DME_CFG_UNSORTED_VECTTAB\n";
    }
    else
    {
        $defines_s .="\n//RBA_DME_CFG_UNSORTED_VECTTAB is not defined !!\n";
    }

    #generate user name define
    $defines_s .="\n\n";
    my $ctUser = 0;
    foreach my $UserName (@{$$ecucGeneral_ph{UserName}})
    {
        $defines_s .= "#define RBA_DME_USER_" . uc($UserName) . "  $ctUser"."u\n";
        $ctUser++;
    }
    $defines_s .= "\n#define RBA_DME_NUM_USER  $ctUser"."u   /* number of DME users */\n";

    my $typedefs_s = "";

    # Load the template file
    conf_process::Log("Loading template file \"$ht_FileName_s\".");

    open(TEMPLATE, '<', $ht_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $ht_FileName_s file \"$ht_FileName_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $CfgH_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Insert the generated configuration into template
    $CfgH_s =~ s/<\/DEFINES\/>/$defines_s/g;
    $CfgH_s =~ s/<\/TYPEDEFS\/>/$typedefs_s/g;

    return $CfgH_s;
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates the report-file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated report-file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{
    # Store supplied information
    my ($rt_FileName_s, $ecucGeneral_ph, ) = @_;

    my $Report_s       = '';
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # Load the template file
    conf_process::Log("Loading template file \"$rt_FileName_s\".");

    open(TEMPLATE, '<', $rt_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $rt_FileName_s file \"$rt_FileName_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $Report_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    return $Report_s;
}

#---------------------------------------------------------------------------------------------------
# Some Service functions ....
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# debug
#
# Parameter: reference to Value, string
#
# This function writes the content of a Value, the date and a position information to $LogFile.
# It is called this way: svbb_debug(\%hash,  "DebugPosition_1");
#                        svbb_debug(\@array, "DebugPosition_2");
#                        svbb_debug(\$scalar,"DebugPosition_3");
#
# the Output is like this:
#  "DebugPosition_3                                    Date Time   "
#  "Content of value                                               "
#  " ....                                                          "
#---------------------------------------------------------------------------------------------------
sub debug
{
    my ( $Value, $Position ) = @_;
    my $LogFile            = 'C:\temp\Debug_rba_dme_process.pm.log';
    my $Position_MaxLength = 50;

    if ( $opt_debug == 1 )
    {

        $Data::Dumper::Indent = 2;

        ####### Calculate date and time: #############
        my ( $sec, $min, $hour, $mday, $mon, $year, $wday, $ydat, $isdst ) = localtime();
        $mon  = $mon + 1;
        $year = $year + 1900;
        if ( length($mon) == 1 )  { $mon  = "0$mon"; }
        if ( length($mday) == 1 ) { $mday = "0$mday"; }
        if ( length($hour) == 1 ) { $hour = "0$hour"; }
        if ( length($min) == 1 )  { $min  = "0$min"; }
        if ( length($sec) == 1 )  { $sec  = "0$sec"; }
        my $Xdate = $mday . "." . $mon . "." . $year;
        my $Xtime = $hour . ":" . $min . ":" . $sec;

        ####### Write debug-information to logfile: #############
        open( my $LOGFILE, '>>', $LogFile ) or warn "Can't open LogFile: $!\n";

        print $LOGFILE sprintf( "%-*s %s", $Position_MaxLength, $Position, $Xdate . " " . $Xtime );
        print $LOGFILE "\n" . Dumper($Value);

        close $LOGFILE or warn "Error closing $LogFile: $!";
    }
    return;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
  1;
}
