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
# Script used to generate configuration files for Autosar RTA-OS:
#
# Author: CDG-SMT/ESB2 - Meyer, Klaus-Gerd
####################################################################################################

package rba_OsShell_EcucProc;

use strict;
use warnings;

# import modules:
use conf_process;
use Storable qw(nstore);#need 'nstore' function for store of data for rba_osshell_postprocess.pl
use File::Spec;         #need to convert paths from absolut to relativ
use File::Find;         #find files

#use Data::Dumper;
#open (my $fh, '>', './Dumper_rbaOsShell_confparam.txt');
#print $fh Dumper(\%ProcessRequireList);
#close $fh;



####################################################################################################
# Global variables
####################################################################################################

my $WhoAmI = 'rba_OsShell';   #Name of this Module
my $osConfig_hr;              #Hashref, ref to data structure of whole OS-config from Core and RTA-OS
my $SwTracingCfg_hr;          #Hashref, ...

my $osTemplSched_c = "rba_OsShell_Schedule_Cfg.ct";             #input template files
my $osTemplIsr_c   = "rba_OsShell_Isr_Cfg.ct";
my $RTAOS_CFG_FILE = "rba_OsShell_EcucValues.arxml";            #configuration of RTAOS (arxml-format)
my $RTAOS_AUTO_CFG_FILE = "rba_OsShell_EcucValues_gen.arxml";   #configuration of RTAOS (arxml-format)

my $postprocDatFile  = "rba_OsShell_AutoConf_Postprocess.bin";  #input data for OS_POSTPROCESS.PL script

my $genCFileSched     = "rba_OsShell_Schedule_Cfg.c";           #Name of generated output files
my $genHFileSched     = "rba_OsShell_Schedule_Cfg.h";
my $genCFileIsr       = "rba_OsShell_Isr_Cfg.c";
my $genHFileOsShell   = "rba_OsShell_Cfg.h";
my $genCFileTimeStamp = "rba_OsShell_TimeStamp.c";
my $genHFileTimeStamp = "rba_OsShell_TimeStamp.h";
my $genSchedXmlMcop   = "rba_OsShell_AutoConf_sched.xml";       #Input for DAMOS/MCOP-Tool
my $genSchedXmlEhooks = "rba_OsShell_AutoConfMsg_sched.xml";    #Input for EHOOKS-Tool
my $genOsReport       = "rba_OsShell_Report.txt";

my $callRtaosGen  = 1;     #true=1/false=0: true: os_postprocess.pl calls rtaosgen.exe
                           #false: in this case the build itself must call rtaosgen.exe and use the generated
                           #lib and the generated header files (the build must take care of this files!)


# Variables initialized by method 'Register'
my $genCSourcesTarget;

my $selfStoreDir;
my $osArxmlStoreDir;    # path where the OS-ARXML EcucValues file is stored


####################################################################################################
# generate method
#
# The config data was read by config check allready.
# Write file for Damos and for rba_OsShell_PostProcess.
# The content of the source files will be generated later by os_postprocess.pl
#
####################################################################################################
sub Generate
{
    LoadIniData(@_);    #Initialise data, file, paths , load Perl modules...

    # check Core and RTA-OS config!
    rba_OsShell_Utils::Check( $osArxmlStoreDir . $RTAOS_CFG_FILE );   #does not return on config error (calls conf_process::Exit on error)

    # read core os config and RTA_OS config
    $osConfig_hr = rba_OsShell_Utils::readOsConfig( $osArxmlStoreDir . $RTAOS_CFG_FILE );  #Read the config of Core and RTA-OS config

    $SwTracingCfg_hr = rba_OsShell_Utils::readSwTracingConfig();

    conf_process::Log( "# begin generate phase for " . $WhoAmI . "\n");

    # For test purposes write the generated hash as text to a file (contains pushed task)
    # conf_process write this files only, if in "Dump" mode...
    #conf_process::CreateDumpFile("gen_dumps_target/parse.txt_os", $WhoAmI);
    #conf_process::CreateDumpFile("gen_dumps_target/parse.txt_oscfg", "OSCFG");

    # reads os configuration from bdom
    my $OsConfigProcessPop = conf_process::Pop("Os");

    my $ResourceSwitch = rba_OsShell_Utils::readResourceConfig();

    my $TaskRespTimeMon_hr;
    if(($ResourceSwitch->{'rba_OsShell_ResourceConfiguration_Switch'}{'content'}) eq ('ResourceON'))
    {
        # Generates a hash.
        # It contains all tasks which shall be considered for the task response time monitoring.
        # This shall only be done if the resource switch has the value ResourceON.
        $TaskRespTimeMon_hr = rba_OsShell_Utils::getTaskRespTimeMon_hr($OsConfigProcessPop);
    }

    # generate measurements for each raster counter
    rba_OsShell_Utils::pushToArxml($osConfig_hr, $TaskRespTimeMon_hr, $OsConfigProcessPop, $ResourceSwitch);

    # generate Schedule information (XML file), this file is input for Damos/MCOP tool!
    rba_OsShell_Utils::writeXFileOs( $genCSourcesTarget . $genSchedXmlMcop, $osConfig_hr );



    #save data for rba_OsShell_PostProcess.pl, use temp annonym array for storable
    #-----------------------------------------------------------------------------
    conf_process::MakePathRelative($selfStoreDir);            #make path relative for Postprocess
    conf_process::MakePathRelative($osArxmlStoreDir);         #make path relative for Postprocess
    my $_temp_array = [ 'Fileversion 10',    #update the version number if changing array data structure (also in rba_OsShell_PostProcess.pl)
                        $callRtaosGen,
                        $selfStoreDir,
                        $osArxmlStoreDir,
                        $RTAOS_CFG_FILE,
                        $RTAOS_AUTO_CFG_FILE,
                        $osTemplSched_c,
                        $osTemplIsr_c,
                        $genHFileOsShell,
                        $genCFileSched,
                        $genHFileSched,
                        $genCFileTimeStamp,
                        $genHFileTimeStamp,
                        $genCFileIsr,
                        $genSchedXmlEhooks,
                        $genOsReport,
                        $osConfig_hr,
                        $SwTracingCfg_hr,
                        $ResourceSwitch,
                        $TaskRespTimeMon_hr,
                      ];

    nstore( $_temp_array, "$genCSourcesTarget$postprocDatFile" )       #dump data for rba_OsShell_PostProcess.pl
         or conf_process::Exit( "ERROR: could not write $genCSourcesTarget$postprocDatFile!\n ");

    #
    # all source files will be generated later in the build by rba_OsShell_PostProcess.pl
    #

}



####################################################################################################
# LoadIniData function
# Initialisation of all data like paths, filenames and so on
####################################################################################################
sub LoadIniData
{
    my $targetPathArr = $_[1];  # Array with target paths
       $selfStoreDir  = $_[2];  # Input path of scripts and template files

    my @allArxmlStoreDirs;      # Array, temporary stores the returned paths from GetArtefacts() function

    # get the path where OS ARXML EcucValues file is stored!
    @allArxmlStoreDirs = conf_process::GetArtefacts();

    my $numFiles = 0;
    foreach my $file (@allArxmlStoreDirs) {
	    conf_process::MakePathPortable($file);  #cleaning paths (change \ to /)

	    if($file =~ m/(.*)$RTAOS_CFG_FILE$/) {
	    	$numFiles++;
	    	$osArxmlStoreDir = $1;
	    }
    }

    if ( !$osArxmlStoreDir || $numFiles > 1)
    {
        conf_process::Exit( "ERROR: No input file were found or found in more than one configuration file '$RTAOS_CFG_FILE' in this project!\n" .
                            "GetArtefacts() returns this list of files:\n" .
                            join( "\n", @allArxmlStoreDirs ) . "\n" .
                            "Hint: Check why there is no input file or more than one configuration files selected wihin this project.\n \n"
                          );
    }

    conf_process::Log("# start " . $WhoAmI . " configuration script!\n");

    $genCSourcesTarget  = $$targetPathArr[0];     #C source files

    ################################################################################################
    # Require used modules
    ################################################################################################
    require $selfStoreDir . "rba_OsShell_Utils.pm";    #Load Utils module

}


####################################################################################################
# PlausibilityCheck Action
#
# Validate the rba_MultiStackTrace_Threshold Level
#
####################################################################################################

sub PlausibilityCheck
{
    $selfStoreDir  = $_[2];  # Input path of scripts and template files

    ################################################################################################
    # Require used modules
    ################################################################################################
    require $selfStoreDir . "rba_OsShell_Utils.pm";    #Load Utils module

    # check configuration values
    # --------------------------
    conf_process::Log("# begin plausibility checks for " . $WhoAmI . "\n");

    #Validate the implementation data type rba_OsShell_Time_t
    rba_OsShell_Utils::checkImplDataType_rba_OsShell_Time_t();
    conf_process::Log("... plausibility checks done. \n");

}

#**********************************************************************************************************************
# Actions
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# Prepare: Example code for the automatic creation of a DemEvent via Perl code
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
    # Create initial log entry
    my $nameAction_s = 'rba_OsShell_ForwardAction';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Check if the dynamic creation of DemEvents is enabled
    my $ecuc_ph = conf_process::Pop('rba_OsShell');
    if (exists($ecuc_ph->{'rba_OsShell_ResourceConfiguration'}{'rba_OsShell_DemEventParameter'}) &&
        $ecuc_ph->{'rba_OsShell_ResourceConfiguration'}{'rba_OsShell_DemEventParameter'}->{'rba_OsShell_DynCreate_rba_MultiStackTrace_Threshold'}->{'content'} eq 'Standard')
    {
        if(!(($ecuc_ph->{'rba_OsShell_ResourceConfiguration'}->{'rba_OsShell_ResourceConfiguration_Switch'}{'content'}) eq ('ResourceON')))
        {
            conf_process::Exit( "\n Error: Configure rba_OsShell->rba_OsShell_ResourceConfiguration->rba_OsShell_ResourceConfiguration_Switch to ON, only then Dynamic DEM Event rba_MultiStackTrace_Threshold be forwarded. \n");
        }
        # Create a Dem event and push it to Dem
        conf_process::Push
        (
            'rba_OsShell',
            ['Dem'],
            {
                'Dem__KEY'      => {'content' => 'Dem'},
                'DemConfigSet'  =>
                {
                    'DemConfigSet__KEY' => {'content' => 'DemConfigSet'},
                    'DemEventParameter' =>
                    {
                        'DemEventParameter__KEY' => {'content' => 'rba_MultiStackTrace_Threshold'},
                        'DemEventDescription'    => {'content' => 'Stack memory threshold overrun'},
                        'DemEventKind'           => {'content' => 'DEM_EVENT_KIND_BSW'},
                        'DemEventClass'          =>
                        {
                            'DemEventClass__KEY'        => {'content' => 'DemEventClass'},
                            'DemEventOBDReadinessGroup' => {'content' => 'DEM_OBD_RDY_NONE'},
                            'DemEventDestination'   =>  {'content' => 'DEM_DTC_ORIGIN_PRIMARY_MEMORY'},
                            'DemEventSignificance'      => {'content' => 'DEM_EVENT_SIGNIFICANCE_FAULT'},
                            'DemDebounceAlgorithmClass' =>
                            {
                                'DemDebounceAlgorithmClass__KEY' => {'content' => 'DemDebounceAlgorithmClass'},
                                'DemDebounceMonitorInternal' =>
                                {
                                    'DemDebounceMonitorInternal__KEY' => {'content' => 'DemDebounceAlgorithmClass'},
                                    'DemCallbackGetFDC' =>
                                    {
                                        'DemGeneralCallbackGetFDCFncUsed' =>{'content' => 'true'}
                                    }
                                }
                            }
                        },
                        'DemEventClassRB'        =>
                        {
                            'DemEventClassRB__KEY' => {'content' => 'DemEventClassRB'},
                            'DemShiftView'         => {'content' => 'rba_OsShell'}
                        },
                        'DemRbDoc'               =>
                        {
                            'DemRbDoc__KEY'            => {'content' => 'DemRbDoc'},
                            'DemRbDocFailedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">Measured stack consumption is greater than value of rba_MultiStackTrace_ThresholdLevel.</L-1></P></ADD-INFO-5>'},
                            'DemRbDocFailedDebouncing' => {'content' => '<ADD-INFO-5><P><L-1 L="EN">None</L-1></P></ADD-INFO-5>'},
                            'DemRbDocFaultReaction'    => {'content' => '<ADD-INFO-5><P><L-1 L="EN">ECU Reset</L-1></P></ADD-INFO-5>'},
                            'DemRbDocPassedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">Never reported as PASSED, as there should be no healing of this failure.</L-1></P></ADD-INFO-5>'},
                            'DemRbDocPassedDebouncing' => {'content' => '<ADD-INFO-5><P><L-1 L="EN">None</L-1></P></ADD-INFO-5>'},
                            'DemRbDocTestPrecondition' => {'content' => '<ADD-INFO-5><P><L-1 L="EN">None</L-1></P></ADD-INFO-5>'},
                            'DemRbFDoc' =>
                            {
                                'DemRbFDoc__KEY'                               => {'content' => 'DemRbFDoc_rba_OsShell'},
                                'DemRbFDocApplObdLaw'                          => {'content' => 'none'},
                                'DemRbFDocFailedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">Measured stack consumption is greater than value of rba_MultiStackTrace_ThresholdLevel.</L-5></VERBATIM></COND-INFO>?>'},
                                'DemRbFDocFailedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">None</L-5></VERBATIM></COND-INFO>?>'},
                                'DemRbFDocMonitoringDeactivation'              => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">None</L-5></VERBATIM></COND-INFO>?>'},
                                'DemRbFDocMonitoringFrequency'                 => {'content' => 'continuous'},
                                'DemRbFDocMonitoringStrategyComprehensiveComp' => {'content' => 'none'},
                                'DemRbFDocPassedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">Never reported as PASSED, as there should be no healing of this failure.</L-5></VERBATIM></COND-INFO>?>'},
                                'DemRbFDocPassedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">None</L-5></VERBATIM></COND-INFO>?>'},
                                'DemRbFDocTestPrecondition'                    => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">None</L-5></VERBATIM></COND-INFO>?>'},
                                'DemRbFDocMonitoredComponent'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/ECM_RAM'},
                                'DemRbFDocMonitoringStrategy'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/other_strategy'}
                            }
                        }
                    }
                }
            },
            '/AUTOSAR_Dem/EcucModuleDefs'
        );

        # Also push a reference to this newly created DemEvent to my DemEventRef
        # (has to be commented out in this example because there cannot be two actions both reading from and writing to rba_Example)
        conf_process::Push
        (
             'rba_OsShell',
             ['rba_OsShell'],
             {
                 'rba_OsShell__KEY'      => {'content' => 'rba_OsShell'},
                 'rba_OsShell_ResourceConfiguration'    =>
                 {
                    'rba_OsShell_ResourceConfiguration__KEY' => {'content' => 'rba_OsShell_ResourceConfiguration'},
                    'rba_OsShell_DemEventParameter'  =>
                    {
                         'rba_OsShell_DemEventParameter__KEY' => {'content' => 'rba_OsShell_DemEventParameter'},
                         'rba_OsShell_Threshold_DemEventRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemConfigSet/rba_MultiStackTrace_Threshold'}
                    }
                 }
             },
             '/RB/RBA/rba_OsShell/EcucModuleDefs'
         );
    }

    # Create final log entry
    conf_process::Log("Action \"$nameAction_s\" finished.");
    conf_process::Log("");
}

####################################################################################################
# Module has to return true as the last statement to indicate successful loading and
# execution of any initialization code.
####################################################################################################
{
  1;
}

# end of file rba_OsShell_EcucProc.pm
