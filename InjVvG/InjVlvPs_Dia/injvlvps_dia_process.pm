
####################################################################################################
# Script used to generate configuration files for INJVLVPS_DIA module:
# - injvlvps_dia_auto_conf.h
####################################################################################################
package injvlvps_dia_process;
require Exporter;

use conf_process;

use strict;

my $INJVLVPS_DIA_CONFIG_SCRIPT_VERSION='injvlvps_dia_process.pm@@\main\basis\b_CORE\4';
#
# Local variables inerited by the main program.
#
my $gen_headers_target;
my $gen_pavast_target;

my $flist_gen_headers;
my $flist_gen_pavast;

my $self_store_dir;       # storage location of the the perl module itself.

####################################################################################################
# Global variables
####################################################################################################
my @hashGenerateFiles;                             # Array for filenames and contents to generate
my @arrOfSpi;
my @arrOfOSRequirements;

my $hfile;                      # String to be filled with data for injvlvps_dia_auto_conf.h
my $pavastfile ;                # String to be filled with data for injvlvps_dia_auto_pavast.xml

my $injvlvps_dia_template_conf_h = "injvlvps_dia_template_conf.ht";
my $injvlvps_dia_template_pavast = "injvlvps_dia_template_pavast.xt";

####################################################################################################
# Default configuration values
####################################################################################################

my %gen_files = ( "headers"  => [ "injvlvps_dia_auto_conf.h" ],
				  "pavast"   => [ "injvlvps_dia_auto_pavast.xml" ] );

####################################################################################################
# WhoAmI
####################################################################################################
sub WhoAmI
{
    return "INJVLVPS_DIA";
}

sub Register
{

    my $target_path_arr = $_[1];
       $self_store_dir  = $_[2];
    my $genfilelists    = $_[3];
    my $flist_arr       = $_[4];

    my @additional_files = ();
    my $file;

    $gen_headers_target  = $$target_path_arr[1];   # ($_[1])->[1]
    $gen_pavast_target   = $$target_path_arr[4];
	
    if ($genfilelists)
    {
        $flist_gen_headers  = $$flist_arr[1];       # ($_[4])->[1]
		$flist_gen_pavast   = $$flist_arr[3];

        @additional_files = @{$gen_files{"headers"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_headers_target$1/;
        }
        push @{$flist_gen_headers}, @additional_files;
		
	@additional_files = @{$gen_files{"pavast"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pavast_target$1/;
        }
        push @{$flist_gen_pavast}, @additional_files;
    }
}

####################################################################################################
# Set Globals
####################################################################################################
sub SetGlobals
{
    # Nothing to do here
}


####################################################################################################
# Forward method
####################################################################################################
#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------

sub Forward
{
    my %hashNodeINJVLVPS_DIA;

	my @DiaErrMsk_a;
	my $DiaErrMsk_s;
	
	my @Vlv_a;
	my $Vlv_s;
	my @StartData;
	my $Start;
	
	my $InjVlvPs_DiaData_s;
	
	my $FltMskTstReq_s;
	my $FltMskTstOpt_s;
	my $FltMskErrReq_s;
	my $FltMskErrOpt_s;
	
	my $ExistReqFlt_s;
	
	my $FaultStruct_s;
	
	my $temp_Element;
	my $temp_DFC_Element;
	my $temp_FscStFlt;
	
	my $temp_BnkErrAvl;
	
	my $InjVlvPs_Dia_BnkErr_CylInd_s;
	
	my $InjVlvPs_Dia_Pavast_NumBnkErr_s;	
	my $InjVlvPs_Dia_Pavast_OwnElements_s;
	my $InjVlvPs_Dia_Pavast_Ref_num_cyl_bnk_s;
	my $InjVlvPs_Dia_Pavast_num_cyl_bnk_s;
	
	my $temp;
	my $i;
	my $j;
	
    ################################################################################################
    # Initialize hashes with configuration template files
    ################################################################################################
    open(HFile, "< $self_store_dir/$injvlvps_dia_template_conf_h")
         or conf_process::Exit(
                "\nERROR (INJVLVPS_DIA)\n" .
                "Template file $self_store_dir/$injvlvps_dia_template_conf_h not existing"
            );
    {
        local $/;
        $hfile = <HFile>;
    }
    close(HFile);

	open(PAVASTFILE, "< $self_store_dir/$injvlvps_dia_template_pavast")
         or conf_process::Exit(
                "\nERROR (INJVLVPS_DIA)\n" .
                "Template file $self_store_dir/$injvlvps_dia_template_pavast not existing"
            );
    {
        local $/;
        $pavastfile = <PAVASTFILE>;
    }
    close(PAVASTFILE);	

    ################################################################################################
    # Evaluate the XML-File
    ################################################################################################

    # **********************************************************************************************
    # check if INJVLVPS_DIA-node exists, otherwise there is maybe no XML-File
    # **********************************************************************************************
    $hashNodeINJVLVPS_DIA{INJVLVPS_DIA} = conf_process::Pop("INJVLVPS_DIA");
       
	   
	# **********************************************************************************************
	# collect data for injvlvps_dia_auto_pavast.xml
	# **********************************************************************************************
	
    $InjVlvPs_Dia_Pavast_OwnElements_s =  "NUMCYLMAX_SY";
	
	if(exists $hashNodeINJVLVPS_DIA{INJVLVPS_DIA}{INJVLVPS_DIA_BNKERR_CYLIND})
    {
        $InjVlvPs_Dia_BnkErr_CylInd_s =  $hashNodeINJVLVPS_DIA{INJVLVPS_DIA}{INJVLVPS_DIA_BNKERR_CYLIND}{content};
		
		# remove whitespaces
		$InjVlvPs_Dia_BnkErr_CylInd_s =~ s/\s+//g;
    }
    else
    {
        conf_process::Exit(
                    "\nERROR (INJVLVPS_DIA)\n" .
                    "XML-Tag INJVLVPS_DIA_BNKERR_CYLIND is missing!"
                );
    }
	
	# **********************************************************************************************
	# collect data for injvlvps_dia_auto_conf.h
	# **********************************************************************************************
	
    # ******************************************************************************************
    # assignment of the comlementary cylinder on one injection bank
    # ******************************************************************************************
	$InjVlvPs_DiaData_s   = "";
	
	$FltMskTstReq_s = "";
	$FltMskTstOpt_s = "";
	$FltMskErrReq_s = "";
	$FltMskErrOpt_s = "";
	
	$ExistReqFlt_s = 0;
	
	$FaultStruct_s = "";
	$i = 0;
	
	$temp_BnkErrAvl = 0;
	
	if(exists $hashNodeINJVLVPS_DIA{INJVLVPS_DIA}{INJVLVPS_DIA_ERRMSK})
    {   #INJVLVPS_DIA-Chip specific data XML-field exists
        @DiaErrMsk_a =  @{$hashNodeINJVLVPS_DIA{INJVLVPS_DIA}{INJVLVPS_DIA_ERRMSK}};
			
		foreach $DiaErrMsk_s (@DiaErrMsk_a)
        {
			#Check availability of configuration tag INJVLVPS_DIA_DFC_ELEMENT_NAME
            if (exists $DiaErrMsk_s->{INJVLVPS_DIA_DFC_ELEMENT_NAME})
			{
				$temp_DFC_Element = $DiaErrMsk_s->{INJVLVPS_DIA_DFC_ELEMENT_NAME}{content};
				$temp_Element     = $DiaErrMsk_s->{INJVLVPS_DIA_DFC_ELEMENT_NAME}{content};
				$temp_Element	  =~ s/DFC_+//g;          # remove DFC_ before element name
				
				$FltMskTstReq_s  .= "\n#define\t".$temp_Element."_BMSK_TST_REQ\t\t(".$temp_Element."_BMSK_ERR_REQ <<0x10)";
				$FltMskTstOpt_s  .= "\n#define\t".$temp_Element."_BMSK_TST_OPT\t\t(".$temp_Element."_BMSK_ERR_OPT <<0x10)";
				$FltMskErrReq_s  .= "\n#define\t".$temp_Element."_BMSK_ERR_REQ\t\t";
				$FltMskErrOpt_s  .= "\n#define\t".$temp_Element."_BMSK_ERR_OPT\t\t";
										
				############################################################
								
				if ($i > 0)
				{
					$FaultStruct_s .= "\n\t,{&(".$temp_DFC_Element.")";
				}				
				else
				{
					$FaultStruct_s .= "\n\t {&(".$temp_DFC_Element.")";
				}
				
				$FaultStruct_s .= ", ".$temp_Element."_BMSK_TST_REQ";
				$FaultStruct_s .= ", ".$temp_Element."_BMSK_ERR_REQ";
				$FaultStruct_s .= ", ".$temp_Element."_BMSK_TST_OPT";
				$FaultStruct_s .= ", ".$temp_Element."_BMSK_ERR_OPT";
			
				############################################################
				
				if (exists $DiaErrMsk_s->{INJVLVPS_DIA_REQUIRED_FAULT_FLAGS})
				{
					my $ReqFltFlgs_s;
					
					# get INJVLVPS_DIA_FSC_ST_FLT  content, may one or more fault masks seperated by commas
					$ReqFltFlgs_s = $DiaErrMsk_s->{INJVLVPS_DIA_REQUIRED_FAULT_FLAGS}{content};
					$ReqFltFlgs_s =~ s/\s+//g;                           # remove whitespaces
					$ReqFltFlgs_s =~ s/,+$//;                            # remove trailing commas
					
					$temp_FscStFlt = "";
					$j = 0;
					# loop through list of fault masks, may be one ore more seperated by commas
					foreach my $FltFlg_s (split(/,/, $ReqFltFlgs_s ))
					{			
						if ($j > 0)
						{
							$temp_FscStFlt .= " | ";
						}
						$temp_FscStFlt .= $FltFlg_s;
						$j = $j + 1;
					} # foreach my  $FltFlg_s
					
					if ($j > 0)
					{
						$FltMskErrReq_s .= "(".$temp_FscStFlt.")";
						$ExistReqFlt_s   = 1;
					}
					else
					{
						$FltMskErrReq_s .= "(0x00000000u)";
						$ExistReqFlt_s   = 0;
					}
					
				}
				else
				{
					conf_process::Exit("\nERROR (INJVLVPS_DIA)\n" .
						"Missing XML-Tag INJVLVPS_DIA_REQUIRED_FAULT_FLAGS in INJVLVPS_DIA_ERRMSK!");
				}
				
				############################################################
				
				if (exists $DiaErrMsk_s->{INJVLVPS_DIA_OPTIONAL_FAULT_FLAGS})
				{
					my $OptFltFlgs_s;
					
					# get INJVLVPS_DIA_FSC_ST_FLT  content, may one or more fault masks seperated by commas
					$OptFltFlgs_s = $DiaErrMsk_s->{INJVLVPS_DIA_OPTIONAL_FAULT_FLAGS}{content};
					$OptFltFlgs_s =~ s/\s+//g;                           # remove whitespaces
					$OptFltFlgs_s =~ s/,+$//;                            # remove trailing commas
					
					$temp_FscStFlt = "";
					$j = 0;
					# loop through list of fault masks, may be one ore more seperated by commas
					foreach my $FltFlg_s (split(/,/, $OptFltFlgs_s ))
					{			
						if ($j > 0)
						{
							$temp_FscStFlt .= " | ";
						}
						$temp_FscStFlt .= $FltFlg_s;
						$j = $j + 1;
					} # foreach my  $FltFlg_s
					
					if ($j > 0)
					{
						$FltMskErrOpt_s .= "(".$temp_FscStFlt.")";
					}
					else
					{
						if($ExistReqFlt_s >0)
						{
							$FltMskErrOpt_s .= "(0x00000000u)";
						}
						else
						{
							conf_process::Exit("\nERROR (INJVLVPS_DIA)\n" .
								"At least one optional fault flag in INJVLVPS_DIA_OPTIONAL_FAULT_FLAGS or ".
								"one required fault flag in INJVLVPS_DIA_REQUIRED_FAULT_FLAGS must be defined!");
						}
					}
					
				}
				else
				{
					conf_process::Exit("\nERROR (INJVLVPS_DIA)\n" .
								"Missing XML-Tag INJVLVPS_DIA_OPTIONAL_FAULT_FLAGS in INJVLVPS_DIA_ERRMSK!");
				}
				
				############################################################
				if (exists $DiaErrMsk_s->{INJVLVPS_DIA_ABMMSK})
				{
					my $AbmMsk_s;
					
					# get INJVLVPS_DIA_FSC_ST_FLT  content, may one or more fault masks seperated by commas
					$AbmMsk_s = $DiaErrMsk_s->{INJVLVPS_DIA_ABMMSK}{content};
					$FaultStruct_s .= ", &(".$AbmMsk_s."_u8[0])";
					
				}
				else
				{
					conf_process::Exit("\nERROR (INJVLVPS_DIA)\n" .
						"Missing XML-Tag INJVLVPS_DIA_ABMMSK in INJVLVPS_DIA_ERRMSK!");
				}
				
				############################################################
				
				# Check, if bank-specific DFCs should be cylinderindividual
				if($InjVlvPs_Dia_BnkErr_CylInd_s eq "YES")
				{
					$FaultStruct_s .= ", INJVLVPS_DIA_CYLIND}";
				}
				elsif($InjVlvPs_Dia_BnkErr_CylInd_s eq "NO")
				{
					# Check, if this DFC is one of the bank-specific DFCs
					if($temp_DFC_Element eq "DFC_InjVlv_DI_ScBnk")
					{
						$FaultStruct_s .= ", INJVLVPS_DIA_BNKIND}";
						
						# Anzahl von Bankindividuellen Fehler inkrementieren
						$temp_BnkErrAvl = $temp_BnkErrAvl + 1;
					}
					else
					{
						$FaultStruct_s .= ", INJVLVPS_DIA_CYLIND}";
					}
				}
				else
				{
					conf_process::Exit("\nERROR (INJVLVPS_DIA)\n" .
						"Wrong content of XML-Tag InjVlvPs_Dia_BnkErr_CylInd_s!\n".
						"Possible contents are YES, NO");
				}
				
				############################################################
				$i = $i + 1;
			}			
			else
            {
                conf_process::Exit("\nERROR (INJVLVPS_DIA)\n" .
					"Missing XML-Tag INJVLVPS_DIA_DFC_ELEMENT_NAME in INJVLVPS_DIA_ERRMSK!");
            }
        }
		
		$InjVlvPs_Dia_Pavast_Ref_num_cyl_bnk_s = "$InjVlvPs_Dia_Pavast_OwnElements_s";
		$InjVlvPs_Dia_Pavast_num_cyl_bnk_s     = "$InjVlvPs_Dia_Pavast_OwnElements_s";
		
		# Wenn kein bankspezifischer Fehlerpfad vorhanden ist, ...
		if($temp_BnkErrAvl == 0)
		{
			# ...dann gibt es genau so viele Bankfehler wie Zylinderfehler
			$InjVlvPs_Dia_Pavast_NumBnkErr_s = $InjVlvPs_Dia_Pavast_OwnElements_s;
		}
		else
		{
			# ansonsten werden nur so viele Bankfehler wie Bänke
			if(exists $hashNodeINJVLVPS_DIA{INJVLVPS_DIA}{INJVLVPS_DIA_NUM_BNK})
			{
				$InjVlvPs_Dia_Pavast_NumBnkErr_s =  $hashNodeINJVLVPS_DIA{INJVLVPS_DIA}{INJVLVPS_DIA_NUM_BNK}{content};
				
				$InjVlvPs_Dia_Pavast_Ref_num_cyl_bnk_s .= "</SHORT-NAME> \n<CATEGORY>ADJUSTABLE</CATEGORY> \n<SW-DATA-DEF-PROPS> \n<SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF> \n";
				$InjVlvPs_Dia_Pavast_Ref_num_cyl_bnk_s .= "<SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS> \n<SW-COMPU-METHOD-REF>default</SW-COMPU-METHOD-REF> \n";
				$InjVlvPs_Dia_Pavast_Ref_num_cyl_bnk_s .= "</SW-DATA-DEF-PROPS> \n</SW-SYSTEMCONST> \n<SW-SYSTEMCONST> \n<SHORT-NAME>$InjVlvPs_Dia_Pavast_NumBnkErr_s";

				$InjVlvPs_Dia_Pavast_num_cyl_bnk_s .= "</SW-SYSTEMCONST-REF>\n<SW-SYSTEMCONST-REF>$InjVlvPs_Dia_Pavast_NumBnkErr_s";
			}
			else
			{
				conf_process::Exit(
							"\nERROR (INJVLVPS_DIA)\n" .
							"XML-Tag INJVLVPS_DIA_NUM_BNK is missing!"
						);
			}
		}
		
		$InjVlvPs_DiaData_s .= "/************************************************************************/\n";
		$InjVlvPs_DiaData_s .= "/*                 Check of system constants used in this module        */\n";
		$InjVlvPs_DiaData_s .= "/************************************************************************/\n";
		$InjVlvPs_DiaData_s .= "\n";
		$InjVlvPs_DiaData_s .= "#ifndef $InjVlvPs_Dia_Pavast_OwnElements_s\n";
		$InjVlvPs_DiaData_s .= "\t#error >>>> '$InjVlvPs_Dia_Pavast_OwnElements_s' not defined!\n";
		$InjVlvPs_DiaData_s .= "#endif\n\n";
		
		# Wenn bankspezifische DFCs vorhanden sind, ...
		if($temp_BnkErrAvl > 0)
		{
			$InjVlvPs_DiaData_s .= "#ifndef $InjVlvPs_Dia_Pavast_NumBnkErr_s\n";
			$InjVlvPs_DiaData_s .= "\t#error >>>> '$InjVlvPs_Dia_Pavast_NumBnkErr_s' not defined!\n";
			$InjVlvPs_DiaData_s .= "#endif\n\n";
		}
		$InjVlvPs_DiaData_s .= "\n\n";
	
	
		$InjVlvPs_DiaData_s .= "/* Zylinderindividuelle Fehler - Elektrische Fehler */\n";
		$InjVlvPs_DiaData_s .= "#define INJVLVPS_CNTFAULTPATH_CYL\t".$i;
		$InjVlvPs_DiaData_s .= "\n\n\n\n";
		
		$InjVlvPs_DiaData_s .= "/* Bitmasken fuer die einzelnen Fehler - Vorteil: mehrere Fehler sind so verknuepfbar */\n";
		$InjVlvPs_DiaData_s .= "/* Kombinierte erforderliche Fehlerinformationen fuer die einzelnen Fehlerpfade (DFCs) */";
		$InjVlvPs_DiaData_s .= $FltMskErrReq_s;
		$InjVlvPs_DiaData_s .= "\n\n";
		$InjVlvPs_DiaData_s .= "/* Kombinierte optionale Fehlerinformationen fuer die einzelnen Fehlerpfade (DFCs) */";
		$InjVlvPs_DiaData_s .= $FltMskErrOpt_s;
		$InjVlvPs_DiaData_s .= "\n\n\n";
		
		$InjVlvPs_DiaData_s .= "/* Kombinierte erforderliche Tested-Flags fuer die einzelnen Fehlerpfade (DFCs) */";
		$InjVlvPs_DiaData_s .= $FltMskTstReq_s;
		$InjVlvPs_DiaData_s .= "\n\n";
		$InjVlvPs_DiaData_s .= "/* Kombinierte optionale Tested-Flags fuer die einzelnen Fehlerpfade (DFCs) */";
		$InjVlvPs_DiaData_s .= $FltMskTstOpt_s;
		$InjVlvPs_DiaData_s .= "\n\n\n\n";
		
		$InjVlvPs_DiaData_s .= "CONST_FAST(static const InjVlvPs_DSMFaultPath_Const_t InjVlvPs_FaultPath_Cyl[".$i."])=\n";
		$InjVlvPs_DiaData_s .= "{";
		$InjVlvPs_DiaData_s .= $FaultStruct_s;
		$InjVlvPs_DiaData_s .= "\n};\n";
    }
 

    # **********************************************************************************************
    # create injvlvps_dia_auto_conf.h 
    # **********************************************************************************************
	$temp="</INJVLVPS_DIA_ERRMSKASSIGN/>";	
    $hfile =~ s/$temp/$InjVlvPs_DiaData_s/;	
	
	
	$pavastfile =~ s/REF_SYS_CONST_NUM_CYL_BNK/$InjVlvPs_Dia_Pavast_Ref_num_cyl_bnk_s/;
	$pavastfile =~ s/REF_SYS_CONST_NUM_BNK/$InjVlvPs_Dia_Pavast_NumBnkErr_s/;
	$pavastfile =~ s/OWN_SYS_CONST_NUM_BNKERR/$InjVlvPs_Dia_Pavast_NumBnkErr_s/;
	$pavastfile =~ s/IMP_SYS_CONST_NUM_CYL_BNK/$InjVlvPs_Dia_Pavast_num_cyl_bnk_s/;
	

    @hashGenerateFiles = (
        {
            FILE => $gen_headers_target . $gen_files{"headers"}[0],
            CONTENT => "$hfile",
       },
		{
            FILE => $gen_pavast_target . $gen_files{"pavast"}[0],
			CONTENT => "$pavastfile",
        }
    );

}

####################################################################################################
# Handle generation process of specified array of files.
#
# Function is used to handle gneration process of files which have to be generated for this module.
#
# \param   none
# \return  void
# \retval  none
####################################################################################################
sub Generate
{
    my $name;

    # Loop through all files which have to be generated
    foreach $name (@hashGenerateFiles)
    {
       conf_process::GenerateFile($name->{FILE}, $name->{CONTENT});
    }
}

####################################################################################################
# C h e c k  I f  V a l u e  I s  A  N u m b e r
# This function checks if the parameter which is transfered is a number
# Otherwise a error message is prompted
#
# $Number: parameter which is transfered (Tabs and spaces are removed)
# $ErrorMessage: Error Message, if transfered parameter is no number
####################################################################################################
sub CheckIfValueIsANumber()
{
    my $Number;
    my $ErrorMessage;
    my $return;

    $return = 0;

    ($Number, $ErrorMessage)=@_;
    $Number =~ s/\s//g;    #replaces all blanks, Tabs that are between the XML-Tags
	
    if ($Number =~ m/\b([+-]?\d+)\b/)
    {
        if (abs($Number) ne $1)
        {   #Maybe content of the tag are several words
            conf_process::Exit(
                        "\nERROR (INJVLVPS_DIA)\n" .
                        "\"$Number\" $ErrorMessage"
                    );
        }
        else
        {
            $return=$Number;
        }
    }
    else
    {
        conf_process::Exit(
                    "\nERROR (INJVLVPS_DIA)\n" .
                    "\"$Number\" $ErrorMessage"
                );
    }
    return ($return);
}

#sub numerisch {$a <=> $b};

####################################################################################################
# Anonymous function
####################################################################################################
{
  1;
}
