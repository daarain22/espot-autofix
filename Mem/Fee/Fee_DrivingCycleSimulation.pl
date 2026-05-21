#!/usr/bin/perl
# fahrzyklenrechner.pl
# Version <siehe Variable $SCRIPT_VERSION!>
#
# Script zum Berechnen/Simulieren der möglichen Fahrzyklen in einem MDG1 Steuergerät mit Cubas Fee !
# --------------------------------------------------------------------------------------------------

use strict;
use POSIX;
use Data::Dumper; 
use XML::Simple;
use warnings;

####################################################################################################
#                     C U R R E N T  - - S C R I P T - - V E R S I O N !!!!!!                      #
####################################################################################################
my $SCRIPT_VERSION = "1.2.0";

my $debug  = 0;  # enable debugging of this script

# %LstBlkCopyInSec = {
#                       '1' => {                                    <== Blocknumber
#                                   'NAME' => 'Block_Statisch',     <== Blockname
#                                   'SECTOR' => 0,                  <== Sector with the newest copy 
#                                   'VERSION' => 1,                 <== Counter how often the block was written
#                                   'COPIED'  => 19,                <== Copied during sector change
#                                   'TRIG_SEC_CHNGE' => 0           <== Counter of triggered sector changes by this block
#                               },
#                       '0' => {
#                                   'NAME' => 'Block_Dynamisch',
#                                   'SECTOR' => 3,
#                                   'VERSION' => 106,
#                                   'COPIED'  => 10,
#                                   'TRIG_SEC_CHNGE' => 7
#                              },
#                        :
#                        :
#                        :
#                    };

my %CPU_SupportedTypes = (
                        # IFX
						MCU_RB_IFX_UC1_DEV1_C40 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 500000,
                                FLASH_SECTOR_SIZE  =>                   # 8 x 4k -> 567.000 rDCs (4 x 8k = 32k -> 288.000 rDCs)
                                [
									
                                    4096,
									4096,
									4096,
									4096,
									4096,
									4096,
									4096,
									4096
                                ]
                            }        
                        },    
						MCU_RB_IFX_UC1_DEV1_C65 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 500000,
                                FLASH_SECTOR_SIZE  =>                   # 8 x 2k -> 484.000 rDCs (16 x 1k -> 653.000 rDCs)
                                [
									
									2048,
									2048,
									2048,
									2048,
									2048,
									2048,
									2048,
									2048
                                ]
                            }        
                        },    
						MCU_RB_IFX_UC1_DEV2_C40 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 500000,
                                FLASH_SECTOR_SIZE  =>                   # 8 x 8k = 64k -> 608.000 rDCs (4 x 16k -> 345.000 rDCs)
                                [
									8192,
									8192,
									8192,
									8192,
									8192,
									8192,
									8192,
									8192
                                ]
                            }        
                        },
						MCU_RB_IFX_UC1_DEV2_C40_HSM =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 250000,
                                FLASH_SECTOR_SIZE  =>                   # 8 x 8k = 64k -> 300.000 rDCs
                                [
									8192,
									8192,
									8192,
									8192,
									8192,
									8192,
									8192,
									8192
                                ]
                            }        
                        },    		
						MCU_RB_IFX_UC1_DEV2_C65 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 500000,
                                FLASH_SECTOR_SIZE  =>                   # 8 x 4k -> 567.000 rDCs / 4 x 8k -> 288.000 rDCs
                                [
									
                                    4096,
									4096,
									4096,
									4096,
									4096,
									4096,
									4096,
									4096
                                ]
                            }        
                        },      				
						MCU_RB_IFX_UC1_DEV3 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    65536,
                                    65536,
                                    65536,
                                    65536,
                                    65536,
                                    65536
                                ]
                            }        
                        },    
                        MCU_RB_IFX_UC1_DEV3_C40 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 500000,
                                FLASH_SECTOR_SIZE  => 					# 12 * 16k  = 192k -> 580.000 rDCs (6 x 32k -> 520.000 rDCs)                     
                                [
                                    16384,
                                    16384,
                                    16384,
                                    16384,
									16384,
                                    16384,
                                    16384,
                                    16384,
									16384,
                                    16384,
                                    16384,
                                    16384
                                ]
                            }        
                        },
						MCU_RB_IFX_UC1_DEV3_C65 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 500000,
                                FLASH_SECTOR_SIZE  =>                   # 8 * 16k -> 554.000 rDCs / 16 x 8k -> 671.000 rDCs
                                [
									
                                    16384,
									16384,
									16384,
									16384,
									16384,
									16384,
									16384,
									16384
                                ]
                            }        
                        },							
                        MCU_RB_IFX_UC1_DEV4 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>
                                [
                                    65536,
                                    65536,
                                    65536,
                                    65536,
                                    65536,
                                    65536,
                                    65536,
                                    65536,
                                    65536,
                                    65536,
                                    65536,
                                    65536
                                ]
                            }
                        },
						MCU_RB_IFX_UC1_DEV4_HSM =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>
                                [
#                                    16384,
#                                    16384,
#                                    16384,
#                                    16384,
                                    32768,
                                    32768
                                ]
                            }
                        },
                        MCU_RB_IFX_UC1_DEV4_C40 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 500000,
                                FLASH_SECTOR_SIZE  =>				# 10 * 32k = 320k -> 560.000 rDCs / 463.000 rDCs (20 x 16k -> 1.000.000 rDCs / 1.5M)
                                [
                                    32768,
                                    32768,
                                    32768,
                                    32768,
                                    32768,
									32768,
                                    32768,
                                    32768,
                                    32768,
                                    32768
                                ]
                            }
                        },						
						MCU_RB_IFX_UC1_DEV4_C65 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 500000,
                                FLASH_SECTOR_SIZE  =>                   # 8 x 32k -> 578.000 rDCs / 16 x 16k -> 682.000 rDCs
                                [
									
                                    32768,
									32768,
									32768,
									32768,
									32768,
									32768,
									32768,
									32768
                                ]
                            }        
                        },
						MCU_RB_IFX_UC1_DEV5 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>
                                [
                                    262144,
                                    262144,
                                    262144,
                                    262144,
                                    262144,
                                    262144,
                                    262144,
                                    262144,
                                    262144,
                                    262144,
                                    262144,
                                    262144
                                ]
                            }
                        },
						MCU_RB_IFX_UC1_DEV5_C40 =>					# 16 * 32k = 512k -> 682.000 rDCs
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 500000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    32768,
                                    32768,
                                    32768,
                                    32768,
                                    32768,
									32768,
                                    32768,
                                    32768,
                                    32768,
                                    32768,
									32768,
                                    32768,
                                    32768,
                                    32768,
                                    32768,
									32768
                                ]
                            }        
                        },
                        MCU_RB_IFX_UC1_DEV5_1 => # _1 ??
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>
                                [
                                    262144,
                                    262144,
                                    262144,
                                    262144,
                                    262144,
                                    262144
                                ]
                            }        
                        },
						MCU_RB_IFX_UC1_DEV5_C65 =>					# 16 * 32k = 512k -> 681.000 rDCs
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 500000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    32768,
                                    32768,
                                    32768,
                                    32768,
                                    32768,
									32768,
                                    32768,
                                    32768,
                                    32768,
                                    32768,
									32768,
                                    32768,
                                    32768,
                                    32768,
                                    32768,
									32768
                                ]
                            }        
                        },
						MCU_RB_IFX_UC1_DEVx_HSM =>					# 8 * 4k = 32k -> 115.000 rDCs
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 100000,
                                FLASH_SECTOR_SIZE  =>
                                [
                                    4096,
                                    4096,
									4096,
									4096,
									4096,
									4096,
									4096,
									4096
                                ]
                            }
                        },

                        # JDP
                        MCU_RB_JDP_UC1_DEV3 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 250000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    65536,
                                    65536,
                                    65536,
                                    65536
                                ]
                            }        
                        },
						
                        MCU_RB_JDP_UC1_DEV4 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 250000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    65536,
									65536,
									65536,
									65536,
									65536,
                                    65536,
                                    65536,
                                    65536
                                ]
                            }        
                        },

                        # TI
                        MCU_RB_TI_CARINA =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 100000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    16384,
                                    16384,
                                    16384,
                                    16384
                                ]
                            }        
                        },    
                        MCU_RB_TI_GLADIATOR =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 100000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    16384,
                                    16384,
                                    16384,
                                    16384
                                ]
                            }        
                        },    
                        MCU_RB_TI_CORONA =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 100000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    8192,
                                    8192
                                ]
                            }        
                        },

                        # CC CUBE
						# ST (only Backup solution for Renesas)
                        CC_CUBE_ST_D3V1 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 100000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    65535,
                                    65535,
                                    65535,
                                    65535
                                ]
                            }        
                        },
						CC_CUBE_ST_D4V1 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 100000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    65535,
                                    65535,
                                    65535,
                                    65535
                                ]
                            }        
                        },

						# REN
                        CC_CUBE_REL_D1V1 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    8016,						# 64 Byte eraseable, a total of 704 Byte erase counters per Bank (Host / HSM) --> 32.064 Bytes resulting total size
                                    8016,						# 64 Byte eraseable
                                    8016,						# 64 Byte eraseable
                                    8016						# 64 Byte eraseable
                                ]
                            }        
                        },    
                        CC_CUBE_REL_D2V1 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    16208,						# 64 Byte eraseable, a total of 704 Byte erase counters per Bank (Host / HSM) --> 64.832 Bytes resulting total size
                                    16208,						# 64 Byte eraseable
                                    16208,						# 64 Byte eraseable
                                    16208						# 64 Byte eraseable
                                ]
                            }        
                        },
						CC_CUBE_REL_D3V1 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    16208,						# 64 Byte eraseable, a total of 704 Byte erase counters per Bank (Host / HSM) --> 64.832 Bytes resulting total size
                                    16208,						# 64 Byte eraseable
                                    16208,						# 64 Byte eraseable
                                    16208						# 64 Byte eraseable
                                ]
                            }        
                        },
						CC_CUBE_REL_D3V1_HSM =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    8016,						# 64 Byte eraseable, a total of 704 Byte erase counters per Bank (Host / HSM) --> 32.064 Bytes resulting total size
                                    8016,						# 64 Byte eraseable
                                    8016,						# 64 Byte eraseable
                                    8016						# 64 Byte eraseable
                                ]
                            }        
                        },
						CC_CUBE_REL_D4V1 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    32592,						# 64 Byte eraseable, a total of 704 Byte erase counters per Bank (Host / HSM) --> 130.368 Bytes resulting total size
                                    32592,						# 64 Byte eraseable
                                    32592,						# 64 Byte eraseable
                                    32592						# 64 Byte eraseable
                                ]
                            }        
                        },
						CC_CUBE_REL_D4V1_HSM =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    8016,						# 64 Byte eraseable, a total of 704 Byte erase counters per Bank (Host / HSM) --> 32.064 Bytes resulting total size
                                    8016,						# 64 Byte eraseable
                                    8016,						# 64 Byte eraseable
                                    8016						# 64 Byte eraseable
                                ]
                            }        
                        },
                        CC_CUBE_REL_D5V1 =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    48976,						# 64 Byte eraseable, a total of 704 Byte erase counters per Bank (Host / HSM) --> 32.064 Bytes resulting size
                                    48976,						# 64 Byte eraseable
                                    48976,						# 64 Byte eraseable
                                    48976						# 64 Byte eraseable
                                ]
                            }        
                        },
						CC_CUBE_REL_D5V1_HSM =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    8016,						# 64 Byte eraseable, a total of 704 Byte erase counters per Bank (Host / HSM) --> 32.064 Bytes resulting total size
                                    8016,						# 64 Byte eraseable
                                    8016,						# 64 Byte eraseable
                                    8016						# 64 Byte eraseable
                                ]
                            }        
                        },

                        # REN alt
                        MCU_RB_V850R1X =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 125000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    8192,
                                    8192,
                                    8192,
                                    8192
                                ]
                            }        
                        },
                        MCU_RB_V850FX4_512K =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 5000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    16384,
                                    16384
                                ]
                            }        
                        },
                        MCU_RB_V850FX4_768K =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 5000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    16384,
                                    16384
                                ]
                            }        
                        },
                        MCU_RB_V850FX4_1M =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 5000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    16384,
                                    16384
                                ]
                            }        
                        },
                        MCU_RB_V850FX4_1_5M =>
                        {
                            FLASH_PROPERTIES =>
                            {
                                FLASH_ERASE_CYCLES => 5000,
                                FLASH_SECTOR_SIZE  =>                             
                                [
                                    32768,
                                    32768
                                ]
                            }        
                        }    
);


my %LstBlkCopyInSec;            # hash contains blockspecific information, e.g. Sector with the newest copy,  
                                # blockversion, sec-change trigger counter
 
# %SimCounter = {
#                   'DRIVING_CYCLE_COUNTER' => 106,     # number of simulated driving cycles
#                   'COUNT_WRITE_REQ' => 212,           # number of simulated write requests
#                   'SECTOR_CHANGE_COUNTER' => 81       # number of sector changes
#               };                        
my %SimCounter;
my $count_first_sc = 0;         # this counter is used to count first 10 sector changes, necessary for sector-state-report
 

# strings with globale report content
my $sector_state_report;        # global string containing changes in sector states, helpful for debugging
my $report_PrintSectorState;    # global string containing sector content for during first 10 sector changes (only relevant for script
                                # verification)
my $report_call_tree;           # report file containing call tree history only relevant if $debug = 1


# global switched, will be initialized / overwritten by script-parameter
my $full_sector_data_simulation = 0;    # generates a file with details about the first sector changes (needs lot of time)
my $driving_cycle_statistic_sw  = 0;    # shows statistic regarding driving cycles
my $SimCycles = 100;            # minimum number of sectorchanges before simulation could be stopped
my $MaxDrivingCycles = 120000;

#%driving_cycle_statistic = {
#          'REACHABLE_DRIVING_CYCLES' => '613095',      <= current calculated driving cycle value, will be updated 
#          'HISTORGRAMM' => {
#                             '616666' => 1,            <= shows how often exact the same driving cycle value was calculated 
#                             '612500' => 2,
#                             '611842' => 1,
#                             '613095' => 1,
#                             '616071' => 1,
#                             '615384' => 1,
#                             '625000' => 6,
#                             '613636' => 1,
#                             '609375' => 2,
#                             '611111' => 2,
#                             '610294' => 1,
#                             '607142' => 1,
#                             '614583' => 1
#                           },
#          'TIMELINE' => {
#                          '78' => 609375,              <= shows the calculated value after x driving cycöes- 
#                          '93' => 611842,
#                          '88' => 611111,
#                          '30' => 625000,
#                          '44' => 611111,
#                          '25' => 625000,
#                          '74' => 616666,
#                          '39' => 609375,
#                          '64' => 615384,
#                          '83' => 610294,
#                          '15' => 625000,
#                          '20' => 625000,
#                          '59' => 614583,
#                          '69' => 616071,
#                          '103' => 613095,
#                          '98' => 612500,
#                          '34' => 607142,
#                          '49' => 612500,
#                          '10' => 625000,
#                          '5' => 625000,
#                          '54' => 613636
#                        }
#        };
my %driving_cycle_statistic;


# *****************************************************************************************
# * Filenames of all files, generated by this script - maybe depending in script parameters
# *****************************************************************************************
# Name of main report with simulation input and result, will be generated always
#my $name_common_report       = "cubas_fee_driving_cycle_simulation.txt";
my $name_common_report = "";
# file contains sector usage but only if sector usage is activated by parameter /SECTOR_DETAILS
my $name_sector_content_report = 'cubas_fee_sim_sector_content_report.txt'; 
# file contains statistic about reachable sector-changes, if activated by parameter /STATISTIC
my $name_driving_cycle_statistic_report = 'cubas_fee_sim_driving_cycle_statistic.csv';            

# name of generated report file for debug purpose if $debug = 1
my $name_sector_state_report = "cubas_fee_sim_sector_state_report.txt"; # file contains overview about sector states
my $name_call_tree_report = "call_fee_sim_tree_report.txt";  # file contains overview about function calls
{
    # switches to control workflow of this script
    my $config_file = 'undef';         # name of configuration file with the blocklayout
    my $report_file = 'undef';         # name of configuration file from swb
    my $caller      = 'Fahrzyklenrechner.pl';   # each subfunction has the "caller" as first parameter. Could be
                                                # helpfull for debugging
    my $cpu_type = 'undef';
    
    my $startZeit = time();
    my $tmpFileName;
    
    ####################################################################################################################
    # Prüfen der Übergabeparameter
    ####################################################################################################################
    CheckParam($caller, \@ARGV, \$config_file, \$report_file, \$driving_cycle_statistic_sw, \$SimCycles, \$full_sector_data_simulation, \$MaxDrivingCycles);              
    if ($config_file ne 'undef') {
        print "\nUsed file for configuration data: $config_file\n";
        $tmpFileName = $config_file;
    }    
    if ($report_file ne 'undef') {
        print "\nUsed file for configuration data: $report_file\n";
        $tmpFileName = $report_file;
    }
    $tmpFileName =~ s/\.(.*)//;
    $name_common_report = $tmpFileName."_summary.txt";
    print show_bosch_symbol();
    
    
    ####################################################################################################################
    # Open and analyze configuration file
    ####################################################################################################################
	my %BlockData_hs;
	my %FlashProp_hs;
	OpenConfigFile($caller, $config_file, $report_file, \%BlockData_hs, \%FlashProp_hs, \$cpu_type, $MaxDrivingCycles);

    ####################################################################################################################
    # Generate Database which is used for the driving cycle simulation
    ####################################################################################################################	
	my %SimData_hs = GenerateSimulationData($caller, \%BlockData_hs, \%FlashProp_hs);

    ####################################################################################################################
    # Generate reports (flash and block) based on the generated Simulation data (configuration)
    ####################################################################################################################
	my $flash_report .= GenerateFlashReport($caller, \%SimData_hs);
	my $block_report .= GenerateBlockReport($caller, \%BlockData_hs, \%FlashProp_hs);
	
    ####################################################################################################################
    # The following function StartSimulation is the driving cycle simulation itself!
    ####################################################################################################################
    my %SimResult;
    print "Start the simulation, please wait ...\n";
	my $simulation_report .= StartSimulation($caller, \%SimData_hs, \%SimResult);

    ####################################################################################################################
    # Generate reports (simulation and block) based on the simulation itself
    ####################################################################################################################	
	my $block_statistic_report .= GenerateBlockStatistic($caller, \%LstBlkCopyInSec);	
    my $simulation_result_report .= GenerateSimulationResult($caller, \%SimResult);

    ####################################################################################################################
    # Write Report-Files
    ####################################################################################################################    
    GenerateReportFiles($caller, $flash_report, $block_report, $block_statistic_report, $simulation_result_report, $config_file);		
    print "\n
+-----------------------------------------------------------------------------------------    
| Driving Cycle simulation finished successfully. Detailed analysis can be found in file:
| $name_common_report
|
| Results:
| Number of simulated driving cycles  $SimCounter{DRIVING_CYCLE_COUNTER}
| Reachable driving cycles  $driving_cycle_statistic{REACHABLE_DRIVING_CYCLES}
| WriteRequest during simulation  $SimCounter{COUNT_WRITE_REQ}
| Sectorchanges during simulation  $SimCounter{SECTOR_CHANGE_COUNTER}
+-----------------------------------------------------------------------------------------\n\n";
    my $endeZeit = time();
    
    my $Zeitdifferenz = $endeZeit-$startZeit;
    my $min = sprintf "%d",($Zeitdifferenz/60);
    my $sek = $Zeitdifferenz - (60*$min);
    print "Simulationsdauer in Minuten:Sekunden = $min:$sek\n";
}


#########################################################################################################################
# S u b R o u t i n e s
#########################################################################################################################
sub StartSimulation
{
	my ($caller, $SimData_phs, $SimResult_phs)=@_;    

    $caller = "$caller=>StartSimulation";   
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)
    
	my $report = "Simulation result:\n";
	
	# initialize Flash Hash
	my $numSectors  = $$SimData_phs{FLASH}{NUM_SECTORS};	# number of sectors, used by fee
	my $PageSize    = $$SimData_phs{FLASH}{PAGE_SIZE};		# page size (phys. or virtual page size)
	#my $PhysSecSize = $$SimData_phs{FLASH}{PHYS_SEC_SIZE};	# physical sector size
	#my $LogSecSize  = $$SimData_phs{FLASH}{LOG_SEC_SIZE};	# logical sector size, could be used for emulation data
	my $SecHdr		= $$SimData_phs{FLASH}{SEC_HDR_SIZE};	# size of sector header	
	my $eraseCycles = $$SimData_phs{FLASH}{ERASE_CYCLES}; 	# erase cycles		
	my $numHdrPages = $SecHdr/$PageSize;
	my %flash;
	
	# FeeRdWrIdx = {
    #           'ACT_SECTOR' => 3,      <-- currently active sector
    #           'NEXT_PAGE' => 4636     <-- next free page in the active sector
    #        };
    my %FeeRdWrIdx; 
	
    $FeeRdWrIdx{ACT_SECTOR}       = 0;   # this sector is used to write data
    $FeeRdWrIdx{NEXT_PAGE}        = 0;   # this is the next page to write data
       
	my $endOfSimulation = 0;
	my @blocks_for_sc;
	while ($endOfSimulation == 0){
	    $SimCounter{DRIVING_CYCLE_COUNTER}++;  # a new driving cycles starts here!
        foreach my $BlkNum (sort keys %{$$SimData_phs{BLOCKS}}){
            if (!$endOfSimulation){
                @blocks_for_sc = Fee_WriteBlock($caller, $BlkNum, $SimData_phs, \%flash, \$endOfSimulation, $SimResult_phs, \%FeeRdWrIdx, "NORMAL");
            }
            # execute "sector change", if any block is inside @blocks_for_sc
            if (!$endOfSimulation){
                foreach my $sc_block_num (@blocks_for_sc){
                    Fee_WriteBlock($caller."(SW Schreibauftrag)", $sc_block_num, $SimData_phs, \%flash, \$endOfSimulation, $SimResult_phs,\%FeeRdWrIdx,"SECTORCHANGE");
                }
            }                
        }	
	}
         
	return $report;
}

#######################################################################################################################
# Name:     Fee_EraseSector
# Desc:     Function to erase a sector
# In:       $caller ...... added name(s) of all calling function to be able to print call-tree for debugging
#           $sector ...... number of the sector which should be erased
#           $SimData_phs . pointer to a hash with simulation data
#
# In/Out:   $flash_phs ... pointer to the flash hash
# Out:  -
####################################################################################################################### 
sub Fee_EraseSector
{
    my ($caller, $flash_phs, $sector, $SimData_phs) = @_;
    $caller = "$caller=>Fee_EraseSector";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)
    
    my $PageSize    = $$SimData_phs{FLASH}{PAGE_SIZE};      # page size (phys. or virtual page size)
    my $LogSecSize  = $$SimData_phs{FLASH}{LOG_SEC_SIZE};   # logical sector size, could be used for emulation data    
    my $SecHdr      = $$SimData_phs{FLASH}{SEC_HDR_SIZE};   # size of sector header
    my $numPages    = $LogSecSize/$PageSize;
    my $numHdrPages = $SecHdr/$PageSize;

    if (!exists ($$flash_phs{$sector}{ERASE_COUNT})){
        # first initialization of erase count
        $$flash_phs{$sector}{ERASE_COUNT} = 0;
    }else{
        # increment erase counter of sector which will be erased now!
        $$flash_phs{$sector}{ERASE_COUNT}++;
    }
   if ($full_sector_data_simulation){
        foreach (my $page = 0; $page<$numPages ; $page++){
            $$flash_phs{$sector}{'DATA'}{$page} = '';           
            if ($page <$numHdrPages){
                $$flash_phs{$sector}{'HEADER'}{$page} = '';
            }
            foreach (my $byte = 0; $byte<$PageSize ; $byte++){          
                $$flash_phs{$sector}{'DATA'}{$page} = '';    
                if ($page <$numHdrPages){
                    $$flash_phs{$sector}{'HEADER'}{$page} .= "00";
                }   
            }
        }     
    }       

    Fee_SetSectorState($caller, $flash_phs, $sector, "ERASED");    
}

#######################################################################################################################
# Name:     Fee_WriteBlock
# Desc:     Function to to write a block in simulated flash
# In:       $caller ................ added name(s) of all calling function to be able to print call-tree for debugging
#           $BlkNum ................ number of the block which should be written
#           $SimData_phs ........... pointer to a hash with simulation data
#           $FeeRdWrIdx_phs ........ hash to store active sector and next free page in this sector
#           $state ................. state to decide if the write happens during sector change or in normal mode
#                                    (NORMAL or SECTORCHANGE)
#
# In/Out:   $flash_phs ............. pointer to the flash hash   
#           $endOfSimulation_ps .... switch to finish simulation 
#           $SimResult_phs ......... hash to store result of the driving cycle simulation
# Out:      @blocks_to_handle_during_sc ... array with all blocks which have to be copied from the oldest into
#                                           the active sector
#######################################################################################################################
sub Fee_WriteBlock
{
    my ($caller, $BlkNum, $SimData_phs, $flash_phs, $endOfSimulation_ps, $SimResult_phs, $FeeRdWrIdx_phs, $state) = @_;
    $caller = "$caller=>Fee_WriteBlock";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)
           
    # make a copies of global variables
    my $sec  = $$FeeRdWrIdx_phs{ACT_SECTOR};         # this is the active sector
    my $page = $$FeeRdWrIdx_phs{NEXT_PAGE};          # this is the next free page in this sector
    my $maxPages = $$SimData_phs{FLASH}{LOG_SEC_SIZE}/$$SimData_phs{FLASH}{PAGE_SIZE};
    
    # make copies of blockdata and calculate internal used information like e.g. number of pages
    my $BlkHdrPages  = $$SimData_phs{BLOCKS}{$BlkNum}{BLK_HDR_PAGES};
    my $numDataPages = $$SimData_phs{BLOCKS}{$BlkNum}{NUM_PAGES}-$BlkHdrPages;
    my $secLvl       = $$SimData_phs{BLOCKS}{$BlkNum}{SEC_LVL};
    my $BlockName    = $$SimData_phs{BLOCKS}{$BlkNum}{NAME};
    my $WriteReq     = $$SimData_phs{BLOCKS}{$BlkNum}{WRITE_REQUESTS};

    # initialize Flash Hash
    my $PageSize       = $$SimData_phs{FLASH}{PAGE_SIZE};      # page size (phys. or virtual page size)
    my $SecHdr         = $$SimData_phs{FLASH}{SEC_HDR_SIZE};   # size of sector header 
    my $numSecHdrPages = $SecHdr/$PageSize;    
          
    for (my $sector = 0; $sector < $$SimData_phs{FLASH}{NUM_SECTORS} ; $sector++){
        if (!exists$$flash_phs{$sector}{STATE}){
            $$flash_phs{$sector}{STATE} = 'undef';
        }
    }              
    # check if there is an erase request for any sector --> erase this sector!
    for (my $sector = 0; $sector < $$SimData_phs{FLASH}{NUM_SECTORS} ; $sector++){
        if (($$flash_phs{$sector}{STATE} eq "ERASE_REQ") || ($$flash_phs{$sector}{STATE} eq "undef")){
            Fee_EraseSector($caller, $flash_phs, $sector, $SimData_phs);    
        }
    }
    
    # check if active sector is still in state "USED"   
    if ($$flash_phs{$sec}{STATE} eq "FULL"){
        # the sector which should now be used to store data is still FULL! --> Start Sector reorganization first!
        AbortWithError($caller, "Fee_WriteBlock: Sector $sec still FULL!");
    }
	elsif ($$flash_phs{$sec}{STATE} eq "ERASED"){
        # sector is prepared to be used --> set state
        Fee_SetSectorState($caller, $flash_phs, $sec, "USED");      
    }
	elsif ($$flash_phs{$sec}{STATE} eq "USED"){
        # sector is still in state USED, do nothing!
    }
	else{
        AbortWithError($caller, "Sector $sec is in a unknown state $$flash_phs{$sec}{STATE}\n");
    }

    if (($SimCounter{DRIVING_CYCLE_COUNTER} == 1) && ($WriteReq == 0)){
        # Firstinitialization if the block has normaly not WriteReq
        $WriteReq++;
    }

    if ($state eq "SECTORCHANGE"){
        # if currently a sector change is active, the block has to be written!
        if ($WriteReq == 0){
            $WriteReq = 1;       
        }
    }
    if ($WriteReq){
        if (!exists($LstBlkCopyInSec{$BlkNum}{VERSION})){
            # initialization of blockversioncounter while writing the block the fist time
            $LstBlkCopyInSec{$BlkNum}{VERSION}        = 0;
            $LstBlkCopyInSec{$BlkNum}{TRIG_SEC_CHNGE} = 0;
            $LstBlkCopyInSec{$BlkNum}{COPIED}         = 0;
        }
    }
        
    while ($WriteReq)     
    {    
        my $add_comment = 'WriteOrder';
        if ($state eq "SECTORCHANGE"){
            $LstBlkCopyInSec{$BlkNum}{COPIED}++;
            $add_comment = 'Copied during SectorChange';
        }
		else{
            $LstBlkCopyInSec{$BlkNum}{VERSION}++;            
            $SimCounter{COUNT_WRITE_REQ}++;
        }
        for (my $currLvl=1;$currLvl<=$secLvl;$currLvl++){    
            # (1) Check if the header will match in this sector
            if ($page+$BlkHdrPages < $maxPages){
                for (my $i=1;$i<=$BlkHdrPages;$i++){
                    # whole header could be stored in the sector                   
                    if ($full_sector_data_simulation){
                        $$flash_phs{$sec}{'DATA'}{$page} = "$BlockName (HdrPage $i/$BlkHdrPages), Copy: $currLvl/$secLvl, Version: $LstBlkCopyInSec{$BlkNum}{VERSION}, Fahrzyklus:$SimCounter{DRIVING_CYCLE_COUNTER}, ${add_comment}";    
                    }
                    $page++;
                }
            }
			else{
			#print "Page: $page\n";
			#print "BlkHdrPages: $BlkHdrPages\n";
			#print "maxPages: $maxPages\n";
                # block could not be stored in this sector, because sector is (nearly) full
                Fee_Switch2NextSector($caller, $flash_phs, $SimData_phs, $endOfSimulation_ps, \$sec, \$page);
                for (my $i=1;$i<=$BlkHdrPages;$i++){
                    # whole header could be stored in the sector                   
                    if ($full_sector_data_simulation){
                        $$flash_phs{$sec}{'DATA'}{$page} = "$BlockName (HdrPage $i/$BlkHdrPages), Copy: $currLvl/$secLvl, Version: $LstBlkCopyInSec{$BlkNum}{VERSION}, Fahrzyklus:$SimCounter{DRIVING_CYCLE_COUNTER}, ${add_comment}";    
                    }
                    $page++;
                }
            }
        
            # (2) Write data pages as long as there is free space in the sector
            for (my $i=1;$i<=$numDataPages;$i++){
                if ($page<$maxPages){
                    if ($full_sector_data_simulation){
                        $$flash_phs{$sec}{'DATA'}{$page} = "$BlockName (DataPage $i/$numDataPages)";    
                    }                                       
                }
				else{
                    Fee_Switch2NextSector($caller, $flash_phs, $SimData_phs, $endOfSimulation_ps, \$sec, \$page);

                    if ($full_sector_data_simulation){
                        $$flash_phs{$sec}{'DATA'}{$page} = "$BlockName (DataPage $i/$numDataPages)";    
                    }
                }
                $page++;
            }
        }
        $LstBlkCopyInSec{$BlkNum}{SECTOR} = $sec;
        $LstBlkCopyInSec{$BlkNum}{NAME}   = $BlockName;
        $WriteReq--;
    }
         
    # update global variables
    $$FeeRdWrIdx_phs{NEXT_PAGE}  = $page;
    $$FeeRdWrIdx_phs{ACT_SECTOR} = $sec;

    # check if end of simulation is reached (specified erase cycles reached)
    for (my $sector = 0; $sector < $$SimData_phs{FLASH}{NUM_SECTORS} ; $sector++){       
        if (($$flash_phs{$sector}{ERASE_COUNT} >= $$SimData_phs{FLASH}{ERASE_CYCLES}) || ($$endOfSimulation_ps == 1)){
            $$SimResult_phs{SECTOR}{ACT_SECTOR}     = $sec;
            $$SimResult_phs{SECTOR}{NEXT_PAGE}      = $page;
            $$SimResult_phs{SECTOR}{FIRST_SECTOR_OUT_OF_SPEC} = $sector;           
            $$SimResult_phs{WRITE_ORDER_COUNTER}    = $SimCounter{COUNT_WRITE_REQ};
            $$endOfSimulation_ps = 1;   
        }   
        
        if ($$endOfSimulation_ps){
            $$SimResult_phs{SECTORS}{$sector}{ERASE_COUNT}  = $$flash_phs{$sector}{ERASE_COUNT};
            $$SimResult_phs{SECTORS}{$sector}{ERASE_CYCLES} = $$SimData_phs{FLASH}{ERASE_CYCLES};
            $$SimResult_phs{SECTORS}{$sector}{STATE}        = $$flash_phs{$sector}{STATE};            
        }
    }    
    
    
    # check if a sector change is necessary. If a sector change is necessary, the sector change is done in function
    # Check_SektorReorganization.
    my @BLOCKS_TO_BE_COPIED = Check_SektorReorganization($caller, $flash_phs, $SimData_phs, $sec, $page); 
    if (scalar @BLOCKS_TO_BE_COPIED){
        # it might be wrong if a static block has triggered a sector change, but this could happen in case of sector-
        # change during sector change. In this case a block which is only reorganized will rise the sector change
        # threshold and trigger implizite a sector change!        
        $LstBlkCopyInSec{$BlkNum}{TRIG_SEC_CHNGE}++;
    }
    return (@BLOCKS_TO_BE_COPIED);   
}

#######################################################################################################################
# Name:     Check_SektorReorganization
# Desc:     Function to check if a sector change or reorganization is necessary. If there is less free space then then
#           required (compare free space with calculated treshold), all blocks which were stored only in the oldest 
#           sector will be written into an array. Writing of this blocks will happen with the SECTORCHANGE mode in
#           function Fee_WriteBlock.
# In:       $caller ................ added name(s) of all calling function to be able to print call-tree for debugging          
#           $SimData_phs ........... pointer to a hash with simulation data
#           $FeeRdWrIdx_phs ........ hash to store active sector and next free page in this sector
#           $state ................. state to decide if the write happens during sector change or in normal mode
#                                    (NORMAL or SECTORCHANGE)
#
# In/Out:   $flash_phs ............. pointer to the flash hash   
# Out:      @blocks_to_handle_during_sc ... array with all blocks which have to be copied from the oldest into
#                                           the active sector
#######################################################################################################################
sub Check_SektorReorganization
{
    my ($caller, $flash_phs, $SimData_phs, $used_sec, $aktpage)  = @_;
    $caller = "$caller=>Check_SektorReorganization";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)

    # This functions checks the available free space in the currently not used sectors. If the free
    # space is less then the calculated treshold, this function checks which block is only present in the oldest
    # sector. Because this sector will now be erased, these blocks have to be written now...
    my $numSectors = $$SimData_phs{FLASH}{NUM_SECTORS};
    my $sw_threshold = $$SimData_phs{SYSTEM}{SW_THRESHOLD};
    my $maxPages = $$SimData_phs{FLASH}{LOG_SEC_SIZE}/$$SimData_phs{FLASH}{PAGE_SIZE};
    my $freePages = 0;
    my @blocks_to_handle_during_sc;

    # calc free space in current sector
    my $smalestSCCounter = 'notInitialized';
    my $oldestSector = 0;
    
    # this loop will not go through all sectors, because free pages in current sector will be calculated by subtraktion before.
    for (my $sector=0; $sector<$numSectors; $sector++){
        # if the last sector is the active once, an overflow handling is necessary       
        if (($$flash_phs{$sector}{STATE} eq "ERASED") || ($$flash_phs{$sector}{STATE} eq "ERASE_REQ")){
            $freePages += $maxPages; 
        }elsif ($$flash_phs{$sector}{STATE} eq "USED"){
            $freePages += $maxPages-$aktpage;            
        }else{
            # sector is full an contains no free pages
        }
        
        # if this is the first sector which is checked, use this sector change counter as initialization value
        if ($smalestSCCounter =~ m/notInitialized/){
            $smalestSCCounter = $$flash_phs{$sector}{SECTOR_CHANGE_COUNTER};
        }
        if ($smalestSCCounter > $$flash_phs{$sector}{SECTOR_CHANGE_COUNTER}){
            $smalestSCCounter = $$flash_phs{$sector}{SECTOR_CHANGE_COUNTER};
            $oldestSector = $sector;
        }     
    }
 
    my $freeSpaceBytes = $freePages * $$SimData_phs{FLASH}{PAGE_SIZE};
    my @blocknames;
    if ($freeSpaceBytes <= $sw_threshold){
	    #print "Freie Pages: $freePages\n";
		#print "Freier Platz: $freeSpaceBytes\n";
		#print "Schwelle: $sw_threshold\n";
        if (!($SimCounter{SECTOR_CHANGE_COUNTER} % 10)){
#            print "SectorChange: $SimCounter{SECTOR_CHANGE_COUNTER}\n";    
    print ".";
        }
        
        #sector change seems to be necessary. Generate a list of blocks which will be present only in the oldest sector
        foreach my $blk (keys %LstBlkCopyInSec){
            if ($LstBlkCopyInSec{$blk}{SECTOR} == $oldestSector){
                # this block is only stored in the oldest sector --> block has to be copied!
                push @blocks_to_handle_during_sc, $blk;
                push @blocknames, $LstBlkCopyInSec{$blk}{NAME}; 
            }
        }
		
        # blocks which have to be copied from the oldest sector are now in the array and will be written later
        # --> start erasing the oldest sector in "background"!
        Fee_SetSectorState($caller, $flash_phs, $oldestSector, "ERASE_REQ");
    }
            
    return @blocks_to_handle_during_sc;       
}

#######################################################################################################################
# Name:     Fee_Switch2NextSector
# Desc:     Function switch to the next sector. Sector of old sector is set to FULL, state of next sector is set to USED.
# In:       $caller ...... added name(s) of all calling function to be able to print call-tree for debugging
#           $flash_phs ... pointer to the flash hash
#           $SimData_phs . pointer to a hash with simulation data
#           $endOfSimulation_ps .. pointer to a string which could be used to stop simulation of erase cycles are reached.
#           $sec_ps ...... pointer to variable which selects the active sector. This variable will be incremented or set
#                          to zero in case of an overflow.
#           $page_ps ..... pointer to a variable which points to the next free page. Will be set to 0 
# In/Out:   $flash_phs ... pointer to the flash hash
# Out:  -
#######################################################################################################################
sub Fee_Switch2NextSector
{
    my ($caller, $flash_phs, $SimData_phs, $endOfSimulation_ps, $sec_ps, $page_ps) = @_;
    $caller = "$caller=>Fee_Switch2NextSector";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)

    $$page_ps = 0;  # writing starts always on the first page of the logical section...
    my $numSectors  = $$SimData_phs{FLASH}{NUM_SECTORS};    # number of sectors, used by fee
    Fee_SetSectorState($caller, $flash_phs, $$sec_ps, "FULL");
    $$sec_ps++;
    if ($$sec_ps>=$numSectors){
        $$sec_ps = 0;
        
        # now all sectors have been used (and the same erase counter value)--> Calculate reachable driving cycles yet!
        my $possibleEraseCycles = $$SimData_phs{FLASH}{ERASE_CYCLES};
        my $currentEraseCycles  = $$flash_phs{$$sec_ps}{ERASE_COUNT};
        my $currentDrivingCycles = $SimCounter{DRIVING_CYCLE_COUNTER};
        my $reachableDrivingCycles = sprintf "%d",($possibleEraseCycles/$currentEraseCycles)*$currentDrivingCycles;
        $driving_cycle_statistic{HISTORGRAMM}{$reachableDrivingCycles}++;
#        print "possibleEraseCycles: $possibleEraseCycles, currentEraseCycles: $currentEraseCycles, currentDrivingCycles: $currentDrivingCycles ==> reachableDrivingCycles: $reachableDrivingCycles\n";        
        $driving_cycle_statistic{TIMELINE}{$currentDrivingCycles} = $reachableDrivingCycles;
        $driving_cycle_statistic{REACHABLE_DRIVING_CYCLES} = $reachableDrivingCycles;

        # check if abort condition for simulation is reached:
        # - Simulation wird abgebrochen wenn der Durchschnittswert der letzten 20 berechnetten Werte sich um weniger als 5% vom aktuell berechnetten Wert unterscheidet
        # - und mindestens 100 Fahrzyklen simuliert wurden
        my $averageValue = 0;
        my $count_com_val = 0;
#        print "\n\nUsed value for calculating average value:\n";
        my @elements = reverse sort numerisch keys %{$driving_cycle_statistic{TIMELINE}};
        for (my $i=0;($i<5 && $i<scalar(@elements));$i++){
            $averageValue += $driving_cycle_statistic{TIMELINE}{$elements[$i]};
            $count_com_val++;
#            print "$i\[$driving_cycle_statistic{TIMELINE}{$elements[$i]}\],";
        }        
            
        $averageValue = sprintf "%d", ($averageValue/$count_com_val);
#        print "\nAverageValue = $averageValue, reachableDrivingCycles: $reachableDrivingCycles, currentDrivingCycles: $currentDrivingCycles\n";
        if ((($averageValue * 1.05) > $reachableDrivingCycles) && (($averageValue * 0.95)<$reachableDrivingCycles)){
            if ($currentDrivingCycles > $SimCycles){
                $$endOfSimulation_ps = 1;
            }   
        }
        
        if ((($currentDrivingCycles > 20000)||($$endOfSimulation_ps)) && ($driving_cycle_statistic_sw)){
            # if the driving cycle statistic is activated (parameter /statistic), the file has to be generated
            GenerateDrivingCycleStatisticReport($caller, \%driving_cycle_statistic);

            # Because the statistic should be generated only once, the simulation is automatically finished now.
            $$endOfSimulation_ps = 1;
        }
    }

    if ($$flash_phs{$$sec_ps}{STATE} eq "FULL"){
       $$endOfSimulation_ps = 1;      
    }else{
        Fee_SetSectorState($caller, $flash_phs, $$sec_ps, "USED");
    } 
    
    Fee_PrintSectorState($caller, $flash_phs);
}

#######################################################################################################################
# Name: Fee_PrintSectorState
# Desc: Function to write sector usage of first sector change into the file cubas_fee_sim_sector_content_report.txt
# In:       $caller ...... added name(s) of all calling function to be able to print call-tree for debugging 
#           $flash_phs ... pointer to the flash hash
# In/Out:   -
# Out:      -
#######################################################################################################################
sub Fee_PrintSectorState
{
    my ($caller, $flash_phs) = @_;

    if ($count_first_sc < 10){   
# $flash_phs = {
#           '1' => {
#                   'ERASE_COUNT' => 0,
#                   'STATE' => 'USED',
#                   'HEADER' => {
#                                 '1' => 'Used marker (Sektor wird verwendet)',
#                                 '3' => '0000000000000000',
#                                 '0' => 'Erased marker (Sektor wurde geloescht)',
#                                 '2' => '0000000000000000'
#                               },
#                   'DATA' => {
#                               '6712' => '0000000000000000',
#                               '8563' => '0000000000000000',
#                               '8434' => '0000000000000000',
#                               '5006' => '0000000000000000',
#                               '10309' => '0000000000000000',
#                               '3509' => '0000000000000000',
#                               '10122' => '0000000000000000',
#                               '7652' => '0000000000000000',
#                                           :
#                                           :
#                                           :
        # loop over all sectors
        foreach my $sec (sort numerisch keys %{$flash_phs}){
            $report_PrintSectorState .= "Sector[$sec]:
EraseCounter: $$flash_phs{$sec}{ERASE_COUNT}
SectorState:  $$flash_phs{$sec}{STATE}\n\n";

            foreach my $hdr_page (sort numerisch keys %{$$flash_phs{$sec}{HEADER}}){
                $report_PrintSectorState .= "HeaderPage[$hdr_page]: $$flash_phs{$sec}{HEADER}{$hdr_page}\n"; 
            }
            foreach my $data_page (sort numerisch keys %{$$flash_phs{$sec}{'DATA'}}){                
                $report_PrintSectorState .= "DataPage[$data_page]: $$flash_phs{$sec}{'DATA'}{$data_page}\n";    
            }        
        }
        $count_first_sc++;          
    }else{
        if ($full_sector_data_simulation){
            open (SECTOR_CONTENT,">$name_sector_content_report")||AbortWithError($caller, "File $name_sector_content_report could not be found or opened, maybe the file is opened in a different programm!");
            print SECTOR_CONTENT $report_PrintSectorState;
            close (SECTOR_CONTENT);
            $report_PrintSectorState = ();
            $full_sector_data_simulation = 0;
            foreach my $sec (sort numerisch keys %{$flash_phs}){
                undef %{$$flash_phs{$sec}{'HEADER'}};
                undef %{$$flash_phs{$sec}{'DATA'}};
            }            
        } 
    }
}
#######################################################################################################################
# Name: Fee_SetSectorState
# Desc: Function sets the sector state in RAM and writes the correct marker into the selected sector. Additionl this 
#       function will generate an own report overview. Because the function is called very often, no other solution is
#       possible.
# In:       $caller ...... added name(s) of all calling function to be able to print call-tree for debugging 
#           $flash_phs ... pointer to the flash hash
#           $sector ...... sector were the state should be changed
#           $state ....... new state of the selected sector. Possible states are ERASED,USED,FULL,ERASE_REQ
# In/Out:   -
# Out:      -
#######################################################################################################################
sub Fee_SetSectorState
{
    my ($caller, $flash_phs, $sector, $state) = @_;
    $caller = "$caller=>Fee_SetSectorState";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)
    
    my $HdLine1 = "+-------------------+-------------+---------+---------+--+";
    my $HdLine2 = "| SectorChangeCount | SectorState |   old   |   new   |##|";
    my $HdLine3 = "|                   |  changed    |  state  |  state  |##|";
    if (!defined($sector_state_report)){
        # this is the first call of this function and $sector_state_report is still empty
        $sector_state_report = show_bosch_symbol();
        $sector_state_report .= "Report shows changes in the sector, together with global sector change counter.\n";      

        foreach my $sec (sort numerisch keys %{$flash_phs}){
            $HdLine1 .= "---------+";
            $HdLine2 .= "  Sector |";
            $HdLine3 .= sprintf"%9s|",$sec;
        }  
        $HdLine1 .= "\n";
        $HdLine2 .= "\n";
        $HdLine3 .= "\n"; 
        $sector_state_report .= $HdLine1.$HdLine2.$HdLine3.$HdLine1;
        
    }
    my $secChangeCounter = 0;
    if (exists($SimCounter{SECTOR_CHANGE_COUNTER})){
        $secChangeCounter = $SimCounter{SECTOR_CHANGE_COUNTER};
    }
     
    # Generate only report entry for script verification
    $sector_state_report .= sprintf "|%19s|%13s|%9s|%9s|##|",$secChangeCounter,$sector,$$flash_phs{$sector}{STATE},$state;
    
    # change state before sector overview, because we want to have the new values there
    $$flash_phs{$sector}{STATE} = $state;
    
    foreach my $sec (sort numerisch keys %{$flash_phs}){
        $sector_state_report .= sprintf "%9s|",$$flash_phs{$sec}{STATE};
    }
    
    $sector_state_report .= "\n";    
      
    # Setting erase state leads to increment of sector change counter
    if ($state eq "ERASED"){
        # sector was erased and can now be used --> increment global sector change counter!
        $SimCounter{SECTOR_CHANGE_COUNTER}++;
        $$flash_phs{$sector}{SECTOR_CHANGE_COUNTER} = $SimCounter{SECTOR_CHANGE_COUNTER};
    }
    
    # Write marker into the sector header --> only to see sectorheader also in Dumper output of flash sector
    Fee_WriteMarker($caller, $flash_phs, $sector, $state);      
}

#######################################################################################################################
# Name: Fee_WriteMarker
# Desc: Function to write a marker in the sector header
# In:       $caller ...... added name(s) of all calling function to be able to print call-tree for debugging
#           $flash_phs ... pointer to the flash hash
#           $sector ...... sector were the state should be changed
#           $state ....... new state of the selected sector. Possible states are ERASED,USED,FULL,ERASE_REQ
# In/Out:   -
# Out:      -
#######################################################################################################################
sub Fee_WriteMarker
{
    my ($caller, $flash_phs, $sector, $state) = @_;
    $caller = "$caller=>Fee_WriteMarker";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)

    my %marker_mapping = (
        'ERASED'    => "Erased marker (Sektor wurde geloescht)",
        'USED'      => "Used marker (Sektor wird verwendet)",
        'FULL'      => "Full marker (Sektor komplett voll)",
        'ERASE_REQ' => "Erase request (Sektor kann gelöscht werden)"
    );
    # search an empty entry in the sector header to store the required marker
    my $MarkerUpdated = 0;  
    if ($full_sector_data_simulation){    
        foreach my $HdrEntry (sort keys %{$$flash_phs{$sector}{HEADER}}){
            if (($$flash_phs{$sector}{HEADER}{$HdrEntry} =~m/0000/) && ($MarkerUpdated == 0)){
                $$flash_phs{$sector}{HEADER}{$HdrEntry} = $marker_mapping{$state};
                $MarkerUpdated++;
            }  
        }
    }
}

#######################################################################################################################
# Name: GenerateSimulationData
# Desc: Function to generate the simulation database, based on the raw block- and flash configuration
# In:       $caller .......... added name(s) of all calling function to be able to print call-tree for debugging
#           $BlockData_phs ... pointer to a hash, which contains the raw block data from the configuration report file.
#           $FlashProp_phs ... pointer to a hash, which contains the raw flash data from the configuration report file.
# In/Out:   -
# Out:      %LocSimData_hs Hash containing all for the simulation relevant data
# Example:
# 
# %LocSimData_hs = {
#          'BLOCKS' => {
#                        '0' => {
#                                 'ABS_SIZE' => 120,
#                                 'NAME' => 'Block3',
#                                 'BLK_HDR_PAGES' => '2',
#                                 'NUM_PAGES' => '15',
#                                 'SEC_LVL' => 2
#                               },
#                        '1' => {
#                                 'ABS_SIZE' => 128,
#                                 'NAME' => 'DynTst_Dia',
#                                 'BLK_HDR_PAGES' => '2',
#                                 'NUM_PAGES' => '16',
#                                 'SEC_LVL' => 1
#                               },
#                       },
#          'SYSTEM' => {
#                        'SW_THRESHOLD' => 1112
#                      },
#          'FLASH' => {
#                       'NUM_SECTORS' => 2,
#                       'SEC_HDR_SIZE' => 40,
#                       'ERASE_CYCLES' => '30000',
#                       'PHYS_SEC_SIZE' => 800,
#                       'PAGE_SIZE' => 8,
#                       'LOG_SEC_SIZE' => 760
#                     }
#        };
#
#######################################################################################################################
sub GenerateSimulationData
{
	my ($caller, $BlockData_phs, $FlashProp_phs)=@_;
	$caller = "$caller=>GenerateSimulationData";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)
    	
	my $LayoutSize = 0;
	my $MaxBlockSizeFlash = 0;
	my $max_sec_size = 0;
	my $PgeSize = $$FlashProp_phs{0}->{'USED_PAGE_SIZE_BYTE'};	# this is the physical page size or the configured virtual
																# page size
	my %LocSimData_hs;
	
	# take size of first sector also for the other sectors (theoretically sectors with different size are 
	# supported in SW but not in this simulation)	
	$max_sec_size = $$FlashProp_phs{0}->{'SEC_SIZE'};	
	
	# Store necessary flash properties for simulation
	$LocSimData_hs{FLASH}{NUM_SECTORS}   = scalar keys %$FlashProp_phs;				# number of sectors, used by fee
	$LocSimData_hs{FLASH}{PAGE_SIZE}     = $PgeSize;								# page size (phys. or virtual page size)
	$LocSimData_hs{FLASH}{PHYS_SEC_SIZE} = $$FlashProp_phs{0}->{'SEC_SIZE'};		# physical sector size
	$LocSimData_hs{FLASH}{SEC_HDR_SIZE}  = $PgeSize * 4;                            # sector header needs at least 4 pages						# size of sector header in byte
	$LocSimData_hs{FLASH}{ERASE_CYCLES}  = $$FlashProp_phs{0}{'ERASE_CYCLES'};
	
	# available space for fee (emulation data)
	$LocSimData_hs{FLASH}{LOG_SEC_SIZE}  = $LocSimData_hs{FLASH}{PHYS_SEC_SIZE}-$LocSimData_hs{FLASH}{SEC_HDR_SIZE}; 
	my $cntBlk = 0;
	foreach my $Blk (sort keys %{$BlockData_phs}){
		my $size    = $$BlockData_phs{$Blk}->{SIZE};		# block size without header
		my $BlkHdr  = $$BlockData_phs{$Blk}->{BLOCK_HDR};	# size of the block header (14byte)
		my $AbsSize = $size+$BlkHdr;
		# $AbsSize = (Size + BlkHdr)%PageSize;
		while ($AbsSize % $PgeSize){
			$AbsSize++;		# consider required alignment, given by page size
		} 
		$$BlockData_phs{$Blk}->{ABS_SIZE} = $AbsSize;		# absolute block size, considering alignment, given by pages	
		# $AbsSize = (Size + BlkHdr)%PageSize;
		my $SecLvl = $$BlockData_phs{$Blk}->{SEC_LEVEL};	# security level of this block (1 or 2)

		# absolute size of this block in flash (Blockheader + Data + Page-Alignment) * Security level
		my $TotalSize = $AbsSize * $SecLvl; 
		
		if ($TotalSize >= $MaxBlockSizeFlash){
			# Size of greatest block, necessary for calculation of sector change threshold
			$MaxBlockSizeFlash = $TotalSize;
		}
		
		# Store necessary block properties for simulation	
        my $numPages = sprintf "%d", ($AbsSize / $PgeSize);
        if (($AbsSize % $PgeSize)>0){
            $numPages++;
        }
        $cntBlk                                          = $$BlockData_phs{$Blk}->{'BLK_INDEX'};
        if (exists ($LocSimData_hs{BLOCKS}{$cntBlk}{NAME})){
            AbortWithError($caller, "Same <FEE_NVM_BLK_IDX> configured for these 2 blocks: $$BlockData_phs{$Blk}->{'SHORT_NAME'} and $LocSimData_hs{BLOCKS}{$cntBlk}{NAME}");
        }
		$LocSimData_hs{BLOCKS}{$cntBlk}{NAME} 	         = $$BlockData_phs{$Blk}->{'SHORT_NAME'};
		$LocSimData_hs{BLOCKS}{$cntBlk}{ABS_SIZE}        = $AbsSize;
		$LocSimData_hs{BLOCKS}{$cntBlk}{SEC_LVL}         = $SecLvl;
		$LocSimData_hs{BLOCKS}{$cntBlk}{NUM_PAGES}       = $numPages;
		$LocSimData_hs{BLOCKS}{$cntBlk}{WRITE_REQUESTS}  = $$BlockData_phs{$Blk}->{'WRITE_CYCL'};
		
		my $BlkHdrPage = sprintf "%d",($$BlockData_phs{$Blk}->{'BLOCK_HDR'}/$PgeSize);
		if ($$BlockData_phs{$Blk}->{'BLOCK_HDR'} % $PgeSize){
		    $BlkHdrPage++;
		}
		$LocSimData_hs{BLOCKS}{$cntBlk}{BLK_HDR_PAGES} = $BlkHdrPage;
		$LayoutSize += $TotalSize;
		$cntBlk++;
	}		

	# Store necessary system properties for simulation
    # Required free space to be able to clean one sector.
    # Two different use cases must be considered:
    # - The layout is greater than one sector:
    #   FEE_USED_GLOBAL_SEC_DECT_STATE = (SectorSizeOfGreatedSector + GreatestBlock) * 1,05 (5% for retries in case of defect pages)
    #
    # - The layout is smaller than one sector:
    #   FEE_USED_GLOBAL_SEC_DECT_STATE = LayoutSize * 1,05 (5% for retries in case of defect pages) */ 
    
    # /* Required free space to be able to clean one sector:
    # * Two different use cases must be considered:
 	# * - The layout is greater than the biggest sector:
 	# *   FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR = (SectorSizeOfGreatestSector + GreatestBlock) * 1,8
 	# *   FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = (SectorSizeOfGreatestSector + GreatestBlock) * 1,05 
 	# *    (5% for retries in case of defect pages, min. difference to HSR threshold: greatest block)
 	# * - The layout is smaller than one sector:
 	# *   FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR = LayoutSize * 1,8
 	# *   FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = LayoutSize * 1,05 (5% for retries in case of defect pages)
 	# *
 	# * Additionaly the possibility of unknown blocks has to be considered:
 	# * - "Partial afterburner" (FeeRbActSurvivalEval == TRUE) activated:
 	# *    FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR *= 1,2
 	# *    FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR *= 1,2
 	# * - "General afterburner" (FeeRbActUnknownBlockReorg == TRUE) activated:
 	# *    FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR = 1/3 * TotalFlashSize
 	# *    FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = 1/5 * TotalFlashSize
 	# */

#	my $FEE_REQUIRED_FREE_SPACE_BEFORE_SR = sprintf "%d",($LayoutSize * 1.05);   
	my $FEE_REQUIRED_FREE_SPACE_BEFORE_SR = sprintf "%d",($LayoutSize * 1.8);   
    if ($max_sec_size <= $LayoutSize){
#        $FEE_REQUIRED_FREE_SPACE_BEFORE_SR = sprintf "%d",(($max_sec_size +  $MaxBlockSizeFlash) * 1.05);
        $FEE_REQUIRED_FREE_SPACE_BEFORE_SR = sprintf "%d",(($max_sec_size +  $MaxBlockSizeFlash) * 1.8);
    }
    while ($FEE_REQUIRED_FREE_SPACE_BEFORE_SR % $PgeSize){
        $FEE_REQUIRED_FREE_SPACE_BEFORE_SR++;
    }	

	my $SecWechselSchwelle = $FEE_REQUIRED_FREE_SPACE_BEFORE_SR; 
	$LocSimData_hs{SYSTEM}{SW_THRESHOLD} = $FEE_REQUIRED_FREE_SPACE_BEFORE_SR;
	
	return (%LocSimData_hs);
}


#######################################################################################################################
# Name: GenerateBlockReport
# Desc: Function to generate an overview about the blocks, used for the simulation
# In:       $caller .......... added name(s) of all calling function to be able to print call-tree for debugging
#           $BlockData_phs ... pointer to a hash, which contains the raw block data from the configuration report file.
#           $FlashProp_phs ... pointer to a hash, which contains the raw flash data from the configuration report file.
# In/Out:   -
# Out:      $tmpRep .......... content for the report file on block layer
# Example:   
#
#        TotalSize = (Size + BlkHdr)%PageSize * SecLvl
# +-----------------------------------+--------+--------+--------+--------+--------+--------+
# | Blockname                         |  Size  |+ BlkHdr|%PgeSize|Abs.Size| SecLvl |Tot.Size|
# |                                   | [Byte] | [Byte] | [Byte] | [Byte] |        | [Byte] |
# +-----------------------------------+--------+--------+--------+--------+--------+--------+
# |                             Block3|     100|      14|       8|     120|       2|     240|
# |                         DynTst_Dia|     112|      14|       8|     128|       1|     128|
# |                          ETClbData|     112|      14|       8|     128|       2|     256|
# |                           EepEngDa|     112|      14|       8|     128|       2|     256|
# |                           EepVarDa|     112|      14|       8|     128|       2|     256|
# +-----------------------------------+--------+--------+--------+--------+--------+--------+
#                                                                                     = 1136
#######################################################################################################################
sub GenerateBlockReport
{
	my ($caller, $BlockData_phs, $FlashProp_phs)=@_;
	$caller = "$caller=>GenerateBlockReport";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)
    
	my $tmpRep = "\nOverview about configured blocks which are used as input for the driving cycle calculation.
	
	TotalSize = (Size + BlkHdr)%PageSize * SecLvl
+---------------------------------------------+--------+--------+--------+--------+--------+--------+--------+
| Blockname                                   | Write- | Size   |+ BlkHdr|%PgeSize|Abs.Size| SecLvl |Tot.Size|
|                                             |frequenz| [Byte] | [Byte] | [Byte] |        | [Byte] | [Byte] |     
+---------------------------------------------+--------+--------+--------+--------+--------+--------+--------+
";
    my $LayoutSize = 0;
    my $ComplSize = 0;
    my $ComplAbsSize = 0;
	foreach my $Blk (sort keys %{$BlockData_phs}){
		my $size      = $$BlockData_phs{$Blk}->{SIZE};
        $ComplSize += $size;
		my $BlkHdr    = $$BlockData_phs{$Blk}->{BLOCK_HDR};
		my $PgeSize   = $$FlashProp_phs{0}->{USED_PAGE_SIZE_BYTE};
		my $AbsSize   = $$BlockData_phs{$Blk}->{ABS_SIZE};	
        $ComplAbsSize += $AbsSize;
		my $SecLvl    = $$BlockData_phs{$Blk}->{SEC_LEVEL};
		my $WriteFreq = $$BlockData_phs{$Blk}->{WRITE_CYCL};
		$tmpRep .= sprintf"|%45s|%8s|%8s|%8s|%8s|%8s|%8s|%8s|\n", $$BlockData_phs{$Blk}->{SHORT_NAME}, $WriteFreq, $size, $BlkHdr, $PgeSize, $AbsSize, $SecLvl,($SecLvl*$AbsSize);
		$LayoutSize += $SecLvl*$AbsSize; 
	}

	$tmpRep .= "+---------------------------------------------+--------+--------+--------+--------+--------+--------+--------+\n";
    $tmpRep .= sprintf"|%45s|%8s|%8s|%8s|%8s|%8s|%8s|%8s|\n", "Total", "", $ComplSize, "", "", $ComplAbsSize, "", "";
	$tmpRep .= sprintf" %45s %8s %8s %8s %8s %8s %8s\n", "", "", "", "", "", "", "", "= $LayoutSize (=LayoutSize)";
    $tmpRep .= "(*) blockname was modified automatically, because already existing\n\n";
	return ($tmpRep)
}

#######################################################################################################################
# Name: GenerateFlashReport
# Desc: Function to generate an overview about the flash configuration, used for the simulation
# In:       $caller ........ added name(s) of all calling function to be able to print call-tree for debugging
#           $SimData_phs ... Pointer to a hash with the simulation data, generated by GenerateSimulationData
# In/Out:   -
# Out:      $tmpRep .......... content for the report file on block layer
# Example:   
#
# +-----------------------------------------------------------------------------------------+
# | Flash Report                                                                            |
# +-----------------------------------------------------------------------------------------+
# |    Number of Sectors: 2
# |             PageSize: 8 byte
# |      number of Pages: 95
# |         erase cycles: 30000
# | Physical sector size: 1 kByte
# |  Logical sector size: 800 Byte
# |    SectorHeader size: 40 Byte
# +-----------------------------------------------------------------------------------------+
#
#######################################################################################################################
sub GenerateFlashReport
{
	my ($caller, $SimData_phs)=@_;
    $caller = "$caller=>GenerateFlashReport";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)
        
	my $numSectors  = $$SimData_phs{FLASH}{NUM_SECTORS};	# number of sectors, used by fee
	my $PageSize    = $$SimData_phs{FLASH}{PAGE_SIZE};		# page size (phys. or virtual page size)
	my $PhysSecSize = $$SimData_phs{FLASH}{PHYS_SEC_SIZE};	# physical sector size
	my $LogSecSize  = $$SimData_phs{FLASH}{LOG_SEC_SIZE};	# logical sector size, could be used for emulation data
	my $SecHdr		= $$SimData_phs{FLASH}{SEC_HDR_SIZE};	# size of sector header	
	my $eraseCycles = $$SimData_phs{FLASH}{ERASE_CYCLES}; 	# erase cycles	
	 
	my $numPages 	= $LogSecSize/$PageSize;

	my $secSize_kB  	= sprintf "%4.1f",($PhysSecSize/1024);
	my $logsecSize_kB   = sprintf "%4.1f",($LogSecSize/1024);

    my $report_phy_sec_size = "${secSize_kB} kByte";
    if ($secSize_kB < 1){
        $report_phy_sec_size = "${PhysSecSize} Byte" ;
    }
    my $report_log_sec_size = "${logsecSize_kB} kByte";
    if ($logsecSize_kB < 1){
        $report_log_sec_size = "${LogSecSize} Byte" ;
    }    
	my $tmpRep = "\n
+-------------------------------------------------------------------------------------------+
| Flash Report (drivingcycle-simulation currently supports equal size for all sectors only) |
+-------------------------------------------------------------------------------------------+
| Number of Sectors:     $numSectors
| PageSize:	             $PageSize byte
| number of Pages:       $numPages
| erase cycles:          $eraseCycles
| Physical sector size:  $report_phy_sec_size
| Logical sector size:   $report_log_sec_size
| SectorHeader size:     $SecHdr Byte
+-----------------------------------------------------------------------------------------+\n\n";

	return ($tmpRep);
}
#
#######################################################################################################################
#  Name: GenerateSimulationResult
#  Desc: Function to generate an report with the whole simulation result
#  In:       $caller ................ added name(s) of all calling function to be able to print call-tree for debugging
#            $LstBlkCopyInSec_phs ... Pointer to a hash with the simulation result
#  In/Out:   -
#  Out:      $TmpReport ............. content for the report with simulation result
#  Example:   
# 
#             Sector based simulation result:
# First sector which is out of specification: 0
#         Active sector at end of simulation: 3
#            Next free page in active sector: 10940
#
# +---------+---------+---------+---------+
# |  Sector |  Sector |  Sector |  Sector |
# |       0 |       1 |       2 |       3 |
# +---------+---------+---------+---------+
# |   ERASED|     FULL|     FULL|     USED|
# +---------+---------+---------+---------+
# 
# #########################################################################################################################
# # R E A C H A B L E  D R I V I N G  C Y C L E S: >>> 59 <<<
# # Number of write orders: 118
# #########################################################################################################################
#######################################################################################################################
sub GenerateSimulationResult
{
    my ($caller, $LstBlkCopyInSec_phs) = @_; 
    $caller = "$caller=>GenerateSimulationResult";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)
        
    #$LstBlkCopyInSec_phs = {
    #          'SECTOR' => {
    #                        'FIRST_SECTOR_OUT_OF_SPEC' => 0,
    #                        'ACT_SECTOR' => 1,
    #                        'NEXT_PAGE' => 697
    #                      },
    #          'WRITE_ORDER_COUNTER' => 3507,
    #          'SECTORS' => {
    #                         '1' => {
    #                                  'ERASE_COUNT' => 29,
    #                                  'STATE' => 'USED',
    #                                  'ERASE_CYCLES' => 30
    #                                },
    #                         '0' => {
    #                                  'ERASE_COUNT' => 30,
    #                                  'STATE' => 'ERASED',
    #                                  'ERASE_CYCLES' => 30
    #                                },
    #                         '2' => {
    #                                  'ERASE_COUNT' => 29,
    #                                  'STATE' => 'ERASED',
    #                                  'ERASE_CYCLES' => 30
    #                                }
    #                       }
    #        };
    my $TmpReport;    
    my $HdLine1 = "+";
    my $HdLine2 = "|";
    my $HdLine3 = "|";
    # this is the first call of this function and $sector_state_report is still empty
    $TmpReport = "
            Sector based simulation result:
First sector which is out of specification: $$LstBlkCopyInSec_phs{SECTOR}{FIRST_SECTOR_OUT_OF_SPEC}
        Active sector at end of simulation: $$LstBlkCopyInSec_phs{SECTOR}{ACT_SECTOR}
           Next free page in active sector: $$LstBlkCopyInSec_phs{SECTOR}{NEXT_PAGE}\n\n";  

    foreach my $sec (sort numerisch keys %{$$LstBlkCopyInSec_phs{SECTORS}}){
        $HdLine1 .= "---------+";
        $HdLine2 .= "  Sector |";
        $HdLine3 .= sprintf"%8s |",$sec;
    }  
    $HdLine1 .= "\n";
    $HdLine2 .= "\n";
    $HdLine3 .= "\n"; 
    $TmpReport .= $HdLine1.$HdLine2.$HdLine3.$HdLine1;
    $TmpReport .= "|";
    foreach my $sec (sort numerisch keys %{$$LstBlkCopyInSec_phs{SECTORS}}){
        $TmpReport .= sprintf"%9s|",$$LstBlkCopyInSec_phs{SECTORS}{$sec}{STATE};
    }        
    $TmpReport .= "\n".$HdLine1;
       
    $TmpReport .= "\n
+-----------------------------------------------------------------------------------------    
| Driving Cycle simulation finished successfully. Detailed analysis can be found in file:
| $name_common_report
|
| Results:
| Number of simulated driving cycles  $SimCounter{DRIVING_CYCLE_COUNTER}
| Reachable driving cycles  $driving_cycle_statistic{REACHABLE_DRIVING_CYCLES}
| WriteRequest during simulation  $SimCounter{COUNT_WRITE_REQ}
| Sectorchanges during simulation  $SimCounter{SECTOR_CHANGE_COUNTER}
+-----------------------------------------------------------------------------------------\n\n";   
            
    return ($TmpReport);
}

#######################################################################################################################
# Name: GenerateBlockStatistic
# Desc: Function to generate a static which is block based
#  In:       $caller ................ added name(s) of all calling function to be able to print call-tree for debugging
#            $LstBlkCopyInSec_phs ... Pointer to a hash with the simulation result
#  In/Out:   -
#  Out:      $TmpReport ............. content for the report with simulation result
# Example:   
#
# Blockspecific statistic as result of the driving cycle simulation.
# Blockname ...... Name of the block from configuration file
# Version ........ Counter which is incremented each time a block is written. If the block is written in a sector change, 
#                  this counter is not incremented
# Trig.SecChange . Counter which is incremented each time this block has triggered a sector change
#   
# +-----------------------------------+---------+---------+---------+
# | Blockname                         | Version |Trig.Sec |Copied in|
# |                                   |         |Change   |SecChange|
# +-----------------------------------+---------+---------+---------+
# |                    Block_Dynamisch|       59|        5|        0|
# |                     Block_Statisch|        1|        0|       15|
# |               Block_SuperDynamisch|       58|       10|        0|
# +-----------------------------------+---------+---------+---------+
#                                                     = 15 (total number of sector changes)
#######################################################################################################################
sub GenerateBlockStatistic
{
    my ($caller, $LstBlkCopyInSec_phs) = @_;
    $caller = "$caller=>GenerateBlockStatistic"; 
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)
        
    #$LstBlkCopyInSec_phs = {
    #          '0' => {                                 <= Blocknumber                 
    #                   'NAME' => 'Block3',             <= Blockname
    #                   'SECTOR' => 1,                  <= Sektor in dem der Block als letztes gespeichert wurde
    #                   'VERSION' => 2733,              <= Blockversion analog zu Mx17 gibt an wie oft der Block gespeichert wurde
    #                   'TRIG_SEC_CHNGE' => 28          <= Gibt an wie viele Sektorwechsel dieser Block getriggert hat
    #                 },
    #          '1' => {
    #                   'NAME' => 'DynTst_Dia',
    #                   'SECTOR' => 1,
    #                   'VERSION' => 2733,
    #                   'TRIG_SEC_CHNGE' => 15
    #                 },
    #           :
    #           :
    #
    #        };
      
    my $TmpReport = "
Blockspecific statistic as result of the driving cycle simulation.
Blockname ...... Name of the block from configuration file
Version ........ Counter which is incremented each time a block is written. If the block is written in a sector change, 
                 this counter is not incremented
Trig.SecChange . Counter which is incremented each time this block has triggered a sector change. It could be possible that
                 a block which is never written will trigger a sectorchange. This special case happens if the situation 
                 sector change during sector change happens. In difference to a 2 bank emulation this is not critical and
                 depends only on the calculated sector change treshold.
+-----------------------------------+---------+---------+---------+
| Blockname                         | Version |Trig.Sec |Copied in|
|                                   |         |Change   |SecChange|
+-----------------------------------+---------+---------+---------+\n";
    my $numSecChnge = 0;  
    foreach my $Blk (sort numerisch keys %$LstBlkCopyInSec_phs){
        $TmpReport .= sprintf "|%35s|%9s|%9s|%9s|\n", $$LstBlkCopyInSec_phs{$Blk}{NAME} ,
                                                   $$LstBlkCopyInSec_phs{$Blk}{VERSION},
                                                   $$LstBlkCopyInSec_phs{$Blk}{TRIG_SEC_CHNGE},
                                                   $$LstBlkCopyInSec_phs{$Blk}{COPIED};
        $numSecChnge += $$LstBlkCopyInSec_phs{$Blk}{TRIG_SEC_CHNGE};
    }  
    $TmpReport .= "+-----------------------------------+---------+---------+---------+\n";
    $TmpReport .= sprintf " %35s %9s %9s %-9s\n","","","= $numSecChnge","(total number of sector changes)";   
    return ($TmpReport);
}
######################################################################################################################
# Name:     GenerateDrivingCycleStatisticReport
# Desc:     Function to generate an overview about the simulation and calculated results into a .csv file for import
#           e.g. in Excel
# In:       $caller ...... added name(s) of all calling function to be able to print call-tree for debugging
#           $driving_cycle_statistic_phs ... pointer to the driving cycle statistic
# In/Out:   -
# Out:  -
#######################################################################################################################
sub GenerateDrivingCycleStatisticReport
{
	my ($caller, $driving_cycle_statistic_phs) = @_;
    $caller = "$caller=>GenerateDrivingCycleStatisticReprt";
    
    #$Data::Dumper::Sortkeys  = sub { [sort {$a <=> $b} keys %{$_[0]}] };   

    my $HistStatistic = "\n\nOverview how often the same driving cycle result was calculated by simulation script\n\n";
    $HistStatistic .= "Calculated Driving Cycles;;Occurence of this result\n";
    foreach my $sc_cnt (sort numerisch keys %{$driving_cycle_statistic{HISTORGRAMM}}){
        $HistStatistic .= "$sc_cnt;=;$driving_cycle_statistic{HISTORGRAMM}{$sc_cnt};\n";   
    }
    
    my $timSyncStat = "\n\nOverview (timesynchronous) about calculated driving cycle forcast\n\n";
    $timSyncStat .= "SectorChange-Coutner;;Calculated Driving Cycles\n";
    foreach my $dc_cnt (sort numerisch keys %{$driving_cycle_statistic{TIMELINE}}){
        $timSyncStat .= "$dc_cnt;=;$driving_cycle_statistic{TIMELINE}{$dc_cnt};\n";   
    }
    

    my $report = "Simulation result:
Number of simulated driving cycles; $SimCounter{DRIVING_CYCLE_COUNTER}
Reachable driving cycles; $driving_cycle_statistic{REACHABLE_DRIVING_CYCLES}
WriteRequest during simulation; $SimCounter{COUNT_WRITE_REQ}
Sectorchanges during simulation; $SimCounter{SECTOR_CHANGE_COUNTER}\n";
    
    open (STATISTIC_CONTENT,">$name_driving_cycle_statistic_report")||AbortWithError($caller, "File $name_driving_cycle_statistic_report could not be found or opened, maybe the file is opened in a different programm!");
    print STATISTIC_CONTENT $report;
    print STATISTIC_CONTENT $HistStatistic;
    print STATISTIC_CONTENT $timSyncStat;           
    close (STATISTIC_CONTENT);
}
#######################################################################################################################
#  Name: GenerateReportFiles
#  Desc: Function to write the both possible report files ($name_sector_state_report and $name_common_report)) 
#  In:       $caller ..................... added name(s) of all calling function to be able to print call-tree for debugging
#            $flash_report ............... string with prepared report file content
#            $block_report ............... string with prepared report file content
#            $block_statistic_report ..... string with prepared report file content
#            $simulation_result_report ... string with prepared report file content
#            $config_file ................ name of file with configuration (normaly fee_report.txt)
#  In/Out:   -
#  Out:      None
#######################################################################################################################       
sub GenerateReportFiles
{
    my ($caller, $flash_report, $block_report, $block_statistic_report, $simulation_result_report, $config_file) = @_;
    $caller = "$caller=>GenerateReportFiles";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)    

    if ($debug){
        open (STATE,">$name_sector_state_report")||AbortWithError($caller, "File $name_sector_state_report could not be found or opened, maybe the file is opened in a different programm!");
        print STATE $sector_state_report;
        close (STATE);        
    }    

    open (COMMON,">$name_common_report")||AbortWithError($caller, "File $name_common_report could not be found or opened, maybe the file is opened in a different programm!");
    print COMMON show_bosch_symbol();
    print COMMON "Configuration overview which is used for driving cycle simulation (configurationfile, used for simulation: $config_file)\n";
    print COMMON $flash_report;
    print COMMON $block_report;
    print COMMON '
                                                          |\/|
                                                          |  |
                                                          |  |
                                                          |  |
                                                          |  |
                                 Driving Cycle Simulation |  |
                                                      ____|  |____
                                                      \          /
                                                       \        /
                                                        \      /
                                                         \    /
                                                          \  /
                                                           \/
';
    print COMMON $block_statistic_report;        
    print COMMON $simulation_result_report;
    close (COMMON);
    
    # for debug purpose a call-tree-report file could be generated
    if ($debug){
        $report_call_tree = show_bosch_symbol() . $report_call_tree;
        open (CALL_TREE,">$name_call_tree_report")||AbortWithError($caller, "File $name_call_tree_report could not be found or opened, maybe the file is opened in a different programm!");
        print CALL_TREE $report_call_tree;
        close (CALL_TREE);        
    }         
}

#######################################################################################################################
# Name: OpenConfigFile
# Desc: Function to read configuration file and generate internal hashes with block- and flash configuration data.
# In:       $caller ........ added name(s) of all calling function to be able to print call-tree for debugging
# In:       $config_file ... Name of the configuration file.
# In/Out:   -
# Out:      $BlockData_phs .. pointer to a hash which is used to store block configuration data      
#           $FlashProp_phs .. pointer to a hash which is used to store flash configuration data
#
#######################################################################################################################
sub OpenConfigFile
{
	my ($caller, $config_file, $report_file, $BlockData_phs, $FlashProp_phs, $cpu_type, $maxDrvCycles_s)=@_;
	$caller = "$caller=>OpenConfigFile";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)
    
	# Objekt erstellen
    my $xml = new XML::Simple();

	# XML-Datei
	my $data;
   	my $blkCnt_s = 1;
	my $cntNvmBlks = 0;
    my %foundBlks;

    # Get the cpu type 
    if ($config_file ne 'undef') {
	    $data = $xml->XMLin("$config_file");
        $$cpu_type = $data->{FEE_GENERAL}->{FEE_CPU_TYPE};
    }
    if ($report_file ne 'undef') {
	    $data = $xml->XMLin("$report_file");
        $$cpu_type = $data->{FEE_GENERAL}->{FEE_RB_MACHINE_TYPE};
    }

	print "\nCPU Type used for simulation: $$cpu_type\n";
        
    ####################################################################################################################
    # Check cpu type
    ####################################################################################################################
    CheckCpuType($caller, $$cpu_type);

    if ($config_file ne 'undef') {
        # evaluate <FEE_BLOCKDESCRIPTOR>
        foreach my $block (@{$data->{FEE_BLOCKDESCRIPTOR}->{FEE_BLOCK_PROP}}){
            my $blockname = $block->{'FEE_BLOCK_SHORT_NAME'};
            # Dont overwrite existing blocks
			if (exists($$BlockData_phs{$blockname}{'SHORT_NAME'})) {
			    $blockname = $blockname."_".$blkCnt_s."(*)";
				$blkCnt_s++;
			}
            $$BlockData_phs{$blockname}{'BLK_INDEX'} = $block->{'FEE_NVM_BLK_IDX'};
            $$BlockData_phs{$blockname}{'SHORT_NAME'} = $blockname;
            $$BlockData_phs{$blockname}{'SEC_LEVEL'}  = $block->{'FEE_SEC_LEVEL'};		
            $$BlockData_phs{$blockname}{'SIZE'}       = $block->{'FEE_BLOCK_SIZE'};
            if (($$cpu_type eq 'MCU_RB_TI_CARINA')     || ($$cpu_type eq 'MCU_RB_TI_GLADIATOR')  || ($$cpu_type eq 'MCU_RB_TI_CORONA')     ||
			    ($$cpu_type eq 'CC_CUBE_REL_D1V1')     || ($$cpu_type eq 'CC_CUBE_REL_D2V1')     || ($$cpu_type eq 'CC_CUBE_REL_D3V1')     ||
				($$cpu_type eq 'CC_CUBE_REL_D4V1')     || ($$cpu_type eq 'CC_CUBE_REL_D5V1')     || ($$cpu_type eq 'CC_CUBE_REL_D3V1_HSM') ||
				($$cpu_type eq 'CC_CUBE_REL_D4V1_HSM') || ($$cpu_type eq 'CC_CUBE_REL_D5V1_HSM') ||
				($$cpu_type eq 'CC_CUBE_ST_D3V1')      || ($$cpu_type eq 'CC_CUBE_ST_D4V1')) {
                # For CC-AS the number of write cycles has a different definition as DGS, number of cycles means in the complete lifetime of the ecu and not for one driving cycle
                # So this value is divided and rounded with the max driving cycles for the car.
                $$BlockData_phs{$blockname}{'WRITE_CYCL'} = sprintf("%i", ($block->{'FEE_NUMBER_OF_WRITE_CYCLES'}/$maxDrvCycles_s) + 0.5);
                # For range 0 .. 1000 -> assume static block (write cycle 0), for range 1000 ... $maxDrvCycles_s -> assume dynamic block (writy cycle 1)
                if (($block->{'FEE_NUMBER_OF_WRITE_CYCLES'} > 1000) && ($block->{'FEE_NUMBER_OF_WRITE_CYCLES'} < $maxDrvCycles_s)) {
                    $$BlockData_phs{$blockname}{'WRITE_CYCL'} = 1;
                }    
            }
            else {           
                $$BlockData_phs{$blockname}{'WRITE_CYCL'} = $block->{'FEE_NUMBER_OF_WRITE_CYCLES'};
            }    
            $$BlockData_phs{$blockname}{'BLOCK_HDR'}  = $data->{FEE_PUBLISHED_INFORMATION}->{FEE_BLOCK_OVERHEAD};
        }
    }
    if ($report_file ne 'undef') {
        # evaluate <FEE_BLOCKDESCRIPTOR>
        foreach my $block (@{$data->{FEE_BLOCKDESCRIPTOR}->{FEE_BLOCK_PROP}}){
            my $blockname = $block->{'FEE_BLOCK_SHORT_NAME'};
            
            $$BlockData_phs{$blockname}{'BLK_INDEX'} = hex($block->{'FEE_RB_PERSISTENT_ID'});
            $$BlockData_phs{$blockname}{'SHORT_NAME'} = $block->{'FEE_BLOCK_SHORT_NAME'};
            $$BlockData_phs{$blockname}{'SEC_LEVEL'}  = $block->{'FEE_RB_SEC_LEVEL'};		
            $$BlockData_phs{$blockname}{'SIZE'}       = $block->{'FEE_BLOCK_SIZE'};
            if (($$cpu_type eq 'MCU_RB_TI_CARINA')     || ($$cpu_type eq 'MCU_RB_TI_GLADIATOR')  || ($$cpu_type eq 'MCU_RB_TI_CORONA')      ||
			    ($$cpu_type eq 'CC_CUBE_REL_D1V1')     || ($$cpu_type eq 'CC_CUBE_REL_D2V1')     || ($$cpu_type eq 'CC_CUBE_REL_D3V1')      ||
				($$cpu_type eq 'CC_CUBE_REL_D4V1')     || ($$cpu_type eq 'CC_CUBE_REL_D5V1')     ||  ($$cpu_type eq 'CC_CUBE_REL_D3V1_HSM') ||
				($$cpu_type eq 'CC_CUBE_REL_D4V1_HSM') || ($$cpu_type eq 'CC_CUBE_REL_D5V1_HSM') ||
				($$cpu_type eq 'CC_CUBE_ST_D3V1')      || ($$cpu_type eq 'CC_CUBE_ST_D4V1')) 
			{
                # For CC-AS the number of write cycles has a different definition as DGS, number of cycles means in the complete lifetime of the ecu and not for one driving cycle
                # So this value is divided and rounded with the max driving cycles for the car.
                $$BlockData_phs{$blockname}{'WRITE_CYCL'} = sprintf("%i", ($block->{'FEE_NUMBER_OF_WRITE_CYCLES'}/$maxDrvCycles_s) + 0.5);
                # For range 0 .. 1000 -> assume static block (write cycle 0), for range 1000 ... $maxDrvCycles_s -> assume dynamic block (writy cycle 1)
                if (($block->{'FEE_NUMBER_OF_WRITE_CYCLES'} > 1000) && ($block->{'FEE_NUMBER_OF_WRITE_CYCLES'} < $maxDrvCycles_s)) {
                    $$BlockData_phs{$blockname}{'WRITE_CYCL'} = 1;
                }    
            }
            else {           
                $$BlockData_phs{$blockname}{'WRITE_CYCL'} = $block->{'FEE_NUMBER_OF_WRITE_CYCLES'};
            }    
            $$BlockData_phs{$blockname}{'BLOCK_HDR'}  = $data->{FEE_PUBLISHED_INFORMATION}->{FEE_BLOCK_OVERHEAD};
        }
    }
    
    # evaluate <FEE_FLASH_PROP>
    if ($config_file ne 'undef') {
        my $cntSec = 0;
        foreach my $sec (@{$CPU_SupportedTypes{$$cpu_type}{FLASH_PROPERTIES}{FLASH_SECTOR_SIZE}}) {
            $$FlashProp_phs{$cntSec}{'ERASE_CYCLES'}  		   = $CPU_SupportedTypes{$$cpu_type}{FLASH_PROPERTIES}->{FLASH_ERASE_CYCLES};	
            $$FlashProp_phs{$cntSec}{'USED_PAGE_SIZE_BYTE'}    = $data->{FEE_GENERAL}->{FEE_VIRTUAL_PAGE_SIZE};
            $$FlashProp_phs{$cntSec}{'SEC_SIZE'}    		   = $sec;
            $cntSec++;
        }
    }   
    if ($report_file ne 'undef') {
        my $cntSec = 0;
        foreach my $sec (@{$data->{FEE_FLASH_PROP}->{FEE_FLASH_SECTOR}}){
		    $$FlashProp_phs{$cntSec}{'ERASE_CYCLES'}  		   = $sec->{'ERASE_CYCLES'};	
		    $$FlashProp_phs{$cntSec}{'USED_PAGE_SIZE_BYTE'}    = $data->{FEE_GENERAL}->{FEE_VIRTUAL_PAGE_SIZE};
		    $$FlashProp_phs{$cntSec}{'SEC_SIZE'}    		   = $sec->{'PAGE_SIZE_BYTE'} * $sec->{'NUM_PAGES'};
		    $cntSec++;
	    }
    }
    #my $cntSec = 0;
#	foreach my $sec (@{$data->{FEE_FLASH_PROP}->{FEE_FLASH_SECTOR}}){
#		$$FlashProp_phs{$cntSec}{'ERASE_CYCLES'}  		   = $sec->{'ERASE_CYCLES'};	
#		$$FlashProp_phs{$cntSec}{'USED_PAGE_SIZE_BYTE'}    = $data->{FEE_GENERAL}->{FEE_VIRTUAL_PAGE_SIZE};
#		$$FlashProp_phs{$cntSec}{'SEC_SIZE'}    		   = $sec->{'SEC_SIZE_BYTE'};
#		$cntSec++;
#	}

}

#######################################################################################################################
# Name: CheckParam
# Desc: Function to check and evaluate given script parameter
# In:       $caller .......... added name(s) of all calling function to be able to print call-tree for debugging
#           $ARGV_ptr ........ pointer to all given parameter
# In/Out:   $config_file_ptr . pointer to the name of the report-file which is used as input for the simulation
#           $report_file_ptr . pointer to the name of the report-file from swb
#           $statistic_ptr ... switch to enable driving cycle statistic (relevant for more detailed analysis)
#           $cycles_ptr ...... minimum number of driving cycles for the simulation
#           $sec_detail_ptr .. switch to enable sectpr detaoös (relevant for more detailed analysis)
#           $help_ptr ........ switch to enable show readme.txt on the screen
# Out:      None      
#######################################################################################################################
sub CheckParam
{
    my ($caller, $ARGV_ptr, $config_file_ptr, $report_file_ptr, $statistic_ptr, $cycles_ptr, $sec_detail_ptr, $maxDrvCycles_s)=@_;
    $caller = "$caller=>CheckParam";
    GenCallTreeReport($caller);         # Update CallTree-Report, if CallTree-Report is enabled ($debug = 1)
    
    print "\nChecking input parameter...\n";
    my $cnt = 0;
    foreach my $param (@$ARGV_ptr){
        print "parameter[$cnt] $param\n";
        if ($param =~ m/\/CONFIG=(.*)/i){
            # this is a mandatory parameter and has to be given bei the user
            $$config_file_ptr = $1;
        }elsif ($param =~ m/\/REPORT=(.*)/i){
            # this is an mandatory parameter for the report file of swb
            $$report_file_ptr = $1;
        }elsif ($param =~ m/\/STATISTIC/i){
            # this is an optional parameter for more detailed analysis --> as result a CSV File will be generated 
            # which could be imported into e.g. Excel
            $$statistic_ptr = 1; 
        }elsif ($param =~ m/\/CYCLES=(.*)/i){
            # this is an optional parameter for more detailed analysis --> as result a CSV File will be generated 
            # which could be imported into e.g. Excel        
            $$cycles_ptr = $1;
        }elsif ($param =~ m/\/SECTOR_DETAILS/i){
            # this is an optional parameter for more detailed analysis --> as result a CSV File will be generated 
            # which could be imported into e.g. Excel
            $$sec_detail_ptr = 1;
        }elsif ($param =~ m/\/MAX_DRVCYCLES=(.*)/i){
            # this is an optional parameter to specify the maximum numbers of driving cycles 
            $$maxDrvCycles_s = $1;
        }elsif ($param =~ m/\/HELP/i){
            # this is an optional parameter for more detailed analysis --> as result a CSV File will be generated 
            # which could be imported into e.g. Excel
            ShowHelpTxt($caller);          
        }else{
            AbortWithError($caller, "unknown Parameter[$cnt]:\"$param\"");
        }    
        $cnt++;   
    }
    
    # check if required parameters were not part of the parameterlist
    if (($$config_file_ptr eq 'undef') && ($$report_file_ptr eq 'undef')){
        AbortWithError($caller, "Parameter: /CONFIG=.... or /REPORT=.... is missing.");   
    }
}


#######################################################################################################################
# Name: CheckCpuType
# Desc: Checking cpu type
# In:       $caller .......... added name(s) of all calling function to be able to print call-tree for debugging
# In/Out:   None
# Out:      None      
#######################################################################################################################
sub CheckCpuType {
    my ($caller, $cpu_type)=@_;

    if (!exists($CPU_SupportedTypes{$cpu_type})) {
        AbortWithError($caller, "Cpu type $cpu_type is not supported.");   
    }
}

#######################################################################################################################
# Name: ShowHelpTxt
# Desc: Function to show readme.txt on the screen
# In:       $caller .......... added name(s) of all calling function to be able to print call-tree for debugging
# In/Out:   None
# Out:      None      
#######################################################################################################################
sub ShowHelpTxt
{
    my ($caller) = @_;
    $caller = "$caller=>ShowHelpTxt"; 
    my @HELP_FILE;
    my $InputFile = "readme.txt"; 
    open (HELP,"<$InputFile")||AbortWithError($caller, "File $InputFile could not be found or opened, maybe the file is opened in a different programm!");
    @HELP_FILE = <HELP>;
    close (HELP);
    print "\n @HELP_FILE \n";
    exit();
}
# +------------------------------------------------------------------------------------------------+
# | s h o w _ b o s c h _ s y m b o l                                                              |
# |                                                                                                |
# | Diese Funktion gibt das Bosch-Logo mit der aktuellen Scriptversion zurück.                     |
# |                                                                                                |
# | Rückgabewert:                                                                                  |
# | $result ................... Bosch-Logo                                                         |
# |                                                                                                |
# +------------------------------------------------------------------------------------------------+
sub show_bosch_symbol
{
    my $result = "

                    +-------------------------------------------------------+
                    |                                                       |
                    |    **     **                             **     **    |
                    |   * *     * *      Cubas - Mem-Tool     * *     * *   |
                    |  *  *******  *    Estimate number of   *  *******  *  |
                    |  *  *     *  *        reachable        *  *     *  *  |
                    |  *  *******  *     driving cycles      *  *******  *  |
                    |   * *     * *                           * *     * *   |
                    |    **     **                             **     **    |
                    |                                                       |
                    +-------------------------------------------------------+
                    | version $SCRIPT_VERSION              by CDG-SMT/ESA - M.Besemer |
                    +-------------------------------------------------------+

";
    return $result;
}

#    $Data::Dumper::Sortkeys  = sub { [sort {$a <=> $b} keys %{$_[0]}] };
#    print Dumper(\%flash);
#    print Dumper (\%LstBlkCopyInSec);
sub numerisch {$a <=> $b};

sub GenCallTreeReport
{
    my ($CallTree) = @_;
    if ($debug){
        $report_call_tree .= "${CallTree}\n";   
    }
}
# +------------------------------------------------------------------------------------------------+
# | A b o r t W i t h E r r o r                                                                    |
# |                                                                                                |
# | Diese Funktion wird immer dann aufgerufen, wenn die Anzahl der Übergabeparameter nicht stimmt, |
# | Alle bisherigen Ergebnisse werden im Report-File abgespeichert und anschließend das Script     |
# | abgebrochen.                                                                                   |
# +------------------------------------------------------------------------------------------------+
sub AbortWithError
{
    my ($caller, $ErrorMessage) = @_;

    print '
Error, something goes wrong. 

Calltree:'."$caller\n".
">>> ${ErrorMessage} <<<"
.'

Simple example how to call this script:
fahrzyklenrechner.pl /CONFIG=fee_report.txt [/statistic]

Available Parameters:
---------------------
/CONFIG=filename.txt .... filename of configuration file which contains information to the write frequency of the blocks
/REPORT=filename.txt .... filename of report file from swb (Fee_Report.txt)
[/statistic] ............ optional parameter to generate .csv file for more detailed analysis in e.g. Excel
[/cycles=1000] .......... minimum number of driving cycles which are used for the simulation 
[/sector_details] ....... shows details about sector usage for the first sector changes (Attention: Simulation time will increase!)
[/MAX_DRVCYCLES=50000] ...Maximum numbers of driving cycles
[/help] ................. show readme.txt on the screen
If you have any questions regarding this tool, please feel free to contact me:
CDG/SMT-ESA1 - Munz Thomas
';

    exit();

}


