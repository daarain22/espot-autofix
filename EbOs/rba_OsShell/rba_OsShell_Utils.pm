#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:$
# $Namespace_:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
#**********************************************************************************************************************
#</BASDKey>

####################################################################################################
# OS Utils
#
# Author: CDG-SMT/ESB2 - Meyer, Klaus-Gerd
####################################################################################################

=head1 NAME

B<rba_OsShell_Utils.pm> - library of helper function for generating a RTAOS configuration for MDG1

=head1 VERSION

Version: see CMS

=head1 DESCRIPTION

This module is a library of helper function for generating a RTA-OS configuration for MDG1 from core script
configuration build. This module script is used by B<rba_OsShell_Process.pl> and B<rba_OsShell_PostProcess.pm>.

=cut

package rba_OsShell_Utils;

use strict;
use warnings;

use XML::LibXML;        #used to write RTAOS arxml file (Autosar Workbench 1.4.1 or newer is needed!)
use POSIX qw (ceil);    #ceil returns the smalles integer, greater or equal to the given argument
use File::Basename;     #get basename, basedir...

#use Data::Dumper;
#open (my $fh, '>', './Dumper_rbaOsShell_confparam.txt');
#print $fh Dumper( \@osError );
#close $fh;

#todo: Introduce a TRAP Type to distinguish between ISR and TRAPs ($osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'TYPE'})

####################################################################################################
# Global variables
####################################################################################################

#List of known software Task types (regex syntax) for checking allowed types
my $osKnownSoftwareTypes = '^SOFTWARE$|^INIT$';

my $OS_MINISRPRIO = 1;  #the smallest possible ISR priority

####################################################################################################
# Public Subroutines
####################################################################################################

=head1 FUNCTIONS

=head2 Common Functions

=cut

#   #========================#
#   # Subroutine pushToArxml #
#   #========================#

=head3 Subroutine: pushToArxml()

Push all data relevant for BSWMD/SWCD file generation to the central ARXML generator.

    Input paramters:  $osConfig_hr
    Returns: nothing  (only does forwarding)

=cut

sub pushToArxml
{
    my $osConfig_hr = $_[0];    #Hash ref to OS config
    my $l_TaskRespTimeMon_hr = $_[1];    #Hash ref to the list of task relevant for response time monitoring feature
    my $OsConfigProcessPop = $_[2];    #Hash ref to os config
    my $ResourceConfig = $_[3];  #Hash Ref to Resource Config

    # Generate one measurement per task (with the same name as the task counter generated in rba_OsShell_PostProcess.pl)
    my @osCounters = ();
    # Calibration parameter for Stack Threshold Switch Variable
    my @CalParam_Stack_Threshold = ();
    #Measurement Variable for Stack Threshold Table
    my @ThresholdTable = ();

    foreach my $taskname ( @{$osConfig_hr->{'TASKLIST'}} )    #foreach Taskname
    {
        my $taskCounterSuffix = $taskname;
        $taskCounterSuffix =~ s/^OS_//;
        $taskCounterSuffix =~ s/_//g;
        my $taskCounterShortName = 'rba_OsShell_Cntr' . $taskCounterSuffix;
        my $taskCounterLongName  = 'OS task counter for the ' . $taskname;
        push @osCounters,
        {
            'rba_ArxmlGen_Measurement__KEY'       => {'content' => $taskCounterShortName},
            'rba_ArxmlGen_MeasCategory'           => {'content' => 'Simple'},
            'rba_ArxmlGen_MeasDispFormat'         => {'content' => '%5.0f'},
            'rba_ArxmlGen_MeasLongName'           => {'content' => $taskCounterLongName},
            'rba_ArxmlGen_MeasAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
            'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_OsShell/rba_OsShell_TaskCounterType'}
        };
    }


    # Generate one measurement per important error counter
    foreach my $dat ( ( ['rba_OsShell_cntrErrSum', 'OS overall error counter'],
                        ['rba_OsShell_cntrErrLimitSum', 'OS E_OS_LIMIT error counter'],
                        ['rba_OsShell_cntrErrAccess', 'OS E_OS_ACCESS error counter'],
                        ['rba_OsShell_cntrErrCallevel', 'OS E_OS_CALLEVEL error counter'],
                        ['rba_OsShell_cntrErrNoFunc', 'OS E_OS_NOFUNC error counter'],
                        ['rba_OsShell_cntrErrResource', 'OS E_OS_RESOURCE error counter'],
                        ['rba_OsShell_cntrErrState', 'OS E_OS_STATE error counter'],
                        ['rba_OsShell_cntrErrValue', 'OS E_OS_VALUE error counter'],
                        ['rba_OsShell_cntrErrId', 'OS E_OS_ID error counter'],
                      ) )
    {
        push @osCounters,
        {
        'rba_ArxmlGen_Measurement__KEY'       => {'content' => @{$dat}[0]},
        'rba_ArxmlGen_MeasCategory'           => {'content' => 'Simple'},
        'rba_ArxmlGen_MeasDispFormat'         => {'content' => '%5.0f'},
        'rba_ArxmlGen_MeasLongName'           => {'content' => @{$dat}[1]},
        'rba_ArxmlGen_MeasAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
        'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_OsShell/rba_OsShell_ErrorCounterType'}
        };
    }

    foreach my $taskname ( @{$osConfig_hr->{'TASKLIST'}} )    #foreach Taskname
    {
        my $taskCounterSuffix = $taskname;
        $taskCounterSuffix =~ s/^OS_//;
        $taskCounterSuffix =~ s/_//g;
        my $taskCounterShortName = 'rba_OsShell_CntrErrLimit' . $taskCounterSuffix;
        my $taskCounterLongName  = 'Limit error counter for ' . $taskname;
        push @osCounters,
        {
            'rba_ArxmlGen_Measurement__KEY'       => {'content' => $taskCounterShortName},
            'rba_ArxmlGen_MeasCategory'           => {'content' => 'Simple'},
            'rba_ArxmlGen_MeasDispFormat'         => {'content' => '%5.0f'},
            'rba_ArxmlGen_MeasLongName'           => {'content' => $taskCounterLongName},
            'rba_ArxmlGen_MeasAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
            'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_OsShell/rba_OsShell_ErrorCounterType'}
        };
    }


    # Generate measurements for task response time monitoring
    foreach my $task (keys %{ $l_TaskRespTimeMon_hr })
    {
        push @osCounters,
        {
        'rba_ArxmlGen_Measurement__KEY'       => {'content' => "rba_OsShell_TaskRespTime_$task"},
        'rba_ArxmlGen_MeasCategory'           => {'content' => 'Struct'},
        'rba_ArxmlGen_MeasDispFormat'         => {'content' => '%5.0f'},
        'rba_ArxmlGen_MeasLongName'           => {'content' => "Task response time monitorin for $task"},
        'rba_ArxmlGen_MeasAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
        'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_OsShell/rba_OsShell_TaskRespTime_ApplDataType'}
        };
    }

    if(($ResourceConfig->{'rba_OsShell_ResourceConfiguration_Switch'}{'content'} eq 'ResourceON') &&
    ($ResourceConfig->{'rba_OsShell_StackLimitConfiguration_Switch'}{'content'} eq 'Enabled'))
    {
        push @ThresholdTable,
        {
        'rba_ArxmlGen_Measurement__KEY'       => {'content' => "rba_MultiStackTrace_ThresholdTable"},
        'rba_ArxmlGen_MeasCategory'           => {'content' => 'Array'},
        'rba_ArxmlGen_MeasDispFormat'         => {'content' => '%5.0f'},
        'rba_ArxmlGen_MeasLongName'           => {'content' => "Threshold table for Configured Limits"},
        'rba_ArxmlGen_MeasAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
        'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_OsShell/rba_MultiStackTrace_ThresholdTable_ApplArrDataType'}
        };

        push @CalParam_Stack_Threshold,
        {
           'rba_ArxmlGen_CalParam__KEY'           => {'content' => 'rba_MultiStackTrace_ThresholdSwitch'},
           'rba_ArxmlGen_CalParamLongName'        => {'content' => 'Select the Stack Limit Threshold Range from 0-5'},
           'rba_ArxmlGen_CalParamInitValue'          => {'content' => '0'},
           'rba_ArxmlGen_CalParamDispFormat'        => {'content' => '%5.0f'},
           'rba_ArxmlGen_CalParamCategory'        => {'content' => 'Simple'},
           'rba_ArxmlGen_CalParamAddrMethodRef'        => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
           'rba_ArxmlGen_CalParamApplDataTypeOwnRef'         => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_OsShell/rba_OsShell_BitType'},
        };

    }

	# perform frequence conversion into tick duration
    my $StopWatchFreq = $OsConfigProcessPop->{'OsOS'}{'OsTicksPerSecond'}{'content'};
    $StopWatchFreq = 1000000/$StopWatchFreq;
    @osCounters = (@osCounters,@ThresholdTable);
    conf_process::Push
    (
        'OS',
        ['rba_ArxmlGen'],
        {
            'rba_ArxmlGen__KEY'  => {'content' => 'rba_ArxmlGen'},
            'rba_ArxmlGen_Comp' =>
            {
                'rba_ArxmlGen_Comp__KEY'          => {'content' => 'rba_OsShell'},
                'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
                'rba_ArxmlGen_CompId'             => {'content' => '255'},
                'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'false'},
                'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
                'rba_ArxmlGen_CompLongName'       => {'content' => 'Operating system shell for DGS'},
                'rba_ArxmlGen_CompVersionAr'      => {'content' => '4.0.3'},
                'rba_ArxmlGen_CompVersionSw'      => {'content' => '1.0.0'},
                'rba_ArxmlGen_CompuMethod'        => [
                    {
                        'rba_ArxmlGen_CompuMethod__KEY'           => {'content' => 'rba_OsShell_TaskRespTime_CompMethod'},
                        'rba_ArxmlGen_CompuMethodCategory'        => {'content' => 'Linear'},
                        'rba_ArxmlGen_CompuMethodFactor'          => {'content' => "$StopWatchFreq"},  # frequence depends on the hardware
                        'rba_ArxmlGen_CompuMethodLongName'        => {'content' => 'Task response time computation method'},
                        'rba_ArxmlGen_CompuMethodUnitRef'         => {'content' => '/RB/RBA/rba_OsShell/Units/MicroSec'},
                    },
                ],
                'rba_ArxmlGen_ApplDataType'       => [
                    {
                        'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_OsShell_TaskCounterType'},
                        'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                        'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
                        'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Application data type for OS task counters'},
                        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
                        'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
                    },
                    {
                        'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_OsShell_ErrorCounterType'},
                        'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                        'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
                        'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Application data type for OS error counters'},
                        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
                        'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
                    }
                ],

                'rba_ArxmlGen_CalParam'        => \@CalParam_Stack_Threshold,


                'rba_ArxmlGen_Measurement'        => \@osCounters
            },
        },
        '/RB/RBA/rba_ArxmlGen/EcucModuleDefs'
    );

    return;
}   #End of sub pushToArxml


#   #=========================#
#   # Subroutine writeXFileOs #
#   #=========================#

=head3 Subroutine: writeXFileOs()

Generate a 'classic' OS XML config file, but write as little as possible XML tags to this file.
This file is needed as input for tools like DAMOS/MCOP as input file for their needs.

    Input paramters:  XML-Filename, $osConfig_hr
    Returns: nothing  (write immediately to file)

=cut

sub writeXFileOs
{
    my $genOsXmlOutFile = $_[0];    #Name of generated C output output file
    my $osConfig_hr     = $_[1];    #Hash ref to OS config

    open (my $outfh, '>', $genOsXmlOutFile) or die $!;

    # Create the whole xml data as a string
    my $xmldata ='<?xml version="1.0"?>' . "\n" .
                 '<!-- The only purpose of this file is to deliver OS config values to ICE/MCOP/EHOOKS/RESOURCE tool. -->' . "\n" .
                 '<CONF>' . "\n" .
                 '<NAME>OS-Configuration</NAME>' . "\n" .
                 '  <OSCFG>' . "\n" ;

    #write as little as possible tags, only for DAMOS/MCOP/ICE etc.
    my $t;
    $xmldata .= "    <OS_GENERALCFG>\n";
    $t = $osConfig_hr->{'RTA_GENERALCFG'}{'RTAOS_MAX_USED_PREEMPPRIO'} + 1;
    $xmldata .= "      <OS_MINISRPRIO>$t</OS_MINISRPRIO>\n";
    $t = $osConfig_hr->{'RTA_GENERALCFG'}{'RTAOS_MAX_USED_COOPPRIO'} + 1;
    $xmldata .= "      <OS_MINPREEMPPRIO>$t</OS_MINPREEMPPRIO>\n";
    $xmldata .= "    </OS_GENERALCFG>\n\n";

    #write Application Mappings
    $xmldata .= "    <OS_APPLICATIONIDMAPPINGS>\n";
    foreach ( keys %{$osConfig_hr->{'RTA_GENERALCFG'}{'APPLICATIONIDS'}} )
    {
        $xmldata .= "      <OS_APPLICATIONIDMAPPING>\n";
        $xmldata .= "        <OS_APPLICATIONID>$_</OS_APPLICATIONID>\n";
        $xmldata .= "        <CORENUMBER>$osConfig_hr->{'RTA_GENERALCFG'}{'APPLICATIONIDS'}{$_}</CORENUMBER>\n";
        $xmldata .= "      </OS_APPLICATIONIDMAPPING>\n";
    }
    $xmldata .= "    </OS_APPLICATIONIDMAPPINGS>\n\n";

    # Write Task body in XML format
    foreach my $taskname ( @{$osConfig_hr->{'TASKLIST'}}, @{$osConfig_hr->{'ISRLIST'}} ) #all used Tasks (Software + ISR)
    {
        my $os_type = $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'TYPE'};
        my $tprio = $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'};

        #if ISR-Type: add the RTAOS_MAX_USED_PREEMPPRIO number to emulated a linear taskprio and isrprio like ERCOSEK has (for MCOP/DAMOS)
        $tprio += $osConfig_hr->{'RTA_GENERALCFG'}{'RTAOS_MAX_USED_PREEMPPRIO'} if $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'TYPE'} eq 'ISR';

        $xmldata .= "    <OS_TASK>\n";
        $xmldata .= "      <OS_TASKNAME>$taskname</OS_TASKNAME>\n";
        $xmldata .= "      <OS_APPLICATIONID>$osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OWNINGAPP'}</OS_APPLICATIONID>\n" if exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OWNINGAPP'};
        $xmldata .= "      <OS_TASKTYPE>$os_type</OS_TASKTYPE>\n";

        if ( exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CHAIN'} )
        {
            $xmldata .= "      <OS_CHAINTASK>$osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CHAIN'}</OS_CHAINTASK>\n";
        }

        $xmldata .= "      <OS_TASKPRIORITY>$tprio</OS_TASKPRIORITY>\n";
        $xmldata .= "      <OS_TASKCYCLE>$osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OS_TASKCYCLE'}</OS_TASKCYCLE>\n" if exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OS_TASKCYCLE'};
        $xmldata .= "      <OS_TSKMR>$osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OS_TSKMR'}</OS_TSKMR>\n" if exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OS_TSKMR'};

        foreach ( @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}} )
        {
            if ( exists $osConfig_hr->{'REQUIRED'}{$_} )   #only write required processes
            {
                $xmldata .= "      <OS_PROCESS>$_</OS_PROCESS>\n";
            }
        }

        $xmldata .= "    </OS_TASK>\n\n";
    }

    #close XML tags
    $xmldata .= "  </OSCFG>\n" .
                "</CONF>\n";

    print $outfh $xmldata;
    close($outfh);

    return;
}   #End of sub writeXFileOs



#   #==========================#
#   # Subroutine writeXFileRta #
#   #==========================#

=head3 Subroutine: writeXFileRta()

This subroutine reads the RTAOS config file, insert or changes values and outputs a new RTA-OS ARXML file.
Set CPU-Freq., Timer-Freq. and expiry points, depending on core system frequency setting (OS_STMFREQ).

    Input parameters:  Filename of RTAOS config in file and new out file, $osConfig_hr
    Returns: nothing (write new ARXML-File)

=cut

#todo: add more and better error checks

sub writeXFileRta
{
    my $rtaConfInFile   = $_[0];    #Name of ARXML input file
    my $rtaConfOutFile  = $_[1];    #Name of ARXML output file
    my $osConfig_hr     = $_[2];    #Hash ref to OS config

    my $freq = $osConfig_hr->{'OS_GENERALCFG'}{'OS_STMFREQ'};           #freq = CPU freq [Hz]


    # XML Parser constructor
    my $parser = XML::LibXML->new(no_blanks=>1);

    # Parse XML data into a DOM like data structure
    my $doc = $parser->parse_file($rtaConfInFile);

    my @nodes = $doc->getElementsByTagName('ECUC-NUMERICAL-PARAM-VALUE');

    foreach my $node (@nodes)
    {
        foreach my $node2 ( $node->childNodes() )
        {
             #set OsCyclesPerSecond, OsTicksPerSecond (CPU clock freq)
             if ( $node2->nodeName eq 'DEFINITION-REF' and ( $node2->textContent eq '/AUTOSAR_Os/EcucModuleDefs/Os/OsOS/OsCyclesPerSecond' or
                                                             $node2->textContent eq '/AUTOSAR_Os/EcucModuleDefs/Os/OsOS/OsTicksPerSecond' ) )
             {
                 my $nx = $node2->nextSibling();    #goto VALUE node
                 $nx = $nx->firstChild();           #goto text of VALUE node
                 $nx->setData($freq);               #set new freq Value
             }

             #convert timetable duration into timer ticks (duration defined in microseconds) and
             #convert timetable expiry points into timer ticks (expiry points in microseconds)
             if ( $node2->nodeName eq 'DEFINITION-REF' and ( $node2->textContent eq '/AUTOSAR_Os/EcucModuleDefs/Os/OsScheduleTable/OsScheduleTableDuration' or
                                                             $node2->textContent eq '/AUTOSAR_Os/EcucModuleDefs/Os/OsScheduleTable/OsScheduleTableExpiryPoint/OsScheduleTblExpPointOffset' ) )
             {
                 my $nx = $node2->nextSibling();    #goto VALUE node
                 $nx = $nx->firstChild();           #goto text of VALUE node
                 my $nf = sprintf( "%.0f", $freq*$nx->textContent()/1000000 ); #calc true CPU freq
                 $nx->setData($nf);                 #set new freq Value
             }

             #convert expiry points max shorten/lengthen into timer ticks (duration defined in microseconds)
             if ( $node2->nodeName eq 'DEFINITION-REF' and ( $node2->textContent eq '/AUTOSAR_Os/EcucModuleDefs/Os/OsScheduleTable/OsScheduleTableExpiryPoint/OsScheduleTblAdjustableExpPoint/OsScheduleTableMaxShorten' or
                                                             $node2->textContent eq '/AUTOSAR_Os/EcucModuleDefs/Os/OsScheduleTable/OsScheduleTableExpiryPoint/OsScheduleTblAdjustableExpPoint/OsScheduleTableMaxLengthen' ) )
             {
                 my $nx = $node2->nextSibling();    #goto VALUE node
                 $nx = $nx->firstChild();           #goto text of VALUE node
                 my $nf = sprintf( "%.0f", $freq*$nx->textContent()/1000000 ); #calc true CPU freq
                 $nx->setData($nf);                 #set new freq Value
             }

             # set OsSecondsPerTick  (1/freq)
             if ( $node2->nodeName eq 'DEFINITION-REF' and  $node2->textContent eq '/AUTOSAR_Os/EcucModuleDefs/Os/OsCounter/OsSecondsPerTick')
             {
                 my $nx = $node2->nextSibling();    #goto VALUE node
                 $nx = $nx->firstChild();           #goto text of VALUE node
                 my $nf = sprintf( "%E", 1/$freq ); #calc true CPU freq
                 $nx->setData($nf);                 #set new freq Value
             }
        }
    }


    # write updated RTAOS ARXML data
    open(my $outfh, '>', $rtaConfOutFile);
    print $outfh $doc->toString(1);
    close($outfh);

    return;
}   #End of sub writeXFileRta




#   #================================#
#   # Subroutine writeCHFileSchedule #
#   #================================#

=head3 Subroutine: writeCHFileSchedule()

Write a schedule list file (C syntax). Read the template file (*.ct), insert configured tasks and processes
and write the OS schedule file in C syntax.

    Input parameters: $templateInFile, $genHOutFile, $genCOutFile, $osConfig_hr
    Returns: nothing (but write os schedule file)

=cut

sub writeCHFileSchedule
{
    my $templateInFile       = $_[0];   #Name of template input file
    my $genHOutFile          = $_[1];   #Name of generated H output output file
    my $genCOutFile          = $_[2];   #Name of generated C output output file
    my $osConfig_hr          = $_[3];   #Hash ref to OS config
    my $TaskRespTimeMon_hr   = $_[4];   #Hash ref to tasks for response time monitoring

    my $tInsert = '';               #Temp save insert data
    my $texterndefASW = '';         #Temp extern references (for jumping over ASW processes)
    my $texterndefESC = '';         #Temp extern references (ESC_Variables)
    my $templateInData = '';        #Data from template file
    my %tProcessList;               #Temp create a list of used processes


    open (my $infh,  '<', $templateInFile) or die $!;
    open (my $outCfh, '>', $genCOutFile) or die $!;
    open (my $outHfh, '>', $genHOutFile) or die $!;

    {
        local $/;                   #temp undef input record separator ("slurp" mode)
        $templateInData = <$infh>;  #Read the whole template file
    }

    # Insert Tasks and Process-Liste
    # ------------------------------
    # foreach task create a task body and a proccess list
    foreach my $taskname ( @{$osConfig_hr->{'TASKLIST'}} )    #foreach Taskname
    {
        my $tproc = '';         #temp
        my $tlstproc = '';      #temp
        my $ts = "();";         #set $ts for preemptive tasktype
        my $tcodeindent='    '; #default code indentation

        # only coop-tasks need a Schedule() call. But highest coop task does not need Schedule() call...
        if ( $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'COOP'} and
             $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'} < $osConfig_hr->{'RTA_GENERALCFG'}{'RTAOS_MAX_USED_COOPPRIO'} )
             {
                 $ts = "(); (void) Schedule();";   #set $ts for cooperative tasktype
             }

        foreach  my $procname ( @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}} ) #foreach Processname
        {
            # if the process is required:
            if ( exists $osConfig_hr->{'REQUIRED'}{$procname} )   #write required processes
            {
                my $ts2 = ''; #temp
                my $tthisproc = $procname;

                # replace procname with bypassed procname if one is configured
                # ------------------------------------------------------------
                if ( exists $osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'} )
                {
                    if ( exists $osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'}{$procname} )
                    {
                        $ts2 = "  // bypasses original process $procname";
                        $tthisproc = $osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'}{$procname};
                    }
                }

                $tProcessList{$tthisproc} = 1;      #save Processname once (as Hashkey) for 'extern' prototype
                $tproc .= $tcodeindent . $tthisproc . $ts . $ts2 . "\n";
            }

            # if the process is not required check if this is the place-holder (place-holder/template processes
            # are not real processes and will not use the requiered-config-tag).
            # A placeholder trigger the generating of code that is used for jumping over specific ASW or ESC processes.
            # Template strings for ASW: __Template_asw_start__ and __Template_asw_end__
            # Template strings for ESC: /^ESC_sync\w+_Cntnr_start$/  and /^ESC_sync\w+_Cntnr_end$/
            else
            {
                # handling ASW placeholder
                # ------------------------
                if( $procname eq '__Template_asw_start__')
                {
                    if( $texterndefASW !~ m/rba_OsShell_stAswProcsOn/ )  #only add one external decl.
                    {
                        $texterndefASW .= "extern volatile boolean rba_OsShell_stAswProcsOn;\n";
                        $texterndefASW .= "extern volatile uint8 rba_OsShell_stAswRun[OS_NUM_OS_CORES];\n";
                    }
                    $tproc .=<<"C_CODE_ASW_START";

${tcodeindent}if(rba_OsShell_stAswProcsOn)  // placeholder: $procname
${tcodeindent}{
${tcodeindent}    volatile uint8 *stAswCurrentCore_pu8 = &rba_OsShell_stAswRun[GetCoreID()];
${tcodeindent}    uint8 stAswPrev = *stAswCurrentCore_pu8;
${tcodeindent}    rba_BswSrv_SyncWrite8(stAswCurrentCore_pu8, 1u); // enter Asw section, write TRUE

${tcodeindent}    if(rba_OsShell_stAswProcsOn)
${tcodeindent}    {
C_CODE_ASW_START
                    $tcodeindent .= '        ';  #add 8 extra spaces (2*if indentation)
                }
                elsif ( $procname eq '__Template_asw_end__' )
                {
                    $tcodeindent = substr $tcodeindent, 0, -8;  #remove extra spaces
                    $tproc .=<<"C_CODE_ASW_END";
${tcodeindent}    }

${tcodeindent}    *stAswCurrentCore_pu8 = stAswPrev;      // leave Asw section
${tcodeindent}}

C_CODE_ASW_END
                } #end elsif 'Template_asw_end'

                # handling ESC placeholder
                # ------------------------
                elsif( $procname =~ /(^ESC_sync\w+_Cntnr)_start$/ ) # $1 -> matched value without _start
                {
                    #insert if condition in generated code
                    my $tflagname = $1 . '_flag';   #create name of ESC flagname
                    $tproc .= "\n" .
                              "${tcodeindent}if($tflagname)  // placeholder: $procname\n" .
                              "${tcodeindent}{\n";

                    $texterndefESC = '#include "esc_auto_conf.h"' . "\n";   # include ESC header to get the ESC flags

                    $tcodeindent .= '    ';  #add 4 extra spaces
                }
                elsif( $procname =~ /^ESC_sync\w+_Cntnr_end$/ )
                {
                    #close if condition
                    $tcodeindent = substr $tcodeindent, 0, -4;  #remove extra spaces
                    $tproc .= "${tcodeindent}}\n\n";
                }

            } # end else (proc not requiered)

        } # end of foreach $procname


        $tproc =~ s/ \(void\) Schedule\(\);$//  if $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'COOP'}; #remove last Schedule()

        my $t = $taskname;
        $t =~ s/^OS_//;
        $t =~ s/_//g;
        $tproc .= $tcodeindent . "rba_OsShell_Cntr${t}_Proc();\n"; # add raster counter process

        # Monitor task response time:
        # Generate a function call if current task shall be monitored.
        #---------------------------------------------------------------------------
        if (exists $TaskRespTimeMon_hr->{$taskname})
        {
            $tlstproc .= $tcodeindent . "rba_OsShell_TaskRespTime_Mon(&rba_OsShell_TaskRespTime_$taskname, RBA_OSSHELL_TASKRESPTIME_ID_$taskname, $taskname);\n";
        }

        # Handle last process of tasklist:
        # If a task uses Chaintask-Tag a Chaintask(taskname) call must be generated.
        # All other Task use TerminaTask to finish the task.
        #---------------------------------------------------------------------------
        $tlstproc .= $tcodeindent . "/* MR12 RULE 17.7 VIOLATION: in some config-variants the function returns a value which is not used here */\n";
        if ( exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CHAIN'} )
        {
            $tlstproc .= $tcodeindent . "ChainTask($osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CHAIN'});\n";
        }
        else
        {
            $tlstproc .= $tcodeindent . "TerminateTask();\n";
        }

        $tInsert .= "\n\n" .
                    "/* Taskname:    $taskname */\n" .
                    "/* Tasktype:    " . ($osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'COOP'} ? "cooperative */\n": "preemptive */\n") .
                    "/* Prio:        $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'} */\n" .
                    "/* Activations: $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'ACTIVATION'} */\n" .
                    "TASK ($taskname)\n" .
                    "{\n" .
                    "$tproc\n" .
                    "$tlstproc" .
                    "}\n";

    } #end of foreach Taskname


    #replace template </OS_TASK_LIST/> with Tasklist
    $templateInData =~ s!</OS_TASK_LIST/>!$tInsert!
                    or die "\nERROR: Missing template '</OS_TASK_LIST/>' in file $templateInFile, stopped";

    # Insert local variables
    #-----------------------
    $tInsert = '';

    #replace template </OS_LOCAL_VARIABLES/> with list of local variables
    $templateInData =~ s!</OS_LOCAL_VARIABLES/>!$tInsert!
                    or die "\nERROR: Missing template '</OS_LOCAL_VARIABLES/>' in file $templateInFile, stopped";


    # generate a header for the schedule file
    # =======================================
    my $Hout = getFileTemplate($genHOutFile);
    $tInsert = '#include "Os.h"' . "\n";
    $tInsert .= '#include "rba_BswSrv.h"' . "\n";
    $tInsert .= $texterndefESC;                     #include ESC interface header

    #replace template </TEMPLATE_INCLUDES/> with include filelist
    $Hout =~ s!</TEMPLATE_INCLUDES/>!$tInsert!;

    # Insert 'extern' prototype of each Processname once
    # --------------------------------------------------
    $tInsert = '';

    # don't add processes to extern prototype list which are already known by any headerfile import
    foreach ( keys %tProcessList )
    {
        next if $_ eq "Reset_DSMHandling_Proc_Ini";    #this specific process needs an extern prototype

        if ( m/^DisableAllInterrupts|
               ^EnableAllInterrupts|
               ^rba_OsShell_ErrorHook\w+|
               ^Cpu_\w+|^ExeCon_\w+|^MemLay_\w+|
               ^Pcp_\w+|^Port_\w+|^Reset_\w+|rba_BswSrv\w+/x )
        {
            delete $tProcessList{$_};
        }
    }

    $tInsert .= "extern void $_(void);\n"  foreach sort keys %tProcessList;


    # Insert extern function and variable prototypes
    # ----------------------------------------------
    my $texterndef = '';        # put extern references together

    $texterndef .= "#define RBA_OSSHELL_START_SEC_VAR_CLEARED_8\n";
    $texterndef .= "#include \"rba_OsShell_MemMap.h\"\n";
    $texterndef .= $texterndefASW;
    $texterndef .= "#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_8\n";
    $texterndef .= "#include \"rba_OsShell_MemMap.h\"\n\n";

    $texterndef .= "\n";
    $texterndef .= "/* List of external Processes */\n";
    $texterndef .= "/* ========================== */\n\n";
    $texterndef .= "#define RBA_OSSHELL_START_SEC_CODE\n";
    $texterndef .= '#include "rba_OsShell_MemMap.h"' . "\n";
    $texterndef .= $tInsert;
    $texterndef .= "#define RBA_OSSHELL_STOP_SEC_CODE\n";
    $texterndef .= '#include "rba_OsShell_MemMap.h"' . "\n";

    #replace template </TEMPLATE_EXTERNS/> with extern def
    $Hout =~ s!</TEMPLATE_EXTERNS/>!$texterndef!;


    # remove unused Templates from H-File, dump data to file, close all files and exit
    #---------------------------------------------------------------------------------
    $Hout =~ s!</TEMPLATE_.*/>!!g;
    print $outCfh $templateInData;      # write new OS schedule c file
    print $outHfh $Hout;                # write header
    close($infh);
    close($outHfh);
    close($outCfh);

    return;
}   #end of writeCHFileSchedule



#   #=================================#
#   # Subroutine writeCFileIsrhandler #
#   #=================================#

=head3 Subroutine: writeCFileIsrhandler()

Write a ISR task config file (C syntax). Read template file (*.ct), insert ISRs and processes
and write the generated config file (C syntax).

    Input parameters:  $templateInFile, $genCOutFile, $osConfig_hr
    Returns: nothing (write generated ISR config file)

=cut

sub writeCFileIsrhandler
{
    my $templateInFile   = $_[0];   #Name of template input file
    my $genCOutFile      = $_[1];   #Name of generated ISR output file
    my $osConfig_hr      = $_[2];   #Hash ref to OS config

    my $tInsert = '';               #temp save insert data
    my $templateInData = '';        #Data from template file
    my %tProcessList;               #Temp create a list of used processes

    open (my $infh,  '<', $templateInFile) or die $!;
    open (my $outfh, '>', $genCOutFile) or die $!;

    {
        local $/;                   #temp undef input record separator ("slurp" mode)
        $templateInData = <$infh>;  #Read the whole template file
    }

    # Insert ISR task and Process-Liste
    # ---------------------------------
    # foreach ISR create a ISR body and a proccess list
    foreach my $taskname ( @{$osConfig_hr->{'ISRLIST'}} )    #foreach ISR taskname
    {
        my $tproc = '';             #clear processlist
        my $ttype = 'CAT1_ISR';     #default: set macro name of CATEGORY_1 ISR type
        my $tmisra = "/* MISRA RULE 8.8, 3.1 VIOLATION: RTA-OS generates external reference, let Misra accept @ within ASM Macro */\n";
        if ($osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CAT'} eq 'CATEGORY_2')    # or set default for CATEGORY_2
        {
            $ttype = 'ISR';
            $tmisra = '';   # only CAT1 ISR need a misra comment
        }

    # if the trap is configured for a direct branch (JDP target 0.1.8. and above), then ignore this trap
        if (not $taskname =~ /^b_/)
        {
            # if this is a special Trap Interrupt (on JDP only) than add special 'Trap handler code' in ASM
            if ( ($osConfig_hr->{'OS_GENERALCFG'}{'McuRbMachineFam'} eq 'MCU_RB_JDP_UC1') and
                 ($osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'ACTIVATION'} =~ m/^IVOR_(\d+)$/ ) )
            {
                $tproc =' /* This is a trap handler, not a normal interrupt. */' . "\n" .
                        ' /* No register clobber list is needed, as code jumps to trap handler and never returns. */' . "\n" .
                        ' asm volatile (" \n\\' . "\n" .
                        '    e_lis       %r10, 0x0                       # load trap number, fetch the   \n\\' . "\n" .
                        '    e_or2i      %r10, ' . $1 . '                # number from IVOR index        \n\\' . "\n" .
                        '    e_lis       %r4, rba_Reset_adInfBlk_u32@h   # load address of variable      \n\\' . "\n" .
                        '    e_or2i      %r4, rba_Reset_adInfBlk_u32@l   #                               \n\\' . "\n" .
                        '    se_lwz      %r4, 0x0(%r4)                   # load address of trap handler  \n\\' . "\n" .
                        '    mtspr       8, %r4                          # load link register (LR)       \n\\' . "\n" .
                        '    blr                                         # jmp to trap handler           \n\\' . "\n" .
                        '    ");' . "\n";
            }

            else
            {
                #generate this macro for T1 CAT1 instrumentation
                if($osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CAT'} eq 'CATEGORY_1')
                {
                    $tproc .= "    boolean CorrIsActive = rba_OsShell_RuntimeCat1CorrActivate_b;\n";
                    $tproc .= "    rba_OsShell_RuntimeCat1CorrStart(CorrIsActive);\n";
                    $tproc .= "    RBA_OSSHELL_SWTRACE_START_CAT1($taskname)\n";
                }
                foreach my $procname ( @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}} ) #foreach Processname
                {
                    if ( exists $osConfig_hr->{'REQUIRED'}{$procname} )   #only write required processes
                    {
                        my $ts2 = ''; #temp
                        my $tthisproc = $procname;

                        # replace procname with bypassed procname if one is configured
                        # ------------------------------------------------------------
                        if ( exists $osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'} )
                        {
                            if ( exists $osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'}{$procname} )
                            {
                                $ts2 = "  // bypasses original process $procname";
                                $tthisproc = $osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'}{$procname};
                            }
                        }

                        $tProcessList{$tthisproc} = 1;      #save Processname once (as Hashkey)
                        $tproc .= '    ' . $tthisproc . "();" . $ts2 . "\n";
                    }
                }
                #generate this macro for T1 CAT1 instrumentation
                if($osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CAT'} eq 'CATEGORY_1')
                {
                    $tproc .= "    RBA_OSSHELL_SWTRACE_STOP_CAT1($taskname)\n";
                    $tproc .= "    rba_OsShell_RuntimeCat1CorrEnd(CorrIsActive);\n";
                }
            }
            $tInsert .= "\n\n" .
                        "/* ISR-Name: $taskname */\n" .
                        "/* Category: $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CAT'} */\n" .
                        "/* Prio:     $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'} */\n" .
                       $tmisra .
                        "$ttype($taskname)\n" .
                        "{\n" .
                      $tproc .
                        "}\n";
        }
    }

    # insert default isr handler if configured
    if ( exists $osConfig_hr->{'RTA_GENERALCFG'}{'OsDefaultInterrupt'} )
    {
        #todo: define and insert a Reset_SWResetRequest() in this handler
        $tInsert .= "\n\n" .
                    "/* ISR-Name: $osConfig_hr->{'RTA_GENERALCFG'}{'OsDefaultInterrupt'} */\n" .
                    "/* Prio:     for all unused ISR prios */\n" .
                    "/* MISRA RULE 8.8 VIOLATION: generated RTA-OS code referenced this function via extern - no header declaration is needed */\n" .
                    "__attribute__ ((noreturn)) CAT1_ISR($osConfig_hr->{'RTA_GENERALCFG'}{'OsDefaultInterrupt'})\n" .
                    "{\n" .
                    "    /* Do not make any RTA-OS3.0 API call from the default */\n" .
                    "    /* interrupt and must not return from the handler! */\n" .
                    "    rba_BswSrv_SuspendCoreLocalInt();  /* lock Interrupts (core local!) */\n" .
                    "    for (;;)\n" .
                    "    {\n" .
                    "        /* Loop forever */\n" .
                    "    }\n" .
                    "}\n";
    }

    #replace template </OS_ISR_LIST/> with ISR-tasklist
    $templateInData =~ s!</OS_ISR_LIST/>!$tInsert!
                    or die "\nERROR: Missing template '</OS_ISR_LIST/>' in file $templateInFile, stopped";


    # Insert 'extern' prototype of each Processname once
    # --------------------------------------------------
    $tInsert = '';

    # don't add processes to extern prototype list which are already known by other headerfile imports
    # or for other reasons (for example: CPU_SET_SEQUENCE_POINT is a macro!)
    foreach ( keys %tProcessList )
    {
        if ( m/^Cpu_\w+|^Pcp_\w+|CPU_SET_SEQUENCE_POINT/ )
        {
            delete $tProcessList{$_};
        }
    }

    $tInsert .= "extern void $_(void);\n"  foreach sort keys %tProcessList;

    #replace template </OS_ISR_EXTERN/> with list of 'extern Processname()'
    $templateInData =~ s!</OS_ISR_EXTERN/>!$tInsert!
                    or die "\nERROR: Missing template '</OS_ISR_EXTERN/>' in file $templateInFile, stopped";

    #write ISR config file
    print $outfh $templateInData;

    close($infh);
    close($outfh);

    return;
}   #end of writeCFileIsrhandler



#   #=================================#
#   # Subroutine writeCHFileTimeStamp #
#   #=================================#

=head3 Subroutine: writeCHFileTimeStamp()

Write a TimeStamp C+H-file (C syntax).

    Input parameters: $genHOutFile,, $genCOutFile, $osConfig_hr, $TaskRespTimeMon_hr
    Returns: nothing (write TimeStamp file)

=cut

sub writeCHFileTimeStamp
{
    my $genHOutFile          = $_[0];   #Name of generated H output output file
    my $genCOutFile          = $_[1];   #Name of generated C output output file
    my $osConfig_hr          = $_[2];   #Hash ref to OS config
    my $TaskRespTimeMon_hr   = $_[3];   #Hash ref to the tasks relevant for the response time monitoring
    my $RessourceSwitchConf   = $_[4];   #Hash ref to the tasks relevant for the response time monitoring

    open (my $outCfh, '>', $genCOutFile) or die $!;
    open (my $outHfh, '>', $genHOutFile) or die $!;


    my $Cout = getFileTemplate($genCOutFile);
    my $Hout = getFileTemplate($genHOutFile);


    # generate code and replace templates
    # ----------------------------------

    $Hout =~ s!</TEMPLATE_INCLUDES/>!#include \"Std_Types.h\"\n#include \"SchM_rba_OsShell.h\"!;

    my $tC =<<'C_CODE_END';
#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"

/*!
 ********************************************************************
 * \brief       Returns the current time in terms of timer ticks
 *
 * \param       None
 *
 * \return      TickType
 *
 * \note
 *
 *********************************************************************
 */

TickType rba_OsShell_GetTimeStamp(void)
{
    return Os_Cbk_GetStopwatch();
}

/*!
 ********************************************************************
 * \brief       Returns the Activation time of the task
 *
 * \param       TaskID of the task whose activation time is of interst
 *
 * \return      TickType
 *
 * \note
 *
 *********************************************************************
 */
TickType rba_OsShell_GetActivationTime(TaskType TaskID)
{
    TickType t_tick;
    (void) Os_GetTaskActivationTime(TaskID, &t_tick);
    return t_tick;
}

#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"

C_CODE_END

    $Cout =~ s!</TEMPLATE_CODE/>!$tC!;

    $tC = '#include "Os.h"' . "\n" .
          '#include "rba_OsShell_TimeStamp.h"' . "\n";
    $Cout =~ s!</TEMPLATE_INCLUDES/>!$tC!;

    my $tH .=  "#define RBA_OSSHELL_START_SEC_CODE\n" .
            "#include \"rba_OsShell_MemMap.h\"\n" .
            "TickType rba_OsShell_GetTimeStamp(void);\n" .
            "TickType rba_OsShell_GetActivationTime(TaskType TaskID);\n" .
            "#define RBA_OSSHELL_STOP_SEC_CODE\n" .
            "#include \"rba_OsShell_MemMap.h\"\n\n";

    $tC = "";

    my $tH2 = "";
    my $tIdCtr = 0;

    if(($RessourceSwitchConf->{'rba_OsShell_ResourceConfiguration_Switch'}{'content'}) eq ('ResourceON'))
    {
        # task response time monitoring: generate extern declaration / struct and define for each task
        #---------------------------------------------------------------------------------------------

        $tH .= "#define RBA_OSSHELL_START_SEC_VAR_CLEARED_UNSPECIFIED\n";
        $tH .= "#include \"rba_OsShell_MemMap.h\"\n";
        $tC .= "#define RBA_OSSHELL_START_SEC_VAR_CLEARED_UNSPECIFIED\n";
        $tC .= "#include \"rba_OsShell_MemMap.h\"\n";

        foreach my $task (sort keys %$TaskRespTimeMon_hr)
        {
            $tH .= "extern rba_OsShell_TaskRespTime_t rba_OsShell_TaskRespTime_$task;\n";
            $tC .= "rba_OsShell_TaskRespTime_t rba_OsShell_TaskRespTime_$task;\n";
            $tH2 .= "#define RBA_OSSHELL_TASKRESPTIME_ID_$task        $tIdCtr\n";
            $tIdCtr++;
        }

        $tH .= "#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_UNSPECIFIED\n";
        $tH .= "#include \"rba_OsShell_MemMap.h\"\n";
        $tC .= "#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_UNSPECIFIED\n";
        $tC .= "#include \"rba_OsShell_MemMap.h\"\n";

        # It is necessary to now how many tasks are monitored.
        # This define is used to create an array with the correct size.
        #---------------------------------------------------------------------
        $tH2 .= "#define RBA_OSSHELL_TASKRESPTIME_ID_COUNT  $tIdCtr\n";
    }
    $Hout =~ s!</TEMPLATE_EXTERNS/>!$tH!;
    $Cout =~ s!</TEMPLATE_VARIABLES/>!$tC!;
    $Hout =~ s!</TEMPLATE_DEFINES/>!$tH2!;

    # remove unused Templates, dump data to file, close all files and exit
    #----------------------------------------------------------------------
    $Hout =~ s!</TEMPLATE_.*/>!!g;
    $Cout =~ s!</TEMPLATE_.*/>!!g;
    print $outHfh $Hout;
    print $outCfh $Cout;
    close($outHfh);
    close($outCfh);

    return;
}   #end of writeCHFileTimeStamp





#########################################
# 2 Functions with 'static' variables
#
#########################################
{
    #'static' variables! Perldoc: Language reference > perlsub > "Persistent Private Variables"
    #initialization of this variables during loading of this module
    my $called = 0;             #call _readOsConfig() only once
    my @osError;                #save Error Messages from _readOsConfig()
    my %osConfig;               #save checked osConfig from _readOsConfig()


#   #==========================#
#   # Subroutine checkOsConfig #
#   #==========================#

=head3 Subroutine: checkOsConfig()

Read and check the OS Configuration and return the collection of configuration errors
in @osError. Because the whole configuration is loaded, save the configuration data internal
for using later in function readOsConfig().

    Input parameters: Filename of RTAOS configuration
    Returns: \@osError

=cut

    sub checkOsConfig
    {
        my $rtaConfFile   = $_[0];    #Filename of RTAOS configuration

        if ( !$called++ )
        {
            _readOsConfig ( $rtaConfFile, \%osConfig, \@osError );
        }

        return \@osError;
    }


#   #=========================#
#   # Subroutine readOsConfig #
#   #=========================#

=head3 Subroutine: readOsConfig()

Read and check the OS Configuration. Returning osConfig.
If this function is called after checkOsConfig(), it does not read the whol configuration
again, it returns the already loaded and saved configuration values (save runtime).

    Input parameters: Filename of RTAOS configuration
    Returns:   \%osConfig

=cut

    sub readOsConfig
    {
        my $rtaConfFile   = $_[0];    #Filename of RTAOS configuration

        if ( !$called++ )
        {
            _readOsConfig ( $rtaConfFile, \%osConfig, \@osError );
        }

        return \%osConfig;
    }
}   #End of group of subfunctions with 'static' Variables



#   #==============================#
#   # Subroutine writeFileOsReport #
#   #==============================#

=head3 Subroutine: writeFileOsReport()

Dump the OS config to rba_OsShell_Report file.

    Input parameters: Report-Filename, $osConfig_hr
    Returns: nothing (write to report file)

=cut

sub writeFileOsReport
{
    my $genReportFile   = $_[0];    #Name of OS report file
    my $osConfig_hr     = $_[1];    #Hash ref to OS config

    my $tformat = '';               #formatstring
    my $tflen = 0;                  #len of formatstring
    my $maxTsklen = 0;              #max len of Taskname
    my $maxIsrlen = 0;              #max len of Isr Name
    my $maxChainlen = 0;            #max len of Chaintask Name
    my $maxProclen = 0;             #max len of required processname
    my $maxIsrActlen = 0;           #max ISR-Activation name-length

    open (my $outfh, '>', $genReportFile) or die $!;

    #first get max lenght of Taskname, Processname, Chaintaskname
    #------------------------------------------------------------
    foreach my $taskname ( @{$osConfig_hr->{'TASKLIST'}} )
    {
        my $chainlen=0;
        $maxTsklen = length($taskname) if length($taskname) > $maxTsklen;   #get max-stringlength of taskname
        $chainlen = exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CHAIN'} ? length($osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CHAIN'}) : 0;
        $maxChainlen = $chainlen if $chainlen > $maxChainlen;   #get max-stringlength of Chaintask
    };

    foreach ( keys %{$osConfig_hr->{'REQUIRED'}} )
    {
        $maxProclen = length($_) if length($_) > $maxProclen;   #get max-stringlength of processname
    };

    foreach ( @{$osConfig_hr->{'ISRLIST'}} )
    {
        $maxIsrlen = length($_) if length($_) > $maxIsrlen;   #get max-stringlength of ISR taskname
        $maxIsrActlen = length($osConfig_hr->{'TASKS'}{$_}{'CONFIG'}{'ACTIVATION'}) if length($osConfig_hr->{'TASKS'}{$_}{'CONFIG'}{'ACTIVATION'}) > $maxIsrActlen; #get max ISR-Activation name-length
    };

    #add some extra space to column
    $maxProclen +=2; $maxTsklen +=2;  $maxChainlen +=2; $maxIsrlen +=2; $maxIsrActlen +=2;
    #set a minimum field wide
    $maxProclen  = 10 if $maxProclen  < 10;
    $maxTsklen   = 10 if $maxTsklen   < 10;
    $maxChainlen = 10 if $maxChainlen < 10;
    $maxIsrlen   = 10 if $maxIsrlen   < 10;
    $maxIsrActlen= 10 if $maxIsrActlen< 10;


    my $tout  = "*******************************************************************************\n" .
                "*                                                                             *\n" .
                "*           (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART           *\n" .
                "*                                                                             *\n" .
                "*                        Report of RTA-OS configuration                       *\n" .
                "*                                                                             *\n" .
                "*******************************************************************************\n" .
                "\n" .
                "\n" .
                "---------------------------------\n" .
                "List of configured software tasks\n" .
                "---------------------------------\n\n";

    #print list of configured task
    #-----------------------------
    $tflen = length($tout);
    $tformat = "%-${maxTsklen}s%10s%13s%15s%10s%12s%14s%12s%12s%10s%${maxChainlen}s\n";
    $tout .= sprintf( $tformat, 'Taskname', 'Taskprio', 'OwningApp', 'Tasktype', 'Schedule', 'Activation', 'OS_TASKCYCLE', 'OS_TSKMR', 'Processes', 'Required', 'Chaintask' );
    $tflen = length($tout) - $tflen -1;
    $tout .= '=' x $tflen . "\n";
    foreach my $taskname ( @{$osConfig_hr->{'TASKLIST'}} )    #foreach task
    {
        my $tcnt = 0;
        foreach ( @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}} ) #$_ = Proccessname
        {
            $tcnt++ if exists $osConfig_hr->{'REQUIRED'}{$_}    #count nr of required processes
        }
        my $tcntsum = @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}}; #number of all processes

        $tout .= sprintf (  $tformat,
                            $taskname,
                            $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'},
                            $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OWNINGAPP'},
                            $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'TYPE'},
                            $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'COOP'} eq 1 ? 'coop' : 'preemp',
                            $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'ACTIVATION'},
                            exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OS_TASKCYCLE'} ? $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OS_TASKCYCLE'} : '(missing)',
                            exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OS_TSKMR'} ? $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OS_TSKMR'} : '(missing)',
                            $tcntsum,
                            $tcnt,
                            exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CHAIN'} ? $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CHAIN'} : '-',
                            );
    }
    $tout .= "\n\n";


    #print list of configured ISRs
    #-----------------------------
    $tout .= "----------------------------\n";
    $tout .= "List of configured ISR tasks\n";
    $tout .= "----------------------------\n\n";
    $tflen = length($tout);
    $tformat = "%-${maxIsrlen}s%6s%13s%${maxIsrActlen}s%10s%10s%12s%10s\n";
    $tout .= sprintf( $tformat, 'ISR-Name', 'Prio', 'OwningApp', 'Source', 'Category', 'Config', 'Processes', 'Required');
    $tflen = length($tout) - $tflen -1;
    $tout .= '=' x $tflen . "\n";
    foreach my $taskname ( @{$osConfig_hr->{'ISRLIST'}} )    #foreach ISR
    {
        my $tcnt = 0;
        foreach ( @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}} ) #$_ = Proccessname
        {
            $tcnt++ if exists $osConfig_hr->{'REQUIRED'}{$_}    #count nr of required processes
        }
        my $tcntsum = @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}}; #number of all processes

        $tout .= sprintf (  $tformat,
                            $taskname,
                            $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'},
                            $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OWNINGAPP'},
                            $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'ACTIVATION'},
                            $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CAT'} =~ m/CATEGORY_(\d+)/,  #print only category number
                            $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CONFIGSOURCE'},
                            $tcntsum,
                            $tcnt,
                            );
    }
    $tout .= "\n";
    $tout .= "Note: For more information check RTA-OS own configuration report file: 'Configuration Summary.html'\n";
    $tout .= "\n\n";


    #print list of disabled ISRs
    #---------------------------
    my $maxdisIsrlen=0;
    foreach ( @{$osConfig_hr->{'ISRDISABLELIST'}} )
    {
        $maxdisIsrlen = length($_) if length($_) > $maxdisIsrlen;   #get max-stringlength of ISR taskname
    };
    $tformat = "%-${maxdisIsrlen}s (OS_TASKACTIVATION = %s)\n";
    $tout .= "-----------------------------------------\n";
    $tout .= "List of configured but disabled ISR tasks\n";
    $tout .= "-----------------------------------------\n";
    $tout .= "(Tag OS_TASKACTIVATION=DISABLE or no process is required!)\n\n";
    my $treq='';
    foreach my $taskname ( @{$osConfig_hr->{'ISRDISABLELIST'}} )    #foreach disabled ISR
    {
        $treq .= sprintf (  $tformat,
                            $taskname,
                            $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'ACTIVATION'},
                            );
    }
    $treq ||= "All configured ISRs are used, no ISR is disabled.\n";    #set default value if treq not set
    $tout  .= "$treq\n\n";


    #print list of "Bypassed Processes"
    #----------------------------------
    $tformat = "%-${maxTsklen}s%-${maxProclen}s%s\n";
    $tout .= "--------------------------\n";
    $tout .= "List of bypassed Processes\n";
    $tout .= "--------------------------\n\n";
    $tout .= sprintf( $tformat, 'Taskname', 'Original Process', 'Replaced by Process');
    $tout .= '=' x ($maxTsklen+$maxProclen+19) . "\n";
    my $tbypp='';

    foreach my $taskname ( sort {lc($a) cmp lc($b)} @{$osConfig_hr->{'TASKLIST'}} )    #foreach task
    {
        if ( exists $osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'} )
        {
            foreach  my $procname ( keys %{$osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'}} ) #foreach Processname
            {
                $tbypp .= sprintf (  $tformat, $taskname, $procname,
                                     $osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'}{$procname},
                                     );
            }
        }
    }

    foreach my $taskname ( sort {lc($a) cmp lc($b)} @{$osConfig_hr->{'ISRLIST'}} )    #foreach isr task
    {
        if ( exists $osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'} )
        {
            foreach  my $procname ( keys %{$osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'}} ) #foreach Processname
            {
                $tbypp .= sprintf (  $tformat, $taskname, $procname,
                                     $osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'}{$procname},
                                     );
            }
        }
    }

    $tbypp ||= "No processes will be bypassed.\n";    #set default value if no process bypassed
    $tout   .= "$tbypp\n\n";


    #print list of "Process used in task/ISR"
    #----------------------------------------
    $tout .= "-------------------------------------------------------------\n";
    $tout .= "List of Processes which are used in one or more Tasks or ISRs\n";
    $tout .= "-------------------------------------------------------------\n\n";
    $tout .= sprintf( "%-${maxProclen}s%5s  %s\n", 'Process', 'n', 'times used in Task or ISR');
    $tout .= '=' x ($maxProclen+32) . "\n";
    foreach ( sort {lc($a) cmp lc($b)} keys %{$osConfig_hr->{'REQUIRED'}} )
    {
        $tout .= sprintf ( "%-${maxProclen}s", $_ );
        $tout .= sprintf ( "%5s  ", scalar(@{$osConfig_hr->{'REQUIRED'}{$_}}) );
        $tout .= join ( ', ', @{$osConfig_hr->{'REQUIRED'}{$_}} );
        $tout .= "\n";
    }
    $tout .= "\n\n";


    #print list of Processname which have more than one REQUIRED tag
    #---------------------------------------------------------------
    $tout .= "-------------------------------------------------------\n";
    $tout .= "List of Processes which have more than one REQUIRED tag\n";
    $tout .= "-------------------------------------------------------\n";
    $tout .= "(using only one OS_PROCESS_REQUIRE is recommended)\n\n";
    $treq='';
    foreach ( sort keys %{$osConfig_hr->{'TOMANYREQUIRED'}} )
    {
        $treq .= "$_ has " . ++$osConfig_hr->{'TOMANYREQUIRED'}{$_} . " OS_PROCESS_REQUIRE tags.\n";
    }
    $treq ||= "Congratulation! All processes use exactly one REQUIRED tag!\n"; #set default value if treq not set
    $tout  .= "$treq\n\n";


    #print the Not Required Processes to os_report
    #---------------------------------------------
    $tout .= "---------------------------------------------\n";
    $tout .= "List of configured but not required processes\n";
    $tout .= "---------------------------------------------\n\n";
    my @tnotreq; $treq='';
    foreach my $taskname ( @{$osConfig_hr->{'TASKLIST'}}, @{$osConfig_hr->{'ISRLIST'}}, @{$osConfig_hr->{'ISRDISABLELIST'}} ) #all Tasktypes
    {
        foreach ( @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}} ) #$_ = Proccessname
        {
            next if $_ =~ m/__.*__/;    #ignore __templates__ processnames
            push @tnotreq, $_ if !exists $osConfig_hr->{'REQUIRED'}{$_} #collect not required processnames
        }
    }
    $treq  .= join ( "\n", sort {lc($a) cmp lc($b)} @tnotreq );
    $treq ||= "All configured processes are used.\n";
    $tout  .= "$treq\n\n\n";


    #print a legend:
    #---------------
    $tout .= <<LEGENDE;
#=========#
# Legend: #
#=========#

Priority (IPL):
---------------
Interrupts execute at an interrupt priority level (IPL). RTA-OS standardizes
IPLs across all targets. IPL 0 indicating user level, where all tasks execute,
and an IPL of 1 or more indicating interrupt level.
It is important that you do not confuse IPLs with task priorities.
An IPL of 1 is higher than the highest task priority used in your application.
Tasks and ISRs each one use their own priority number range.

The following table shows how IPLs are mapped onto the
hardware interrupt priorities of the IFX-TriCore:

IPL         Tricore             Description
0           IE=1, CCPN=0        User level, RTA-OS Taskprio is active
1-255       IE=1, CCPN=1-255    Category 1 and 2 level. Cat 1 prio must be higher than Cat 2 prio.

CCPN: Current CPU priority number.
IE:   Interrupt enable, 1=enabled


Tasktype, Schedule:
-------------------
Software tasks are preemptive or cooperative. ISR are preemptive.
Cooperative scheduling:
    If a higher priority cooperative task becomes ready, then it remains ready
    to run until the running cooperative tasks makes a Schedule() API call to tell
    the OS it can be preempted. The Schedule() API calls are made between each process.
    When the higher priority task has finished then the preempted task resumes.
Preemptive Scheduling.
    If a task is running and a higher priority task becomes ready to run,
    then the higher priority task preempts the running task! When the higher
    priority task has finished then the preempted task resumes.

SRC-Register:
-------------
SRC: Service Request Control Register. Defines the Service Request Priority Number (SRPN).
On the IFX-TriCore this is the IPL number (IPL: see above).

OS_PROCESS_REQUIRE:
-------------------
Processes must be required by the OS_PROCESS_REQUIRE tag.
Multiple process requirements do not disturbing the build, but are not recommended.
The report lists the Processname, which have more than one OS_PROCESS_REQUIRE tag.
To find the definition of this tags, you must search in XML and in Perl files, because
maybe a script pushes this tag.

OS_TSKMR:
---------
TaSK-MesRaster - used by DAMOS to generate a information about the recommended
Messraster which could then be used by measurement tools like INCA.

Taskcycle:
----------
Used by MCOP.

Processes
---------
Number of all configured processes.

Required
--------
Number of required processes.

LEGENDE

    $tout .= "End of file os_report.txt.\n";
    print $outfh $tout;
    close($outfh);

    return;
}   #end of writeFileOsReport




####################################################################################################
# Internal Subroutines
####################################################################################################


=head2 Internal functions:

=cut


#   #==========================#
#   # Subroutine _readOsConfig #
#   #==========================#

=head3 Subroutine: _readOsConfig()

Read the whole OS config. Parts of config data comes from 'classic' MEDC17 XML configuration,
read the classic part from OS and OSCFG directly by conf_process::Pop('OS/OSCFG').
Read RTAOS configuration from BDOM also.

    Input parameters: Filename of RTAOS configuration, $osConfig_hr, $osError_ar
    Returns: nothing (changed referenced data immediately)

    %osConfig_hr: OS config data, formated as Perl-Data structures.
    @osError_ar:  Error Messages as strings

=cut

sub _readOsConfig
{
    my $rtaConfFile   = $_[0];    #Filename of RTAOS configuration
    my $osConfig_hr   = $_[1];    #Hash-ref of OS config data
    my $osError_ar    = $_[2];    #Array-ref of OS config errors


    # read rba_OsShell own config from BDOM
    #######################################
    # config data from /EcucModuleDefs/rba_OsShell, could be used in code below for checking and copying data
    my $osShell_hr = conf_process::Pop('rba_OsShell');  #Hashref containing node rba_OsShell


    # read RTAOS config from BDOM
    #############################
    _readRtaOsConfig($osConfig_hr, $osError_ar);
    if ( @$osError_ar )
    {
        return;   #return in case of any error in the RTAOS config
    }


    # Get OS related data of all parsed data from conf_process()
    ############################################################
    my $os_hr = conf_process::Pop('OS');              #Hashref containing node OS
    my $oscfg_hr = conf_process::Pop('OSCFG');        #Hashref containing node OSCFG

    _readCpuTypeAndFreq( $osConfig_hr, $osError_ar ); #Get Cpu type and Os timer frequenz
    if ( @$osError_ar )
    {
        return;   #return in case of any error in the RTAOS config
    }


    # Load list of REQUIRED processes and count multiple REQUIRED tags
    ##################################################################
    foreach ( @{$os_hr->{'OS_PROCESS_REQUIRE'}} )     #$_: href to  OS_PROCESS_REQUIRE
    {
        if ( length($_->{'content'}) == 0 or $_->{'content'} =~ m| +|  )
        {
            push @$osError_ar, "ERROR: Required processname '$_->{'content'}' is void or contain spaces! Please define a valid process name.\n" .
                               "Check configuration at: $_->{'FileRef'}";
        }

        if ( exists $osConfig_hr->{'REQUIRED'}{$_->{'content'}} )
        {
            $osConfig_hr->{'TOMANYREQUIRED'}{$_->{'content'}} += 1; #count multiple REQUIRED
        }
        else
        {
            $osConfig_hr->{'REQUIRED'}{$_->{'content'}} = [];   #add REQUIRED process
        }
    }

    # Load list of processes of each task
    #####################################
    foreach ( @{$os_hr->{'OS_PROCESS_LIST'}} )  #$_: ref to Hash with OS_PROCESS and OS_TASKNAME_REF tags
    {
        if( !exists $_->{'OS_TASKNAME_REF'}{'content'} )
        {
            # this error never should occur. If it happens probably the internal data structure of the AWB
            # is corrupted or uncompleted.
            push @$osError_ar, "ERROR: A processlist without OS_TASKNAME_REF tag found!\n" .
                               "Maybe the AWB data structure is uncompleted or corrupted.\n" .
                               "Check the structure and configuration values of the file 'rba_OsShell_Sched_dy.xml'.\n" .
                               "The list of processes from this unknown task:\n" . join( "\n" , map( $_->{'content'}  , @{$_->{'OS_PROCESS'}} ) );
            next;
        }

        my $tasklistName = $_->{'OS_TASKNAME_REF'}{'content'};

        if( exists $osConfig_hr->{'TASKS'}{$tasklistName}{'PROCLIST'} )
        {
            push @$osError_ar, "ERROR: Double definition of process list, check configuration of task: $tasklistName!";
            next;
        }

        #this foreach fills the array with the list of processes (does not change the process order)
        #empty process list allowed, usefull in some cases, for example for providing a void task config template
        @{$osConfig_hr->{'TASKS'}{$tasklistName}{'PROCLIST'}}=(); #create empty process list array

        my @tneststack=();  #stack for checking nesting levels of placeholder for switching off ASW processes and for ESC Skip Functionality
        my $tnestedlvlASW = 0;      #count nesting-level of template for ASW proc off during drive-mode switch
        my $tnestedlvlESC = 0;      #count nesting-level of ESC skip
        my $tnestedlvlError = 0;    #nesting level error flag (error=1)

        foreach ( @{$_->{'OS_PROCESS'}} )       #foreach processname
        {
            my $procname = $_->{'content'};     #get procname

            # check syntax of process name
            if ( length($procname) == 0 or $procname =~ m| +|  )
            {
                push @$osError_ar, "ERROR: Processname '$procname' in task '$tasklistName' is void or contain spaces!\n" .
                                   "Please define a valid process name.\n" .
                                   "Check the configuration values of the file 'rba_OsShell_Sched_dy.xml'.";
            }

            # check for placeholder and nesting of placeholder, nesting of same placeholder-type is not allowed
            # -------------------------------------------------------------------------------------------------
            # handling ASW placeholder
            if( $procname eq '__Template_asw_start__' )
            {
                push @tneststack, $procname;
                $tnestedlvlASW++;
                $tnestedlvlError=1 if $tnestedlvlASW > 1; #no nesting of ASW placeholder allowed
            }
            elsif( $procname eq '__Template_asw_end__' )
            {
                my $t_lastASW = pop @tneststack;
                $tnestedlvlASW--;
                $tnestedlvlError=1 if (!defined $t_lastASW or $t_lastASW ne "__Template_asw_start__");
            }
            # handling ESC placeholder
            elsif( $procname =~ /(^ESC_sync\w+_Cntnr)_start$/ ) # $1 -> matched value without _start
            {
                push @tneststack, $1;
                $tnestedlvlESC++;
                $tnestedlvlError=1 if $tnestedlvlESC > 1; #no nesting of ESC placeholder allowed
            }
            elsif( $procname =~ /(^ESC_sync\w+_Cntnr)_end$/ ) # $1 -> matched value without _end
            {
                my $t_lastESC = pop @tneststack;
                $tnestedlvlESC--;
                $tnestedlvlError=1 if (!defined $t_lastESC or $t_lastESC ne $1 );
            }


            #save process name (all processnames are saved, even not required processes and Templates (e.g. __Template_asw_start__))
            push @{$osConfig_hr->{'TASKS'}{$tasklistName}{'PROCLIST'}}, $procname;

            #push the Taskname to osProcessRequire list if this process is required
            #can be used for: doc, report and checkings
            push(@{$osConfig_hr->{'REQUIRED'}{$procname}}, $tasklistName) if exists $osConfig_hr->{'REQUIRED'}{$procname};
        }

        # check using of correct template, no nesting allowed! (@tneststack return number of elements in the array in scalar context)
        if ( @tneststack or $tnestedlvlASW != 0 or $tnestedlvlESC != 0 or $tnestedlvlError != 0 )
        {
            push @$osError_ar, "ERROR: configuration of placeholder in process list of Task '$tasklistName' is faulty!\n" .
                               "Please check the configuration and nesting of __Template_asw_start__/__Template_asw_end__\n" .
                               "and of ESC_sync*_Cntr_start/ESC_sync*_Cntr_end placeholders in Task '$tasklistName'.\n" .
                               "Use _start/_end placeholder pairwise. Nesting of the same placeholder-type is not allowed.\n" .
                               "Check the configuration values of the file 'rba_OsShell_Sched_dy.xml'.";
        }

    } # end of each task

    # Load config data of each task and isr.
    # The RTAOS Autosar config is the main config for each software task,
    # but we also need some tags from legacy Core XML config.
    # Therefore merge some values from legacy Core XML tags with RTAOS tags.
    # ISRs are somewhat special, because the could be pushed by any Core script
    # during software build process. If there is no ISR config from RTAOS,
    # get the config from legacy Core XML config tags.
    ###############################################################################
    foreach my $tc_hr ( @{$oscfg_hr->{'OS_TASK'}} ) #$tc_hr: Hash ref pointing to: OS_TASKTYPE, OS_TASKPRIORITY,...
    {
        if( !exists $tc_hr->{'OS_TASKNAME'}{'content'} )
        {
            push @$osError_ar, "ERROR: A task without OS_TASKNAME tag found!\n" .
                               (exists $tc_hr->{'OS_TASKTYPE'}{'content'} ? "OS_TASKTYPE: $tc_hr->{'OS_TASKTYPE'}{'content'}" : '') . "\n" .
                               (exists $tc_hr->{'OS_TASKPRIORITY'}{'content'} ? "OS_TASKPRIORITY: $tc_hr->{'OS_TASKPRIORITY'}{'content'}" : '') ;
            next;
        }

        my $tname = $tc_hr->{'OS_TASKNAME'}{'content'};

        if ( $tc_hr->{'OS_TASKTYPE'}{'content'} =~ m/$osKnownSoftwareTypes/ )   #Software task?
        {
            if ( !exists $osConfig_hr->{'TASKS'}{$tname}{'CONFIG'} )
            {
                push @$osError_ar, "ERROR: Task '$tname' is only defined by core config XML and missing in RTA arxml config!\n" .
                                   "Remove this task from core config or add this task to RTA arxml config.";
            }

            if ( exists $tc_hr->{'OS_APPLICATIONID'} )
            {
                push @$osError_ar, "ERROR: Task '$tname' must not use OS_APPLICATIONID configuration tag! Remove this tag from the Task config.";
            }

            #get Tasktype
            $osConfig_hr->{'TASKS'}{$tname}{'CONFIG'}{'TYPE'} = $tc_hr->{'OS_TASKTYPE'}{'content'};

            #get CHAINTASK if exist (only for Background-Tasks and for chained tasks)
            $osConfig_hr->{'TASKS'}{$tname}{'CONFIG'}{'CHAIN'} = $tc_hr->{'OS_CHAINTASK'}{'content'} if exists $tc_hr->{'OS_CHAINTASK'}{'content'};

            if ( exists $tc_hr->{'OS_CHAINTASK'}{'content'} and $tc_hr->{'OS_CHAINTASK'}{'content'} =~ m/.*_ptr$/)
            {
                push @$osError_ar, "ERROR: Task '$tname' must not use OS_CHAINTASK with a pointer definition ($tc_hr->{'OS_CHAINTASK'}{'content'}). Only Tasksnames could be used for chaining!";
            }

        }

        elsif ( $tc_hr->{'OS_TASKTYPE'}{'content'} eq 'ISR' )               #ISR task?
        {
            #read ISR config from legacy Core XML config
            #these are pushed ISR tasks from any other Core script or are manually configured 'legacy' core ISR tasks.
            ##########################################################################################################
            if ( exists $osConfig_hr->{'TASKS'}{$tname}{'CONFIG'} )
            {
                push @$osError_ar, "ERROR: The ISR '$tname' is defined in RTA arxml config and in legacy XML configuration (double definition error)!\n" .
                                   "Define a ISR configuration in RTA-OS arxml file (prefered) or in legacy Core XML config,\n" .
                                   "but not in both configuration locations.";
            }
            else
            {
                if ( exists $tc_hr->{'OS_CHAINTASK'} )
                {
                    push @$osError_ar, "ERROR: ISR '$tname' must not use OS_CHAINTASK configuration tag! Remove this tag from the ISR config.";
                }

                #read tags for each ISR:
                $osConfig_hr->{'TASKS'}{$tname}{'CONFIG'}{'TYPE'} = 'ISR';              #Tasktype is ISR
                $osConfig_hr->{'TASKS'}{$tname}{'CONFIG'}{'CONFIGSOURCE'} = 'CORE';     #config source is Core
                $osConfig_hr->{'TASKS'}{$tname}{'CONFIG'}{'PRIO'} = $tc_hr->{'OS_TASKPRIORITY'}{'content'} if exists $tc_hr->{'OS_TASKPRIORITY'}{'content'}; #get ISR prio
                $osConfig_hr->{'TASKS'}{$tname}{'CONFIG'}{'CAT'} = 'CATEGORY_' . $tc_hr->{'OS_TASKCATEGORY'}{'content'} if exists $tc_hr->{'OS_TASKCATEGORY'}{'content'} ; #get ISR cat 1,2
                $osConfig_hr->{'TASKS'}{$tname}{'CONFIG'}{'ACTIVATION'} = $tc_hr->{'OS_TASKACTIVATION'}{'content'} if exists $tc_hr->{'OS_TASKACTIVATION'}{'content'}; #get Activation
                $osConfig_hr->{'TASKS'}{$tname}{'CONFIG'}{'OWNINGAPP'} = $tc_hr->{'OS_APPLICATIONID'}{'content'} if exists $tc_hr->{'OS_APPLICATIONID'}{'content'};  #get owning Application
            }
        }

        else    #Error: unknown Tasktype
        {
            push @$osError_ar, "ERROR: Task '$tname' has a unknown or missing Tasktype: '$tc_hr->{'OS_TASKTYPE'}{'content'}'";
        }

        #get optional values (for MCOP for example. MCOP checks Taskcycle = 'ONCE')
        $osConfig_hr->{'TASKS'}{$tname}{'CONFIG'}{'OS_TSKMR'} = $tc_hr->{'OS_TSKMR'}{'content'} if exists $tc_hr->{'OS_TSKMR'}{'content'};
        $osConfig_hr->{'TASKS'}{$tname}{'CONFIG'}{'OS_TASKCYCLE'} = $tc_hr->{'OS_TASKCYCLE'}{'content'} if exists $tc_hr->{'OS_TASKCYCLE'}{'content'};

    } # end foreach


    # check OS_REQUIRED: do all required processes exists?
    ######################################################
    foreach my $procname ( keys %{$osConfig_hr->{'REQUIRED'}} )
    {
        #check if processname exist within any task (the array must have at least one Taskname).
        #this @{$osConfig_hr->{'REQUIRED'}{$procname}} returns the array length

        if ( @{$osConfig_hr->{'REQUIRED'}{$procname}} == 0 )
        {
            push @$osError_ar, "ERROR: Process '$procname' is required, but not configured (check spelling also) within any task.\n" .
                               "Check the configuration values of the file 'rba_OsShell_Sched_dy.xml' and 'rba_OsShell_Confdata.xml'.";
        }
        else
        {
            #print log warning, if ISR=DISABLE, but a process within this ISR is requested
            foreach ( @{$osConfig_hr->{'REQUIRED'}{$procname}} )
            {
                if ( exists $osConfig_hr->{'TASKS'}{$_}{'CONFIG'} and
                     $osConfig_hr->{'TASKS'}{$_}{'CONFIG'}{'TYPE'} eq 'ISR' and
                     $osConfig_hr->{'TASKS'}{$_}{'CONFIG'}{'ACTIVATION'} eq 'DISABLE'
                   )
                {
                    conf_process::Log("WARNING: Process $procname is required and configured within ISR = $_,\n" .
                                      "         but this ISR is disabled via configuration (OS_TASKACTIVATION=DISABLE)!\n" .
                                      "         ISR disable feature only applicable for test SW, not recommended for customer SW!\n");
                    print "WARNING: ISR '$_' is disabled via config tag. For further information see ConfProcessLog file.\n";
                }
            }
        }
    }


    #generate Lists of Software tasks and ISR and check OS config. But only if no errors found until now.
    if ( !@$osError_ar )
    {
        _genListCheckConf( $osConfig_hr, $osError_ar );
    }


    #check: do not allow placeholder in ISRs tasks
    #(in older version of this script they were silently ignored during generating the code of the ISR task)
    foreach my $taskname ( @{$osConfig_hr->{'ISRLIST'}} )    #foreach ISR taskname
    {
        foreach my $procname ( @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}} ) #foreach Processname
        {
            if( $procname eq '__Template_asw_start__'    or
                $procname eq '__Template_asw_end__'      or
                $procname =~ /^ESC_sync\w+_Cntnr_start$/ or
                $procname =~ /^ESC_sync\w+_Cntnr_end$/   )
            {
                push @$osError_ar, "ERROR: In ISR task '$taskname' a placeholder '$procname' is used. Placeholder in ISR task are not allowed.\n" .
                                   "Check the configuration values of the file 'rba_OsShell_Sched_dy.xml'.";
            }
        }
    }


    #read and check of rba_OsShell_ReplaceProcess list. But only if no errors found until now.
    if ( !@$osError_ar )
    {
        _readProcessReplacementDat( $osConfig_hr, $osError_ar, $osShell_hr );
    }

    return;
}   #End of sub _readOsConfig




#   #==============================#
#   # Subroutine _readRtaOsConfig  #
#   #==============================#

=head3 Subroutine: _readRtaOsConf()

Read RTAOS config from BDOM

    Input parameters: $osConfig_hr, $osError_ar
    Returns: write immediately to $osConfig_hr and $osError_ar

=cut

sub _readRtaOsConfig
{
    my $osConfig_hr     = $_[0];    #Hash-ref to OS task config, add RTA task conf parts directly to this Hash
    my $osError_ar      = $_[1];    #Array-ref to OS config errors

    my $maxUsedTaskPrio = 0;        #save the max used Prio number of Task (not ISR)
    my $maxUsedCoopTaskPrio=0;      #save the max used cooperative Prio number of Task
    my $RTAOSPrioLevelmax = 0;      #max. OS Prio Level
    my $RTAOSPrioLevelmin = 99999;  #min. OS Prio Level

    # Read RTAOS config from BDOM
    my $rtaos_hr = conf_process::Pop('Os');    #Hashref containing node Os (this is the RTAOS config)

    if(!defined $rtaos_hr)
    {
        push @$osError_ar, "ERROR: No RTAOS configuration present. Please configure RTAOS.\n" ;
        return;     #return, because there is no valid RTAOS configuration!
    }


    # Get the TASKs from RTAOS config
    #################################
    foreach my $ttask_hr ( @{$rtaos_hr->{'OsTask'}} )
    {
        my $taskname = $ttask_hr->{'OsTask__KEY'}{'content'};
        #Tasktype will be fetched from legacy confdat
        $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CONFIGSOURCE'} = 'RTAOS'; #config source is RTAOS
        $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'} = $ttask_hr->{'OsTaskPriority'}{'content'};  #prio
        $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'ACTIVATION'} = $ttask_hr->{'OsTaskActivation'}{'content'};
        $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'COOP'} = 0;       #Default: false = Task is not cooperative

        #special OS-Resources are used for cooperative tasks, their name must start with: OS_RES_COOP_
        if ( exists $ttask_hr->{'OsTaskResourceRef'} ) # if a OS_RES_COOP_... resource exists this tasks is a emulated cooperative task!
        {
            foreach my $tres_hr ( @{$ttask_hr->{'OsTaskResourceRef'}} )
            {
                if ( $tres_hr->{'content'} =~ m!/RTAOS/OS_RES_COOP_.+$! )
                {
                    $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'COOP'} = 1;   # true: this is a emulated cooperative task
                    $maxUsedCoopTaskPrio = $ttask_hr->{'OsTaskPriority'}{'content'} if $ttask_hr->{'OsTaskPriority'}{'content'} > $maxUsedCoopTaskPrio  ; #save maxUsedCoopTaskPrio
                }
            }
        }

        $maxUsedTaskPrio = $ttask_hr->{'OsTaskPriority'}{'content'} if $ttask_hr->{'OsTaskPriority'}{'content'} > $maxUsedTaskPrio  ; #save maxUsedTaskPrio
    }


    # Get the ISRs from RTAOS config
    ################################
    foreach my $tisr_hr ( @{$rtaos_hr->{'OsIsr'}} )
    {
        my $taskname = $tisr_hr->{'OsIsr__KEY'}{'content'};
        $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'TYPE'} = 'ISR';           #Tasktype ISR
        $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CONFIGSOURCE'} = 'RTAOS'; #config source is RTAOS
        $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'} = $tisr_hr->{'OsIsrPriority'}{'content'};  #ISR prio
        $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CAT'} = $tisr_hr->{'OsIsrCategory'}{'content'};   #ISR category
        $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'ACTIVATION'} = $tisr_hr->{'OsIsrAddress'}{'content'};  #ISR Source register

        #get min/max OS Level
        $RTAOSPrioLevelmax = $tisr_hr->{'OsIsrPriority'}{'content'} if $tisr_hr->{'OsIsrPriority'}{'content'} > $RTAOSPrioLevelmax;
        $RTAOSPrioLevelmin = $tisr_hr->{'OsIsrPriority'}{'content'} if $tisr_hr->{'OsIsrPriority'}{'content'} < $RTAOSPrioLevelmin;
    }


    # Get the Owning Application from RTAOS config
    ##############################################
    foreach my $tapp_hr ( @{$rtaos_hr->{'OsApplication'}} )
    {
        foreach my $t_hr ( @{$tapp_hr->{'OsAppTaskRef'}} )
        {
            $t_hr->{'content'} =~ m!/RTAOS/(.*)$!; #Taskname in $1
            $osConfig_hr->{'TASKS'}{$1}{'CONFIG'}{'OWNINGAPP'} = $tapp_hr->{'OsApplication__KEY'}{'content'};  #name of owning Application
            $osConfig_hr->{'RTA_GENERALCFG'}{'APPLICATIONIDS'}{$tapp_hr->{'OsApplication__KEY'}{'content'}} = $tapp_hr->{'OsApplicationCoreAssignment'}{'content'}; #Core number
        }

        foreach my $t_hr ( @{$tapp_hr->{'OsAppIsrRef'}} )
        {
            $t_hr->{'content'} =~ m!/RTAOS/(.*)$!; #Isrname in $1
            $osConfig_hr->{'TASKS'}{$1}{'CONFIG'}{'OWNINGAPP'} = $tapp_hr->{'OsApplication__KEY'}{'content'};  #name of owning Application
            $osConfig_hr->{'RTA_GENERALCFG'}{'APPLICATIONIDS'}{$tapp_hr->{'OsApplication__KEY'}{'content'}} = $tapp_hr->{'OsApplicationCoreAssignment'}{'content'}; #Core number
        }
    }


    # Get some OS-Config datas from RTAOS config
    ############################################
    foreach my $tosos ( keys %{$rtaos_hr->{'OsOS'}} )
    {
        if ( ref($rtaos_hr->{'OsOS'}{$tosos}) eq "HASH" and exists $rtaos_hr->{'OsOS'}{$tosos}{'content'})
        {
            $osConfig_hr->{'RTA_GENERALCFG'}{$tosos} = $rtaos_hr->{'OsOS'}{$tosos}{'content'};
        }
    }

    foreach my $trta ( keys %{$rtaos_hr->{'OsRTATarget'}} )
    {
        if ( ref($rtaos_hr->{'OsRTATarget'}{$trta}) eq "HASH" and exists $rtaos_hr->{'OsRTATarget'}{$trta}{'content'})
        {
            $osConfig_hr->{'RTA_GENERALCFG'}{$trta} = $rtaos_hr->{'OsRTATarget'}{$trta}{'content'};
        }
    }


    # save max used prio numbers
    ############################
    $osConfig_hr->{'RTA_GENERALCFG'}{'RTAOS_MAX_USED_OSPRIO'} = $RTAOSPrioLevelmax;    #save max used RTAOS Prio Level
    $osConfig_hr->{'RTA_GENERALCFG'}{'RTAOS_MIN_USED_OSPRIO'} = $RTAOSPrioLevelmin;    #save min used RTAOS Prio Level

    $osConfig_hr->{'RTA_GENERALCFG'}{'RTAOS_MAX_USED_PREEMPPRIO'} = $maxUsedTaskPrio;   #save max prio number of used preemptive task
    $osConfig_hr->{'RTA_GENERALCFG'}{'RTAOS_MAX_USED_COOPPRIO'} = $maxUsedCoopTaskPrio; #save max prio number of used cooperative task

    return;
}   #End of function _readRtaOsConfig




#   #==============================#
#   # Subroutine _genListCheckConf #
#   #==============================#

=head3 Subroutine: _genListCheckConf()

Analyse $osConfig_hr content and generate lists of 'ok' tasknames for software tasks and ISR tasks.
For each erroneous task config write a error message to @osError_ar.

    TASKLIST        => [ list of Software-Tasknames, sorted by Prio ]
    ISRLIST         => [ list of ISR-Tasknames, sorted by Prio]
    ISRDISABLELIST  => [ list of disbaled ISR-Tasknames, sorted by Name]

    Input parameters: $osConfig_hr, $osError_ar
    Returns: nothing, but writes new tasks lists immediately to $osConfig_hr and erros to $osError_ar

=cut

sub _genListCheckConf
{
    my $osConfig_hr   = $_[0];      #Hash-ref to OS task config
    my $osError_ar    = $_[1];      #Array-ref to OS config errors

    my %taskPrio;       #Temp-Hash:  'prio-number'  => [ Taskname, perhaps more taskname with same prio...]
    my %isrPrio;        #Temp-Hash:  'prio-number'  => [ ISR-Taskname, perhaps more ISR taskname with same prio...]
    my %tcheckSrc;      #Temp-Hash:  'SRC-Register' => ISR-Taskname


    #check Tasks
    ############
    TASK: foreach my $taskname ( sort keys %{$osConfig_hr->{'TASKS'}} ) #check all Tasks (Software and ISR)
    {
        if ( !exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'} )  #each Task musst have a CONFIG
        {
            push @$osError_ar, "ERROR: A process list '$taskname' is configured, but the configuration of this task is missing!\n" .
                               "Please configure a task '$taskname' or remove the process list for this task.";
            next TASK;
        }

        if ( !exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'TYPE'} ) #each config needs a TYPE tag!
        {
            push @$osError_ar, "ERROR: Task '$taskname', missing definition of task type!\n" .
                               "This task has a incomplete definition. Check core and RTAOS config of this task.";
            next TASK;
        }


        if ( $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'TYPE'} =~ m/$osKnownSoftwareTypes/ ) #Software task?
        {
            my $terr; my @tr;               #check that PRIO and ACTIVATION tag exists
            push (@tr, 'Task Priority')    if !exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'};
            push (@tr, 'Task Activation')  if !exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'ACTIVATION'};
            $terr = join( ', ', @tr);

            push @$osError_ar, "ERROR: Task '$taskname', missing config of: '$terr'.\n" .
                               "Check RTAOS and Core config of this task."  if $terr;

            next TASK  if $terr;    #check next, if error found

            # software task config seems OK, add taskname to temporary hash
            # -------------------------------------------------------------
            push @{ $taskPrio{ $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'} } }, $taskname; #append taskname to temp. Hash
        }

        elsif ( $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'TYPE'} eq 'ISR' ) #ISR task?
        {
            # remove not working support of legacy ISR configuration in Confdata-XML format.
            # Legacy XML format has, for example, no Tag to define a core number. So it is not
            # possible and not usefull to try to support this outdated format.
            # todo: remove/fix all old and unnecessary code for old ISR-XML format.
            if ($osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CONFIGSOURCE'} eq "CORE")
            {
                push @$osError_ar, "ERROR: ISR $taskname is configured in legacy confdata format, this configuration format is not supported!\n" .
                      "Please move this ISR configuration to rba_OsShell_EcucValues.arxml file. Open this file in ETAS Gui tool.\n" .
                      "Use this commandline to start the RTA-OS Gui Tool (probably you must change the version number within the paths):\n" .
                      "C:/toolbase/rtaos.tools/5.0.0/bin/rtaoscfg.exe --target_include:C:/toolbase/rtaos.target_tricore.hightec/test5_4.99.0\n\n";
                next TASK;
            }


            #check existens of PRIO, CAT, OWNINGAPP and ACTIVATION
            my $terr; my@tr;
            push (@tr, 'ISR Priority')      if !exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'};
            push (@tr, 'ISR Category')      if !exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CAT'};
            push (@tr, 'ISR Activation')    if !exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'ACTIVATION'};
            push (@tr, 'ISR Owning Application')   if !exists $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OWNINGAPP'};
            $terr = join( ', ', @tr);

            if ( $terr )
            {
                push @$osError_ar, "ERROR: ISR '$taskname', missing config of: '$terr'.\n" .
                                   "Check Core config of this task.";
                next TASK;
            }


            #ignore ISR-Task if no process of this ISR is required! (only for legacy XML configured ISRs)
            #add ignored ISR-Task to List: ISRDISABLELIST
            if ( $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CONFIGSOURCE'} eq 'CORE' )
            {
                #ignore disabled ISR-Tasks: tag ACTIVATION = DISABLE (old core tag: OS_TASKACTIVATION)
                #add ignored ISR-Task to List: ISRDISABLELIST
                if ( $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'ACTIVATION'} eq 'DISABLE' ) #ignore disabled ISR
                {
                    push @{$osConfig_hr->{'ISRDISABLELIST'}}, $taskname;
                    next TASK;
                }

                my $tcnt = @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}}; #get number of processes
                foreach ( @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}} ) #$_ = Proccessname
                {
                    $tcnt-- if not exists $osConfig_hr->{'REQUIRED'}{$_}
                }
                #ignore if no process is required
                if ( $tcnt == 0 )
                {
                    push @{$osConfig_hr->{'ISRDISABLELIST'}}, $taskname;
                    next TASK;
                }
            }
            elsif ( $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CONFIGSOURCE'} eq 'RTAOS' ) #RTAOS config?
            {
                #if the user has configured an ISR in Autosar arxml file, than the user must also configure a
                #process list for this interrupt! It's not supported to "disable" an ISR, which is configured
                #in Autosar ARXML (because than i had to removed the whole ISR config from the Autosar file
                #and that is complicated, confusing and cumbersome).

                if( !exists $osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'} )    #does this isr has no process list?
                {
                    # if this is a special Trap Interrupt (on JDP only) than add a special 'Trap handler prozess'
                    if ( ($osConfig_hr->{'OS_GENERALCFG'}{'McuRbMachineFam'} eq 'MCU_RB_JDP_UC1') and
                         ($osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'ACTIVATION'} =~ m/^IVOR_\d*$/ ) )
                    {
                        $osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}[0] = 'TRAP_HANDLER_DUMMY_PROCESS';
                        insertProcRequired( $osConfig_hr, 'TRAP_HANDLER_DUMMY_PROCESS', $taskname );
                    }

                    else
                    {
                        push @$osError_ar, "ERROR: ISR '$taskname' has no process list. Please define a process list\n" .
                                           "in legacy XML configuration (in DySched file).";
                        next TASK;
                    }
                }

                my $tcnt = @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}}; #get number of processes
                foreach ( @{$osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'}} ) #$_ = Proccessname
                {
                    $tcnt-- if not exists $osConfig_hr->{'REQUIRED'}{$_}
                }
                #Error if no process is required
                if ( $tcnt == 0 )
                {
                    push @$osError_ar, "ERROR: ISR '$taskname' is empty or no process is required. Please require the ISR process\n" .
                                        "(Tag: OS_PROCESS_REQUIRE) in legacy XML configuration.";
                    next TASK;
                }

            }
            else
            {
                die "ERROR: Unknow CONFIGSOURCE -> '$osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'CONFIGSOURCE'}' (this Error never should occur...), stopped";
            }

            #ISR task config seems OK, add ISR-Taskname to temporary hash
            push @{ $isrPrio{ $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'} } }, $taskname; #append taskname to Hash=PRIO

        }   #end of elsif

    }       #End of foreach TASK


    #generate a ISRLIST, sorted by Prio
    #########################################################
    foreach ( sort {$a <=> $b} keys %isrPrio )      #sort prios
    {
        #using the same prio more than once is ok, get all ISR from array, if they use the same prio
        foreach my $isrName ( @{$isrPrio{$_}} )
        {
            push @{$osConfig_hr->{'ISRLIST'}}, $isrName;    #append ISR taskname to array ISRLIST
        }
    }


    #check ISR prios: minPrio(CATEGORY_1) must > maxPrio(CATEGORY_2) (prio overlap-check)
    #####################################################################################
    my $tcat2max=0; my $tcat1min=9999;
    my $tcat2name;  my $tcat1name;
    foreach ( @{$osConfig_hr->{'ISRLIST'}} )    #foreach Name of ISR task
    {
        if ( $osConfig_hr->{'TASKS'}{$_}{'CONFIG'}{'CAT'} eq 'CATEGORY_1' and
             $osConfig_hr->{'TASKS'}{$_}{'CONFIG'}{'PRIO'} < $tcat1min )
        {
            $tcat1min = $osConfig_hr->{'TASKS'}{$_}{'CONFIG'}{'PRIO'};
            $tcat1name = $_;
        }

        elsif ( $osConfig_hr->{'TASKS'}{$_}{'CONFIG'}{'CAT'} eq 'CATEGORY_2' and
                $osConfig_hr->{'TASKS'}{$_}{'CONFIG'}{'PRIO'} > $tcat2max )
        {
            $tcat2max = $osConfig_hr->{'TASKS'}{$_}{'CONFIG'}{'PRIO'};
            $tcat2name = $_;
        }
    }

    if ( $tcat2max > $tcat1min )    #ISR prio config error?
    {
        push @$osError_ar,
              "ERROR: All Category 2 ISR must have a prio which is lower than the lowest priority of each Category 1 ISR.\n" .
              "Category 1: ISR=$tcat1name  PRIO=$tcat1min.\n" .
              "Category 2: ISR=$tcat2name  PRIO=$tcat2max.";
    }


    #generate a TASKLIST, sorted by Prio
    ####################################
    foreach ( sort {$a <=> $b} keys %taskPrio )      #sort by Prio
    {
        push @{$osConfig_hr->{'TASKLIST'}}, $_ foreach @{$taskPrio{$_}};
    }


    #plaus check of Shutdown-Tasks
    ##############################
    # The Shutdown-Task must have higher priority than all other tasks. This is
    # necessary to safely stop all running tasks in shutdown by activating
    # the high-prio Shutdown task.
    my $tmaxPrioStandardTask = 0;
    my $tminPrioShutdownTask = 9999;
    foreach my $taskname ( @{$osConfig_hr->{'TASKLIST'}} )    #foreach Taskname
    {
        if( $taskname =~ m/^OS_Shutdown_.*/i )  # find lowest prio of any Shutdown task
        {
            $tminPrioShutdownTask = $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'} if $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'} < $tminPrioShutdownTask;
        }
        else    # find highest prio of any other task
        {
            $tmaxPrioStandardTask = $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'} if $osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'PRIO'} > $tmaxPrioStandardTask;
        }
    }
    if( $tmaxPrioStandardTask >= $tminPrioShutdownTask )
    {
        my $tErr = "ERROR: Task priority violation. OS_Shutdown_* tasks must have a priority higher than any other task to safely stop all other task in Shutdown.\n";
        $tErr .= "Dump of all configured tasks in ascending order, check priority of OS_Shutdown_* tasks:\n";
        $tErr .= "$_ : $osConfig_hr->{'TASKS'}{$_}{'CONFIG'}{'PRIO'}\n" foreach @{$osConfig_hr->{'TASKLIST'}};  #dump taskname in ascending order
        push @$osError_ar, $tErr;
    }


    #plaus check of the priority of some Tasks
    ##########################################
    # The tasknames and check rules are stored in an array.
    # Only existing task will be checked.
    # The compare rule must be true if the priority is ok.
    my @tcktaskprio = (
                        ['OS_IniDrv_Task',     '>', 'OS_ReIniModeM_Task'],
                        ['OS_ReIni_Task',      '>', 'OS_ReIniModeM_Task'],
                        ['OS_EngReStrt_Task',  '>', 'OS_EngReStrtModeM_Task'],
                        ['OS_SyncIni_Task',    '>', 'OS_Ini_Task'],
                        ['OS_Mo_SyncIni_Task', '>', 'OS_Ini_Task'],
                        ['OS_Shutdown_Seq_Task', '>', 'OS_Shutdown_Bsw_Task'],
                        ['OS_Shutdown_10ms_Task', '>', 'OS_Shutdown_Seq_Task'],
                      );

    foreach my $tcktask_ar (@tcktaskprio)
    {
        if ( exists $osConfig_hr->{'TASKS'}{$tcktask_ar->[0]} and
             exists $osConfig_hr->{'TASKS'}{$tcktask_ar->[2]}       )
            {
                if( ! eval( "$osConfig_hr->{'TASKS'}{$tcktask_ar->[0]}{'CONFIG'}{'PRIO'} $tcktask_ar->[1] $osConfig_hr->{'TASKS'}{$tcktask_ar->[2]}{'CONFIG'}{'PRIO'}" ) )
                {
                    push @$osError_ar,
                          "ERROR: Task priority violation. The required prioritys for this Tasks must be: $tcktask_ar->[0] $tcktask_ar->[1] $tcktask_ar->[2]\n" .
                          "Reason: If the task priority is wrong the task will not be scheduled in correct order or may run in a deadlock.\n";
                }

            }
    }

    return;
}   #End of sub _genListCheckConf()




#   #=======================================#
#   # Subroutine _readProcessReplacementDat #
#   #=======================================#

=head3 Subroutine: _readProcessReplacementDat()

read and some plaus check of Process replacement data

    Input:    $osConfig_hr, $osError_ar, $osShell_hr
    Output:   add Process-Replacement-Data to $osConfig_hr
    Output:   Error-Message in $osError_ar if plaus errors exists

=cut

sub _readProcessReplacementDat
{
    my $osConfig_hr   = $_[0];      #Hash-ref to OS task config
    my $osError_ar    = $_[1];      #Array-ref to OS config errors
    my $osShell_hr    = $_[2];      #Array-Ref to rba_OsShell-Config

    if( exists $osShell_hr->{'rba_OsShell_ReplaceProcess'} )
    {
        foreach my $os_replace_hr (@{$osShell_hr->{'rba_OsShell_ReplaceProcess'}})
        {
            foreach ( ('rba_OsShell_NameReplaceInTask', 'rba_OsShell_OriginalProcess', 'rba_OsShell_ReplacementProcess' ) )   #check: tags must exists
            {
                if ( !exists $os_replace_hr->{$_}{'content'} )
                {
                    push @$osError_ar, "ERROR: Missing config tag '$_' in container 'rba_OsShell_ReplaceProcess'!\n" .
                                       "Check configuration at: '$os_replace_hr->{'FileRef'}' in Module '$os_replace_hr->{'Module'}'.\n";
                    next;
                }
            }

            my $taskname = $os_replace_hr->{'rba_OsShell_NameReplaceInTask'}{'content'};
            my $oriprocname = $os_replace_hr->{'rba_OsShell_OriginalProcess'}{'content'};

            if( exists $osConfig_hr->{'TASKS'}{$taskname} )
            {
                if ( !exists $osConfig_hr->{'REQUIRED'}{$oriprocname} )   #Error, if this process is not required
                {
                    push @$osError_ar, "ERROR: The process '$oriprocname' within task '$taskname' should be bypassed, but the process does not exist!\n" .
                                       "Check configuration at: '$os_replace_hr->{'FileRef'}' in Module '$os_replace_hr->{'Module'}'.\n";
                }

                $osConfig_hr->{'TASKS'}{$taskname}{'PROCREPLACELIST'}{$oriprocname} = $os_replace_hr->{'rba_OsShell_ReplacementProcess'}{'content'}; #set new processname
            }
            else
            {
                push @$osError_ar, "ERROR: The process '$oriprocname' within task '$taskname' should be bypassed, but the task does not exist!\n" .
                                   "Check configuration at: '$os_replace_hr->{'FileRef'}' in Module '$os_replace_hr->{'Module'}'.\n";
            }

        } #end foreach
    }

} #End of sub _readProcessReplacementDat()




#   #==================#
#   # Subroutine Check #
#   #==================#

=head3 Subroutine: Check()

Check of core OS config and RTA-OS config. Calling
conf_process:Exit on Error.

    Input:    Filename of RTA-ARXML configuration
    Output:   -

=cut

sub Check
{
    my $arxmlFilename = $_[0];    #Filename of RTA-ARXML configuration

    my $osError_ar = checkOsConfig( $arxmlFilename );

    if ( @$osError_ar )         #print error if length of error-array is true (>0)
    {
        # join -> make one string from all the error messages wich are within the array
        # the concationation of space+return at the beginning and end only
        # exist to trick the silly Exit print to make the output more readable!

        conf_process::Exit( " \n" . join ( "\n\n", @$osError_ar) . "\n ");
    }

    return;
}   #end of Check


#   #=============================================== #
#   # Subroutine readSwTracingConfig #
#   #=============================================== #
#   reads the rba_SwTrace configuration

sub readSwTracingConfig
{
    my $SwTraceConfig_hr;

    $SwTraceConfig_hr = conf_process::Pop("rba_SwTrace");

    return $SwTraceConfig_hr;
}


#   #=============================================== #
#   # Subroutine getTaskRespTimeMon_hr               #
#   #=============================================== #
#   Filters all relevant task for response time monitoring:
#     - OS_<x>ms_Task
#     - OS_Infra<x>ms_Task
#   Forwards an NvM block which size depends on the number of tasks.
sub getTaskRespTimeMon_hr
{
    my $OsConfig = $_[0];

    my $MonTask;
    my $NumberOfMonTask = 0;

    my $OsTasks = $OsConfig->{'OsTask'};

    foreach my $task (@{ $OsTasks })
    {
        my $name = $task->{'OsTask__KEY'}{'content'};

        if (
                ($name =~ /^OS_\d{1,4}ms_Task$/)
              ||($name =~ /^OS_Infra.+ms_Task$/)
            )
        {
            $MonTask->{$name} = 1;
            $NumberOfMonTask = $NumberOfMonTask + 1;
        }
    }




    # the nvm block must have a size of : (number of tasks)*(sizeof(rba_OsShell_Time_t))
    my $NvMSize = $NumberOfMonTask*4;

    #Push to NvM module
    conf_process::Push("rba_OsShell",["NvM"],
        { NvM__KEY   => {content => "NvM"},
          NvMBlockDescriptor    => (
                                        {
                                            'NvMBlockCrcType'              => {'content' => 'NVM_CRC16'},
                                            'NvMBlockDescriptor__KEY'      => {'content' => 'rba_OsShell_LifeTimeRespTimeNvMTable'},
                                            'NvMBlockJobPriority'          => {'content' => '1'},
                                            'NvMBlockManagementType'       => {'content' => 'NVM_BLOCK_NATIVE'},
                                            'NvMBlockUseCrc'               => {'content' => 'true'},
                                            'NvMBlockUseSyncMechanism'     => {'content' => 'false'},
                                            'NvMBlockWriteProt'            => {'content' => 'false'},
                                            'NvMCalcRamBlockCrc'           => {'content' => 'false'},
                                            'NvMMaxNumOfReadRetries'       => {'content' => '0'},
                                            'NvMMaxNumOfWriteRetries'      => {'content' => '0'},
                                            'NvMNvBlockLength'             => {'content' => "$NvMSize"},
                                            'NvMNvBlockNum'                => {'content' => '1'},
                                            'NvMNvramDeviceId'             => {'content' => '0'},
                                            'NvMRamBlockDataAddress'       => {'content' => 'rba_OsShell_LifeTimeRespTimeTable'},
                                            'NvMResistantToChangedSw'      => {'content' => 'true'},
                                            'NvMRomBlockNum'               => {'content' => '0'},
                                            'NvMSelectBlockForReadAll'     => {'content' => 'true'},
                                            'NvMSelectBlockForWriteAll'    => {'content' => 'true'},
                                            'NvMStaticBlockIDCheck'        => {'content' => 'false'},
                                            'NvMWriteBlockOnce'            => {'content' => 'false'},
                                            'NvMWriteVerification'         => {'content' => 'false'},
                                            'NvMWriteVerificationDataSize' => {'content' => '0'}
                                        }
                                   )
        },
        "/AUTOSAR_NvM/EcucModuleDefs"
    );


    return $MonTask;
}

#   #=============================================== #
#   # Subroutine readResourceConfig #
#   #=============================================== #
#   reads the rba_OsShell Resource container configuration

sub readResourceConfig
{
    my $ResConfig;

    $ResConfig = conf_process::Pop("rba_OsShell");

    return $ResConfig->{'rba_OsShell_ResourceConfiguration'};
}

#   #================================================ #
#   # Subroutine checkImplDataType_rba_OsShell_Time_t #
#   #================================================ #

=head3 Subroutine: checkImplDataType_rba_OsShell_Time_t()

Validate the Implementation data type of rba_OsShell_Time_t
because for the NvM size a width of 32 bits is assumed

    Input:    None
    Output:   -

=cut

sub checkImplDataType_rba_OsShell_Time_t
{
    my $arxmlgenconfig = conf_process::Pop("rba_ArxmlGen");
    my $ImplDataType_found = 0;

    foreach my $arxmlgenelements (@{ $arxmlgenconfig->{'rba_ArxmlGen_Comp'}})
    {
        if($arxmlgenelements->{rba_ArxmlGen_Comp__KEY}{'content'} eq "rba_OsShell")
        {
            foreach my $impldatatype (@{$arxmlgenelements->{'rba_ArxmlGen_ImplDataType'}})
            {
                if( $impldatatype->{rba_ArxmlGen_ImplDataType__KEY}{'content'} eq "rba_OsShell_Time_t" )
                {
                    $ImplDataType_found = 1;

                    if($impldatatype->{rba_ArxmlGen_ImplDataTypeBaseRef}{'content'} ne "/AUTOSAR_PlatformTypes/ImplementationDataTypes/uint32")
                    {
                        conf_process::Exit( "\n Error: Implementation data type of rba_OsShell_Time_t is no longer specified as uint32 of the Autosar Platform Types.\n".
                                            "This type is required, because for the NvM size of the TaskRespTimeMonitoring Measurements is based on this type.\n");
                    }
                }
            }
            if($ImplDataType_found == 0)
            {
                conf_process::Exit( "\n Error: Definition of Implementation data type rba_OsShell_Time_t should be done in rba_OsShell_Prot_EcucValues.arxml .\n");
            }

        }
    }
}



#   #================================#
#   # Subroutine _readCpuTypeAndFreq #
#   #================================#

=head3 Subroutine: _readCpuTypeAndFreq()

Get Cpu type and System Timer frequenc from BDOM

    Input:    $osConfig_hr, $osError_ar
    Output:   - (changes osConfig_hr immediately)

=cut

sub _readCpuTypeAndFreq
{
    my $osConfig_hr = $_[0];
    my $osError_ar  = $_[1];      #Array-ref to OS config errors

    # Get the ECUC values to find the current Machine Family
    my $os_McuEcuc_ph   = conf_process::Pop("Mcu");

    # Get and store the Cpu machine familiy and machine type from Mcu Module
    ########################################################################
    $osConfig_hr->{'OS_GENERALCFG'}{'McuRbMachineFam'} = $os_McuEcuc_ph->{'McuRbCpuInformation'}{'McuRbMachineFam'}{'content'};
    $osConfig_hr->{'OS_GENERALCFG'}{'McuRbMachineType'} = $os_McuEcuc_ph->{'McuRbCpuInformation'}{'McuRbMachineType'}{'content'};

    # Check machine family
    ######################

    if ( ($osConfig_hr->{'OS_GENERALCFG'}{'McuRbMachineFam'} ne 'MCU_RB_IFX_UC1') and
         ($osConfig_hr->{'OS_GENERALCFG'}{'McuRbMachineFam'} ne 'MCU_RB_JDP_UC1')
       )
    {
        push @$osError_ar, "ERROR: Unknow MCU Machine Family: $osConfig_hr->{'OS_GENERALCFG'}{'McuRbMachineFam'}\n" .
                           "Only this Machine Familys are supported: MCU_RB_IFX_UC1, MCU_RB_JDP_UC1";
    }


    # Get Cpu frequency (STM: System Timer)
    #######################################
    my $os_McuCpuClockFreq_ar = $os_McuEcuc_ph->{'McuModuleConfiguration'};
    my $os_stm_cnt=0;           #count number of post-build which use different STM frequencies
    my $os_stm_freq=0;          #STM frequency found
    my $os_stm_errinfo='';      #error string in case different post-build settings found
    my $os_stm_fileref='';      #keep fileref for error print

    # check the F_STM value for all post-build configurations! If more than one configuration
    # exists, all F_STM values must be equal. The Autosar OS does not support post-build.
    #########################################################################################
    foreach my $os_McuModCfg_hr (@{$os_McuCpuClockFreq_ar})
    {
        $os_stm_fileref = $os_McuModCfg_hr->{'FileRef'};    #keep ref in case if no F_STM is found
        foreach my $os_McuClkSetCfg_hr (@{$os_McuModCfg_hr->{'McuClockSettingConfig'}})
        {
            foreach my $os_McuClkRefCfg_hr (@{$os_McuClkSetCfg_hr->{'McuClockReferencePoint'}})
            {
                if ($os_McuClkRefCfg_hr->{'McuClockReferencePoint__KEY'}{'content'} eq 'F_STM')
                {
                    if ($os_stm_cnt == 0)
                    {
                        $os_stm_cnt++;          #found first STM frequenc content
                        $os_stm_freq = $os_McuClkRefCfg_hr->{'McuClockReferencePointFrequency'}{content};
                    }
                    else
                    {
                        if ($os_stm_freq != $os_McuClkRefCfg_hr->{'McuClockReferencePointFrequency'}{content})
                        {
                            $os_stm_cnt++;      #found different STM frequenc in other post-build config!
                        }
                    }
                    $os_stm_errinfo .= "post-build variant: $os_McuModCfg_hr->{'McuModuleConfiguration__KEY'}{'content'} -> " .
                                       "$os_McuClkRefCfg_hr->{'McuClockReferencePoint__KEY'}{'content'} = " .
                                       "$os_McuClkRefCfg_hr->{'McuClockReferencePointFrequency'}{'content'}\n";
                    $os_stm_fileref = $os_McuClkRefCfg_hr->{'FileRef'};
                }
            }
        }
    }

    if ($os_stm_cnt == 0)
    {
        push @$osError_ar, "ERROR: System Timer configuration error, no tag 'McuClockReferencePoint__KEY' with value 'F_STM' found!\n" .
                           "Check configuration at: $os_stm_fileref\n" ;
    }
    elsif ($os_stm_cnt > 1)
    {
        push @$osError_ar, "ERROR: According to the Autosar OS specification the OS does not support post-build configuration.\n" .
                           "But this configuration defines different clock frequencies for post-build:\n" .
                            $os_stm_errinfo .
                           "Check configuration at: $os_stm_fileref\n" .
                           "Hint: Define the same System Timer (F_STM) frequency for each post-build configuration.\n";
    }


    $osConfig_hr->{'OS_GENERALCFG'}{'OS_STMFREQ'} = $os_stm_freq;   #store STM frequency in [hz]

    return;
}   #end of _readCpuTypeAndFreq



#   #===============================#
#   # Subroutine insertProcRequired #
#   #===============================#

=head3 Subroutine: insertProcRequired()

Insert a required process into REQUIRED hash structure

    Input:    $osConfig_hr, Processname, Taskname
    Output:   -

=cut

sub insertProcRequired
{
    my $osConfig_hr = $_[0];
    my $procname    = $_[1];
    my $taskname    = $_[2];

    if ( exists $osConfig_hr->{'REQUIRED'}{$procname} )
    {
        push @{$osConfig_hr->{'REQUIRED'}{$procname}}, $taskname;   #append taskname to array
    }
    else
    {
        $osConfig_hr->{'REQUIRED'}{$procname} = [ $taskname ]; #add taskname
    }

    return;
} # end of insertProcRequire



#   #============================#
#   # Subroutine getFileTemplate #
#   #============================#

=head3 Subroutine: getFileTemplate()

Create and return a file template for C or H files type

    Input:    filename
    Output:   returns a string with a file template for C or H files

The Template uses also String Placeholders (for example: </TEMPLATE_INCLUDES/>).
The user must substitue this string with the correct values for the specific use case.

=cut

sub getFileTemplate
{
    my $fn = basename($_[0]);   # store filename without path

    my $incGuard = uc($fn);
    $incGuard =~ s/\./_/g;

    # create file template
    my $tFile = <<'TEMPLATE_END';
/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/
/* File generated by rba_OsShell script */

TEMPLATE_END

    if( $fn =~ m/\.h$/i )   # if filetype is .h add a include guard
    {
        $tFile .= "#ifndef $incGuard\n" .
                  "#define $incGuard\n";
    }

$tFile .= <<"TEMPLATE_END2";

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/

</TEMPLATE_INCLUDES/>

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

</TEMPLATE_DEFINES/>

/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/

</TEMPLATE_TYPES/>

/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/

</TEMPLATE_VARIABLES/>

/*
**********************************************************************************************************************
* Extern + Prototype declarations
**********************************************************************************************************************
*/

</TEMPLATE_EXTERNS/>

/*
**********************************************************************************************************************
* code
**********************************************************************************************************************
*/

</TEMPLATE_CODE/>

/*
**********************************************************************************************************************
* End of file: $fn
**********************************************************************************************************************
*/

TEMPLATE_END2


    if( $fn =~ m/\.h$/i )   # end of include guard
    {
        $tFile .= "#endif\n";
    }

    return $tFile;
}   # end of getFileTemplate



####################################################################################################
# Module has to return true as the last statement to indicate successful loading and
# execution of any initialization code.
####################################################################################################
{
    return 1;
}

__END__

=head1 Example function calling

    os_chk::Check("rta_os_config.arxml");   #read and check config, call conf_process::Exit() on error

    $osConfig_hr = rba_OsShell_Utils::readOsConfig( "rta_os_config.arxml" );  #Read the config of Core and RTA-OS config

    rba_OsShell_Utils::writeXFileOs( "./Dump/os_auto_conf_sched.xml", $osConfig_hr );

    rba_OsShell_Utils::writeCFileIsrhandler( "os_isr_conf.ct", "./Dump/os_isr_conf.c", $osConfig_hr );

    rba_OsShell_Utils::writeCHFileSchedule( "os_sched_conf.ct", "./Dump/os_sched_conf.c", $osConfig_hr );

    rba_OsShell_Utils::writeXFileRta( "rta_os_config.arxml", "./Dump/rta_os_config_new.arxml", $osConfig_hr );

    rba_OsShell_Utils::writeFileOsReport( "./Dump/os_report.txt", $osConfig_hr );

=head1 LICENSE AND COPYRIGHT

    ###########################################################
    #                                                         #
    # (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART #
    #                                                         #
    ###########################################################
    #                                                         #
    #    __   __   ___  __                                    #
    #   /_ / /  / /__  /    /__/                              #
    #  /__/ /__/ __ / /__  /  /                               #
    #                                                         #
    #  C O R E                                                #
    #                                                         #
    ###########################################################

=cut
