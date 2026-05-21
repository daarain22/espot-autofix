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
#  C o E n g 
#
####################################################################################################

package coeng_conf_process;
require Exporter;

@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);

use strict;
use Data::Dumper;
use conf_process;


####################################################################################################
# global variables
####################################################################################################
my %hConf = ();
my $nrEomMax 	= 32;
my $nrStgMax 	= 16;
my $nrPrioMax 	= 16;

#
# Template Files
#
my %tpl_files = ( "conf"         	=> [    "coeng_conf.ht"        		],
                  "msrxml"			=> [    "coeng_conf.xmt"			],
				  "fsxml"			=> [	"coeng_conf_fs.xmt"			]);

#
# Files to generate
#
my %gen_files = ( "headers"         => [    "coeng_auto_conf.h"        	],
                  "pavastvariant"   => [    "coeng_auto_pavast.xml",
											"coeom_auto_pavast.xml"		],
                  "report"          => [    "coeng_report.txt",
											"coeom_report.txt"			],
				  "fs"				=> [	"coeng_conf_auto_var_fs.xml"]);


#
# Variables initialized by method 'Register'
#
my $gen_headers_target;
my $gen_pavala_target;
my $gen_report_target;
my $gen_pavastvariant_target;
my $gen_eps_target;
my $gen_fs_target;
my @arrayGenerateFiles;
my $flist_gen_headers;
my $flist_gen_pavala;
my $flist_gen_pavastvariant;
my $self_store_dir;                         # storage location of the the perl module itself
  

####################################################################################################
#
# WhoAmI
#
####################################################################################################
sub WhoAmI
{             
    return "COENG";
}


####################################################################################################
# Register
#
# Get the target paths of the different file types which can be created in this module;
# Append the files which will be created in this file in the corresponding filelists;
# List all push intentions here.
####################################################################################################
sub Register
{
    # Parameter passing:
    #                        $_[0] is self;
    my $target_path_arr    = $_[1];
       $self_store_dir     = $_[2];
    my $genfilelists       = $_[3];
    my $flist_arr          = $_[4];

    # Local variables:
    my @additional_files   = ();
    my $file;

    conf_process::Log("# start " . WhoAmI() . " configuration script!\n");

    $gen_headers_target          = $$target_path_arr[1];
    $gen_report_target           = $$target_path_arr[6];
    $gen_pavastvariant_target    = $$target_path_arr[14];
    $gen_pavala_target           = $$target_path_arr[15];
	$gen_eps_target 			 = $$target_path_arr[19];
	$gen_fs_target				 = $$target_path_arr[22];

    if ($genfilelists)
    {
        $flist_gen_headers       = $$flist_arr[1];
        $flist_gen_pavastvariant = $$flist_arr[10];

        #
        # files will be generated to the corresponding filelists.
        #		
        @additional_files = @{$gen_files{"headers"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_headers_target$1/;
        }
        push @{$flist_gen_headers}, @additional_files;

        @additional_files = @{$gen_files{"pavastvariant"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pavastvariant_target$1/;
        }
        push @{$flist_gen_pavastvariant}, @additional_files;
	}
}


####################################################################################################
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
####################################################################################################
sub Forward
{    
    conf_process::Log("# begin forward phase for " . WhoAmI() . "\n");

    ################################################################################################
    # Take relevant data part of parsed data
    ################################################################################################    
    $hConf{COENG} = conf_process::Pop(WhoAmI()); 

    conf_process::Log("# begin initializing");
    conf_process::Log("\nCoEng Set configuration");
			
	require	$self_store_dir. "coeng_conf_msr_genr.pm";

	# Get EOM Configuration from CONFDATA ##########################################################
	# Create msr_genr instance for EOM Configuration
	my $hEOMConf = coeng_conf_msr_genr->new();
	
	if (exists $hConf{COENG}->{COENG_EOMS}) {
		# Introduce "Configuration of CoEng Sets" in the report
		$hEOMConf->PushLog("Configuration of the Engine Operation Modes\n");

		# Initialize EOM Configuration array
		my $nrEomCfgd		= 0;
		my $nrStgCfgd		= 0;
		my @aVrblEom 		= ();	push( @aVrblEom, 		"n/a ($_)") for (0..($nrEomMax-1));
		my @aVrblEomCfgd	= ();
		my @aIdxEomCfgd		= ();
		my @aVrblStg 		= ();	push( @aVrblStg, 	"Stage $_") for (0..($nrStgMax-1));
		my @aVrblStgCfgd	= ();
		my @aVrblEomMat 	= ();
		my @astEomTabCfgd = ();
		
		for my $idxEom (0..($nrEomMax-1)) {
			my @a = ();
			foreach (0..($nrStgMax-1)) {
				push( @a,	sprintf("n/a [%.2i;%.2i]", $idxEom, $_));
			}
			push( @aVrblEomMat, [@a]);
		}
		
		COENG_EOM: foreach my $i (@{$hConf{COENG}->{COENG_EOMS}->{COENG_EOM}})	{
			my $idxEom = GetTagContent( $i->{'COENG_EOM_IDX'});
			next COENG_EOM if !(0 <= $idxEom && $idxEom < $nrEomMax); 
			$aVrblEom[$idxEom] = GetTagContent( $i->{'COENG_EOM_NAME'});
			push(@aVrblEomCfgd, $aVrblEom[$idxEom]);
			push(@aIdxEomCfgd, 	$idxEom);
			$nrEomCfgd++;
			
			COENG_EOM_STG: foreach my $j (@{$i->{COENG_EOM_STGS}->{COENG_EOM_STG}}) {
				my $idxEomStg = GetTagContent( $j->{'COENG_EOM_STG_IDX'});
				next COENG_EOM_STG if !(0 <= $idxEomStg && $idxEomStg < $nrStgMax);
				$nrStgCfgd = ($idxEomStg) if ($nrStgCfgd < $idxEomStg); #nrStgCfgd hat hier die Bedeutung groesste Stufe gemerkt. Erst spaeter + 1
				$aVrblEomMat[$idxEom][$idxEomStg] = GetTagContent( $j->{'COENG_EOM_STG_NAME'});
				push( @astEomTabCfgd, $idxEom * 256 + $idxEomStg);
			}	
		}
		$nrStgCfgd = ($nrStgCfgd +1);
	
		push( @aVrblStgCfgd, "Stage $_") for (0..($nrStgCfgd-1));
		
		##################################################################################
		# Generate MSR elements for the Operating Modes
		$hEOMConf->PushMSRDataDictSpec({
			'MSR-TYPE'      	=>  'SW-COMPU-METHOD',
			'CATEGORY'      	=>  'TAB_VERB',
			'SHORT-NAME'    	=>  'CoEOM_idxOperModTot_VERB',
			'FCT-REF'       	=>  'CoEOM_Conf',
			'DISPLAY-FORMAT'	=>  '%s',
			'UNIT-REF'      	=>  '_055',
			'COMPU-SCALE-LIMIT'	=>	[ (0 .. ($nrEomMax-1)) ],
			'COMPU-SCALE-VT'   	=>  [ @aVrblEom ]     });

		$hEOMConf->PushMSRDataDictSpec({	
			'MSR-TYPE'      	=>  'SW-SYSTEMCONST',
			'SHORT-NAME'    	=>  'COEOM_NROPERMODTOT',
			'CATEGORY'      	=>  'STABLE',
			'FCT-REF'       	=>  'CoEOM_Conf',
			'VALUE'         	=>  $nrEomMax,
			'BASE-TYPE'     	=>  'uint16',
			'CALIBRATION'   	=>  'NOT-IN-MEMORY',
			'METHOD-REF'    	=>  'OneToOne'          });

		$hEOMConf->PushMSRDataDictSpec({
			'MSR-TYPE'      	=>  'SW-COMPU-METHOD',
			'CATEGORY'      	=>  'TAB_VERB',
			'SHORT-NAME'    	=>  'CoEOM_idxOperModCfgd_VERB',
			'FCT-REF'       	=>  'CoEOM_Conf',
			'DISPLAY-FORMAT'	=>  '%s',
			'UNIT-REF'      	=>  '_055',
			'COMPU-SCALE-LIMIT'	=>	[ @aIdxEomCfgd ],
			'COMPU-SCALE-VT'   	=>  [ @aVrblEomCfgd ]     });
		
		$hEOMConf->PushMSRDataDictSpec({	
			'MSR-TYPE'      	=>  'SW-SYSTEMCONST',
			'SHORT-NAME'    	=>  'COEOM_NROPERMODCFGD',
			'CATEGORY'      	=>  'STABLE',
			'FCT-REF'       	=>  'CoEOM_Conf',
			'VALUE'         	=>  $nrEomCfgd,
			'BASE-TYPE'     	=>  'uint16',
			'CALIBRATION'   	=>  'NOT-IN-MEMORY',
			'METHOD-REF'    	=>  'OneToOne'          });

		$hEOMConf->PushMSRDataDictSpec({
			'MSR-TYPE'		=>  'SW-VARIABLE',
			'SHORT-NAME'    =>  'CoEOM_idxOperModCfgd_AX_result',
			'CATEGORY'      =>  'VALUE',
			'FCT-REF'       =>  'CoEOM_Conf',
			'ADDR-REF'		=>	'intRam', 		   			                                        
			'BASE-TYPE'		=>	'sint32',
			'CALIBRATION'   =>  'NOT-ACCESSIBLE',
			'CODE-SYNTAX'	=>	'Msg_s32', 
			'METHOD-REF'	=>	'OneToOne',
			'RECORD'		=>	'Msg_s32',
			'IMPL-POLICY'	=>	'MESSAGE',
			'ACCESS-IMPL'	=>	'OPTIMIZED'	});

		##################################################################################								
		# Generate MSR elements for the Operating Mode Stages	
		$hEOMConf->PushMSRDataDictSpec({
			'MSR-TYPE'      	=>  'SW-COMPU-METHOD',
			'CATEGORY'      	=>  'TAB_VERB',
			'SHORT-NAME'    	=>  'CoEOM_idxOperModStgTot_VERB',
			'FCT-REF'       	=>  'CoEOM_Conf',
			'DISPLAY-FORMAT'	=>  '%s',
			'UNIT-REF'      	=>  '_055',
			'COMPU-SCALE-LIMIT'	=>	[ (0 .. ($nrStgMax-1)) ],
			'COMPU-SCALE-VT'   	=>  [ @aVrblStg ]     });	

		$hEOMConf->PushMSRDataDictSpec({	
			'MSR-TYPE'      	=>  'SW-SYSTEMCONST',
			'SHORT-NAME'    	=>  'COEOM_NROPERMODSTGTOT',
			'CATEGORY'      	=>  'STABLE',
			'FCT-REF'       	=>  'CoEOM_Conf',
			'VALUE'         	=>  $nrStgMax,
			'BASE-TYPE'     	=>  'uint16',
			'CALIBRATION'   	=>  'NOT-IN-MEMORY',
			'METHOD-REF'    	=>  'OneToOne'          });		
			
		$hEOMConf->PushMSRDataDictSpec({
			'MSR-TYPE'      	=>  'SW-COMPU-METHOD',
			'CATEGORY'      	=>  'TAB_VERB',
			'SHORT-NAME'    	=>  'CoEOM_idxOperModStgCfgd_VERB',
			'FCT-REF'       	=>  'CoEOM_Conf',
			'DISPLAY-FORMAT'	=>  '%s',
			'UNIT-REF'      	=>  '_055',
			'COMPU-SCALE-LIMIT'	=>	[ (0 .. ($nrStgCfgd-1)) ],
			'COMPU-SCALE-VT'   	=>  [ @aVrblStgCfgd ]     });
			
		$hEOMConf->PushMSRDataDictSpec({	
			'MSR-TYPE'      	=>  'SW-SYSTEMCONST',
			'SHORT-NAME'    	=>  'COEOM_NROPERMODSTGCFGD',
			'CATEGORY'      	=>  'STABLE',
			'FCT-REF'       	=>  'CoEOM_Conf',
			'VALUE'         	=>  $nrStgCfgd,
			'BASE-TYPE'     	=>  'uint16',
			'CALIBRATION'   	=>  'NOT-IN-MEMORY',
			'METHOD-REF'    	=>  'OneToOne'          });	
			
		$hEOMConf->PushMSRDataDictSpec({
			'MSR-TYPE'		=>  'SW-VARIABLE',
			'SHORT-NAME'    =>  'CoEOM_idxOperModStgCfgd_AX_result',
			'CATEGORY'      =>  'VALUE',
			'FCT-REF'       =>  'CoEOM_Conf',
			'ADDR-REF'		=>	'intRam', 		   			                                        
			'BASE-TYPE'		=>	'sint32',
			'CALIBRATION'   =>  'NOT-ACCESSIBLE',
			'CODE-SYNTAX'	=>	'Msg_s32', 
			'METHOD-REF'	=>	'OneToOne',
			'RECORD'		=>	'Msg_s32',
			'IMPL-POLICY'	=>	'MESSAGE',
			'ACCESS-IMPL'	=>	'OPTIMIZED'	});

		# foreach (0..($nrStgMax-1)) {
			# $hEOMConf->PushMSRDataDictSpec({	
				# 'MSR-TYPE'      	=>  'SW-SYSTEMCONST',
				# 'SHORT-NAME'    	=>  'COEOM_IDXOPERMODSTG_'. $_ ,
				# 'CATEGORY'      	=>  'STABLE',
				# 'FCT-REF'       	=>  'CoEOM_Conf',
				# 'VALUE'         	=>  $_,
				# 'BASE-TYPE'     	=>  'uint16',
				# 'CALIBRATION'   	=>  'NOT-IN-MEMORY',
				# 'METHOD-REF'    	=>  'OneToOne'          });

			# $hEOMConf->PushMSRDataDictSpec({	
				# 'MSR-TYPE'      	=>  'SW-SYSTEMCONST',
				# 'SHORT-NAME'    	=>  'COEOM_MSKOPERMODSTG_'. $_ ,
				# 'CATEGORY'      	=>  'STABLE',
				# 'FCT-REF'       	=>  'CoEOM_Conf',
				# 'VALUE'         	=>  sprintf("0x%.8X", 2** $_),
				# 'BASE-TYPE'     	=>  'uint16',
				# 'CALIBRATION'   	=>  'NOT-IN-MEMORY',
				# 'METHOD-REF'    	=>  'OneToOne'          });
		# }	
		
		##################################################################################		
		# Generate MSR elements for the Operating Mode Matrix	
		my @vt = (); my @limit = ();
		foreach my $i (0..($nrEomMax-1)) {
			foreach my $j (0 .. ($nrStgMax-1)) {
				push(@vt, $aVrblEomMat[$i][$j]);
				push(@limit, $i * 256 + $j);
				if ($i == 0 && $j == ($nrStgMax-1) ) {
					# Add neutral value
					push(@vt, 'No_Demand');
					push(@limit, 255);
				}
			}
		}


		$hEOMConf->PushMSRDataDictSpec({
			'MSR-TYPE'      	=>  'SW-COMPU-METHOD',
			'CATEGORY'      	=>  'TAB_VERB',
			'SHORT-NAME'    	=>  'CoEOM_stEomStgTot_VERB',
			'FCT-REF'       	=>  'CoEOM_Conf',
			'DISPLAY-FORMAT'	=>  '%s',
			'UNIT-REF'      	=>  '_055',
			'COMPU-SCALE-LIMIT'	=>	[ @limit ],
			'COMPU-SCALE-VT'   	=>  [ @vt ]     });	
			
		$hEOMConf->PushMSRDataDictSpec({	
			'MSR-TYPE'      	=>  'SW-SYSTEMCONST',
			'SHORT-NAME'    	=>  'COEOM_NOEOMDMD',
			'CATEGORY'      	=>  'STABLE',
			'FCT-REF'       	=>  'CoEOM_Conf',
			'VALUE'         	=>  255,
			'BASE-TYPE'     	=>  'uint16',
			'CALIBRATION'   	=>  'NOT-IN-MEMORY',
			'METHOD-REF'    	=>  'OneToOne'          });

		my @aVal = ();
		foreach my $j (0 .. ($nrStgCfgd-1)) {
			push( @aVal, [ map($_ * 256 + $j, @aIdxEomCfgd) ]);
		}
		
		$hEOMConf->PushMSRDataDictSpec({
			'MSR-TYPE'		=>  'SW-CALPRM',
			'SHORT-NAME'    =>  'CoEOM_EomMtrx_M',
			'CATEGORY'      =>  'MAP_INDIVIDUAL',
			'FCT-REF'       =>  'CoEOM_Conf',
			'ADDR-REF'		=>	'dir', 		   			                                        
			'BASE-TYPE'		=>	'sint16',
			'CALIBRATION'   =>  'READ-ONLY',
			'CODE-SYNTAX'	=>	'Map_Xu8Yu8Ws16',
			'METHOD-REF'	=>	'CoEOM_stEomStgTot_VERB',        
			'RECORD'		=>	'Map_Xu8Yu8Ws16',
			'CALPRM-AXIS'	=> [	{	'AXIS-INDEX'	=>	'1',
										'VARIABLE-REF'	=>	'CoEOM_idxEomAct',
										'METHOD-REF'	=>	'CoEOM_idxOperModTot_VERB',
										'AXIS-POINTS' 	=> 	'<SW-SYSTEMCONST-CODED-REF>COEOM_NROPERMODCFGD</SW-SYSTEMCONST-CODED-REF>' },
									{ 	'AXIS-INDEX'	=>	'2',
										'VARIABLE-REF'		=>	'CoEOM_idxEomStgAct',
										'METHOD-REF'	=>	'CoEOM_idxOperModStgTot_VERB',
										'AXIS-POINTS' 	=> 	'<SW-SYSTEMCONST-CODED-REF>COEOM_NROPERMODSTGCFGD</SW-SYSTEMCONST-CODED-REF>' }] });
										
		$hEOMConf->PushMSRSWInst({
			'SHORT-NAME'    =>  'CoEOM_EomMtrx_M',
			'CATEGORY'      =>  'MAP_INDIVIDUAL',
			'FCT-REF'       =>  'CoEOM_Conf',
			'SW-AXIS-CONT'	=> [	{	'SW-AXIS-INDEX'	=>	'1',
										'SW-VALUES-CODED'	=>	[ @aIdxEomCfgd ] 				},
									{ 	'SW-AXIS-INDEX'	=>	'2',
										'SW-VALUES-CODED'	=>	[ (0 .. ($nrStgCfgd-1)) ]	},
									{	'SW-AXIS-INDEX'	=>	'0',
										'SW-VALUES-CODED'	=>	[ @aVal ],
										'AnzX'				=>	$nrEomCfgd,									#Quich & Dirty 
										'AnzY'				=>	$nrStgCfgd					}	] });	#Quich & Dirty
																		
		$hEOMConf->PushMSRDataDictSpec({	
			'MSR-TYPE'      	=>  'SW-SYSTEMCONST',
			'SHORT-NAME'    	=>  'COEOM_NREOMSTGCFGD',
			'CATEGORY'      	=>  'STABLE',
			'FCT-REF'       	=>  'CoEOM_Conf',
			'VALUE'         	=>  $#astEomTabCfgd +1,
			'BASE-TYPE'     	=>  'uint16',
			'CALIBRATION'   	=>  'NOT-IN-MEMORY',
			'METHOD-REF'    	=>  'OneToOne'          });
			
		foreach ('Actv', 'DesReqd') {				
			$hEOMConf->PushMSRDataDictSpec({
				'MSR-TYPE'		=>  'SW-CALPRM',
				'SHORT-NAME'    =>  'CoEOM_stEom'. $_ .'_AX',
				'CATEGORY'      =>  'AXIS_VALUES',
				'FCT-REF'       =>  'CoEOM_Swt',
				'ADDR-REF'		=>	'DataFast', 		   			                                        
				'CALIBRATION'   =>  'READ-WRITE',
				'CODE-SYNTAX'	=>	'Axis_U16',        
				'RECORD'		=>	'RB_Axis_U16',
				'CALPRM-AXIS'	=> [	{	'AXIS-INDEX'	=>	'1',
											'METHOD-REF'	=>	'CoEOM_stEomStgTot_VERB',
											'AXIS-POINTS' 	=> 	$#astEomTabCfgd +1, 
											'BASE-TYPE'		=>	'uint16'	}],
										});
										
			$hEOMConf->PushMSRSWInst({
				'SHORT-NAME'    =>  'CoEOM_stEom'. $_ .'_AX',
				'CATEGORY'      =>  'AXIS_VALUES',
				'FCT-REF'       =>  'CoEOM_Swt',
				'SW-AXIS-CONT'	=> [	{	'SW-AXIS-INDEX'	=>	'0',
											'SW-VALUES-CODED'	=>	[ @astEomTabCfgd ],			}] });

			$hEOMConf->PushMSRDataDictSpec({
				'MSR-TYPE'		=>  'SW-CLASS-INSTANCE',
				'SHORT-NAME'    =>  'CoEOM_stEom'. $_ .'_AX_result',
				'CATEGORY'      =>  'CLASS_INSTANCE',
				'FCT-REF'       =>  'CoEOM_Swt',
				'CLASS-REF'		=>	'SrvX_SearchResultU16',
				'CLASS-IMPL'	=>	'SrvX_SearchResultU16/T',
				'CALIBRATION'   =>  'NOT-ACCESSIBLE'	});
		}	
			
		# Log EOM Configuration
		foreach my $i (0..($nrEomMax-1)) {
			$hEOMConf->PushLog(	sprintf("[%2i]\t:\t%s\n", $i, $aVrblEom[$i]));
			foreach my $j (0 .. ($nrStgMax-1)) {
				$hEOMConf->PushLog(	sprintf("[%.2i;%.2i]\t:\t\t%s\n", $i, $j, $aVrblEomMat[$i][$j]));
			}
		}
 }	
	
	# Create msr_genr instance for CoEng-Set
	my $hSetConf = coeng_conf_msr_genr->new();
	
	if (exists $hConf{COENG}->{COENG_SET}) {
	    # Introduce "Configuration of CoEng Sets" in the report
		$hSetConf->PushLog("Configuration of CoEng Sets\n");
   
		# Get ConfData inputs
		SET: foreach my $set (@{$hConf{COENG}->{COENG_SET}}) {		
			my $hSet = {	'Feature' 	=>	$set->{'Module'},
							'Set'     	=>	GetTagContent( $set->{COENG_SET_NAME}),
							'Category'  =>  GetTagContent( $set->{COENG_ITEMS}->{COENG_ITEMS_CATEGORY}),
							'Model'     =>  GetTagContent( $set->{COENG_ITEMS}->{COENG_ITEMS_MODEL}),
							'BaseType'	=>  GetTagContent( $set->{COENG_ITEMS}->{COENG_ITEMS_BASETYPEREF}),
							'Typedef'   =>  GetTagContent( $set->{COENG_ITEMS}->{COENG_ITEMS_TYPEDEF}),
							'IdxLst'   	=>  GetLstContent( $set->{COENG_ITEMS}->{COENG_ITEM}, 'COENG_ITEM_IDX'),
							'CodeLst'   =>  GetLstContent( $set->{COENG_ITEMS}->{COENG_ITEM}, 'COENG_ITEM_CODE'),
							'DataLst'   =>  GetLstContent( $set->{COENG_ITEMS}->{COENG_ITEM}, 'COENG_ITEM_DATA'),
							'DescLst'   =>  GetLstContent( $set->{COENG_ITEMS}->{COENG_ITEM}, 'COENG_ITEM_DESC'),
							'DataSpec'  =>  GetLstContent( $set->{COENG_ITEMS}->{COENG_ITEM}, 'COENG_ITEM_DATASPEC'),	
							'Size'  	=>  GetLstContent( $set->{COENG_ITEMS}->{COENG_ITEM}, 'COENG_ITEM_SIZE'),			
							'VarRef'	=>	[split( /,/, GetTagContent( $set->{COENG_SET_ACCESSED_VARIABLES}))],
							'VarImp'	=>	[split( /,/, GetTagContent( $set->{COENG_SET_INTERFACE_IMPORTS}))],
							'MemImpl'  	=>	GetTagContent( $set->{COENG_ITEMLIST_MEM_ALLOCATION})};

			###################### PRÜFUNG ###########################################
			$$hSet{'Define'}  	= join( '', split(/%/, $$hSet{'Set'}));
			($$hSet{'MSR-Type'}, $$hSet{'Category'})	= split( /\//, $$hSet{'Category'});
			($$hSet{'Class'}, $$hSet{'Class-Impl'})		= split( /\//, $$hSet{'Model'});
			
			my $nrItems = $#{$$hSet{'CodeLst'}} + 1;
			my $IdxItemCfgd = 0;
			
			for (0..($nrItems-1))	{
					$IdxItemCfgd = 1 if defined($$hSet{'IdxLst'}[$_]);
					$$hSet{'IdxLst'}[$_]	= $_ if not defined($$hSet{'IdxLst'}[$_]);
					$$hSet{'DataLst'}[$_]	= $$hSet{'CodeLst'}[$_] if not defined($$hSet{'DataLst'}[$_]);
					$$hSet{'DescLst'}[$_]	= $$hSet{'CodeLst'}[$_] if not defined($$hSet{'DescLst'}[$_]);
					$$hSet{'DataSpec'}[$_]	= 'ToReference' if not defined($$hSet{'DataSpec'}[$_]);
			}			
					
			# Generate required owned elements
			foreach my $k (0..$#{$$hSet{'DataLst'}}) {
				if ($$hSet{'DataSpec'}[$k] eq 'ToGenerate') {
					# Check if item name corresponds to the set name
	#                conf_process::Exit( "CoEng: Item name $hItems{'CodeLst'} doesn't correspond to the pattern ". join('',@Set))
	#                    unless ($$hSet{'CodeLst'} =~ /\A$Set[0](.*)$Set[2]\Z/);

					if ($$hSet{'MSR-Type'} eq 'SW-SYSTEMCONST'){
						$hSetConf->PushMSRDataDictSpec({	
							'MSR-TYPE'      	=>  'SW-SYSTEMCONST',
							'SHORT-NAME'    	=>  $$hSet{'DataLst'}[$k],
							'CATEGORY'      	=>  'STABLE',
							'FCT-REF'       	=>  $$hSet{'Feature'},
							'VALUE'         	=>  $$hSet{'IdxLst'}[$k],
							'BASE-TYPE'     	=>  'uint16',
							'CALIBRATION'   	=>  'NOT-IN-MEMORY',
							'METHOD-REF'    	=>  'OneToOne'          });
					} else {
					# Check Axis-points
					my @Size = map ( ($_ ne '') ? $_ : undef, split(/x/, defined($$hSet{'Size'}[$k]) ? $$hSet{'Size'}[$k] : 'x'));
					
					# Generate new item
					$hSetConf->PushMSRDataDictSpec({
						'MSR-TYPE'		=>  $$hSet{'MSR-Type'},
						'SHORT-NAME'    =>  $$hSet{'DataLst'}[$k],
						'CATEGORY'      =>  $$hSet{'Category'},
						'CLASS-REF'     =>  $$hSet{'Class'},
						'CLASS-IMPL'	=>	$$hSet{'Model'},
						'FCT-REF'       =>  $$hSet{'Feature'},
						'CALIBRATION'   =>  ($$hSet{'Category'} eq 'CLASS_INSTANCE') ? 'READ-WRITE' : undef,
						'CALPRM-AXIS'	=> [	{	'AXIS-INDEX'	=>	'1', 
													'AXIS-POINTS' 	=> 	defined($Size[0]) ? $Size[0] : undef },
												{ 	'AXIS-INDEX'	=>	'2',
													'AXIS-POINTS' 	=> 	defined($Size[1]) ? $Size[1] : undef }] });
				}
			}
			}

			########## check size of $$hSet{'DescLst'} ############        
			# Generate verbal computation method with set items
			$hSetConf->PushMSRDataDictSpec({
				'MSR-TYPE'      	=>  'SW-COMPU-METHOD',
				'CATEGORY'      	=>  'TAB_VERB',
				'SHORT-NAME'    	=>  $$hSet{'Define'}.'_COMPU_VERB',
				'FCT-REF'       	=>  $$hSet{'Feature'},
				'DISPLAY-FORMAT'	=>  '%s',
				'UNIT-REF'      	=>  '_055',
				'COMPU-SCALE-LIMIT'	=>	[ @{$$hSet{'IdxLst'}} ],
				'COMPU-SCALE-VT'   	=>  [ @{$$hSet{'DescLst'}} ]     });

			# Generate SW-service for MCOP		
			$hSetConf->PushMSRDataDictSpec({	
				'MSR-TYPE'      	=>  'SW-SERVICE',
				'CATEGORY'      	=>  'STANDARD',
				'SHORT-NAME'    	=>  $$hSet{'Define'} .'_GetItem',
				'FCT-REF'       	=>  $$hSet{'Feature'},
				'BASE-TYPE-REF'		=>	$$hSet{'BaseType'},
				'VARIABLE-REF'		=>	[ @{$$hSet{'VarRef'}} ]}) if ($IdxItemCfgd == 0);

			# Create System constant contains the number of items
			$hSetConf->PushMSRDataDictSpec({	
				'MSR-TYPE'      	=>  'SW-SYSTEMCONST',
				'SHORT-NAME'    	=>  uc($$hSet{'Define'}). "_NRITEM",
				'CATEGORY'      	=>  'STABLE',
				'FCT-REF'       	=>  $$hSet{'Feature'},
				'VALUE'         	=>  ($#{$$hSet{'CodeLst'}} + 1),
				'BASE-TYPE'     	=>  'uint16',
				'CALIBRATION'   	=>  'NOT-IN-MEMORY',
				'METHOD-REF'    	=>  'OneToOne'          });

			# Create documentation chapters with the items list
			$hSetConf->PushMSRChpt({
				'SHORT-NAME'    	=>  uc($$hSet{'Define'}),
				'FCT-REF'       	=>  $$hSet{'Feature'},
				'LIST-ITEMS'		=> [ @{$$hSet{'CodeLst'}} ]   });								
			$hSetConf->PushMSRChpt({
				'SHORT-NAME'    	=>  uc($$hSet{'Define'} .'_DATA'),
				'FCT-REF'       	=>  $$hSet{'Feature'},
				'LIST-ITEMS'		=> [ @{$$hSet{'DataLst'}} ]   });
				$hSetConf->PushMSRChpt({
				'SHORT-NAME'    	=>  uc($$hSet{'Define'} .'_DESC'),
				'FCT-REF'       	=>  $$hSet{'Feature'},
				'LIST-ITEMS'		=> [ @{$$hSet{'DescLst'}} ]   });
										
			# Import required variables
			$hSetConf->PushMSRCompSpecImportRef({
				'MSR-TYPE'			=>  $$hSet{'MSR-Type'},
				'SHORT-NAME'    	=>  $_,
				'FCT-REF'       	=>  $$hSet{'Feature'}		}) foreach (@{$$hSet{'VarImp'}});
		
			# Add Define used for calling fonction CoEng_GetItem  
			my $getItemMacro = (defined($$hSet{'MemImpl'}) and ($$hSet{'MemImpl'} eq 'FLASH')) 	? ("(_Idx_) ". BuildGetItemMacroFlash(@{$$hSet{'CodeLst'}}))
																								: ("(...) ($$hSet{'BaseType'})CoEng_GetItem(" .uc($$hSet{'Define'}). ", __VA_ARGS__)"); 		
			$hSetConf->PushHDefine("\n\n/* Set $$hSet{'Set'} */\n");
			$hSetConf->PushHDefine("#define " .uc($$hSet{'Define'}). "_TYPEOF  ".$$hSet{'BaseType'}."\n") if defined($$hSet{'BaseType'});
			$hSetConf->PushHDefine("#define " .uc($$hSet{'Define'}). "_ITEMNB   ". ($#{$$hSet{'CodeLst'}} + 1) ."\n");
			$hSetConf->PushHDefine("#define " .uc($$hSet{'Define'}). "_ITEMLST  ". join(',', @{$$hSet{'CodeLst'}}). "\n");
			$hSetConf->PushHDefine("#define " .$$hSet{'Define'}    . "$getItemMacro\n") if ($IdxItemCfgd == 0);
			$hSetConf->PushHDefine("#define " .$$hSet{'Define'}	. "_GetItem$getItemMacro\n") if ($IdxItemCfgd == 0);
			
			# Add input in the report    
			my $format     = "| %-22s %-36s %-15s %-12s |\n";
			my $line       = "+" . "-" x (length(sprintf($format, '', '', '', ''))-3) . "+\n";
			$hSetConf->PushLog($line);
			$hSetConf->PushLog(sprintf($format, 'Set:', $$hSet{'Set'}, '',''));
			$hSetConf->PushLog($line);
			$hSetConf->PushLog(sprintf($format, 'Computation method:',  $$hSet{'Define'}.'_COMPU_VERB', '',''));
			$hSetConf->PushLog($line);
			$hSetConf->PushLog(sprintf($format, (!$_) ? 'Items:' : '', $$hSet{'CodeLst'}[$_], "[$$hSet{'DataSpec'}[$_]]", '')) for (0..$#{$$hSet{'CodeLst'}});
			$hSetConf->PushLog($line."\n\n");		
		}
	}
	
    conf_process::Log("      ... done\n");  

    # Write configuration
    ################################################################################################
    # Define file names and contents
		
    open( DOCOUT, ">$gen_fs_target" .$gen_files{"fs"}[0]);
	binmode( DOCOUT, ':encoding(iso-8859-1)' );
	print DOCOUT $hSetConf->GenFSFile( conf_process::GetFileContent( WhoAmI(), $self_store_dir. "/" .$tpl_files{'fsxml'}[0]));
	close(DOCOUT);
	
	## Register dynamic file
	if(exists &conf_process::RegisterDynamicArtifact) {
		conf_process::RegisterDynamicArtifact( 'GEN_FS_TARGET', $gen_files{"fs"}[0], 'FS', "CoEng_Conf", 'SPEC', WhoAmI());
	}

    @arrayGenerateFiles =
    (
        {
            FILE    => $gen_headers_target . $gen_files{"headers"}[0],
            CONTENT => $hSetConf->GenHConfFile( conf_process::GetFileContent( WhoAmI(), $self_store_dir. "/" .$tpl_files{'conf'}[0])),
        },
        {
            FILE    => $gen_pavastvariant_target . $gen_files{"pavastvariant"}[0],
            CONTENT => $hSetConf->GenPaVaStFile( conf_process::GetFileContent( WhoAmI(), $self_store_dir. "/" .$tpl_files{'msrxml'}[0])),
		},
		{
            FILE    => $gen_pavastvariant_target . $gen_files{"pavastvariant"}[1],
			CONTENT => $hEOMConf->GenPaVaStFile( conf_process::GetFileContent( WhoAmI(), $self_store_dir. "/" .$tpl_files{'msrxml'}[0])),
        },
        {
            FILE    => $gen_report_target . $gen_files{"report"}[0],
            CONTENT => $hSetConf->GetLog(),
		},
		{
            FILE    => $gen_report_target . $gen_files{"report"}[1],
            CONTENT => $hEOMConf->GetLog(),
			# CONTENT => Dumper($hEOMConf),
		},
	);  
}


####################################################################################################
#
# SetGlobals
#
# Export global data here.
####################################################################################################
sub SetGlobals
{
}

####################################################################################################
# Generate
#
# Generate all files here.
####################################################################################################
sub Generate
{
    my $name;
    local $/;

    conf_process::Log("# begin generate phase for ". WhoAmI() ."\n");

    conf_process::Log("# begin writing configuration files  ");

    # Loop through all files which have to be generated
    foreach $name (@arrayGenerateFiles)
    {
        conf_process::GenerateFile($name->{FILE}, $name->{CONTENT});
    }

    conf_process::Log("... done. \n");
}


####################################################################################################
# anonymous function
####################################################################################################
{
  1;
}



sub GetLstContent {
	my @t; push( @t, GetTagContent( $_->{$_[1]})) foreach (@{$_[0]});
	return ([@t]);  	
}

sub GetTagContent {  
    return ((exists $_[0]->{content}) ? $_[0]->{content} : undef);
}

sub BuildGetItemMacroFlash {
    my $num = @_;
    my $item = pop;
    if (--$num > 0) {
        return "(_Idx_ == $num ? $item : " . BuildGetItemMacroFlash(@_) . ")";
    }
    else {
        return $item;
    }
}
