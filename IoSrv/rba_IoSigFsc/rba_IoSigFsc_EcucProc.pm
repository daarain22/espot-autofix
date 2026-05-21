#! /usr/bin/perl -w
#
########################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2015. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
########################################################################################################################
#

#----------------------------------------------------------------------------------------------------------------------
# Each function of this module belongs to exactly one build action
# The functions are implemented in the same order as they are called by the build framework

package rba_IoSigFsc_EcucProc;

#----------------------------------------------------------------------------------------------------------------------
use strict;
use warnings;
use conf_process;
use Data::Dumper; # used for dumping input hash


#**********************************************************************************************************************
# Actions
#**********************************************************************************************************************


#----------------------------------------------------------------------------------------------------------------------
# Forward: Forwards hardware configuration to the rba_IoExtFsc* submodules
#
# Parameters:
# No used parameters
# Assumes that configSets were parsed and sorted correctly
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
    # Store needed supplied information
    my $dirScript_s  = $_[2];

    # make available packet with classes for processing configuration
    # it's located here because outside it doesn't work because @INC doesn't contain
    # the directory where package is located!!! Bad practice, but no other way inside BCT.
    push( @INC, $dirScript_s );
    require rba_IoSigFsc_Classes;
    require rba_IoSigFsc_Library;

    # The library is an exporter, import everything that is exported by default
    rba_IoSigFsc_Library->import();


    ###################################################################################################################
    # Initial tasks
    ###################################################################################################################

    # Create initial log entry
    my $nameAction_s = WhoAmI() . '_Forward';
    conf_process::Log("Starting action '$nameAction_s'...");


    ###################################################################################################################
    # Get configuration hash
    ###################################################################################################################

    my $ecuc_ph = conf_process::Pop( WhoAmI() );

    ###################################################################################################################
    # Parse configuration sets
    ###################################################################################################################

    my @configSetObjects_a = ();
    foreach my $fscSet_ph ( getContainers($ecuc_ph, 'CFG_SET') )
    {
        my $configSet_ph = ConfigSet->new();
        $configSet_ph->parse( $fscSet_ph );

        # Check if this configuration set already exists
        if( grep({$_->name eq $configSet_ph->name}  @configSetObjects_a) )
        {
            exitErr([
                "$nameAction_s: ConfigSet " . $configSet_ph->name . " exists more than once",
                "--> check configuration of I/O Signals: \"rba_IoSigFsc_ConfigSet\""
            ]);
        }

        push(@configSetObjects_a, $configSet_ph);
    }
    # sort configuration sets by name
    @configSetObjects_a = sort({$a->name cmp $b->name}  @configSetObjects_a);



    ###################################################################################################################
    # Check resources for each configuration set
    ###################################################################################################################

    my $errStr_s = "";
    map({ $errStr_s .= $_->checkResources(); }  @configSetObjects_a);

    if($errStr_s ne "")
    {
        exitErr([
            "$nameAction_s: error(s) in configured resources",
            split("\n", $errStr_s)
        ]);
    }


    ###################################################################################################################
    # Forward configuration to subcomponents
    ###################################################################################################################

    map({ $_->push2Subcomp(); }  @configSetObjects_a);



    ###################################################################################################################
    # Forward public hardware configuration signals to rba_IoSigFsc - this way the rest of the script stays generic
    ###################################################################################################################

    my $availableHwConfig_ph = getAvailableHwConfig(\@configSetObjects_a);
    foreach my $hwConfig_s (sort(keys(%$availableHwConfig_ph)))
    {
        conf_process::Push
        (
            WhoAmI(),
            [WhoAmI()],
            {
                WhoAmI()    . '__KEY'   => { content => WhoAmI() },
                WhoAmI()    . '_Subcmp' =>
                {
                    Module                       => WhoAmI(),
                    WhoAmI()    . '_Subcmp__KEY' => {content => WhoAmI()},
                    WhoAmI()    . '_Signal' =>
                    {
                        WhoAmI() . '_Signal__KEY' => $availableHwConfig_ph->{$hwConfig_s},
                        WhoAmI() . '_SignalAlias' => $hwConfig_s,
                        WhoAmI() . '_SignalType'  => [{ content => 'GetConfig'}]
                    }
                },
            },
            '/RB/RBA/' . WhoAmI() . '/EcucModuleDefs'
        );
    }



    ###################################################################################################################
    # Final tasks
    ###################################################################################################################

    # Create final log entry
    conf_process::Log("Finished '$nameAction_s'");
    conf_process::Log(""); #add newline
}



#----------------------------------------------------------------------------------------------------------------------
# Generate: Generates all output files of this module
#
# Parameters:
# $_[1][0]: Destination paths for generated source files [IN]
# $_[1][1]: Destination paths for generated header files [IN]
# $_[2]:    Path to the perl-scripts                     [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate
{
    ###################################################################################################################
    # Initial tasks
    ###################################################################################################################

    # Store needed supplied information
    my $dirSources_s = $_[1][0];
    my $dirHeaders_s = $_[1][1];
    my $dirScript_s  = $_[2];

    # make available packet with classes for processing configuration
    push( @INC, $dirScript_s );

    require rba_IoSigFsc_Classes;
    require rba_IoSigFsc_Library;

    # The library is an exporter, import everything that is exported by default
    rba_IoSigFsc_Library->import();


    # Import perl module for this build action
    require rba_IoSigFsc_Generate;
    rba_IoSigFsc_Generate->import();

    require rba_IoSigFsc_SignalsValidate;
    rba_IoSigFsc_SignalsValidate->import();


    # Create initial log entry
    my $nameAction_s = WhoAmI() . '_Generate';
    conf_process::Log("Starting action '$nameAction_s'...");


    ###################################################################################################################
    # Get ecuc values and dump them
    ###################################################################################################################
    my $ecuc_ph = conf_process::Pop( WhoAmI() );
    conf_process::GenerateFile($dirHeaders_s . cfg()->{FILES}{INPUT_OUT}{DAT}, Data::Dumper->Dump([$ecuc_ph]));


    ###################################################################################################################
    # Parse the information that was pushed from the subcomponents
    ###################################################################################################################
    my $db_ph = {};
    $db_ph->{signals} = parseSignals($ecuc_ph);
    $db_ph->{defines} = parseDefines($ecuc_ph);



    ###################################################################################################################
    # Make sure every signal is configured only once for each subcomponent
    # Make sure every define is only defined once
    ###################################################################################################################

    # Signals
    foreach my $sig_ph (@{$db_ph->{signals}})
    {
        # Make sure every signal exists only once
        my @filter_a = grep({ $sig_ph->{mod} eq $_->{mod} }  @{$db_ph->{signals}});
        @filter_a    = grep({ $sig_ph->{pub} eq $_->{pub} }  @filter_a           );
        if(@filter_a > 1)
        {
            exitErr([
                "Public signal " . $sig_ph->{pub},
                "of module "     . $sig_ph->{mod},
                "is routed to more than one private signal!",
                "it is routed to:",
                join(",", map({ $_->{prv} }  @filter_a))
            ]);
        }
    }

    # Defines
    foreach my $def_ph (@{$db_ph->{defines}})
    {
        # Make sure every define exists only once
        my @filter_a = grep({ $def_ph->{pub} eq $_->{pub} }  @{$db_ph->{defines}});
        if(@filter_a > 1)
        {
            exitErr([
                "Public define " . $def_ph->{pub},
                "is mapped to more than one private define!",
                "it is mapped to:",
                join(",", map({ $_->{prv} }  @filter_a))
            ]);
        }
    }


    ###################################################################################################################
    # Parse general information
    ###################################################################################################################

    my $generalConf_ph = GeneralConf->new();
    $generalConf_ph->parse( $ecuc_ph );

    ###################################################################################################################
    # Parse configuration sets
    ###################################################################################################################

    my @configSetObjects_a = ();
    foreach my $fscSet_ph ( getContainers($ecuc_ph, 'CFG_SET') )
    {
        my $configSet_ph = ConfigSet->new();
        $configSet_ph->parse( $fscSet_ph );

        # Check if this configuration set already exists
        if( grep({$_->name eq $configSet_ph->name}  @configSetObjects_a) )
        {
            exitErr([
                "$nameAction_s: ConfigSet " . $configSet_ph->name . " exists more than once",
                "--> check configuration of I/O Signals: \"rba_IoSigFsc_ConfigSet\""
            ]);
        }

        push(@configSetObjects_a, $configSet_ph);
    }
    # sort configuration sets by name
    @configSetObjects_a = sort({$a->name cmp $b->name}  @configSetObjects_a);


    ###################################################################################################################
    # Check resources for each configuration set
    ###################################################################################################################

    my $errStr_s = "";
    map({ $errStr_s .= $_->checkResources(); }  @configSetObjects_a);

    if($errStr_s ne "")
    {
        exitErr([
            "$nameAction_s: error(s) in configured resources",
            split("\n", $errStr_s)
        ]);
    }


    ###################################################################################################################
    # Generate inline code
    ###################################################################################################################

    GenerateCfgInl(
        $nameAction_s,
        $dirScript_s,
        $dirHeaders_s,
        $db_ph->{signals}
    );



    ###################################################################################################################
    # Generate Cfg header
    ###################################################################################################################

    GenerateCfgH(
        $nameAction_s,
        $dirScript_s,
        $dirHeaders_s,
        $db_ph->{signals},
        $db_ph->{defines},
        $generalConf_ph,
        \@configSetObjects_a
    );



    ###################################################################################################################
    # Generate Pbcfg header and source
    ###################################################################################################################

    GeneratePbCfg(
        $nameAction_s,
        $dirScript_s,
        $dirHeaders_s,
        \@configSetObjects_a
    );



    ###################################################################################################################
    # Create a report
    ###################################################################################################################

    # General configuration
    my $report_s = $generalConf_ph->report() . "\n";

    # Configuration sets
    map({ $report_s .= $_->report() . "\n" }  @configSetObjects_a );

    # Signal mapping table
    $report_s .= reportHeadline('Signal mapping table');
    $report_s .=       sprintf("    %-50s%-50s%s\n", "Public",  "Private", "Component");
    map({ $report_s .= sprintf("    %-50s%-50s%s\n", $_->{pub}, $_->{prv}, $_->{mod}  ) }  @{$db_ph->{signals}});

    # Define mapping table
    $report_s .= reportHeadline('Define mapping table');
    $report_s .=       sprintf("    %-50s%s\n", "Public",  "Private");
    map({ $report_s .= sprintf("    %-50s%s\n", $_->{pub}, $_->{prv}) }  @{$db_ph->{defines}});

    conf_process::GenerateFile($dirHeaders_s . cfg()->{FILES}{REPORT_OUT}{DAT}, $report_s);



    ###################################################################################################################
    # Final tasks
    ###################################################################################################################

    # Create final log entry
    conf_process::Log("Finished '$nameAction_s'");
    conf_process::Log(""); #add newline
}


#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}
