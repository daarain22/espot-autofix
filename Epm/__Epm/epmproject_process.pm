#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#
package epmproject_process;
require Exporter;


use Data::Dumper;

####################################################################################################
# Global variables of this package
####################################################################################################
my  $DB;
my $target_path_arr = [];
my  $self = {};
#List of all perl modules to be loaded
my  @lstModules = qw(
                      epmdb
                      epmsrv
                    );



my $srvDir;       # storage location of the the perl module itself.

#
# List of Files to generate
#
my %gen_files = (
                   "csources" =>  [
                                  ],
                    "headers" =>  [
                                  ],
                    "pavast"  =>  [
                                  ],
                );

my	%restLongnames =
(
	EPM_PROJECT_CASBUFFERSIZE_MAX	=>	"Maximum camshaft sensor buffer size",
	EPM_PROJECT_CRSBUFFERSIZE_MAX	=>	"Maximum crankshaft sensor buffer size",
);


#---------------------------------------------------------------------------------------------------
# WhoAmI
#
#
#---------------------------------------------------------------------------------------------------
sub WhoAmI
{
    return "Epm_Proj";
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
  conf_process::Log("# begin Register phase for " . WhoAmI() . "\n");
  $target_path_arr = $_[1];
  #$self_store_dir  = $_[2];

  conf_process::PushIntention(WhoAmI(), "Epm_Hwe");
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

  my  $glob = conf_process::Pop("GLOBDATA");
  $srvDir = $glob->{EPM}{EPMSTORAGE}{content};


  ##################################################################################################
  # Load all perl modules
  ##################################################################################################
  foreach my $mod (@lstModules)
  {
    require $srvDir . $mod . ".pm";
  }


  my  $projConf = conf_process::Pop(WhoAmI());
  conf_process::Log("EPM_PROJ input: " . Dumper($projConf));

  $DB = "epmdb"->New();
  my  $hcrs     = $DB->GetSubModule("epmhwe_crs");
  my  $hcas     = $DB->GetSubModule("epmhwe_cas");
  my  $errHdlr  = $DB->GetErrHdlr();

  #Use the feature request configuration to store the activation of the additional Tim channel for HW bug workaround
  my  $reqHCrSAddSens = $DB->Request("EpmHCrS_AddSensTimChan", , "Additional Tim channel as a workaround for HW bug of crankshaft sensor");
  if(epmsrv_basetypes::IsValid("BOOL", $projConf->{Epm_Config}{EPM_PROJECT_CRSSENS_ACTVADDSENS}, $errHdlr))
  {
    $reqHCrSAddSens->Add(epmsrv_basetypes::MapBoolean($projConf->{Epm_Config}{EPM_PROJECT_CRSSENS_ACTVADDSENS}{content}), WhoAmI());
  }
  else
  {
    $reqHCrSAddSens->Add(0, WhoAmI());
  }

  #Check if project settings overwrite buffer sizes
  if(epmsrv_basetypes::IsValid("VALUE", $projConf->{Epm_Config}{EPM_PROJECT_CRSBUFFERSIZE_MIN}, $errHdlr))
  {
    $self->{crsbuffersize} = $projConf->{Epm_Config}{EPM_PROJECT_CRSBUFFERSIZE_MIN}{content};
    my  $reqHCrSBufSize = $DB->Request("EPMHWE_CRS_BUFFERSIZE", , "Crankshaft sensor buffer size");
    $reqHCrSBufSize->Add($projConf->{Epm_Config}{EPM_PROJECT_CRSBUFFERSIZE_MIN}{content}, WhoAmI());
  }
  if(epmsrv_basetypes::IsValid("VALUE", $projConf->{Epm_Config}{EPM_PROJECT_CASBUFFERSIZE_MIN}, $errHdlr))
  {
    $self->{casbuffersize} = $projConf->{Epm_Config}{EPM_PROJECT_CASBUFFERSIZE_MIN}{content};
    my  $reqHCaSBufSize = $DB->Request("EPMHWE_CAS_BUFFERSIZE", , "Camshaft sensor buffer size");
    $reqHCaSBufSize->Add($projConf->{Epm_Config}{EPM_PROJECT_CASBUFFERSIZE_MIN}{content}, WhoAmI());
  }

  #Store all limitations derived from project configuration
  my  $restrict = $DB->GetRestriction();

  # Loop all known restrictions in configuration
  foreach my $key (qw(EPM_PROJECT_CASBUFFERSIZE_MAX EPM_PROJECT_CRSBUFFERSIZE_MAX))
  {
  	# Move pointer to data section for easier access
    my  $ptData = $projConf->{Epm_Config}{$key};
    if(epmsrv_basetypes::IsValid("VALUE", $ptData, $errHdlr))
    {
    	 #Store restriction data in central database to be able to be accessed in all other modules
        $restrict->Add($key, $ptData->{content}, $ptData->{Module}, $ptData->{FileRef});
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
  my  $path = $$target_path_arr[6];
  conf_process::Log("# begin generate phase for " . WhoAmI() . "\n");

  my  $report = epmsrv_reportgen->New(
                                        module  =>  WhoAmI(),
                                        date    =>  epmsrv::GetDate(3),
                                     );
  my  $chapter  =
  {
    type    =>  "CHAPTER",
    title   =>  "Epm project configuration",
    id      =>  "epm_proj",
    content =>
    [
      {
        title     =>  "Requested buffer sizes by project configuration",
        type      =>  "TABLE",
        border    =>  0,
        separator =>  "",
        colwidths =>  [60, 40],
        content   =>
        [
          ["Requested camshaft buffer size", $self->{casbuffersize}],
          ["Requested crankshaft buffer size", $self->{crsbuffersize}],
        ]
      },
    ],
  };
  my  $chapterRestrict  =
  {
    type    =>  "CHAPTER",
    title   =>  "Configuration of project limitations in HW resources",
    id      =>  "Epm_proj_restrictions",
    content =>  []
  };
  my  $tableRest =
  {
    type    =>  "TABLE",
    title   =>  "Configuration of project limitations in HW resources",
    id      =>  "tblProjRest",
    border	=>	0,
    separator	=>	"",
    colwidths	=>	[40,60],
    content		=>	[],
  };
  my $restrict = $DB->GetRestriction();
  
  foreach my $sn (qw(EPM_PROJECT_CASBUFFERSIZE_MAX EPM_PROJECT_CRSBUFFERSIZE_MAX))
  {
	if ($restrict->Exists($sn)) 
	{
		push @{$tableRest->{content}}, [$restLongnames{$sn}, $restrict->GetValue($sn)];
	}
	else
	{
		push @{$tableRest->{content}}, [$restLongnames{$sn}, "No limitations given by project"],
	}
    
  }
  push @{$chapter->{content}}, $tableRest;

  $DB->StoreReport(lc(WhoAmI()), $chapter);
}





#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}
