#!/tools/perl/5004/bin/perl -w
#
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
#  C O R E
#
####################################################################################################

####################################################################################################
# Script used to generate the necessary configuration and report files for the MemStack component FLS:
# - Fls_Cfg.c
# - Fls_Cfg.h
# - Fls_Report.txt
# - Fls_Export.xml
#
# Author: CDG-SMT/ESA1-Leipold
####################################################################################################
package Fls_Check;
@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);
use warnings;
use conf_process;
use Data::Dumper;
use Getopt::Long;
use strict;


####################################################################################################
# Global variables
####################################################################################################
my $Fls_NumDevices = 0;                                 # Number of configured FLS devices
my $Fls_QueueSize = 0;                                  # Queue size
my $Fls_Cancel_Idx = 0;                                 # Queue index for cancel entry
my $Fls_Suspend_Idx = 0;                                # Queue index for suspend entry
my $Fls_Rb_PageSizeMax = 0;                             # Maximum page size (needed for Prog Buffer size)
my $Fls_pagesize_temp = 0;
my $Fls_LLD_Defines_s = sprintf "%-13s", '/* General flash defines */';     # Global String for replacing the LLD define place holder in the Fls_Cfg.ht
my $Fls_LLD_Includes_s = "";                            # Global String for replacing the LLD Includes place holder in the Fls_Cfg.ct
my $Fls_LLD_HsmIncludes_s = "";                         # Global String for replacing the LLD Includes place holder in the Fls_Cfg.ht
my $Fls_SectorDescriptors_s = "";                       # Global String for replacing the Sector Descriptors place holder in the Fls_Cfg.ct
my $Fls_ProgDescriptors_s = "";                         # Global String for replacing the Program Descriptors place holder in the Fls_Cfg.ct
my $Fls_ConfDescriptors_s = "";                         # Global String for replacing the Conf Descriptors place holder in the Fls_Cfg.ct
my $Fls_ConfigTypesDescriptors_s = "/* Configuration table for available Flash modules */\n" .
                                   "Fls_ConfigType const Fls_ConfigTypes_cast [] =\n" .
                                   "{";                 # Global String for replacing the Config Types Descriptors place holder in the Fls_Cfg.ct
my $Fls_LLD_Init_Functions_s = "";                      # Global String for replacing the LLD Init functions place holder in the Fls_Cfg.ct
my $Fls_Externals_s = "";                               # GlobalString for replacing the external define place holder in the Fls_Cfg.ht
my $Fls_MaxDataWidth = 0;                               # Maximum datawidth for all devices
my $FlsDeviceTypes_s;                                   # Global report string used by subroutines for generating the report
my $FlsNumWarnings_s = 0;                               # Number of warnings that are registered to the conf process log
my $TempCntIdx = 0;                                     # Temporary variable for array indexing

# ###################### #
my $flsTestMode = 'FALSE'; #                            # Activate/Deactivate test mode
# ###################### #

# Global variables to store pushed info by MCU
my $cpu_type_configured = "";							# Configured or pushed CPU type
my $cpu_type = "";										# Remapped CPU type for the internal usage
my $Mcu_HsmActive = "FALSE";

my @flsRbWriteMaxBytes = ();                            # Parameter array
my @flsRbReadMaxBytes = ();                             # Parameter array

####################################################################################################
# WhoAmI
####################################################################################################
sub WhoAmI
{
    return "FLS";
}




####################################################################################################
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
####################################################################################################
sub GetGeneral
{
    my ($fls_paoh,$Fls_DevTable_Gen_h) = @_;                    # Reference to the complete configuration hash
    my %result_h;                                               # Hash that is being returned
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];  # Current action name
    my $cntInstances_s = 0;                                     # Configured Instances of the FLS
    my $cntInstance1GetJobRes_s = 0;                            # Configured FlsJobResult for Instance 1
    my $cntInstance2GetJobRes_s = 0;                            # Configured FlsJobResult for Instance 2
    my $cntInstance3GetJobRes_s = 0;                            # Configured FlsJobResult for Instance 3
    my $cntInstance4GetJobRes_s = 0;                            # Configured FlsJobResult for Instance 4
    my $cntInstance5GetJobRes_s = 0;                            # Configured FlsJobResult for Instance 5
    my $flsGeneral_ph;                                          # Pointer to the Fls General container
    my $flsConfigSet_paoh;                                      # Pointer to the Fls Config Set container
    my $flsInitCpuStatus = 0;                                   # Status variable which holds cpu init status
    my @flsCancelApiConfig = ();                                # Parameter array
    my @flsCompareApiConfig = ();                               # Parameter array
    my @flsDevErrorDetectConfig = ();                           # Parameter array
    my @flsGetJobResultApiConfig = ();                          # Parameter array
    my @flsGetStatusApiConfig = ();                             # Parameter array
    my @flsRbMachineTypeConfig = ();                            # Parameter array
    my @flsSetModeApiConfig = ();                               # Parameter array
    my @flsVersionInfoApiConfig = ();                           # Parameter array
    my @flsRbBlankCheckApiConfig = ();                          # Parameter array
    my @flsDefaultModeConfig = ();                              # Parameter array
    my @flsRbSuspendApiConfig = ();                             # Parameter array


    # Get Machine type information pushed from MCU if exists
    if(conf_process::IsModuleExistent("Mcu"))
    {
        # Collect the CPU type information from hash filled by MCU
        my %xCpuType_h = GetCpuType();

        # Extract the CPU type information only from the hash pushed from MCU
        $cpu_type_configured = $xCpuType_h{Type};

        # Extract the HSM active information only from the hash pushed from MCU
        $Mcu_HsmActive = $xCpuType_h{McuRbHsmActive};
    }


    # Loop through all FLS configuration instances
    foreach my $flsInstance (@{$fls_paoh})
    {
        # Get pointer to the FlsGeneral config
        $flsGeneral_ph = $flsInstance->{FlsGeneral};

        # Check the existence of the container itself
        if(!defined($flsGeneral_ph))
        {
            conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   No FlsGeneral section found in FLS configuration parameters!\n" .
                "#\n" .
                "#   Configuration key (short name): $flsInstance->{'Fls__KEY'}->{content}\n" .
                "#   File ref: $flsInstance->{'FileRef'}\n" .
                "#\n");
        }

        $flsConfigSet_paoh = $flsInstance->{FlsConfigSet};

        # If no MCU module present, read machine type information from user configuration
        if((($cpu_type_configured eq "") || ($cpu_type_configured eq " ") || ($cpu_type_configured eq 'UNDEFINED')) || ($flsInitCpuStatus == 1))
        {
            # Collect the Cpu information from user cofiguration if not pushed by MCU
            # Validate and store the FlsRbMachineType
            my $flsRbMachineSubType_s = $flsGeneral_ph->{'FlsRbMachineType'};

            # Check the existence
            if(!defined($flsRbMachineSubType_s))
            {
                # Check whether there is already a value available or not (not for the first instance)
                if($cntInstances_s != 0)
                {
                    # Print warning because value from previous instance is used
                    conf_process::Log(
                        "#\n" .
                        "# Attention in the configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   No FlsGeneral->FlsRbMachineType setting found!\n " .
                        "#   The value from the previous instance is used instead:\n ".
                        "#    $flsRbMachineTypeConfig[$cntInstances_s - 1]" .
                        "#\n" .
                        "#   Configuration key (short name): $flsInstance->{'Fls__KEY'}->{content}\n" .
                        "#   File ref: $flsInstance->{'FileRef'}\n" .
                        "#\n");

                    # Increment warnings
                    $FlsNumWarnings_s++;

                    # Configure previous value
                    $flsRbMachineTypeConfig[$cntInstances_s] = $flsRbMachineTypeConfig[$cntInstances_s - 1];
                }
                else
                {
                    # Print warning because default value is used
                    conf_process::Log(
                        "#\n" .
                        "# Attention in the configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   No FlsGeneral->FlsRbMachineType setting found!\n " .
                        "#   Please configure the Machine type information for at least one device type!" .
                        "#\n" .
                        "#   Configuration key (short name): $flsInstance->{'Fls__KEY'}->{content}\n" .
                        "#   File ref: $flsInstance->{'FileRef'}\n" .
                        "#\n");

                    # Increment warnings
                    $FlsNumWarnings_s++;
                }
            }
            else
            {
                # Update array content for the configuration parameter
                $flsRbMachineTypeConfig[$cntInstances_s] = $flsRbMachineSubType_s->{'content'};

                if($flsInitCpuStatus == 0)
                {
                    # consider the CPU type information from first instance
                    $cpu_type_configured = $flsRbMachineSubType_s->{'content'};

                    # CPU value is initialized only once through all fls instances configured
                    $flsInitCpuStatus = 1;
                }
            }
        }

        # If no MCU exists and no CPU configuration is done by the user
        if(($cpu_type_configured eq "") || ($cpu_type_configured eq " ") || ($cpu_type_configured eq 'UNDEFINED'))
        {
            # The machine type cannot be identified because the MCU module is not present
            # and the user did not configure any machine type additionally
            conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . "\n" .
                "#\n" .
                "#   The Machine Type cannot be identified because no MCU module is" . "\n" .
                "#   available and the configuration FlsRbMachineType is not configured!" . "\n" .
                "#\n" .
                "#\n");
        }
        else
        {
        	# Internal remapping of the configured CPU type
            if($cpu_type_configured eq "MCU_RB_IFX_UC1_DEV2_B")
            {
                # Switch internally to MCU_RB_IFX_UC1_DEV2
                $cpu_type = "MCU_RB_IFX_UC1_DEV2";
            }
        	elsif(($cpu_type_configured eq "MCU_RB_IFX_UC1_DEV3_C") ||
        	      ($cpu_type_configured eq "MCU_RB_IFX_UC1_DEV3_D"))
        	{
        		# Switch internally to MCU_RB_IFX_UC1_DEV3
        		$cpu_type = "MCU_RB_IFX_UC1_DEV3";
        	}
            elsif($cpu_type_configured eq "MCU_RB_IFX_UC1_DEV4_B")
            {
                # Switch internally to MCU_RB_IFX_UC1_DEV4
                $cpu_type = "MCU_RB_IFX_UC1_DEV4";
            }
        	elsif($cpu_type_configured eq "MCU_RB_JDP_UC1_DEV2_C2")
        	{
        		# Switch internally to MCU_RB_JDP_UC1_DEV2
        		$cpu_type = "MCU_RB_JDP_UC1_DEV2";
        	}
        	elsif($cpu_type_configured eq "MCU_RB_JDP_UC1_DEV3_C2")
        	{
        		# Switch internally to MCU_RB_JDP_UC1_DEV3
        		$cpu_type = "MCU_RB_JDP_UC1_DEV3";
        	}
        	elsif($cpu_type_configured eq "MCU_RB_JDP_UC1_DEV4_C2")
        	{
        		# Switch internally to MCU_RB_JDP_UC1_DEV4
        		$cpu_type = "MCU_RB_JDP_UC1_DEV4";
        	}
			elsif($cpu_type_configured eq "MCU_RB_TI_CORONA_ON_GLADIATOR")
        	{
        		# Switch internally to MCU_RB_TI_GLADIATOR
        		$cpu_type = "MCU_RB_TI_GLADIATOR";
        	}
            elsif($cpu_type_configured eq "MCU_RB_V850R1X_256K_REDUCED")
            {
                # Switch internally to MCU_RB_V850R1X_256K
                $cpu_type = "MCU_RB_V850R1X_256K";
            }
            elsif($cpu_type_configured eq "MCU_RB_V850R1X_512K_REDUCED")
            {
                # Switch internally to MCU_RB_V850R1X_512K
                $cpu_type = "MCU_RB_V850R1X_512K";
            }
            elsif($cpu_type_configured eq "MCU_RB_V850R1X_1M_REDUCED")
            {
                # Switch internally to MCU_RB_V850R1X_1M
                $cpu_type = "MCU_RB_V850R1X_1M";
            }
            elsif($cpu_type_configured eq "MCU_RB_RH850P1XC_DEV3_REDUCED")
            {
                # Switch internally to MCU_RB_RH850P1XC_DEV3
                $cpu_type = "MCU_RB_RH850P1XC_DEV3";
            }
			elsif($cpu_type_configured eq "MCU_RB_RH850P1XC_DEV4_REDUCED")
            {
                # Switch internally to MCU_RB_RH850P1XC_DEV4
                $cpu_type = "MCU_RB_RH850P1XC_DEV4";
            }
            elsif($cpu_type_configured eq "MCU_RB_RH850P1XC_DEV5_REDUCED")
            {
                # Switch internally to MCU_RB_RH850P1XC_DEV5
                $cpu_type = "MCU_RB_RH850P1XC_DEV5";
            }
            elsif($cpu_type_configured eq "MCU_RB_EXT_SPN_QSPIFLASH_EXTENDED")
            {
                # Switch internally to MCU_RB_EXT_SPN_QSPIFLASH
                $cpu_type = "MCU_RB_EXT_SPN_QSPIFLASH";
            }
        	else
        	{
        		# Safe the configured CPU information for the internal usage
        		$cpu_type = $cpu_type_configured;
        	}
        }

        $result_h{'cpu_type'} = $cpu_type;
        $result_h{'cpu_type_configured'} = $cpu_type_configured;



        # Store the FlsCancelApi switch
        # It is always available since the Lower Multiplicity is 1
        my $flsCancelApi_s = $flsGeneral_ph->{'FlsCancelApi'};

        # Update array content for the configuration parameter
        $flsCancelApiConfig[$cntInstances_s] = GetBoolean($flsCancelApi_s->{'content'}, 'FlsCancelApi', 'FlsGeneralConfiguration');



        # Store the FlsCompareApi switch
        # It is always available since the Lower Multiplicity is 1
        my $flsCompareApi_s = $flsGeneral_ph->{'FlsCompareApi'};

        # Update array content for the configuration parameter
        $flsCompareApiConfig[$cntInstances_s] = GetBoolean($flsCompareApi_s->{'content'}, 'FlsCompareApi', 'FlsGeneralConfiguration');



        # Store the FlsDevErrorDetect switch
        # It is always available since the Lower Multiplicity is 1
        my $flsDevErrorDetect_s = $flsGeneral_ph->{'FlsDevErrorDetect'};

        # Update array content for the configuration parameter
        $flsDevErrorDetectConfig[$cntInstances_s] = GetBoolean($flsDevErrorDetect_s->{'content'}, 'FlsDevErrorDetect', 'FlsGeneralConfiguration');



        # Store the FlsGetJobResultApi switch
        # It is always available since the Lower Multiplicity is 1
        my $flsGetJobResultApi_s = $flsGeneral_ph->{'FlsGetJobResultApi'};

        if(GetBoolean($flsGetJobResultApi_s->{'content'}, 'FlsGetJobResultApi', 'FlsGeneralConfiguration') eq 'TRUE')
        {
            # Check if GetJobResult is configured for more than one instance
            if(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSIFX_PFLASH0') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSIFX_PFLASH1') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSJDP_PFLASH0') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSJDP_PFLASH1') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSJDP_UTEST') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSJDP_PFLASH0_HSM') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSTI_PFLASH0')  ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSTI_PFLASH1')  ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSSPN_DFCRASH') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_LPD_PFLASH0') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_LPD_PFLASH1') ||
			   ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSSPC56XL_70XX_PFLASH0') ||
			   ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSSPC56XL_70XX_PFLASH1') ||
			   ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_KOMODO_PFLASH') ||
			   ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_BOLERO_PFLASH0') ||
			   ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_BOLERO_PFLASH1') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSV850R1X_PFLASH0') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSV850R1X_PFLASH1') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSV850FX4_PFLASH') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSRH850P1XC_PFLASH0') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSRH850P1XC_PFLASH1') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSSTV0991_PFLASH0') ||
               ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSSTV0991_PFLASH1'))
            {
                $cntInstance1GetJobRes_s++;
            }
            elsif(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSIFX_DFLASH0') ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSIFX_DFLASH0_HSM') ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSJDP_DFLASH0') ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSJDP_DFLASH0_HSM') ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSTI_DFLASH')   ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSSPN_DFEEPROM')||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_LPD_DFLASH') ||
				  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSSPC56XL_70XX_DFLASH') ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_KOMODO_DFLASH')  ||
				  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_BOLERO_DFLASH')  ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSV850FX4_DFLASH') ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSV850R1X_DFLASH') ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSV850R1X_CRASHDATA') ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSRH850P1XC_BMDATA') ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSRH850P1XC_CRASHDATA') ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSRH850P1XC_DFLASH0') ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSRH850P1XC_DFLASH0_HSM') ||
                  ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSSTV0991_DFLASH'))
            {
                $cntInstance2GetJobRes_s++;
            }
            elsif($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSSPN_DFGENERIC')
            {
                # Generic interface usage for external Spansion Flash
                $cntInstance3GetJobRes_s++;
            }
            elsif($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSSPN_FLASHUSER')
            {
                # Application flash usage for external Spansion Flash
                $cntInstance4GetJobRes_s++;
            }
            else
            {
                # Other flash users
                $cntInstance5GetJobRes_s++;
            }

            # Check if different flash users have configured the API
            if(($cntInstance1GetJobRes_s gt '0') && ($cntInstance2GetJobRes_s gt '0') ||
               ($cntInstance1GetJobRes_s gt '0') && ($cntInstance3GetJobRes_s gt '0') ||
               ($cntInstance1GetJobRes_s gt '0') && ($cntInstance4GetJobRes_s gt '0') ||
               ($cntInstance1GetJobRes_s gt '0') && ($cntInstance5GetJobRes_s gt '0') ||
               ($cntInstance2GetJobRes_s gt '0') && ($cntInstance3GetJobRes_s gt '0') ||
               ($cntInstance2GetJobRes_s gt '0') && ($cntInstance4GetJobRes_s gt '0') ||
               ($cntInstance2GetJobRes_s gt '0') && ($cntInstance5GetJobRes_s gt '0') ||
               ($cntInstance3GetJobRes_s gt '0') && ($cntInstance4GetJobRes_s gt '0') ||
               ($cntInstance3GetJobRes_s gt '0') && ($cntInstance5GetJobRes_s gt '0') ||
               ($cntInstance4GetJobRes_s gt '0') && ($cntInstance5GetJobRes_s gt '0'))
            {
                conf_process::Exit(
                    "#\n" .
                    "# ERROR in the configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   FlsGeneral->FlsGetJobResultApi setting is allowed to be configured for only one device type!\n" .
                    "#   Please configure Call back functions for other device types.\n" .
                    "#\n" .
                    "#   Configuration key (short name): $flsInstance->{'Fls__KEY'}->{content}\n" .
                    "#   File ref: $flsInstance->{'FileRef'}\n" .
                    "#\n");
            }
            else
            {
                $flsGetJobResultApiConfig[$cntInstances_s] = GetBoolean($flsGetJobResultApi_s->{'content'}, 'FlsGetJobResultApi', 'FlsGeneralConfiguration');
            }
        }
        else
        {
            $flsGetJobResultApiConfig[$cntInstances_s] = $Fls_DevTable_Gen_h->{'FLS_DEFAULT_SETTINGS'}{FlsGetJobResultApi};
        }



        # Store the FlsGetStatusApi switch
        # It is always available since the Lower Multiplicity is 1
        my $flsGetStatusApi_s = $flsGeneral_ph->{'FlsGetStatusApi'};

        # Update array content for the configuration parameter
        $flsGetStatusApiConfig[$cntInstances_s] = GetBoolean($flsGetStatusApi_s->{'content'}, 'FlsGetStatusApi', 'FlsGeneralConfiguration');



        # Store the FlsRbBlankCheckApi switch
        # It is always available since the Lower Multiplicity is 1
        my $flsRbBlankCheckApi_s = $flsGeneral_ph->{'FlsRbBlankCheckApi'};

        # Update array content for the configuration parameter
        $flsRbBlankCheckApiConfig[$cntInstances_s] = GetBoolean($flsRbBlankCheckApi_s->{'content'},
                                                                'FlsRbBlankCheckApi', 'FlsGeneralConfiguration');

        # Additional machine type check
        CheckMachineTypeConsistency('FlsRbBlankCheckApi', $flsRbBlankCheckApiConfig[$cntInstances_s],
                                    $nameAction_s, $flsInstance->{'FileRef'}, '-');



        # Validate and store the FlsRbSuspendApi switch
        my $flsRbSuspendApi_s = $flsGeneral_ph->{'FlsRbSuspendApi'};

        # Check the existence
        if(!defined($flsRbSuspendApi_s))
        {
            # Check whether there is already a value available or not (not for the first instance)
            if($cntInstances_s != 0)
            {
                # Print warning because value from previous instance is used
                conf_process::Log(
                    "#\n" .
                    "# Info: Attention in the configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   No FlsGeneral->FlsRbSuspendApi setting found.\n" .
                    "#   The value from the previous instance is used instead:\n".
                    "#    $flsRbSuspendApiConfig[$cntInstances_s - 1]\n" .
                    "#\n" .
                    "#   Configuration key (short name): $flsInstance->{'Fls__KEY'}->{content}\n" .
                    "#   File ref: $flsInstance->{'FileRef'}\n" .
                    "#\n");

                # Increment warnings
                $FlsNumWarnings_s++;

                # Configure previous value
                $flsRbSuspendApiConfig[$cntInstances_s] = $flsRbSuspendApiConfig[$cntInstances_s - 1];
            }
            else
            {
                conf_process::Log(
                    "#\n" .
                    "# Info: Attention in the configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   No FlsGeneral->FlsRbSuspendApi setting found.\n" .
                    "#   The default setting ($Fls_DevTable_Gen_h->{'FLS_DEFAULT_SETTINGS'}{FlsRbSuspendApi}) is configured instead.\n" .
                    "#\n" .
                    "#   Configuration key (short name): $flsInstance->{'Fls__KEY'}->{content}\n" .
                    "#   File ref: $flsInstance->{'FileRef'}\n" .
                    "#\n");

                # Increment warnings
                $FlsNumWarnings_s++;

                # Use default settings
                $flsRbSuspendApiConfig[$cntInstances_s] = $Fls_DevTable_Gen_h->{'FLS_DEFAULT_SETTINGS'}{FlsRbSuspendApi};
            }
        }
        else
        {
            # Update array content for the configuration parameter
            $flsRbSuspendApiConfig[$cntInstances_s] = GetBoolean($flsRbSuspendApi_s->{'content'},
                                                                 'FlsRbSuspendApi', 'FlsGeneralConfiguration');

            # Additional machine type check
            CheckMachineTypeConsistency('FlsRbSuspendApi', $flsRbSuspendApiConfig[$cntInstances_s],
                                        $nameAction_s, $flsInstance->{'FileRef'},
                                        $Fls_DevTable_Gen_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbSuspendPossibility});
        }



        # Store the FlsSetModeApi switch
        # It is always available since the Lower Multiplicity is 1
        my $flsSetModeApi_s = $flsGeneral_ph->{'FlsSetModeApi'};

        # Update array content for the configuration parameter
        $flsSetModeApiConfig[$cntInstances_s] = GetBoolean($flsSetModeApi_s->{'content'}, 'FlsSetModeApi', 'FlsGeneralConfiguration');



        # Store the FlsVersionInfoApi switch
        # It is always available since the Lower Multiplicity is 1
        my $flsVersionInfoApi_s = $flsGeneral_ph->{'FlsVersionInfoApi'};

        # Update array content for the configuration parameter
        $flsVersionInfoApiConfig[$cntInstances_s] = GetBoolean($flsVersionInfoApi_s->{'content'}, 'FlsVersionInfoApi', 'FlsGeneralConfiguration');


        # Check the existence of the container itself
        if(!defined($flsConfigSet_paoh))
        {
            conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   No FlsConfigSet section found in FLS configuration parameters!\n" .
                "#\n" .
                "#   Configuration key (short name): $flsInstance->{'Fls__KEY'}->{content}\n" .
                "#   File ref: $flsInstance->{'FileRef'}\n" .
                "#\n");
        }

        # Check multiple container configuration
        if(defined($$flsConfigSet_paoh[1]))
        {
            conf_process::Exit(
                "#\n" .
                "# Error in the configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   No Multiple container configuration allowed for FlsConfigSet!\n " .
                "#   Please correct your configuration." .
                "#\n" .
                "#   Configuration key (short name): $flsInstance->{'Fls__KEY'}->{content}\n" .
                "#   File ref: $flsInstance->{'FileRef'}\n" .
                "#\n");
        }



        # Store the FlsDefaultMode switch
        # It is always available since the Lower Multiplicity is 1
        my $flsDefaultMode_s = $$flsConfigSet_paoh[0]{'FlsDefaultMode'}->{content};

        # Update array content for the configuration parameter
        $flsDefaultModeConfig[$cntInstances_s] = $flsDefaultMode_s;


        # Increment instances
        $cntInstances_s++;
    }


    # validate the user configuration if MCU doesn't exists
    if(!(conf_process::IsModuleExistent("Mcu")))
    {
        # Execute consistency check for the parameter 'FlsRbMachineType' and save it to return hash
        CheckStringConsistency(\@flsRbMachineTypeConfig, $cntInstances_s, $nameAction_s, 'FlsRbMachineType');
    }


    # Execute consistency check for the parameter 'FlsDefaultMode' and save it to return hash
    $result_h{'FlsDefaultMode'} = CheckStringConsistency(\@flsDefaultModeConfig, $cntInstances_s, $nameAction_s, 'FlsDefaultMode');

    # Execute consistency check for the parameter 'FlsCancelApi' and save it to return hash
    $result_h{'FlsCancelApi'} = CheckStringConsistency(\@flsCancelApiConfig, $cntInstances_s, $nameAction_s, 'FlsCancelApi');

    # Execute consistency check for the parameter 'FlsCompareApi' and save it to return hash
    $result_h{'FlsCompareApi'} = CheckStringConsistency(\@flsCompareApiConfig, $cntInstances_s, $nameAction_s, 'FlsCompareApi');

    # Execute consistency check for the parameter 'FlsDevErrorDetect' and save it to return hash
    $result_h{'FlsDevErrorDetect'} = CheckStringConsistency(\@flsDevErrorDetectConfig, $cntInstances_s, $nameAction_s, 'FlsDevErrorDetect');

    # Execute consistency check for the parameter 'FlsGetJobResultApi' and save it to return hash
    $result_h{'FlsGetJobResultApi'} = CheckStringConsistency(\@flsGetJobResultApiConfig, $cntInstances_s, $nameAction_s, 'FlsGetJobResultApi');

    # Execute consistency check for the parameter 'FlsGetStatusApi' and save it to return hash
    $result_h{'FlsGetStatusApi'} = CheckStringConsistency(\@flsGetStatusApiConfig, $cntInstances_s, $nameAction_s, 'FlsGetStatusApi');

    # Execute consistency check for the parameter 'FlsSetModeApi' and save it to return hash
    $result_h{'FlsSetModeApi'} = CheckStringConsistency(\@flsSetModeApiConfig, $cntInstances_s, $nameAction_s, 'FlsSetModeApi');

    # Execute consistency check for the parameter 'FlsGetVersionInfoApi' and save it to return hash
    $result_h{'FlsVersionInfoApi'} = CheckStringConsistency(\@flsVersionInfoApiConfig, $cntInstances_s, $nameAction_s, 'FlsVersionInfoApi');

    # Execute consistency check for the parameter 'FlsRbBlankCheckApi' and save it to return hash
    $result_h{'FlsRbBlankCheckApi'} = CheckStringConsistency(\@flsRbBlankCheckApiConfig, $cntInstances_s, $nameAction_s, 'FlsRbBlankCheckApi');

    # Execute consistency check for the parameter 'FlsRbSuspendApi' and save it to return hash
    $result_h{'FlsRbSuspendApi'} = CheckStringConsistency(\@flsRbSuspendApiConfig, $cntInstances_s, $nameAction_s, 'FlsRbSuspendApi');

    # Save number of FLS devices
    $Fls_NumDevices = $cntInstances_s;

    # Set queue size equal to number of devices as a minimum
    $Fls_QueueSize = $Fls_NumDevices;

    # Check the Cancel API configuration
    if($result_h{'FlsCancelApi'} eq 'TRUE')
    {
        # Increment the queue size
        $Fls_QueueSize += 1;
    }

    # Set Cancel index
    $Fls_Cancel_Idx = $Fls_QueueSize - 1;

    # Check the Suspend API configuration
    if($result_h{'FlsRbSuspendApi'} eq 'TRUE')
    {
        # Increment the queue size
        $Fls_QueueSize += 1;
    }

    # Set Suspend index
    $Fls_Suspend_Idx = $Fls_QueueSize - 1;


    if($flsTestMode eq 'TRUE')
    {
        # Debug output of FLS HASH
        my $dump_Fls = Dumper( \%result_h );
        open (CONFIG,">Dumper_Fls_General.txt");
        print CONFIG %result_h;
        close (CONFIG);
    }

    return %result_h;
}


####################################################################################################
# CheckControllerSpecifics: Checks the validity of the uC specific configuration data
#
# Parameters:
# $_[0]: Reference to the original configuration hash [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
####################################################################################################
sub CheckControllerSpecifics
{
    my ($fls_paoh,$flsGeneralChecked_ph,$Fls_DevTable_Ucsp_h) = @_;     # Reference to the original configuration hash
    my $nameAction_s        = (caller(1))[3] . "->" . (caller(0))[3];   # Current action name
    my $cntInstances_s      = 0;                                # Configured Instances of the FLS
    my $flsInstance         = 0;
    my $flsConfigSet_paoh;
    my $flsSector_poah;
    my $flsGeneral_ph;
    my $flsPublishedInformation_ph;
    my $FlsConfigKeyTemp_s;                                     # Temp variable
    my $FlsFileRefTemp_s;                                       # Temp variable
    my $FlsRbDeviceTypeTemp_s;                                  # Temp variable
    my $FlsBaseAddressTemp_s;                                   # Temp variable
    my $FlsSectorNumOffsetTemp_s = 0x0;                         # Temp variable
    my $FlsTotalSizeTemp_s;                                     # Temp variable
    my $FlsSectorKeyTemp_s;                                     # Temp variable
    my $FlsSectorStartaddressTemp_s;                            # Temp variable
    my $FlsBaseSectorStartaddressTemp_s = '';                   # Temp variable
    my $FlsSectorSizeTemp_s;                                    # Temp variable
    my $FlsSectorSizeDezTemp_s = 0;                             # Temp variable
    my $FlsPageSizeTemp_s = '';                                 # Temp variable
    my $FlsNumberOfSectorsTemp_s;                               # Temp variable
    my $FlsNumberOfPhysSectorsTemp_s = 0;                       # Temp variable
    my $FlsRbInitFunctionTemp_s;                                # Temp variable
    my %FlsRbInitFunctionTemp_h = ();                           # Temp hash
    my $FlsJobEndNotificationTemp_s;                            # Temp variable
    my $FlsJobEndNotificationTempPFUsrA_s = '';                 # Temp variable
    my $FlsJobEndNotificationTempDFUsrA_s = '';                 # Temp variable
    my $FlsJobEndNotificationTempPFUsrB_s = '';                 # Temp variable
    my $FlsJobEndNotificationTempDFUsrB_s = '';                 # Temp variable
    my %FlsJobEndNotificationTemp_h = ();                       # Temp hash
    my $FlsJobErrorNotificationTemp_s;                          # Temp variable
    my $FlsJobErrorNotificationTempPFUsrA_s = '';               # Temp variable
    my $FlsJobErrorNotificationTempDFUsrA_s = '';               # Temp variable
    my $FlsJobErrorNotificationTempPFUsrB_s = '';               # Temp variable
    my $FlsJobErrorNotificationTempDFUsrB_s = '';               # Temp variable
    my %FlsJobErrorNotificationTemp_h = ();                     # Temp hash
    my $FlsSectorStartaddressLpdPF0Temp_s = 0;                  # Temp variable
    my $FlsSectorStartaddressLpdPF1Temp_s = 0;                  # Temp variable
    my $FlsCalcTotalSizeLpdPF0Temp_s = 0;                       # Temp variable
    my $FlsCalcTotalSizeLpdPF1Temp_s = 0;                       # Temp variable
	my $FlsSectorStartaddressSpcPF0Temp_s = 0;                  # Temp variable
    my $FlsSectorStartaddressSpcPF1Temp_s = 0;                  # Temp variable
    my $FlsCalcTotalSizeSpcPF0Temp_s = 0;                       # Temp variable
    my $FlsCalcTotalSizeSpcPF1Temp_s = 0;                       # Temp variable
    my $FlsRbProgramFunctionTemp_s;                             # Temp variable
    my $FlsRbReadFunctionTemp_s;                                # Temp variable
    my $FlsRbEraseFunctionTemp_s;                               # Temp variable
    my $FlsRbCompareFunctionTemp_s;                             # Temp variable
    my $FlsRbBlankCheckFunctionTemp_s;                          # Temp variable
    my @flsHclkTemp = ();                                       # Temp array
	my @flsFreqTemp = ();                                       # Temp array
	my @flsRamAddrTemp = ();                                    # Temp array
    my $numHclkConfToCheck_s = -1;                              # Variable
	my $numFreqConfToCheck_s = -1;                              # Variable
	my $numRamAddrConfToCheck_s = -1;                           # Variable
    my $Fls_numConfSecTemp_s;                                   # Temp variable
    my $Fls_MaxReadFastModeTemp_s    = 0;                       # Temp variable
    my $Fls_MaxReadNormalModeTemp_s  = 0;                       # Temp variable
    my $Fls_MaxWriteFastModeTemp_s   = 0;                       # Temp variable
    my $Fls_MaxWriteNormalModeTemp_s = 0;                       # Temp variable
    my $Fls_Erased_ValueTemp_s = '';                            # Temp variable
    my $FlsCalcTotalSizeTemp_s = 0;                             # Temp variable
    my $ctnumLogSector = 0;                                     # Temp variable
    my $ctSector = 0;                                           # Temp variable
    my $CntTemp = 0;                                            # Temp variable
    my $SectFound = 0;                                          # Temp variable
    my $FlsDevTabSectorStartAdrTemp_s;                          # Temp variable
    my $FlsDevTabSectorSizeTemp_s;                              # Temp variable
    my $FlsUserSectorStartAdrTemp_s;                            # Temp variable
    my $FlsDevTabBaseAdrTemp_s;                                 # Temp variable
    my $FlsDevTabTotalSizeTemp_s;                               # Temp variable
    my $FlsSqfSectorNumberTemp_s    = 0;                        # Temp variable
    my $FlsSqfNumberofSectorsTemp_s = 0;                        # Temp variable
    my @FlsSqfSectorNumberlist_s    = ();                       # Temp array
    my $FlsSqfCntTemp               = 0;                        # Temp variable
    my $FlsSqfCnt                   = 0;                        # Temp variable
	my $FlsRbRamAddrTemp_s;                                     # Temp variable
	my $FlsTempCnt = 0;                                         # Temp variable
	my $CntLoop = 0;                                            # Temp variable
	my $FlsPflashEnb = 0;                                       # Temp variable
	my $FlsDflash = 0;                                          # Temp variable
	my $FlsDefaultBufSize = 512;                                # Temp variable
	my $FlsPflashCnt = 1;										# Temp variable
	my $FlsRbOlderSupport = 0;									# Temp variable
	my $FlsRbOlderSupport_temp = 0;								# Temp variable
	my %return_res_h;

    # Get string for all generated device types in order to print them into the report file
    foreach my $flsInstance (@{$fls_paoh})
    {
        # Get pointer to the FlsGeneral config (existance was checked before already)
        $flsGeneral_ph = $flsInstance->{FlsGeneral};

        # Get pointer to the FlsConfigSet config
        $flsConfigSet_paoh = $flsInstance->{FlsConfigSet};

        # Get pointer to the FlsPublished Information
        $flsPublishedInformation_ph = $flsInstance->{FlsPublishedInformation};

        # Save (and partly check) the currently evaluated parameters
        $FlsConfigKeyTemp_s = $flsInstance->{'Fls__KEY'}->{content};
        $FlsFileRefTemp_s   = $flsInstance->{'FileRef'};

        # Check the existence of the container itself
        if(!defined($flsConfigSet_paoh))
        {
            conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   No FlsConfigSet section found in FLS configuration parameters!\n" .
                "#\n" .
                "#   Configuration key (short name): $FlsConfigKeyTemp_s\n" .
                "#   File ref: $FlsFileRefTemp_s\n" .
                "#\n");
        }

        # Check the existence of the container itself
        if(!defined($flsPublishedInformation_ph))
        {
            conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   No FlsPublishedInformation section found in FLS configuration parameters!\n" .
                "#\n" .
                "#   Configuration key (short name): $FlsConfigKeyTemp_s\n" .
                "#   File ref: $FlsFileRefTemp_s\n" .
                "#\n");
        }

        # Check the existence of the Sector list
        $flsSector_poah = ExitOnNotDefined($$flsConfigSet_paoh[0]{'FlsSectorList'}{'FlsSector'},
                                           'FlsSector', $FlsConfigKeyTemp_s, $FlsFileRefTemp_s);


        # Get the device type from the user configuration
        # It is always available since the Lower Multiplicity is 1
        $FlsRbDeviceTypeTemp_s = $$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content};


        if(!defined($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}))
        {
            # Exit due to wrong configuration parameter
            conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                "#\n" .
                "#   Device type $FlsRbDeviceTypeTemp_s is not supported by this controller!\n" .
                "#   Please change your configuration!\n" .
                "#   Machine type information : $cpu_type \n" .
                "#\n");
        }

        # The Configuration of the UTest is only allowed for the HSM in JDP Dev3 Cut2, ST Dev3+ and JDP Dev4 Cut2
        if($FlsRbDeviceTypeTemp_s eq 'RBA_FLSJDP_UTEST')
        {
            if(($Mcu_HsmActive eq "FALSE") ||
               (($Mcu_HsmActive eq "TRUE") &&
                (($cpu_type_configured ne 'MCU_RB_JDP_UC1_DEV3_C2') && ($cpu_type_configured ne 'MCU_RB_ST_UC1_DEV3PLUS_C1') &&
                 ($cpu_type_configured ne 'MCU_RB_JDP_UC1_DEV4_C2'))))
            {
                # Exit due to wrong configuration parameter
                conf_process::Exit(
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                    "#\n" .
                    "#   Device type $FlsRbDeviceTypeTemp_s is not supported by this controller!\n" .
                    "#   Please change your configuration!\n" .
                    "#   Machine type information : $cpu_type \n" .
                    "#\n");
            }
        }

        # Check the existence of the base address from user configuratinon else take default value
        if(defined($flsGeneral_ph->{'FlsBaseAddress'}->{content})  &&
           (($flsGeneral_ph->{'FlsBaseAddress'}->{content} ne "")  &&
            ($flsGeneral_ph->{'FlsBaseAddress'}->{content} ne " ") &&
            ($flsGeneral_ph->{'FlsBaseAddress'}->{content} ne "-")))
        {
            $FlsBaseAddressTemp_s = Fls_Dez2Hex($flsGeneral_ph->{'FlsBaseAddress'}->{content});

            CheckConfigurationTag('FlsBaseAddress', $FlsBaseAddressTemp_s,
                                  $FlsConfigKeyTemp_s, $FlsFileRefTemp_s, $FlsRbDeviceTypeTemp_s, 'FlsBaseAddress', $Fls_DevTable_Ucsp_h);
        }
        else
        {
            $FlsBaseAddressTemp_s = Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{'FlsBaseAddress'});
        }

        # Check the existence of the total size from user configuratino else take default value
        if(defined($flsGeneral_ph->{'FlsTotalSize'}->{content})  &&
           (($flsGeneral_ph->{'FlsTotalSize'}->{content} ne "")  &&
            ($flsGeneral_ph->{'FlsTotalSize'}->{content} ne " ") &&
            ($flsGeneral_ph->{'FlsTotalSize'}->{content} ne "-")))
        {
            if($FlsConfigKeyTemp_s ne 'FlsTICoronaOnGladiator_DF')
            {
	            $FlsTotalSizeTemp_s = Fls_Dez2Hex($flsGeneral_ph->{'FlsTotalSize'}->{content});

	            CheckConfigurationTag('FlsTotalSize', $FlsTotalSizeTemp_s,
	                                  $FlsConfigKeyTemp_s, $FlsFileRefTemp_s, $FlsRbDeviceTypeTemp_s, 'FlsTotalSize', $Fls_DevTable_Ucsp_h);
            }
            else
            {
            	$FlsTotalSizeTemp_s = Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{'FlsTotalSize'});
            }
        }
        else
        {
            $FlsTotalSizeTemp_s = Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{'FlsTotalSize'});
        }

        # Check the existence of the erased value from user configuration else take default value
        if(defined($flsPublishedInformation_ph->{'FlsErasedValue'}->{content})  &&
           (($flsPublishedInformation_ph->{'FlsErasedValue'}->{content} ne '')  &&
            ($flsPublishedInformation_ph->{'FlsErasedValue'}->{content} ne ' ') &&
            ($flsPublishedInformation_ph->{'FlsErasedValue'}->{content} ne '-')))
        {
            $Fls_Erased_ValueTemp_s = Fls_Dez2Hex($flsPublishedInformation_ph->{'FlsErasedValue'}->{content});

            $Fls_Erased_ValueTemp_s = CheckConfigurationTag('FlsErasedValue', $Fls_Erased_ValueTemp_s,
                                  $FlsConfigKeyTemp_s, $FlsFileRefTemp_s, $FlsRbDeviceTypeTemp_s, 'FlsErasedValue', $Fls_DevTable_Ucsp_h);
        }
        else
        {
            $Fls_Erased_ValueTemp_s = Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{'FlsErasedValue'});
        }

        # Add the currently configured device configuration to the ConfDescriptor
        $Fls_ConfDescriptors_s .= "/* General configuration descriptor */\n" .
                                    "/* MISRA RULE 8.8 VIOLATION: This is no function declaration but a variable only with an external linkage */\n" .
                                    "const Fls_ConfDescriptor_tst"." $FlsRbDeviceTypeTemp_s"."_ConfDescr_cst =\n" .
                                    "{";

        # Check the existence of the fast/normal read/write mode configuration and add the configuration to the ConfDescriptor
        # TODO : For Zynq the write size is to determined by Page assembly buffer size
        $Fls_MaxReadFastModeTemp_s = $$flsConfigSet_paoh[0]{'FlsMaxReadFastMode'}->{content};

		# Take the default values if $Fls_MaxReadFastModeTemp_s is not found in the user configuration
		if(!defined($Fls_MaxReadFastModeTemp_s) ||
		   ($Fls_MaxReadFastModeTemp_s eq "")   || ($Fls_MaxReadFastModeTemp_s eq " ") ||
		   ($Fls_MaxReadFastModeTemp_s eq '-')  || ($Fls_MaxReadFastModeTemp_s eq 'UNDEFINED'))
		{
		    $Fls_MaxReadFastModeTemp_s    = $Fls_DevTable_Ucsp_h->{'FLS_DEFAULT_SETTINGS'}{'FlsMaxReadFastMode'};
		}

		$Fls_ConfDescriptors_s .= sprintf("%-40s %s", "\n    $Fls_MaxReadFastModeTemp_s,", "/* Fast mode - Max read */");


		$Fls_MaxReadNormalModeTemp_s = $$flsConfigSet_paoh[0]{'FlsMaxReadNormalMode'}->{content};

		# Take the default values if $Fls_MaxReadNormalModeTemp_s is not found in the user configuration
        if(!defined($Fls_MaxReadNormalModeTemp_s) ||
           ($Fls_MaxReadNormalModeTemp_s eq "")   || ($Fls_MaxReadNormalModeTemp_s eq " ") ||
           ($Fls_MaxReadNormalModeTemp_s eq '-')  || ($Fls_MaxReadNormalModeTemp_s eq 'UNDEFINED'))
        {
            $Fls_MaxReadNormalModeTemp_s    = $Fls_DevTable_Ucsp_h->{'FLS_DEFAULT_SETTINGS'}{'FlsMaxReadNormalMode'};
        }

        $Fls_ConfDescriptors_s .= sprintf("%-40s %s", "\n    $Fls_MaxReadNormalModeTemp_s,", "/* Normal mode - Max read */");


		$Fls_MaxWriteFastModeTemp_s = $$flsConfigSet_paoh[0]{'FlsMaxWriteFastMode'}->{content};

		# Take the default values if $Fls_MaxWriteFastModeTemp_s is not found in the user configuration
        if(!defined($Fls_MaxWriteFastModeTemp_s) ||
           ($Fls_MaxWriteFastModeTemp_s eq "")   || ($Fls_MaxWriteFastModeTemp_s eq " ") ||
           ($Fls_MaxWriteFastModeTemp_s eq '-')  || ($Fls_MaxWriteFastModeTemp_s eq 'UNDEFINED'))
        {
            $Fls_MaxWriteFastModeTemp_s    = $Fls_DevTable_Ucsp_h->{'FLS_DEFAULT_SETTINGS'}{'FlsMaxWriteFastMode'};
        }

        $Fls_ConfDescriptors_s .= sprintf("%-40s %s", "\n    $Fls_MaxWriteFastModeTemp_s,", "/* Fast mode - Max write */");


		$Fls_MaxWriteNormalModeTemp_s = $$flsConfigSet_paoh[0]{'FlsMaxWriteNormalMode'}->{content};

		# Take the default values if $Fls_MaxWriteNormalModeTemp_s is not found in the user configuration
        if(!defined($Fls_MaxWriteNormalModeTemp_s) ||
           ($Fls_MaxWriteNormalModeTemp_s eq "")   || ($Fls_MaxWriteNormalModeTemp_s eq " ") ||
           ($Fls_MaxWriteNormalModeTemp_s eq '-')  || ($Fls_MaxWriteNormalModeTemp_s eq 'UNDEFINED'))
        {
            $Fls_MaxWriteNormalModeTemp_s    = $Fls_DevTable_Ucsp_h->{'FLS_DEFAULT_SETTINGS'}{'FlsMaxWriteNormalMode'};
        }

        $Fls_ConfDescriptors_s .= sprintf("%-40s %s", "\n    $Fls_MaxWriteNormalModeTemp_s", "/* Normal mode - Max write */");
        $Fls_ConfDescriptors_s .= "\n};\n\n";


        # Add the currently configured device configuration to the ProgDescriptor
        $Fls_ProgDescriptors_s .= "/* Structure for HW dependent Flash access information */\n" .
                                    "/* MISRA RULE 8.8 VIOLATION: This is no function declaration but a variable only with an external linkage */\n" .
                                    "const Fls_ProgDescriptor_tst"." $FlsRbDeviceTypeTemp_s"."_ProgDescr_cst =\n" .
                                    "{";

        # Check the existence of the (configurable) functions and add the configuration to the ProgDescriptor
        $FlsRbProgramFunctionTemp_s = $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbProgramFunction};
        $Fls_ProgDescriptors_s .= "\n    " . $FlsRbProgramFunctionTemp_s . ",";

        $FlsRbEraseFunctionTemp_s = $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbEraseFunction};
        $Fls_ProgDescriptors_s .= "\n    " . $FlsRbEraseFunctionTemp_s . ",";

        $Fls_ProgDescriptors_s .= "\n/* MISRA RULE 16.4 VIOLATION: This is not a function, declaration, hence no parameter identifiers necessary */";
        $FlsRbReadFunctionTemp_s = $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbReadFunction};
        $Fls_ProgDescriptors_s .= "\n    " . $FlsRbReadFunctionTemp_s . ",";

        # Check the content of the already cross - checked parameter 'FlsCompareApi'
        if($flsGeneralChecked_ph->{'FlsCompareApi'} eq 'TRUE')
        {
            # Add the uC specific function of the device table
            $FlsRbCompareFunctionTemp_s = $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbCompareFunction};
        }
        else
        {
            # Add the NULL_PTR
            $FlsRbCompareFunctionTemp_s = 'NULL_PTR';
        }
        $Fls_ProgDescriptors_s .= "\n/* MISRA RULE 16.4 VIOLATION: This is not a function, declaration, hence no parameter identifiers necessary */";
        $Fls_ProgDescriptors_s .= "\n    " . $FlsRbCompareFunctionTemp_s . ",";

        $FlsRbInitFunctionTemp_s = $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbInitFunction};

        # Check if the current device has a configured LLD init and if this function is configured only once
        if((!exists $FlsRbInitFunctionTemp_h{ $FlsRbInitFunctionTemp_s }) &&
           ($FlsRbInitFunctionTemp_s ne 'NULL_PTR'))
        {
            # Add dummy value to hash for next run
            $FlsRbInitFunctionTemp_h { $FlsRbInitFunctionTemp_s } = 1;
        }
        else
        {
            # Init is already configured for this device
            $FlsRbInitFunctionTemp_s = 'NULL_PTR';
        }

        $Fls_ProgDescriptors_s .= "\n    " . $FlsRbInitFunctionTemp_s . ",";

        $FlsJobEndNotificationTemp_s = CheckFunctionConfig($$flsConfigSet_paoh[0]{'FlsJobEndNotification'}->{content},
                                                                  'FlsJobEndNotification',
                                                                  $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{'FlsJobEndNotification'});
        $Fls_ProgDescriptors_s .= "\n    " . $FlsJobEndNotificationTemp_s . ",";

        $FlsJobErrorNotificationTemp_s = CheckFunctionConfig($$flsConfigSet_paoh[0]{'FlsJobErrorNotification'}->{content},
                                                                  'FlsJobErrorNotification',
                                                                  $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{'FlsJobErrorNotification'});
        $Fls_ProgDescriptors_s .= "\n    " . $FlsJobErrorNotificationTemp_s . ",";

        # Check if the same user(PF0) has the call backs configured differently => JobEnd
        if(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSIFX_PFLASH0') ||
           ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSJDP_PFLASH0') ||
           ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSTI_PFLASH0'))
        {
            $FlsJobEndNotificationTempPFUsrA_s = $FlsJobEndNotificationTemp_s;
        }

        # Check if the same user(PF1) has the call backs configured differently => JobEnd
        if(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSIFX_PFLASH1') ||
           ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSJDP_PFLASH1') ||
           ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSTI_PFLASH1'))
        {
            $FlsJobEndNotificationTempPFUsrB_s = $FlsJobEndNotificationTemp_s;
        }

        # Check if the same user(DF0) has the call backs configured differently => JobEnd
        if(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSIFX_DFLASH0') ||
           ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSJDP_DFLASH0'))
        {
            $FlsJobEndNotificationTempDFUsrA_s = $FlsJobEndNotificationTemp_s;
        }

        # Check if the same user(PF0) has the call backs configured differently => JobError
        if(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSIFX_PFLASH0') ||
           ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSJDP_PFLASH0') ||
           ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSTI_PFLASH0'))
        {
            $FlsJobErrorNotificationTempPFUsrA_s = $FlsJobErrorNotificationTemp_s;
        }

        # Check if the same user(PF1) has the call backs configured differently => JobError
        if(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSIFX_PFLASH1') ||
           ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSJDP_PFLASH1') ||
           ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSTI_PFLASH1'))
        {
            $FlsJobErrorNotificationTempPFUsrB_s = $FlsJobErrorNotificationTemp_s;
        }

        # Check if the same user(DF0) has the call backs configured differently => JobError
        if(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSIFX_DFLASH0') ||
           ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSJDP_DFLASH0'))
        {
            $FlsJobErrorNotificationTempDFUsrA_s = $FlsJobErrorNotificationTemp_s;
        }

        if(((($FlsJobEndNotificationTempPFUsrA_s ne '') && ($FlsJobEndNotificationTempPFUsrB_s ne '')) &&
            ($FlsJobEndNotificationTempPFUsrA_s ne $FlsJobEndNotificationTempPFUsrB_s))                ||
           ((($FlsJobEndNotificationTempDFUsrA_s ne '') && ($FlsJobEndNotificationTempDFUsrB_s ne '')) &&
            ($FlsJobEndNotificationTempDFUsrA_s ne $FlsJobEndNotificationTempDFUsrB_s)))
        {
            conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   The parameter FlsJobEndNotification has different configuration values!\n" .
                "#   Please check all instances and make sure the settings are identical!\n".
                "#\n");
        }

        if(((($FlsJobErrorNotificationTempPFUsrA_s ne '') && ($FlsJobErrorNotificationTempPFUsrB_s ne ''))  &&
            ($FlsJobErrorNotificationTempPFUsrA_s ne $FlsJobErrorNotificationTempPFUsrB_s))                 ||
            ((($FlsJobErrorNotificationTempDFUsrA_s ne '') && ($FlsJobErrorNotificationTempDFUsrB_s ne '')) &&
             ($FlsJobErrorNotificationTempDFUsrA_s ne $FlsJobErrorNotificationTempDFUsrB_s)))
        {
            conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   The parameter FlsJobErrorNotification has different configuration values!\n" .
                "#   Please check all instances and make sure the settings are identical!\n".
                "#\n");
        }

        # Check the content of the already cross - checked parameter 'FlsRbBlankCheckApi'
        if($flsGeneralChecked_ph->{'FlsRbBlankCheckApi'} eq 'TRUE')
        {
            # Add the uC specific function of the device table
            $FlsRbBlankCheckFunctionTemp_s = $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbBlankCheckFunction};
        }
        else
        {
            # Add the NULL_PTR
            $FlsRbBlankCheckFunctionTemp_s = 'NULL_PTR';
        }
        $Fls_ProgDescriptors_s .= "\n/* MISRA RULE 16.4 VIOLATION: This is not a function, declaration, hence no parameter identifiers necessary */";
        $Fls_ProgDescriptors_s .= "\n    " . $FlsRbBlankCheckFunctionTemp_s .
                                  "\n};" .
                                  "\n\n";


        # Check configured device type
        CheckConfigurationTag('FlsRbDeviceType', $FlsRbDeviceTypeTemp_s,
                              $FlsConfigKeyTemp_s, $FlsFileRefTemp_s, '-', 'DeviceType', $Fls_DevTable_Ucsp_h);

        # Check configured base address with device table
        CheckConfigurationTag('FlsBaseAddress', $FlsBaseAddressTemp_s,
                              $FlsConfigKeyTemp_s, $FlsFileRefTemp_s, $FlsRbDeviceTypeTemp_s, 'Sector', $Fls_DevTable_Ucsp_h);

        if(defined($flsGeneral_ph->{'FlsRbHclk'}->{content}) &&
           ($flsGeneral_ph->{'FlsRbHclk'}->{content} ne " ") && ($flsGeneral_ph->{'FlsRbHclk'}->{content} ne "") &&
           ($flsGeneral_ph->{'FlsRbHclk'}->{content} ne "-"))
        {
            # Increment number of entries to check
            $numHclkConfToCheck_s++;

            # Save currently configured FlsRbHclk
            $flsHclkTemp[$numHclkConfToCheck_s] = $flsGeneral_ph->{'FlsRbHclk'}->{content};
        }
		if(defined($flsGeneral_ph->{'FlsRbP1xSupportOlderDevice'}->{content}) &&
           ($flsGeneral_ph->{'FlsRbP1xSupportOlderDevice'}->{content} ne " ") && ($flsGeneral_ph->{'FlsRbP1xSupportOlderDevice'}->{content} ne "") &&
           ($flsGeneral_ph->{'FlsRbP1xSupportOlderDevice'}->{content} ne "-"))
        {
            # Save currently configured FlsRbP1xSupportOlderDevice
            $FlsRbOlderSupport = 1;
			$FlsRbOlderSupport_temp = $flsGeneral_ph->{'FlsRbP1xSupportOlderDevice'}->{content};
        }
		if(defined($flsGeneral_ph->{'FlsRbLibRamAddr'}->{content}) &&
           ($flsGeneral_ph->{'FlsRbLibRamAddr'}->{content} ne " ") && ($flsGeneral_ph->{'FlsRbLibRamAddr'}->{content} ne "") &&
           ($flsGeneral_ph->{'FlsRbLibRamAddr'}->{content} ne "-"))
        {
            # Increment number of entries to check
            $numRamAddrConfToCheck_s++;

            # Save currently configured FlsRbLibRamAddr
            $flsRamAddrTemp[$numRamAddrConfToCheck_s] = Fls_Dez2Hex($flsGeneral_ph->{'FlsRbLibRamAddr'}->{content});
        }
        # Check if the current device has a configured Job End notification
        if((!exists $FlsJobEndNotificationTemp_h{ $FlsJobEndNotificationTemp_s }) &&
           ($FlsJobEndNotificationTemp_s ne 'NULL_PTR'))
        {
            # Add dummy value to hash for next run
            $FlsJobEndNotificationTemp_h { $FlsJobEndNotificationTemp_s } = 1;

            # Erase the '&'
            $FlsJobEndNotificationTemp_s =~ s/\&//;

            # Add the LLD config
            $Fls_Externals_s .= sprintf "extern void %s(void);\n", $FlsJobEndNotificationTemp_s;
        }

        # Check if the current device has a configured Job Error notification
        if((!exists $FlsJobErrorNotificationTemp_h{ $FlsJobErrorNotificationTemp_s }) &&
           ($FlsJobErrorNotificationTemp_s ne 'NULL_PTR'))
        {
            # Add dummy value to hash for next run
            $FlsJobErrorNotificationTemp_h { $FlsJobErrorNotificationTemp_s } = 1;

            # Erase the '&'
            $FlsJobErrorNotificationTemp_s =~ s/\&//;

            # Add the LLD config
            $Fls_Externals_s .= sprintf "extern void %s(void);\n", $FlsJobErrorNotificationTemp_s;
        }

        # Add separator if more than one instance is configured
        if($cntInstances_s > 0)
        {
            # Add separator to global string
            $FlsDeviceTypes_s .= "\n * ---------------------------------------------------------------------------------------------------------------------\n * ";
        }

        # Update the sector descriptor
        $Fls_SectorDescriptors_s .= "/* Structure for flashable sectors and its description */\n" .
                                    "/* MISRA RULE 8.8 VIOLATION: This is no function declaration but a variable only with an external linkage */\n" .
                                    "const Fls_SectorDescriptor_tst"." $FlsRbDeviceTypeTemp_s"."_SecDescr_cast [] =\n" .
                                    "{";

        # Loop through configured sectors ('FlsSectorList' -> 'FlsSector' * x)
        foreach my $Sector (@{$flsSector_poah})
        {
            $FlsSectorKeyTemp_s = $$Sector{'FlsSector__KEY'}->{content};

            if($FlsConfigKeyTemp_s ne 'FlsTICoronaOnGladiator_DF')
            {
            	$FlsSectorStartaddressTemp_s = Fls_Dez2Hex(ExitOnNotDefined($$Sector{'FlsSectorStartaddress'}->{content},
                                                       'FlsSectorStartaddress', $FlsConfigKeyTemp_s, $FlsFileRefTemp_s));

	            if($FlsBaseSectorStartaddressTemp_s eq '')
	            {
	                $FlsBaseSectorStartaddressTemp_s = hex(Fls_Dez2Hex($FlsSectorStartaddressTemp_s));
	            }

	            $FlsSectorSizeTemp_s = Fls_Dez2Hex(ExitOnNotDefined($$Sector{'FlsSectorSize'}->{content},
	                                                       'FlsSectorSize', $FlsConfigKeyTemp_s, $FlsFileRefTemp_s));

	            $FlsNumberOfSectorsTemp_s = ExitOnNotDefined($$Sector{'FlsNumberOfSectors'}->{content},
	                                                       'FlsNumberOfSectors', $FlsConfigKeyTemp_s, $FlsFileRefTemp_s);

	            $FlsPageSizeTemp_s = $$Sector{'FlsPageSize'}->{content};

	            if((!defined($FlsPageSizeTemp_s)) ||
	               ($FlsPageSizeTemp_s eq "") || ($FlsPageSizeTemp_s eq " ") || ($FlsPageSizeTemp_s eq "-"))
                {
	                $FlsPageSizeTemp_s = $Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{'FlsSectorList'}->{'FlsPageSize'}->[0];
                }
            }
            else
            {
            	$FlsSectorStartaddressTemp_s = Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}
                                                                                  {'FlsSectorList'}->{'FlsSectorStartaddress'}->[$CntTemp]);

	            if($FlsBaseSectorStartaddressTemp_s eq '')
	            {
	                $FlsBaseSectorStartaddressTemp_s = $FlsSectorStartaddressTemp_s;
	            }

	            $FlsSectorSizeTemp_s = Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}
                                                                                  {'FlsSectorList'}->{'FlsSectorSize'}->[$CntTemp]);

	            $FlsNumberOfSectorsTemp_s = $Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}
                                                                                  {'FlsSectorList'}->{'FlsNumberOfSectors'}->[$CntTemp];

	            $FlsPageSizeTemp_s = $$Sector{'FlsPageSize'}->{content};

	            if((!defined($FlsPageSizeTemp_s)) ||
	               ($FlsPageSizeTemp_s eq "") || ($FlsPageSizeTemp_s eq " ") || ($FlsPageSizeTemp_s eq "-"))
                {
	                $FlsPageSizeTemp_s = $Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{'FlsSectorList'}->{'FlsPageSize'}->[0];
                }
            }


            # Check configured start addresses
            CheckConfigurationTag('FlsSectorStartaddress', $FlsSectorStartaddressTemp_s,
                                  $FlsSectorKeyTemp_s, $FlsFileRefTemp_s, $FlsRbDeviceTypeTemp_s, 'SectorList',$Fls_DevTable_Ucsp_h);

            # Check configured sector size
            CheckConfigurationTag('FlsSectorSize', $FlsSectorSizeTemp_s,
                                  $FlsSectorKeyTemp_s, $FlsFileRefTemp_s, $FlsRbDeviceTypeTemp_s, 'SectorList',$Fls_DevTable_Ucsp_h);

            # Check configured page size
            CheckConfigurationTag('FlsPageSize', $FlsPageSizeTemp_s,
                                  $FlsSectorKeyTemp_s, $FlsFileRefTemp_s, $FlsRbDeviceTypeTemp_s, 'SectorList',$Fls_DevTable_Ucsp_h);

            # Check configured number of sectors
            CheckConfigurationTag('FlsNumberOfSectors', $FlsNumberOfSectorsTemp_s,
                                  $FlsSectorKeyTemp_s, $FlsFileRefTemp_s, $FlsRbDeviceTypeTemp_s, 'SectorList',$Fls_DevTable_Ucsp_h);

            $FlsSectorSizeDezTemp_s = hex(Fls_Dez2Hex($FlsSectorSizeTemp_s));

            # Check if the number of sectors * size of each configured sectors == Total size
            $FlsCalcTotalSizeTemp_s = ($FlsCalcTotalSizeTemp_s + ($FlsSectorSizeDezTemp_s * $FlsNumberOfSectorsTemp_s));

            if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSMPC56XX_LPD_PFLASH0') && ($FlsSectorStartaddressLpdPF0Temp_s == 0))
            {
                $FlsSectorStartaddressLpdPF0Temp_s = hex(Fls_Dez2Hex($FlsSectorStartaddressTemp_s));
            }

            if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSMPC56XX_LPD_PFLASH1') && ($FlsSectorStartaddressLpdPF1Temp_s == 0))
            {
                $FlsSectorStartaddressLpdPF1Temp_s = hex(Fls_Dez2Hex($FlsSectorStartaddressTemp_s));
            }

			if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSSPC56XL_70XX_PFLASH0') && ($FlsSectorStartaddressSpcPF0Temp_s == 0))
            {
                $FlsSectorStartaddressSpcPF0Temp_s = hex(Fls_Dez2Hex($FlsSectorStartaddressTemp_s));
            }

            if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSSPC56XL_70XX_PFLASH1') && ($FlsSectorStartaddressSpcPF1Temp_s == 0))
            {
                $FlsSectorStartaddressSpcPF1Temp_s = hex(Fls_Dez2Hex($FlsSectorStartaddressTemp_s));
            }

		    $FlsUserSectorStartAdrTemp_s   = hex(Fls_Dez2Hex($FlsSectorStartaddressTemp_s));
            $FlsDevTabBaseAdrTemp_s        = hex(Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{'FlsBaseAddress'}));
            $FlsDevTabTotalSizeTemp_s      = hex(Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{'FlsTotalSize'}));

            # Add infos that might not be available for all uC types - Number of physical sectors
            if(($cpu_type eq 'MCU_RB_V850FX4_512K') || ($cpu_type eq 'MCU_RB_V850FX4_768K') ||
               ($cpu_type eq 'MCU_RB_V850FX4_1M')   || ($cpu_type eq 'MCU_RB_V850FX4_1_5M'))
            {
                $FlsNumberOfPhysSectorsTemp_s += $FlsNumberOfSectorsTemp_s;
            }

            # Add infos that might not be available for all uC types - Number of physical sectors
            if(($cpu_type eq 'MCU_RB_V850R1X_256K') || ($cpu_type eq 'MCU_RB_V850R1X_512K') ||
	       	   ($cpu_type eq 'MCU_RB_V850R1X_1M'))
            {
                $FlsNumberOfPhysSectorsTemp_s += $FlsNumberOfSectorsTemp_s;
            }

            # Generate sector number offset only for JDP and MPC machine types
            if(($cpu_type eq 'MCU_RB_JDP_UC1_DEV1') || ($cpu_type eq 'MCU_RB_JDP_UC1_DEV2') ||
               ($cpu_type eq 'MCU_RB_JDP_UC1_DEV3') || ($cpu_type eq 'MCU_RB_ST_UC1_DEV3PLUS_C1') ||
               ($cpu_type eq 'MCU_RB_JDP_UC1_DEV4') || ($cpu_type eq 'MCU_RB_MPC56XX_LPD') ||
			   ($cpu_type eq 'MCU_RB_MPC56XX_KOMODO') || ($cpu_type eq 'MCU_RB_MPC56XX_BOLERO') ||
			   ($cpu_type eq 'MCU_RB_SPC56XL_70XX'))

			{
                if($cpu_type eq 'MCU_RB_MPC56XX_LPD')
                {
                    if($SectFound != 1)
                    {
                        if(($FlsUserSectorStartAdrTemp_s >= hex(Fls_Dez2Hex(0x00080000))) &&
                           ($FlsUserSectorStartAdrTemp_s < hex(Fls_Dez2Hex(0x000C0000))))
                        {
                            $FlsSectorNumOffsetTemp_s = 0;
                            $SectFound = 1;
                        }
                        elsif(($FlsUserSectorStartAdrTemp_s >= hex(Fls_Dez2Hex(0x000C0000))) &&
                              ($FlsUserSectorStartAdrTemp_s < hex(Fls_Dez2Hex(0x00100000))))
                        {
                            $FlsSectorNumOffsetTemp_s = 1;
                            $SectFound = 1;
                        }
                    }
                }

				if($cpu_type eq 'MCU_RB_SPC56XL_70XX')
                {
                    if($SectFound != 1)
                    {
                        if(($FlsUserSectorStartAdrTemp_s >= hex(Fls_Dez2Hex(0x00080000))) &&
                           ($FlsUserSectorStartAdrTemp_s < hex(Fls_Dez2Hex(0x000C0000))))
                        {
                            $FlsSectorNumOffsetTemp_s = 0;
                            $SectFound = 1;
                        }
                        elsif(($FlsUserSectorStartAdrTemp_s >= hex(Fls_Dez2Hex(0x000C0000))) &&
                              ($FlsUserSectorStartAdrTemp_s < hex(Fls_Dez2Hex(0x00100000))))
                        {
                            $FlsSectorNumOffsetTemp_s = 1;
                            $SectFound = 1;
                        }
						elsif(($FlsUserSectorStartAdrTemp_s >= hex(Fls_Dez2Hex(0x00100000))) &&
                              ($FlsUserSectorStartAdrTemp_s < hex(Fls_Dez2Hex(0x00140000))))
                        {
                            $FlsSectorNumOffsetTemp_s = 2;
                            $SectFound = 1;
                        }
						elsif(($FlsUserSectorStartAdrTemp_s >= hex(Fls_Dez2Hex(0x00140000))) &&
                              ($FlsUserSectorStartAdrTemp_s < hex(Fls_Dez2Hex(0x00180000))))
                        {
                            $FlsSectorNumOffsetTemp_s = 3;
                            $SectFound = 1;
                        }
						elsif(($FlsUserSectorStartAdrTemp_s >= hex(Fls_Dez2Hex(0x00180000))) &&
                              ($FlsUserSectorStartAdrTemp_s < hex(Fls_Dez2Hex(0x001C0000))))
                        {
                            $FlsSectorNumOffsetTemp_s = 4;
                            $SectFound = 1;
                        }
						elsif(($FlsUserSectorStartAdrTemp_s >= hex(Fls_Dez2Hex(0x001C0000))) &&
                              ($FlsUserSectorStartAdrTemp_s < hex(Fls_Dez2Hex(0x00200000))))
                        {
                            $FlsSectorNumOffsetTemp_s = 5;
                            $SectFound = 1;
                        }

                    }
                }

                # Check if the end of sector list is already reached
                if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{'FlsSectorList'}->{'FlsNumberOfSectors'}->[$CntTemp]))
                {
                    # Update number of sectors for every sector list
                    my $FlsDevTabNumOfSectorsTemp_s   = hex(Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}
                                                                            {'FlsSectorList'}->{'FlsNumberOfSectors'}->[$CntTemp]));

                    # Perform iteration for calculating sector offset only once per device
                    while(($FlsUserSectorStartAdrTemp_s >= $FlsDevTabBaseAdrTemp_s) &&
                          ($FlsUserSectorStartAdrTemp_s < ($FlsDevTabBaseAdrTemp_s + $FlsDevTabTotalSizeTemp_s)) &&
                                                                                              ($SectFound != 1))
                    {
                         # Loop through all the sector list
                         for($ctnumLogSector = 0; $ctnumLogSector < $FlsDevTabNumOfSectorsTemp_s; $ctnumLogSector++)
                         {
                             # Update sector start address for every sector list
                             $FlsDevTabSectorStartAdrTemp_s = hex(Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}
                                                                                  {'FlsSectorList'}->{'FlsSectorStartaddress'}->[$CntTemp]));
                             # Update sector size for every sector list
                             $FlsDevTabSectorSizeTemp_s     = hex(Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}
                                                                                  {'FlsSectorList'}->{'FlsSectorSize'}->[$CntTemp]));
                             # Update number of sectors for every sector list
                             $FlsDevTabNumOfSectorsTemp_s   = hex(Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}
                                                                                  {'FlsSectorList'}->{'FlsNumberOfSectors'}->[$CntTemp]));

                             # Skip the search if the sector found already
                             if($SectFound != 1)
                             {
                                 if($FlsUserSectorStartAdrTemp_s >= $FlsDevTabSectorStartAdrTemp_s +
                                                                   ($FlsDevTabNumOfSectorsTemp_s * $FlsDevTabSectorSizeTemp_s))
                                 {
                                     $ctSector += $FlsDevTabNumOfSectorsTemp_s;
                                     $CntTemp++;
                                     $ctnumLogSector = -1;
                                 }
                                 else
                                 {
                                     if($FlsUserSectorStartAdrTemp_s >= $FlsDevTabSectorStartAdrTemp_s +
                                                                       ($ctnumLogSector * $FlsDevTabSectorSizeTemp_s))
                                     {
                                         # Calculate the final sector offset number
                                         $FlsSectorNumOffsetTemp_s = $ctSector + $ctnumLogSector;

                                         # Indicate when the matching sector is found
                                         if($FlsUserSectorStartAdrTemp_s <= $FlsDevTabSectorStartAdrTemp_s +
                                                                           ($ctnumLogSector * $FlsDevTabSectorSizeTemp_s))
                                         {
                                            $SectFound = 1;
                                         }
                                     }
                                 }
                             }
                         }

                         # Increment to the next sector list
                         $CntTemp++;
                     }
                }
            }

            # Add currently evaluted  key and its configuration for report generation
            $FlsDeviceTypes_s .=    "EVALUATED CONFIGURATION KEY (SHORT NAME): ". $FlsConfigKeyTemp_s . "\n";
            $FlsDeviceTypes_s .= " * FILE REF:                                 ". $FlsFileRefTemp_s . "\n";
            $FlsDeviceTypes_s .= " *  FLS_RB_DEVICE_TYPE:        ". $FlsRbDeviceTypeTemp_s . "\n";
            $FlsDeviceTypes_s .= " *  FLS_SECTOR_NUMBER_OFFSET:  ". $FlsSectorNumOffsetTemp_s . "\n";
            $FlsDeviceTypes_s .= " *  FLS_TOTAL_SIZE:            ". $FlsCalcTotalSizeTemp_s. "\n";

            # Add currently evaluted  sector key and its configuration
            $FlsDeviceTypes_s .= " *  FLS_SECTOR_KEY:     " . $FlsSectorKeyTemp_s . "\n";
            $FlsDeviceTypes_s .= " *  FLS_SECTOR_START_ADDRESS: ". $FlsSectorStartaddressTemp_s . "\n";
            $FlsDeviceTypes_s .= " *  FLS_SECTOR_SIZE:          ". $FlsSectorSizeTemp_s . "\n";
            $FlsDeviceTypes_s .= " *  FLS_PAGE_SIZE:            ". $FlsPageSizeTemp_s . "\n";
            $FlsDeviceTypes_s .= " *  FLS_NUMBER_OF_SECTORS:    ". $FlsNumberOfSectorsTemp_s . "\n";

            # Check for the maximum page size within all configured devices
            if($FlsPageSizeTemp_s > $Fls_Rb_PageSizeMax)
            {
                $Fls_Rb_PageSizeMax = $FlsPageSizeTemp_s;
            }

			# Check if the machine type is V850R1x
			if(($cpu_type eq 'MCU_RB_V850R1X_256K') || ($cpu_type eq 'MCU_RB_V850R1X_512K') ||
	           ($cpu_type eq 'MCU_RB_V850R1X_1M'))
			{
				# If the device type is Data flash or crash data then set the Maximum page size as 16
				# Because burst programming is possible for 16Bytes.
				if(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSV850R1X_DFLASH') ||
                   ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSV850R1X_CRASHDATA'))
				{
                    $Fls_Rb_PageSizeMax = 16;

                    # data flash configuration
                    $Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-44s %-15s", '#define',
                                            $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDFDefine},
                                            '/* Data Flash type configured */';
				}
			}

			if(($cpu_type eq 'MCU_RB_V850FX4_512K') || ($cpu_type eq 'MCU_RB_V850FX4_768K') ||
               ($cpu_type eq 'MCU_RB_V850FX4_1M')   || ($cpu_type eq 'MCU_RB_V850FX4_1_5M'))
            {
                # If the device type is PFLASH, Set Maximum page size is 16
                if(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSV850FX4_PFLASH'))
                {
                    $Fls_Rb_PageSizeMax = 16;
                }
            }


            $Fls_SectorDescriptors_s .=                     "\n    {";
            $Fls_SectorDescriptors_s .= sprintf("%-40s %s", "\n        $FlsNumberOfSectorsTemp_s,", "/* Number of identical sectors */");
            $Fls_SectorDescriptors_s .= sprintf("%-40s %s", "\n        $FlsPageSizeTemp_s,", "/* Page size */");
            $Fls_SectorDescriptors_s .= sprintf("%-40s %s", "\n        $FlsSectorSizeTemp_s,", "/* Sector size */");
            $Fls_SectorDescriptors_s .= sprintf("%-40s %s", "\n        $FlsSectorStartaddressTemp_s", "/* Sector start address */");
            $Fls_SectorDescriptors_s .=                     "\n    },";


            $CntTemp++;
        }

        # Generate defines for sector base address required to be used with FEE 3.1
        if(defined($FlsSectorStartaddressTemp_s))
        {
            if($Fls_DevTable_Ucsp_h-> {$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSSQF_FLASH')
            {
                $Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS' . 'SQF' . '_SEC_START' . $cntInstances_s,
                                            $FlsSectorStartaddressTemp_s,
                                            "/* Sector Base address  for SQF Device " . $cntInstances_s . "*/";
            }
        }

        # Check if multiple users have configured the same memory address areas in Zynq
        # This combination of Overlapping address areas across multiple users should be avoided
        # in order to avoid problems due to Read-While-Write areas turning up!!!
        # Only incase of Zynq there is possibility that multiple users can share the same address space
        if($cpu_type eq 'MCU_RB_EXT_SPN_QSPIFLASH')
        {
            # Calculate the sector number from the sector start address configured seperately for each user
            $FlsSqfSectorNumberTemp_s = (hex(Fls_Dez2Hex($FlsSectorStartaddressTemp_s)) / hex(Fls_Dez2Hex(0x10000)));

            # Calculate the number of contiguous sectors configured for each user
            $FlsSqfNumberofSectorsTemp_s = $FlsNumberOfSectorsTemp_s;

            # Collect the sector numbers of all the users configured seperately one by one into the sector number array list
            for($FlsSqfCnt = 0; $FlsSqfCnt < $FlsSqfNumberofSectorsTemp_s; $FlsSqfCnt++)
            {
                # After filling out the sector list with number of sectors configured for one user, increment the array index
                # accordingly so that the next set of sector number list pertaining to the next user can be filled in.
                # Repeat the same process untill all the configured users are done!
                $FlsSqfSectorNumberlist_s[$FlsSqfCnt + $FlsSqfCntTemp] = $FlsSqfSectorNumberTemp_s;
                $FlsSqfSectorNumberTemp_s++;
            }

            # Keep track of the current index position in order to fill in the
            # next user's sector number list at the end of current user index list
            $FlsSqfCntTemp += $FlsSqfCnt;
        }

        # Reset the sector count for the next device type
        $ctSector = 0;
        $CntTemp = 0;

        # Exit with error if the user configured FlsTotalSize is greater than the total sector size calculated through sector list
        if(hex(Fls_Dez2Hex($FlsCalcTotalSizeTemp_s)) > hex(Fls_Dez2Hex($FlsTotalSizeTemp_s)))
        {
            # The configured parameter value is not supported
            conf_process::Exit(
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . "\n" .
                    "#\n" .
                    "#   The configuration of the FlsTotalSize ($FlsCalcTotalSizeTemp_s) \n" .
                    "#   is configured contrary to the target specification ($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{'FlsTotalSize'})!\n" .
                    "#   Please change your configuration!\n" .
                    "#\n" .
                    "#\n");
        }

        if((hex(Fls_Dez2Hex($FlsBaseSectorStartaddressTemp_s)) < $FlsDevTabBaseAdrTemp_s) ||
           ((hex(Fls_Dez2Hex($FlsBaseSectorStartaddressTemp_s)) + $FlsCalcTotalSizeTemp_s) > ($FlsDevTabBaseAdrTemp_s + $FlsDevTabTotalSizeTemp_s)))
        {
            # Check if the user configured sector addresses are with in the supported specified sector boundary limits
            conf_process::Exit(
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . "\n" .
                    "#\n" .
                    "#   One or more sector(s) is/are configured contrary to the target specification. Sector address details corresponding to the device type " . $FlsRbDeviceTypeTemp_s . "\n" .
                    "#    are out of bounds. It is necessary to ensure that the Sector Start address and Total sector size is as per the target specification limit!\n" .
                    "#   Please change your configuration!\n" .
                    "#\n" .
                    "#\n");
        }

        # Reset the Base sector start address for the next device type
        $FlsBaseSectorStartaddressTemp_s = '';


        # Add the currently configured device configuration to the ConfigTypes
        $Fls_ConfigTypesDescriptors_s .=                     "\n    {";
        $Fls_ConfigTypesDescriptors_s .= sprintf("%-40s %s", "\n        $FlsRbDeviceTypeTemp_s,", "/* Device type */");
        $Fls_ConfigTypesDescriptors_s .= sprintf("%-40s %s", "\n        " . Fls_Dez2Hex($FlsSectorNumOffsetTemp_s) . ",", "/* Sector number offset only for JDP and MPC devices */");
        $Fls_ConfigTypesDescriptors_s .= sprintf("%-40s %s", "\n        " . Fls_Dez2Hex($FlsCalcTotalSizeTemp_s) . ",", "/* Total size in bytes */");
        $Fls_ConfigTypesDescriptors_s .= sprintf("%-40s %s", "\n        $Fls_Erased_ValueTemp_s,", "/* Erase pattern */");
        $Fls_ConfigTypesDescriptors_s .=                     "\n        &$FlsRbDeviceTypeTemp_s" . "_SecDescr_cast[0],";
        $Fls_ConfigTypesDescriptors_s .=                     "\n        &$FlsRbDeviceTypeTemp_s" . "_ProgDescr_cst,";
        $Fls_ConfigTypesDescriptors_s .=                     "\n        &$FlsRbDeviceTypeTemp_s" . "_ConfDescr_cst";


        # Check if the current device is the last device
        if($cntInstances_s < ($Fls_NumDevices-1))
        {
            # Prepare the addition of another config type with a comma as a separator
            $Fls_ConfigTypesDescriptors_s .= "\n    },";
        }
        else
        {
            # Finish the config types
            $Fls_ConfigTypesDescriptors_s .= "\n    }";
        }

        # Generate defines for total sector size required to be used with FEE 3.1
        if($FlsCalcTotalSizeTemp_s > 0)
        {
            if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSSQF_FLASH')
            {
                $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS' . 'SQF' . '_SEC_TOTAL_SIZE' . $cntInstances_s,
                                Fls_Dez2Hex($FlsCalcTotalSizeTemp_s),
                                "/* Total sector size for SQF device " . $cntInstances_s . "*/";
            }
        }

        if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSMPC56XX_LPD_PFLASH0') && ($FlsCalcTotalSizeLpdPF0Temp_s == 0))
        {
            $FlsCalcTotalSizeLpdPF0Temp_s = hex(Fls_Dez2Hex($FlsCalcTotalSizeTemp_s));
        }

        if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSMPC56XX_LPD_PFLASH1') && ($FlsCalcTotalSizeLpdPF1Temp_s == 0))
        {
            $FlsCalcTotalSizeLpdPF1Temp_s = hex(Fls_Dez2Hex($FlsCalcTotalSizeTemp_s));
        }
		if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSSPC56XL_70XX_PFLASH0') && ($FlsCalcTotalSizeLpdPF0Temp_s == 0))
        {
            $FlsCalcTotalSizeLpdPF0Temp_s = hex(Fls_Dez2Hex($FlsCalcTotalSizeTemp_s));
        }

        if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSSPC56XL_70XX_PFLASH1') && ($FlsCalcTotalSizeLpdPF1Temp_s == 0))
        {
            $FlsCalcTotalSizeLpdPF1Temp_s = hex(Fls_Dez2Hex($FlsCalcTotalSizeTemp_s));
        }

		# Reset the calculated Totalsize value computed for one user
        $FlsCalcTotalSizeTemp_s = 0;

        # Update the sector descriptor
        $Fls_SectorDescriptors_s .= "\n    {".
                                    "\n        0, 0, 0, 0" .
                                    "\n    }" .
                                    "\n};\n\n";

        # Add currently evaluted  function configuration
        $FlsDeviceTypes_s .= " *  FLS_JOBENDNOTIFICATION:    ". $FlsJobEndNotificationTemp_s . "\n";
        $FlsDeviceTypes_s .= " *  FLS_JOBERRORNOTIFICATION:  ". $FlsJobErrorNotificationTemp_s . "\n";
        $FlsDeviceTypes_s .= " *  FLS_RB_PROGRAM_FUNCTION:   ". $FlsRbProgramFunctionTemp_s . "\n";
        $FlsDeviceTypes_s .= " *  FLS_RB_READ_FUNCTION:      ". $FlsRbReadFunctionTemp_s . "\n";
        $FlsDeviceTypes_s .= " *  FLS_RB_ERASE_FUNCTION:     ". $FlsRbEraseFunctionTemp_s . "\n";
        $FlsDeviceTypes_s .= " *  FLS_RB_COMPARE_FUNCTION:   ". $FlsRbCompareFunctionTemp_s . "\n";
        $FlsDeviceTypes_s .= " *  FLS_RB_INIT_FUNCTION:      ". $FlsRbInitFunctionTemp_s . "\n";
        $FlsDeviceTypes_s .= " *  FLS_RB_BLANKCHECK_FUNCTION: ". $FlsRbBlankCheckFunctionTemp_s;

        # Reset the flag to compute offset sector number for next device type
        $SectFound = 0;

        if(($cpu_type eq 'MCU_RB_TI_GLADIATOR') || ($cpu_type eq 'MCU_RB_TI_CARINA') ||
           ($cpu_type eq 'MCU_RB_TI_CAPELLA'))
        {
            # Check whether the configured Hclks are unique or not
            CheckIntegerConsistency(\@flsHclkTemp, ($numHclkConfToCheck_s + 1), $nameAction_s, 'FlsRbHclk');

            # Generate EWAIT state define for EEPROM Bank - TI devices only
            # Generate a warning message when FlsRbHclk is configured a value other 112Mhz
            if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSTI_DFLASH') && defined($flsHclkTemp[$cntInstances_s]))
            {
                if($flsHclkTemp[$cntInstances_s] > 135)
                {
                    $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_EEP_EWAIT_STATES',
                                            '3',
                                            "/* EWAIT states for EEPROM Bank of TI Flash */";
                }
                else
                {
                    $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_EEP_EWAIT_STATES',
                                            '2',
                                            "/* EWAIT states for EEPROM Bank of TI Flash */";
                }
            }

            # Generation of RWAIT state settings only necessary for PFLASH0/1 users of TI devices
			if($FlsRbDeviceTypeTemp_s ne 'RBA_FLSTI_DFLASH')
			{
                # Generate RWAIT state define for MAIN Bank (PF0) - TI devices only
                if(defined($flsHclkTemp[$cntInstances_s]))
                {
					if($flsHclkTemp[$cntInstances_s] > 135)
					{
						$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_MAIN_RWAIT_STATES',
													'3',
													"/* RWAIT states for MAIN Bank of TI Flash */";
					}
					else
					{
						$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_MAIN_RWAIT_STATES',
													'2',
													"/* RWAIT states for MAIN Bank of TI Flash */";
					}
				}
			}
        }
        elsif($cpu_type eq 'MCU_RB_TI_CORONA')
        {
            # Check whether the configured Hclks are unique or not
            CheckIntegerConsistency(\@flsHclkTemp, ($numHclkConfToCheck_s + 1), $nameAction_s, 'FlsRbHclk');

            # Generate EWAIT state define for EEPROM Bank - TI devices only
            if($FlsRbDeviceTypeTemp_s eq 'RBA_FLSTI_DFLASH')
            {
                # Generate a warning message when FlsRbHclk is configured a value other 112Mhz
                if(defined($flsHclkTemp[$cntInstances_s]))
                {
                    if($flsHclkTemp[$cntInstances_s] > 33)
                    {
                        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_EEP_EWAIT_STATES',
                                                '2',
                                                "/* EWAIT states for EEPROM Bank of TI Flash */";

                    }
                    elsif($flsHclkTemp[$cntInstances_s] > 16)
                    {
                        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_EEP_EWAIT_STATES',
                                                '1',
                                                "/* EWAIT states for EEPROM Bank of TI Flash */";
                    }
                    else
                    {
                        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_EEP_EWAIT_STATES',
                                                '0',
                                                "/* EWAIT states for EEPROM Bank of TI Flash */";
                    }
                }
            }
			elsif($FlsRbDeviceTypeTemp_s eq 'RBA_FLSTI_PFLASH0')
            {
			    $Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_MAIN_RWAIT_STATES',
				                                                          '0',
						                                                  "/* RWAIT states for MAIN Bank of TI Flash */";
            }
        }
        elsif(($cpu_type eq 'MCU_RB_V850R1X_256K') || ($cpu_type eq 'MCU_RB_V850R1X_512K') ||
	          ($cpu_type eq 'MCU_RB_V850R1X_1M'))
        {
		   # Generate base address and num of sectors defines for EEPROM only
		   if($FlsTempCnt == 0)
		   {
                $Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850R1X_DFLASH_BASE',
                                       Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{RBA_FLSV850R1X_DFLASH}{FlsBaseAddress}),
                                       "/* Base address for V850R1X DFlash (equal to DFLASH0 Sector base address)" . "*/";

				$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_V850R1X_MAX_BYTE_DF_WRITE',
                                       Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbLldMaxWriteDf}).'uL',
                                       "/* Maximum number of bytes written in one Lld call of main function for Dflash user" . "*/";

				$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850R1X_DFLASH_SEC_NUM',
                                       Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbLldSecSizeDf}),
                                       "/* Total number of sectors supported for Dflash" . "*/";

                $FlsTempCnt++;

                # Variable to update if only Dflash is configured by user. This is required to set the Pflash macro to false state
                $FlsDflash = 1;
		   }

		   if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSV850R1X_PFLASH0') || ($FlsRbDeviceTypeTemp_s eq 'RBA_FLSV850R1X_PFLASH1'))
		   {
                # Generate base address defines for PFlash0 and PFlash1
                if($FlsTempCnt == 1)
                {
			        $Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850R1x_PFLASH',
                                            'TRUE',
                                            "/* Definition for Pflash configuration" . "*/";

                    $Fls_LLD_Defines_s .= sprintf "\n%-7s %-27s %-16s %s", '#define', 'RBA_FLSV850R1X_PFLASH0_BLK1_BASE',
                                            Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbPf0Blk1BaseAddress}).'uL',
                                            "/* Base address for V850R1X PFlash0, from where the sector size differs" . "*/";
				    $FlsTempCnt++;

				    $FlsDflash = 0;
			    }
           }

		   $flsRbWriteMaxBytes[$TempCntIdx] = $Fls_MaxWriteFastModeTemp_s;
		   $flsRbReadMaxBytes[$TempCntIdx] = $Fls_MaxReadFastModeTemp_s;
        }
        elsif(($cpu_type eq 'MCU_RB_V850FX4_512K') || ($cpu_type eq 'MCU_RB_V850FX4_768K') ||
              ($cpu_type eq 'MCU_RB_V850FX4_1M')   || ($cpu_type eq 'MCU_RB_V850FX4_1_5M'))
        {
            if($FlsRbDeviceTypeTemp_s eq 'RBA_FLSV850FX4_DFLASH')
            {
                $Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850xx4_DFLASH_USER',
                                            "/* Definition for Dflash configuration" . "*/";

                $Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850XX4_DFLASH_BASE',
                                            Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{FlsBaseAddress}),
                                            "/* Base address for V850xx4 DFlash (equal to Sector base address of DFLASH) */";

                $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850XX4_DFLASH_SEC_SIZE',
                                            Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{FlsSectorList}->{FlsSectorSize}->[0]),
                                            "/* Physical sector size of V850xx4 - DFlash */";

                $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850XX4_DFLASH_SEC_NUM',
                                            $FlsNumberOfPhysSectorsTemp_s,
                                            "/* Number of physical sectors for V850xx4 - DFlash */";
            }

            if($FlsRbDeviceTypeTemp_s eq 'RBA_FLSV850FX4_PFLASH')
            {
                $Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850xx4_PFLASH_USER',
                                            "/* Definition for Pflash configuration" . "*/";

                $Fls_LLD_Defines_s .= sprintf "\n%-7s %-27s %-16s %s", '#define', 'RBA_FLSV850FX4_PFLASH_BASE',
                                            Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{FlsBaseAddress}),
                                            "/* Base address for V850xx4 PFlash, from where the sector size differs" . "*/";

                $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850XX4_PFLASH_SEC_SIZE',
                                            Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{FlsSectorList}->{FlsSectorSize}->[0]),
                                            "/* Physical sector size of V850xx4 - PFlash */";

                $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850XX4_PFLASH_SEC_NUM',
                                            $Fls_DevTable_Ucsp_h->{$cpu_type}{$FlsRbDeviceTypeTemp_s}{FlsSectorList}->{FlsNumberOfSectors}->[0],
                                            "/* Number of physical sectors for V850xx4 - PFlash */";

                if($numRamAddrConfToCheck_s >= 0)
                {
                    # Add the configuration parameter
                    $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850FX4_FSL_RAM_ADDRESS',
                                                $flsRamAddrTemp[0],
                                                '/* RAM address to locate FCL library */';
                }
                else
                {
                    # Exit with abort msg if FSL Ram address is not configured for V850FX4
                    conf_process::Exit(
                            "#\n" .
                            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                            "#\n" .
                            "#   The parameter Fsl Ram Address setting is not configured " .
                            "#   for the selected controller. Please change your configuration!\n " .
                            "#\n" .
                            "#   Parameter setting: FlsRbLibRamAddr \n" .
                            "#   Machine type: $cpu_type \n" .
                            "#\n");
                }
            }
        }
	    elsif(($cpu_type eq 'MCU_RB_RH850P1XC_DEV3') || ($cpu_type eq 'MCU_RB_RH850P1XC_DEV4') || ($cpu_type eq 'MCU_RB_RH850P1XC_DEV5'))
        {
            if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSRH850P1XC_PFLASH0') || ($FlsRbDeviceTypeTemp_s eq 'RBA_FLSRH850P1XC_PFLASH1'))
            {
                # Set the Pflash configurable parameter
                if($FlsTempCnt == 0)
                {
                    $Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1xC_PFLASH',
                                            'TRUE',
                                            "/* Definition for Pflash configuration" . "*/";

               	    $FlsTempCnt++;
                }
            }

            $flsRbWriteMaxBytes[$TempCntIdx] = $Fls_MaxWriteFastModeTemp_s;
            $flsRbReadMaxBytes[$TempCntIdx] = $Fls_MaxReadFastModeTemp_s;
            $TempCntIdx++;
        }
        elsif($cpu_type eq 'MCU_RB_MPC56XX_KOMODO')
        {
            if($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_KOMODO_PFLASH')
            {
                $Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-44s %-15s", '#define',
                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_Mpc_Lld_Pf_Define},
                                        '/* Definition for Pflash configuration */';
			}
	   }
	   elsif($cpu_type eq 'MCU_RB_MPC56XX_BOLERO')
	   {
			if(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_BOLERO_PFLASH0') ||
			   ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_BOLERO_PFLASH1'))
			{
				if($FlsPflashCnt)
				{
					$Fls_LLD_Defines_s .= sprintf "\n%-7s %-48s %-16s", '#define',
                                    $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_Mpc_Lld_Pf_Define},
										'/* Definition for Pflash configuration */';
					$FlsPflashCnt = 0;
				}
			}
			if($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_BOLERO_PFLASH0')
			{
					$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSMPC_BOLERO_PFLASH0',
                                   'TRUE',
                                   "/* Definition for Pflash configuration" . " */";
			}
			if($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSMPC56XX_BOLERO_PFLASH1')
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSMPC_BOLERO_PFLASH1',
                                   'TRUE',
                                   "/* Definition for Pflash configuration" . " */";
			}
        }

        # Increment index for next loop
        $cntInstances_s++;
    }

	# To get the maximum configured bytes for read and write from all the devices of RH850P1xC
	# which will be used as buffer size
	if(($cpu_type eq 'MCU_RB_RH850P1XC_DEV3') || ($cpu_type eq 'MCU_RB_RH850P1XC_DEV4') || ($cpu_type eq 'MCU_RB_RH850P1XC_DEV5') ||
	   ($cpu_type eq 'MCU_RB_V850R1X_256K')   || ($cpu_type eq 'MCU_RB_V850R1X_512K')   ||
	   ($cpu_type eq 'MCU_RB_V850R1X_1M'))
	{
		for($CntLoop = 1; $CntLoop < $TempCntIdx; ++$CntLoop)
		{
			if($flsRbWriteMaxBytes[0] < $flsRbWriteMaxBytes[$CntLoop])
			{
				$flsRbWriteMaxBytes[0] = $flsRbWriteMaxBytes[$CntLoop];
			}
			if($flsRbReadMaxBytes[0] < $flsRbReadMaxBytes[$CntLoop])
			{
				$flsRbReadMaxBytes[0] = $flsRbReadMaxBytes[$CntLoop];
			}
		}

		# Default buffer size is 512. The largest value will be considered as  #
		# buffer size from the configuration. If the configuration has set the #
        # values of Read and write to zero then the default value will be set  #
		# as buffer size for both read and write                               #

		# Write buffer size
		if($flsRbWriteMaxBytes[0] == 0)
		{
			$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'FLS_RB_WRITE_BUF_SIZE',
                                 $FlsDefaultBufSize,
                                 "/* Write buffer size" . "*/";
		}
		else
		{
			$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'FLS_RB_WRITE_BUF_SIZE',
                                 $flsRbWriteMaxBytes[0],
                                 "/* Write buffer size" . "*/";
		}

		# Read buffer size
		if($flsRbReadMaxBytes[0] == 0)
		{
			$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'FLS_RB_READ_BUF_SIZE',
                                 $FlsDefaultBufSize,
                                 "/* Read buffer size" . "*/";
		}
		else
		{
			$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'FLS_RB_READ_BUF_SIZE',
                                 $flsRbReadMaxBytes[0],
                                 "/* Read buffer size" . "*/";
		}
	}

	# Default Pflash macro set to false for R1x
	if((($cpu_type eq 'MCU_RB_V850R1X_256K') || ($cpu_type eq 'MCU_RB_V850R1X_512K') ||
	    ($cpu_type eq 'MCU_RB_V850R1X_1M'))  &&
	   ($FlsDflash == 1))
	{
		$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850R1x_PFLASH',
                                 'FALSE',
                                 "/* Definition for Pflash configuration" . "*/";

	}

	# Default Pflash macro set to false for P1x
	if((($cpu_type eq 'MCU_RB_RH850P1XC_DEV3') || ($cpu_type eq 'MCU_RB_RH850P1XC_DEV4') || ($cpu_type eq 'MCU_RB_RH850P1XC_DEV5')) &&
	   ($FlsTempCnt == 0))
	{
		$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1xC_PFLASH',
                                 'FALSE',
                                 "/* Definition for Pflash configuration" . "*/";
	}

    # #################################################################################################################################################### #
    # Check for the multiple overlapping configured areas across different PFlash users to ensure issues due to Read-while-write boundaries                #
    #                                                                                                                                                      #
    # Notes:                                                                                                                                               #
    # ===> In case of Leopard (MPC5643L) device both PFlash0 and PFlash1 users have the possibility of sharing the same read while write boundaries,       #
    #      hence it is necessary to avoid overlapped areas being configured across these two PFlash users to avoid unusual software behvaior due to RWW    #
    #                                                                                                                                                      #
    # ===> In case of ZYNQ (External Spansion Flash) device EEPROM/ CRASHDATA/ GENERIC/ FLASH users have the possibility of sharing the                    #
    #      same read while write boundaries, hence it is necessary to avoid overlapped areas being configured among these users to avoid                   #
    #      unusual software behvaior due to RWW                                                                                                            #
    # #################################################################################################################################################### #
    if($cpu_type eq 'MCU_RB_MPC56XX_LPD')
    {
        # Check if no two users share the same overlapping region to ensure problems due to Read while write boundaries are avoided!
        if((($FlsSectorStartaddressLpdPF0Temp_s >= $FlsSectorStartaddressLpdPF1Temp_s) &&
            ($FlsSectorStartaddressLpdPF0Temp_s <= $FlsSectorStartaddressLpdPF1Temp_s + ($FlsCalcTotalSizeLpdPF1Temp_s - 1))) ||
           (($FlsSectorStartaddressLpdPF1Temp_s >= $FlsSectorStartaddressLpdPF0Temp_s) &&
            ($FlsSectorStartaddressLpdPF1Temp_s <= $FlsSectorStartaddressLpdPF0Temp_s + ($FlsCalcTotalSizeLpdPF0Temp_s - 1))))
        {
           conf_process::Exit(
                   "#\n" .
                   "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                   "#\n" .
                   "#   Two configured device types {P FLASH Users} share the same address space!\n" .
                   "#   Start address of User-A      : "  . Fls_Dez2Hex($FlsSectorStartaddressLpdPF0Temp_s)  . "\n" .
                   "#   Total size of User-A         : "  . Fls_Dez2Hex($FlsCalcTotalSizeLpdPF0Temp_s)       . "\n" .
                   "#   Start address of User-B      : "  . Fls_Dez2Hex($FlsSectorStartaddressLpdPF1Temp_s)  . "\n" .
                   "#   Total size of User-B         : "  . Fls_Dez2Hex($FlsCalcTotalSizeLpdPF1Temp_s)       . "\n" .
                   "#   Please check the configuration! Only non overlapping regions can be configurable across users \n" .
                   "#   in order to ensure that problems due to Read-while-write boundaries wouldn't turn up!!        \n" .
                   "#\n" .
                   "#\n");
        }
    }
	elsif($cpu_type eq 'MCU_RB_SPC56XL_70XX')
	{
        # Check if no two users share the same overlapping region to ensure problems due to Read while write boundaries are avoided!
        if((($FlsSectorStartaddressSpcPF0Temp_s >= $FlsSectorStartaddressSpcPF1Temp_s) &&
            ($FlsSectorStartaddressSpcPF0Temp_s <= $FlsSectorStartaddressSpcPF1Temp_s + ($FlsCalcTotalSizeSpcPF1Temp_s - 1))) ||
           (($FlsSectorStartaddressSpcPF1Temp_s >= $FlsSectorStartaddressSpcPF0Temp_s) &&
            ($FlsSectorStartaddressSpcPF1Temp_s <= $FlsSectorStartaddressSpcPF0Temp_s + ($FlsCalcTotalSizeSpcPF0Temp_s - 1))))
        {
           conf_process::Exit(
                   "#\n" .
                   "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                   "#\n" .
                   "#   Two configured device types {P FLASH Users} share the same address space!\n" .
                   "#   Start address of User-A      : "  . Fls_Dez2Hex($FlsSectorStartaddressLpdPF0Temp_s)  . "\n" .
                   "#   Total size of User-A         : "  . Fls_Dez2Hex($FlsCalcTotalSizeLpdPF0Temp_s)       . "\n" .
                   "#   Start address of User-B      : "  . Fls_Dez2Hex($FlsSectorStartaddressLpdPF1Temp_s)  . "\n" .
                   "#   Total size of User-B         : "  . Fls_Dez2Hex($FlsCalcTotalSizeLpdPF1Temp_s)       . "\n" .
                   "#   Please check the configuration! Only non overlapping regions can be configurable across users \n" .
                   "#   in order to ensure that problems due to Read-while-write boundaries wouldn't turn up!!        \n" .
                   "#\n" .
                   "#\n");
        }
    }

    elsif($cpu_type eq 'MCU_RB_EXT_SPN_QSPIFLASH')
    {
        # Check whether the configured memory areas for possible overlapping for Zynq
        CheckOverlappingMemoryAreasConsistency(\@FlsSqfSectorNumberlist_s, $FlsSqfCntTemp, $nameAction_s);
    }

    # Table for configured modules
    #$Fls_Externals_s .= sprintf "%s%s%s %s", 'extern Fls_ConfigType const Fls_ConfigTypes_cast[',$cntInstances_s,'];', "\n",
    #                             '/* Table for configured modules */';

    # Finish the config types configuration
    $Fls_ConfigTypesDescriptors_s .= "\n};\n";

    # Add one time necessary LLD info
    $Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-48s %-16s", '#define',
                                    $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine},
                                    '/* Flash type configured */';

    # Define to indicate if Leopard/Komodo/Bolero configuration is necessary
    if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSMPC_FLASH')
    {
        $Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-48s %-16s", '#define',
                                    $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_Mpc_Lld_Define},
                                    '/* MPC56xx family Flash sub-type configured */';
    }

    # Define to indicate if HSM is active or not
    if(($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSIFX_FLASH') ||
       ($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSJDP_FLASH'))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_HSM_ACTIVE',
                                    $Mcu_HsmActive,
                                    '/* Availability of HSM Flash */';
    }

    # Check whether the FlsRbHclk is defined or not (only relevant for TI devices)
    if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSTI_FLASH')
    {
        if($numHclkConfToCheck_s >= 0)
        {
            # Add the configuration parameter
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_HCLK_FREQUENCY',
                                        $flsHclkTemp[0],
                                        '/* CPU clock frequency */';
        }
        else
        {
            # Exit with abort msg if Hclk frequency is not configured for TI devices
            conf_process::Exit(
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   The parameter Hardware clock frequency setting is not configured " .
                    "#   for the selected controller. Please change your configuration!\n " .
                    "#\n" .
                    "#   Parameter setting: FlsRbHclk \n" .
                    "#   Machine type: $cpu_type \n" .
                    "#\n");
        }
    }

	if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSV850R1x_FLASH')
    {
        if($numHclkConfToCheck_s >= 0)
        {
            # Add the configuration parameter
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850R1X_CPU_FREQUENCY',
                                        $flsHclkTemp[0],
                                        '/* CPU clock frequency */';
        }
        else
        {
            # Exit with abort msg if Cpu frequency is not configured for V850R1x
            conf_process::Exit(
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   The parameter Hardware clock(CPU) frequency setting is not configured " .
                    "#   for the selected controller. Please change your configuration!\n " .
                    "#\n" .
                    "#   Parameter setting: FlsRbHclk \n" .
                    "#   Machine type: $cpu_type \n" .
                    "#\n");
        }
    }

	if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSV850R1x_FLASH')
    {
      	if(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSV850R1X_PFLASH0') ||
		   ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSV850R1X_PFLASH1'))
		{
			if($numRamAddrConfToCheck_s >= 0)
			{
				# Add the configuration parameter
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSV850R1X_FCL_RAM_ADDRESS',
											$flsRamAddrTemp[0],
											'/* RAM address to locate FCL library */';
			}
			else
			{
				# Exit with abort msg if FCL Ram address is not configured for V850R1x
				conf_process::Exit(
						"#\n" .
						"# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
						"#\n" .
						"#   The parameter Fcl Ram Address setting is not configured " .
						"#   for the selected controller. Please change your configuration!\n " .
						"#\n" .
						"#   Parameter setting: FlsRbLibRamAddr \n" .
						"#   Machine type: $cpu_type \n" .
						"#\n");
			}
		}
    }

	if(($cpu_type eq 'MCU_RB_RH850P1XC_DEV3') || ($cpu_type eq 'MCU_RB_RH850P1XC_DEV4') || ($cpu_type eq 'MCU_RB_RH850P1XC_DEV5'))
	{
		if($numHclkConfToCheck_s >= 0)
		{
			# Add the configuration parameter
			$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1XC_CPU_FREQUENCY',
										$flsHclkTemp[0],
										'/* CPU clock frequency */';
		}
		else
		{
			# Exit with abort msg if Cpu frequency is not configured for V850R1x
			conf_process::Exit(
					"#\n" .
					"# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
					"#\n" .
					"#   The parameter Hardware clock(CPU) frequency setting is not configured " .
					"#   for the selected controller. Please change your configuration!\n " .
					"#\n" .
					"#   Parameter setting: FlsRbHclk \n" .
					"#   Machine type: $cpu_type \n" .
					"#\n");
		}

		$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1XC_DFLASH0_BASE',
                                    Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbLldBaseAddrDF0}).'uL',
                                    "/* Base address for RH850P1XC DFlash (equal to DFLASH Bank A base address)" . "*/";

		$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1XC_DFLASH0_HSM_BASE',
                                    Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbLldBaseAddrDF1}),
								    "/* Base address for RH850P1XC DFlash HSM (equal to DFLASH Bank B base address)" . "*/";

		$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_RH850P1XC_MAX_BYTE_DF_WRITE',
								    Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbLldMaxWriteDf}).'uL',
								    "/* Maximum number of bytes written in one Lld call of main function for Dflash user" . "*/";

		$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1xC_BANKB_BLOCK_START',
								    Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbLldBankBStartDf}),
								    "/* Starting index of Bank B in data flash memory area" . "*/";

		$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1XC_TOTALNUM_8K_SEC',
								    Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbLldDf8KSec}),
								    "/* Total number of 8K sectors supported by CodeFlash" . "*/";

		$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1XC_DFLASH_SEC_NUM',
								    Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbLldSecSizeDf}),
								    "/* Total number of sectors supported for Dflash" . "*/";

		if(($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSRH850P1XC_PFLASH0') ||
     	   ($$flsConfigSet_paoh[0]{'FlsRbDeviceType'}->{content} eq 'RBA_FLSRH850P1XC_PFLASH1'))
		{
			$Fls_LLD_Defines_s .= sprintf "\n%-7s %-27s %-16s %s", '#define', 'RBA_FLSRH850P1XC_32K_BLK_BASE_ADDR',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbPfBlk32KBaseAddress}),
                                        "/* start address for 32K sectors" . "*/";

			$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1XC_PFLASH_BANKB_BASE',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbLldBaseAddrPF1}),
                                        "/* Base address for RH850P1XC Bank B code flash" . "*/";

			$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1xC_PFLASH_BANKB_BLOCK_START',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{FlsRbLldBlckStartPF1}),
                                        "/* Base address for RH850P1XC Bank B code flash" . "*/";

			if($numRamAddrConfToCheck_s >= 0)
			{
				# Add the configuration parameter
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1XC_FCL_RAM_ADDRESS',
											$flsRamAddrTemp[0],
											'/* RAM address to locate FCL library */';
			}
			else
			{
				# Exit with abort msg if FCL Ram address is not configured for V850R1x
				conf_process::Exit(
						"#\n" .
						"# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
						"#\n" .
						"#   The parameter Fcl Ram Address setting is not configured " .
						"#   for the selected controller. Please change your configuration!\n " .
						"#\n" .
						"#   Parameter setting: FlsRbLibRamAddr \n" .
						"#   Machine type: $cpu_type \n" .
						"#\n");
			}
		}
	}

	if(($cpu_type eq 'MCU_RB_RH850P1XC_DEV4') || ($cpu_type eq 'MCU_RB_RH850P1XC_DEV5'))
	{

		if($FlsRbOlderSupport == 1)
		{
			if($FlsRbOlderSupport_temp eq 'false')
			{
				# Add the configuration parameter
				$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1XC_SUPPORT_DEV5EDV1_DEV4V1',
											'FALSE',
									'/* To support p1x Dev5EDv1 and p1x Dev4v1 */';
			}
			else
			{
				# Add the configuration parameter
				$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1XC_SUPPORT_DEV5EDV1_DEV4V1',
											'TRUE',
									'/* To support p1x Dev5EDv1 and p1x Dev4v1  */';
			}
		}
		else
		{

			# Configure the Default value for the parameter
			$Fls_LLD_Defines_s .= sprintf "\n\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSRH850P1XC_SUPPORT_DEV5EDV1_DEV4V1',
											'FALSE',
									'/* To support p1x Dev5EDv1 and p1x Dev4v1 */';

			# Print warning because default value is used
			conf_process::Log(
				"#\n" .
				"# Attention in the configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
				"#\n" .
				"#   The parameter to Support P1x Dev5EDv1 device and P1x Dev4v1 device is not configured!\n" .
				"#   Hence FALSE value is always considered.!\n".
				"#   Parameter : FlsRbP1xSupportOlderDevice \n".
				"#   File ref: $FlsFileRefTemp_s\n" .
				"#\n");
            # Increment warnings
            $FlsNumWarnings_s++;
		}
	}
    # Add infos that might not be available for all uC types - Minimum erase amount
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_MinEraseAmntDF}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_MIN_ERASE_AMOUNT_DF',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_MinEraseAmntDF}),
                                        "/* Minimum erase amount */";
    }

    # Add infos that might not be available for all uC types - Minimum erase amount for HSM
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_MinEraseAmntHSMDF}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_MIN_ERASE_AMOUNT_HSM_DF',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_MinEraseAmntHSMDF}),
                                        "/* Minimum erase amount for HSM DFlash */";
    }

    # Add infos that might not be available for all uC types - Base address for writing command sequences for IFX
    if(($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSIFX_FLASH') &&
       (defined(Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_SecBaseAdrDF0}))))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_DF0_BASE_ADR',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_SecBaseAdrDF0}),
                                        "/* IFX Flash common order address */";
    }

    # Generate base addresses and physical sector size for PFlash0 and PFlash1
    if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSIFX_PFLASH0') || ($FlsRbDeviceTypeTemp_s eq 'RBA_FLSIFX_PFLASH1'))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_PF0_BASE_ADR',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{RBA_FLSIFX_PFLASH0}{FlsBaseAddress}),
                                        "/* IFX PFlash0 base address */";

        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_PF1_BASE_ADR',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{RBA_FLSIFX_PFLASH1}{FlsBaseAddress}),
                                        "/* IFX PFlash1 base address */";

        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_PFLASH_PHYSEC_SIZE',
                                        Fls_Dez2Hex(0x80000),
                                        "/* IFX PFlash physical sector size */";
    }

    # Add infos that might not be available for all uC types - Base address for writing command sequences for IFX
    if($cpu_type ne 'MCU_RB_IFX_UC1_DEV2')
    {
	    if(($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSIFX_FLASH') &&
	       (defined(Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_SecBaseAdrDF1}))))
	    {
	        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_DF1_BASE_ADR',
	                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_SecBaseAdrDF1}),
	                                        "/* IFX Flash common order address for HSM */";
	    }
    }

    # Add infos that might not be available for all uC types - Correctable bit error in PFlash
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Fsr_CorPFBE}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n\n%s", "/* Define FSR register field name for Bit Errors */";

        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_FSR_CORPFBERR',
                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Fsr_CorPFBE},
                                        "/* Correctable bit error in PFlash */";
    }

    # Add infos that might not be available for all uC types - Correctable bit error in DFlash
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Fsr_CorDFBE}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_FSR_CORDFBERR',
                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Fsr_CorDFBE},
                                        "/* Correctable bit error in DFlash */";
    }

    # Add infos that might not be available for all uC types - Uncorrectable bit error in PFlash
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Fsr_UnCorPFBE}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_FSR_UNCORPFBERR',
                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Fsr_UnCorPFBE},
                                        "/* Uncorrectable bit error in PFlash */";
    }

    # Add infos that might not be available for all uC types - Uncorrectable bit error in DFlash
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Fsr_UnCorDFBE}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_FSR_UNCORDFBERR',
                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Fsr_UnCorDFBE},
                                        "/* Uncorrectable bit error in DFlash */";
    }

    # Add infos that might not be available for all uC types - PFlash burst settings
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_PFlash_Burst}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n\n%s", "/* Define burst settings */";

        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_PFLASH_WR_BURST_MAX',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_PFlash_Burst}).'uL',
                                        "/* Amount of bytes that can be written via PFlash burst command */";
    }

    # Add infos that might not be available for all uC types - DFlash burst settings
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_DFlash_Burst}))
    {
        # DFlash burst programming settings for FLSRH850P1xC
        if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSRH850P1xC_FLASH')
        {
                $Fls_LLD_Defines_s .= sprintf "\n\n%s", "/* Define DFlash burst settings */";
                $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_DFLASH_WR_BURST_MAX',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_DFlash_Burst}).'uL',
                                        "/* Amount of bytes that can be written via DFlash burst command */";

                $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_V850P1x_QDPAGE_ALIGNMNT',
                                        "0x0000000FuL",
                                        "/* Alignment define for burst program of dflash */";
        }
        else
        {

            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_DFLASH_WR_BURST_MAX',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_DFlash_Burst}).'uL',
                                        "/* Amount of bytes that can be written via DFlash burst command */";
        }
    }

    # Add infos that might not be available for all uC types - PFlash Page Mode settings
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_PFlash_PageMode}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n\n%s", "/* Define page mode settings */";

        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_PFLASH_WR_PAGEMODE_MAX',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_PFlash_PageMode}),
                                        "/* Amount of bytes that can be written via PFlash page mode command */";
    }

    # Add infos that might not be available for all uC types - DFlash Page Mode settings
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_DFlash_PageMode}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_DFLASH_WR_PAGEMODE_MAX',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_DFlash_PageMode}),
                                        "/* Amount of bytes that can be written via DFlash page mode command */";
    }

	# Add infos that might not be available for all uC types - Size of one word-line
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_WordLine_Size}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_WORDLINE_SIZE',
                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_WordLine_Size},
                                        "/* Word-line size in PFlash / DFlash */";
    }

    # Generation of all TI specific defines
    if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSTI_FLASH')
    {
       # For MCU_RB_TI_CORONA machine type Burst mode is supported only for Bank-0
	   if($cpu_type eq 'MCU_RB_TI_CORONA')
	   {
		   if($FlsRbDeviceTypeTemp_s eq 'RBA_FLSTI_PFLASH0')
		   {
			   # Add infos that might not be available for all uC types - P/DFlash burst settings
			   if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_PFlash_Burst}))
			   {
				   $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_PFLASH_BURST_PAGE_SIZE',
												   Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_PFlash_Burst}),
												   "/* Amount of bytes that can be written via PFlash burst command */";
			   }
		   }
	   }

	   # Add infos that might not be available for all uC types - P/DFlash burst settings
       if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_Flash_Burst}))
       {
           $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_BURST_PAGE_SIZE',
                                           Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_Flash_Burst}),
                                           "/* Amount of bytes that can be written via P/DFlash burst command */";
       }

       if(($FlsRbDeviceTypeTemp_s eq 'RBA_FLSTI_PFLASH0') || ($FlsRbDeviceTypeTemp_s eq 'RBA_FLSTI_PFLASH1'))
 	   {
	       # Add infos that might not be available for all uC types - Total Bank size of DFLASH (Bank-7)
	       if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_PFlash_BankSize}))
	       {
	           $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_PF_BANK_SIZE',
	                                           Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_PFlash_BankSize}),
	                                           "/* Total size of PFLASH Bank */";
	       }
 	   }
 	   else
 	   {
	       # Add infos that might not be available for all uC types - Total Bank size of PFLASH (Bank-0, 1)
	       if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_DFlash_BankSize}))
	       {
	           $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSTI_DF_BANK_SIZE',
	                                           Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_DFlash_BankSize}),
	                                           "/* Total size of DFLASH Bank */";
	       }
 	   }
    }

    # Zynq specific defines
    if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSSQF_FLASH')
    {
		if(defined($$flsConfigSet_paoh[0]{'FlsDefaultMode'}->{content}))
		{
      	    if($$flsConfigSet_paoh[0]{'FlsDefaultMode'}->{content} eq 'MEMIF_MODE_FAST')
      	    {
      		    # Define for determining the size of internal buffer to copy, incase of unaligned user source buffer
      		    $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_RDBYTES_BURST_MODE',
      									    Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{'FLS_DEFAULT_SETTINGS'}{'FlsMaxReadFastMode'}),
      									    "/* Amount of bytes that are configured for burst read */";
      	    }
      	    else
      	    {
      		    # Define for determining the size of internal buffer to copy, incase of unaligned user source buffer
      		    $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_RDBYTES_BURST_MODE',
      									    Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{'FLS_DEFAULT_SETTINGS'}{'FlsMaxReadNormalMode'}),
      									    "/* Amount of bytes that are configured for Normal read */";
      	    }
		}
		else
		{
		    # Define for determining the size of internal buffer to copy, incase of unaligned user source buffer
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_RDBYTES_BURST_MODE',
                                        Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{'FLS_DEFAULT_SETTINGS'}{'FlsMaxReadFastMode'}),
                                        "/* Amount of bytes that are configured for burst read */";
		}
	}

    # Add infos which depend on the machine type - MARD register for non HSM sectors
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Mard_Reg}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n\n%s", "/* Define FSR register field names and bits for the suspend functionality */";

        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_MARD_REG',
                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Mard_Reg},
                                        "/* Standard MARD register */";
    }

    # Add infos which depend on the machine type - SPND bit for non HSM sectors
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Spnd_Bit}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_SPND_BIT',
                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Spnd_Bit},
                                        "/* Suspend control bit for a controller without HSM support */";
    }

    if($cpu_type ne 'MCU_RB_IFX_UC1_DEV2')
    {
	    # Add infos which depend on the machine type - HSMMARD register for HSM sectors
	    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_HsmMard_Reg}))
	    {
	        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_HSMMARD_REG',
	                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_HsmMard_Reg},
	                                        "/* HSM MARD register */";
	    }

	    # Add infos which depend on the machine type - SPND bit for HSM sectors
	    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_HsmSpnd_Bit}))
	    {
	        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_HSMSPND_BIT',
	                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_HsmSpnd_Bit},
	                                        "/* Suspend control bit for a controller with HSM support */";
	    }

	    # Add infos which depend on the machine type - HSM FSR register
	    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_HsmFsr_Reg}))
	    {
	        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_HSMFSR_REG',
	                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_HsmFsr_Reg},
	                                        "/* HSM FSR register */";
	    }

	    # Add infos which depend on the machine type - HSM Suspend status
	    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_HsmFsrSpnd_Bit}))
	    {
	        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_HSMFSRSPND_BIT',
	                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_HsmFsrSpnd_Bit},
	                                        "/* Suspend status bit for a controller with HSM support */";
	    }
    }

    # Add infos which depend on the machine type - FSR register
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Fsr_Reg}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_FSR_REG',
                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_Fsr_Reg},
                                        "/* Standard FSR register */";
    }

    # Add infos which depend on the machine type - Suspend status
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_FsrSpnd_Bit}))
    {
        $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSIFX_FSRSPND_BIT',
                                        $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsIfx_FsrSpnd_Bit},
                                        "/* Suspend status bit for a controller without HSM support */";
    }

    # Zynq specific defines
    if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSSQF_FLASH')
    {
        if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_AddressAlignment}))
        {
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSSQF_ADDRESS_ALGNMNT',
                                            $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_AddressAlignment},
                                            "/* For Spansion QSPI flash all addresses should be word aligned */";
        }

        if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_JedecManufacturerId}))
        {
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSSQF_MANUFACTURER_ID',
                                            $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_JedecManufacturerId},
                                            "/* JEDEC Manufacture Id for Spansion QSPI flash for SPI communication to identify device */";
        }
        if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_DeviceIdMsb}))
        {
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSSQF_DEVICE_ID_MSB',
                                            $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_DeviceIdMsb},
                                            "/* MSB of JEDEC device Id for Spansion QSPI flash */";
        }
        if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_DeviceIdLsb}))
        {
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSSQF_DEVICE_ID_LSB',
                                            $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_DeviceIdLsb},
                                            "/* LSB of JEDEC device Id for Spansion QSPI flash */";
        }
        if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_FamilyId}))
        {
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSSQF_FAMILY_ID',
                                            $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_FamilyId},
                                            "/* Family ID For Spansion QSPI flash B-Muster */";
        }
        if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_SpiWritePageSize}))
        {
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSSQF_SPI_WR_PG_SIZE',
                                            $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_SpiWritePageSize},
                                            "/* Writable page size of Spansion QSPI flash */";
        }
        if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_LinearModeLimit}))
        {
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSSQF_LINEAR_MODE_LMT',
                                            Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsSqf_LinearModeLimit}),
                                            "/* Upper limit of the space that is addressable in linear mode */";
        }
    }

    # Leopard (MPC5643L) / Komodo (MPC5675K) / Bolero (MPC5646C)/SPC(SPC56EL70XX)(specific defines)
    if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSMPC_FLASH')
    {
        if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsMpc_Lml_Lme_Pswd}))
        {
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSMPC_LML_LME_PSWD',
                                            Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsMpc_Lml_Lme_Pswd}).'uL',
                                            "/* Password to be set for accessing Low and Mid address space */";
        }
        if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsMpc_Sll_Sle_Pswd}))
        {
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSMPC_SLL_SLE_PSWD',
                                            Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsMpc_Sll_Sle_Pswd}).'uL',
                                            "/* Secondary password to be set for accessing Low and Mid address space */";
        }

        if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsMpc_Hbl_Hbe_Pswd}))
        {
            $Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLSMPC_HBL_HBE_PSWD',
                                            Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_FlsMpc_Hbl_Hbe_Pswd}).'uL',
                                            "/* Password to be set for accessing High address space */";
        }
		if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_Mpc_Lld_Define} eq 'RBA_FLSMPC_BOLERO_FLASH')
		{
		 #In bolero Address of Pflash0 and Pflash1 are separate which will not overlap each other,so the address defines given for leopard / komodo is not necessary
		}

		if(($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_Mpc_Lld_Define} eq 'RBA_FLSMPC_LPD_FLASH')||
		    ($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_Mpc_Lld_Define} eq 'RBA_FLSMPC_KMD_FLASH'))

		{
			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_mid_addr_sec0_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_MID_ADDR_SEC0_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_mid_addr_sec0_start}),
												"/* Start address of sector 0 in mid address space */";
			}

			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_mid_addr_sec1_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_MID_ADDR_SEC1_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_mid_addr_sec1_start}),
												"/* Start address of sector 1 in mid address space */";
			}

			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec0_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_HIGH_ADDR_SEC0_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec0_start}),
												"/* Start address of sector 0 in high address space  */";
			}

			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec1_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_HIGH_ADDR_SEC1_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec1_start}),
												"/* Start address of sector 1 in high address space */";
			}

			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_end}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_HIGH_ADDR_END',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_end}),
												"/* Password to be set for accessing Low and Mid address space */";
			}
		}
		if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_Mpc_Lld_Define} eq 'RBA_FLSMPC_KMD_FLASH')
		{
			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_low_addr_sec8_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_LOW_ADDR_SEC8_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_low_addr_sec8_start}),
												"/* Password to be set for accessing Low and Mid address space */";
			}
		}
		if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_Mpc_Lld_Define} eq 'RBA_FLSSPC_70XX_FLASH')
		{
			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_mid_addr_sec0_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_MID_ADDR_SEC0_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_mid_addr_sec0_start}).'uL',
												"/* Start address of sector 0 in mid address space */";
			}

			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_mid_addr_sec1_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_MID_ADDR_SEC1_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_mid_addr_sec1_start}).'uL',
												"/* Start address of sector 1 in mid address space */";
			}

			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec0_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_HIGH_ADDR_SEC0_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec0_start}).'uL',
												"/* Start address of sector 0 in high address space  */";
			}

			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec1_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_HIGH_ADDR_SEC1_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec1_start}).'uL',
												"/* Start address of sector 1 in high address space */";
			}

			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec2_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_HIGH_ADDR_SEC2_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec2_start}).'uL',
												"/* Start address of sector 2 in high address space */";
			}

			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec3_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_HIGH_ADDR_SEC3_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec3_start}).'uL',
												"/* Start address of sector 3 in high address space */";
			}

			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec4_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_HIGH_ADDR_SEC4_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec4_start}).'uL',
												"/* Start address of sector 4 in high address space */";
			}

			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec5_start}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_HIGH_ADDR_SEC5_START',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_sec5_start}).'uL',
												"/* Start address of sector 5 in high address space */";
			}

			if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_end}))
			{
				$Fls_LLD_Defines_s .= sprintf "\n%-7s %-31s %-16s %s", '#define', 'RBA_FLS_HIGH_ADDR_END',
												Fls_Dez2Hex($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_fls_high_addr_end}).'uL',
												"/* End address of last sector in high address space */";
			}
		}

    }

    # Add device specific LLD includes
    if($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSIFX_FLASH')
    {
        $Fls_LLD_Includes_s .= "#include \"Mcu.h\"\n";
        $Fls_LLD_Includes_s .= "#include \"rba_Reg.h\"\n";
        $Fls_LLD_Includes_s .= "#include RBA_REG_FLASH_H\n";
        $Fls_LLD_Includes_s .= "#include \"rba_FlsIfx_Prv.h\"\n";
        $Fls_LLD_Includes_s .= "#include \"rba_FlsIfx.h\"\n";
        $Fls_LLD_Includes_s .= "#include \"Fls_Prv.h\"\n";
    }
    elsif($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSJDP_FLASH')
    {
        $Fls_LLD_Includes_s .= "#include \"Mcu.h\"\n";
        $Fls_LLD_Includes_s .= "#include \"rba_Reg.h\"\n";
        $Fls_LLD_Includes_s .= "#include RBA_REG_FLASH_H\n";
        $Fls_LLD_Includes_s .= "#include \"rba_FlsJdp_Prv.h\"\n";
        $Fls_LLD_Includes_s .= "#include \"rba_FlsJdp.h\"\n";
        $Fls_LLD_Includes_s .= "#include \"Fls_Prv.h\"\n";
    }
    elsif($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSTI_FLASH')
    {
        $Fls_LLD_Includes_s .= "#include \"rba_FlsTi_Prv.h\"\n";
    }
    elsif($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSSQF_FLASH')
    {
        $Fls_LLD_Includes_s .= "#include \"rba_FlsSqf.h\"\n";
    }
    elsif($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSMPC_FLASH')
    {
        $Fls_LLD_Includes_s .= "#include \"rba_FlsMPC56xx_Prv.h\"\n";
        $Fls_LLD_Includes_s .= "#include \"Fls_Prv.h\"";
    }
    elsif($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSV850xx4_FLASH')
    {
        $Fls_LLD_Includes_s .= "#include \"rba_FlsV850xx4.h\"\n";
        $Fls_LLD_Includes_s .= "#include \"Fls_Prv.h\"";
    }
    elsif($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSV850R1x_FLASH')
    {
		$Fls_LLD_Includes_s .= "#include \"rba_FlsV850R1x.h\"\n";
        $Fls_LLD_Includes_s .= "#include \"rba_FlsV850R1x_Prv.h\"\n";
    }
	elsif($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSRH850P1xC_FLASH')
    {
		$Fls_LLD_Includes_s .= "#include \"rba_FlsRH850P1xC_Prv.h\"\n";
    }
    elsif($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_uCDefine} eq 'RBA_FLSSTV0991_FLASH')
    {
        $Fls_LLD_Includes_s .= "#include \"rba_FlsSTV0991.h\"\n";
        $Fls_LLD_HsmIncludes_s .= "#include \"rba_QuadSpi.h\"\n";
    }
    else{
    }

    # Add device specific LLD init function if configured in the device table
    if(defined($Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_LLD_Init_Func}))
    {
        # Call sub function
        my($Init_Functions_s, $Exrernals) = $Fls_DevTable_Ucsp_h->{$cpu_type}{FLS_GENERAL_UC_SETTINGS}{rba_Fls_LLD_Init_Func}();
        $Fls_LLD_Init_Functions_s .= $Init_Functions_s;
        $Fls_Externals_s .= $Exrernals;
    }

    $return_res_h{'FlsDeviceTypes_k'}              = $FlsDeviceTypes_s;
    $return_res_h{'Fls_LLD_HsmIncludes_k'}         = $Fls_LLD_HsmIncludes_s;
    $return_res_h{'FlsNumWarnings_k'}              = $FlsNumWarnings_s;
    $return_res_h{'Fls_NumDevices_k'}              = $Fls_NumDevices;
	$return_res_h{'Fls_Cancel_k'}                  = $Fls_Cancel_Idx;
	$return_res_h{'Fls_Suspend_k'}                 = $Fls_Suspend_Idx;
	$return_res_h{'Fls_QueueSize_k'}               = $Fls_QueueSize;
	$return_res_h{'Fls_Rb_PageSizeMax_k'}          = $Fls_Rb_PageSizeMax;
	$return_res_h{'Fls_LLD_Defines_k'}             = $Fls_LLD_Defines_s;
	$return_res_h{'Fls_Externals_k'}               = $Fls_Externals_s;
	$return_res_h{'Fls_SectorDescriptors_k'}       = $Fls_SectorDescriptors_s;
	$return_res_h{'Fls_ProgDescriptors_k'}         = $Fls_ProgDescriptors_s;
	$return_res_h{'Fls_ConfDescriptors_k'}         = $Fls_ConfDescriptors_s;
	$return_res_h{'Fls_ConfigTypesDescriptors_k'}  = $Fls_ConfigTypesDescriptors_s;
	$return_res_h{'Fls_LLD_Init_Functions_k'}      = $Fls_LLD_Init_Functions_s;
	$return_res_h{'Fls_LLD_Includes_k'}            = $Fls_LLD_Includes_s;
	$return_res_h{'Mcu_HsmActive_k'}               = $Mcu_HsmActive;

	return %return_res_h;
}


#----------------------------------------------------------------------------------------------------------------------
# GetBoolean: Converts a boolean parameter value (as stored in the arxml file) into the corresponding numeric value
#
# Parameters:
# $_[0]: Boolean parameter value as stored in arxml file [IN]
# $_[1]: Variable name [IN]
# $_[2]: Variable group [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetBoolean
{
    # Store supplied information
    my $flsBooleanValue_s    = $_[0];
    my $flsBooleanVarName_s  = $_[1];
    my $flsBooleanVarGroup_s = $_[2];

    my $caller_s             = (caller(1))[3];
    my $caller_filename_s    = (caller(1))[1];

    # Validate supplied parameter value and convert into numeric value
    my $result_s = 0;
    if(($flsBooleanValue_s eq 'true') || ($flsBooleanValue_s eq '1') || (uc($flsBooleanValue_s) eq 'TRUE'))
    {
        $result_s = 'TRUE';
    }
    elsif(($flsBooleanValue_s eq 'false') || ($flsBooleanValue_s eq '0') || (uc($flsBooleanValue_s) eq 'FALSE'))
    {
        $result_s = 'FALSE';
    }
    else
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of $caller_filename_s:\n" .
            "#\n" .
            "#   $caller_s: Invalid boolean value in\n" .
            "#   configuration of $flsBooleanVarGroup_s->$flsBooleanVarName_s!\n" .
            "#\n" .
            "#   Configured value: $flsBooleanValue_s\n" .
            "#   Valid values    : 0, 1, TRUE, FALSE\n" .
            "#\n");
    }

    return $result_s;
}


####################################################################################################
# Function for writing local file information.
#
# \return  none
# \retval  none
####################################################################################################
sub WriteFile {
    my $stringToAppend = $_[0];
    my $stringToWrite  = $_[1];

    $$stringToWrite .= $stringToAppend;
}


####################################################################################################
# CheckStringConsistency: Checks whether all entries within the array are identical or not (ERROR if not identical)
#
# Parameters:
# $_[0]: User array [IN]
# $_[1]: User array entries [IN]
# $_[2]: Identification of calling function
# $_[3]: Name of parameter to be checked
####################################################################################################
sub CheckStringConsistency
{
    # Store supplied information and declare result scalar
    my $userArray_pa  = $_[0];
    my $numDevices_s  = $_[1];
    my $nameAction_s  = $_[2];
    my $paramName_s   = $_[3];
    my $result_s = 'OK';
    my $i = 0;
    my $j = 0;

    if($numDevices_s > 1)
    {
        while(($i<($numDevices_s)) && ($result_s eq 'OK'))
        {
            # Loop through device parameter values of the different instances
            for($j=0; $j<($numDevices_s); $j++)
            {
                # Do not compare the same array entries and check whether any of them is equal
                if(($j != $i) && ($$userArray_pa[$i] ne $$userArray_pa[$j]))
                {
                    # Set negative answer
                    $result_s = 'N_OK';
                }
            }

            #  Increment first loop
            $i++;
        }
    }

    if(($result_s eq 'N_OK') && (($paramName_s eq 'FlsDefaultMode') || ($paramName_s eq 'FlsRbMachineType')))
    {
        conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   The parameter $paramName_s has different configuration values!\n" .
                "#   Please check all instances and make sure the settings are identical!\n".
                "#\n");
    }
    elsif($result_s eq 'N_OK')
    {
        # Print warning because default value is used
        conf_process::Log(
            "#\n" .
            "# Attention in the configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The parameter $paramName_s has different configuration values!\n" .
            "#   Hence the TRUE value is always considered.!\n".
            "#\n");

            # Increment warnings
            $FlsNumWarnings_s++;

            #return TRUE always since for atleast one of the configured instances the value is different
            return 'TRUE';
    }
    else
    {
        # Return the valid parameter value
        return $$userArray_pa[0];
    }
}


####################################################################################################
# CheckIntegerConsistency: Checks whether all entries within the array are identical or not (ERROR if not identical)
#
# Parameters:
# $_[0]: User array [IN]
# $_[1]:  User array entries [IN]
# $_[2]: Identification of calling function
# $_[3]: Name of parameter to be checked
####################################################################################################
sub CheckIntegerConsistency
{
    # Store supplied information and declare result scalar
    my $userArray_pa  = $_[0];
    my $numDevices_s  = $_[1];
    my $nameAction_s  = $_[2];
    my $paramName_s   = $_[3];
    my $result_s = 'OK';
    my $i = 0;
    my $j = 0;

    if($numDevices_s > 1)
    {
        while(($i<($numDevices_s-1)) && ($result_s eq 'OK'))
        {
            # Loop through device parameter values of the different instances
            for($j=0; $j<($numDevices_s); $j++)
            {
                # Do not compare the same array entries and check whether any of them is equal
                if(($j != $i) && ($$userArray_pa[$i] != $$userArray_pa[$j]))
                {
                    # Set negative answer
                    $result_s = 'N_OK';
                }
            }

            #  Increment first loop
            $i++;
        }
    }

    if($result_s eq 'N_OK')
    {
        conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   The parameter $paramName_s has different configuration values!\n" .
                "#   Please check all instances and make sure the settings are identical!\n".
                "#\n");
    }
    else
    {
        # Return the valid parameter value
        return $$userArray_pa[0];
    }
}


####################################################################################################
# CheckNegativeStringConsistency: Checks whether all entries within the array are identical or not (ERROR if identical)
#
# Parameters:
# $_[0]: User array [IN]
# $_[1]:  User array entries [IN]
# $_[2]: Identification of calling function
# $_[3]: Name of parameter to be checked
####################################################################################################
sub CheckNegativeStringConsistency
{
    # Store supplied information and declare result scalar
    my $userArray_pa  = $_[0];
    my $numDevices_s  = $_[1];
    my $nameAction_s  = $_[2];
    my $paramName_s   = $_[3];
    my $result_s = 'OK';
    my $faultconfig_s = '';

    my $i = 0;
    my $j = 0;

    if($numDevices_s > 1)
    {
        while(($i<($numDevices_s-1)) && ($result_s eq 'OK'))
        {
            # Loop through device parameter values of the different instances
            for($j=0; $j<($numDevices_s-1); $j++)
            {
                # Do not compare the same array entries and check whether any of them is equal
                if(($j != $i) && ($$userArray_pa[$i] eq $$userArray_pa[$j]))
                {
                    # Set negative answer
                    $result_s = 'N_OK';

                    # Save not unique parameter value
                    $faultconfig_s = $$userArray_pa[$i];
                }
            }

            #  Increment first loop
            $i++;
        }
    }

    if($result_s eq 'N_OK')
    {
        conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   The parameter $paramName_s needs a unique configuration for all\n" .
                "#   configured devices.!\n" .
                "#   The configuration is value $faultconfig_s is configured at least twice!\n" .
                "#   Please check all instances and make sure the settings are unique!\n".
                "#\n");
    }
}

####################################################################################################
# CheckOverlappingMemoryAreasConsistency: Checks whether all entries within the array are identical or not (ERROR if identical)
#
# Parameters:
# $_[0]: User array [IN]
# $_[1]:  User array entries [IN]
# $_[2]: Identification of calling function
####################################################################################################
sub CheckOverlappingMemoryAreasConsistency
{
    # Store supplied information and declare result scalar
    my $userArray_pa  = $_[0];
    my $numDevices_s  = $_[1];
    my $nameAction_s  = $_[2];
    my $result_s = 'OK';
    my $i = 0;
    my $j = 0;

    if($numDevices_s > 1)
    {
        while(($i<($numDevices_s-1)) && ($result_s eq 'OK'))
        {
            # Loop through device parameter values of the different instances
            for($j=0; $j<($numDevices_s); $j++)
            {
                # Do not compare the same array entries and check whether any of them is equal
                if(($j != $i) && ($$userArray_pa[$i] == $$userArray_pa[$j]))
                {
                    # Set negative answer
                    $result_s = 'N_OK';
                }
            }

            #  Increment first loop
            $i++;
        }
    }

    if($result_s eq 'N_OK')
    {
        conf_process::Exit(
                   "#\n" .
                   "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                   "#\n" .
                   "#   One or more configured device types {EEPROM User/ CRASHDATA User/ GENERIC User/ FLASH User} share the same address space!\n" .
                   "#   Please check the configuration! Only non overlapping regions can be configurable across users \n" .
                   "#   in order to ensure that problems due to Read-while-write boundaries wouldn't turn up!!        \n" .
                   "#\n" .
                   "#\n");
    }
    else
    {
        # Return the valid parameter value
        return $$userArray_pa[0];
    }
}

####################################################################################################
# Fls_Dez2Hex: Function for converting dez to hex value.
#
# Parameters:
# $_[0]:  Value as dez
# \return Value as hex
####################################################################################################
sub Fls_Dez2Hex
{
    my $lDez_s = $_[0];

    if($lDez_s =~ /^0x/)
    {
        return $lDez_s;
    }
    else
    {
        if($lDez_s == 00000000)
        {
            return '0x00000000';
        }
        else
        {
            return sprintf("0x%02X", $lDez_s);
        }
    }
}


####################################################################################################
# CheckMachineTypeConsistency: Function for checking the configuration and machine type compatability.
#
# Parameters:
# $_[0]: Configuration paramteter to be checked
# $_[1]: Configuration value to be checked
# $_[2]: Identification of calling function
# $_[3]: File reference
# \retval  none
####################################################################################################
sub CheckMachineTypeConsistency
{
    # Store supplied information and declare result hash
    my $ConfigParameter_s   = $_[0];
    my $ConfigValue_s = $_[1];
    my $nameAction_s  = $_[2];
    my $fileRef_s     = $_[3];
    my $result_s      = $_[4];


    # Check for the 'FlsRbBlankCheckApi' configuration (only allowed for Machine types listed below)
    if(($ConfigParameter_s eq 'FlsRbBlankCheckApi') &&
       ($ConfigValue_s eq 'TRUE') &&
       (($cpu_type eq '') || ($cpu_type eq ' ') || ($cpu_type eq 'UNDEFINED')))
    {
        # The blank check functionality is not provided for this controller
        conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   The parameter $ConfigParameter_s setting is not allowed for the \n" .
                "#   selected controller. Please change your configuration!\n".
                "#\n" .
                "#   Parameter setting: $ConfigValue_s\n" .
                "#   Machine type: $cpu_type\n" .
                "#   Configuration file: $fileRef_s\n" .
                "#\n");
    }

    # Check for the 'FlsRbSuspendApi' configuration (only allowed for Machine type IFX Dev3)
	if(($ConfigParameter_s eq 'FlsRbSuspendApi') &&
	   ($ConfigValue_s eq 'TRUE') &&
	   ($result_s eq 'FALSE'))
    {
        # The Suspend/Resume functionality is only provided for IFX devices
        conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   The parameter $ConfigParameter_s setting is not allowed for the \n" .
                "#   selected controller. Please change your configuration!\n".
                "#\n" .
                "#   Parameter setting: $ConfigValue_s\n" .
                "#   Machine type: $cpu_type\n" .
                "#   Configuration file: $fileRef_s\n" .
                "#\n");
    }
}


####################################################################################################
# CheckMachineTypeSupport: Function for checking the configuration and machine type compatability.
#
# Parameters: none
# \retval  none
####################################################################################################
sub CheckMachineTypeSupport
{
	my $Fls_DevTable_Gen_h = $_[0];

    # Check the existance of the currently configured controller
    if(!defined($Fls_DevTable_Gen_h->{$cpu_type}))
    {
        # Exit
        conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . "\n" .
                "#\n" .
                "#   The configured machine type $cpu_type \n" .
                "#   is not supported!\n".
                "#\n");
    }
}



####################################################################################################
# CheckConfigurationTag: Check the correct configuration of different tags by checking the Fls_DevTable_h
#
# Parameters:
# $_[0]: Name of the TAG
# $_[1]: Parameter value to be checked
# $_[2]: Key
# $_[3]: File reference
# $_[4]: Device type
# $_[5]: Type of check
# \retval  none
####################################################################################################
sub CheckConfigurationTag
{
    my ($TagName_s, $ParameterValue_s,
    	$FlsKey_s, $FileRef_s,
    	$DeviceType_s, $CheckType_s,
        $FlsDevTable_Ctag_h) = @_;

    my $ParameterValueHex_s;

    # Check for special check necessity
    if($CheckType_s eq 'DeviceType')
    {
        if(!exists($FlsDevTable_Ctag_h->{$cpu_type}{$ParameterValue_s}))
        {
            # The configured device type is not supported
            conf_process::Exit(
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . "\n" .
                    "#\n" .
                    "#   The $TagName_s $ParameterValue_s \n" .
                    "#   is not supported!\n".
                    "#\n" .
                    "#    Evaluated configuration key (short name): $FlsKey_s\n" .
                    "#    File Ref: $FileRef_s\n" .
                    "#\n");
        }
    }
    elsif($CheckType_s eq 'Sector')
    {
        if($TagName_s eq 'FlsBaseAddress')
        {
            $ParameterValueHex_s = $FlsDevTable_Ctag_h->{$cpu_type}{$DeviceType_s}{$TagName_s};

            my $ParameterTempValue_s    = hex(Fls_Dez2Hex($ParameterValue_s));
            my $ParameterTempValueHex_s = hex(Fls_Dez2Hex($ParameterValueHex_s));

            if($ParameterTempValue_s < $ParameterTempValueHex_s)
            {
                # The configured parameter value is not supported
                conf_process::Exit(
                        "#\n" .
                        "# ERROR in configuration script of " . WhoAmI() . "\n" .
                        "#\n" .
                        "#   The configuration of the $TagName_s ($ParameterValue_s) \n" .
                        "#   is configured contrary to the target specification ($ParameterValueHex_s)!\n" .
                        "#   Please change your configuration!\n" .
                        "#\n" .
                        "#    Evaluated configuration key (short name): $FlsKey_s\n" .
                        "#    File Ref: $FileRef_s\n" .
                        "#\n");
            }
        }
        elsif($TagName_s eq 'FlsTotalSize')
        {
            $ParameterValueHex_s = $FlsDevTable_Ctag_h->{$cpu_type}{$DeviceType_s}{$TagName_s};

            my $ParameterTempValue_s    = hex(Fls_Dez2Hex($ParameterValue_s));
            my $ParameterTempValueHex_s = hex(Fls_Dez2Hex($ParameterValueHex_s));

            if($ParameterTempValue_s > $ParameterTempValueHex_s)
            {
                # The configured parameter value is not supported
                conf_process::Exit(
                        "#\n" .
                        "# ERROR in configuration script of " . WhoAmI() . "\n" .
                        "#\n" .
                        "#   The configuration of the $TagName_s ($ParameterValue_s) \n" .
                        "#   is configured contrary to the target specification ($ParameterValueHex_s)!\n" .
                        "#   Please change your configuration!\n" .
                        "#\n" .
                        "#    Evaluated configuration key (short name): $FlsKey_s\n" .
                        "#    File Ref: $FileRef_s\n" .
                        "#\n");
            }
        }
        else
        {
            $ParameterValueHex_s = Fls_Dez2Hex($FlsDevTable_Ctag_h->{$cpu_type}{$DeviceType_s}{$TagName_s});

            if($ParameterValue_s ne $ParameterValueHex_s)
            {
                # The configured parameter value is not supported
                conf_process::Exit(
                        "#\n" .
                        "# ERROR in configuration script of " . WhoAmI() . "\n" .
                        "#\n" .
                        "#   The configuration of the $TagName_s ($ParameterValue_s) \n" .
                        "#   is configured contrary to the target specification ($ParameterValueHex_s)!\n" .
                        "#   Please change your configuration!\n" .
                        "#\n" .
                        "#    Evaluated configuration key (short name): $FlsKey_s\n" .
                        "#    File Ref: $FileRef_s\n" .
                        "#\n");
            }
        }
    }
    elsif($CheckType_s eq 'SectorList')
    {
        if($TagName_s eq 'FlsPageSize')
        {
            # Get the value of page size from the Flash device table
            $ParameterValueHex_s = hex(Fls_Dez2Hex($FlsDevTable_Ctag_h->{$cpu_type}{$DeviceType_s}{'FlsSectorList'}->{'FlsPageSize'}->[0]));

            my $ParameterTempValue_s = hex(Fls_Dez2Hex($ParameterValue_s));

            if($ParameterTempValue_s != $ParameterValueHex_s)
            {
                # The configured parameter value is not supported
                conf_process::Exit(
                        "#\n" .
                        "# ERROR in configuration script of " . WhoAmI() . "\n" .
                        "#\n" .
                        "#   The configuration of the $TagName_s ($ParameterTempValue_s) \n" .
                        "#   is configured contrary to the target specification ($ParameterValueHex_s)!\n" .
                        "#   Please change your configuration!\n" .
                        "#\n" .
                        "#    Evaluated configuration key (short name): $FlsKey_s\n" .
                        "#    File Ref: $FileRef_s\n" .
                        "#\n");
            }
        }
    }
    elsif($CheckType_s eq 'FlsErasedValue')
    {
        my $ParameterTempValue_s;

        $ParameterValueHex_s = Fls_Dez2Hex($FlsDevTable_Ctag_h->{$cpu_type}{$DeviceType_s}{$TagName_s});

        if($ParameterValue_s =~ /^0xFF$/)
        {
            $ParameterTempValue_s = '0xFFFFFFFF';
        }
        elsif($ParameterValue_s =~ /^0x00$/)
        {
            $ParameterTempValue_s = '0x00000000';
        }
        else
        {
            $ParameterTempValue_s = $ParameterValue_s;
        }

        if($ParameterTempValue_s ne $ParameterValueHex_s)
        {
            # The configured parameter value is not supported
            conf_process::Exit(
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . "\n" .
                    "#\n" .
                    "#   The configuration of the $TagName_s ($ParameterValue_s) \n" .
                    "#   is configured contrary to the target specification ($ParameterValueHex_s)!\n" .
                    "#   Please change your configuration!\n" .
                    "#\n" .
                    "#    Evaluated configuration key (short name): $FlsKey_s\n" .
                    "#    File Ref: $FileRef_s\n" .
                    "#\n");
        }

        return $ParameterTempValue_s;
    }
}


####################################################################################################
# CheckFunctionConfig:  Check the availability of the configured paramter
#
# Parameters:
# $_[0]: Parameter value [IN]
# Corrected Null Pointer definition [OUT]
####################################################################################################
sub CheckFunctionConfig
{
    # Store supplied information and declare result scalar
    my $paramValue_s    = $_[0];
    my $paramFuncType_s = $_[1];
    my $returnval_s     = $_[2];

    # Check if the user value is defined
    if(defined($paramValue_s))
    {
        if(($paramValue_s eq 'NULL') ||
           ($paramValue_s eq "") ||
           ($paramValue_s eq '-') ||
           ($paramValue_s eq " ") ||
           ($paramValue_s eq 'NULL_PTR') ||
           ($paramValue_s eq '&NULL_PTR'))
        {
            # Return the correct Null Ptr value
            return 'NULL_PTR';
        }
        else
        {
            # Erase '&' operator if configured
            $paramValue_s =~ s/\&//;

            # Return user value with an added '&'
            return ('&' . $paramValue_s);
        }
    }
    else
    {
        # Take default value out of FlsDevTable_Ctag_h for the specific controller
        return $returnval_s;
    }
}


####################################################################################################
# ExitOnNotDefined: Exit if parameter is not defined, return parameter pointer otherwise
#
# Parameters:
# $_[0]: Pointer to the configuration parameter[IN]
# $_[1]: Currently evaluated parameter [IN]
# $_[2]: Config Key [IN]
# $_[3]: File Ref [IN]
# Configuration pointer [OUT]
####################################################################################################
sub ExitOnNotDefined
{
    my $ConfigPointer_s         = $_[0];
    my $Parameter_s             = $_[1];
    my $ConfigKey_s             = $_[2];
    my $FileRef_s               = $_[3];

    # Check whether the parameter is defined or not
    if(defined($ConfigPointer_s) &&
       ($ConfigPointer_s ne "") && ($ConfigPointer_s ne " ") && ($ConfigPointer_s ne "-"))
    {
        # Return parameter
        return $ConfigPointer_s;
    }
    else
    {
        # Exit due to missing configuration parameter
        conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
            "#\n" .
            "#   No $Parameter_s found in FLS configuration parameters!\n" .
            "#\n" .
            "#   Configuration key (short name): $ConfigKey_s\n" .
            "#   File ref: $FileRef_s\n" .
            "#\n");
    }
}

####################################################################################################
# GetCpuType:  routine for filling the hash with controller type information pushed from MCU module
#              Only needed for IFX and JDP devices
# Parameters:
# \retval  Mcu hash
####################################################################################################
sub GetCpuType
{
  my $xMcu_ph;
  my %xCpuType_h;

  # If mcu module exists read the complete information from mcu into local hash
  $xMcu_ph = conf_process::Pop("Mcu");

  # Read Mcu information and fill hash if MCU exists
  if(defined($xMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content}))
  {
      $xCpuType_h{Family}         = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};
      $xCpuType_h{Device}         = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineDev}{content};
      $xCpuType_h{Type}           = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content};
      $xCpuType_h{SubType}        = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};
      $xCpuType_h{McuRbHsmActive} = $xMcu_ph->{McuRbCpuInformation}{McuRbHsmSwbActive}{content};
  }
  else
  {
      # Set all the types to UNDEFINED except McuRbHsmSwbActive
      $xCpuType_h{Family}         = 'UNDEFINED';
      $xCpuType_h{Device}         = 'UNDEFINED';
      $xCpuType_h{Type}           = 'UNDEFINED';
      $xCpuType_h{SubType}        = 'UNDEFINED';
  }

  # Check if atleast McuRbHsmActive tag information is available
  if(defined($xMcu_ph->{McuRbCpuInformation}{McuRbHsmSwbActive}{content}))
  {
      $xCpuType_h{McuRbHsmActive} = $xMcu_ph->{McuRbCpuInformation}{McuRbHsmSwbActive}{content};
  }
  else
  {
      # Set the McuRbHsmSwbActive tag to UNDEFINED for (CC-AS environment)
      $xCpuType_h{McuRbHsmActive} = 'UNDEFINED';
  }

  # Return complete hash
  return %xCpuType_h;
}

####################################################################################################
# Anonymous function required at the end of any Perl module
####################################################################################################
{
    1;
}
