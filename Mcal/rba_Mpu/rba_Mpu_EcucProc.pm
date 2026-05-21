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

package rba_Mpu_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;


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
#  $xCpuType_h{FullString} = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};  # MCU_RB_JDP_UC1_DEV3_LQFP
  $xCpuType_h{Family}     = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};       # MCU_RB_JDP_UC1
  $xCpuType_h{Type}       = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content};      # MCU_RB_JDP_UC1_DEV3
#  $xCpuType_h{SubType}    = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};  # MCU_RB_JDP_UC1_DEV3_LQFP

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


#######################################################################################################################
################################## Generate functions #################################################################
#######################################################################################################################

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
    my $path_scripts_s  = $_[2];            # report files $_[6] laut MISRA Seite 183

    my @rba_Mpu_SafetyMpuCfg_a;

    my $indexCpu_s = 0;

    conf_process::Log("Start " . WhoAmI() . " script");

    # ---------------------------------------------------
    # Get the ECUC values for this module
    # ---------------------------------------------------
    my $mpu_ph = conf_process::Pop("rba_Mpu");

    my %xCpuType_ch;        # machine typeinformation

    # ---------------------------------------------------
    # get machine type information
    # ---------------------------------------------------
    %xCpuType_ch = GetCpuType();

    # Debug output of CPU HASH
#    print Dumper( \$mpu_ph );
    if(defined $mpu_ph)
    {
        @rba_Mpu_SafetyMpuCfg_a = GetMpuCfg($mpu_ph);
#        print Dumper ( @rba_Mpu_SafetyMpuCfg_a );
    }

    $indexCpu_s = GenerateCfgC($path_scripts_s, $path_csources_s, \@rba_Mpu_SafetyMpuCfg_a);

    GenerateCfgH($path_scripts_s, $path_headers_s, $mpu_ph, $indexCpu_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates Mcu_Cfg.h
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: MPU configuration values from EcucValues [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $mpu_ph                         = $_[2];
    my $indexCpu_s                     = $_[3];

    my $nameTemplateFile_s              = 'rba_Mpu_Cfg.ht';
    my $nameGenFile_s                   = 'rba_Mpu_Cfg.h';
    my $contentsGenFile_s               = '';

    my $rba_Mpu_GeneralDefines_s        = '';

#    print Dumper ($mpu_ph);

    $contentsGenFile_s = conf_process::GetFileContent('rba_Mpu', $dirSource_s . $nameTemplateFile_s);

    # #define RBA_MPU_CACHE_CFG       0x1     // all caches enabled
    if(defined $mpu_ph)
    {
        if(exists $mpu_ph->{"rba_Mpu_CoreMpuCfgDataSet"}{"rba_Mpu_MonCacheDeactivation"}{content})
        {
            if($mpu_ph->{"rba_Mpu_CoreMpuCfgDataSet"}{"rba_Mpu_MonCacheDeactivation"}{content} eq "CacheOnAll")
            {
                $rba_Mpu_GeneralDefines_s .= <<EOT;
#define RBA_MPU_CACHE_CFG       0x1u     // all caches enabled
EOT
            }
            # MonCacheOff
            if($mpu_ph->{"rba_Mpu_CoreMpuCfgDataSet"}{"rba_Mpu_MonCacheDeactivation"}{content} eq "MonCacheOff")
            {
                $rba_Mpu_GeneralDefines_s .= <<EOT;
#define RBA_MPU_CACHE_CFG       0x2u     // monitoring data/instruction cache disabled
EOT
            }
            # MonInstCacheOff
            if($mpu_ph->{"rba_Mpu_CoreMpuCfgDataSet"}{"rba_Mpu_MonCacheDeactivation"}{content} eq "MonInstCacheOff")
            {
                $rba_Mpu_GeneralDefines_s .= <<EOT;
#define RBA_MPU_CACHE_CFG       0x3u     // monitoring instruction cache disabled
EOT
            }
        }
        else
        {
            $rba_Mpu_GeneralDefines_s .= <<EOT;
#define RBA_MPU_CACHE_CFG       0x1u     // all caches enabled
EOT
        }
    }
    else
    {
        $rba_Mpu_GeneralDefines_s .= <<EOT;
#define RBA_MPU_CACHE_CFG       0x1u     // all caches enabled

EOT
    }

    $rba_Mpu_GeneralDefines_s .= <<EOT;
#define RBA_MPU_CORE_NUMBER     ${indexCpu_s}u
EOT

    # ---------------------------------------------------
    # Insert the generated configuration into template
    # ---------------------------------------------------
    $contentsGenFile_s =~ s/<\/RBA_MPU_GENERAL_CONFIG\/>/$rba_Mpu_GeneralDefines_s/;

    # ---------------------------------------------------
    # Write the filled out template to the output file
    # ---------------------------------------------------
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: This function creates with the ParamDef values and the
#               template file the C configuration file.
#
# Parameters:
# $_[0]: Path to this ECUC processor [IN]
# $_[1]: Destination paths for generated files [IN]
# $_[2]: configuration array with the MPU configuration values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
    # ---------------------------------------------------
    # Store supplied information
    # ---------------------------------------------------
    my $dirSource_s                     = $_[0];
    my $dirDestination_s                = $_[1];
    my $rba_Mpu_SafetyMpuCfg_pa         = $_[2];

    my $nameAction_s                    = (caller(1))[3] . "->" . (caller(0))[3];
    my $nameTemplateFile_s              = 'rba_Mpu_Cfg.ct';
    my $nameGenFile_s                   = 'rba_Mpu_Cfg.c';
    my $contentsGenFile_s               = '';

    my $rba_Mpu_SetMpuMakrosCfg_s       = "/* makro to publicize the linker label to the header file*/ \n";
    my $rba_Mpu_SetMpuDefinesCfg_s		= '';
    my $rba_Mpu_SetMpuCfg_s             = '';
    my $rba_Mpu_SetMpuCounter_s         = '';

    # ---------------------------------------------------
    # set MPU makros
    # ---------------------------------------------------
    my $indexCpu_s = 0;
    my $indexRegion_s = 0;
    my @regionCounter_a;
    foreach my $CpuGrp_pa (@{$rba_Mpu_SafetyMpuCfg_pa})        # walk through all cpu groups
    {
        foreach my $Areas_pa (@{$CpuGrp_pa})        # walk through all cpu groups
        {
        	# debug output
#	        foreach my $Region_pa (@{$Areas_pa})        # walk through all cpu groups
#	        {
#	            print "test output: " . $Region_pa . "\n";
#	        }
#	        print "--------------------------------" . "\n";

	        my $tmpStart_s = $Areas_pa->[0];
	        my $tmpEnd_s = $Areas_pa->[1];
	        my $tmpAccess_s = $Areas_pa->[2];

	        if(!($rba_Mpu_SetMpuMakrosCfg_s =~ /$tmpStart_s/))
	        {
                $rba_Mpu_SetMpuMakrosCfg_s .= <<EOT;
/* MR12 RULE 8.5 VIOLATION: would be set in a seperate header file for the future */
RBA_MEMLAY_USE_LABEL (extern uint32, ${tmpStart_s}[]);
EOT
#                print $tmpStart_s . "\n";
	        }
	        else   #debug output
	        {
#	            print "double detected: " . $tmpStart_s . "\n";
	        }

	        if(!($rba_Mpu_SetMpuMakrosCfg_s =~ /$tmpEnd_s/))
	        {
                $rba_Mpu_SetMpuMakrosCfg_s .= <<EOT;
/* MR12 RULE 8.5 VIOLATION: would be set in a seperate header file for the future */
RBA_MEMLAY_USE_LABEL (extern uint32, ${tmpEnd_s}[]);
EOT
#                print $tmpEnd_s . "\n";
	        }
	        else   #debug output
	        {
#	            print "double detected: " . $tmpEnd_s . "\n";
	        }

#	        $rba_Mpu_SetMpuMakrosCfg_s .= <<EOT;
#RBA_MEMLAY_USE_LABEL (extern uint32, ${tmpStart_s}[]);
#RBA_MEMLAY_USE_LABEL (extern uint32, ${tmpEnd_s}[]);
#EOT

            # ---------------------------------------------------
            # create MPU configuration for C file
            # ---------------------------------------------------
            $rba_Mpu_SetMpuCfg_s .= <<EOT;
    /* MR12 RULE 11.4, 11.6 VIOLATION: the real address is needed for checks in C code and as value for registers */
    rba_Mpu_Region_st[$indexCpu_s][$indexRegion_s].startAddress_u32 = (uint32)$tmpStart_s;
    rba_Mpu_Region_st[$indexCpu_s][$indexRegion_s].endAddress_u32 = (uint32)$tmpEnd_s;
    rba_Mpu_Region_st[$indexCpu_s][$indexRegion_s].accessCfg_u32 = ${tmpAccess_s}u;
EOT
            $indexRegion_s++;
        }

        $regionCounter_a[$indexCpu_s] = $indexRegion_s;
        $indexRegion_s = 0;

        $indexCpu_s++;
    }

    $rba_Mpu_SetMpuCounter_s .= <<EOT;
    uint32 cntr_RegionCounter_au32[RBA_MPU_CORE_NUMBER];
EOT

    $rba_Mpu_SetMpuCounter_s .= <<EOT;
    rba_Mpu_Region_tst rba_Mpu_Region_st[RBA_MPU_CORE_NUMBER][RBA_MPU_MAX_REGION_NUMBER];

EOT

    my $index_s = 0;
    foreach my $region_s (@regionCounter_a)        # walk through all cpu groups
    {
        $rba_Mpu_SetMpuCounter_s .= <<EOT;
    cntr_RegionCounter_au32[$index_s] = $region_s;
EOT
        $index_s++;
    }



    $rba_Mpu_SetMpuCfg_s .= <<EOT;
    /* call Safety MPU set configuration function */
    rba_Mpu_SetCrossbarMpuCfg(RBA_MPU_CORE_NUMBER, rba_Mpu_Region_st, cntr_RegionCounter_au32);
EOT

#    print Dumper ( $rba_Mpu_SetMpuMakrosCfg_s );
#    print "----------------------------------------------------------------------------------\n";
#    print Dumper ( $rba_Mpu_SetMpuCfg_s );

    # ---------------------------------------------------
    # Load the template file
    # ---------------------------------------------------
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    $contentsGenFile_s = conf_process::GetFileContent('rba_Mpu', $dirSource_s . $nameTemplateFile_s);

    # ---------------------------------------------------
    # Insert the generated configuration into template
    # ---------------------------------------------------
    $contentsGenFile_s =~ s/<\/RBA_MPU_SAFETY_COUNTER\/>/$rba_Mpu_SetMpuCounter_s/;

    $contentsGenFile_s =~ s/<\/RBA_MPU_SAFETY_MAKROS\/>/$rba_Mpu_SetMpuMakrosCfg_s/;

    $contentsGenFile_s =~ s/<\/RBA_MPU_SAFETY_DEFINES\/>/$rba_Mpu_SetMpuDefinesCfg_s/;

    $contentsGenFile_s =~ s/<\/RBA_MPU_SAFETY_CONFIG\/>/$rba_Mpu_SetMpuCfg_s/;

    # ---------------------------------------------------
    # Write the filled out template to the output file
    # ---------------------------------------------------
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);

    return $indexCpu_s;
}


#######################################################################################################################
################################## Get functions ######################################################################
#######################################################################################################################

# --------------------------------------------------------------------------
# GetMpuCfg: Reads the hash from the EMM ParamDef and
#            create a MPU configuration.
#
# Parameters:
# $_[0]: MPU configuration values from EcucValues
#
# returns an array with the MPU configuraation values
# --------------------------------------------------------------------------
sub GetMpuCfg
{
	my $mpu_ph      = $_[0];

	my @rba_Mpu_SafetyMpuCfg_a;
	my $indexCpu_s = 0;
	my $indexRegion_s = 0;
	my $indexEntry_s = 0;

	my @errorArray_a;


#	print Dumper( \$mpu_ph );

	# ---------------------------------------------------
    # run through all MPU areas
    # ---------------------------------------------------
    foreach my $MpuCpuGrps_ph (
        sort( {( $a->{rba_Mpu_Cpu__KEY}{content} cmp $b->{rba_Mpu_Cpu__KEY}{content} )}            #sort the cpu
              @{$mpu_ph->{"rba_Mpu_SafetyMpuCfgDataSet"}{"rba_Mpu_Cpu"}}
        )
    )
    {
#        print Dumper ( %$MpuCpuGrps_ph );

#        print "$MpuCpuGrps_ph->{rba_Mpu_Cpu__KEY}{content}\n";

        foreach my $MpuRegionGrps_ph (
            sort({( $a->{rba_Mpu_Region__KEY}{content} cmp $b->{rba_Mpu_Region__KEY}{content} )}   #sort the regions
                @{$MpuCpuGrps_ph->{"rba_Mpu_Region"}}))
        {
            #print Dumper ( %$MpuRegionGrps_ph );

#            print "$MpuRegionGrps_ph->{rba_Mpu_Region__KEY}{content}\n";

            $rba_Mpu_SafetyMpuCfg_a[$indexCpu_s][$indexRegion_s][$indexEntry_s] = $MpuRegionGrps_ph->{"rba_Mpu_00_SmpuAddress0"}{content};
            $indexEntry_s++;

            $rba_Mpu_SafetyMpuCfg_a[$indexCpu_s][$indexRegion_s][$indexEntry_s] = $MpuRegionGrps_ph->{"rba_Mpu_00_SmpuAddress1"}{content};
            $indexEntry_s++;

            my $rba_Mpu_AccEnCfg_s;
            $rba_Mpu_AccEnCfg_s = GetMpuAccEnCfg($MpuRegionGrps_ph);
            $rba_Mpu_SafetyMpuCfg_a[$indexCpu_s][$indexRegion_s][$indexEntry_s] = $rba_Mpu_AccEnCfg_s;

            $indexEntry_s = 0;
            $indexRegion_s++;

        }

#        print Dumper ( @rba_Mpu_SafetyMpuCfg_a );

        if($indexRegion_s <= 3)  # check for region count
        {
            $indexRegion_s = 0;
            $indexCpu_s++;
        }
        else
        {
            my $errorString_s = "Error: In CPU" . $indexCpu_s . " are more than 3 regions defined\n";
            push (@errorArray_a, $errorString_s);
        }
    }

#    print Dumper ( @rba_Mpu_SafetyMpuCfg_a );
#    print "rba_Mpu_HashArray_a Dump" . "\n";
#    print Dumper ( @rba_Mpu_HashArray_a );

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
        conf_process::Exit("Start " . WhoAmI() . " " . $tmpOutput_s );         # exit function with error string output
    }

    return @rba_Mpu_SafetyMpuCfg_a;

}

# --------------------------------------------------------------------------
# GetMpuAccEnCfg: Creates a Access Enable configuration for the given
#                 memory region.
#
# Parameters:
# $_[0]: MPU region configuration
#
# returns the Access Enable Cfg for the given region
# --------------------------------------------------------------------------
sub GetMpuAccEnCfg
{
    my $mpu_ph      = $_[0];
    my $rba_Mpu_AccEnCfg_s = 0;

    my %xCpuType_ch;        # machine typeinformation

    # ---------------------------------------------------
    # get machine type information
    # ---------------------------------------------------
    %xCpuType_ch = GetCpuType();

    # ---------------------------------------------------
    # IFX specific stuff
    # ---------------------------------------------------
    if($xCpuType_ch{"Family"} eq "MCU_RB_IFX_UC1")
    {
	    if(defined $mpu_ph)
	    {
#	        print Dumper ($mpu_ph);

            if(exists $mpu_ph->{"rba_Mpu_01_00_Cpu0AccessEnable"})
            {
		        if(($mpu_ph->{"rba_Mpu_01_00_Cpu0AccessEnable"}{content}) eq "true")
		        {
		            $rba_Mpu_AccEnCfg_s += 0x00010003;
		        }
            }

            if(exists $mpu_ph->{"rba_Mpu_01_01_Cpu1AccessEnable"})
            {
		        if(($mpu_ph->{"rba_Mpu_01_01_Cpu1AccessEnable"}{content}) eq "true")
		        {
		            $rba_Mpu_AccEnCfg_s += 0x0002000C;
		        }
            }

            if(exists $mpu_ph->{"rba_Mpu_01_02_Cpu2AccessEnable"})
            {
		        if(($mpu_ph->{"rba_Mpu_01_02_Cpu2AccessEnable"}{content}) eq "true")
		        {
		            $rba_Mpu_AccEnCfg_s += 0x00040030;
		        }
            }

            if(exists $mpu_ph->{"rba_Mpu_01_03_DmaAccessEnable"})
            {
		        if(($mpu_ph->{"rba_Mpu_01_03_DmaAccessEnable"}{content}) eq "true")
		        {
		            $rba_Mpu_AccEnCfg_s += 0x000007C0;
		        }
            }

            if(exists $mpu_ph->{"rba_Mpu_01_04_C2cAccessEnable"})
            {
		        if(($mpu_ph->{"rba_Mpu_01_04_C2cAccessEnable"}{content}) eq "true")
		        {
		            $rba_Mpu_AccEnCfg_s += 0x00000800;
		        }
            }

            if(exists $mpu_ph->{"rba_Mpu_01_05_EthernetAccessEnable"})
            {
		        if(($mpu_ph->{"rba_Mpu_01_05_EthernetAccessEnable"}{content}) eq "true")
		        {
		            $rba_Mpu_AccEnCfg_s += 0x00001000;
		        }
            }

            if(exists $mpu_ph->{"rba_Mpu_01_06_HsmAccessEnable"})
            {
		        if(($mpu_ph->{"rba_Mpu_01_06_HsmAccessEnable"}{content}) eq "true")
		        {
		            $rba_Mpu_AccEnCfg_s += 0x00002000;
		        }
            }
	    }
    }

    # ---------------------------------------------------
    # JDP specific stuff
    # ---------------------------------------------------
    if($xCpuType_ch{"Family"} eq "MCU_RB_JDP_UC1")
    {
#        print Dumper ($mpu_ph);
        if(defined $mpu_ph)
	    {
	        if(exists $mpu_ph->{"rba_Mpu_01_00_Cpu0AccessEnable"})
	        {
		        if($mpu_ph->{"rba_Mpu_01_00_Cpu0AccessEnable"}{content} eq "true")   # logical cpu0
		        {
#                    $rba_Mpu_AccEnCfg_s |= 0xEaaaEaaa;
                    $rba_Mpu_AccEnCfg_s |= 0xaEaaaEaa;
		        }
	        }

            if(exists $mpu_ph->{"rba_Mpu_01_01_Cpu1AccessEnable"})
            {
		        if($mpu_ph->{"rba_Mpu_01_01_Cpu1AccessEnable"}{content} eq "true")   # logical cpu1
		        {
#                    $rba_Mpu_AccEnCfg_s |= 0xBaaaBaaa;
		            $rba_Mpu_AccEnCfg_s |= 0xEaaaEaaa;
		        }
            }

	        if(exists $mpu_ph->{"rba_Mpu_01_02_Cpu2AccessEnable"})
	        {
		        if($mpu_ph->{"rba_Mpu_01_02_Cpu2AccessEnable"}{content} eq "true")   # logical cpu2
		        {
#                    $rba_Mpu_AccEnCfg_s |= 0xaEaaaEaa;
		            $rba_Mpu_AccEnCfg_s |= 0xBaaaBaaa;
		        }
	        }

            if(exists $mpu_ph->{"rba_Mpu_01_03_DmaAccessEnable"})
            {
		        if($mpu_ph->{"rba_Mpu_01_03_DmaAccessEnable"}{content} eq "true")
		        {
		            $rba_Mpu_AccEnCfg_s |= 0xaBaaaBaa;
		        }
            }

            if(exists $mpu_ph->{"rba_Mpu_01_04_C2cAccessEnable"})
            {
		        if($mpu_ph->{"rba_Mpu_01_04_C2cAccessEnable"}{content} eq "true")
		        {
		            $rba_Mpu_AccEnCfg_s |= 0xaaaBaaaa;
		        }
            }

            if(exists $mpu_ph->{"rba_Mpu_01_05_EthernetAccessEnable"})
            {
		        if($mpu_ph->{"rba_Mpu_01_05_EthernetAccessEnable"}{content} eq "true")
		        {
		            $rba_Mpu_AccEnCfg_s |= 0xaaEaaaaa;
		        }
            }

            if(exists $mpu_ph->{"rba_Mpu_01_06_HsmAccessEnable"})
            {
		        if($mpu_ph->{"rba_Mpu_01_06_HsmAccessEnable"}{content} eq "true")
		        {
		            $rba_Mpu_AccEnCfg_s |= 0xaaaaaaaE;
		        }
            }
	    }
    }



    if($rba_Mpu_AccEnCfg_s == 0x0)
    {
        $rba_Mpu_AccEnCfg_s = "0x00000000";
    }
    else
    {
        $rba_Mpu_AccEnCfg_s = sprintf("%#10.8X", $rba_Mpu_AccEnCfg_s);
        $rba_Mpu_AccEnCfg_s =~ tr/X/x/;
    }

#    Debug output of CPU HASH
#    print "ACCEN: " . $rba_Mpu_AccEnCfg_s ."\n";

    return $rba_Mpu_AccEnCfg_s;
}


#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    # ToDo since BCT dos not print the path to file where the error occured it might be usefull to have the full path
    # available here
    # use File::Basename;
    # return name of component file
    # return basename(__FILE__)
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
