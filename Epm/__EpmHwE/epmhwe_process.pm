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
#

package epmhwe_process;
require Exporter;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# Global variables of this package
####################################################################################################
my  $dataBase_ph;
my  $srvDir =   "";
my  @lstPbVar = ();
#List of all common (like Srv and database)perl modules to be loaded
my  @lstModCommon = qw(
                      epmdb
                      epmsrv
                      epmsrv_gtmhandler
                      epmsrv_modules
                      epmsrv_msr_gen
                      epmsrv_msr_gen_template
                    );

#List of HWE modules to be loaded
my  @lstModules = qw(
                      epmhwe_default
                    );

#List of all Epm Hwe sub modules to be loaded, this is an additional list of modules which is also
#loaded in Register phase, but also used in Generate phase to parse the according ConfData
my  @lstSubModules = qw(epmhwe_crs epmhwe_cas);

#Anonymous array containing the paths to the various file types like csource, header, etc...
my $target_path_arr = [];

####################################################################################################
# hmn2fe: Optimize the file list and path list storage
####################################################################################################
#Store indices of every file type in corresponding array given by conf_process
my  %idxPathFileArray =
(
  #Each file type refers to an index within target_path_arr
  paths =>
  {
    csources  => 0,
    headers   => 1,
    asmsources=> 2,
    docu      => 3,
    pavast    => 4,
    report    => 6,
    dumps     => 7,
    pacoin    => 8,
    hexfiles  => 9,
    exports   => 10,
    msg       => 11,
  },
  #Each file type refers to an index within the file list used in sub Register
  fileLists =>
  {
    csources    => 0,
    headers     => 1,
    asmsources  => 2,
    pavast      => 3,
    pacoin      => 4,
    hexfiles    => 5,
    exports     => 6,
    msg         => 7,
  },
);



my $self_store_dir;       # storage location of the the perl module itself.

#
# List of Files to generate
#
my %gen_files = (
                   "csources" =>  [
                                  	"epmhwe_pbvar_auto_conf.c",
                                  ],
                    "headers" =>  [
                    				"epmhwe_pbvar_auto_pub.h",
                                  ],
                    "pavast"  =>  [
                                    "epmhwe_pbvar_auto_pavast.xml",
                                  ],
                );




#---------------------------------------------------------------------------------------------------
# WhoAmI
#
#
#---------------------------------------------------------------------------------------------------
sub WhoAmI
{
    return "Epm_Hwe";
}

#---------------------------------------------------------------------------------------------------
# Register
#
# Get the target paths of the different file types which can be created in this module;
# Append the files which will be created in this file in the corresponding filelists;
# List all push intentions here.
#---------------------------------------------------------------------------------------------------
sub Register
{
    $target_path_arr = $_[1];
    my $genfilelists    = $_[3];
    my $flist_arr       = $_[4];

    my @additional_files = ();
    my $file    ;

    conf_process::Log("# start " . WhoAmI() . " configuration script!\n");

    $self_store_dir  = $_[2];


    if ($genfilelists)
    {

      foreach my $fileType (keys(%gen_files))
      {
        @additional_files = @{$gen_files{$fileType}};
        foreach $file (@additional_files)
        {
            $file = $$target_path_arr[$idxPathFileArray{paths}{$fileType}] . $file;
        }
        push @{$$flist_arr[$idxPathFileArray{fileLists}{$fileType}]}, @additional_files;
      }
    }
    #
    # Push intentions must be specified here
    #
    conf_process::PushIntention(WhoAmI(), "EPM");
    conf_process::PushIntention(WhoAmI(), "rba_Gtm");
    conf_process::PushIntention(WhoAmI(), "rba_Dma");
}




#---------------------------------------------------------------------------------------------------
# SetGlobals
#
# Export global data here.
#
#---------------------------------------------------------------------------------------------------
sub SetGlobals
{
}




#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------
sub Forward
{
  	conf_process::Log("# begin forward phase for " . WhoAmI() . "\n");
    my $path_Reports_s  = "../../_log/";
		my  $glob = conf_process::Pop("GLOBDATA");
    $srvDir = $glob->{EPM}{EPMSTORAGE}{content};

    ################################################################################################
    # Load all perl modules
    ################################################################################################
    foreach my $mod (@lstModCommon)
    {
      require $srvDir  . $mod . ".pm";
    }
    foreach my $mod (@lstModules)
    {
      require $self_store_dir . $mod . ".pm";
    }

    ################################################################################################
    # Create the main database, this can be done only here as loading the perl modules in
    # advance is required.
    ################################################################################################
    $dataBase_ph = epmdb->New();
    $dataBase_ph->SetStoragePath(WhoAmI(), $self_store_dir);


    #Create a new error handler
    my  $errHndlr = $dataBase_ph->GetErrHdlr();

    ################################################################################################
    # Load all sub modules
    ################################################################################################
    foreach my $mod (@lstSubModules)
    {
      require $self_store_dir . $mod . ".pm";
      #Create a new sub module object and store it in the database
      $dataBase_ph->StoreSubModule($mod, $mod->New(
                                            ptdatabase  =>  $dataBase_ph,
                                            whoami      =>  WhoAmI(),
                                            selfstoredir=>  $self_store_dir,
                                            errhdlr     =>  $errHndlr,
                                         ));

    }

    #my  $confRule = $self_store_dir . "epmhwe_confrules.xml";
    #Store the parsed and converted confrule for this package, this will be used by the base check
    #module later
    #$dataBase_ph->StoreRule(WhoAmI(), epmsrv_confruleconv->Convert($confRule));

    my $epmsrv_codegen = epmsrv_codegen->New();
    $epmsrv_codegen->SetCodeGenProperties(linewidth => 100, indent => 4);
    $dataBase_ph->StoreCodeGen($epmsrv_codegen);


  #Fetch ConfData content
  my  $confEpmHwe = {
                      Epm_Hwe => conf_process::Pop(WhoAmI()),
                    };
  if(!defined($confEpmHwe->{Epm_Hwe}))
  {
		$dataBase_ph->GetErrHdlr()->AddError(
						   	{
							   	"ABORTIMM"	=>	1,
							   	"SHORTNAME"	=>	"Epm_Hwe",
							   	"FILEREF"	=>	$confEpmHwe->{FileRef},
							   	"MESSAGE"	=>	"Missing Epm hardware configuration!\n".
							   					"Please correct your configuration and add a hardware configuration for Epm, else Epm won't be functional.\n",
						   		"VALUE"		=>	"",
  							}
						   );

  }
  if(!defined($confEpmHwe->{Epm_Hwe}{Epm_Config}))
  {
		$dataBase_ph->GetErrHdlr()->AddError(
						   	{
							   	"ABORTIMM"	=>	1,
							   	"SHORTNAME"	=>	"Epm_Config",
							   	"FILEREF"	=>	$confEpmHwe->{FileRef},
							   	"MESSAGE"	=>	"Missing Epm hardware configuration or missing pbs variant!\n".
							   					"Please correct your configuration and add a hardware configuration for Epm, else Epm won't be functional.\n",
						   		"VALUE"		=>	"",
  							}
						   );

  }


  #Now, call the ParseConfData method for each sub module
  foreach my $pbVar (@{$confEpmHwe->{Epm_Hwe}{Epm_Config}})
  {
  	if(epmsrv::CheckPBVarId($pbVar->{Epm_Config__KEY}{content}) == 0)
  	{
		$dataBase_ph->GetErrHdlr()->AddError(
						   	{
							   	"ABORTIMM"	=>	1,
							   	"SHORTNAME"	=>	"Epm_Config__KEY",
							   	"FILEREF"	=>	$pbVar->{FileRef},
							   	"MESSAGE"	=>	"Invalid postbuild variant identifier.\n" .
												"Given value does not follow the rule that prefix of ID must be " . epmsrv_modules::Gtm_Prefix(),
						   		"VALUE"		=>	$pbVar->{Epm_Config__KEY}{content},
  							}
						   );
  	}
    push  @lstPbVar, $pbVar->{Epm_Config__KEY}{content};
    foreach my $mod (@lstSubModules)
    {
      #Fetch module from database
      my  $modul  = $dataBase_ph->GetSubModule($mod);

      #ConfData is only available by now, so add it
      $modul->AddConfData($pbVar->{uc($mod)}, $pbVar->{Epm_Config__KEY}{content});

      #Call the validate method
      my  $result = $modul->ParseConfData($pbVar->{Epm_Config__KEY}{content});
      conf_process::Log("Result " . $mod . ": " . $result);

      #Push the GTM related data from submodules
      $modul->Push2Module($pbVar->{Epm_Config__KEY}{content});
    }
  }


  #Try fetching OS data and store all Epm relevant ISR containers in the database for later reporting
  my $osData = conf_process::Pop("Os");
  my @lstExpOsIsr = epmhwe_default::GetOsIsrList();
  my $filtExpOsrIsr = join("|", @lstExpOsIsr);

  if(defined($osData->{OsIsr}) and scalar(@{$osData->{OsIsr}}) > 0 )
  {
	  foreach my $osIsrConf (@{$osData->{OsIsr}})
	  {
	    my $osIsr = epm_os_container->New($osIsrConf, "OsIsr");
	    my $name = $osIsr->GetID();
	    if($name =~ /$filtExpOsrIsr/)
	    {
	      #Os ISR container is one of the expected, so store it in the database
	      $dataBase_ph->StoreOsIsrContainer($osIsr);
	    }
	  }
  }
}
#---------------------------------------------------------------------------------------------------
# Generate
#
# Generate all files here.
#---------------------------------------------------------------------------------------------------
sub Generate
{
  conf_process::Log("# begin generate phase for " . WhoAmI() . "\n");
  #Create the list which stores all files that shall be generated
  my  @lstGenFiles  = ();
  #Load the template for the PbVar public header
  my  $auto_pub_h   = conf_process::GetFileContent(WhoAmI(), $self_store_dir. $gen_files{headers}[0] . "t");
  my  $auto_c   	= conf_process::GetFileContent(WhoAmI(), $self_store_dir. $gen_files{csources}[0] . "t");

  #Create a report object
  my  $reportDebug = epmsrv_reportgen->New(
                                              module  =>  WhoAmI() . " Debug",
                                              date    =>  epmsrv::GetDate(3),
                                           );


  #Create a PaVaSt file containing all the pbs dataset relevant info
  my  $msr  = epmsrv_msr_gen->New(
                                      sw_feature_long_name            =>  "MEDC17",
                                      sw_feature_category             =>  "FCT",
                                      sw_feature_interface_short_name =>  "EpmHwe_PbVar",
                                      conf_msr_gen_interface_version  => 1,
                                    );



  ##################################################################################################
  # List of all system constant to be generated.
  # Each entry is one system constant, defining all necessary parameters for creation. If new
  # system constants need to be added or changes are required - change here.
  ##################################################################################################
  my  @sysConst2Generate =
  (
    # Consider to possibly create "EPM_NRPBVRNT", value will be size of @lstPbVar
  );

  #Let MSRGen add all system constants into the PaVaSt file
  $msr->SysConstQuickGen(\@sysConst2Generate);
  push @lstGenFiles,
  {
    name    =>  $gen_files{pavast}[0],
    type    =>  "pavast",
    content =>  $msr->GetPaVaSt (),
  };

   my  $chapMain =
  {
    type    =>  "CHAPTER",
    title   =>  "EpmHwe (Engine position management hardware ecapsulation)",
    id      =>  "epm_hwe",
    content =>  [],
  };

  #Chapter for reporting the Os ISR configuration for an easier crosscheck whether configuration of Epm and Os matches
  my  $chapOsIsr =
  {
    type    =>  "CHAPTER",
    title   =>  "Os ISR configuration",
    id      =>  "epm_hwe_osisr",
    content =>  [
                ],
  };

 #Counter to count the number of PBS variant loops.
  my $cntr = 0;
  my $idx = 0;
  my $numPbVar = scalar(@lstPbVar);

 foreach my $pbVar (@lstPbVar)
 {
 	++$idx;
 	epmsrv::Replace(\$auto_pub_h, "_PLACEHOLDER_FOR_PBSVARID_", $pbVar . "_E,", ($idx < $numPbVar));
 	epmsrv::Replace(\$auto_pub_h, "_PLACEHOLDER_FOR_PBSVARIDEXTDECL_", "extern EpmHwe_ConfigType const " . $pbVar . ";", ($idx < $numPbVar));
 	epmsrv::Replace(\$auto_c, "_PLACEHOLDER_FOR_PBSVARIDVAR_", "EpmHwe_ConfigType const " . $pbVar . " = " . $pbVar . "_E;", ($idx < $numPbVar));

 	  my  $subchapMain =
	  {
	    type    =>  "CHAPTER",
	    title   =>  "EpmHwe (Engine position management hardware ecapsulation) configuration for Post Build Selectable Variant ".$pbVar,
	    id      =>  "epm_hwe",
	    content =>  [],
	  };

 	   $cntr++ ; #count the PBS Variant loops
 	 #Now, call the ParseConfData method for each sub module

     foreach my $mod (@lstSubModules)
     {



     #Fetch module from database
     my  $modul  = $dataBase_ph->GetSubModule($mod);

     if($cntr == 1)
       {
    	  #This is run once for CrS and once for CaS. The loops for PBS variants are present inside the sub-scripts
		  #hence PBS dependent Loop in the main script does not appl to "generate" part of code.
		  #Call the generate module, push each module chapter into the resulting report
          push @lstGenFiles, $modul->Generate();

       }
     #Fetch and store the report
     push @{$subchapMain->{content}}, $modul->Report($pbVar,($cntr > (scalar(@lstPbVar))));
     #Add the debug report separately as it'll be generated in a separate document
     $reportDebug->AddChapter($modul->ReportDebug());
     }

      push @{$chapMain->{content}}, $subchapMain;

  }
   $cntr++ ;
   foreach my $mod (@lstSubModules)
    {
    	 #Fetch module from database
         my  $modul  = $dataBase_ph->GetSubModule($mod);

    	push @{$chapMain->{content}}, $modul->Report('',($cntr > (scalar(@lstPbVar))));
    }

  conf_process::Log("Report of " . WhoAmI() . ":\n" . Dumper($chapMain));
  my @lstOSContainer = $dataBase_ph->GetListOsIsrContainer();
  if(scalar(@lstOSContainer) > 0)
  {
    push @{$chapOsIsr->{content}},
    {
      type    =>  "PARA",
      id      =>  "epm_hwe_osisr_desc",
      content =>  "The following tables list all Os ISR containers related to Epm.\nThis shall help to quickly check " .
                  "whether the Epm HW configuration and the Os ISR configuration do match."
    };

	  foreach my $osIsrId (@lstOSContainer)
	  {
	    my $osIsr = $dataBase_ph->GetOsIsrContainer($osIsrId);
	    push @{$chapOsIsr->{content}},
	    {
	      type      =>  "TABLE",
	      colwidths =>  [30,70],
	      title     =>  "Os ISR container " . $osIsr->GetID(),
	      border    =>  0,
	      separator =>  "",
	      content   =>  [
	                      ["Container ID", $osIsr->GetID()],
	                      ["  Interrupt source", $osIsr->IntAdr()],
	                      ["  Priority", $osIsr->Prio()],
	                      ["  Category", $osIsr->Cat()],
	                      ["  Configured in file", $osIsr->File()],
	                      ["  By module", $osIsr->Module()],
	                    ],
	    };
	  }
  }
  else
  {
    #There seems to be no Os ISR configuration or I wasn't able to access it. Report
    push @{$chapOsIsr->{content}},
    {
        type    =>  "PARA",
        content =>  "Unable to access Os ISR configuration. Either there is none present or something failed when trying to fetch the data.\n" .
                    "Reporting the ISR configuration is therefore not possible.",
    }

  }
  push @{$chapMain->{content}}, $chapOsIsr;
  $dataBase_ph->StoreReport(lc(WhoAmI()), $chapMain);

  push @lstGenFiles,
  {
    name    =>  "epmhwe_debug.txt",
    type    =>  "report",
    content =>  $reportDebug->GetReport(),
  };

  push @lstGenFiles,
  {
    name    =>  $gen_files{headers}[0],
    type    =>  "headers",
    content =>  $auto_pub_h,
  };
  push @lstGenFiles,
  {
    name    =>  $gen_files{csources}[0],
    type    =>  "csources",
    content =>  $auto_c,
  };


  #Loop all files to be generated and generate the file on harddisc
  foreach my $file (@lstGenFiles)
  {
    my  $path = $$target_path_arr[$idxPathFileArray{paths}{$file->{type}}];
    conf_process::Log("Creating file: " . $path . $file->{name});
    conf_process::GenerateFile($path . $file->{name}, $file->{content});
  }

}


####################################################################################################
# Package epm_os_container - used for extracting OS configuration data.
# ToDo: Temporarily installed within this file but will be moved to another module later
####################################################################################################
package epm_os_container;
use strict;
use warnings;
use Data::Dumper;
sub New
{
    my  ($class, $data, $type)  =   @_;
    $class = ref($class) || $class;

    bless $data, $class;
    $data->{type} = $type;
    return $data;
}

sub GetID{return $_[0]->{OsIsr__KEY}{content};}
sub IntAdr{return $_[0]->{OsIsrAddress}{content};}
sub Prio{return $_[0]->{OsIsrPriority}{content};}
sub Cat{return  $_[0]->{OsIsrCategory}{content};}
sub File
{
  if(defined($_[0]->{FileRef}) and $_[0]->{FileRef} ne "")
  {
    return $_[0]->{FileRef};
  }
  else
  {
      return "<unknown configuration file>",
  }
}
sub Module
{
  if(defined($_[0]->{Module}) and $_[0]->{Module} ne "")
  {
    return $_[0]->{Module};
  }
  else
  {
      return "<unknown module>",
  }
}
####################################################################################################
# ConvertOsIsrSrc
# Parses the OsIsrAddress content and creates a structure which contains all parameters in single form
# $_[0] Pointer to hash containing the expected data in a structure like this:
#       {
#           component       =>  "like GTM",
#           subcomponent    =>  "like DPLL, TIM, ATOM,...",
#           module          =>  "module number",
#           channel         =>  "channel number",
#       }
# Returns the src data as a string in the same format as configured in OS configuration
####################################################################################################
sub ConvertOsIsrSrc
{
    my  ($ptOsConfExpData)  =   @_;
    my  $retVal = epm_os_container::GetDeviceTypePrefix() . "_" . $ptOsConfExpData->{component} . $ptOsConfExpData->{subcomponent} . $ptOsConfExpData->{module} . $ptOsConfExpData->{channel};
    return $retVal;
}


sub CompareIsrAddr
{
    my  ($self, $expData, $pbVar, $ptOsConfErrMess) = @_;
    my  $ret = 1;

    if($self->{OsIsrAddress}{content} ne $expData)
    {
        $ret = 0;
        $ptOsConfErrMess->AddError
        (
            {
              SHORTNAME =>  "Os container " . $self->{OsIsr__KEY}{content} . "-->OsIsrAddress",
              LONGNAME  =>  "",
              VALUE     =>  $self->{OsIsrAddress}{content},
              MESSAGE   =>  "CONF-ITEM <OsIsrAddress> of OS container \"" . $self->{OsIsr__KEY}{content} . "\" was expected to be \"" .
                            $expData . "\" but value \"" . $self->{OsIsrAddress}{content} . "\" was found.\n" .
                            "Please check the OS configuration for correctness\n",

              FILEREF   =>  $self->{FileRef},
              PBVAR     =>  $pbVar,
            }
        );

    }
    return $ret;
}

####################################################################################################
# GetDeviceTypePrefix
# Returns the CPU specific source prefix for the OS containers
####################################################################################################
sub GetDeviceTypePrefix
{
  return "SRC";
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}
