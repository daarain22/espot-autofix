#<RBHead>
#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************
#</RBHead>
####################################################################################################
# Script for generating configuration files
#
# Author: CDG-SMT/ESA Witowski
####################################################################################################

package rba_MemLay_EcucProc;

use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# Global variables
####################################################################################################
my $ErrorMsg = "";
my $opt_debug = 0;
sub Forward{


	            # push to reset CALWUP_RESET configuration
            conf_process::Push(
                    "rba_MemLay",
                    ["rba_Reset"],
                    {   rba_Reset__KEY     => {content => "rba_Reset"},
                        rba_Reset_Config => {rba_Reset_Config__KEY => {content => "rba_Reset_Config"},
                        rba_Reset_ConfData => [( {rba_Reset_ConfData__KEY => {content => "RBA_RESET_RBA_MEMLAY_CB_SIZE_E"  },
                                                  rba_Reset_DemVis        => {content => "RBA_RESET_DEM_2"                        },
                                                  rba_Reset_Desc          => {content => "Size of CB used Ram in SysRam is different between config and CB inside"},
                                                  rba_Reset_GrpId         => {content => "RBA_RESET_RBA_MEMLAY_E"        },
                                                  rba_Reset_HistBufVis    => {content => "true"                                   },
                                                  rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"             },
                                                 }
                                              )]
                                              },
                    },
                    "/RB/RBA/rba_Reset/EcucModuleDefs"
             );
}

####################################################################################################
# generate method
####################################################################################################
sub Generate{
    #   $_[0] is self;
    my $target_path_arr = $_[1];
    my $self_store_dir  = $_[2];
    my @rba_MemLaySections ;
    my %tmpGlobData_h;
    my $HSM_CryptoVariant =1;
    my $MACHINE_Type="";
    my @retarr =();
    my @MemLay_ValidExportIBNames = ();
    my $BuildEnv;
    my $MemLay_CBSysRamSize;
    my @SectionIdArr = ();
    my @ValidMemLay = ();   # Validated infoblock list
    my @MemLay_MemAreas = (); # Memoy areas defined by machine type
    # Array of valid Infoblocks. The order is the reccomended link order.
	my @MemLay_ValidIBNames = ();
	my $EcuSecu_Hsm_OnOff;
	my $GenInfoTable="";

    my $String_C_Cfg_File             = "";
    my $String_H_LinkerCfg_File       = "";
    my $String_H_Cfg_File             = "";
    my $String_H_PrvCfg_File          = "";
    my $String_H_EpilogLinkerCfg_File = "";
    my $String_Report_File            = "";
    my $String_Export_File =
    "<?xml version=\"1.0\" encoding=\"ISO-8859-1\" standalone=\"no\"?>\n".
    "<!DOCTYPE CONF PUBLIC \"-//Robert Bosch GmbH//DTD CONF V 1.0//EN\" \"medc17_auto_export.dtd\">\n".
    "<CONF>\n".
    "  <CFGEXP>\n";


    # load memlay and Mcu config
    require $self_store_dir . "rba_MemLay_OutPut.pm";
    my $mcu_hr = conf_process::Pop("Mcu");
	$MACHINE_Type = $mcu_hr->{McuRbCpuInformation}{McuRbMachineType}{content};
    $tmpGlobData_h{rba_MemLay}     = conf_process::Pop("rba_MemLay");

    #print Dumper($tmpGlobData_h{rba_MemLay});

	###################################################
	# Generate Hash Define to deactivate code in makes from BootCtrl, CB or EcuSecu
    @retarr =();
    @retarr=MemLay_SmallConfigs($tmpGlobData_h{rba_MemLay}->{rba_MemLayConfig},$MACHINE_Type);
    $String_H_Cfg_File .= $retarr[0];
    $String_H_LinkerCfg_File.= $retarr[1];
    $String_Export_File.= $retarr[2];
    $BuildEnv = $retarr[3];
    $MemLay_CBSysRamSize = $retarr[4];
    $EcuSecu_Hsm_OnOff = $retarr[5];
    if($BuildEnv eq "HSM_")
    { @MemLay_ValidIBNames = ( "HSM0","HSM1"  ); }
    else
    { @MemLay_ValidIBNames = ( "BOOTCTRL","ECUSECUSRV0", "ECUSECUSRV1","CTPROT","CB","ASW0","ASW1","ASW2","ASW3","CUST","DS0","DS1","VDS" ); }

    ####################################################
    # Function to generate string with c hash defines for all possible section IDs
    @SectionIdArr = rba_MemLay_OutPut_Process->SectionIds;
	$String_H_Cfg_File .= GenSecIdDef(@SectionIdArr);

    ####################################################
    # copy of configured sections into array
    @rba_MemLaySections = @{$tmpGlobData_h{rba_MemLay}{rba_MemLayConfig}{rba_MemLay_Sec}};
    # set memory areas according to machine subtype: write to MemLay_MemAreas
    @MemLay_MemAreas = MemLay_SetMemArea($MACHINE_Type);

    # Read values of configured sections and store into @ValidMemLay
    push (@ValidMemLay, get_section(\@rba_MemLaySections,\@MemLay_ValidIBNames));

    ####################################################
    #
    @retarr =();
    @retarr =  MemLay_SecEndAdd(\@ValidMemLay, $BuildEnv);
    $String_C_Cfg_File .= $retarr[0];



    ###################################################
	# generate structures for infoblock epilog and prolog
    if($HSM_CryptoVariant == 1)
    {
        # Generate typedef for prolog, checksum and epilog
        $String_H_Cfg_File.= RBA_MemLay_InfoBlockGen(rba_MemLay_OutPut_Process->Out_InfoBlock_Epilog_V1,rba_MemLay_OutPut_Process->Out_InfoBlock_CheckData,rba_MemLay_OutPut_Process->Out_InfoBlock_BasisBlock);
	    # Generate prolog, checksum and epilog for all configured sections
        @retarr =();
        @retarr=get_InfBlk(\@rba_MemLaySections,rba_MemLay_OutPut_Process->Out_C_Basis_IB,rba_MemLay_OutPut_Process->Out_C_CheckSum_IB_SC0,rba_MemLay_OutPut_Process->Out_C_CheckSum_IB,rba_MemLay_OutPut_Process->Out_C_Prolog,rba_MemLay_OutPut_Process->Out_C_Typedef_IB, \@MemLay_ValidIBNames, \@SectionIdArr,$BuildEnv);
		$String_C_Cfg_File .= $retarr[0];
        $String_H_Cfg_File.= $retarr[1];
        $GenInfoTable.= $retarr[2];
	    $String_H_LinkerCfg_File .="#define RBA_MEMLAY_EPILOG_SIZE RBA_MEMLAY_UL(0x520) \n";
	    use constant MEMLAY_SIZE_OF_SIG           => 0x520;        # Size of signature (epilog without comp.)
	}

	####################################################
    #    InfoTable Generation
    if( exists($tmpGlobData_h{rba_MemLay}->{rba_MemLayConfig}->{rba_MemLay_InfoTable}))
    {
        my @InfoTable=@{$tmpGlobData_h{rba_MemLay}->{rba_MemLayConfig}->{rba_MemLay_InfoTable}};
        @retarr =();
        @retarr =  MemLay_InfTabGen(\@InfoTable, $GenInfoTable);
        $String_C_Cfg_File .= $retarr[0];
        $String_H_PrvCfg_File .= $retarr[1];
        $String_H_Cfg_File .= $retarr[2];
    }

    ###################################################
    # Add fix memlay ram definitions and store into @ValidMemLay
    push @ValidMemLay, MemLay_GetRamDef(@MemLay_MemAreas);

    #######################################################
    # ED Device handling
    if($BuildEnv eq "ASW")
    {
    @retarr =();
    @retarr=MemLay_EdRam_Values($tmpGlobData_h{rba_MemLay}->{rba_MemLayConfig}, $MACHINE_Type, \@MemLay_MemAreas);
    $String_H_LinkerCfg_File.= $retarr[0];
    $String_Export_File.= $retarr[1];
    $String_H_Cfg_File.= $retarr[2];
    if(exists($retarr[3])) { push @ValidMemLay,$retarr[3]; }
    if(exists($retarr[4])) { push @ValidMemLay,$retarr[4]; }
    }

    #######################################################
    # @ValidMemLay must not be modified beyond this point #
    validatesection(\@ValidMemLay,\@MemLay_MemAreas);

    #######################################################
    # generate array with all available Flash resources
    @retarr =();
    @retarr=GenAdrArray(\@MemLay_MemAreas, $MACHINE_Type);
    $String_C_Cfg_File .= $retarr[0];
    $String_H_Cfg_File .= $retarr[1];

    #######################################################
    # generate array with all available data resources
    @retarr =();
    @retarr=GenDataArray(@ValidMemLay);
    $String_C_Cfg_File .= $retarr[0];
    $String_H_Cfg_File .= $retarr[1];



    #######################################################
    # Generate sorted list of valid and used infoblock names
    # List is sorted according to the reccomended link order.
    foreach my $ValidIBName (@MemLay_ValidIBNames) {
        foreach my $Entry (@ValidMemLay) {
            if (($Entry->{ID} eq $ValidIBName) && ($Entry->{EXPORT} == 1)) {
                push @MemLay_ValidExportIBNames, $ValidIBName;
            }
        }
    }

    #################################################
    # small defines with machine type dependent values
    @retarr =();
    @retarr=MemLay_GenHwDependenDefs($MACHINE_Type, $MemLay_CBSysRamSize, $EcuSecu_Hsm_OnOff, \@MemLay_MemAreas);
    $String_H_LinkerCfg_File .= $retarr[0];
    $String_Export_File.= $retarr[1];

    ####################################################
    # MemLay_Areas
    @retarr =();
    @retarr=MemLay_Areas($MACHINE_Type,$EcuSecu_Hsm_OnOff,\@ValidMemLay,$tmpGlobData_h{rba_MemLay}->{rba_MemLayConfig}->{rba_MemLay_A2L_Start}->{content},$BuildEnv,\@MemLay_MemAreas);
    $String_Report_File .= $retarr[0];
    $String_H_LinkerCfg_File.= $retarr[1];
    $String_Export_File.= $retarr[2];

    ####################################################
    #    Link-Chain
    if( exists($tmpGlobData_h{rba_MemLay}->{rba_MemLayConfig}->{rba_MemLay_MemLinkAuto})||($tmpGlobData_h{rba_MemLay}->{rba_MemLayConfig}{rba_MemLay_MemLink}) )
    {
        @retarr =();
        @retarr = MemLay_LinkChain($tmpGlobData_h{rba_MemLay},\@MemLay_ValidIBNames,\@MemLay_ValidExportIBNames);
        $String_Report_File.= $retarr[0];
        $String_Export_File.= $retarr[1];
    }
    ####################################################
    #    Compatibility
    if( exists($tmpGlobData_h{rba_MemLay}->{rba_MemLayConfig}->{rba_MemLay_CompatibilityAuto})||($tmpGlobData_h{rba_MemLay}->{rba_MemLayConfig}{rba_MemLay_Compatibility}) )
    {
        @retarr =();
        @retarr =  MemLay_Compatibility($tmpGlobData_h{rba_MemLay},\@MemLay_ValidIBNames,\@MemLay_ValidExportIBNames);
        $String_Report_File.= $retarr[0];
        $String_Export_File.= $retarr[1];

    ####################################################
    # Defines for CompIDs
        $String_H_EpilogLinkerCfg_File .= MemLay_GenLastCompId(\@MemLay_ValidIBNames,$retarr[1]);
    }

    #################################################
    # Export project start address

	@retarr =();
	@retarr = MemLay_ProjectStartAddress($BuildEnv, $MACHINE_Type);
	$String_Export_File .= $retarr[0];
	$String_H_Cfg_File .= $retarr[1];

    #################################################
    # Export ABM address
    @retarr =();
    @retarr = MemLay_AbmAddress($MACHINE_Type,$tmpGlobData_h{rba_MemLay}->{rba_MemLayConfig}->{rba_MemLay_A2L_Start}->{content});
    $String_Export_File .= $retarr[0];

    #################################################
    # Generate CSA and Stack information
    if(($BuildEnv ne "HSM_")&&($BuildEnv ne "ECUSECU"))
    {
	    @retarr =();
	    @retarr = MemLay_CSA_Stack($tmpGlobData_h{rba_MemLay}->{rba_MemLayConfig},$MACHINE_Type);
	    $String_C_Cfg_File .= $retarr[0];
	    $String_H_Cfg_File .= $retarr[1];
	    $String_Report_File .= $retarr[2];
	    $String_H_LinkerCfg_File.= $retarr[3];
    }
    #################################################
    # RAM Init
    if($BuildEnv eq "ASW")
    {
        @retarr =();
        @retarr = MemLay_RamInitStruc($tmpGlobData_h{rba_MemLay}->{rba_MemLayConfig}->{z1RamInit},rba_MemLay_OutPut_Process->Out_RamInitCopy,rba_MemLay_OutPut_Process->Out_RamInitSet);

        $String_H_PrvCfg_File.= $retarr[0];
        $String_C_Cfg_File.= $retarr[1];
        $String_H_Cfg_File.= $retarr[2];
    }
    if( conf_process::IsModuleExistent('SIA_ACCPR') )
    {
        conf_process::Push( 'rba_MemLay', ["SIA_ACCPR", "SIA_ACCPR_MEMLAYBLOCK"], \@ValidMemLay);
	}

    #################################################
    $String_Export_File .= "  </CFGEXP>\n</CONF>\n";

    &generateOutput(
        \$String_H_LinkerCfg_File,
        \$String_C_Cfg_File,
        \$$target_path_arr[0],
        \$$target_path_arr[1],
        \$$target_path_arr[6],
        \$$target_path_arr[10],
        \$self_store_dir,
        \$String_Report_File,
        \$String_Export_File,
        \$String_H_Cfg_File,
        \$String_H_EpilogLinkerCfg_File,
        \$String_H_PrvCfg_File
    );
    debug (\%tmpGlobData_h, 'tmpGlobData_h');
    if (!($ErrorMsg eq "")) {
        conf_process::Log($ErrorMsg);conf_process::Exit($ErrorMsg);
    }
}

####################################################################################################
# generate function
####################################################################################################
sub generateOutput {
    my $MemLay_H_LinkerData           =  $_[0];
    my $MemLay_C_CfgData            =  $_[1];
    my $PtSrcDir                    =  $_[2];                    # Directory for generated files
    my $PtIncDir                    =  $_[3];                    # Directory for generated files
    my $PtReportDir                 =  $_[4];                    # Include path for generated files
    my $PtExportDir                 =  $_[5];                    # Include path for generated files
    my $self_store_dir_o            =  $_[6];
    my $report_o                    =  $_[7];
    my $CfgExp_o                    =  $_[8];
    my $MemLay_H_CfgData            =  $_[9];
    my $MemLay_H_Epilog_LinkerData    =  $_[10];
    my $MemLay_H_Priv_Data    =  $_[11];
    my $MemLay_H_Linker_String    = "";
    my $MemLay_H_Epilog_Linker_String  = "";
    my $MemLay_C_Cfg_String   = "";
    my $MemLay_H_Cfg_String = "";
    my $MemLay_H_Prv_Cfg_String = "";
    my $memlay_conf_ct = "rba_MemLay_Cfg.ct";
    my $memlay_Linker_ht = "rba_MemLay_Linker.ht";
    my $memlay_Prv_ht = "rba_MemLay_Prv_Cfg.ht";
    my $memlay_epilog_Linker_ht = "rba_MemLay_Epilog_Linker.ht";
    my $memlay_cfg_ht = "rba_MemLay_Cfg.ht";

    ################################################################################################
    # Generating conf c- and h file
    ################################################################################################
    local $/;   #extract the hole files by read operations

    conf_process::Log("# begin writing memlay header files ");

    # Linker conf h-file:
    open(MEMLAY_H_Linker_File, "< $$self_store_dir_o/$memlay_Linker_ht") or
       conf_process::Exit( "template file $$self_store_dir_o/$memlay_Linker_ht not existing" );
    $MemLay_H_Linker_String=<MEMLAY_H_Linker_File>;
    close(MEMLAY_H_Linker_File);
    $MemLay_H_Linker_String.= $$MemLay_H_LinkerData."\n#endif\n\n";

    # Linker conf priv h-file:
    open(MEMLAY_H_Prv_File, "< $$self_store_dir_o/$memlay_Prv_ht") or
       conf_process::Exit( "template file $$self_store_dir_o/$memlay_Prv_ht not existing" );
    $MemLay_H_Prv_Cfg_String=<MEMLAY_H_Prv_File>;
    close(MEMLAY_H_Prv_File);
    $MemLay_H_Prv_Cfg_String.= $$MemLay_H_Priv_Data."\n#endif\n\n";

    # Linker Epilog conf h-file:
    open(MemLay_H_Epilog_Linker_File, "< $$self_store_dir_o/$memlay_epilog_Linker_ht") or
       conf_process::Exit( "template file $$self_store_dir_o/$memlay_epilog_Linker_ht not existing" );
    $MemLay_H_Epilog_Linker_String=<MemLay_H_Epilog_Linker_File>;
    close(MemLay_H_Epilog_Linker_File);
    $MemLay_H_Epilog_Linker_String =~ s/<\/MEMLAY_EPILOG_DEFINES\/>/$$MemLay_H_Epilog_LinkerData\n\n/g;

    # private conf h-file
    open(MEMLAY_H_Cfg_File, "< $$self_store_dir_o/$memlay_cfg_ht") or
       conf_process::Exit( "template file $$self_store_dir_o/$memlay_cfg_ht not existing" );
    $MemLay_H_Cfg_String = <MEMLAY_H_Cfg_File>;
    close(MEMLAY_H_Cfg_File);

    $MemLay_H_Cfg_String =~ s/<\/MEMLAY_RAMINIT\/>/$$MemLay_H_CfgData/g;

    # Data for c file:
    open(MEMLAY_C_Cfg_File, "< $$self_store_dir_o/$memlay_conf_ct") or
       conf_process::Exit( "template file $$self_store_dir_o/$memlay_conf_ct not existing" );
    $MemLay_C_Cfg_String=<MEMLAY_C_Cfg_File>;
    close(MEMLAY_C_Cfg_File);
    $MemLay_C_Cfg_String .= $$MemLay_C_CfgData;

    # Define file names and write content into the files
    conf_process::GenerateFile($$PtIncDir ."/rba_MemLay_Linker_Cfg.h", $MemLay_H_Linker_String);
    conf_process::GenerateFile($$PtIncDir ."/rba_MemLay_Epilog_Linker_Cfg.h", $MemLay_H_Epilog_Linker_String);
    conf_process::GenerateFile($$PtIncDir ."/rba_MemLay_Cfg.h", $MemLay_H_Cfg_String);
    conf_process::GenerateFile($$PtSrcDir . "/rba_MemLay_Cfg.c", $MemLay_C_Cfg_String);
    conf_process::GenerateFile($$PtReportDir . "/rba_MemLay_Report.txt", $$report_o);
    conf_process::GenerateFile($$PtExportDir . "/rba_MemLay_Export.xml", $$CfgExp_o);
    conf_process::GenerateFile($$PtIncDir . "/rba_MemLay_Prv_Cfg.h", $MemLay_H_Prv_Cfg_String);

    conf_process::Log("...done.");
}

####################################################################################################
# Function
#
# \param
# \return
####################################################################################################
sub MemLay_Areas{
    my $MACHINE_Type       =$_[0];
    my $EcuSecu_Hsm_Status =$_[1];
    my $sub_ValidMemLay    =$_[2];
    my $BootCtrlStart      =$_[3];
    my $BuildEnvLocal      =$_[4];
    my $Sub_MemArea        =$_[5];
    my $TmpReport;
    my $ReturnReport;
    my $MemLayDefs1;
    my $CfgExp1;
    my $TmpValue;
    my $TmpValue1;
    my $TmpValue2;
    my $FlashSize;
    my $FlashAddr;
    $MemLayDefs1 .= "\n";
    $ReturnReport .= "CONFIGURED INFOBLOCKS\n"
              ."---------------------";
    $TmpReport = "";


    # Blocks with defined IB names
    foreach my $Entry (@{$sub_ValidMemLay})
    {
         if ($Entry->{IBNAMEFOUND} == 1)
         {
          # Check if HSM is configured as "ON"
          if ($EcuSecu_Hsm_Status eq "ON" )
           {
            # Check if the configured IB is ASW0
            if($Entry->{ID} eq "ASW0")
            {
             # Calculate the start address of last sector of the Flash
             foreach $_(@$Sub_MemArea)
             {
              if($_->{TYPE} eq "Flash")
               {
                $FlashSize = $_->{SIZE};
                $FlashAddr = $_->{ADDR};
                }
              }
              $TmpValue2= $FlashAddr + $FlashSize - 0x40000;
              $TmpValue1= hex($Entry->{ENDADR}) ;
              if($TmpValue1 >= $TmpValue2)
              {
               $ErrorMsg .= ("# MEMLAY Config Error: HSM requires that ASW0 should not use the last flash sector. !\n");
              }
             }
            }
            $MemLayDefs1 .=
             "/* Memlay layout configuration of ". $Entry->{ID}." */\n".
             sprintf("%-36s", "#define RBA_MEMLAY_".$Entry->{ID}."_START ")."RBA_MEMLAY_UL(".$Entry->{STARTADR}.")\n".
             sprintf("%-36s", "#define RBA_MEMLAY_".$Entry->{ID}."_END ")  ."RBA_MEMLAY_UL(".$Entry->{ENDADR}.")\n";
            $TmpReport .= "\n\n"
                       . "ID of block:             $Entry->{ID}\n"
                       . "Start address of block:        $Entry->{STARTADR}\n"
                       . "End address of block:          $Entry->{ENDADR}\n"
                       . "Memtype:                       $Entry->{MEMTYPE}\n"
                       . "Progtype:                      $Entry->{PROGTYPE}\n"
                       . "Memtypeattib:                  $Entry->{MEMTYPEATTIB}\n"
                       . "DisableFillPattern:            $Entry->{DISFILLPATTERN}\n";

            # If global export is configured and for specific block export is set TRUE
            if ($Entry->{EXPORT} == 1)
            {
                my $EndAddress;
                my $StartAddress;

                # Calculate size of epilog which must be split as reserved area in core config exporter
                $EndAddress = sprintf("0x%X",(hex($Entry->{ENDADR}) - MEMLAY_SIZE_OF_SIG));
                if ($Entry->{ID} =~ m/(ASW0|ASW1|ASW2|ASW3|DS0|DS1|VDS)/)
                {

                	WriteCfgExpSec(
                    \$CfgExp1,
                    $Entry->{ID},               # IBNAME
                    $Entry->{STARTADR},         # START
                    $EndAddress,                # END
                    $Entry->{MEMTYPE},          # MEMTYPE
                    $Entry->{PROGTYPE},         # PROGTYPE
                    $Entry->{MEMTYPEATTIB},     # MEMTYPEATTRIB
                    "__".$Entry->{ID}."_START", # Start Linkerlabel
                    "__".$Entry->{ID}."_END",  # End Linkerlabel
					$Entry->{DISFILLPATTERN});   # DISFILLPATTERN

                    # Add reserved area for epilog
                    # Increment end address for new start address
                    $StartAddress  = sprintf("0x%X", hex($EndAddress) + 0x01);

                    WriteCfgExpSec(
                    \$CfgExp1,
                    $Entry->{ID}."_SIG",        # IBNAME
                    $StartAddress,              # START
                    $Entry->{ENDADR},           # END
                    $Entry->{MEMTYPE},          # MEMTYPE
                    "Reserved",                 # PROGTYPE
                    $Entry->{MEMTYPEATTIB},     # MEMTYPEATTRIB
                    "__".$Entry->{ID}."_EPILOG_START", # Start Linkerlabel
                    "__".$Entry->{ID}."_EPILOG_END",  # End Linkerlabel
					$Entry->{DISFILLPATTERN});   # DISFILLPATTERN
                }
                else
                {
                    if($Entry->{ID} eq "BOOTCTRL")
                    {
                        WriteCfgExpSec(
                        \$CfgExp1,
                        "ABM_Section",              # IBNAME
                        $BootCtrlStart,             # START
                        sprintf("0x%X", (Memlay_AnyToInt($Entry->{STARTADR}) -1)),    # END
                        "Flash",                    # MEMTYPE
                        "Reserved",                 # PROGTYPE
                        "Intern",                   # MEMTYPEATTRIB
                        "",                         # Start Linkerlabel
                        "",                         # End Linkerlabel
						$Entry->{DISFILLPATTERN});  # DISFILLPATTERN
                    }

                	WriteCfgExpSec(
                    \$CfgExp1,
                    $Entry->{ID},               # IBNAME
                    $Entry->{STARTADR},         # START
                    $Entry->{ENDADR},           # END
                    $Entry->{MEMTYPE},          # MEMTYPE
                    $Entry->{PROGTYPE},         # PROGTYPE
                    $Entry->{MEMTYPEATTIB},     # MEMTYPEATTRIB
                    "",                         # Start Linkerlabel
                    "",                         # End Linkerlabel
				    $Entry->{DISFILLPATTERN});  # DISFILLPATTERN
                }
            }
            $MemLayDefs1 .= "\n";
        }
    }

    if ($TmpReport eq "") {
        $ReturnReport .= "\n - none\n\n";
    }
    else {
        $ReturnReport .= $TmpReport;
    }
    # Generate Memlay sections for user defined IB names
    $ReturnReport .= "\n\nAREAS WITHOUT INFOBLOCKS\n"
                  ."------------------------";
    $TmpReport = "";
    # User defined Blocks
    $MemLayDefs1 .= "/* User defined memory blocks */\n";
    foreach my $Entry (@{$sub_ValidMemLay})
    {
        if ($Entry->{IBNAMEFOUND} == 0)
        {
            $MemLayDefs1 .=
             "/* Memlay layout configuration of ". $Entry->{ID}." */\n".
             sprintf("%-36s", "#define RBA_MEMLAY_".$Entry->{ID}."_START ")."RBA_MEMLAY_UL(".$Entry->{STARTADR}.")\n".
             sprintf("%-36s", "#define RBA_MEMLAY_".$Entry->{ID}."_END ")  ."RBA_MEMLAY_UL(".$Entry->{ENDADR}.")\n";
            $TmpReport .= "\n\n"
                       . "ID of block:             $Entry->{ID}\n"
                       . "Start address of block:        $Entry->{STARTADR}\n"
                       . "End address of block:          $Entry->{ENDADR}\n"
                       . "Memtype:                       $Entry->{MEMTYPE}\n"
                       . "Progtype:                      $Entry->{PROGTYPE}\n"
                       . "Memtypeattib:                  $Entry->{MEMTYPEATTIB}\n"
                       . "DisableFillPattern:            $Entry->{DISFILLPATTERN}\n";

            if ($Entry->{EXPORT} == 1)
            {
                if (exists $Entry->{LINKERLABELSTART} )
                {
                	WriteCfgExpSec(
                    \$CfgExp1,
                    $Entry->{ID},               # IBNAME
                    $Entry->{STARTADR},         # START
                    $Entry->{ENDADR},           # END
                    $Entry->{MEMTYPE},          # MEMTYPE
                    $Entry->{PROGTYPE},         # PROGTYPE
                    $Entry->{MEMTYPEATTIB},     # MEMTYPEATTRIB
                    $Entry->{LINKERLABELSTART}, # Start Linkerlabel
                    $Entry->{LINKERLABELEND},   # End Linkerlabel
					$Entry->{DISFILLPATTERN});  # DISFILLPATTERN
                }
                else
                {
                	WriteCfgExpSec(
                    \$CfgExp1,
                    $Entry->{ID},               # IBNAME
                    $Entry->{STARTADR},         # START
                    $Entry->{ENDADR},           # END
                    $Entry->{MEMTYPE},          # MEMTYPE
                    $Entry->{PROGTYPE},         # PROGTYPE
                    $Entry->{MEMTYPEATTIB},     # MEMTYPEATTRIB
                    "",                         # Start Linkerlabel
                    "",                        # End Linkerlabel
					$Entry->{DISFILLPATTERN});  # DISFILLPATTERN
                }

            }
            $MemLayDefs1 .= "\n";
        }
    }
    if ($TmpReport eq "") {
        $ReturnReport .= "\n - none\n\n";
    }
    else {
        $ReturnReport .= $TmpReport;
    }
    return($ReturnReport, $MemLayDefs1, $CfgExp1 );
}

####################################################################################################
# Function
# Generate the strings for export- and report files with the link chain.
# The chain can be configured or auto generated.
# \param
# \return
####################################################################################################
sub MemLay_LinkChain {
    my $PtMemData = $_[0];
    my $MemLay_ValidIBNames2= $_[1];
    my $MemLay_ValidExportIBNames2= $_[2];
    my $MEMLAYMemlinkAuto       = "NO";
    my @hashMEMLAYLinks;
    my @ValidLink = ();     # Validated infoblock link list
    my $TmpReport;
    my $TmpExport;
    my $CfgExp2=();

    if (exists $PtMemData->{rba_MemLayConfig}->{rba_MemLay_MemLinkAuto})
    {
        $MEMLAYMemlinkAuto = $PtMemData->{rba_MemLayConfig}->{rba_MemLay_MemLinkAuto}->{content};
        if (($MEMLAYMemlinkAuto ne "YES") && ($MEMLAYMemlinkAuto ne "NO"))
        {
            $ErrorMsg .= ("# MEMLAY Config Error: MEMLAY_MEMLINK_AUTO must be either YES or NO!\n");
        }
    }

    if (exists  $PtMemData->{rba_MemLayConfig}{rba_MemLay_MemLink})
    {
        if ($MEMLAYMemlinkAuto eq "YES") {
            $ErrorMsg .= ("# MEMLAY Config Error: MEMLAY_MEMLINK_AUTO and MEMLAY_MEMLINK must not be used ".
                       "at the same time!\n");
        }
		@hashMEMLAYLinks=@{$PtMemData->{rba_MemLayConfig}->{rba_MemLay_MemLink}};
    }

    # Generate links of memory blocks automatically, if requested
    if ($MEMLAYMemlinkAuto eq "YES") {
        my $IBName = "";

        foreach my $NextIBName (@$MemLay_ValidExportIBNames2) {
            if ($IBName ne "") {
                push @ValidLink,
                ({
                    IBNAME => $IBName,
                    IBNEXT => $NextIBName
                });
            }
            $IBName = $NextIBName;
        }
    }
    else
    {
        # Check and copy links of memory blocks
        foreach my $Link (@hashMEMLAYLinks) {
            $Link->{rba_MemLay_IbName}->{content} =~ s/\s*//g;
            $Link->{rba_MemLay_IbName}->{content} =~ tr/a-z/A-Z/;
            if (!CheckIBNameValidExport(\$Link->{rba_MemLay_IbName}->{content},\@$MemLay_ValidExportIBNames2)) {
                $ErrorMsg .= ("# MEMLAY Config Error: Configured IBNAME ".
                           $Link->{rba_MemLay_IbName}->{content} . " is not supported as Link!\n");
            }

            $Link->{rba_MemLay_IbNext}->{content} =~ s/\s*//g;
            $Link->{rba_MemLay_IbNext}->{content} =~ tr/a-z/A-Z/;
            if (!CheckIBNameValidExport(\$Link->{rba_MemLay_IbNext}->{content},\@$MemLay_ValidExportIBNames2)) {
                $ErrorMsg .= ("# MEMLAY Config Error: Configured IBNEXT ".
                           $Link->{rba_MemLay_IbNext}->{content} . " is not supported as Link !\n");
            }

            push @ValidLink,
            ({
                IBNAME => $Link->{rba_MemLay_IbName}->{content},
                IBNEXT => $Link->{rba_MemLay_IbNext}->{content}
            });
        }

        # Check that the link chain is along the @MemLay_ValidIBNames

        foreach $_(@ValidLink)
	    {
	    	my $CompStart =$_->{IBNAME} ;
	    	my $CompRel =$_->{IBNEXT} ;
	    	my $fnd=0;

	    	foreach my $ValElm (@$MemLay_ValidExportIBNames2)
	    	{
	    		if($fnd == 1)
	    		{
	    			if($ValElm eq $CompRel)
	    			{
	    				$fnd=2;
	    			}
	    		    else
	    		    {
	    		    	$ErrorMsg .= ("# MEMLAY Config Error: The Link chain is not in right order. !\n");
	    		    }
	    		}
	    		elsif(($fnd==0) && $CompStart eq $ValElm)
	    		{
	    			$fnd=1;
	    		}
	    	}
	    }

    }
    # Generate Link information
    $TmpReport .= "\n\nCONFIGURED LINKS of INFOBLOCKS\n"
                  ."------------------------------";
    if ($MEMLAYMemlinkAuto eq "YES") {
        $TmpReport .= "\nAutomatically generated from InfoBlocks!";
    }
    foreach my $Link (@ValidLink) {
        $TmpReport .= "\n\nID of block:\t\t\t$Link->{IBNAME}\n"
                   . "ID of linked (next) block:\t". $Link->{IBNEXT}."\n";

        $TmpExport = rba_MemLay_OutPut_Process->Out_CFGEXP_MEMLINK;
        $TmpExport =~ s/REPLACE_IBNAME/$Link->{IBNAME}/;
        $TmpExport =~ s/REPLACE_IBNEXT/$Link->{IBNEXT}/;
        $CfgExp2 .=$TmpExport;
    }
    return($TmpReport,$CfgExp2);
}

####################################################################################################
# Function:
# Generate the strings for export- and report files with compatibility chain. The chain can be
# configured or auto generated.
####################################################################################################
sub MemLay_Compatibility {
    my $PtMemData = $_[0];
    my $MemLay_ValidIBNames3= $_[1];
    my $MemLay_ValidExportIBNames3= $_[2];
    my $MEMLAYCompatibilityAuto = "NO";
    my @hashMEMLAYComp;
    my @ValidComp = ();     # Validated infoblock compatibility link list
    my $TmpReport;
    my $TmpExport;
    my $CfgExp3="";

    if (exists $PtMemData->{rba_MemLayConfig}->{rba_MemLay_CompatibilityAuto}) {
        $MEMLAYCompatibilityAuto = $PtMemData->{rba_MemLayConfig}->{rba_MemLay_CompatibilityAuto}->{content};
        if (($MEMLAYCompatibilityAuto ne "YES") && ($MEMLAYCompatibilityAuto ne "NO")) {
            $ErrorMsg .= ("# MEMLAY Config Error: MEMLAY_COMPATIBILITY_AUTO must be either YES or NO!\n");
        }
    }
    if (exists $PtMemData->{rba_MemLayConfig}->{rba_MemLay_Compatibility}) {
        if ($MEMLAYCompatibilityAuto eq "YES") {
            $ErrorMsg .= ("# MEMLAY Config Error: MEMLAY_COMPATIBILITY_AUTO and MEMLAY_COMPABILITY must not ".
                       "be used at the same time!\n");
        }
        @hashMEMLAYComp = @{$PtMemData->{rba_MemLayConfig}->{rba_MemLay_Compatibility}};
    }

    if ($MEMLAYCompatibilityAuto eq "YES") {
        # Generate compatibility requirements
        my $LastBlock = "";
        my $CurrentBlock = "";
        my $Tmp = 0;
        # Start Compatibility at ASW0.
        # Compatibilty should not start with BootCtrl, EcuSecSrv, CB.
        while (($Tmp < @$MemLay_ValidIBNames3) && (@$MemLay_ValidIBNames3[$Tmp] ne "ASW0" )) {
            $Tmp++;
        }

        while ($Tmp < @$MemLay_ValidIBNames3) {
            if (CheckIBNameValidExport(\@$MemLay_ValidIBNames3[$Tmp],\@$MemLay_ValidExportIBNames3)) {
                $CurrentBlock = @$MemLay_ValidIBNames3[$Tmp];
                if ($LastBlock ne "") {
                    push @ValidComp,
                    ({
                        CSNAME     => $CurrentBlock,
                        DEPENDENCY => $LastBlock
                    });
                }
                $LastBlock = $CurrentBlock;
            }
            $Tmp++;
        }
    }
    else
    {
        # Check of compatibility
        foreach my $Comp (@hashMEMLAYComp) {
            $Comp->{rba_MemLay_CsName}->{content} =~ s/\s*//g;
            $Comp->{rba_MemLay_CsName}->{content} =~ tr/a-z/A-Z/;

            if (!CheckIBNameValidExport(\$Comp->{rba_MemLay_CsName}->{content},\@$MemLay_ValidExportIBNames3)) {
                $ErrorMsg .= ("# MEMLAY Config Error: Configured CSNAME ".
                           $Comp->{rba_MemLay_CsName}->{content} . " is not supported as Link!\n");
            }
            $Comp->{rba_MemLay_Dependency}->{content} =~ s/\s*//g;
            $Comp->{rba_MemLay_Dependency}->{content} =~ tr/a-z/A-Z/;

            if (!CheckIBNameValidExport(\$Comp->{rba_MemLay_Dependency}->{content},\@$MemLay_ValidExportIBNames3)) {
                $ErrorMsg .= ("# MEMLAY Config Error: Configured DEPENDENCY ".
                           $Comp->{rba_MemLay_Dependency}->{content} . " is not supported as Link!\n");
            }
            push @ValidComp,
            ({
                CSNAME     => $Comp->{rba_MemLay_CsName}->{content},
                DEPENDENCY => $Comp->{rba_MemLay_Dependency}->{content}
            });
        }

        # Check that the compatibility chain is allong the link chain start with the end
        # This is necessary because rba_MemLay_CompIdLast_u64 and rba_MemLay_CompIdDs0Ref_u64 calculation base on link chain and compatibility chain are related

        foreach $_(@ValidComp)
	    {
	    	my $CompStart =$_->{DEPENDENCY} ;
	    	my $CompRel =$_->{CSNAME} ;
	    	my $fnd=0;

	    	foreach my $ValElm (@$MemLay_ValidExportIBNames3)
	    	{
	    		if($fnd == 1)
	    		{
	    			if($ValElm eq $CompRel)
	    			{
	    				$fnd=2;
	    			}
	    		    else
	    		    {
	    		    	$ErrorMsg .= ("# MEMLAY Config Error: The compatibility chain is not in right order. !\n");
	    		    }
	    		}
	    		elsif(($fnd==0) && $CompStart eq $ValElm)
	    		{
	    			$fnd=1;
	    		}
	    	}
	    }
    }


    # Generate Compatibility information
    $TmpReport .= "\n\nCONFIGURED COMPATIBILITY\n"
                  ."----------------------";
    if ($MEMLAYCompatibilityAuto eq "YES") {
        $TmpReport .= "\nAutomatically generated from InfoBlocks!";
    }
    foreach my $Comp (@ValidComp) {
           $TmpReport .= "\n\nCS area (1.Instance):\t\t$Comp->{CSNAME}\n".
                         "CS area (2.Instance):\t\t$Comp->{DEPENDENCY}\n";

           $TmpExport = rba_MemLay_OutPut_Process->Out_CFGEXP_MEMCOMP;
           $TmpExport =~ s/REPLACE_CSNAME/$Comp->{CSNAME}/;
           $TmpExport =~ s/REPLACE_DEPENDENCY/$Comp->{DEPENDENCY}/;
           $CfgExp3 .=$TmpExport;
    }
    return ($TmpReport,$CfgExp3);
}

####################################################################################################
# Function Sets memory areas according to machine subtype.
#
# \param
# \retval    array with memory areas
####################################################################################################
sub MemLay_SetMemArea {
    my $MachineType= $_[0];
    my @sub1_MemLay_MemAreas=();

    if($MachineType eq "MCU_RB_IFX_UC1_DEV2_B")
    {
         @sub1_MemLay_MemAreas = (
         # ID           MEMTYPE        32Bit Address     size
         {ID=>""      , TYPE=>"Flash", ADDR=>0x80000000, SIZE=>0x280000 }, # Internal Flash
         {ID=>"OLDA"  , TYPE=>"Ram"  , ADDR=>0xAFE70000, SIZE=>  0x8000 }, # OLDA-RAM
         {ID=>""      , TYPE=>"EdRam" ,ADDR=>0xBF000000, SIZE=> 0x80000 }, # Emulation Device RAM
         {ID=>"PRAM0" , TYPE=>"Ram"  , ADDR=>0x70100000, SIZE=>  0x4000 }, # PMI Scratch-Pad RAM CPU0
         {ID=>"PRAM1" , TYPE=>"Ram"  , ADDR=>0x60100000, SIZE=>  0x8000 }, # PMI Scratch-Pad RAM CPU1
         {ID=>"RAM0"  , TYPE=>"Ram"  , ADDR=>0x70000000, SIZE=> 0x12000 }, # DMI RAM    CPU0
         {ID=>"RAM1"  , TYPE=>"Ram"  , ADDR=>0x60000000, SIZE=> 0x1E000 }, # DMI RAM    CPU1
        );
    }
    if(($MachineType eq "MCU_RB_IFX_UC1_DEV3_B") ||
       ($MachineType eq "MCU_RB_IFX_UC1_DEV3_C") ||
       ($MachineType eq "MCU_RB_IFX_UC1_DEV3_D"))
    {
         @sub1_MemLay_MemAreas = (
         # ID           MEMTYPE        32Bit Address     size
         {ID=>""      , TYPE=>"Flash", ADDR=>0x80000000, SIZE=>0x400000 }, # Internal Flash
         {ID=>"OLDA"  , TYPE=>"Ram"  , ADDR=>0xAFE70000, SIZE=>  0x8000 }, # OLDA-RAM
         {ID=>"SYSRAM", TYPE=>"Ram"  , ADDR=>0xB0000000, SIZE=>  0x8000 }, # LMU Overlay RAM
         {ID=>""      , TYPE=>"EdRam" ,ADDR=>0xBF000000, SIZE=>0x100000 }, # Emulation Device RAM
         {ID=>"PRAM0" , TYPE=>"Ram"  , ADDR=>0x70100000, SIZE=>  0x6000 }, # PMI Scratch-Pad RAM CPU0
         {ID=>"PRAM1" , TYPE=>"Ram"  , ADDR=>0x60100000, SIZE=>  0x8000 }, # PMI Scratch-Pad RAM CPU1
         {ID=>"PRAM2" , TYPE=>"Ram"  , ADDR=>0x50100000, SIZE=>  0x8000 }, # PMI Scratch-Pad RAM CPU2
         {ID=>"RAM0"  , TYPE=>"Ram"  , ADDR=>0x70000000, SIZE=> 0x1C000 }, # DMI RAM    CPU0
         {ID=>"RAM1"  , TYPE=>"Ram"  , ADDR=>0x60000000, SIZE=> 0x1E000 }, # DMI RAM    CPU1
         {ID=>"RAM2"  , TYPE=>"Ram"  , ADDR=>0x50000000, SIZE=> 0x1E000 }, # DMI RAM    CPU2
        );
    }
    if($MachineType eq "MCU_RB_IFX_UC1_DEV4_B")
    {
         @sub1_MemLay_MemAreas = (
         # ID           MEMTYPE        32Bit Address     size
         {ID=>""      , TYPE=>"Flash", ADDR=>0x80000000, SIZE=>0x800000 }, # Internal Flash
         {ID=>"OLDA"  , TYPE=>"Ram"  , ADDR=>0xAFE70000, SIZE=>  0x8000 }, # OLDA-RAM
         {ID=>"SYSRAM", TYPE=>"Ram"  , ADDR=>0xB0000000, SIZE=>  0x8000 }, # LMU Overlay RAM
         {ID=>""      , TYPE=>"EdRam" ,ADDR=>0xBF000000, SIZE=>0x200000 }, # Emulation Device RAM
         {ID=>"PRAM0" , TYPE=>"Ram"  , ADDR=>0x70100000, SIZE=>  0x8000 }, # PMI Scratch-Pad RAM CPU0
         {ID=>"PRAM1" , TYPE=>"Ram"  , ADDR=>0x60100000, SIZE=>  0x8000 }, # PMI Scratch-Pad RAM CPU1
         {ID=>"PRAM2" , TYPE=>"Ram"  , ADDR=>0x50100000, SIZE=>  0x8000 }, # PMI Scratch-Pad RAM CPU2
         {ID=>"RAM0"  , TYPE=>"Ram"  , ADDR=>0x70000000, SIZE=> 0x1E000 }, # DMI RAM    CPU0
         {ID=>"RAM1"  , TYPE=>"Ram"  , ADDR=>0x60000000, SIZE=> 0x3C000 }, # DMI RAM    CPU1
         {ID=>"RAM2"  , TYPE=>"Ram"  , ADDR=>0x50000000, SIZE=> 0x3C000 }, # DMI RAM    CPU2
        );
    }
	if($MachineType eq "MCU_RB_JDP_UC1_DEV1")
    {
         @sub1_MemLay_MemAreas = (
         {ID=>""      , TYPE=>"Flash", ADDR=>0x09000000, SIZE=> 0x180000}, # Internal Flash
         {ID=>"RAM0", TYPE=>"Ram"  , ADDR=>0x40000000, SIZE=> 0x10000}, # SYSRAM
        );
    }
    if($MachineType eq "MCU_RB_JDP_UC1_DEV2_C2")
    {
         @sub1_MemLay_MemAreas = (
         # ID           MEMTYPE        32Bit Address     size
         {ID=>""      , TYPE=>"Flash", ADDR=>0x08FC0000, SIZE=>0x280000}, # Internal Flash
         {ID=>"SYSRAM", TYPE=>"Ram"  , ADDR=>0x40000000, SIZE=> 0x10000}, # LMU Overlay RAM
         {ID=>""      , TYPE=>"EdRam" ,ADDR=>0x0C000000, SIZE=>0x100000}, # Emulation Device RAM
         {ID=>"PRAM1" , TYPE=>"Ram"  , ADDR=>0x50000000, SIZE=>  0x4000}, # PMI Scratch-Pad RAM CPU1
         {ID=>"PRAM0" , TYPE=>"Ram"  , ADDR=>0x52000000, SIZE=>  0x4000}, # PMI Scratch-Pad RAM CPU0
         {ID=>"RAM1"  , TYPE=>"Ram"  , ADDR=>0x50800000, SIZE=> 0x10000}, # DMI RAM    CPU1
         {ID=>"RAM0"  , TYPE=>"Ram"  , ADDR=>0x52800000, SIZE=>  0xC000}, # DMI RAM    CPU0
        );
    }
    if($MachineType eq "MCU_RB_JDP_UC1_DEV3_C2")
    {
         @sub1_MemLay_MemAreas = (
         # ID           MEMTYPE        32Bit Address     size
         {ID=>""      , TYPE=>"Flash", ADDR=>0x08FC0000, SIZE=>0x3C0000}, # Internal Flash
         {ID=>"SYSRAM", TYPE=>"Ram"  , ADDR=>0x40000000, SIZE=> 0x20000}, # LMU Overlay RAM
         {ID=>""      , TYPE=>"EdRam" ,ADDR=>0x0C000000, SIZE=>0x100000}, # Emulation Device RAM
         {ID=>"PRAM1" , TYPE=>"Ram"  , ADDR=>0x50000000, SIZE=>  0x4000}, # PMI Scratch-Pad RAM CPU1
         {ID=>"PRAM2" , TYPE=>"Ram"  , ADDR=>0x51000000, SIZE=>  0x4000}, # PMI Scratch-Pad RAM CPU2
         {ID=>"PRAM0" , TYPE=>"Ram"  , ADDR=>0x52000000, SIZE=>  0x4000}, # PMI Scratch-Pad RAM CPU0
         {ID=>"RAM1"  , TYPE=>"Ram"  , ADDR=>0x50800000, SIZE=> 0x10000}, # DMI RAM    CPU1
         {ID=>"RAM2"  , TYPE=>"Ram"  , ADDR=>0x51800000, SIZE=> 0x10000}, # DMI RAM    CPU2
         {ID=>"RAM0"  , TYPE=>"Ram"  , ADDR=>0x52800000, SIZE=> 0x10000}, # DMI RAM    CPU0
        );
    }
    if($MachineType eq "MCU_RB_JDP_UC1_DEV4_C2")
    {
         @sub1_MemLay_MemAreas = (
         # ID           MEMTYPE        32Bit Address     size
         {ID=>""      , TYPE=>"Flash", ADDR=>0x08FC0000, SIZE=>0x7C0000}, # Internal Flash
         {ID=>"SYSRAM", TYPE=>"Ram"  , ADDR=>0x40000000, SIZE=> 0x60000}, # LMU Overlay RAM
         {ID=>""      , TYPE=>"EdRam" ,ADDR=>0x0C000000, SIZE=>0x200000}, # Emulation Device RAM
         {ID=>"PRAM1" , TYPE=>"Ram"  , ADDR=>0x50000000, SIZE=>  0x4000}, # PMI Scratch-Pad RAM CPU1
         {ID=>"PRAM2" , TYPE=>"Ram"  , ADDR=>0x51000000, SIZE=>  0x4000}, # PMI Scratch-Pad RAM CPU2
         {ID=>"PRAM0" , TYPE=>"Ram"  , ADDR=>0x52000000, SIZE=>  0x4000}, # PMI Scratch-Pad RAM CPU0
         {ID=>"RAM1"  , TYPE=>"Ram"  , ADDR=>0x50800000, SIZE=> 0x10000}, # DMI RAM    CPU1
         {ID=>"RAM2"  , TYPE=>"Ram"  , ADDR=>0x51800000, SIZE=> 0x10000}, # DMI RAM    CPU2
         {ID=>"RAM0"  , TYPE=>"Ram"  , ADDR=>0x52800000, SIZE=> 0x10000}, # DMI RAM    CPU0
        );
    }
    if($MachineType eq "MCU_RB_ST_UC1_DEV3PLUS_C1")
    {
         @sub1_MemLay_MemAreas = (
         # ID           MEMTYPE        32Bit Address     size
         {ID=>""      , TYPE=>"Flash", ADDR=>0x08FC0000, SIZE=>0x600000}, # Internal Flash
         {ID=>"SYSRAM", TYPE=>"Ram"  , ADDR=>0x40058000, SIZE=> 0x28000}, # SYSRAM 0
         {ID=>"SYSRAM1",TYPE=>"Ram"  , ADDR=>0x40080000, SIZE=> 0x28000}, # SYSRAM 1
         {ID=>"SYSRAM2",TYPE=>"Ram"  , ADDR=>0x400A8000, SIZE=> 0x40000}, # SYSRAM 2
         {ID=>"SYSRAM3",TYPE=>"Ram"  , ADDR=>0x400E8000, SIZE=> 0x10000}, # SYSRAM 3
         {ID=>""      , TYPE=>"EdRam" ,ADDR=>0x0C000000, SIZE=>0x200000}, # Emulation Device RAM
         {ID=>"PRAM1" , TYPE=>"Ram"  , ADDR=>0x50000000, SIZE=>  0x4000}, # PMI Scratch-Pad RAM CPU1
         {ID=>"PRAM2" , TYPE=>"Ram"  , ADDR=>0x51000000, SIZE=>  0x4000}, # PMI Scratch-Pad RAM CPU2
         {ID=>"PRAM0" , TYPE=>"Ram"  , ADDR=>0x52000000, SIZE=>  0x4000}, # PMI Scratch-Pad RAM CPU0
         {ID=>"RAM1"  , TYPE=>"Ram"  , ADDR=>0x50800000, SIZE=> 0x10000}, # DMI RAM    CPU1
         {ID=>"RAM2"  , TYPE=>"Ram"  , ADDR=>0x51800000, SIZE=> 0x10000}, # DMI RAM    CPU2
         {ID=>"RAM0"  , TYPE=>"Ram"  , ADDR=>0x52800000, SIZE=>  0x8000}, # DMI RAM    CPU0
        );
    }
 return (@sub1_MemLay_MemAreas);
}

####################################################################################################
# Function for getting all fix defined ram areas.
#
# Returns all fix defined ram areas, depending on machine type.
#
# \return  Array which contanins all ram areas for this machine type.
# \retval  none
####################################################################################################
sub MemLay_GetRamDef {
    my @sub2_MemLay_MemAreas =@_;
    my @AddRamDef = ();

    # push Ram definitions
    foreach (@sub2_MemLay_MemAreas)
    {
        # only named RAM areas are copied.
        if (($_->{ID} ne "") && ($_->{TYPE} eq "Ram") && ($_->{SIZE} > 0))
        {
            push @AddRamDef,
            ({
                ID           => $_->{ID},
                STARTADR     => sprintf("0x%X", $_->{ADDR}),
                ENDADR       => sprintf("0x%X", $_->{ADDR} + $_->{SIZE} - 1),
                PROGTYPE     => "Variables",
                MEMTYPE      => "Ram",
                MEMTYPEATTIB => "Intern",
                LINKERLABELSTART =>"",
                LINKERLABELEND =>"",
                IBNAMEFOUND  => 0,
                EXPORT       => 1,
                DISFILLPATTERN => "NO"
            });
        }
    }
    return (@AddRamDef);
}

####################################################################################################
# Function for checking if a IB name is valid and exported.
#
# Checks if given IB name is valid and exported by the current project.
#
# \param   IB name for checking.
# \return  0: IB name not valid, 1: IB name valid
# \retval  none
####################################################################################################
sub CheckIBNameValidExport {
    my $CheckIB = $_[0];
    my $MemLay_ValidExportIBNames1= $_[1];
    my $TestName;

    foreach $TestName (@$MemLay_ValidExportIBNames1) {
         if ($$CheckIB eq $TestName) {
              return 1;
         }
    }
    return 0;
}

####################################################################################################
# Function for generating CFGEXP_SEC in config exporter.
#
# \param   string at which the text should be appended.
# \param   IBNAME
# \param   START
# \param   END
# \param   MEMTYPE
# \param   PROGTYPE
# \param   MEMTYPEATTRIB
# \return  none
# \retval  none
####################################################################################################
sub WriteCfgExpSec {
    my $stringToWrite = $_[0];
    my $IBNAME        = $_[1];
    my $START         = $_[2];
    my $END           = $_[3];
    my $MEMTYPE       = $_[4];
    my $PROGTYPE      = $_[5];
    my $MEMTYPEATTRIB = $_[6];
    my $STARTLINKLABEL= $_[7];
    my $ENDLINKLABEL  = $_[8];
	my $DISFILLPATTERN= $_[9];
    my $MapAddress =0;
    my $Tmp;
    $Tmp=hex($START)+0x120;
    $Tmp=sprintf("0x%X", $Tmp);

    $$stringToWrite .= "    <CFGEXP_SEC>\n".
                       "      <CFGEXP_IBNAME>$IBNAME</CFGEXP_IBNAME>\n".
                       "      <CFGEXP_START>$START</CFGEXP_START>\n".
                       "      <CFGEXP_END>$END</CFGEXP_END>\n";

    if($STARTLINKLABEL ne "")
    {
        $$stringToWrite .= "      <CFGEXP_STARTLINKLABEL>$STARTLINKLABEL</CFGEXP_STARTLINKLABEL>\n".
                           "      <CFGEXP_ENDLINKLABEL>$ENDLINKLABEL</CFGEXP_ENDLINKLABEL>\n";
    }

    $$stringToWrite .= "      <CFGEXP_MAP>$MapAddress</CFGEXP_MAP>\n".
                       "      <CFGEXP_MEMTYPE>$MEMTYPE</CFGEXP_MEMTYPE>\n".
                       "      <CFGEXP_PROGTYPE>$PROGTYPE</CFGEXP_PROGTYPE>\n".
                       "      <CFGEXP_MEMTYPEATTIB>$MEMTYPEATTRIB</CFGEXP_MEMTYPEATTIB>\n".
					   "      <CFGEXP_DISFILLPAT>$DISFILLPATTERN</CFGEXP_DISFILLPAT>\n";

    if($IBNAME =~ m/(ASW0|ASW1|ASW2|ASW3|DS0|DS1|VDS)(?=$)/)
    {
        $$stringToWrite .= "      <CFGEXP_ADDRVALIDPAT>$START</CFGEXP_ADDRVALIDPAT>\n".
                           "      <CFGEXP_SIZEVALIDPAT>0x100</CFGEXP_SIZEVALIDPAT>\n".
                           "      <CFGEXP_ADDRINVALIDPAT>$Tmp</CFGEXP_ADDRINVALIDPAT>\n".
                           "      <CFGEXP_INVALIDPAT>0x00044408000004009011000208408C0090508808031010614000280812047640</CFGEXP_INVALIDPAT>\n";
    }

    $$stringToWrite .= "    </CFGEXP_SEC>\n";
}

####################################################################################################
# Function for accumulate outputs for generated files.
#
# \param   new text for appending.
# \param   string at which the text should be appended.
# \return  none
# \retval  none
####################################################################################################
sub WriteFile {
    my $stringToAppend = $_[0];
    my $stringToWrite  = $_[1];

    $$stringToWrite .= $stringToAppend;
}

####################################################################################################
# Function for checking address range.
#
# Checks if the start address is less than end and phsy. end address must be greater than
# the start address.
# \param   hash which contains start address, end address address
# \retval  none
####################################################################################################
sub Memlay_CheckAdrRange {
    my $start   = $_[0]->{STARTADR};
    my $end     = $_[0]->{ENDADR};

    if (hex($end) <= hex($start))
    {
        $ErrorMsg .= (
            "# MEMLAY Config Error: Configured end address $end".
            " is smaller than or equal start address $start!\n");
        return;
    }
}

####################################################################################################
# Function for checking alignment.
#
# Checks if a value is a mulitple of an other value. Only 2^n is supported.
# the start address.
# \param   Name to be shown in error message
# \param   value
# \param   required alignment
# \retval  none
####################################################################################################
sub CheckMultiple {
    my $VarName  = $_[0];
    my $VarValue = $_[1];
    my $MultBase = $_[2];

    if ($VarValue & ($MultBase - 1))
    {
        $ErrorMsg .= ("# MEMLAY Config Error: $VarName must be a multiple of $MultBase!\n");
    }
}

####################################################################################################
# Function for translating strings to numbers
#
# Tranlates decimal, binary, octal, and hex values in the standard Perl or C notation to Integer
#
# \param   String.
# \return  number
####################################################################################################
sub Memlay_AnyToInt {
    my $val = $_[0];

    if($val eq "0")
    {
        return 0;
    }
    #remove leading spaces
    $val =~ s/\s*//g;
    if ($val =~ /^0/) {
        # oct/hex/bin translation
        $val = oct($val) ;
    }
    return int($val) ;
}

####################################################################################################
# Function     validate the values for all memory sections
#
# \param       array with all sections
#              array with physical areas of processor
# \return      no return value
####################################################################################################
sub validatesection{

    my $ValidMemLayLocal= $_[0];
    my $sub3_MemLay_MemAreas= $_[1];
    my $DS0_start=0;
    my $DS1_start=0;


    for (my $ct = 1; $ct < @$ValidMemLayLocal; $ct++)
    {
        my $tmp1start = hex(@$ValidMemLayLocal[$ct]->{STARTADR});
        my $tmp1end   = hex(@$ValidMemLayLocal[$ct]->{ENDADR});

        if(@$ValidMemLayLocal[$ct]->{ID} eq "DS0")
        {
        	$DS0_start=$tmp1start;
        }
        if(@$ValidMemLayLocal[$ct]->{ID} eq "DS1")
        {
        	$DS1_start=$tmp1start;
        }


        # Check for duplicate section names and overlapping memory areas
        for (my $ctTest = 0; $ctTest < $ct; $ctTest++)
        {
            my $tmp2start = hex(@$ValidMemLayLocal[$ctTest]->{STARTADR});
            my $tmp2end   = hex(@$ValidMemLayLocal[$ctTest]->{ENDADR});

            # if tmp1start inside tmp2 || tmp1end inside tmp2 || tmp1 contains tmp2
            if ((($tmp1start >= $tmp2start) && ($tmp1start <= $tmp2end)) ||
                (($tmp1end   >= $tmp2start) && ($tmp1end   <= $tmp2end)) ||
                (($tmp1start <= $tmp2start) && ($tmp1end   >= $tmp2end))) {
                $ErrorMsg .= (sprintf("# MEMLAY Config Error: block @$ValidMemLayLocal[$ct]->{ID} (0x%X -- 0x%X)", $tmp1start, $tmp1end).
                           sprintf(" overlaps with block @$ValidMemLayLocal[$ctTest]->{ID} (0x%X -- 0x%X)", $tmp2start, $tmp2end));
            }
        }

        # Check memory types
        my $AreaFound=0;
        foreach my $MemArea (@$sub3_MemLay_MemAreas)
        {
            if (($tmp1start >= $MemArea->{ADDR}) &&
                ($tmp1end   < ($MemArea->{ADDR} + $MemArea->{SIZE})))
            {
                $AreaFound=1;
                if (@$ValidMemLayLocal[$ct]->{MEMTYPE} eq "Flash")
                {
                    if ($MemArea->{TYPE} ne "Flash")
                    {
                        $ErrorMsg .= ("# MEMLAY Config Error: ".@$ValidMemLayLocal[$ct]->{ID}.
                                   " -- memory type Flash not allowed in ".$MemArea->{TYPE}." area!\n");
                    }
                }
                elsif (@$ValidMemLayLocal[$ct]->{MEMTYPE} eq "Ram")
                {
                    if (($MemArea->{TYPE} ne "Ram") &&
                        ($MemArea->{TYPE} ne "EdRam"))
                    {
                        $ErrorMsg .= ("# MEMLAY Config Error: ".@$ValidMemLayLocal[$ct]->{ID}.
                                   " -- memory type Flash not allowed in ".$MemArea->{TYPE}." area!\n");
                    }
                }
                else
                {
                    $ErrorMsg .= ("# MEMLAY Config Error: memory type ".@$ValidMemLayLocal[$ct]->{MEMTYPE}.
                               " is not supported!\n");
                }
            }
        }

        if(($AreaFound == 0) &&  (!(@$ValidMemLayLocal[$ct]->{ID} =~ m/HSM/ )))
        {
        	$ErrorMsg .= ("# MEMLAY Config Error: ".@$ValidMemLayLocal[$ct]->{ID}." invalid addresses!\n");
        }
    }

    if(($DS1_start != 0) && ($DS1_start < $DS0_start))
    {
        $ErrorMsg .= (sprintf("# MEMLAY Config Error: DS1 (0x%X) ", $DS1_start). sprintf("must located with higher address then DS0 (0x%X)", $DS0_start));
    }
}

####################################################################################################
# Function get_section (read out all configuration values for all configured sections )
#
# \param          List of all configured memory sections
#                 List with all InfoBlock names
# \return         Array with all sections
####################################################################################################
sub get_section{

    my $sub_hashMEMLAYSections = $_[0];
    my $MemLay_ValidIBNames1 = $_[1];
    my $Section;
    my @sub_ValidMemLay    = ();


    foreach $Section (@$sub_hashMEMLAYSections)
    {
        my $LocalIds = ();

        # Get IB Name
        $Section->{rba_MemLay_Sec__KEY}->{content} =~ s/\s*//g;
        $Section->{rba_MemLay_Sec__KEY}->{content} =~ tr/a-z/A-Z/;
        $LocalIds->{ID} = $Section->{rba_MemLay_Sec__KEY}->{content};

        if (!CheckIBNameValidExport(\$Section->{rba_MemLay_Sec__KEY}->{content},\@$MemLay_ValidIBNames1)) {
            $LocalIds->{IBNAMEFOUND} = 0;
        }
        else {
            $LocalIds->{IBNAMEFOUND} = 1;
        }
        $LocalIds->{EXPORT} = 1;

        # Get Start address of block
        $LocalIds->{STARTADR} = sprintf("0x%X", Memlay_AnyToInt($Section->{rba_MemLay_Begin}->{content}));
        CheckMultiple("$LocalIds->{ID} -> rba_MemLay_Begin", hex($LocalIds->{STARTADR}), 4);

        # Get End address of block
        $LocalIds->{ENDADR} = sprintf("0x%X", Memlay_AnyToInt($Section->{rba_MemLay_End}->{content}));
        CheckMultiple("($LocalIds->{ID} -> rba_MemLay_End) + 1", hex($LocalIds->{ENDADR}) + 1, 4);

        # Check configured address range
        Memlay_CheckAdrRange($LocalIds);

        # Get Prog Type of block
        $Section->{rba_MemLay_ProgType}->{content} =~ s/\s*//g; #remove spaces for exclusive pattern matching
        if ($Section->{rba_MemLay_ProgType}->{content} =~ m/^(Code|Data|Reserved|Unused|Variables|CalibrVar|OfflineData)$/)
        {
            $LocalIds->{PROGTYPE} = $Section->{rba_MemLay_ProgType}->{content};
        }
        else {
            $ErrorMsg .= (
             "# MEMLAY Config Error: Configured PROGTYPE ".$Section->{rba_MemLay_ProgType}->{content}." not supported!\n".
             "                Only Code|Data|Reserved|Unused|Variables|CalibrVar|OfflineData is possible (case sensitive)\n");
        }
        if ($LocalIds->{PROGTYPE} eq "Unused") {
            $LocalIds->{EXPORT} = 0;
        }

        # Get Mem Type of block
        $Section->{rba_MemLay_MemType}->{content} =~ s/\s*//g; #remove spaces for exclusive pattern matching
        if ($Section->{rba_MemLay_MemType}->{content} =~ m/^(Flash|Ram)$/) {
            $LocalIds->{MEMTYPE} = $Section->{rba_MemLay_MemType}->{content};
        }
        else {
            $ErrorMsg .= (
             "# MEMLAY Config Error: Configured MEMTYPE " .$Section->{rba_MemLay_MemType}->{content} ." not supported!\n".
             "                Only Flash|Ram is possible (case sensitive)\n");
        }
        $LocalIds->{MEMTYPEATTIB} = "Intern";

        # Disable Fill Pattern
        if(exists($Section->{rba_MemLay_ZDisable_FillPattern}->{content}))
        {
            $Section->{rba_MemLay_ZDisable_FillPattern}->{content} =~ s/\s*//g; #remove spaces for exclusive pattern matching
            if ($Section->{rba_MemLay_ZDisable_FillPattern}->{content} =~ m/^(YES|NO)$/) {
                $LocalIds->{DISFILLPATTERN} = $Section->{rba_MemLay_ZDisable_FillPattern}->{content};
            }
            else {
                $ErrorMsg .= (
                "# MEMLAY Config Error: Configured rba_MemLay_Disable_FillPattern " .$Section->{rba_MemLay_ZDisable_FillPattern}->{content} ." not supported!\n".
                "                Only YES|NO is possible (case sensitive)\n");
            }
        }
        else
        {
        	$LocalIds->{DISFILLPATTERN} = "NO";
        }


        push @sub_ValidMemLay, $LocalIds;
    }
    return (@sub_ValidMemLay);
}


####################################################################################################
# Function generate epilog and prolog for all configured memory sections
#
# \param       list of configured memory sections
#              defaultstring for Basis InfoBlock
#              defaultstring for Checksum Entry in Prolog
#              defaultstring for Epilog
# \return      string with complete generated epilogs and prologs for all configured memory sections
####################################################################################################
sub get_InfBlk{

    my $sub_hashMEMLAYSections = $_[0];
    my $IbBlockString = $_[1];
    my $CSBlockString_CS0 = $_[2];
    my $CSBlockString = $_[3];
    my $EpilogString = $_[4];
    my $TypedefString = $_[5];
    my $MemLay_ValidIBNames4 = $_[6];
    my $MemLay_SectionIds = $_[7];
    my $LocalBuildEnv = $_[8];
    my $Section;
    my @sub_ValidMemLay    = ();
    my $ReturnStringIB = "";
    my $ReturnStrinDef = "";
    my $ReturnStrinExternals = "";
    my $ReturnStrinHeader = "";
    my $TmpString = "";
    my $ReturnStringDefCode = "";
    my $ReturnStringDefHeader = "";
    my $NrCsBlk;
    my $GenInfoatble="";

    # loop for all configured memory sections
    foreach $Section (@$sub_hashMEMLAYSections)
    {
        my $LocalIds = ();
        my $NumCsBlock=0;
        # Get IB Name
        $Section->{rba_MemLay_Sec__KEY}->{content} =~ s/\s*//g;
        $Section->{rba_MemLay_Sec__KEY}->{content} =~ tr/a-z/A-Z/;
        $LocalIds->{ID} = $Section->{rba_MemLay_Sec__KEY}->{content};

        # Check if Sectio name is a valid name for infoblock generation
        if (CheckIBNameValidExport(\$Section->{rba_MemLay_Sec__KEY}->{content},\@$MemLay_ValidIBNames4))
        {
            if(exists $Section->{x1_InfoBlock})
            {
                my $tmp;
                my $tmp2;
                $NrCsBlk=0;
                # Epilog
                {
                    $TmpString =$EpilogString;
                    $TmpString =~ s/Replace_Name/$LocalIds->{ID}/g;
                    $ReturnStringIB .=$TmpString;
                    $ReturnStrinHeader.= "#if  defined(__arm__)\n"
                                      .  "   extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_Epilog".$LocalIds->{ID}."_cst __attribute__ ((section(\".".$LocalIds->{ID}."_epilog\")));\n"
                                      .  "#elif defined (__TASKING__) \n"
									  .  " extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_Epilog".$LocalIds->{ID}."_cst __attribute__ ((section(\".".$LocalIds->{ID}."_epilog\",\"f=a\")));\n"
                                      .  "#else\n"
                                      .  "    extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_Epilog".$LocalIds->{ID}."_cst __attribute__ ((asection(\".".$LocalIds->{ID}."_epilog\",\"f=a\")));\n"
                                      .  "#endif\n";
                }

                # Basis InfoBlock
                {
                    # find the number of configured CheckSum Blocks
                    if(exists $Section->{y1_ChecksumBlock})
                    {
                        foreach $_(@{$Section->{y1_ChecksumBlock}})
                        {
                            $NumCsBlock++;
                        }
                    }
                    # add 1 to the number of CheckSum Blocks, for atomatic generated block
                    $NumCsBlock++;

                    # generate Typedef Part in H file
                    $TmpString =$TypedefString;
                    $TmpString =~ s/Replace_Name/$LocalIds->{ID}/g;
                    $TmpString =~ s/Replace_CsNum/$NumCsBlock/g;
                    $ReturnStrinHeader .= $TmpString;

                    # generate BasisBlock Part in C file
                    $TmpString =$IbBlockString;
                    $TmpString =~ s/Replace_Name/$LocalIds->{ID}/g;
                    $TmpString =~ s/Replace_CsNum/$NumCsBlock/g;
                    # Get define of ID, search the value for define and genrate the final Id with version
					$tmp=CheckExistValue($Section->{x1_InfoBlock}->{x2_BlockID},"BlockID");
                    $tmp=0x02000000+GetIdNum($tmp,$MemLay_SectionIds);
                    $TmpString =~ s/Replace_Id/sprintf("0x%Xu", $tmp)/e;
                    $tmp=0;
                    # Check if an Infotable is configured, else
                    if(exists ($Section->{x1_InfoBlock}->{x3_RefTable}))
                    {
                        $tmp=$Section->{x1_InfoBlock}->{x3_RefTable}->{content};

                        if(($tmp eq "NONE" ) || ($tmp eq ""))
                        {
                    	    $tmp= $Section->{rba_MemLay_Sec__KEY}->{content}."_InfoTable ";
                    	    $GenInfoatble .= $tmp.",";
                    	    $tmp= $Section->{rba_MemLay_Sec__KEY}->{content}."_InfoTable";
                        }

                        if($tmp ne $Section->{rba_MemLay_Sec__KEY}->{content}."_InfoTable")
                        {  $ErrorMsg .= ("# MEMLAY Config Error: Name of InfoTable must be ".$Section->{rba_MemLay_Sec__KEY}->{content}."_InfoTable ! \n"); }
                    }
                    else
                    {
                        $tmp= $Section->{rba_MemLay_Sec__KEY}->{content}."_InfoTable ";
                        $GenInfoatble .= $tmp.",";
                    }

                    $TmpString =~ s/Replace_NumTab/(sizeof($tmp)\/sizeof(rba_MemLay_InfoTable_tst))/;
                    if($tmp ne "0")
                    {
                	    $tmp="&".$tmp;
                    }

                    if($LocalBuildEnv eq "HSM_")
                    {
                    	$TmpString =~ s/Replace_NextPtr/0/e;
                    }
                    else
                    {
                    	$TmpString =~ s/Replace_NextPtr/"RBA_MEMLAY_IB_PATTERN"/e;
                    }
                    $TmpString =~ s/Replace_InfoTab/$tmp/e;
                    $TmpString =~ s/Replace_HashVar/1/e;
                    $TmpString =~ s/Replace_EpiVar/1/e;
                    $TmpString =~ s/Replace_Flags/CheckExistValue($Section->{x1_InfoBlock}->{x7_Flags},"Flags")/e;
                    $TmpString =~ s/Replace_BlockInf/CheckExistValue($Section->{x1_InfoBlock}->{x61_StatBlockInfo},"StatBlockInfo")/e;

                    #splitt TYpTeile Number into 10 elememnts
                    $tmp=CheckExistValue($Section->{x1_InfoBlock}->{x9_TypTeileNummer},"TypTeileNummer");
                    $tmp2="{";
                    my $tmp3;
                    if(length($tmp) == 10)
                    {
                        for (my $ct = 0; $ct < 10; $ct++)
                        {
                        	# Extract only one digit
                        	$tmp3 = substr($tmp,($ct),1);
                        	# only valid digits are A-Z or 0-9
                        	if($tmp3 =~ m/([A-Z0-9])/)
                        	{
                        		# convert digit into ASCII number
                        		$tmp3 =ord($tmp3);
                                $tmp2.= sprintf("0x%X", $tmp3).",";
                        	}
                        	else
                        	{  $ErrorMsg .= ("# MEMLAY Config Error: TTNr must only contain digits with A-Z or 0-9 ! \n"); }
                        }
                    }
                    else
                    { $ErrorMsg .= ("# MEMLAY Config Error: Type Teile Nummer TTNr must contain 10 digits! \n");  }

                    $tmp2.="}";
                    $TmpString =~ s/Replace_TTNr/$tmp2/;
                    $ReturnStringIB .=$TmpString;
                }
                #Checksum Block 0 -> automatic generation for each InfoBlock
                {
                    $TmpString =$CSBlockString_CS0;
                    # add 256 to section start, because valid pattern must not be part of checksum
                    $tmp=sprintf("0x%Xu", (Memlay_AnyToInt($Section->{rba_MemLay_Begin}->{content}) +256));
                    $TmpString =~ s/Replace_Start/(uint32*) $tmp/;
                    $TmpString =~ s/Replace_End_Tasking/(uint32)(((uint8*) &rba_MemLay_Epilog$LocalIds->{ID}_cst.CaVal0_u32)-1u)/;
                    $TmpString =~ s/Replace_End/((uint32) &rba_MemLay_Epilog$LocalIds->{ID}_cst.CaVal0_u32)-1/;
                    $TmpString =~ s/Replace_CsFlag/0x09/;
                    $TmpString =~ s/Replace_CsAlgo/RBA_MEMLAY_CRC32/;
                    $TmpString =~ s/Replace_CsAddress/rba_MemLay_Epilog$LocalIds->{ID}_cst.CaVal0_u32/;
                    $ReturnStringIB .="    {\n".$TmpString;
                }
                if(exists $Section->{y1_ChecksumBlock})
                {
                    my $CsBlock=0;
                    $tmp =();

                    foreach $_(@{$Section->{y1_ChecksumBlock}})
                    {
                        $TmpString =$CSBlockString;
                        $TmpString =~ s/Replace_Start/CheckExistValue($Section->{y1_ChecksumBlock}[$CsBlock]->{y2_CsBegin},"CsBegin")/e;
                        $tmp=CheckExistValue($Section->{y1_ChecksumBlock}[$CsBlock]->{y3_CsEnd},"CsEnd");
                        $TmpString =~ s/Replace_End/(uint32) $tmp/;

                        $TmpString =~ s/Replace_CsAlgo/CheckExistValue($Section->{y1_ChecksumBlock}[$CsBlock]->{y5_CsAlgo},"CsAlgo")/e;
                        $ReturnStrinHeader .="#define RBA_MEMLAY_START_SEC_LABEL_ONLY\n";
                        $ReturnStrinHeader .="#include \"rba_MemLay_MemMap.h\"\n";
                        $ReturnStrinHeader .="extern uint32 ".$Section->{y1_ChecksumBlock}[$CsBlock]->{y2_CsBegin}->{content}."[];\n";
                        $ReturnStrinHeader .="extern uint32 ".$Section->{y1_ChecksumBlock}[$CsBlock]->{y3_CsEnd}->{content}."[];\n";
                        $ReturnStrinHeader .="#define RBA_MEMLAY_STOP_SEC_LABEL_ONLY\n";
                        $ReturnStrinHeader .="#include \"rba_MemLay_MemMap.h\"\n";
                        $tmp2=$Section->{y1_ChecksumBlock}[$CsBlock]->{y6_CsAddress}->{content};
                        $tmp2 =~ s/\[.+\]//;
                        # Check if extern declaration is used already
                        if( (!($ReturnStrinHeader =~ /$tmp2/)) && (!($tmp2 =~ /rba_Gtm/)) && (!($tmp2 =~ /CYCAUTO/)) )
                        {
                        	$tmp2=$Section->{y1_ChecksumBlock}[$CsBlock]->{y6_CsAddress}->{content};
                            $tmp2 =~ s/\[\d+\]/\[\]/;
                        	$ReturnStrinHeader .="extern const uint32 ".$tmp2.";\n\n";
                        }
						$tmp=CheckExistValue($Section->{y1_ChecksumBlock}[$CsBlock]->{y4_CsFlags},"CsFlags");
                        $TmpString =~ s/Replace_CsFlag/$tmp/e;
                        if((($tmp & 0x4) == 0x4) && (!($tmp2 =~ /rba_Gtm/)))
                        {
                        	$TmpString =~ s/Replace_CsAddress/rba_MemLay_$LocalIds->{ID}_CycChk_cau32[$NrCsBlk]/;
                        	if($Section->{y1_ChecksumBlock}[$CsBlock]->{y6_CsAddress}->{content} ne "CYCAUTO")
                        	{
                        		$ErrorMsg .= ("# MEMLAY Config Error: If CycCheck for Checksum Block is configured, then the CS Address must be CYCAUTO.\n");
                        	}
                        	$NrCsBlk++;
                        }
                        else
                        {
                        	$TmpString =~ s/Replace_CsAddress/CheckExistValue($Section->{y1_ChecksumBlock}[$CsBlock]->{y6_CsAddress},"CsAddress")/e;
                        }
                        $ReturnStringIB .=$TmpString;
                        $CsBlock++;
                    }
                }
                $ReturnStringIB .= "    },\n";
                $ReturnStringIB .= "    0xAFAFAFAFu,\n    0xAFAFAFAFu,\n";
                $ReturnStringIB .= "};\n";

                if($NrCsBlk != 0)
                {
                	$ReturnStringDefCode .= "const uint32 rba_MemLay_$LocalIds->{ID}_CycChk_cau32[$NrCsBlk];\n";
                	$ReturnStringDefHeader .= "#if  defined(__arm__)\n";
					$ReturnStringDefHeader .= "extern const uint32 rba_MemLay_$LocalIds->{ID}_CycChk_cau32[$NrCsBlk]  __attribute__ ((section(\".$LocalIds->{ID}_SecCycChkAry\"))); \n";
					$ReturnStringDefHeader .= "#elif defined (__TASKING__)\n";
			        $ReturnStringDefHeader .= "extern const uint32 rba_MemLay_$LocalIds->{ID}_CycChk_cau32[$NrCsBlk]  __attribute__ ((section(\".$LocalIds->{ID}_SecCycChkAry\",\"f=a\"))); \n";
					$ReturnStringDefHeader .= "#else\n";
					$ReturnStringDefHeader .= "extern const uint32 rba_MemLay_$LocalIds->{ID}_CycChk_cau32[$NrCsBlk]  __attribute__ ((asection(\".$LocalIds->{ID}_SecCycChkAry\",\"f=a\"))); \n";
					$ReturnStringDefHeader .= "#endif\n";

                }

            }
        }
    }
    $ReturnStrinDef .=$ReturnStringDefCode .$ReturnStrinExternals .$ReturnStringIB;
    return ($ReturnStrinDef, $ReturnStringDefHeader .$ReturnStrinHeader, $GenInfoatble);
}

####################################################################################################
# Function  check if value is configured other wise gereate an error
#
# \param    pointer to element in structure
# \return   value to content of element if existing otherwise generate a error msg --> break BCT run
####################################################################################################
sub CheckExistValue{
    my $checkval = $_[0];
    my $NameofValue = $_[1];

    if (exists $checkval->{content})
    {     return ($checkval->{content})     }
    else
    {    $ErrorMsg .= ("# MEMLAY Config Error: ".$NameofValue." Value is not configured!\n");    }
}

####################################################################################################
# Function    Generate defines and structures for set and copy functions
#
# \param      List of configured Ram Initialision
#             String for Copy structure
#			  String for Set structure
# \return     String with defines (for functions and linker label)
#             string with structure for set and copy functions
####################################################################################################
sub MemLay_RamInitStruc{
    my $ram_conf = $_[0];                       # List of configured Ram Initialision
    my $FctRawCopy =$_[1];                      # String for Copy structure
    my $FctRawSet =$_[2];                       # String for Set structure
    my $RetHeadString="";
	my $RetHeadString1="";
    my $StartCopyString ="\n/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */\nconst rba_MemLay_RamInit_tst rba_MemLay_RamCopyXNAMEX_cas[] =\n{\n";
    my $StartSetString  ="\n/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */\nconst rba_MemLay_RamSet_tst rba_MemLay_RamSetXNAMEX_cas[] =\n{\n ";
    my $CopyTmpString =();
    my $SetTmpString  =();
    my $CopyTmpCodeString =();
    my $SetTmpCodeString  =();
    my $TmpString =();
    my $TableString=();
    my $CodeString;

	$CodeString .="\n#include \"rba_BswSrv.h\" \n\n";
    # Sort configured blocks ascendig their function names

    $RetHeadString .="#define RBA_MEMLAY_START_SEC_LABEL_ONLY\n";
    $RetHeadString .="#include \"rba_MemLay_MemMap.h\"\n";

    # loop all configured blocks
    foreach my $RamFnc(@{$ram_conf})
    {
        if(exists($RamFnc->{'RamCopy_Func'}))
        {
            my $cnt=0;
            # prepare temp strings
            $CopyTmpString=$StartCopyString;
            $CopyTmpString=~ s/XNAMEX/$RamFnc->{z1RamInit__KEY}->{content}/;
            $CopyTmpCodeString=$FctRawCopy;
            $CopyTmpCodeString=~ s/Replace_Name/$RamFnc->{z1RamInit__KEY}->{content}/g;
            $CodeString .= $CopyTmpCodeString;
        	foreach $_(@{$RamFnc->{'RamCopy_Func'}})
        	{
                $TmpString = "rba_MemLay_RamCopy".$RamFnc->{z1RamInit__KEY}->{content};
                # check if fct name + copy is generated already, other wise generate
                if(!($RetHeadString1 =~ $TmpString))
                {
                    # Attention:  Function must be Inline because may used before CSA is active !!!
                    $RetHeadString1.= "LOCAL_INLINE void ".$TmpString."(void);\n";
                }
                # generate string with ramstart, flash start und copy size
                $CopyTmpString .="    {".$_->{z2_RamStart}->{content}.",  ".$_->{z6_CopyStart}->{content}.",  (uint32)".$_->{z3_RamSize}->{content}."  },\n";
                # check if linker label is generated already, other wise generate
                if(!($RetHeadString =~ $_->{z6_CopyStart}->{content}))
                {
                    $RetHeadString.="extern uint32 ".$_->{z6_CopyStart}->{content}."[];\n";
                }
                # check if linker label is generated already, other wise generate
                if(!($RetHeadString =~ $_->{z2_RamStart}->{content}))
                {
                    $RetHeadString.="extern uint32 ".$_->{z2_RamStart}->{content}."[];\n";
                }
                # check if linker label is generated already, other wise generate
                if(!($RetHeadString =~ $_->{z3_RamSize}->{content}))
                {
                    $RetHeadString.="extern uint32 ".$_->{z3_RamSize}->{content}."[];\n";
                }
                $cnt++;
            }
            $CopyTmpString .="};\n";
            $TableString.=$CopyTmpString;
            $RetHeadString1.= "extern const rba_MemLay_RamInit_tst rba_MemLay_RamCopy".$RamFnc->{z1RamInit__KEY}->{content}."_cas[".$cnt."];\n";

        }
        if(exists($RamFnc->{'RamSet_Func'}))
        {
            my $cnt=0;
            # prepare temp strings
            $SetTmpString=$StartSetString;
            $SetTmpString=~ s/XNAMEX/$RamFnc->{z1RamInit__KEY}->{content}/;
            $SetTmpCodeString=$FctRawSet;
            $SetTmpCodeString=~ s/Replace_Name/$RamFnc->{z1RamInit__KEY}->{content}/g;
            $CodeString .= $SetTmpCodeString;
        	foreach $_(@{$RamFnc->{'RamSet_Func'}})
        	{
                $TmpString = "rba_MemLay_RamSet".$RamFnc->{z1RamInit__KEY}->{content};
                # check if fct name + set is generated already, other wise generate
                if(!($RetHeadString1 =~ $TmpString))
                {
                    # Attention:  Function must be Inline because may used before CSA is active !!!
                    $RetHeadString1 .= "LOCAL_INLINE void ".$TmpString."(void);\n";
                }
                # generate string with ramstart, set value und size
                $SetTmpString .="    {".$_->{z2_RamStart}->{content}.",  ".$_->{z5_SetValue}->{content}.",  (uint32)".$_->{z3_RamSize}->{content}."  },\n";
                # check if linker label is generated already, other wise generate
                if(!($RetHeadString =~ $_->{z2_RamStart}->{content}))
                {
                    $RetHeadString.="extern uint32 ".$_->{z2_RamStart}->{content}."[];\n";
                }
                # check if linker label is generated already, other wise generate
                if(!($RetHeadString =~ $_->{z3_RamSize}->{content}))
                {
                    $RetHeadString.="extern uint32 ".$_->{z3_RamSize}->{content}."[];\n";
                }
                $cnt++;
        	}
            $SetTmpString .="};\n";
            $TableString .=$SetTmpString;
            $RetHeadString1.= "extern const rba_MemLay_RamSet_tst rba_MemLay_RamSet".$RamFnc->{z1RamInit__KEY}->{content}."_cas[".$cnt."];\n";
        }
     }

    $RetHeadString .="#define RBA_MEMLAY_STOP_SEC_LABEL_ONLY\n";
    $RetHeadString .="#include \"rba_MemLay_MemMap.h\"\n";
    return($RetHeadString,$TableString,$RetHeadString1.$CodeString);
}

####################################################################################################
# Function generate string for header file with prototypes for prolog and epilog
#
# \param      prototype for epilog
#             prototype for checksum block
#             prototype for prolog
# \return     string
####################################################################################################
sub RBA_MemLay_InfoBlockGen{
	my $StringEpilog =$_[0];
	my $StringChecksum =$_[1];
	my $StringBasis =$_[2];

	return ($StringEpilog.$StringChecksum.$StringBasis);
}

####################################################################################################
# Function to find the start address of prolog of the BOTTCTRL
#
# \param    List of configured Blocks
# \return   Start address in string for Export file and as Hash define for H-file
####################################################################################################
sub MemLay_ProjectStartAddress{
	my $sub_BuildEnv = $_[0];
	my $sub_MachineType = $_[1];
    my $StartAdr;
    my $TmpExport="";
    my $TmpH_Def;

    if(($sub_MachineType =~ m/JDP/)||($sub_MachineType =~ m/ST/))
	{
	   if($sub_MachineType eq "MCU_RB_JDP_UC1_DEV1")
       {
           $StartAdr = 0x09000020;
       }
       else
       {
           $StartAdr = 0x08FC0020;
       }
	}
	else
	{ $StartAdr = 0x80000020; }

    if( $sub_BuildEnv ne "HSM_")
	{
        # generate strings with start address
        $TmpExport .= "   <CFGEXP_PRJ_START>".sprintf("0x%02X",$StartAdr)."</CFGEXP_PRJ_START>\n";
	}

    $TmpH_Def = "#define RBA_MEMLAY_START_LINKCHAIN ".sprintf("0x%X", $StartAdr)."uL\n";
    return ($TmpExport, $TmpH_Def);
}

####################################################################################################
# Function to find the address of ABM for IFX and no address for JDP
#
# \param    ABM address from BootCtrl
#           MachineType
# \return   ABM address in string for Export file
####################################################################################################
sub MemLay_AbmAddress{
    my $HwType=$_[0];
    my $AddressfromBootCtrl=$_[1];
    my $TmpExport;

    # generate strings with start address
    $TmpExport = "    <ALTERNATE_BOOT_MODE>\n";
    $TmpExport .= "        <PRIMARY_START>REPLACE_PRJABM</PRIMARY_START>\n";
    $TmpExport .= "    </ALTERNATE_BOOT_MODE>\n";
    if(($HwType =~ m/JDP/)||($HwType =~ m/ST/))
    { $TmpExport =~ s/REPLACE_PRJABM//; }
    else
    { $TmpExport =~ s/REPLACE_PRJABM/$AddressfromBootCtrl/; }

    return ($TmpExport);
}


####################################################################################################
# Function to generate hash defines, entries for export file with start und end values
# and if ETK is active with ram blocks which can be added to all other Ram and Flash blocks
#
# \param          Config String EdRam Fix Size
#                 needed sizes for EdRam Fix Size pushed by other moduls
#                 needed sizes for EdRam Fix Size pushed by EHooks
#                 memory areas for this processor
#                 Type of ETK
# \return         string with hash defines for header
#                 string export file
#                 optional: block for fixvar
#                 optional: block for fixcal
####################################################################################################
sub MemLay_EdRam_Values{
	my $Config =$_[0];
	my $MACHINE_Type=$_[1];
	my $Sub_MemArea  =$_[2];       # memory areas for this processor
	my $ConfSizeFixEdRam = my $SumFixEdRam = my $FixEHooksEdRam = my $EdRamSize = my $EdRamAddr = 0;
	my $EdRamOverLayAreaSize = my $EtksOvlSize = my $EdRamEmuHandleSize = my $EdRamDynSize = my $EdRamDynAddr = 0;
	my $StringDef="\n";
	my $String_CfgExp="";
	my $String_H_Defines="";
	my @AddRamDef;
    my $NumOverLayArea =0;
    my $MeasurementPoint_Location = "OLDA";
    my $ETKS_Type = "NO";
    my $ETK_ctEmuStart = 0;

    if(exists($Config->{rba_MemLay_MeasurementPointLocation}))
    {
    	$MeasurementPoint_Location = $Config->{rba_MemLay_MeasurementPointLocation}{content};
    }
    if ($MACHINE_Type ne "MCU_RB_JDP_UC1_DEV1")
    {
    	if(exists ($Config->{rba_MemLay_EdRam_EHooksDemand}))
      	{
		$FixEHooksEdRam= Memlay_AnyToInt($Config->{rba_MemLay_EdRam_EHooksDemand}->{content});
		$SumFixEdRam = $FixEHooksEdRam;
      	}

    	if(exists ($Config->{rba_MemLay_EdRam_FixDemand}))
    	{
    	# calculate the sum of all configurured values for FixCal
		foreach $_(@{$Config->{rba_MemLay_EdRam_FixDemand}})
		{ $SumFixEdRam=$SumFixEdRam + Memlay_AnyToInt($_->{content}); }
    	}

    	# Reserve a min. 0x800 Bytes for Measurement Points in EdRam
    	if($MeasurementPoint_Location eq "OLDA")
    	{
    	$SumFixEdRam += 0x800;
   		}
    }

    if(($MACHINE_Type eq "MCU_RB_IFX_UC1_DEV2_B")  ||
       ($MACHINE_Type eq "MCU_RB_IFX_UC1_DEV3_B")  ||
       ($MACHINE_Type eq "MCU_RB_IFX_UC1_DEV3_C")  ||
       ($MACHINE_Type eq "MCU_RB_IFX_UC1_DEV3_D")  ||
       ($MACHINE_Type eq "MCU_RB_IFX_UC1_DEV4_B")  ||
       ($MACHINE_Type eq "MCU_RB_JDP_UC1_DEV2_C2") ||
       ($MACHINE_Type eq "MCU_RB_JDP_UC1_DEV3_C2") ||
       ($MACHINE_Type eq "MCU_RB_JDP_UC1_DEV4_C2") ||
       ($MACHINE_Type eq "MCU_RB_ST_UC1_DEV3PLUS_C1"))
    { $NumOverLayArea = 32; }

	if(($MACHINE_Type eq "MCU_RB_IFX_UC1_DEV1") || ($MACHINE_Type eq "MCU_RB_JDP_UC1_DEV1"))
	{ $NumOverLayArea = 16; }

    # get Etk type from Memlay config for compatibility reasons
    if(exists ($Config->{rba_MemLay_Etk_Type}))
    {
        $ETKS_Type = $Config->{rba_MemLay_Etk_Type}{content};
        if (($ETKS_Type ne "ETKS") && ($ETKS_Type ne "NO"))
        {
            $ErrorMsg .=("# MEMLAY Config Error: rba_MemLay_Etk_Type must be either ETKS or NO!\n");
        }
    }
    # get Etks type pushed by rba_Etks if exists
    if(exists ($Config->{rba_MemLay_Etks_Type}))
    {
        $ETKS_Type = $Config->{rba_MemLay_Etks_Type}{content};
        if (($ETKS_Type ne "ETKS") && ($ETKS_Type ne "ETKS_Trace") && ($ETKS_Type ne "NO"))
        {
            $ErrorMsg .=("# MEMLAY Config Error: rba_MemLay_Etks_Type must be either ETKS or ETKS_Trace or NO!\n");
        }
    }

	# load EdRam Start and EdRam Size
	foreach $_(@$Sub_MemArea)
	{
		if($_->{TYPE} eq "EdRam")
		{
			$EdRamSize = $_->{SIZE};
			$EdRamAddr = $_->{ADDR};
		}
	}

	# calculate minimum size of overlay areas
	$EdRamOverLayAreaSize = $EdRamSize / $NumOverLayArea;
    $EdRamDynAddr = $EdRamAddr;
    $EdRamDynSize = $EdRamSize;
    # Move start of EDRAM forward by 1 Tile for Aurora Trace with IFX Dev3
    if(($ETKS_Type eq "ETKS_Trace") &&
       (($MACHINE_Type eq "MCU_RB_IFX_UC1_DEV3_B")  ||
        ($MACHINE_Type eq "MCU_RB_IFX_UC1_DEV3_C")  ||
        ($MACHINE_Type eq "MCU_RB_IFX_UC1_DEV3_D")  )
      )
    {
        $EdRamDynAddr = $EdRamAddr + ($EdRamOverLayAreaSize * 2);
        $EdRamDynSize = $EdRamSize - ($EdRamOverLayAreaSize * 2);
        #ToDo:
        $NumOverLayArea -= 2;
        $ETK_ctEmuStart = 2;
    }

	# Size of overlay areas must be 2^n by definition
    # therefore round towards next 2^n value:
    #  - 1024 Byte is the common minimum overlay size.
    #  - duplicate overlay size until minimum overlay size is exceeded.
	$EtksOvlSize = 1024;
	while($EtksOvlSize < $EdRamOverLayAreaSize)
    { $EtksOvlSize *= 2; }


    my $n=1;
    # round configured size of fix ram up to next 32k border
    while($SumFixEdRam > ($ConfSizeFixEdRam))
    {
    	$ConfSizeFixEdRam = $EtksOvlSize * $n;
    	$n++;
    }


    $String_H_Defines .="#define RBA_MEMLAY_ETKS_OVERLAY_SIZE ".sprintf("0x%X", $EtksOvlSize)."uL\n";

    my $NumOverLayAreaCal = $NumOverLayArea;
    if($MeasurementPoint_Location eq "OLDA")
    {
    	$StringDef .= "#define RBA_MEMLAY_MPRAM_AREA_OLDA\n\n";
    	# Only IFX requires Overlay for Olda
    	if($MACHINE_Type =~ m/IFX/)
    	{
    	    $NumOverLayAreaCal--;
    		$StringDef .= "#define RBA_MEMLAY_OVERLAY_OLDA  ".sprintf("0x%X\n", $NumOverLayAreaCal);
    	}
    }
    $EdRamDynSize = $EdRamDynSize - $ConfSizeFixEdRam;
    $EdRamEmuHandleSize = $EdRamDynSize/2;

    my $tmpDynSize;
    if(($MACHINE_Type =~ m/JDP/)||($MACHINE_Type =~ m/ST/))
    { $tmpDynSize = 0x800000; }
    else
    { $tmpDynSize = 0x20000; }


    while ($tmpDynSize > $EdRamEmuHandleSize)
    {
    	$tmpDynSize = $tmpDynSize /2;
    }
    $EdRamEmuHandleSize=$tmpDynSize;
    # calculate the following values if olda is active
    my $EdRamFix_Start = $EdRamAddr + $EdRamSize - $ConfSizeFixEdRam;
    my $EdRamFix_End   = $EdRamAddr + $EdRamSize - 1;

    my $NumOverLayAreaEtks = $ETK_ctEmuStart;
	if(($ETKS_Type eq "ETKS") || ($ETKS_Type eq "ETKS_Trace"))
	{
	    # String for Export file to generate A2L entry for each dynamic area
        $String_CfgExp .= "    <CFGEXP_CALIBRATION_METHOD_EMURAM>\n";
        my $adCurrent= $EdRamDynAddr;

        for (my $ctPage = $ETK_ctEmuStart;  ($ctPage < $NumOverLayAreaCal + $ETK_ctEmuStart ) && (($adCurrent + $EtksOvlSize) <= $EdRamFix_Start); $ctPage++)
        {
            $String_CfgExp .=
            "      <CFGEXP_CALIBRATION_HANDLE_EMURAM>\n".
            "        <CFGEXP_PAGE_ID>".$ctPage."</CFGEXP_PAGE_ID>\n".
            "        <CFGEXP_START>".sprintf("0x%X", $adCurrent)."</CFGEXP_START>\n".
            "        <CFGEXP_SIZE>".sprintf("0x%X", $EtksOvlSize)."</CFGEXP_SIZE>\n".
            "      </CFGEXP_CALIBRATION_HANDLE_EMURAM>\n";
            $adCurrent += $EtksOvlSize;
            $NumOverLayAreaEtks++;
        }
        $String_CfgExp .= "    </CFGEXP_CALIBRATION_METHOD_EMURAM>\n";

        $String_CfgExp .= "    <CFGEXP_CALIBRATION_METHOD_EMURAM>\n";
	    # Support of ReconfigurableSizeMoveableEmuRAM in A2l-Export
	    $String_CfgExp .=
            "      <CFGEXP_CALIBRATION_HANDLE_DYNEMURAM>\n".
            "        <CFGEXP_LOWER_ID>0</CFGEXP_LOWER_ID>\n".
            "        <CFGEXP_HIGHER_ID>".($NumOverLayAreaCal - 1 + $ETK_ctEmuStart)."</CFGEXP_HIGHER_ID>\n".
            "        <CFGEXP_PAGE_MINSIZE>0x20</CFGEXP_PAGE_MINSIZE>\n".
            "        <CFGEXP_PAGE_MAXSIZE>".sprintf("0x%X", $EdRamEmuHandleSize)."</CFGEXP_PAGE_MAXSIZE>\n".
            "        <CFGEXP_EMU_RANGE>\n".
            "           <CFGEXP_EMURANGE_ID>1</CFGEXP_EMURANGE_ID>\n".
            "           <CFGEXP_EMURANGE_ADR>".sprintf("0x%X", $EdRamDynAddr)."</CFGEXP_EMURANGE_ADR>\n".
            "           <CFGEXP_EMURANGE_SIZE>".sprintf("0x%X", $EdRamDynSize)."</CFGEXP_EMURANGE_SIZE>\n".
            "        </CFGEXP_EMU_RANGE>\n".
            "      </CFGEXP_CALIBRATION_HANDLE_DYNEMURAM>\n";
        $String_CfgExp .= "    </CFGEXP_CALIBRATION_METHOD_EMURAM>\n";
	}


	# Hash defines for linker control
	if($MACHINE_Type ne "MCU_RB_JDP_UC1_DEV1")
    {
		$StringDef .= "#define RBA_MEMLAY_EDRAM_START        ".sprintHexUL($EdRamAddr)."\n";
		$StringDef .= "#define RBA_MEMLAY_EDRAM_END          ".sprintHexUL($EdRamAddr - 1 + $EdRamSize)."\n\n";
		$StringDef .= "#define RBA_MEMLAY_EDRAM_DYN_START    ".sprintHexUL($EdRamDynAddr)."\n";
		$StringDef .= "#define RBA_MEMLAY_EDRAM_DYN_END      ".sprintHexUL($EdRamFix_Start - 1)."\n\n";
		$StringDef .= "#define RBA_MEMLAY_EDRAM_EHOOKS_SIZE  ".sprintHexUL($FixEHooksEdRam)."\n\n";
		$StringDef .= "#define RBA_MEMLAY_EDRAM_FIXRAM_SIZE  ".sprintHexUL($ConfSizeFixEdRam)."\n\n";
    }
		$StringDef .= "#define RBA_MEMLAY_NUM_OVERLAY_TOTAL        ".$NumOverLayArea."u\n";
		$StringDef .= "#define RBA_MEMLAY_NUM_OVERLAY_CAL          ".$NumOverLayAreaCal."u\n";
		$StringDef .= "#define RBA_MEMLAY_NUM_OVERLAY_ETKS_START   ".$ETK_ctEmuStart."u\n";
		$StringDef .= "#define RBA_MEMLAY_NUM_OVERLAY_ETKS         ".$NumOverLayAreaEtks."u\n\n";
        $String_H_Defines .="#define RBA_MEMLAY_ETKS_OVERLAY_START ".sprintf("0x%X", $EdRamDynAddr)."uL\n";

	# Array for @ValidMemLay --> Export file to generate A2L entry for EdRam_FixVar
	if($ConfSizeFixEdRam != 0)
	{
	    push @AddRamDef,
        ({
            ID           => "EDRAM_FIXVAR",
            STARTADR     => sprintf("0x%X", ($EdRamFix_Start + ($ConfSizeFixEdRam/2))), # dummy start address, is overwritten by linker label
            ENDADR       => sprintf("0x%X", $EdRamFix_End),
            LINKERLABELSTART =>"__EDRAM_FIXVAR_START",
            LINKERLABELEND =>"__EDRAM_FIXVAR_END",
            PROGTYPE     => "Variables",
            MEMTYPE      => "Ram",
            MEMTYPEATTIB => "Intern",
            IBNAMEFOUND  => 0,
            EXPORT       => 1,
            DISFILLPATTERN => "NO"
        });

	    push @AddRamDef,
        ({
            ID           => "EDRAM_FIXCAL",
            STARTADR     => sprintf("0x%X",$EdRamFix_Start ),
            ENDADR       => sprintf("0x%X", ($EdRamFix_Start + ($ConfSizeFixEdRam/2) - 1)),  # dummy end address, is overwritten by linker label
            LINKERLABELSTART =>"__EDRAM_FIXCAL_START",
            LINKERLABELEND =>"__EDRAM_FIXCAL_END",
            PROGTYPE     => "CalibrVar",
            MEMTYPE      => "Ram",
            MEMTYPEATTIB => "Intern",
            IBNAMEFOUND  => 0,
            EXPORT       => 1,
            DISFILLPATTERN => "NO"
        });
	}

    ###########################
    # Push to Etks
    ###########################
    {
        my $rba_Etks_Pushed;
        $rba_Etks_Pushed = {'content' => $NumOverLayAreaEtks};

        conf_process::Push( 'rba_MemLay',
                            ['rba_Etks','rba_Etks_Pushed','rba_Etks_NumOverlay'],
                            $rba_Etks_Pushed,
                            '/RB/RBA/rba_Etks/EcucModuleDefs'
                          );
    }

	return($StringDef,$String_CfgExp,$String_H_Defines,@AddRamDef);
}

####################################################################################################
# Function to evaluate special Epilog (last in Linkchain, last ASW,..)
#
# \param    List of valid InfoBlock Names
#           List of configured Blocks
# \return   string with logic for the linker file to calculate the absolute addresses
####################################################################################################
sub MemLay_GenLastCompId{
    my $MemLay_ValidIBNames3=$_[0];
    my $CfgExp3=$_[1];
    my $LastCompIDDs0Ref="";
    my $LastCompID="";
	my $RetString= "";

    # search in linear sequence for each valid InfoBlock name of if it is configured
    foreach $_(@$MemLay_ValidIBNames3)
    {
    	if($CfgExp3 =~ m/$_/ )
    	{
    		# temp store of found InfoBlock ( the next is always in a higher linkchain
            $LastCompID = $_;
    		if($LastCompID =~ m/ASW|CUST/)
    		{
    			# temp store of found ASW-InfoBlock ( the next is always in a higher linkchain
                $LastCompIDDs0Ref = $LastCompID;
    		}
    	}
    }

    # Generate strings with the found InfoBlock names
    $RetString .= "/* provide symbols for a2l file generation */\n";
    $RetString .="rba_MemLay_CompRefDs0_u64 = rba_MemLay_PrologDS0_cst + 280;\n";
    $RetString .="rba_MemLay_CompIdLast_u64 = rba_MemLay_Epilog".$LastCompID."_cst + 8;\n";
    $RetString .="rba_MemLay_CompIdDs0Ref_u64 = rba_MemLay_Epilog".$LastCompIDDs0Ref."_cst + 8;\n";
    return($RetString);
}

####################################################################################################
# Function generate a array with physical flash section of ECU.
# If 2 flash section laying together, the the block were merged together.
#
# \param    List of physical resource list
# \return   string with array
####################################################################################################
sub GenAdrArray{
    my $MemLay_SubMemAreas = $_[0];
    my $SubMachineType = $_[1];
    my $CodeRetString="";
    my $HeaderRetString="";
    my $TmpStart=0;
    my $TmpEnd=0;
    my $CntElm =1;

    $CodeRetString .= "const rba_MemLay_LayOutArr_tst rba_MemLay_LayOutArr_cas[] = \n";
    $CodeRetString .= "{\n";

#   Add FSM address for JDP manully, because they are outside of normal Flash address
    if(($SubMachineType eq "MCU_RB_JDP_UC1_DEV4_C2") ||
       ($SubMachineType eq "MCU_RB_JDP_UC1_DEV3_C2") ||
       ($SubMachineType eq "MCU_RB_ST_UC1_DEV3PLUS_C1")
    )
    {
        $TmpStart = 0x0060C000;
        $TmpEnd = 0x0062FFFF;
    }
    foreach $_(@$MemLay_SubMemAreas)
    {
        if($_->{TYPE} eq "Flash")
        {
            if($TmpEnd == ($_->{ADDR} - 1))
            {
                $TmpEnd  = $_->{ADDR} + $_->{SIZE} - 1;
            }
            else
            {
                if($TmpStart != 0)
                {
                    $CodeRetString .="    {".sprintf("0x%Xu", $TmpStart).", ".sprintf("0x%Xu", $TmpEnd)."},\n";
                    $CntElm++;
                }
                $TmpStart= $_->{ADDR};
                $TmpEnd  = $_->{ADDR} + $_->{SIZE} - 1;
            }
        }
    }
    $CodeRetString .="    {".sprintf("0x%Xu", $TmpStart).", ".sprintf("0x%Xu", $TmpEnd)."},\n";
    $CodeRetString .="};\n";
    $HeaderRetString .= "extern const rba_MemLay_LayOutArr_tst rba_MemLay_LayOutArr_cas[".$CntElm."]; \n";
    return($CodeRetString, $HeaderRetString);
}
####################################################################################################
# Function generate a code for infotables
#
# \param    array with configured infotable content
# \return   strings for code generation (infotable parts)
####################################################################################################
sub MemLay_InfTabGen{
	my $ArrInfTab = $_[0];
	my $GenInfoTable = $_[1];
	my $RetCodeString;
	my $TmpCString;
	my $RetHeaderString_Prv ="";
	my $RetHeaderString ="";
	my $FileHandle;
	my $TmpString;
	my $CntTabELem;
	my @GenInfoTable;
	my $tmp="";

    @GenInfoTable=split(/ ,/,$GenInfoTable);
    foreach $_(@GenInfoTable)
    {
        my $InfTab = { 'rba_MemLay_InfoTable__KEY' => {'content' => $_}};
        push @{$ArrInfTab}, $InfTab;
    }

	foreach my $InfTab(@$ArrInfTab)
	{
        $CntTabELem = 2;
        $TmpCString = "\n/* MISRA RULE 11.3 VIOLATION: cast needed */\n";
        $TmpCString .= "const rba_MemLay_InfoTable_tst ".$InfTab->{rba_MemLay_InfoTable__KEY}->{content}."[] =\n";
        $TmpCString .= "{\n";
        $tmp = $InfTab->{rba_MemLay_InfoTable__KEY}->{content};
        $tmp  =~ s/_InfoTable//;

        $TmpCString .= "    {(uint16) 0x0086,(uint16)4,(uint16)7,(uint16) 0,(void*)(uint32) &(rba_MemLay_GetVersionInfo)},\n";
        $TmpCString .= "    {(uint16) 0x008A,(uint16)4,(uint16)5,(uint16) 0,(void*)(uint32) &(rba_MemLay_SecEnd".$tmp."_cu32)},\n";
        foreach $_(@{$InfTab->{'rba_MemLay_InfoTable_Element'}})
        {
        	$TmpCString .= "    {(uint16) ".CheckExistValue($_->{rba_MemLay_InfoTable_ContentIdentification},"rba_MemLay_InfoTable_ContentIdentification");
        	$TmpCString .= ",(uint16)". CheckExistValue($_->{rba_MemLay_InfoTable_Length},"rba_MemLay_InfoTable_Length");
        	$TmpCString .= ",(uint16)". Convert_Autsar_String($_->{rba_MemLay_InfoTable_Format}->{content});
        	$TmpCString .= ",(uint16) 0";
        	$TmpCString .= ",(void*)(uint32) &(".CheckExistValue($_->{rba_MemLay_InfoTable_AdrOfContent},"rba_MemLay_InfoTable_AdrOfContent").")},\n";
        	if (exists($InfTab->{InfoTable_FileInclude}))
        	{
        		foreach $FileHandle(@{$InfTab->{InfoTable_FileInclude}})
        		{
        			$TmpString = $FileHandle->{content};
        			if(!($RetHeaderString_Prv =~ $TmpString))
        			{
        				$RetHeaderString_Prv .="#include \"".$TmpString."\"\n";
        			}
        		}
        	}
        	$CntTabELem++;
        }
        $TmpCString .= "};\n";
        $RetHeaderString .= "\n"
                         .  "#if  defined(__arm__)\n"
                         .  "   extern const rba_MemLay_InfoTable_tst ".$InfTab->{rba_MemLay_InfoTable__KEY}->{content}."[".$CntTabELem."] __attribute__ ((section(\".Section_".$InfTab->{rba_MemLay_InfoTable__KEY}->{content}."\")));\n"
                         .  "#elif defined (__TASKING__) \n"
						 .  " extern const rba_MemLay_InfoTable_tst ".$InfTab->{rba_MemLay_InfoTable__KEY}->{content}."[".$CntTabELem."] __attribute__ ((section(\".Section_".$InfTab->{rba_MemLay_InfoTable__KEY}->{content}."\",\"f=a\")));\n"
                         .  "#else\n"
                         .  "   extern const rba_MemLay_InfoTable_tst ".$InfTab->{rba_MemLay_InfoTable__KEY}->{content}."[".$CntTabELem."] __attribute__ ((asection(\".Section_".$InfTab->{rba_MemLay_InfoTable__KEY}->{content}."\",\"f=a\")));\n"
                         .  "#endif\n";

        $RetCodeString .= $TmpCString;
	}
	return($RetCodeString, $RetHeaderString_Prv, $RetHeaderString);
}

####################################################################################################
# Function generate hash defines whit ECU depend star and end address
#
# \param    maschine type
#           List of physical resource list
# \return   string with header code and export info
####################################################################################################
sub MemLay_GenHwDependenDefs{
	my $HwType = $_[0];
	my $MemLay_CBSysRamSize = $_[1];
	my $EcuSecu_Hsm_OnOff_Copy = $_[2];
	my $sub4_MemLay_MemAreas = $_[3];
    my $RetHeaderString;
    my $RetExpString;
	my $TmpString;
	my $Ram_Start;
	my $Ram1_Start;
	my $Ram2_Start;
	my $SysRam_Start;
	my $Ram_End;
	my $Ram1_End;
	my $Ram2_End;
	my $SysRam_End;
	my $PRamAll_Size;

	# get start and end address of Ram0
	foreach my $MemArea (@$sub4_MemLay_MemAreas)
    {
        if ( $MemArea->{ID} eq "RAM0")
        {
         	$Ram_Start=$MemArea->{ADDR};
         	$Ram_End=$MemArea->{ADDR} + $MemArea->{SIZE} -1;
        }
        if ( $MemArea->{ID} eq "RAM1")
        {
         	$Ram1_Start=$MemArea->{ADDR};
         	$Ram1_End=$MemArea->{ADDR} + $MemArea->{SIZE} -1;
        }
        if ( $MemArea->{ID} eq "RAM2")
        {
         	$Ram2_Start=$MemArea->{ADDR};
         	$Ram2_End=$MemArea->{ADDR} + $MemArea->{SIZE} -1;
        }
        if ( $MemArea->{ID} eq "SYSRAM")
        {
         	$SysRam_Start=$MemArea->{ADDR};
         	$SysRam_End=$MemArea->{ADDR} + $MemArea->{SIZE} -1;
        }
        if ( $MemArea->{ID} eq "PRAM0")
        {
            $PRamAll_Size = $MemArea->{SIZE};
        }
    }


    # export relocation information for address list tool:
    #   relocate noncached addresses of FLASH and ETKT to noncached addresses
    #   external RAM area starting at 0xA4000000 is not relocated
	if($HwType =~ m/IFX/)
	{
        $TmpString = rba_MemLay_OutPut_Process->Out_CFGEXP_LINK_OFFSET;
        $TmpString =~ s/REPLACE_START/0xA0000000/;
        $TmpString =~ s/REPLACE_END/0xA3FFFFFF/;
        $TmpString =~ s/REPLACE_MAP/0x80000000/;
        $RetExpString .= $TmpString;
        $RetHeaderString .="#define RBA_MEMLAY_OFFSET_NONCACHED 0x20000000\n";
	}

    #################################################
    # Output Format for Linker Files
	$RetHeaderString.="#ifdef LINK_RUN\n";
	if($HwType =~ m/IFX/)
	{
		$RetHeaderString .= "OUTPUT_FORMAT(\"elf32-tricore\", \"elf32-tricore\", \"elf32-tricore\")\n";
        $RetHeaderString .= "OUTPUT_ARCH(tricore)\n";
        $RetHeaderString .= "#endif\n\n";
        $RetHeaderString .= "#define RBA_MEMLAY_DATA_RAM_ALL             RBA_MEMLAY_UL(0xD0000000)\n";
        $RetHeaderString .= "#define RBA_MEMLAY_CODE_RAM_ALL             RBA_MEMLAY_UL(0xC0000000)\n";
        $RetHeaderString .= "#define RBA_MEMLAY_CODE_RAM_ALL_SIZE        ".sprintHexUL($PRamAll_Size)."\n";
        $RetExpString .= "    <CFGEXP_ENDIAN_TYPE>LittleEndian</CFGEXP_ENDIAN_TYPE>\n";
        $RetHeaderString .= "#define RBA_MEMLAY_FIRMWARE_END             ".sprintHexUL($Ram_Start + 8191)."\n";
        $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPRAM_END       ".sprintHexUL($Ram_Start + 32767)."\n";
        $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPRAM1_START    ".sprintHexUL($Ram1_Start)."\n";
        $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPRAM1_END      ".sprintHexUL($Ram1_End - 32768)."\n";
        if($HwType ne "MCU_RB_IFX_UC1_DEV2_B")
        {
            $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPRAM2_START    ".sprintHexUL($Ram2_Start)."\n";
            $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPRAM2_END      ".sprintHexUL($Ram2_End - 32768)."\n";
        }
        if( ($HwType eq "MCU_RB_IFX_UC1_DEV3_B") ||
            ($HwType eq "MCU_RB_IFX_UC1_DEV3_C") ||
            ($HwType eq "MCU_RB_IFX_UC1_DEV3_D") ||
            ($HwType eq "MCU_RB_IFX_UC1_DEV4_B")
        )
        {
            $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPSYSRAM_START  ".sprintHexUL($SysRam_Start)."\n";
            $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPSYSRAM_END    ".sprintHexUL($SysRam_Start + 24575)."\n";
        }
        # Location of fix rams must be consistent to end address in rba_MemLay_Linker.h
       	if($EcuSecu_Hsm_OnOff_Copy eq 'ON')
		{
       		$RetHeaderString .= "#define RBA_MEMLAY_ECUSECU_FIXRAM_START     ".sprintHexUL($Ram1_End - 4095)."\n";
       	}
       	else
       	{
        	$RetHeaderString .= "#define RBA_MEMLAY_ECUSECU_FIXRAM_START     ".sprintHexUL($Ram1_End - 6143)."\n";
       	}
        $RetHeaderString .= "#define RBA_MEMLAY_ECUSECU_FIXRAM_END       ".sprintHexUL($Ram1_End)."\n";
        $RetHeaderString .= "#define RBA_MEMLAY_CB_FIXRAM_START          ".sprintHexUL($Ram_End - 1023)."\n";
        $RetHeaderString .= "#define RBA_MEMLAY_CB_FIXRAM_END            ".sprintHexUL($Ram_End - 512)."\n";
        $RetHeaderString .= "#define RBA_MEMLAY_BOOTCTRL_FIXRAM_START    ".sprintHexUL($Ram_End - 511)."\n";
        $RetHeaderString .= "#define RBA_MEMLAY_BOOTCTRL_FIXRAM_END      ".sprintHexUL($Ram_End)."\n";
	}
	if($HwType =~ m/(JDP|ST)/)
	{
		$RetHeaderString .= "OUTPUT_FORMAT(\"elf32-powerpc\", \"elf32-powerpc\", \"elf32-powerpc\")\n";
        $RetHeaderString .= "OUTPUT_ARCH(powerpc)\n";
        $RetHeaderString .= "#endif\n\n";
	    $RetExpString .="    <CFGEXP_ENDIAN_TYPE>BigEndian</CFGEXP_ENDIAN_TYPE>\n";
        $RetHeaderString .= "#define RBA_MEMLAY_FIRMWARE_END                 0x0  \n";

		if ($HwType ne "MCU_RB_JDP_UC1_DEV1")
        {
        	$RetHeaderString .= "#define RBA_MEMLAY_DATA_RAM_ALL             RBA_MEMLAY_UL(0x48000000)\n";
       		$RetHeaderString .= "#define RBA_MEMLAY_CODE_RAM_ALL             RBA_MEMLAY_UL(0x08FBC000)\n";
       		$RetHeaderString .= "#define RBA_MEMLAY_CODE_RAM_ALL_SIZE        RBA_MEMLAY_UL(0x4000)\n";
    		$RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPRAM1_START    ".sprintHexUL($Ram1_Start)."\n";
	        $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPSYSRAM_START  ".sprintHexUL($SysRam_Start)."\n";
    	    $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPRAM1_END      ".sprintHexUL($Ram1_Start + 0xBFFF)."\n";
        	if($MemLay_CBSysRamSize eq "0")
        	{
        		$RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPSYSRAM_END    ".sprintHexUL($SysRam_End - 0x8000)."\n";
	        }
    	    else
        	{
        		$RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPSYSRAM_END    ".sprintHexUL($SysRam_Start + $MemLay_CBSysRamSize - 1)."\n";
        	}
        }

        if($HwType eq "MCU_RB_JDP_UC1_DEV3_C2" || $HwType eq "MCU_RB_ST_UC1_DEV3PLUS_C1")
        {
            $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPRAM_END       ".sprintHexUL($Ram_Start+28671)."\n";
        }
        else
        {
        	$RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPRAM_END       ".sprintHexUL($Ram_Start+32767)."\n";
        }

        if(($HwType ne "MCU_RB_JDP_UC1_DEV2") && ($HwType ne "MCU_RB_JDP_UC1_DEV2_C2") && ($HwType ne "MCU_RB_JDP_UC1_DEV1"))
        {
            $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPRAM2_START    ".sprintHexUL($Ram2_Start)."\n";
            $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPRAM2_END      ".sprintHexUL($Ram2_Start + 0xBFFF)."\n";
        }
        if ($HwType ne "MCU_RB_JDP_UC1_DEV1")
		{
        	# Additional ECUSECU_FIXRAM is needed due to unavailability of HSM internal ram on devices without HSM
        	# Check if HSM is present: For HSM devices     --> ECUSECU_FIXRAM_SIZE ~= 4Kb
       	 	#                          For Non-HSM devices --> ECUSECU_FIXRAM_SIZE ~= 6Kb

       		if($EcuSecu_Hsm_OnOff_Copy eq 'ON')
		    {
       		    $RetHeaderString .= "#define RBA_MEMLAY_ECUSECU_FIXRAM_START     ".sprintHexUL($SysRam_End - 5119)."\n";
       		}
       		else
       		{
                $RetHeaderString .= "#define RBA_MEMLAY_ECUSECU_FIXRAM_START     ".sprintHexUL($SysRam_End - 7167)."\n";
       		}
                $RetHeaderString .= "#define RBA_MEMLAY_ECUSECU_FIXRAM_END       ".sprintHexUL($SysRam_End - 1024)."\n";
        }
		if(($HwType eq "MCU_RB_JDP_UC1_DEV2_C2") ||
           ($HwType eq "MCU_RB_JDP_UC1_DEV3_C2") ||
           ($HwType eq "MCU_RB_JDP_UC1_DEV4_C2") ||
           ($HwType eq "MCU_RB_ST_UC1_DEV3PLUS_C1")
        )
        {
            # Location of fix rams must be consistent to end address in rba_MemLay_Linker.h
			$RetHeaderString .= "#define RBA_MEMLAY_CB_FIXRAM_START          ".sprintHexUL($SysRam_End-1023)."\n";
            $RetHeaderString .= "#define RBA_MEMLAY_CB_FIXRAM_END            ".sprintHexUL($SysRam_End-512)."\n";
            $RetHeaderString .= "#define RBA_MEMLAY_BOOTCTRL_FIXRAM_START    ".sprintHexUL($SysRam_End-511)."\n";
            $RetHeaderString .= "#define RBA_MEMLAY_BOOTCTRL_FIXRAM_END      ".sprintHexUL($SysRam_End)."\n";
        }
        elsif ($HwType eq "MCU_RB_JDP_UC1_DEV1")
        {
        	# Location of fix rams must be consistent to end address in rba_MemLay_Linker.h
			$RetHeaderString .="#define RBA_MEMLAY_ECUSECU_FIXRAM_START     ".sprintHexUL($Ram_End-1663)."\n";
			$RetHeaderString .="#define RBA_MEMLAY_ECUSECU_FIXRAM_END       ".sprintHexUL($Ram_End-640)."\n";
			$RetHeaderString .= "#define RBA_MEMLAY_CB_FIXRAM_START          ".sprintHexUL($Ram_End-639)."\n";
            $RetHeaderString .= "#define RBA_MEMLAY_CB_FIXRAM_END            ".sprintHexUL($Ram_End-512)."\n";
            $RetHeaderString .= "#define RBA_MEMLAY_BOOTCTRL_FIXRAM_START    ".sprintHexUL($Ram_End-511)."\n";
            $RetHeaderString .= "#define RBA_MEMLAY_BOOTCTRL_FIXRAM_END      ".sprintHexUL($Ram_End)."\n";
        }
        else
        {
        	# Location of fix rams must be consistent to end address in rba_MemLay_Linker.h
			$RetHeaderString .= "#define RBA_MEMLAY_CB_FIXRAM_START          ".sprintHexUL($Ram_End-1023)."\n";
            $RetHeaderString .= "#define RBA_MEMLAY_CB_FIXRAM_END            ".sprintHexUL($Ram_End-512)."\n";
            $RetHeaderString .= "#define RBA_MEMLAY_BOOTCTRL_FIXRAM_START    ".sprintHexUL($Ram_End-511)."\n";
            $RetHeaderString .= "#define RBA_MEMLAY_BOOTCTRL_FIXRAM_END      ".sprintHexUL($Ram_End)."\n";
        }

	}

    # Generic defines base on start and end address of Ram0
    $RetHeaderString .= "#define RBA_MEMLAY_EXTERN_TEMPRAM_START     ".sprintHexUL($Ram_Start)."\n";
    $RetHeaderString .= "#define RBA_MEMLAY_ADR_DATA_FRZ_MAILBOX    RBA_MEMLAY_BOOTCTRL_FIXRAM_START \n";


    return($RetHeaderString,$RetExpString);
}
####################################################################################################
# Function generate strings for CSA and Stack
#
# \param    array with configured content
#           maschine type
# \return   code strings
####################################################################################################
sub MemLay_CSA_Stack{
	my $Config = $_[0];
	my $HwType = $_[1];
	my $MEMLAYNumCSA;
	my $ReportString;
	my $HeaderString;
	my $LinkerHeaderString;
	my $CodeString ="";
	my $MEMLAYSizeStack;

	my $t1=CheckExistValue($Config->{rba_MemLay_NumCSA_CPU0},"rba_MemLay_NumCSA_CPU0");
    $MEMLAYNumCSA = Memlay_AnyToInt($t1);

    # Check number of CSA entries
    if($HwType =~ m/IFX/)
	{
        $ReportString  .= "\n\nCONFIGURED CSA size\n"
                       . "-------------------"
                       . "\n\nConfigured number of CSA entries CPU0: ". $MEMLAYNumCSA
                       . " --> needed size (in bytes): ". ($MEMLAYNumCSA * 64) ."\n";
        $HeaderString   .= "#define RBA_MEMLAY_NUM_CSA_CPU0         " . sprintf("0x%X\n", $MEMLAYNumCSA);
        $CodeString    .= "#if defined (__TASKING__) \n";
        $CodeString    .= "rba_MemLay_CSA_tun rba_MemLay_CSA_CPU0_un[RBA_MEMLAY_NUM_CSA_CPU0]   __attribute__ ((section(\".userCSA_CPU0_a64\")));\n";
        $CodeString    .= "#else\n";
        $CodeString    .= "rba_MemLay_CSA_tun rba_MemLay_CSA_CPU0_un[RBA_MEMLAY_NUM_CSA_CPU0]   __attribute__ ((asection(\".userCSA_CPU0_a64\")));\n";
        $CodeString    .= "#endif\n";
	    $HeaderString    .= "extern rba_MemLay_CSA_tun rba_MemLay_CSA_CPU0_un[RBA_MEMLAY_NUM_CSA_CPU0]; \n";

        if(exists($Config->{rba_MemLay_NumCSA_CPU1}))
        {
    	    $MEMLAYNumCSA = Memlay_AnyToInt($Config->{rba_MemLay_NumCSA_CPU1}->{content});
    	    $HeaderString   .= "#define RBA_MEMLAY_NUM_CSA_CPU1         " . sprintf("0x%X\n", $MEMLAYNumCSA);
    	    $CodeString    .= "#if defined (__TASKING__) \n";
			$CodeString    .= "rba_MemLay_CSA_tun rba_MemLay_CSA_CPU1_un[RBA_MEMLAY_NUM_CSA_CPU1]   __attribute__ ((section(\".userCSA_CPU1_a64\")));\n";
			$CodeString    .= "#else\n";
			$CodeString    .= "rba_MemLay_CSA_tun rba_MemLay_CSA_CPU1_un[RBA_MEMLAY_NUM_CSA_CPU1]   __attribute__ ((asection(\".userCSA_CPU1_a64\")));\n";
			$CodeString    .= "#endif\n";
    	    $HeaderString    .= "extern rba_MemLay_CSA_tun rba_MemLay_CSA_CPU1_un[RBA_MEMLAY_NUM_CSA_CPU1]; \n";
    	    $ReportString       .=  "\nConfigured number of CSA entries CPU1: ". $MEMLAYNumCSA
                              . " --> needed size (in bytes): ". ($MEMLAYNumCSA * 64) ."\n";
        }
        if(!($HwType =~ m/UC1_DEV2/))
        {
            if(exists($Config->{rba_MemLay_NumCSA_CPU2}))
            {
    	        $MEMLAYNumCSA = Memlay_AnyToInt($Config->{rba_MemLay_NumCSA_CPU2}->{content});
    	        $HeaderString   .= "#define RBA_MEMLAY_NUM_CSA_CPU2         " . sprintf("0x%X\n", $MEMLAYNumCSA);
    	        $CodeString    .= "#if defined (__TASKING__) \n";
			    $CodeString    .= "rba_MemLay_CSA_tun rba_MemLay_CSA_CPU2_un[RBA_MEMLAY_NUM_CSA_CPU2]   __attribute__ ((section(\".userCSA_CPU2_a64\")));\n";
				$CodeString    .= "#else\n";
				$CodeString    .= "rba_MemLay_CSA_tun rba_MemLay_CSA_CPU2_un[RBA_MEMLAY_NUM_CSA_CPU2]   __attribute__ ((asection(\".userCSA_CPU2_a64\")));\n";
				$CodeString    .= "#endif\n";
    	        $HeaderString    .= "extern rba_MemLay_CSA_tun rba_MemLay_CSA_CPU2_un[RBA_MEMLAY_NUM_CSA_CPU2]; \n";
    	        $ReportString       .=  "\nConfigured number of CSA entries CPU2: ". $MEMLAYNumCSA
                              . " --> needed size (in bytes): ". ($MEMLAYNumCSA * 64) ."\n";
            }
	    }
	}
    $t1=CheckExistValue($Config->{rba_MemLay_NumStack_CPU0},"rba_MemLay_NumStack_CPU0");
    $MEMLAYSizeStack = Memlay_AnyToInt($t1);
    CheckMultiple("rba_MemLay_NumStack_CPU0",$MEMLAYSizeStack,32);
	 # Check number of Stack entries
     $ReportString       .= "\n\nCONFIGURED Stack size\n"
                   . "-------------------"
                   . "\n\nConfigured Size of CPU0: ". $MEMLAYSizeStack ."\n";
    $HeaderString  .="#define RBA_MEMLAY_STACK_CPU0   ".$MEMLAYSizeStack."\n";
    $LinkerHeaderString  .="#define RBA_MEMLAY_STACK_CPU0   ".$MEMLAYSizeStack."\n";

	if(!($HwType =~ m/UC1_DEV1/))
	{
    	if(exists($Config->{rba_MemLay_NumStack_CPU1}))
    	{
    		$MEMLAYSizeStack =  Memlay_AnyToInt($Config->{rba_MemLay_NumStack_CPU1}->{content});
    		CheckMultiple("rba_MemLay_NumStack_CPU1",$MEMLAYSizeStack,32);
	    	$ReportString       .= "\n\nConfigured Size of CPU1: ". $MEMLAYSizeStack ."\n";
    	    $HeaderString  .="#define RBA_MEMLAY_STACK_CPU1   ".$MEMLAYSizeStack."\n";
        	$LinkerHeaderString  .="#define RBA_MEMLAY_STACK_CPU1   ".$MEMLAYSizeStack."\n";
    	}
	 }
    if(!($HwType =~ m/UC1_DEV2/) && (!($HwType =~ m/UC1_DEV1/)) )
    {
        if(exists($Config->{rba_MemLay_NumStack_CPU2}))
       {
    	    $MEMLAYSizeStack =  Memlay_AnyToInt($Config->{rba_MemLay_NumStack_CPU2}->{content});
    	    CheckMultiple("rba_MemLay_NumStack_CPU2",$MEMLAYSizeStack,32);
    	    $ReportString       .= "\n\nConfigured Size of CPU2: ". $MEMLAYSizeStack ."\n";
            $HeaderString  .="#define RBA_MEMLAY_STACK_CPU2   ".$MEMLAYSizeStack."\n";
            $LinkerHeaderString  .="#define RBA_MEMLAY_STACK_CPU2   ".$MEMLAYSizeStack."\n";
	    }
    }
    return($CodeString,$HeaderString,$ReportString,$LinkerHeaderString)
}

####################################################################################################
# Function: handle some config tag which have no big topic
#
# \param    array with configured content
# \return   code strings
####################################################################################################
sub MemLay_SmallConfigs{
	my $Config = $_[0];
	my $MACHINE_Type = $_[1];
	my $ReportString = "";
	my $HeaderString = "";
	my $LinkerHeaderString = "";
	my $ExportString = "";
	my $CodeString = "";
	my $TmpValue;
	my $BuildEnv;
	my $MemLay_FillPatern="0x0";

    ###################################################
	# Generate Hash Define to deactivate code in makes from BootCtrl, CB or EcuSecu
    if (exists($Config->{rba_MemLay_Build_Env}))
    {
    	if(($Config->{rba_MemLay_Build_Env}->{content} eq "ASW")||($Config->{rba_MemLay_Build_Env}->{content} eq "CB")||($Config->{rba_MemLay_Build_Env}->{content} eq "HSM")||($Config->{rba_MemLay_Build_Env}->{content} eq "ECUSECU")||($Config->{rba_MemLay_Build_Env}->{content} eq "BOOTCTRL"))
    	{
    		$BuildEnv=$Config->{rba_MemLay_Build_Env}->{content};
    		# Rename HSM to HSM_ is necessary to avoid double name with register HSM
    		if($BuildEnv eq "HSM")
    		{$BuildEnv=$BuildEnv."_"; }
    		$HeaderString .= "#define RBA_MEMLAY_MAKE_ENVIRONMENT  ".$BuildEnv."\n";
    	}
    	else
    	{
    		$ErrorMsg .=("# MEMLAY Config Error: rba_MemLay_Build_Env should be empty (recommended) or must be either ASW, CB, BootCtrl, EcuSecu or HSM!\n");
    	}
    }
    else
    {
    	$HeaderString .= "#define RBA_MEMLAY_MAKE_ENVIRONMENT ASW\n";
		$BuildEnv="ASW";
    }

    ###################################################
    # EnvRam Size
    if (exists($Config->{rba_MemLay_EnvRam_Conf_Size}))
    {
        my $MemLay_EnvRAmSize;
        # Convert input value in hex format if dez
        if($Config->{rba_MemLay_EnvRam_Conf_Size}->{content} =~ m/0x/)
        { $MemLay_EnvRAmSize = $Config->{rba_MemLay_EnvRam_Conf_Size}->{content}; }
        else
        { $MemLay_EnvRAmSize = sprintf("0x%X", $Config->{rba_MemLay_EnvRam_Conf_Size}->{content}); }
    	CheckMultiple("rba_MemLay_EnvRam_Conf_Size",hex($MemLay_EnvRAmSize),8);
    	$LinkerHeaderString .= "#define RBA_MEMLAY_ENVRAM_CONF_SIZE ".$MemLay_EnvRAmSize."\n";
    }
    else
    {
    	$LinkerHeaderString .= "#define RBA_MEMLAY_ENVRAM_CONF_SIZE 0\n";
    }

    ###################################################
    # Fill Pattern
    if (exists($Config->{rba_MemLay_FillPattern}))
    {
        $MemLay_FillPatern = $Config->{rba_MemLay_FillPattern}->{content};
    }
    $TmpValue=Memlay_AnyToInt($MemLay_FillPatern);
    $ExportString .= "    <CFGEXP_MEM_FILLPATTERN>".sprintf("0x%02X",$TmpValue)."</CFGEXP_MEM_FILLPATTERN>\n";

    ###################################################
    # EasyHook dSerap Size
    if (exists($Config->{rba_MemLay_EdRam_EHooks_Dserap}))
    {
        my $MemLay_DSerapSize = 0;
        # Convert input value in hex format if dez
        if($Config->{rba_MemLay_EdRam_EHooks_Dserap}->{content} eq "MAX")
        {
        	$LinkerHeaderString .= "#define RBA_MEMLAY_EHOOKS_DSERAP_MAXSIZE \n";
        }
        elsif($Config->{rba_MemLay_EdRam_EHooks_Dserap}->{content} =~ m/0x/)
        { $MemLay_DSerapSize = $Config->{rba_MemLay_EdRam_EHooks_Dserap}->{content}; }
            else
        { $MemLay_DSerapSize = sprintf("0x%X", $Config->{rba_MemLay_EdRam_EHooks_Dserap}->{content}); }
    	CheckMultiple("rba_MemLay_EyHooks_DSerap",hex($MemLay_DSerapSize),8);

    	$LinkerHeaderString .= "#define RBA_MEMLAY_EHOOKS_DSERAP_SIZE ".$MemLay_DSerapSize."\n";
    }

    ###################################################
    # CB SysRam

    my $MemLay_CBSysRamSize = 0;
    if (exists($Config->{rba_MemLay_SysRam_MaxCBSize}))
    {
        # Convert input value in hex format if dez
        if($Config->{rba_MemLay_SysRam_MaxCBSize}->{content} =~ m/0x/)
        { $MemLay_CBSysRamSize = hex($Config->{rba_MemLay_SysRam_MaxCBSize}->{content}); }
        else
        { $MemLay_CBSysRamSize = $Config->{rba_MemLay_SysRam_MaxCBSize}->{content}; }

    	$HeaderString .= "#define RBA_MEMLAY_CB_SYSRAM_SIZE ".sprintf("0x%X",$MemLay_CBSysRamSize)."\n";
    }

    ###################################################
    # BOOTCTRL_ABSOLUT_START
    $LinkerHeaderString .= "#define RBA_MEMLAY_BOOTCTRL_ABSOLUT_START RBA_MEMLAY_UL(".CheckExistValue($Config->{rba_MemLay_A2L_Start},"rba_MemLay_A2L_Start").")\n";

    ###################################################
    # HexMod trimming for infoBlock outside LinkChain
    if (exists($Config->{rba_MemLay_ExtraInfoBlockTrimming}))
    {
    	foreach $_ (@{$Config->{rba_MemLay_ExtraInfoBlockTrimming}})
    	{
    		if($_->{content} =~ m/0x/)
            { $TmpValue = $_->{content}; }
            else
            { $TmpValue = sprintf("0x%X", $_->{content}); }
    		$ExportString .= "    <CFGEXP_ADD_SEC_HEXMOD>".$TmpValue."</CFGEXP_ADD_SEC_HEXMOD>\n";
    	}
    }
    ###################################################
    # Get the information from Ecusecu module regarding HSM presence
    my $Ecusecu_h = conf_process::Pop("rba_EcuSecu");
    my $EcuSecu_Hsm_OnOff = "ON";

    if(exists($Ecusecu_h->{rba_EcuSecu_General}{rba_EcuSecu_Hsm_OnOff}))
    {
            if($Ecusecu_h->{rba_EcuSecu_General}{rba_EcuSecu_Hsm_OnOff}{content} eq 'false')
            {
                if($BuildEnv eq "ECUSECU")
				{
				    $HeaderString .= "#define RBA_MEMLAY_ECUSECU_HSM_ON_OFF OFF";
				}
                $EcuSecu_Hsm_OnOff = "OFF";
            }
    }
    if(($MACHINE_Type =~ m/DEV2/) || ($MACHINE_Type =~ m/DEV1/))
    {
        $EcuSecu_Hsm_OnOff = "OFF";
    }

    return($HeaderString, $LinkerHeaderString, $ExportString, $BuildEnv, $MemLay_CBSysRamSize, $EcuSecu_Hsm_OnOff)
}

####################################################################################################
# Function to move input values from alphanumeric into numeric or keep numeric vales
#
# \param    value (alphanumeric)
# \return   value (numeric)
####################################################################################################
sub Convert_Autsar_String{
	my $input = $_[0];
	my $ret;

	if($input =~ m/\d+/) {$ret=$input;}
	elsif($input eq "A") {$ret=0;}
	elsif($input eq "B") {$ret=1;}
	elsif($input eq "C") {$ret=2;}
	elsif($input eq "D") {$ret=3;}
	elsif($input eq "E") {$ret=4;}
	elsif($input eq "F") {$ret=5;}
	elsif($input eq "G") {$ret=6;}
	elsif($input eq "H") {$ret=7;}
	elsif($input eq "I") {$ret=8;}
	elsif($input eq "J") {$ret=9;}
	elsif($input eq "K") {$ret=10;}
	elsif($input eq "L") {$ret=11;}
	elsif($input eq "M") {$ret=12;}
	elsif($input eq "N") {$ret=13;}
    else
    {
        $ErrorMsg .= ("# MEMLAY Config Error: Invalid Configuration of InfoTableEntry!\n");
    }
	return ($ret)
}

####################################################################################################
# Function to convert hash define for section ID into numeric ID, or keep numeric value
#
# \param    hash define for section ID
#           list of all possible hash defines
# \return   ID (numeric)
####################################################################################################
sub GetIdNum{
	my $input = $_[0];
	my $SectionIdsArr = $_[1];
	my $ret=0;

	foreach $_(@$SectionIdsArr)
	{
		if($_->{NAME} eq $input)
		{
			$ret=($_->{ID});
		}
	}
    if($ret==0)
    {
        $ret=Memlay_AnyToInt($input);
    }
	return ($ret)
}

####################################################################################################
# Function to generate string with c hash defines for all possible section IDs
#
# \param    list of all possible hash defines
# \return   string
####################################################################################################
sub GenSecIdDef{
	my @input = @_;
	my $ret;

	$ret= "/*----------------------------------------*/\n".
          "/* Sub IDs for Infoblocks  (Lower 8bit of BlockID)*/\n".
          "/* Attention: For changes must be take care for consistence with BootCtrl etc. */\n\n";

	foreach $_(@input)
	{
		$ret .= "#define ".$_->{NAME}."    ".sprintf("0x%X", $_->{ID})."    ".$_->{COMMENT}."\n";
	}
	return ($ret);
}

####################################################################################################
# Function generate a array with physical flash section of ECU.
# If 2 flash section laying together, the the block were merged together.
#
# \param    List of physical resource list
# \return   string with array
####################################################################################################
sub GenDataArray{
	my @MemLay_SubMemAreas = @_;
	my $CodeRetString="";
	my $HeaderRetString="";
	my $TmpStart=0;
	my $TmpEnd=0;
	my $CntElm=1;


	$CodeRetString .= "const rba_MemLay_LayOutArr_tst rba_MemLay_LayOutDataArr_cas[] = \n";
	$CodeRetString .= "{\n";
	foreach $_(@MemLay_SubMemAreas)
	{
		my $InputStart=Memlay_AnyToInt($_->{STARTADR});
		my $InputEnd=(Memlay_AnyToInt($_->{ENDADR}));

		if($_->{PROGTYPE} eq "Data")
		{
		    if($TmpEnd == ($InputStart - 1))
		    {
		    	$TmpEnd  = $InputEnd;
		    }
		    else
		    {
		    	if($TmpStart != 0)
		    	{
		    		$CodeRetString .="    {".sprintf("0x%Xu", $TmpStart).", ".sprintf("0x%Xu", $TmpEnd)."},\n";
		    		$CntElm++;
		    	}
		    	$TmpStart= $InputStart;
		        $TmpEnd  = $InputEnd;
		    }
		}
	}
	$CodeRetString .="    {".sprintf("0x%Xu", $TmpStart).", ".sprintf("0x%Xu", $TmpEnd)."},\n";
	$CodeRetString .="};\n";

	$HeaderRetString .= "extern const rba_MemLay_LayOutArr_tst rba_MemLay_LayOutDataArr_cas[".$CntElm."];  \n";

	return($CodeRetString, $HeaderRetString);
}

####################################################################################################
# Function to check which infotable entries should be generated depending on build env
#
# \param
# \return
####################################################################################################
sub MemLay_SecEndAdd{
    my $ValidMemLay = $_[0];
    my $BuildEnv = $_[1];
    my $retCode="";
    my $retHeader="";
    my $Entry;


#   { @MemLay_ValidIBNames = ( "HSM0","HSM1"  ); }
#   { @MemLay_ValidIBNames = ( "BOOTCTRL","ECUSECUSRV0", "ECUSECUSRV1","CTPROT","CB","ASW0","ASW1","ASW2","ASW3","CUST","DS0","DS1","VDS" ); }
    $retCode .="/* MISRA RULE 8.8 VIOLATION: only local usage */\n";
    foreach $Entry(@$ValidMemLay)
    {

        if(($BuildEnv eq "ASW" ) && ($Entry->{ID} =~ m/(ASW0|ASW1|ASW2|ASW3|DS0|DS1|VDS|CUST|CTPROT)/))
        {
            $retCode .="#if defined (__TASKING__) \n";
			$retCode .="const  __attribute__ ((section(\".Section_".$Entry->{ID}."_InfoTable\",\"f=a\"))) uint32 rba_MemLay_SecEnd".$Entry->{ID}."_cu32= ".$Entry->{ENDADR}."u;\n";
			$retCode .="#else \n";
            $retCode .="const  __attribute__ ((asection(\".Section_".$Entry->{ID}."_InfoTable\",\"f=a\"))) uint32 rba_MemLay_SecEnd".$Entry->{ID}."_cu32= ".$Entry->{ENDADR}."u;\n";
			$retCode .="#endif \n";
        }
        if(($BuildEnv eq "BOOTCTRL" ) && ($Entry->{ID} =~ m/(BOOTCTRL)/))
        {
            $retCode .="#if defined (__TASKING__) \n";
			$retCode .="const  __attribute__ ((section(\".Section_".$Entry->{ID}."_InfoTable\",\"f=a\"))) uint32 rba_MemLay_SecEnd".$Entry->{ID}."_cu32= ".$Entry->{ENDADR}."u;\n";
			$retCode .="#else \n";
            $retCode .="const  __attribute__ ((asection(\".Section_".$Entry->{ID}."_InfoTable\",\"f=a\"))) uint32 rba_MemLay_SecEnd". $Entry->{ID}."_cu32= ".$Entry->{ENDADR}."u;\n";
			$retCode .="#endif \n";
        }
        if(($BuildEnv eq "CB" ) && ($Entry->{ID} =~ m/(CB|ASW0|ASW1|ASW2|ASW3|DS0|DS1|VDS|CUST|CTPROT)/))
        {
            $retCode .="#if defined (__TASKING__) \n";
			$retCode .="const  __attribute__ ((section(\".Section_".$Entry->{ID}."_InfoTable\",\"f=a\"))) uint32 rba_MemLay_SecEnd".$Entry->{ID}."_cu32= ".$Entry->{ENDADR}."u;\n";
			$retCode .="#else \n";
            $retCode .="const  __attribute__ ((asection(\".Section_".$Entry->{ID}."_InfoTable\",\"f=a\"))) uint32 rba_MemLay_SecEnd". $Entry->{ID}."_cu32= ".$Entry->{ENDADR}."u;\n";
			$retCode .="#endif \n";
        }
        if(($BuildEnv eq "ECUSECU" ) && ($Entry->{ID} =~ m/(ECUSECUSRV0|ECUSECUSRV1)/))
        {
            $retCode .="#if defined (__TASKING__) \n";
			$retCode .="const  __attribute__ ((section(\".Section_".$Entry->{ID}."_InfoTable\",\"f=a\"))) uint32 rba_MemLay_SecEnd".$Entry->{ID}."_cu32= ".$Entry->{ENDADR}."u;\n";
			$retCode .="#else \n";
            $retCode .="const  __attribute__ ((asection(\".Section_".$Entry->{ID}."_InfoTable\",\"f=a\"))) uint32 rba_MemLay_SecEnd". $Entry->{ID}."_cu32= ".$Entry->{ENDADR}."u;\n";
			$retCode .="#endif \n";
        }
    }
    return( $retCode)
}

###################################################################################################
# Function for printing unsigned long hex values.
#
# \param   value to be printed.
# \return  printed string
# \retval  none
####################################################################################################
sub sprintHexUL {
    my ( $Value ) = @_;
    my $retVal="";

    $retVal = sprintf("RBA_MEMLAY_UL(0x%X)", $Value);

    return $retVal;
}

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
    my $LogFile            = 'C:\temp\Debug_rba_memlay_ecuproc.pm.log';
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
# anonymous function
{
  1;
}
