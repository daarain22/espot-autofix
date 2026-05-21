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

####################################################################################################
# ToDos...
####################################################################################################
####################################################################################################
# ToDos...
####################################################################################################
package signals_std_process;
require Exporter;
use Data::Dumper;
use conf_process;
use Storable;
use strict;
use warnings;

####################################################################################################
# GetVersion
# Returns the current Signals version for reporting
#
# Returns the current Signals version for reporting as a string
####################################################################################################
sub GetVersion
{
  ##################################################################################################
  # Please do not forget to change the version info when a new one is delivered.
  # As the report will show the Signals version, it needs to match the actual one.!!
  ##################################################################################################
  return "Signals_Std.30000.25.0";
}


####################################################################################################
# GetAdminData
# Returns a hash containing all data concenring the responsible person for Signals
# Please keep this info updated with changes in organisation
# Returns a hash containing all data concenring the responsible person for Signals
####################################################################################################
sub GetAdminData
{
  return {
          'department' => 'DGS-EC/ESC',
          'name' => 'Michael Heinzelmann',
          'mail' => 'michael.heinzelmann3@de.bosch.com',
          'phone' => '+49 0711 / 811 46 0 46'
        };
}


#
# Local variables inherited by the main program.
#
my $gen_csources_target;
my $gen_headers_target;
my $gen_pavast_target;
my $gen_pavala_target;
#my $logfiles_target;
my $gen_report_target;
my $gen_dumps_target;
#my $gen_pacoin_target;
my $gen_exports_target;
my $gen_pavastvariant_target;

my $flist_gen_csources;
my $flist_gen_headers;
my $flist_gen_pavast;
#my $flist_gen_pacoin;
my $flist_gen_pavala;
my $flist_gen_exports;
my $flist_gen_pavastvariant;

my $self_store_dir;       # storage location of the the perl module itself.

#
# Files to generate
#
my %gen_files =
(
   "csources" =>  ["signals_auto_conf.c",],
   "headers"  =>  [
                    "signals_auto_conf.h",
                    "signals_auto_confpriv.h",
                    "signals_auto_confprot.h",
                  ],
   "pavastvariant"   =>  ["signals_auto_pavast.xml"],
#           "pacoin"   =>  ["signals_auto_pacoin.xml"],
   "pavala"  =>  [
                   "signals_auto_de_pavala.xml",
                   "signals_auto_en_pavala.xml",
                   "signals_auto_it_pavala.xml",
                   "signals_auto_fr_pavala.xml"
                  ],
   "exports"  =>  [
                    "signals_export.xml",
                  ],
);


####################################################################################################
# Global variables
####################################################################################################
my  %confData   = ();                                       #Hash with all config data for signals
my  $signals_template_confh     = "signals_std_template_conf.ht";     #Name of template for headerfile
my  $signals_template_confprivh = "signals_std_template_confpriv.ht"; #Name of template for headerfile
my  $signals_template_confproth = "signals_std_template_confprot.ht"; #Name of template for headerfile
my  $signals_template_confc     = "signals_std_template_conf.ct";     #Name of template for C-code
my  $signals_template_msr       = "signals_std_template_msrsw.xt";    #Path of template file msr
my  $Report;
my  $PtCtrl = ();                                           #Creation hash, contains all signals
                                                            #that will be created
my  $debug  = 0;                                            #Debug switch, can be set to 1 via
                                                            #<SIGNALS_DEBUG>1</SIGNALS_DEBUG>
my  $prio_filter  = 0;                                      #Masterfiles switch, can be set to 1 via
                                                            #<SIGNALS_PRIO_FILTER>YES</SIGNALS_PRIO_FILTER>
my  @hashGenerateFiles_a;                                   #Array for filenames and contents
                                                            #to generate

#A mapping hash for copying a standardisation and changing the switch name
my $MapStd  = {
                'DIA' =>  'CAN',
                'CAN' =>  'DIA',
              };
#List of all Signal sub modules that need to be loaded
my  @lstSubModules = qw
(
  signals_std_element.pm signals_std_conversion.pm signals_std_generator.pm
  signals_std_ctrl.pm signals_std_report.pm signals_std_report_gen.pm
  signals_std_constants.pm signals_std_virtelement.pm signals_std_arrelement.pm signals_std_masterconf.pm
  signals_std_conf_basetypes.pm signals_std_common.pm signals_std_modulepush.pm
  signals_std_pidctrl.pm signals_std_mcspsignal.pm
  signals_std_defaultconf.pm signals_std_bitcomb_conf.pm
  signals_std_ctrl_sub_pid.pm
  signals_std_ctrl_sub_stdsignal.pm signals_std_ctrl_sub_bcsignal.pm
  signals_std_ctrl_sub_switchoff.pm signals_std_ctrl_sub_uid.pm signals_std_ctrl_sub_virtual.pm
  signals_std_ctrl_sub_array.pm signals_std_ctrl_sub.pm signals_std_ctrl_sub_allsignal.pm signals_std_ctrl_sub_fidsignal.pm signals_std_conf_pidstruct.pm
  signals_std_ctrl_generalsettings.pm signals_std_conf_freeze.pm signals_std_conf_implement.pm
  signals_std_conf_freezesignal.pm signals_std_log.pm signals_std_pidarrayconf.pm signals_std_conf_repgen.pm
  signals_std_conf_repgen_convert.pm signals_std_conf_repgen_html.pm signals_std_conf_repgen_msr.pm
  signals_std_conf_repgen_srv.pm signals_std_conf_repgen_text.pm
);
my @uacc_Require_a = ();
my @rdbi_Require_a = ();


####################################################################################################
# WhoAmI
####################################################################################################
sub WhoAmI
{
  return "SIGNALS";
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
  #   $_[0] is self;
  my $target_path_arr = $_[1];
  my $genfilelists    = $_[3];
  my $flist_arr       = $_[4];

  my @additional_files = ();
  my $file;

  conf_process::Log("# start " . WhoAmI() . " configuration script!\n");

  #
  # The generation of the 'old' pavast files and the usage of the 'old' pavast list
  # is not allowed with interface version == 1.
  #
  if (conf_process::GetInterfaceVersion() == 1)
  {
      signals_std_process::Exit("This package requires interface version >= 2. " .
                         "Please check version of CORE_ENV")
  }

  $self_store_dir  = $_[2];
  ################################################################################################
  # Require used modules
  ################################################################################################
  foreach my $subModule (@lstSubModules)
  {
    require $self_store_dir .$subModule;
  }

  $gen_csources_target  = $$target_path_arr[0];
  $gen_headers_target   = $$target_path_arr[1];
  $gen_report_target    = $$target_path_arr[6];
  $gen_dumps_target     = $$target_path_arr[7];
#  $gen_pacoin_target    = $$target_path_arr[8];
  $gen_exports_target   = $$target_path_arr[10];
  $gen_pavastvariant_target    = $$target_path_arr[14];
  $gen_pavala_target  = $$target_path_arr[15];

  if ($genfilelists)
  {
    $flist_gen_csources = $$flist_arr[0];
    $flist_gen_headers  = $$flist_arr[1];
#    $flist_gen_pacoin   = $$flist_arr[4];
    $flist_gen_exports  = $$flist_arr[6];
    $flist_gen_pavastvariant   = $$flist_arr[10];
    $flist_gen_pavala   = $$flist_arr[11];

    @additional_files = @{$gen_files{"csources"}};
    foreach $file (@additional_files)
    {
      $file =~ s/($file)/$gen_csources_target$1/;
    }
    push @{$flist_gen_csources}, @additional_files;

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

# Commented by: hmn2fe @ 2008-01-23 09:42:06
#     @additional_files = @{$gen_files{"pacoin"}};
#     foreach $file (@additional_files)
#     {
#         $file =~ s/($file)/$gen_pacoin_target$1/;
#     }
#     push @{$flist_gen_pacoin}, @additional_files;

    @additional_files = @{$gen_files{"exports"}};
    foreach $file (@additional_files)
    {
      $file =~ s/($file)/$gen_exports_target$1/;
    }
    push @{$flist_gen_exports}, @additional_files;

    @additional_files = @{$gen_files{"pavala"}};
    foreach $file (@additional_files)
    {
        $file =~ s/($file)/$gen_pavala_target$1/;
    }
    push @{$flist_gen_pavala}, @additional_files;
  }

  #Execute all necessary push intentions
  foreach my $comp (signals_std_modulepush::GetListOfPushModules())
  {
    #Check if the component exists
    if(conf_process::IsModuleExistent($comp) != 0)
    {
      #Tell conf_process the push intention
      conf_process::PushIntention( WhoAmI(), $comp);
    }
    else
    {
      conf_process::Log(WhoAmI() . " Component " . $comp . " is missing, Signals can't create a ".
                        "push intention to it.");
    }
  }

  foreach my $i14229_comp (qw (I14229 I14229_RDBI))
  {
      if(conf_process::IsModuleExistent($i14229_comp) != 0)
        {
          #Tell conf_process the push intention
          conf_process::PushIntention( WhoAmI(), $i14229_comp);
        }
        else
        {
          conf_process::Log(WhoAmI() . " Component " . $i14229_comp . " is missing, Signals can't create a ".
                            "push intention to it.");
        }
  }

}

####################################################################################################
# SetGlobals
#
# Export global data here.
#
####################################################################################################
sub SetGlobals
{
#    conf_process::Log("# begin set globals phase for " . WhoAmI() . "\n");
}


####################################################################################################
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
####################################################################################################
sub Forward
{
  conf_process::Log("# begin forward phase for " . WhoAmI() . "\n");

  #Read config data  for signals
  $confData{WhoAmI()} = conf_process::Pop(WhoAmI());

  &CreateDefinitions(
    \%confData,                         #Hash containing all definitions after analyse call
    \$gen_headers_target,               #Include path for generated files
    \$gen_csources_target,              #path for generated source files
    \$gen_report_target,                #path for generated report files
    \$gen_pavastvariant_target,         #Path of generated pavast file
#    \$gen_pacoin_target,                #Path of generated pacoin file
    \$gen_exports_target,               #Path to generated export file
    \$self_store_dir,                   #Path of template files
    \$signals_template_confh,           #Path of template file for 'dio_template_conf.ht'
    \$signals_template_confc,           #Path of template file for 'dio_template_conf.ct'
    \$gen_pavala_target,                #Path of generated pavala file
  );
}

####################################################################################################
# Generate
#
# Generate all files here.
####################################################################################################
sub Generate
{
    my $name;
    conf_process::Log( "# begin generate phase for ". WhoAmI() . "\n");
    # Loop through all files which have to be generated
    foreach $name (@hashGenerateFiles_a)
    {
        conf_process::GenerateFile($name->{FILE}, $name->{CONTENT});
    }
}

####################################################################################################
# CreateDefinitions
#
# Creation of all definitions that are necessary for using a signal
#
####################################################################################################
sub CreateDefinitions
{
  # Parameter passing:
  my  (
         $PtHash,               # Hash containing all definitions after analyse call
         $PtIncDir,             # Path to generated include files
         $PtSrcDir,             # Path to generated source files
         $PtReportDir,          # Path to generated report files
         $PtPavastDir,          # Path to generated pavast files
#         $PtPacoinDir,          # Path to generated pacoin files
         $PtExportDir,          # Path to generated export files
         $PtSelfDir,            # Directory where this pm module itself is stored
         $PtConfH,              # Path to template file for signals_conf.h
         $PtConfC,              # Path to template file for signals_conf.c
         $PtPavalaDir,          # Path to generated pavala files
      ) =  @_;

  my $message;                            #Loop variable
  my $PtconvHash;                         #Pointer to above hash
  my $PtSignalHash;                       #Contains a signal

  my $index;
  my $found         = 0;
  my $impl;
  my $standard;
  my $convBin;

  my $loop;
  my $Type;
  my $virtSig;
  my $arrSig;
  my $arrmessname;
  my $signal;
  my $sigNum;
  my $Label;
  my $retHandle;
  my $DFC_Ctrl    = {'SIGNALS' => []};      #Hash with control information for DSM/DFC
  my $tempHash;
  my $scaleSetTemp;

  my  $DumpFile;
  my  $dumper;
  my  $dump;
  my  $CalcConversionRetVal;
  my  $startPos;
  my  $bitLength;
  my  $temp;
  my  $messNoConf   = 0;
  my  $implNoConf   = 0;
  my  $sigName;                             #Loop variable
  my  $num;
  my  $messName;
  my  $messages;
  my  $reason;
  my  $sigNotUsed;
  my  $tempPID;
  my  $tempPIDidx;
  my  $result;
  my  $string;
  my  $pid;
  my  $idx;
  my  $discard;
  my  $PtVirtSig;
  my  $PtArrSig;
  my  $PtFidSig;
  my  $VirtSig_PreFix;
  my  $uID;
  my  $sigNumExt;
  my  $PtMaster = {};
  my  $isoConf  = {};
  my  $freezeConfig;

  ##################################################################################################
  # Init: read content of the necessary templates
  ##################################################################################################
  conf_process::Log("# Init phase...");
  $Report->{hfile}->{content}     =     ReadTemplate("$$PtSelfDir/$signals_template_confh");
  $Report->{hprivfile}->{content} =     ReadTemplate("$$PtSelfDir/$signals_template_confprivh");
  $Report->{hprotfile}->{content} =     ReadTemplate("$$PtSelfDir/$signals_template_confproth");
  $Report->{cfile}->{content}     =     ReadTemplate("$$PtSelfDir/$signals_template_confc");
  $Report->{msr_template}         =     eval(ReadTemplate("$$PtSelfDir/$signals_template_msr"));
  conf_process::Log("# ...done");

  ##################################################################################################
  # Create and initialize the control hash
  ##################################################################################################
  conf_process::Log("# Creating control element...");
  $PtCtrl = signals_ctrl->New();
  conf_process::Log("# ...done");

  conf_process::Log("# Applying general settings...");
  $PtCtrl->SetMaxSigNumIntDNSC(0);
  $PtCtrl->SetMaxConvIndLin(-1);
  $PtCtrl->SetMaxConvIndBin(-1);
  $PtCtrl->SetMaxConvIndLinAppl(-1);
  $PtCtrl->SetMaxConvIndBinAppl(-1);
  $PtCtrl->SetMaxConvInd(-1);
  $PtCtrl->SetDate(GetDate(1));
  $PtCtrl->SetTime(GetDate(2));

  ##################################################################################################
  # General settings for usage control
  ##################################################################################################
  $PtCtrl->OBDConfig_SetSupportRelativeAddressing(1); #Relative PID addressing is supported
  $PtCtrl->SetForcePaVaStImport(0);                   #PaVaSt import for ALL std. Signals is
                                                      #switched off
    ################################################################################################
    # hmn2fe
    # Change for DiaBas.1.14.0, calibration mode needs to be set to "0" with introduction of
    # new I15031 concept
    ################################################################################################
    $PtCtrl->SetCalibrationmode(1);                     #Calibration values are READ-WRITE
    #$PtCtrl->SetCalibrationmode(0);                     #Calibration values are READ-ONLY, only
    ################################################################################################
    # hmn2fe
    # Change for DiaBas.1.14.0, calibration mode needs to be set to "0" with introduction of
    # new I15031 concept
    ################################################################################################
  $PtCtrl->SetSupportByteRemoval(1);      #Remove all PID configuration for Signals that
                                          #are placed on support bytes in a PID
  ##################################################################################################
  # Please note: For DiaBas.1.16.0, the memlay push feature is switched off due to lacking
  # acknowledge. It can be switched on later by changing the following codeline.
  ##################################################################################################
  $PtCtrl->SetPush2MemLay(0);             #Switch of the Memlay push for this version

  if(defined($PtHash->{SIGNALS}{SIGNALS_GENERAL}{SIGNALS_FORCEOLDCONVMETHOD}))
  {
    #Set the calculation method to the user defined one
    $PtCtrl->SetForceConvCalcMethodStd($PtHash->{SIGNALS}{SIGNALS_GENERAL}{SIGNALS_FORCEOLDCONVMETHOD}{content});
    conf_process::Log("# Conventional conversion calculation was chosen by project configuration");
  }
  else
  {
    #Use new calculation method for conversion as default
    $PtCtrl->SetForceConvCalcMethodStd(0);
  }

  #Check if there is some prio configuration in the project
  if(defined($PtHash->{SIGNALS}{SIGNALS_GENERAL}{SIGNALS_SUPPORT_PRIO}))
  {
    my  $tmp = $PtHash->{SIGNALS}{SIGNALS_GENERAL}{SIGNALS_SUPPORT_PRIO}{content};
    $PtCtrl->SetSupportPrio($tmp);
    conf_process::Log("# Support of prio mechanism was set to " . $tmp.
                      " by the project configuration");
  }
  else
  {
    #As default, the prio mechanism is switched off
    $PtCtrl->SetSupportPrio(0);
  }
  #initialize the control hash with Signals_MCOP_Calltree configuration
  if(defined($PtHash->{SIGNALS}{SIGNALS_MCOP_CALL_TREE}))
  {
    $PtCtrl->{SIGNALS}{SIGNALS_MCOP_CALL_TREE} = $PtHash->{SIGNALS}{SIGNALS_MCOP_CALL_TREE}{content};
  }

  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 0: Check for debug information
  ##################################################################################################
  if(exists($PtHash->{SIGNALS}->{SIGNALS_DEBUG}) and
            $PtHash->{SIGNALS}->{SIGNALS_DEBUG}->{content} eq "YES"
    )
  {
    $debug = 1;
  }
  $PtCtrl->SetDebug($debug);

  ##########################################################################################
  # Check if firing order of cylinder is given
  ##########################################################################################
  if(defined($PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{'SIGNALS_FIRING_ORDER'}))
  {
    my $value = $PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{'SIGNALS_FIRING_ORDER'}->{content};
    $PtCtrl->SetFiringOrder($value);
  }
  ##################################################################################################
  # Handling all the system constants
  ##################################################################################################
  if(defined($PtHash->{SIGNALS}->{SIGNALS_SYSCONST_INPUT}))
  {
    foreach my $Sig_Sys_Input (@{$PtHash->{SIGNALS}->{SIGNALS_SYSCONST_INPUT}})
    {
        $PtCtrl->AddSysConstValue($Sig_Sys_Input);
    }
  }
  ##################################################################################################
  # Check if DID support is active when lean application is enabled.
  ##################################################################################################
  if($PtCtrl->GetSysConstValue("SIGNALS_OBDDIDSUPRT_SC") == 1)
  {
    #Check if DID support is active
    if($PtCtrl->GetSysConstValue("Sig_I15031_LeanAppl_SY") == 1)
    {
        #Break the build if both Lean application and DID Support are active in the project.
        signals_std_process::Exit(
                               "Currently projects with Lean application can't have DID Support from Diabas.\n".
                               "Please contact DiaBas Team"
                         );
    }
  }
  ##################################################################################################
  # Handling Signal's Feature Configurations
  ##################################################################################################
  if(defined($PtHash->{SIGNALS}->{SIGNALS_FEATURE}))
  {

     if(defined($PtHash->{SIGNALS}->{SIGNALS_FEATURE}->{'SIGNALS_SUPPORT_AUTOPIDTABLE'}))
     {
         my $value = $PtHash->{SIGNALS}->{SIGNALS_FEATURE}->{'SIGNALS_SUPPORT_AUTOPIDTABLE'}->{content};
         if($value =~ /YES/i)
         {
            $PtCtrl->SetSignalsFeature('SIGNALS_AUTOPIDTABLE_SUPPORTED','YES','Support for autogenerated PID table');
         }
         else
         {
            $PtCtrl->SetSignalsFeature('SIGNALS_AUTOPIDTABLE_SUPPORTED','NO','Support for autogenerated PID table');
         }
     }
     else
     {
         $PtCtrl->SetSignalsFeature('SIGNALS_AUTOPIDTABLE_SUPPORTED','NO','Support for autogenerated PID table');
     }
     if(defined($PtHash->{SIGNALS}->{SIGNALS_FEATURE}->{'SIGNALS_SUPPORT_EXT2INT_2DARRAY'}))
     {
         my $value = $PtHash->{SIGNALS}->{SIGNALS_FEATURE}->{'SIGNALS_SUPPORT_EXT2INT_2DARRAY'}->{content};
         if($value =~ /YES/i)
         {
            $PtCtrl->SetSignalsFeature('SIGNALS_EXT2INT_2DARRAY_SUPPORTED','YES','Support for 2D EXT2INT array');
         }
         elsif($value =~ /NO/i)
         {
            $PtCtrl->SetSignalsFeature('SIGNALS_EXT2INT_2DARRAY_SUPPORTED','NO','Support for 2D EXT2INT array');
         }
         else
         {
            $PtCtrl->SetSignalsFeature('SIGNALS_EXT2INT_2DARRAY_SUPPORTED','AUTO','Support for 2D EXT2INT array');
         }
     }
     else
     {
         $PtCtrl->SetSignalsFeature('SIGNALS_EXT2INT_2DARRAY_SUPPORTED','AUTO','Support for 2D EXT2INT array');
     }
     if(defined($PtHash->{SIGNALS}->{SIGNALS_FEATURE}->{'SIGNALS_SUPPORT_INT2EXT_2DARRAY'}))
     {
         my $value = $PtHash->{SIGNALS}->{SIGNALS_FEATURE}->{'SIGNALS_SUPPORT_INT2EXT_2DARRAY'}->{content};
         if($value =~ /YES/i)
         {
            $PtCtrl->SetSignalsFeature('SIGNALS_INT2EXT_2DARRAY_SUPPORTED','YES','Support for 2D INT2EXT array');
         }
         elsif($value =~ /NO/i)
         {
            $PtCtrl->SetSignalsFeature('SIGNALS_INT2EXT_2DARRAY_SUPPORTED','NO','Support for 2D INT2EXT array');
         }
         else
         {
            $PtCtrl->SetSignalsFeature('SIGNALS_INT2EXT_2DARRAY_SUPPORTED','AUTO','Support for 2D INT2EXT array');
         }
     }
     else
     {
         $PtCtrl->SetSignalsFeature('SIGNALS_INT2EXT_2DARRAY_SUPPORTED','AUTO','Support for 2D INT2EXT array');
     }
     
     if($PtCtrl->GetSysConstValue("SIGNALS_OBDDIDSUPRT_SC") == 1)
    {
        # Check for the feature, DID Configuration export
        if(defined($PtHash->{SIGNALS}->{SIGNALS_FEATURE}->{'SIGNALS_SUPPORT_DID_CONFIG_EXPORT'}))
        {
            my $value = $PtHash->{SIGNALS}->{SIGNALS_FEATURE}->{'SIGNALS_SUPPORT_DID_CONFIG_EXPORT'}->{content};
            if($value =~ /NO/i)
            {
                $PtCtrl->SetSignalsFeature('SIGNALS_DID_CONFIG_EXPORT_SUPPORTED','NO','Support for DID Config Export');
            }
            else
            {
                $PtCtrl->SetSignalsFeature('SIGNALS_DID_CONFIG_EXPORT_SUPPORTED','YES','Support for DID Config Export');
            }
        }
        else
        {
            #Default value of DID configuration export
            $PtCtrl->SetSignalsFeature('SIGNALS_DID_CONFIG_EXPORT_SUPPORTED','YES','Support for DID Config Export');
        }
        
        # Check for the dataport configured in the project,which decides the name of the DID functions generated.
        if(defined($PtHash->{SIGNALS}->{SIGNALS_FEATURE}->{'SIGNALS_DID_CONFIG_USE_DATAPORT'}))
        {
            my $value = $PtHash->{SIGNALS}->{SIGNALS_FEATURE}->{'SIGNALS_DID_CONFIG_USE_DATAPORT'}->{content};
            if($value =~ /USE_DATA_SYNCH_CLIENT_SERVER/i)
            {
                $PtCtrl->SetSignalsFeature('SIGNALS_DID_CONFIG_DATAPORT_USED','USE_DATA_SYNCH_CLIENT_SERVER','Dataport Used');
            }
            else
            {
                $PtCtrl->SetSignalsFeature('SIGNALS_DID_CONFIG_DATAPORT_USED','USE_DATA_SYNCH_FNC','DataPort Used');
            }
        }
        else
        {
            #Default value of the dataport used
            $PtCtrl->SetSignalsFeature('SIGNALS_DID_CONFIG_DATAPORT_USED','USE_DATA_SYNCH_FNC','Dataport Used');
        }
        ###################################################################################################################
        # Handling the consistency between the features SIGNALS_DID_CONFIG_USE_DATAPORT and SIGNALS_DID_CONFIG_USE_DATAPORT
        ###################################################################################################################
        
        #Check if the feature for generation and export of DIDs is made as NO and Dataport used is USE_DATA_SYNCH_FNC 
        if($PtCtrl->GetSignalsFeature('SIGNALS_DID_CONFIG_EXPORT_SUPPORTED') eq 'NO')
        {
            if($PtCtrl->GetSignalsFeature('SIGNALS_DID_CONFIG_DATAPORT_USED') eq 'USE_DATA_SYNCH_FNC')
            {
                #Break the build
                signals_std_process::Exit(
                                   "Currently projects with the configurtion of the feature for generation and export of DID configuration as NO and \n".
                                   "Dataport used as USE_DATA_SYNCH_FNC, is not supported. Please contact Signals team"
                             );
            }
        }
        #Check if the feature for generation and export of DIDs is made as YES and Dataport used is USE_DATA_SYNCH_CLIENT_SERVER
        if($PtCtrl->GetSignalsFeature('SIGNALS_DID_CONFIG_EXPORT_SUPPORTED') eq 'YES')
        {
            if($PtCtrl->GetSignalsFeature('SIGNALS_DID_CONFIG_DATAPORT_USED') eq 'USE_DATA_SYNCH_CLIENT_SERVER')
            {
                #Break the build
                signals_std_process::Exit(
                                   "Currently projects with the configurtion of the feature for generation and export of DID configuration as YES and \n".
                                   "Dataport used as USE_DATA_SYNCH_CLIENT_SERVER, is not supported. Please contact Signals team"
                             );
            }
        }
        #Check if the feature for generation and export of DIDs is made as NO and Dataport used is USE_DATA_SYNCH_CLIENT_SERVER
        if(($PtCtrl->GetSignalsFeature('SIGNALS_DID_CONFIG_EXPORT_SUPPORTED') eq 'NO') and ($PtCtrl->GetSignalsFeature('SIGNALS_DID_CONFIG_DATAPORT_USED') eq 'USE_DATA_SYNCH_CLIENT_SERVER'))
        {
            #Check if I27145 is active in the project
            if($PtCtrl->GetSysConstValue("I27145_SC") == 1)
            {
                #Break the build
                signals_std_process::Exit(
                                   "When I27145 enabled in the project, configurtion of the feature for generation and export of DID configuration as NO and \n".
                                   "Dataport used as USE_DATA_SYNCH_CLIENT_SERVER is not supported. Please contact Signals team"
                             );
            }
        }
    }
     
     if(defined($PtHash->{SIGNALS}->{SIGNALS_FEATURE}->{'SIGNALS_FORCE_PAVAST_IMPORT_STANDARD'}))
     {
         my $value = $PtHash->{SIGNALS}->{SIGNALS_FEATURE}->{'SIGNALS_FORCE_PAVAST_IMPORT_STANDARD'}->{content};
         if($value =~ /YES/i)
         {
            $PtCtrl->SetSignalsFeature('SIGNALS_FORCE_PAVAST_IMPORT_STANDARD_SUPPORTED','YES','PaVaSt import of messages of Std signals');
         }
         else
         {
            $PtCtrl->SetSignalsFeature('SIGNALS_FORCE_PAVAST_IMPORT_STANDARD_SUPPORTED','NO','PaVaSt import of messages of Std signals');
         }
     }
     else
     {
        $PtCtrl->SetSignalsFeature('SIGNALS_FORCE_PAVAST_IMPORT_STANDARD_SUPPORTED','NO','PaVaSt import of messages of Std signals');
     }

  }
  ##################################################################################################
  # Create Fill Signals
  ##################################################################################################
  conf_process::Log("# Creating fill signals for OBD configuration...");
  if(!signals_std_defaultconf::CreateFillSignals($PtCtrl))
  {
    conf_process::Exit(WhoAmI() . ": Unexpected error whilst creating the OBD fill Signals.\n" .
                        "Please get in contact with the " . WhoAmI() . " responsible.\n");
  }
  conf_process::Log("# ...done");
  
  ##################################################################################################
  # Create Non-Zero Value Fill Signals
  ##################################################################################################
  conf_process::Log("# Creating Non Zero fill signals for OBD configuration...");
  if(!signals_std_defaultconf::CreateNonZeroFillSignals($PtCtrl))
  {
    conf_process::Exit(WhoAmI() . ": Unexpected error whilst creating the OBD fill Signals.\n" .
                        "Please get in contact with the " . WhoAmI() . " responsible.\n");
  }

  ##############################################################################################
  # Phase 0.5: Check for masterfile information
  ##############################################################################################
  if(exists($PtHash->{SIGNALS}->{SIGNALS_PRIO_FILTER}) and (uc($PtHash->{SIGNALS}->{SIGNALS_PRIO_FILTER}->{content})) eq "YES")
  {
     if(!defined($PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{SIGNALS_SUPPORT_PRIO}) ||  (uc($PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{SIGNALS_SUPPORT_PRIO}->{content})) eq "NO")
     {
        signals_std_process::Exit(" SIGNALS_PRIO_FILTER will filter MEDIUM and HIGH priority signals.\n" .
            "1)   For the priority to be assigned to the files, SIGNALS_SUPPORT_PRIO has to be configured as YES, \n" . 
            "      else SIGNALS_PRIO_FILTER feature will not be activated. \n ".
            "                                   OR\n" .
            "2)   If the SIGNALS_PRIO_FILTER feature is not required, then configure the SIGNALS_PRIO_FILTER as NO.\n");
     }
     else
     {
        $prio_filter = 1;
     }
  }
  $PtCtrl->SetPrioFilter($prio_filter);

  ##################################################################################################
  # Phase 0.6 Sample SAE-J1979 configuration
  ##################################################################################################
  if(defined($PtHash->{SIGNALS}{ISO15031_PIDLIST}))
  {
    conf_process::Log("# Reading and parsing the SAE-J1979 configuration...");
    $isoConf = signals_std_conf_pidstruct->New($PtHash->{SIGNALS}{ISO15031_PIDLIST});
    $PtCtrl->StoreISOConf($isoConf);
    if(signals_constants->SIGNALS_USE_ISOSPEC == 0)
    {
       $PtCtrl->SetISOConfPresence(0);
    }
    else
    {
       $PtCtrl->SetISOConfPresence(1);
    }
    conf_process::Log("# ...done");
  }
  else
  {
    #No ISO configuration, store that info
    $PtCtrl->SetISOConfPresence(0);
  }

  ##################################################################################################
  # Phase 0.7: Sample freeze configuration
  ##################################################################################################
  conf_process::Log("# Reading and parsing the freeze configuration...");
  #Create the freeze configuration object
  $freezeConfig = signals_std_conf_freeze->New($PtHash->{SIGNALS}{SIGNALS_FREEZECONFIGURATION});
  #Store the freeze configuration in the CTRL hash for usage in other modules
  $PtCtrl->StoreFreezeConf($freezeConfig);
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 1: Sample all priority definitions
  ##################################################################################################
  conf_process::Log("# Phase 1: Sampling priority information from config files...");
  if(defined($PtHash->{SIGNALS}->{SIGNALS_PRIORITY}))
  {
    foreach $loop (@{$PtHash->{SIGNALS}->{SIGNALS_PRIORITY}})
    {
      #Add all priorities to a list
      $temp = $PtCtrl->AddPrio($loop);
      Debug("Return value when setting prio for " . $loop->{FileRef} . " was: " . $temp);
      if($temp > 0)
      {
        if($temp == 3)
        {
          #A conflict regarding the priorisation occured. Signals can't figure out what
          #Signals will be higher prior and therefore no signals information can't be created
          #Check which files do have the same information and display them
          signals_std_process::Exit
          ( ">> Error!!!!!!!!!!!!!!!!\n".
            ">> The execution of " . WhoAmI() . " was stopped because more than two\n" .
            ">> files were configured with the same priority > 0.\n".
            ">> This is not allowed as the priority selects multiple configured signals\n".
            ">> and Signals is therefore no longer able to generate correct signals ".
            "information.\n".
            ">> Please check which of those two files carries the correct priority ".
            "information and correct the other one:\n".
            ">> " . $loop->{FileRef} . "\n".
            ">> " . $PtCtrl->GetFileByPrio($loop->{SIGNALS_PRIORITY_VALUE}->{content}) . "\n");
        }
      }
    }
  }
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 1.5: Read the master configuration
  ##################################################################################################
  conf_process::Log("# Pase 1.5: Reading the master configuration...");
  if(exists($PtHash->{SIGNALS}->{SIGNALS_MASTER}))
  {
    Debug("Master configuration exists, checking for validity...");
    $PtMaster = $PtHash->{SIGNALS}->{SIGNALS_MASTER};
    bless $PtMaster, "signals_masterconf";

    Debug("  Checking if the switch off mechanism is used...");
    if($PtMaster->SwitchOff_GetUsage() == 1)
    {
      #Check if the configuration is valid
      if($PtMaster->SwitchOff_CheckValidity() == 1)
      {
        Debug("SwitchOff configuration valid...");
        if($PtCtrl->GetPrio($PtMaster->SwitchOff_GetConfigFile()) == signals_constants->SIGNALS_PRIOMAXVALUE)
        {
          $PtCtrl->SwitchOff_SetUsage(1);
          $PtCtrl->SwitchOff_SetConfFile($PtMaster->SwitchOff_GetConfigFile());
          my  $temp = $PtMaster->SwitchOff_GetSignalList();
          #Add all Signals in the switchoff list to the control hash
          foreach $loop (keys %{$temp})
          {
            $PtCtrl->SwitchOff_AddSignal($loop);
          }
          Debug("SwitchOff configuration done in PRIO HIGH file!!");
        }
        else
        {
          #Prio of switch off configuration file was less than "high"
          $PtCtrl->SwitchOff_SetUsage(0);
          $PtCtrl->SwitchOff_AddWarning(signals_constants->SWITCHOFF_LOWPRIO);
          Debug("Prio of switch off file was too low...");
        }
      }
      else
      {
        #Switch off configuration was invalid
        $PtCtrl->SwitchOff_SetUsage(0);
        $PtCtrl->SwitchOff_AddWarning(signals_constants->SWITCHOFF_INVALID);
        Debug("SwitchOff configuration invalid or not existant...");
      }
    }
    else
    {
      #Store the information that the switch off mechanism isn't used
      $PtCtrl->SwitchOff_SetUsage(0);
    }
  }
  else
  {
    #Store the information that the switch off mechanism isn't used
    $PtCtrl->SwitchOff_SetUsage(0);
  }
  conf_process::Log("...done");

  ##################################################################################################
  # Phase 2: Sample all external compu-methods
  ##################################################################################################
  conf_process::Log("# Phase 2: Sampling external defined compu methods...");
  if(defined($PtHash->{SIGNALS}->{SIGNALS_COMPUMETHODS}))
  {
    my  $compuTemp;
    my  $prio;
    my  $appl;
    my  $RealFactor;
    foreach $loop (@{$PtHash->{SIGNALS}->{SIGNALS_COMPUMETHODS}->{SIGNALS_COMPUMETHOD}})
    {
      $prio = $PtCtrl->GetPrio($loop->{FileRef});
      #Set default value for the applicable switch if not defined yet
      if(!defined($loop->{SIGNALS_COMPUMETHOD_APPLICABLE}->{content}))
      {
        #Application switch isn't defined at all...
        $appl = 0;
      }
      elsif($loop->{SIGNALS_COMPUMETHOD_APPLICABLE}->{content} eq "")
      {
        #Application switch is defined but empty
        $appl = 0;
      }
      else
      {
        #Application switch is given - let's see what it is set to...
        $appl = $loop->{SIGNALS_COMPUMETHOD_APPLICABLE}->{content};
        if(uc($appl) eq "YES")
        {
          $appl = 1;
        }
        elsif(uc($appl) eq "NO")
        {
          $appl = 0;
        }
        else
        {
          $appl = 0;
        }
      }

      #Add the compu method to the ctrl list
      if(exists($loop->{SIGNALS_COMPUMETHOD_LIN_PHYS2INT}))
      {
        $compuTemp = signals_conversion->New(
            NAME        =>  $loop->{SIGNALS_COMPUMETHOD_NAME}->{content},
            COMPNAME    =>  $loop->{Module},
            FILE        =>  $loop->{FileRef},
            TYPE        =>  signals_constants->SIGNALS_CONVTYPE_LINPHYS,
            APPL        =>  $appl,
            DESC        =>  $loop->{SIGNALS_COMPUMETHOD_DESC}->{content},
            VAL_B       =>  $loop->{SIGNALS_COMPUMETHOD_LIN_PHYS2INT}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_B}->{content},
            VAL_C       =>  $loop->{SIGNALS_COMPUMETHOD_LIN_PHYS2INT}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_C}->{content},
            VAL_E       =>  $loop->{SIGNALS_COMPUMETHOD_LIN_PHYS2INT}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_E}->{content},
            VAL_F       =>  $loop->{SIGNALS_COMPUMETHOD_LIN_PHYS2INT}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_F}->{content},
            EXTERN      =>  1,
            PRIO        =>  $prio,
            USED        =>  1,
                                                );
        $result = $PtCtrl->AddConv($compuTemp);
      }
      elsif(exists($loop->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}))
      {
        my  @temp;
        if(defined($loop->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content}))
        {
            # In the next If statement an addition check for numerical value of "zero" is added to avoid a configuration like 0.0
            if(($loop->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content}) == 0)
            {
                # The factor cannot be configured to zero. Break the build
                #This build break is created to avoid a check for factor==zero in the c files when converting to internal representations (Signals_ConvertToIntAdvanced).
                #If this check is removed here then the check for factor==zero has to done in the C-files.
                signals_std_process::Exit(
                                               "The factor cannot be configured as zero.\n".
                                               "Currenly no use-case of such a configuration is seen.\n".
                                               "Please check the configuration of " . $loop->{SIGNALS_COMPUMETHOD_NAME}->{content}." in ".$loop->{FileRef}
                                         );
            }
        }
        if(defined($loop->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                          {SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM}->
                          {content}))
        {
          #A norm value is given, no need to do the factor/norm calculate
          @temp = (
                    $loop->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                    {SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content},
                    $loop->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                    {SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM}->{content},
                  );
                  
          $RealFactor   =  ($loop->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                    {SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content}) / (2 ** ($loop->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                    {SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM}->{content})) ;
        }
        else
        {
          #No norm is given, factor is float, calculate integer factor/norm
          @temp = signals_conversion->GetFacNorm($loop->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                                                    {SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->
                                                    {content});
          $RealFactor   =   ($loop->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                    {SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content});                                       
                                                    
        }
        # When ever there is a compu method of type Lin, push two hashes for integer and floating signals.
        
        #for integer signals
        
        # First Make sure that the factor, Offset and Norm are within Limits.
        my $conversion_comment = "";
        $temp[0] = signals_common::Limit_Value($temp[0],"FACTOR", \$conversion_comment,"");
        $temp[1] = signals_common::Limit_Value($temp[1],"NORM", \$conversion_comment,"");
        
        $compuTemp = signals_conversion->New(
            NAME        =>  $loop->{SIGNALS_COMPUMETHOD_NAME}->{content},
            COMPNAME    =>  $loop->{Module},
            FILE        =>  $loop->{FileRef},
            TYPE        =>  signals_constants->SIGNALS_CONVTYPE_LIN,
            APPL        =>  $appl,
            DESC        =>  $loop->{SIGNALS_COMPUMETHOD_DESC}->{content},
            REALFACTOR  =>  $RealFactor,
            FACTOR      =>  $temp[0],
            NORM        =>  $temp[1], 
            # the Offset value is truncated!
            OFFSET      =>  signals_common::Limit_Value(($loop->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET}->{content}),"OFFSET",\$conversion_comment,""),
            EXTERN      =>  1,
            PRIO        =>  $prio,
            USED        =>  0,
                                            );
        $result = $PtCtrl->AddConv($compuTemp);
        
        #Add warning if any to the Compu-Method
        $PtCtrl->SetWarningToConv($loop->{SIGNALS_COMPUMETHOD_NAME}->{content},$conversion_comment);
        
        #for float signals
        # Create a duplicate only if the conversion is non-applicable. For applicable conversions, the conversion of type SIGNALS_CONVTYPE_LIN will be linked.
        if ($appl != 1)
        {
            $compuTemp = signals_conversion->New(
                NAME        =>  $loop->{SIGNALS_COMPUMETHOD_NAME}->{content}."_FOR_FLOAT",
                COMPNAME    =>  "Signals_std",
                FILE        =>  "This compu method is pushed from Signal Scripts for floating signals.",
                TYPE        =>  signals_constants->SIGNALS_CONVTYPE_REAL_LIN,
                APPL        =>  0,
                DESC        =>  $loop->{SIGNALS_COMPUMETHOD_DESC}->{content},
                REALFACTOR  =>  $RealFactor,
                FACTOR      =>  $temp[0],
                NORM        =>  $temp[1],
                OFFSET      =>  $loop->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET}->{content},
                EXTERN      =>  1,
                PRIO        =>  $prio,
                USED        =>  0,
                                                );
                $result = $PtCtrl->AddConv($compuTemp);
        }
        # No warning are added for Real Linear compu methods
      }
      elsif(exists($loop->{SIGNALS_COMPUMETHOD_BIN}))
      {
        $compuTemp = signals_conversion->New(
            NAME        =>  $loop->{SIGNALS_COMPUMETHOD_NAME}->{content},
            COMPNAME    =>  $loop->{Module},
            FILE        =>  $loop->{FileRef},
            TYPE        =>  signals_constants->SIGNALS_CONVTYPE_BIN,
            APPL        =>  $appl,
            DESC        =>  $loop->{SIGNALS_COMPUMETHOD_DESC}->{content},
            STARTPOS    =>  $loop->{SIGNALS_COMPUMETHOD_BIN}->{SIGNALS_BITFIELD_STARTPOS}->{content},
            LENGTH      =>  $loop->{SIGNALS_COMPUMETHOD_BIN}->{SIGNALS_BITFIELD_LENGTH}->{content},
            EXTERN      =>  1,
            PRIO        =>  $prio,
            USED        =>  1,
                                            );
        $result = $PtCtrl->AddConv($compuTemp);
      }
      else
      {
        #Wrong type of Cm was given, CM won't be stored at all...
        $PtCtrl->AddConvUnused($loop->{SIGNALS_COMPUMETHOD_NAME}->{content},
                               signals_constants->SIGNALS_CONV_MISS_TYPE,);
      }
    }
  }
  conf_process::Log("# ...done");
  ##################################################################################################
  # Phase 2a: Error handling. If errors occured so far, regarding the external compu method,
  # Signals will be ended
  ##################################################################################################
  conf_process::Log("# Phase 2a: Error handling for external compumethods...");
  ErrorHandling($PtCtrl);
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 3: Check whether a "general" section exists and which switches are set
  ##################################################################################################
  conf_process::Log("# Phase 3: Checking for the general section...");
  if(defined($PtHash->{SIGNALS}->{SIGNALS_GENERAL}))
  {
    Debug("SIGNALS_GENERAL section exists...");
    ################################################################################################
    # Handling of mapping tables/functions for signal number conversion (internal to external)
    ################################################################################################
    if(defined($PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{SIGNALS_USE_SIGNUMCONVERT_INT2EXT}))
    {
      if(uc($PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{SIGNALS_USE_SIGNUMCONVERT_INT2EXT}->{content}) eq "YES")
      {
        $PtCtrl->SetSwitch_SigNumConv_Int2Ext(1);
        Debug("Switching on SIGNUMCONVERT_INT2EXT");
      }
      else
      {
        $PtCtrl->SetSwitch_SigNumConv_Int2Ext(0);
        Debug("Switching off SIGNUMCONVERT_INT2EXT");
      }
    }

    ################################################################################################
    # Handling of mapping tables/functions for signal number conversion (external to internal)
    ################################################################################################
    if(defined($PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{SIGNALS_USE_SIGNUMCONVERT_EXT2INT}))
    {
      if(uc($PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{SIGNALS_USE_SIGNUMCONVERT_EXT2INT}->{content})
         eq "YES")
      {
        $PtCtrl->SetSwitch_SigNumConv_Ext2Int(1);
        Debug("Switching on SIGNUMCONVERT_EXT2INT");
      }
      else
      {
        $PtCtrl->SetSwitch_SigNumConv_Ext2Int(0);
        Debug("Switching off SIGNUMCONVERT_EXT2INT");
      }
    }
    ################################################################################################
    # Handling of PID array length adjustment in project.
    # This section is for sampling and checking the configuration data, only Setting the configured
    # values will be done later on as a possible relative setting can be done only after the "real"
    # size of the arrays has been calculated.
    ################################################################################################
    if(defined($PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{SIGNALS_PID_ARRAY}))
    {
      my  $req =  signals_std_pidarrayconf->New();

      #Get root element for better access of content
      my  $pidArray = $PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{SIGNALS_PID_ARRAY};
      #Check which type of PID array configuration is chosen in the project
      #Handle validity and priorisation of absolute <-> relative
      my  $tmpConfPres = {
                          present   =>  {},   #List of all present configuration items
                          valid     =>  {},   #List of all valid configuration items
                          invalid   =>  {},   #List of all invalid configuration items
                         };
      #Check if absolute and relative configuration are present and valid
      #Loop absolute and relative items
      foreach my $skey (qw(ABSOLUTE RELATIVE)) #Loop short key only
      {
        #Build long key, i.e. DTD element name
        my  $key  = "SIGNALS_PID_ARRAY_LENGTH_" . $skey;
        Debug("Checking PID array configuration for type: " . $key);
        #Check for existance of this element
        if(defined($pidArray->{$key}) and defined($pidArray->{$key}{content}))
        {
          #Note the existance
          $tmpConfPres->{present}{$skey} = "";
          #Check for validity
          if(
              signals_conf_basetypes::IsValid("VI", $pidArray->{$key},
                                              {
                                                "limlow"  =>  1,
                                                "limhigh" =>  255,
                                              }
                                             )
            )
          {
            #Configuration present and valid
            $tmpConfPres->{valid}{$skey} = $pidArray->{$key}{content};
          }
          else
          {
            #Configuration present but invalid
            $tmpConfPres->{invalid}{$skey} = "";
          }
        }
      }
      #At this stage, all configured elements are being checked and memorised
      #Now check if there is a conflict between absolute and relative configuration type
      my  $type2Store = undef;    #Placeholder to remember which type is being used in the end

      #Check how many elements were in the configuration. 0 or 1 is good, 2 is bad ;)
      if(scalar(keys(%{$tmpConfPres->{present}})) == 0)
      {
        #No PID array length configuration present at all
      }
      elsif(scalar(keys(%{$tmpConfPres->{present}})) == 1)
      {
        #Only one PID array length configuration present
        my  @lst = keys(%{$tmpConfPres->{present}});
        $type2Store = $lst[0];
        if(!defined($tmpConfPres->{valid}{$type2Store}))
        {
          #Only one element is there, check if it's valid, also.
          my  $tmp = "SIGNALS_PID_ARRAY_LENGTH_" . $type2Store;
          #Create and store a warning that the configured value was invalid
          $req->Warn
                   (
                    signals_std_log->New
                    (
                      {
                        message =>  "Project configuration for length of OBD PID array was " .
                                    "found using SIGNALS_PID_ARRAY_LENGTH_" . $type2Store .
                                    " but the configured value was invalid or out of " .
                                    "range[1...255].\nArray length will be set to ".
                                    "the necessary calculated size.\n",
                        type    =>  "warning",
                        fileref =>  $PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{SIGNALS_PID_ARRAY}{$tmp}{fileref},
                        elmtype =>  $tmp,
                        elmname =>  "",
                      }
                    )
                   );
          $type2Store = undef;
        }
      }
      elsif(scalar(keys(%{$tmpConfPres->{present}})) == 2)
      {
        #Conflict: Two PID array length configurations present
        $req->Warn
                 (
                  signals_std_log->New
                  (
                    {
                      message =>  "Project configuration for length of OBD PID array did include ".
                                  "absolute and relative adjustment of length which is not ".
                                  "allowed as absolute and relative setting are exclusive\n" .
                                  "The array length will be set to the required calculated length.\n",
                      type    =>  "warning",
                      fileref =>  $PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{SIGNALS_PID_ARRAY}{fileref},
                      elmtype =>  "SIGNALS_PID_ARRAY/SIGNALS_PID_ARRAY_LENGTH_ABSOLUTE|SIGNALS_PID_ARRAY_LENGTH_RELATIVE",
                      elmname =>  "",
                    }
                  )
                 );
      }
      else
      {
        #Must not happen as calculation will lead to a value 0-2
      }
      #Store the request for later usage in the ctrl hash
      if(defined($type2Store))
      {
        $req->SetValid(1);
        $req->SetType($type2Store);
        $req->SetValue($tmpConfPres->{valid}{$type2Store});
        $req->SetFileRef($PtHash->{SIGNALS}->{SIGNALS_GENERAL}->{SIGNALS_PID_ARRAY}{"SIGNALS_PID_ARRAY_LENGTH_" . $type2Store}{fileref});
      }
      else
      {
        $req->SetValid(0);
      }
      #Store the request
      $PtCtrl->StorePIDArrayRequest($req);
    }
  }
  conf_process::Log("# ...done");
  ##################################################################################################
  # Phase 3a: Check for uIDs
  ##################################################################################################
  conf_process::Log("# Phase 3a: Checking for uID configuration...");
  if(defined($PtHash->{SIGNALS}->{SIGNALS_UID_CONF}))
  {
    #uID is configured, check if the usage is switched on and sample all uIDs
    if(defined($PtHash->{SIGNALS}->{SIGNALS_UID_CONF}->{SIGNALS_UID_USEUID}->{content}) and
       uc($PtHash->{SIGNALS}->{SIGNALS_UID_CONF}->{SIGNALS_UID_USEUID}->{content}) eq "YES"
      )
    {

      my  $uidSignal;
      #uID usage is switched on
      $PtCtrl->UID_SetUsage(1);
      $PtCtrl->UID_SetFile($PtHash->{SIGNALS}->{SIGNALS_UID_CONF}->{FileRef});
      #Sample all uIDs
      foreach $uidSignal (@{$PtHash->{SIGNALS}->{SIGNALS_UID_CONF}->{SIGNALS_UID_LIST}->{SIGNALS_UID_SIGNAL}})
      {
        $PtCtrl->UID_AddSignal(
                                $uidSignal->{SIGNALS_UID_SIGNAME}->{content},
                                $uidSignal->{SIGNALS_UID_VALUE}->{content},
                              );
      }
    }
    else
    {
      #uID usage is switched of
      $PtCtrl->UID_SetUsage(0);
    }
  }
  else
  {
    #uID is not configured
    $PtCtrl->UID_SetUsage(0);
  }
  conf_process::Log("# ...done");
  ##################################################################################################
  # Phase 4:  Sampling of all valid messages that were configured
  #           Messages, that have errors will be discarded
  #           We'll end up with a list of all messages that are valid, sorted by signal name
  #           which makes assigning message and implementation later on much easier.
  ##################################################################################################
  conf_process::Log("# Phase 4: Sampling all ECU variable configurations...");
  my $flag = 0 ; #a flag to check whether _bit signals are configured.
  foreach $message (@{$PtHash->{SIGNALS}->{SIGNALS_ECU_VARIABLE}})
  {
    #At the beginning, everything is FINE
    $messNoConf = signals_constants->SIGNALS_MESS_FINE;

    #First, do some checks:
    # - A label must be given
    # - The message name must not have any special characters
    # - The datatype must be available and valid
    if(!defined($message->{SIGNALS_SIGNAME}->{content}) or
                $message->{SIGNALS_SIGNAME}->{content} eq ""
      )
    {
      $messNoConf = signals_constants->SIGNALS_NOMESS_NOSIGNAME;
      Debug("Found a message without a name");
    }
    else
    {
      Debug("Checking message: " . $message->{SIGNALS_SIGNAME}->{content});
      #Also, clean the name...
      $message->{SIGNALS_SIGNAME}->{content} = Clean($message->{SIGNALS_SIGNAME}->{content});

      if(!exists($message->{SIGNALS_LABEL}->{content}) or
                 $message->{SIGNALS_LABEL}->{content} eq ""
        )
      {
        #Label name doesn't exist at all
        $messNoConf = signals_constants->SIGNALS_NOMESS_NO_LABEL;
      }
      else
      {
        #Label name exists and is not empty -> check for special characters
        if($message->{SIGNALS_LABEL}->{content} =~ /[äöüÄÖÜ\?\/\\\*\+\-]/)
        {
          #Special characters in the message name - discard this message
          $messNoConf = signals_constants->SIGNALS_NOMESS_SPECIAL_CHARACTER;
        }
        #Clean the label...
        $message->{SIGNALS_LABEL}->{content} = Clean($message->{SIGNALS_LABEL}->{content});
      }

      if(defined($message->{SIGNALS_DATATYPE}->{content}))
      {
        #A data type is given, now check if it's valid...
        #Clean data type
        $message->{SIGNALS_DATATYPE}->{content} = Clean($message->{SIGNALS_DATATYPE}->{content});

        #Check for a valid datatype
        if(signals_generator::MapDataType($message->{SIGNALS_DATATYPE}->{content}) eq "NOTVALID")
        {
          #No valid datatype given - discard this message
          $messNoConf = signals_constants->SIGNALS_NOMESS_DATATYPE;
        }
      }
      else
      {
        #No datatype given - discard this message
        $messNoConf = signals_constants->SIGNALS_NOMESS_DATATYPE;
      }
    }

    #Finally: storage of the message
    if($messNoConf eq signals_constants->SIGNALS_MESS_FINE)
    {
      if(($message->{SIGNALS_SIGNAME}->{content} eq "Signals_Default") && ($PtCtrl->GetPrioFilter( ) == 1))
      {
        $message->{PRIO} = signals_constants->SIGNALS_PRIOMAP->{MEDIUM};
      }
      else
      {
        $message->{PRIO} = $PtCtrl->GetPrio($message->{FileRef});
      }

      #Everything is fine with this message, now store it under it's signal name
      if($PtCtrl->CTRL_MessAdd($message) == -1)
      {
        #Exactly the same message under the same signal name was configured before...
        #HUGE error!!!!! No chance to continue...

        #Get the message that was configured already for reporting the file
        $temp = $PtCtrl->CTRL_MessGet($message->{SIGNALS_SIGNAME}->{content});

        signals_std_process::Exit( "There are two <SIGNALS_ECU_VARIABLE> that are configured with " .
                            "the same signal name:\n".
                            "  Signal name: " . $message->{SIGNALS_SIGNAME}->{content} . " " .
                            "label name: " . $message->{SIGNALS_LABEL}->{content} . "\n" .
                            "  Configured in file: \n" .
                            "  " . $message->{FileRef} . " and\n" .
                            "  " .$temp->{FileRef} . "\n"
                          )
      }

      if($message->{SIGNALS_DATATYPE}->{content} eq "_bit")
      {
         $flag = 1; # _bit signal is configured .
      }
    }
    else
    {
      #There seemed to be an error with this message -> put it into the error list
      $PtCtrl->CTRL_MessAddUnused($message, $messNoConf);
      #Error for discarding is a missing Signal name, so this shouldn't be reported
      if($messNoConf ne signals_constants->SIGNALS_NOMESS_NOSIGNAME)
      {
        conf_process::Log("# >> Discarded ECU variable: " .
                          $message->{SIGNALS_SIGNAME}->{content});
      }
      else
      {
        #Error for discarding is a missing Signal name, so this shouldn't be reported
        conf_process::Log("# >> Discarded ECU variable which is missing it's name in file " .
                          $message->{FileRef}
                         );
      }
    }
  }
  if($flag == 1)
  {
    $PtCtrl->SetSignalsFeature('SIGNALS_BIT_DATATYPE_SUPPORTED','YES','Support for _bit datatype in Signals');
  }
  else
  {
    $PtCtrl->SetSignalsFeature('SIGNALS_BIT_DATATYPE_SUPPORTED','NO','Support for _bit datatype in Signals');
  }
  conf_process::Log("# ...done");
  ##################################################################################################
  # Phase 5:  Sampling of all valid implementations that were configured
  #           Implementations that have errors will be discarded
  #           We'll end with a list of all valid implementations, sorted by signal name
  ##################################################################################################
  conf_process::Log("# Phase 5: Sampling all implementation configurations...");
  foreach $impl (@{$PtHash->{SIGNALS}->{SIGNALS_IMPLEMENT}})
  {
    #Make the implementation an object of signals_std_conf_implement, so that access functions
    #can be used.
    bless($impl, "signals_std_conf_implement");

    #At the beginning, everything is fine...
    $implNoConf = signals_constants->SIGNALS_IMPL_FINE;

    if(!exists($impl->{SIGNALS_SIGNAME}->{content})
       or !defined($impl->{SIGNALS_SIGNAME}->{content})
      )
    {
      $implNoConf = signals_constants->SIGNALS_NOIMPL_NOSIGNAME;
      Debug("Implementation found without a name");
    }
    else
    {

      ##############################################################################################
      # Freeze configuration handling of the implementation
      ##############################################################################################
      if($freezeConfig->ExistsFreezeSignal($impl->{SIGNALS_SIGNAME}->{content}))
      {
        #Note, the OBD relevance is checked already at this stage, as the freeze configuration
        #needs to be handled right here. As reconfiguration of OBD Signals isn't allowed, this
        #relevance need to be checked here, although it is done later, too.

        ############################################################################################
        #hmn2fe:  This is the code that needs to be changed for DiaBas.1.12.0 - when Freeze config
        #         for OBD Signals is needed for SDGs, also
        ############################################################################################
        if($impl->IsOBDRelevant())
        {
          #Do a hard exit
          signals_std_process::Exit("Error in freeze configuration. Signal " .
                                    $impl->{SIGNALS_SIGNAME}->{content} . " is OBD relevant " .
                                    "and therefore not allowed to be reconfigured by the freeze ".
                                    "configuration."
                                   );
        }
        #Freeze configuration exists... Fetch freeze Signal and copy the parameters to the
        #implementation
        my  $freezeSig  = $freezeConfig->GetFreezeSignal($impl->{SIGNALS_SIGNAME}->{content});
        my  @report     = ();
        if(!$freezeSig->CopyFreezeParameters($impl, \@report))
        {
          conf_process::Log("Copying the freeze parameters for Signal " .
                            $impl->{SIGNALS_SIGNAME}->{content} . " failed, please check ".
                            "details in signals_report.txt\n");
          #Add all faults that lead to the failure to the report list in the freeze configuration
          #object
          $freezeConfig->AddFaultyTransfer($impl->{SIGNALS_SIGNAME}->{content}, \@report);
        }
      }

      Debug("Checking implementation: " . $impl->{SIGNALS_SIGNAME}->{content});
      #Clean the signal name
      $impl->{SIGNALS_SIGNAME}->{content} = Clean($impl->{SIGNALS_SIGNAME}->{content});

      #At least, a signal name is there. A good base to continue...
      #Check the physical representation
      $implNoConf = CheckPhysical($impl);

      if($implNoConf eq signals_constants->SIGNALS_IMPL_FINE)
      {
        #Other errors that will lead to a non configuration
        if(!defined($impl->{SIGNALS_STANDARDISATION}))
        {
          #No standardisation is given
          $implNoConf = signals_constants->SIGNALS_NOIMPL_NOSTANDARD;
        }
        else
        {
          #At least one standardisation is given...
          if($#{$impl->{SIGNALS_STANDARDISATION}} == 0)
          {
            #Only one standardisation is given -> make a copy of it
            $scaleSetTemp = Storable::dclone(\%{@{$impl->{SIGNALS_STANDARDISATION}}[0]});
            $scaleSetTemp->{SIGNALS_STANDARDISATION_TYPE}->{content} =
                            $MapStd->{$scaleSetTemp->{SIGNALS_STANDARDISATION_TYPE}->{content}};
            $scaleSetTemp->{SIGNALS_STANDARDISATION_ISCLONE} = 'YES';
            push @{$impl->{SIGNALS_STANDARDISATION}}, $scaleSetTemp;
          }

          #Now check whether the standardisations are valid...
          foreach $standard (@{$impl->{SIGNALS_STANDARDISATION}})
          {
            $temp = CheckStandard($standard, $PtCtrl, $impl->{SIGNALS_SIGNAME}->{content});
            if($temp ne signals_constants->SIGNALS_IMPL_FINE)
            {
              $implNoConf = $temp;
            }
          }
        }
      }
    }

    #No, let's store the implementation
    if($implNoConf eq signals_constants->SIGNALS_IMPL_FINE)
    {
      #Add the priority to the signal
      if(($PtCtrl->GetPrioFilter( ) == 1  )   &&
         defined($message->{SIGNALS_SIGNAME})   &&
         ($message->{SIGNALS_SIGNAME}->{content} eq "Signals_Default" )
        )
      {
        $impl->{PRIO} = signals_constants->SIGNALS_PRIOMAP->{MEDIUM};
      }
      else
      {
        $impl->{PRIO} = $PtCtrl->GetPrio($impl->{FileRef});
      }

      $PtCtrl->CTRL_ImplAdd($impl);
    }
    else
    {
      #There seemed to be an error with this message -> put it into the error list
      $PtCtrl->CTRL_ImplAddUnused($impl, $implNoConf);
      #For logging, check the existance of the Signal name, first
      if($implNoConf ne signals_constants->SIGNALS_NOIMPL_NOSIGNAME)
      {
        conf_process::Log("# >> Discarded implementation: " . $impl->{SIGNALS_SIGNAME}->{content});
      }
      else
      {
        #Error for discarding is a missing Signal name, so this shouldn't be reported
        conf_process::Log("# >> Discarded implementation which is missing it's name in file " .
                          $impl->{FileRef}
                         );
      }
    }
  }
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 6:  Now compare the two lists that were created in phase 1 and phase 2.
  #           All signals that have valid messages and implementation will be created from now.
  #           All implementation that don't have a correspnding message will be discarded
  #           All messages that don't have a corresponding implementation will be discarded
  ##################################################################################################
  conf_process::Log("# Phase 6: Checking implementations for messages...");
  my $float_enable = 0;
  foreach $sigName (keys %{$PtCtrl->CTRL_ImplGetSigNames})
  {
    if($PtCtrl->SwitchOff_CheckSignal($sigName) == 0)
    {
      $sigNotUsed = 0;
      #Get the implementation(the one with the highest priority, in case it is configured more than
      #once
      $impl = $PtCtrl->CTRL_ImplGet($sigName);
      if(!exists($impl->{ERROR}))
      {
        Debug("Checking Signal: " . $sigName);
        #Now, check if the list of messages does also contain this signalname
        if($PtCtrl->CTRL_MessExistsSigName($sigName))
          {
            #Get the message
            $message = $PtCtrl->CTRL_MessGet($sigName);

            #Now, combine the information into a new signal...
            #Create new hash element for each message
            $PtSignalHash = signals_element->New
                            (
                              SIGNAME           =>  $sigName,
                              DESC              =>  Clean($message->{DESC}->{content}),
                              LABEL             =>  Clean($message->{SIGNALS_LABEL}->{content}),
                              DATATYPE          =>  Clean($message->{SIGNALS_DATATYPE}->{content}),
                              DIAP              =>  signals_constants->SIGNALS_DIAP_NO,
                              IMPLEMENTATION    =>  signals_constants->SIGNALS_IMPLEMENT_NO,
                              MESSAGE_UNIQUENESS=>  'YES',
                              SUPPORT_SIGNED    =>  0,
                              FILEREF           =>  {
                                                      MESSAGE         =>  $message->{FileRef},
                                                      IMPLEMENTATION  =>  $impl->{FileRef},
                                                    },
                              COMPNAME          => $impl->{Module},
                            );
          #Check if the freeze configuration possible discards the Signal. If yes, the Signal
          #will be discarded and the further execution will be stopped.
          #Else, the Signal will be processed as usual
          #Signals that will be excluded from being discarded are:
          #-Signals_Default
          #-All OBD Signals
          if(
              ($PtSignalHash->GetName() ne "Signals_Default") and
              ($impl->IsOBDRelevant() != 1) and
              ($freezeConfig->IsDiscardSignal($PtSignalHash->GetName()) == 1)
            )
          {
            #Store the Signal in the list of not used due to project usecase OEM and not being
            #present in the freeze configuration
            $freezeConfig->AddSignalUnusedInProject($sigName, $impl->{FileRef});
          }
          else
          {
            #First, check for a possible freeze configuration, the information that a freeze
            #configuration has happened needs to be stored
            if( defined($impl->{freeze}) and
                defined($impl->{freeze}{isfreezeconfig}) and
                $impl->{freeze}{isfreezeconfig} == 1
              )
            {
              #Transfer all necessary infos to the Signal
              $PtSignalHash->SetFreezeConfig(
                                              $impl->{freeze}{paramfreezeconfig},
                                              $impl->{freeze}{fileref}
                                            );
            }

            ##########################################################################################
            # Check for support of signed values
            # In case the value is given in the configuration and it is set to YES,
            # the support of signed values is switched on.
            ##########################################################################################
            if(defined($impl->{SIGNALS_SUPPORTSIGNEDVALUES}->{content}))
            {
              if(uc($impl->{SIGNALS_SUPPORTSIGNEDVALUES}->{content}) eq "YES")
              {
                $PtSignalHash->SetSupportSigned(1);
              }
              else
              {
                $PtSignalHash->SetSupportSigned(0);
              }
            }
            else
            {
              $PtSignalHash->SetSupportSigned(0);
            }

            ##########################################################################################
            # Check for a PID number
            ##########################################################################################
            #Only check the PID configuration in case the central configuration is not used
            if(defined($impl->{SIGNALS_PID}))
            {
              if(signals_conf_basetypes::IsValid
                 ( "VI", $impl->{SIGNALS_PID},
                  {
                    #Plus 1 in this case, as PID$0 is reserved
                    limlow  => (signals_constants->SIGNALS_CONSTRAINT_MODE1PIDARRAY_LOWERLIMIT + 1),
                    limhigh => (signals_constants->SIGNALS_CONSTRAINT_MODE1PIDARRAY_UPPERLIMIT),
                  }
                 )
                )
              {
                if(
                    ($PtCtrl->GetISOConfPresence() == 1) and
                    (!$isoConf->ExistsPID(Clean($impl->{SIGNALS_PID}{content})))
                  )
                {
                  #PID is not supported in OBD structure, exit SWB
                  signals_std_process::Exit
                  (
                      "Signal \"" . $sigName . "\" in file\n" .  $impl->{FileRef} . "\n" .
                      "was configured to be part of PID\$" . Dez2Hex($impl->{SIGNALS_PID}{content}).
                      ", but this PID is not supported by " . $isoConf->GetSpecType() . " norm."
                  );

                }
                else
                {
                  #Signal seems to have a PID and this is supported by OBD structure
                    
                  $PtSignalHash->SetPID($impl->{SIGNALS_PID}->{content});

                  #Check for databyte configuration
                  $impl->{SIGNALS_PID_DATABYTE}{content} = Clean($impl->{SIGNALS_PID_DATABYTE}{content});
                  if(signals_std_pidctrl_common::IsValidDataByte($impl->{SIGNALS_PID_DATABYTE}{content}))
                  {
                    #Store the databyte and implementation type as absolute
                    $PtSignalHash->SetPIDDatabyte(uc($impl->{SIGNALS_PID_DATABYTE}->{content}));
                    $PtSignalHash->SetPIDImplementation(signals_constants->PIDIMPLTYPE_ABS);

                    #Check for bit splitting
                    if(signals_conf_basetypes::IsValid("VI", $impl->{SIGNALS_PID_BITSAMPLE_BITPOS}))
                    {
                      #Found a valid bit position
                      my $datatype = $PtSignalHash->{'DATATYPE'};
                      if($datatype eq "real32")
                      {
                        signals_std_process::Exit
                            (
                                "Float Signals are not allowed to have SIGNALS_PID_BITSAMPLE_BITPOS configuration:\n".
                                " The MCSP feature is not provided to Signals of type float.\n  ".
                                "Please check the configuration of " . $sigName . " in the ".
                                "following file:\n  " . $impl->{FileRef} . "\n"
                            );
                      }
                      $PtSignalHash->SetPIDBitPos($impl->{SIGNALS_PID_BITSAMPLE_BITPOS}{content});
                      $PtSignalHash->SetBCCandidate(1);
                    }
                    else
                    {
                      #Found an invalid bit position
                      $PtSignalHash->SetPIDBitPos(0);
                      $PtSignalHash->SetBCCandidate(0);
                    }

                  }
                  else
                  {
                    #No databyte configuration, perhaps index configuration??
                    if( defined($impl->{SIGNALS_PID_IDX}) and
                        defined($impl->{SIGNALS_PID_IDX}{content}) and
                        $impl->{SIGNALS_PID_IDX}{content} ne ""
                      )
                    {
                      #Relative addressing is being used...
                      if($PtCtrl->OBDConfig_GetSupportRelativeAddressing() == 1)
                      {
                        ############################################################################
                        #Relative addressing is supported, check for validity
                        ############################################################################

                        #Check if the index is present, valid, not empty and do the needfull...
                        if(
                            signals_conf_basetypes::IsValid
                            (
                              "VI",$impl->{SIGNALS_PID_IDX},
                              {
                                limlow  => (signals_constants->SIGNALS_CONSTRAINT_MODE1PIDIDX_LOWERLIMIT),
                                limhigh => (signals_constants->SIGNALS_CONSTRAINT_MODE1PIDIDX_UPPERLIMIT),
                              }
                            )
                          )
                        {
                          #Store the index as it's proper
                          $PtSignalHash->SetPIDIdx($impl->{SIGNALS_PID_IDX}->{content});
                        }
                        else
                        {
                          #Index out of range, remove PID configuration totally as it would mess
                          #with others. (Setting the index to the default value would mean that
                          #this Signal occupies the first position in the PID, whereby possibly
                          #an other Signal is meant to be placed there.)
                          $PtSignalHash->SetPID(-1);
                          $PtSignalHash->SetPIDIdx(-1);
                          $PtSignalHash->Warning( "OBD configuration removed as the given index " .
                                                  "was out of range [" .
                                                  signals_constants->SIGNALS_CONSTRAINT_MODE1PIDIDX_LOWERLIMIT .
                                                  "..." .
                                                  signals_constants->SIGNALS_CONSTRAINT_MODE1PIDIDX_UPPERLIMIT .
                                                  "]. The OBD configuration ".
                                                  "was therefore considered being invalid."
                                                );
                        }
                        #In any cases, store the info that the impl. type is NOT absolute
                        $PtSignalHash->SetPIDImplementation(signals_constants->PIDIMPLTYPE_REL);
                      }
                      else
                      {
                        #Relatively addressed PID but this feature is not supported - don't assign a PID
                        #to that Signal
                        $PtSignalHash->SetPID(-1);
                        $PtSignalHash->SetPIDIdx(-1);
                        $PtSignalHash->Warning( "A PID was relatively addressed to this Signal, but " .
                                                "this feature is not supported in this project, ".
                                                "therefore the PID configuration has been removed ".
                                                "from this Signal.");
                      }
                    }
                    else
                    {
                      #PID Index is not configured at all, set it to the default value which is the
                      #first position in the PID as default. (Just like setting the PID only in the
                      #past)
                      $PtSignalHash->SetPIDIdx(0);
                      $PtSignalHash->SetPIDImplementation(signals_constants->PIDIMPLTYPE_REL);
                    }
                  }
                }
              }
              else
              {
                #No PID for this signal
                $PtSignalHash->SetPID(-1);
                #Add a warning. The conf element SIGNALS_PID was used, but invalid content was
                #configured
                $PtSignalHash->Warning("A PID was configured, but the value was invalid");
              }
            }

            ##########################################################################################
            # Check if uID usage is on and whether an uID exists for this signal
            ##########################################################################################
            if($PtCtrl->UID_IsUsed() == 1)
            {
              #Fetch the uID for this Signal
              $uID = $PtCtrl->UID_GetUID($sigName);

              #Set uID for this Signal
              $PtCtrl->UID_SetUsed($PtSignalHash->GetName());
            }
            ##########################################################################################
            # Check for an external signal number - this is only done if uIDs aren't used
            # In case, uIDs are used, external signal number are overwritten by the uID
            ##########################################################################################
            if(defined( $impl->{SIGNALS_SIGNUM_EXT}->{content} ))
            {
              if($impl->{SIGNALS_SIGNUM_EXT}->{content} ne "")
              {
                if(signals_conf_basetypes::IsValid( "VI", $impl->{SIGNALS_SIGNUM_EXT},
                                                    {limlow => 0, limhigh => 65535}))
                {
                  $PtSignalHash->SetSigNumExt($impl->{SIGNALS_SIGNUM_EXT}->{content});
                }
                else
                {
                  #invalid value
                  $PtSignalHash->SetSigNumExt(-1);
                  $PtSignalHash->Warning( "Configured external signal number <<" .
                                          $impl->{SIGNALS_SIGNUM_EXT}->{content} .
                                          ">> was out of range. [0 ... 65535] and therefore" .
                                          " removed."
                                        );
                }
              }
              else
              {
                #Empty value
                $PtSignalHash->SetSigNumExt(-1);
                $PtSignalHash->Warning( "Configured external signal number was empty, i.e. " .
                                        "CONF-ITEM <SIGNALS_SIGNUM_EXT> is present but no content.");
              }
            }
            else
            {
              #Undefined value -
              $PtSignalHash->SetSigNumExt(-1);
            }
           ############################################################################################
          # Check for a defined protection mask
          ############################################################################################
            if(defined( $impl->{SIGNALS_SIGPROT}->{content}))
            {
                if($impl->{SIGNALS_SIGPROT}->{content} !~ /^\s*$/)
                {
                     $PtSignalHash->SetSigProtection($impl->{SIGNALS_SIGPROT}->{content});
                }
                else
                {
                     $PtSignalHash->AddHint("SIGNALS_SIGPROT not evaluated since it is not valid ");
                }

            }
            ##########################################################################################
            # Take care for physical representation
            ##########################################################################################
            if(defined($impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content}) and
               defined($impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content}))
            {
                if($impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content} <
                $impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content})
                {
                #Unfortunatelly, the user has mixed the values up... Correct that
                $PtSignalHash->SetPhysMin($impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content});
                $PtSignalHash->SetPhysMax($impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content});
                #Add a warning to this signal
                $PtSignalHash->Warning( "Min and Max value of physical range were swapped " .
                                        " because they were the wrong way round\n");
                }
                else
                {
                #Min and Max were configured correctly
                $PtSignalHash->SetPhysMin($impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content});
                $PtSignalHash->SetPhysMax($impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content});
                }
            }
            else
            {
              #Handling of not existing physical values...
            }
            ##########################################################################################
            # Handle conversion formulae
            ##########################################################################################
            foreach $standard (@{$impl->{SIGNALS_STANDARDISATION}})
            {
              #Get type of standardisation
              $Type = $standard->{SIGNALS_STANDARDISATION_TYPE}->{content};
              #Remove spaces and newlines
              $Type = Clean($Type);

              #Treatment of type "DIA" for DIAP Exporter
              if($Type eq signals_constants->SIGNALS_STANDARD_TYPE_DIA)
                {
                    if(exists($standard->{SIGNALS_CONVERSION_LIN}))
                    {
                        #If the physical conversion is given, store it
                        $PtSignalHash->SetDiapExpRatFunc(
                            [
                              0,
                              $standard->{SIGNALS_CONVERSION_LIN}->
                                         {SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_B}->{content},
                              $standard->{SIGNALS_CONVERSION_LIN}->
                                         {SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_C}->{content},
                              0,
                              $standard->{SIGNALS_CONVERSION_LIN}->
                                         {SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_E}->{content},
                              $standard->{SIGNALS_CONVERSION_LIN}->
                                         {SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_F}->{content},
                            ]
                                                  );
                    }
                    elsif(
                        defined($standard->{SIGNALS_COMPUMETHOD_REF}) and
                        defined($standard->{SIGNALS_COMPUMETHOD_REF}{content}) and
                        ($standard->{SIGNALS_COMPUMETHOD_REF}{content} ne "")
                        )
                    {

                        #Compumethod reference, check if it's a physical one
                        my  $name = $standard->{SIGNALS_COMPUMETHOD_REF}{content};
                        my $tmp = $PtCtrl->GetConv($name);
                        if(($tmp != {}) and ($tmp->GetType() eq "LINEAR_PHYS2INT"))
                        {
                            #Reference is found of correct type
                            $PtSignalHash->SetDiapExpRatFunc
                                    (
                                        [
                                            0,
                                            $tmp->{VAL_B},
                                            $tmp->{VAL_C},
                                            0,
                                            $tmp->{VAL_E},
                                            $tmp->{VAL_F},

                                        ]
                                    );
                        }
                        else
                        {
                            #An internal to external conversion is given, just store the label name for finding
                            #the according compumethod in the a2l file
                            my  $tempLabel = $message->{SIGNALS_LABEL}->{content};
                            #Remove array indices as the pure label name is needed.
                            $tempLabel =~ s/\[.*\]//;
                            $PtSignalHash->SetDiapExpLabel($tempLabel);
                        }
                    }
                    else
                    {
                        #An internal to external conversion is given, just store the label name for finding
                        #the according compumethod in the a2l file
                        my  $tempLabel = $message->{SIGNALS_LABEL}->{content};
                        #Remove array indices as the pure label name is needed.
                        $tempLabel =~ s/\[.*\]//;
                        $PtSignalHash->SetDiapExpLabel($tempLabel);
                    }
                }
                if(defined($standard->{SIGNALS_EXTERN_TYPE}->{content}))
                {
                          if(($standard->{SIGNALS_EXTERN_TYPE}->{content} eq "FLOAT") ||
                               ($standard->{SIGNALS_EXTERN_TYPE}->{content} eq "INTEGER"))
                          {
                                
                            
                                $PtSignalHash->SetRawExternType($Type, $standard->
                                                    {SIGNALS_EXTERN_TYPE}->{content});
                          }
                          else
                          {
                                $PtSignalHash->SetRawExternType($Type,"INTEGER");
                          }
                }
                else
                {
                    $PtSignalHash->SetRawExternType($Type,"INTEGER");
                } 
                if($PtSignalHash->GetRawExternType($Type) ne "FLOAT")
                {
                        #Assign output length of signal
                        $PtSignalHash->SetLength($Type, $standard->{SIGNALS_OUTPUT_LENGTH}->{content});
                }
                else
                {
                        # The length of the signal which has an external representation of FLOAT is always 32.
                        $PtSignalHash->SetLength($Type, 32);
                }
                if((defined($standard->{SIGNALS_STANDARDISATION_ISCLONE})) && ($standard->{SIGNALS_STANDARDISATION_ISCLONE} eq 'YES'))
                {
                    $PtSignalHash->{'IS_DIAEQCAN'} = 'YES';
                }
                if(defined($standard->{SIGNALS_EXTERNAL_REPRESENTATION}) && ($PtSignalHash->GetRawExternType($Type) ne "FLOAT") and 
                  (defined($standard->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content})) && (defined($standard->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content})))
                    
                {
                    if(defined($standard->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content}) and
                    defined($standard->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content}))
                    {
                        if($standard->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content} == $standard->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content})
                        {
                            #This build break is created to avoid a check for factor==zero in the c files when converting to internal representations (Signals_ConvertToIntAdvanced).
                            #If this check is removed here then the check for factor==zero has to done in the C-files.
                            #If the external min and max values are the same, then a factor of 0 is created along with an offset value to both the min and max values.
                            signals_std_process::Exit(
                                                           "The Minimum and Maximum external value of the Signal are the same.\n".
                                                           "Currenly no use-case of such a configuration is seen.\n".
                                                           "Please check the configuration of " . $PtSignalHash->GetName." in ".$PtSignalHash->GetFileImpl
                                                );
                
                        }
                    }
                    #Swap min and max in case they  were the wrong way round....
                    if($standard->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content} >
                    $standard->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content})
                    {
                        #Min and Max were mixed up, swap them around and create warning
                        $PtSignalHash->SetExtMin($Type, $standard->{SIGNALS_EXTERNAL_REPRESENTATION}->
                                                {SIGNALS_LIMVAL_MAX}->{content});
                        $PtSignalHash->SetExtMax($Type, $standard->{SIGNALS_EXTERNAL_REPRESENTATION}->
                                                {SIGNALS_LIMVAL_MIN}->{content});
                        #Add a warning to this signal
                        $PtSignalHash->Warning( "Min and Max value of external range were swapped for scale " .
                                                "set type " .
                                                $Type .
                                                " because they were the wrong way round\n");
                    }
                    else
                    {
                        #Min and Max were configured correctly
                        $PtSignalHash->SetExtMin($Type, $standard->{SIGNALS_EXTERNAL_REPRESENTATION}->
                                                {SIGNALS_LIMVAL_MIN}->{content});
                        $PtSignalHash->SetExtMax($Type, $standard->{SIGNALS_EXTERNAL_REPRESENTATION}->
                                                {SIGNALS_LIMVAL_MAX}->{content});
                    }
                    #Check whether output length and external limits go together
                    if($PtSignalHash->GetExtMax($Type) > (2 ** $PtSignalHash->GetLength($Type)))
                    {
                        $PtSignalHash->Warning( "The external maximum value of scale set " .
                                            $Type . " and the output length do not comply!!! " .
                                            "The maximum is: " . $PtSignalHash->GetExtMax($Type) .
                                            " whereby the length of " . $PtSignalHash->GetLength($Type) .
                                            " Bits equals to a maximum of: " .
                                            ((2 ** $PtSignalHash->GetLength($Type)) - 1) .
                                            "\n"
                                            );
                    }
                    $PtSignalHash->SetLimitTesterValue($Type,0);
                    $PtSignalHash->SetExtFloatMin($Type,"-MAXREAL32");
                    $PtSignalHash->SetExtFloatMax($Type,"MAXREAL32");
                    $PtSignalHash->SetUnitFactor($Type,1);
                    $PtSignalHash->SetUnitOffset($Type,0);
                    $PtSignalHash->SetUnitConvFlag($Type,0);
                                       
                }
                if((defined($standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION})) && 
                   ($PtSignalHash->GetRawExternType($Type) eq "FLOAT"))
                {
                    if(!(defined($standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->{SIGNALS_FLOAT_LIMVAL_MIN}->{content}) ^
                         (defined($standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->{SIGNALS_FLOAT_LIMVAL_MAX}->{content}))))
                    {
                        if(defined($standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->{SIGNALS_FLOAT_LIMVAL_MIN}->{content}))
                        {
                            if($standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->{SIGNALS_FLOAT_LIMVAL_MIN}->{content} >
                                $standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->{SIGNALS_FLOAT_LIMVAL_MAX}->{content})
                            {
                                #Min and Max were mixed up, swap them around and create warning
                                $PtSignalHash->SetExtFloatMin($Type, $standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->
                                                {SIGNALS_FLOAT_LIMVAL_MAX}->{content});
                                $PtSignalHash->SetExtFloatMax($Type, $standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->
                                                {SIGNALS_FLOAT_LIMVAL_MIN}->{content});
                                #Add a warning to this signal
                                $PtSignalHash->Warning( "Min and Max value of external range were swapped for scale " .
                                                "set type " .
                                                $Type .
                                                " because they were the wrong way round\n");
                            }
                            else
                            {
                                #Min and Max were configured correctly
                                $PtSignalHash->SetExtFloatMin($Type, $standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->
                                                {SIGNALS_FLOAT_LIMVAL_MIN}->{content});
                                $PtSignalHash->SetExtFloatMax($Type, $standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->
                                                {SIGNALS_FLOAT_LIMVAL_MAX}->{content});
                            }
                            $PtSignalHash->SetLimitTesterValue($Type,1);
                            
                        }
                        else
                        {
                            $PtSignalHash->SetLimitTesterValue($Type,0);
                            $PtSignalHash->SetExtFloatMin($Type,"-MAXREAL32");
                            $PtSignalHash->SetExtFloatMax($Type,"MAXREAL32");
                        }
                    }
                    else
                    {
                        $PtSignalHash->Warning( "Either of the External Float limit Minimum or Maximum is missing. Hence the limits are removed !!");
                        $PtSignalHash->SetLimitTesterValue($Type,0);
                        $PtSignalHash->SetExtFloatMin($Type,"-MAXREAL32");
                        $PtSignalHash->SetExtFloatMax($Type,"MAXREAL32");
                    }
                    if(defined($standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->{SIGNALS_FLOAT_UNITCONVERSION_FACTOR}->{content}) ||
                       defined($standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->{SIGNALS_FLOAT_UNITCONVERSION_OFFSET}->{content}))
                    {
                        my $unitfac = 1;
                        my $offset = 0;
                        if(defined($standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->{SIGNALS_FLOAT_UNITCONVERSION_FACTOR}->{content}))
                        {
                            if(($standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->{SIGNALS_FLOAT_UNITCONVERSION_FACTOR}->{content}) == 0)
                            {
                                #This build break is created to avoid a check for factor==zero in the c files when converting to internal representations (Signals_ConvertToIntAdvanced).
                                #If this check is removed here then the check for factor==zero has to done in the C-files.

                                signals_std_process::Exit(
                                                               "The factor for unit conversion of a float signal cannot be zero.\n".
                                                               "Currenly no use-case of such a configuration is seen.\n".
                                                               "Please check the configuration of " . $PtSignalHash->GetName." in ".$PtSignalHash->GetFileImpl
                                                         );
                            }
                            $unitfac = $standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->{SIGNALS_FLOAT_UNITCONVERSION_FACTOR}->{content};
                        }
                        if(defined($standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->{SIGNALS_FLOAT_UNITCONVERSION_OFFSET}->{content}))
                        {
                            $offset = $standard->{SIGNALS_EXTERNAL_FLOAT_REPRESENTATION}->{SIGNALS_FLOAT_UNITCONVERSION_OFFSET}->{content} ;
                        }
                        $PtSignalHash->SetUnitFactor($Type,$unitfac);
                        $PtSignalHash->SetUnitOffset($Type,$offset);

                        $PtSignalHash->SetUnitConvFlag($Type,1);
                    }
                    else
                    {
                        $PtSignalHash->SetUnitFactor($Type,"1");
                        $PtSignalHash->SetUnitOffset($Type,"0");
                        $PtSignalHash->SetUnitConvFlag($Type,0);
                    }
                }
                else
                {
                    $PtSignalHash->SetLimitTesterValue($Type,0);
                    $PtSignalHash->SetExtFloatMin($Type,"-MAXREAL32");
                    $PtSignalHash->SetExtFloatMax($Type,"MAXREAL32");
                    $PtSignalHash->SetUnitFactor($Type,"1");
                    $PtSignalHash->SetUnitOffset($Type,"0");
                    $PtSignalHash->SetUnitConvFlag($Type,0);
                }

                if($PtSignalHash->GetDatatype() eq "real32" || $PtSignalHash->GetRawExternType($Type) eq "FLOAT")
                {
                    $float_enable = 1;
                    # This is a float signal. Check if Float support is enabled in the project by checking the value of DIABAS_IFFLOATSIG_SC
                    if($PtCtrl->GetSysConstValue("DIABAS_IFFLOATSIG_SC") != 1)
                    {
                        #The new float interfaces are not available. Add a warning.
                        $PtSignalHash->Warning("This Signal either reads a message of type float or represents it's external value in float or both. But the value ".
                                                    "of the system constant \"DIABAS_IFFLOATSIG_SC\" is set to 0. This means that the buffer based interfaces for signals are not supported in the project.");
                    }
                    
                }

              ##########################################################################################
              # Handling of referenced compumethods
              ##########################################################################################
              #First, check for references to external defined compumethods
              if(defined($standard->{SIGNALS_COMPUMETHOD_REF}->{content}))
              {
                #Yes, an external defined compumethod was refered... Load it
                my  $convTemp = $PtCtrl->GetConv($standard->{SIGNALS_COMPUMETHOD_REF}->{content});
                if(defined($convTemp))
                {
                  if($convTemp->GetType() eq signals_constants->SIGNALS_CONVTYPE_LINPHYS)
                  {
                    #A linear phys2int compumethod was refered

                    #Create new instance of linear conversion formula
                    if(($PtSignalHash->GetRawExternType($Type) eq "FLOAT") || ($PtSignalHash->GetDatatype() eq "real32"))
                    {
                        $PtconvHash = signals_conversion->New(
                                        NAME      =>  "SIGNALS_COMPU_" . $sigName . "_" . $Type,
                                        TYPE      =>  signals_constants->SIGNALS_CONVTYPE_REAL_LIN,
                                        APPL      =>  0,
                                        REALFACTOR=>  0,
                                        FACTOR    =>  0,
                                        NORM      =>  0,
                                        OFFSET    =>  0,
                                        DESC      =>  "Created from Signal " . $sigName . ", std. name: " .
                                                      $standard->{SIGNALS_STANDARDISATION_TYPE}->{content},
                                        FILE      =>  "Created from a Signal",
                                        USED      =>  1,
                                                              );                    
                    }
                    else
                    {
                        $PtconvHash = signals_conversion->New(
                                        NAME      =>  "SIGNALS_COMPU_" . $sigName . "_" . $Type,
                                        TYPE      =>  signals_constants->SIGNALS_CONVTYPE_LIN,
                                        APPL      =>  0,
                                        REALFACTOR=>  0,
                                        FACTOR    =>  0,
                                        NORM      =>  0,
                                        OFFSET    =>  0,
                                        DESC      =>  "Created from Signal " . $sigName . ", std. name: " .
                                                      $standard->{SIGNALS_STANDARDISATION_TYPE}->{content},
                                        FILE      =>  "Created from a Signal",
                                        USED      =>  1,
                                                              );
                    }
                    if($PtSignalHash->GetDatatype() eq "real32")
                    {
                        if(($convTemp->{VAL_B} != 1) || ($convTemp->{VAL_C} != 0) || ($convTemp->{VAL_E} != 0) || ($convTemp->{VAL_F} != 1))
                        {
                            $PtSignalHash->Warning( "This Signal reads a message of type float and represents it's external value in float. So, it".
                                                    " expects a pavast compu-method with B=1, C=0, E=0, F=1. The configuration is in conflict with this rule.".
                                                    " So this compu-method configuration is disabled for this signal and the default One-One conversion is considered.");
                            #Here the input hash is updated as it is incorrect.                     
                            $convTemp->{VAL_B} = 1;
                            $convTemp->{VAL_C} = 0;
                            $convTemp->{VAL_E} = 0;
                            $convTemp->{VAL_F} = 1;                     
                        }
                    }                   
                    #Calculate the parameters for this conversion
                    if($PtSignalHash->GetRawExternType($Type) eq "INTEGER")
                    {
                        $CalcConversionRetVal = signals_conversion::CalcConversion(
                          $PtSignalHash->GetPhysMin(),
                          $PtSignalHash->GetPhysMax(),
                          $PtSignalHash->GetExtMin($Type),
                          $PtSignalHash->GetExtMax($Type),
                          $convTemp->{VAL_B},
                          $convTemp->{VAL_C},
                          $convTemp->{VAL_E},
                          $convTemp->{VAL_F},
                          $PtconvHash,
                          $PtCtrl,$PtSignalHash->GetDatatype(),$PtSignalHash->GetRawExternType($Type)
                          );
                     }
                     else
                     {
                        my $phymin = 0;
                        my $phymax = 1;
                        my $extmin = 0;
                        my $extmax = 1;


                        $CalcConversionRetVal = signals_conversion::CalcConversion(
                          $phymin,
                          $phymax,
                          $extmin,
                          $extmax,
                          $convTemp->{VAL_B},
                          $convTemp->{VAL_C},
                          $convTemp->{VAL_E},
                          $convTemp->{VAL_F},
                          $PtconvHash,
                          $PtCtrl,$PtSignalHash->GetDatatype(),$PtSignalHash->GetRawExternType($Type)
                          );                     
                     }
                    if($CalcConversionRetVal eq "")
                    {
                      #Calculation of conversion routine did work, now check whether the
                      #returned conversion formula already exists...
                      #Add conversion formula to CTRL hash
                      $index = $PtCtrl->AddConv($PtconvHash);

                      #Assign the index of the conversion routine to the signal
                      $PtSignalHash->SetCMRef($Type, $index);
                    }
                    else
                    {
                      #Something went wrong when calculating the formula...
                      #Create a description of this error and add the signal to the unused list
                      $reason = "Can't calculate a correct conversion formula for signal: " .
                                $PtSignalHash->GetName . " in file: " .
                                $PtSignalHash->GetFileImpl .
                                "for " . $Type . " " .
                                "Reason for this: " .
                                $CalcConversionRetVal .
                                "Please correct your configuration file!!";
                      $PtCtrl->AddSignalUnused( $PtSignalHash->GetName,
                                                $PtSignalHash->GetLabel,
                                                $PtSignalHash->GetModuleRef,
                                                $PtSignalHash->GetFileImpl,
                                                $reason);
                      $sigNotUsed = 1;
                      #Stop creating conversion formulae for this signal...
                      last;
                    }
                  }
                  elsif($convTemp->GetType() eq signals_constants->SIGNALS_CONVTYPE_BIN)
                  {
                    my $dt  = $PtSignalHash->GetDatatype();
                    my $ext = $PtSignalHash->GetRawExternType($Type);
                    if(($dt eq "real32") || ($ext eq "FLOAT"))
                    {
                        signals_std_process::Exit
                                                (
                                                    "Float Signals are not allowed to have Binary Conversion configuration:\n".
                                                    " Bit manipulation operations are not allowed on  messages of type float.\n  ".
                                                    "Please check the configuration of " . $PtSignalHash->GetName."in ".$PtSignalHash->GetFileImpl." .It". 
                                                    " is associated with compu-method: ".$standard->{SIGNALS_COMPUMETHOD_REF}->{content}." which is binary\n"
                                                );
                    }
                    else
                    {
                        $PtSignalHash->SetCMRef($Type, $standard->{SIGNALS_COMPUMETHOD_REF}->{content});
                    }
                  }
                  else
                  {
                    #Check if this is configured for float signal
                    my $dt  = $PtSignalHash->GetDatatype();
                    my $ext = $PtSignalHash->GetRawExternType($Type);
                    
                    if(($ext eq "FLOAT"))
                    {
                        signals_std_process::Exit
                                                (
                                                    "Signals having a external representation as Float are not allowed to have Direct internal to external Conversion configuration:\n".
                                                    "If the intention is to have unit conversion, the factor and offset for that can be configured under SIGNALS_FLOAT_UNITCONVERSION_FACTOR".
                                                    " and SIGNALS_FLOAT_UNITCONVERSION_OFFSET\n".
                                                    "Please check the configuration of " . $PtSignalHash->GetName."in ".$PtSignalHash->GetFileImpl.".It ". 
                                                    "is associated with compu-method: ".$standard->{SIGNALS_COMPUMETHOD_REF}->{content}
                                                );
                    }
                    else
                    {
                        if($dt eq "real32")
                        {
                            if ($convTemp->GetApplicable() == 1)
                            {
                                # For applicable conversions use only Linear conversion and not the Real-linear one
                                $PtSignalHash->SetCMRef($Type, $standard->{SIGNALS_COMPUMETHOD_REF}->{content});
                                $PtCtrl->AddConvToUsed($standard->{SIGNALS_COMPUMETHOD_REF}->{content});
                            }
                            else
                            {
                                $PtSignalHash->SetCMRef($Type, $standard->{SIGNALS_COMPUMETHOD_REF}->{content}."_FOR_FLOAT");
                                $PtCtrl->AddConvToUsed($standard->{SIGNALS_COMPUMETHOD_REF}->{content}."_FOR_FLOAT");
                            }
                        }
                        else
                        {
                            $PtSignalHash->SetCMRef($Type, $standard->{SIGNALS_COMPUMETHOD_REF}->{content});
                            $PtCtrl->AddConvToUsed($standard->{SIGNALS_COMPUMETHOD_REF}->{content});
                        }
                    }
                  }
                }
                else
                {
                  #No compumethod with this name found -> Signal is invalid...
                  $reason = "Signal was configured to use an external defined compumethod which " .
                            "does not exists...";
                  $PtCtrl->AddSignalUnused( $PtSignalHash->GetName,
                                            $PtSignalHash->GetLabel,
                                            $PtSignalHash->GetModuleRef,
                                            $PtSignalHash->GetFileImpl,
                                            $reason);
                  $sigNotUsed = 1;
                  #Stop creating conversion formulae for this signal...
                  last;
                }
              }
              ##########################################################################################
              # End of handling of referenced compumethods
              ##########################################################################################
              else
              {
                ########################################################################################
                # No reference to a compumethod was given -> therefore it must be defined within the
                # Signal
                ########################################################################################
                #Check which conversion type is choosen actually
                
                if(defined($standard->{SIGNALS_CONVERSION_LIN}))
                {
                  my $B = $standard->{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_B}->{content};
                  my $C = $standard->{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_C}->{content};
                  my $E = $standard->{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_E}->{content};
                  my $F = $standard->{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_F}->{content};
                   #Create new instance of linear conversion formula
                  if(($PtSignalHash->GetRawExternType($Type) eq "FLOAT") || ($PtSignalHash->GetDatatype() eq "real32"))
                  {
                        $PtconvHash = signals_conversion->New(
                          TYPE      =>  signals_constants->SIGNALS_CONVTYPE_REAL_LIN,
                          NAME      =>  "SIGNALS_" . $sigName . "_" .
                                        $standard->{SIGNALS_STANDARDISATION_TYPE}->{content},
                          APPL      =>  0,
                          REALFACTOR=>  0,
                          FACTOR    =>  0,
                          NORM      =>  0,
                          OFFSET    =>  0,
                          DESC      =>  "Created from Signal " . $sigName . ", std. name: " .
                                        $standard->{SIGNALS_STANDARDISATION_TYPE}->{content},
                          FILE      =>  "Created from a Signal",
                          USED      =>  1,

                                                       );
                  }
                  else
                  {
                      $PtconvHash = signals_conversion->New(
                              TYPE      =>  signals_constants->SIGNALS_CONVTYPE_LIN,
                              NAME      =>  "SIGNALS_" . $sigName . "_" .
                                            $standard->{SIGNALS_STANDARDISATION_TYPE}->{content},
                              APPL      =>  0,
                              REALFACTOR=>  0,
                              FACTOR    =>  0,
                              NORM      =>  0,
                              OFFSET    =>  0,
                              DESC      =>  "Created from Signal " . $sigName . ", std. name: " .
                                            $standard->{SIGNALS_STANDARDISATION_TYPE}->{content},
                              FILE      =>  "Created from a Signal",
                              USED      =>  1,

                                                           );
                   }
                   if($PtSignalHash->GetDatatype() eq "real32")
                    {
                        if(($B != 1) || ($C != 0) || ($E != 0) || ($F != 1))
                        {
                            $PtSignalHash->Warning( "This Signal reads a message of type float . So, it".
                                                    " expects a pavast compu-method with B=1, C=0, E=0, F=1. The configuration is in conflict with this rule.".
                                                    " So this compu-method configuration is disabled for this signal and the default One-One conversion is considered.");
                            $B = 1; $C = 0; $E = 0; $F = 1;
                        }
                    }
                  #Try to calculate an appropiate internal <-> external conv formula for this signal
                    if($PtSignalHash->GetRawExternType($Type) eq "INTEGER")
                    {
                        $CalcConversionRetVal = signals_conversion::CalcConversion(
                          $PtSignalHash->GetPhysMin(),
                          $PtSignalHash->GetPhysMax(),
                          $PtSignalHash->GetExtMin($Type),
                          $PtSignalHash->GetExtMax($Type),
                          $B,
                          $C,
                          $E,
                          $F,
                          $PtconvHash,
                          $PtCtrl,$PtSignalHash->GetDatatype(),$PtSignalHash->GetRawExternType($Type)
                          );
                     }
                     else
                     {
                        my $phymin = 0;
                        my $phymax = 1;
                        my $extmin = 0;
                        my $extmax = 1;


                        $CalcConversionRetVal = signals_conversion::CalcConversion(
                          $phymin,
                          $phymax,
                          $extmin,
                          $extmax,
                          $B,
                          $C,
                          $E,
                          $F,
                          $PtconvHash,
                          $PtCtrl,$PtSignalHash->GetDatatype(),$PtSignalHash->GetRawExternType($Type)
                          );                     
                     }                  
                  if($CalcConversionRetVal eq "")
                  {
                    #Calculation of conversion routine did work, now check whether the
                    #returned conversion formula already exists...
                    #Add conversion formula to CTRL hash
                    $index = $PtCtrl->AddConv($PtconvHash);
                    #Assign the index of the conversion routine to the signal
                    $PtSignalHash->SetCMRef($Type, $index);
                  }
                  else
                  {
                    #Something went wrong when calculating the formula...
                    #Create a description of this error and add the signal to the unused list
                    $reason = "Can't calculate a correct conversion formula for signal: " .
                              $PtSignalHash->GetName . " in file: " .
                              $PtSignalHash->GetFileImpl .
                              "for " . $Type . " " .
                              "Reason for this: " .
                              $CalcConversionRetVal .
                              "Please correct your configuration file!!";
                    $PtCtrl->AddSignalUnused( $PtSignalHash->GetName,
                                              $PtSignalHash->GetLabel,
                                              $PtSignalHash->GetModuleRef,
                                              $PtSignalHash->GetFileImpl,
                                              $reason);
                    $sigNotUsed = 1;
                    #Stop creating conversion formulae for this signal...
                    last;
                  }
                }
                elsif(defined($standard->{SIGNALS_CONVERSION_BIN}))
                {
                    my $dt  = $PtSignalHash->GetDatatype();
                    my $ext = $PtSignalHash->GetRawExternType($Type);
                    if(($dt eq "real32") || ($ext eq "FLOAT"))
                    {
                        signals_std_process::Exit
                                                (
                                                    "Float Signals are not allowed to have Binary Conversion configuration:\n".
                                                    "Bit manipulation operations are not allowed on  messages of type float.\n  ".
                                                    "Please check the configuration of " . $PtSignalHash->GetName." in ".$PtSignalHash->GetFileImpl."\n"
                                                );
                    }
                    if($message->{SIGNALS_DATATYPE}->{content} eq "_bit")
                    {
                        if(($standard->{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_STARTPOS}->{content} !=0) ||
                            ($standard->{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_LENGTH}->{content} !=1))
                        {
                            $PtSignalHash->Warning("The configured signal uses a binary conversion for type ".$Type.
                                                    " which exceeds the range for a 'bit'.\n");
                        }
                    }
                  #Create new binary conversion formula and store it in the ctrl hash
                  $PtconvHash = signals_conversion->New(
                        TYPE      =>  signals_constants->SIGNALS_CONVTYPE_BIN,
                        NAME      =>  "SIGNALS_" . $sigName . "_" . $standard->
                                      {SIGNALS_STANDARDISATION_TYPE}->{content},
                        APPL      =>  0,
                        STARTPOS  =>  $standard->{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_STARTPOS}->{content},
                        LENGTH    =>  $standard->{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_LENGTH}->{content},
                        DESC      =>  "Created from Signal " . $sigName . ", std. name: " .
                                      $standard->{SIGNALS_STANDARDISATION_TYPE}->{content},
                        FILE      =>  "Created from a Signal",
                        USED      =>  1,
                                                    );
                  #Add the conversion to the CTRL hash
                  $index = $PtCtrl->AddConv($PtconvHash);
                  #Add the conversion to the signal
                  $PtSignalHash->SetCMRef($Type, $PtconvHash->GetName());
                }
                elsif(defined($standard->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}))
                {
                    my  @temp;
                    my  $realFactor;
                    my $dt  = $PtSignalHash->GetDatatype();
                    my $ext = $PtSignalHash->GetRawExternType($Type);
                    if(($ext eq "FLOAT"))
                    {
                        signals_std_process::Exit
                                                (
                                                    "Float Signals are not allowed to have Direct internal to external Conversion configuration:\n".
                                                    "Please configure the same information under SIGNALS_FLOAT_UNITCONVERSION_FACTOR and SIGNALS_FLOAT_UNITCONVERSION_OFFSET \n  ".
                                                    "Please check the configuration of " . $PtSignalHash->GetName."in ".$PtSignalHash->GetFileImpl
                                                );
                    }
                    if(defined($standard->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content}))
                    {
                      # In the next If statement an additional check for numerical value of "zero" is added to avoid a configuration like 0.0
                      if(($standard->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content}) == 0)
                      {
                          #The factor cannot be configured to zero. Break the build
                          #This build break is created to avoid a check for factor==zero in the c files when converting to internal representations (Signals_ConvertToIntAdvanced).
                          #If this check is removed here then the check for factor==zero has to done in the C-files.
                          signals_std_process::Exit(
                                                         "The factor cannot be configured as zero.\n".
                                                         "Currenly no use-case of such a configuration is seen.\n".
                                                         "Please check the configuration of " . $PtSignalHash->GetName." in ".$PtSignalHash->GetFileImpl
                                                      );
                      }
                    }
                    if(defined($standard->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                                    {SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM}->
                                    {content}))
                    {
                    #A norm value is given, no need to do the factor/norm calculate
                    @temp = (
                              $standard->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                              {SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content},
                              $standard->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                              {SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM}->{content},
                            );

                    #Store the real factor for later usage
                    $realFactor = $standard->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                                             {SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content}
                                  / (2 ** $standard->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                                                {SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM}->{content});
                    }
                    else
                    {
                    #No norm is given, factor is float, calculate integer factor/norm
                    @temp = signals_conversion->GetFacNorm($standard->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                                                              {SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->
                                                              {content});
                    #Store the real factor for later usage
                    $realFactor = $standard->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->
                                             {SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content};
                    }
                    #Create a new linear int2ext conversion formula
                    my $normalisation_comment = "In Normalisation type $Type "; # This is used to display the normalisation type in the warning
                    my $conversion_comment = "";
                    if($PtSignalHash->GetDatatype() eq "real32") #|| ($ext eq "float"))
                    {
                        # The offset value is not limited if the internal or external datatype is float. The external type is not considered in the "if" loop as no int to ext conversion is possible when the external datatype is float.
                        $PtconvHash = signals_conversion->New(
                        TYPE      =>  signals_constants->SIGNALS_CONVTYPE_REAL_LIN,
                        NAME      =>  "SIGNALS_" . $sigName . "_" . $standard->
                                      {SIGNALS_STANDARDISATION_TYPE}->{content},
                        APPL      =>  0,
                        REALFACTOR=>  $realFactor,
                        OFFSET    =>  $standard->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET}->{content},
                        FACTOR    =>  $temp[0],
                        NORM      =>  $temp[1],
                        DESC      =>  "Created from Signal " . $sigName . ", std. name: " .
                                      $standard->{SIGNALS_STANDARDISATION_TYPE}->{content},
                        FILE      =>  "Created from a Signal",
                        USED      =>  1, 
                        );
                    }
                    else
                    {
                        # Limiting is needed only for non-real compu methods
                        $temp[0] = signals_common::Limit_Value($temp[0],"FACTOR",\$conversion_comment,$normalisation_comment);
                        $temp[1] = signals_common::Limit_Value($temp[1],"NORM",\$conversion_comment,$normalisation_comment);
                        $PtconvHash = signals_conversion->New(
                        TYPE      =>  signals_constants->SIGNALS_CONVTYPE_LIN,
                        NAME      =>  "SIGNALS_" . $sigName . "_" . $standard->
                                  {SIGNALS_STANDARDISATION_TYPE}->{content},
                        APPL      =>  0,
                        REALFACTOR=>  $realFactor,
                        OFFSET    =>  signals_common::Limit_Value($standard->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET}->{content},"OFFSET",\$conversion_comment,$normalisation_comment),
                        FACTOR    =>  $temp[0],
                        NORM      =>  $temp[1],
                        DESC      =>  "Created from Signal " . $sigName . ", std. name: " .
                                  $standard->{SIGNALS_STANDARDISATION_TYPE}->{content},
                        FILE      =>  "Created from a Signal",
                        USED      =>  1,
                                                );
                    }                                 
                    #Add the conversion to the CTRL hash
                    $index = $PtCtrl->AddConv($PtconvHash);
                    # The below addition of warning to the auto-generated compu-method does not appear in the report file. Hence the warning is also added to the corresponding signal.
                    # The line of code is not removed for now!
                    $PtCtrl->SetWarningToConv("SIGNALS_COMPU_" . $sigName . "_" . $standard->{SIGNALS_STANDARDISATION_TYPE}->{content},$conversion_comment);
                    # Add the warning to the signal only if a warning is present
                    if ($conversion_comment ne "")
                    {
                      $PtSignalHash->Warning($conversion_comment."\n");
                    }
                    #Add the conversion to the signal
                    $PtSignalHash->SetCMRef($Type, $PtconvHash->GetName());

                }
              }
              if(signals_constants->DCC_CHECK_ENABLE == 1)
              {
                # This loop iterates twice for DIA and CAN , to make it iterate only once this check is made
                     if($standard->{SIGNALS_STANDARDISATION_TYPE}->{content} eq 'DIA')
                    {
                         my $Pmin=$PtSignalHash->GetPhysMin();
                         my $Pmax=$PtSignalHash->GetPhysMax();
                         my $Dt=$message->{SIGNALS_DATATYPE}->{content};
                         my $Dmin;
                         my $Dmax;
                        if($Dt  eq 'uint8')   {$Dmin=0;$Dmax=255;}
                        elsif($Dt   eq  'uint16')     {$Dmin=0;$Dmax=65535;}
                        elsif($Dt eq  'sint16')   {$Dmin=-32768;$Dmax=32767;}
                        elsif($Dt eq  'uint32')   {$Dmin=0;$Dmax=4294967295;}
                        elsif($Dt eq  'sint32')   {$Dmin=-2147483648;$Dmax=2147483647;}
                        elsif($Dt eq   'sint8')   {$Dmin=-128;$Dmax=127;}
                        elsif($Dt eq  'real32')   {$Dmin=-3.40282347E38;$Dmax=3.40282347E38;}
                        if(defined($standard->{SIGNALS_CONVERSION_LIN}))
                       {
                        my $B=$standard->{SIGNALS_CONVERSION_LIN}->
                                         {SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_B}->{content};
                        my $C=$standard->{SIGNALS_CONVERSION_LIN}->
                                         {SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_C}->{content};
                        my $E=$standard->{SIGNALS_CONVERSION_LIN}->
                                         {SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_E}->{content};
                        my $F=$standard->{SIGNALS_CONVERSION_LIN}->
                                         {SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_F}->{content};
                        my $P_Act_min=((($Dmin*$F)-$C)/($B-($Dmin*$E)));
                        my $P_Act_max=((($Dmax*$F)-$C)/($B-($Dmax*$E)));
                       if(($P_Act_min!=$Pmin)||($P_Act_max!=$Pmax))
                       {
                             $PtSignalHash->Warning( " The Physical Limits are not in compliance with the limits of the data type specified and the pavast compumethod specified\n");
                       }
                      }
                 }
             }


            }

            ##########################################################################################
            # Phase 7:  "Parking" the Signal
            ##########################################################################################
            if($sigNotUsed != 1)
            {
              ########################################################################################
              # Final check for the Signal validity in case, the project usecase is OEM
              ########################################################################################
              #All Signals (except Signals_Default) that are not part of the freeze configuration but
              #the project usecase is OEM will be removed
              #Finally, after all checking is done, add the signal to the list
              $PtCtrl->AddSignal($PtSignalHash);
              conf_process::Log("# >> Adding correct configured Signal: " . $PtSignalHash->GetName);
            }
            else
            {
              #Move the implementation into the "UNUSED" list, because it isn't used for a signal
              $PtCtrl->CTRL_ImplDel($impl->{SIGNALS_SIGNAME}->{content});
            }
          }
        }
        else
        {
          #Move the implementation into the "UNUSED" list, because no message was found for it.
          $PtCtrl->AddSignalUnused( $impl->{SIGNALS_SIGNAME}->{content},
                                    "",$impl->{Module},
                                    $impl->{FileRef},
                                    "No message was found for this signal implementation");
          #Delete the implemenation from the used list...
          $PtCtrl->CTRL_ImplDel($impl->{SIGNALS_SIGNAME}->{content});
        }
      }
      else
      {
        #Something went wrong when fetching the implementation...
        $PtCtrl->AddSignalUnused($sigName, "", "","", $impl->{ERROR} );
        conf_process::Log(" # >> Discarded implementation " . $sigName . ", have a look into the report")
      }
    }
    else
    {
      #Signal was cancelled due to switchoff list...
      $message  = $PtCtrl->CTRL_MessGet($sigName);
      $impl     = $PtCtrl->CTRL_ImplGet($sigName);

      $PtCtrl->AddSignalUnused( $sigName,
                                $message->{SIGNALS_SIGNAME}->{content},
                                $impl->{Module},
                                $impl->{FileRef},
                                "(NO FAULT) Switched off by master configuration");
      #Delete the implemenation from the used list...
      $PtCtrl->CTRL_ImplDel($sigName);
      $PtCtrl->SwitchOff_SetSignalState($sigName, signals_constants->SWITCHOFF_ISSWITCHEDOFF);
      Debug($sigName . " was switched off by master configuration");
    }
  }
  if($float_enable == 1)
  {
    $PtCtrl->SetSignalsFeature('SIGNALS_FLOAT_SUPPORTED','YES','Support for real32 datatype in Signals');
  }
  else
  {
    $PtCtrl->SetSignalsFeature('SIGNALS_FLOAT_SUPPORTED','NO','Support for real32 datatype in Signals');
  }
  conf_process::Log("# ...done");
  ##################################################################################################
  # Phase 8:  Check all messages for missing implementations
  ##################################################################################################
  conf_process::Log("# Phase 8: Checking messages for implementations...");
  foreach $sigName (keys %{$PtCtrl->CTRL_MessGetSigNames})
  {
    if(!$PtCtrl->CTRL_ImplExistsSigName($sigName))
    {
      Debug("Message " . $sigName . " does not have an corresponding implementation");
      #There seems to be no implementation with this signal name. Put this message into the list of
      #unused messages
      $message = $PtCtrl->CTRL_MessGet($sigName);
      #Put message into list
      $PtCtrl->CTRL_MessAddUnused($message, signals_constants->SIGNALS_REASON_NO_IMPL_FOUND);
      conf_process::Log("# >> Unused message: " . $sigName);
      #Delete message from message list
      $PtCtrl->CTRL_MessDel($sigName, $message->{SIGNALS_LABEL});
    }
  }
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 8a: Handle all virtual Signals
  ##################################################################################################
  conf_process::Log("# Phase 8a: Checking virtual Signals...");
  if(defined($PtHash->{SIGNALS}->{SIGNALS_VIRTUAL_IMPLEMENT}))
  {
    foreach $virtSig (@{$PtHash->{SIGNALS}->{SIGNALS_VIRTUAL_IMPLEMENT}->{SIGNALS_VIRTUAL}})
    {
      #Re-init discard flag and reason
      $discard = 0;
      $reason  = 0;
      my $module  = $virtSig->{Module};

      #Check the virtual signal for errors...
      if(defined($virtSig->{SIGNALS_SIGNAME}->{content}) and
          $virtSig->{SIGNALS_SIGNAME}->{content} ne ""
        )
      {
        $sigName =  Clean($virtSig->{SIGNALS_SIGNAME}->{content});
        $VirtSig_PreFix = signals_constants->SIGNALS_VIRT_SIGNAME_PREFIX;

        unless($sigName =~ /\AVirtual_/)
        {
          $discard = 1;
          $reason = signals_constants->SIGNALS_VIRT_CNCL_WRONGSIGNAME;
        }
        else
        {
          if($PtCtrl->ExistsVirtualSignal($sigName))
          {
            #A virtual signal with this name exists already, check if the new one is of higher prio
            #Prio handling is a bit different to std. Signals as virtual Signals aren't stored
            #temporarily like ECU_VARIABLE and IMPLEMENT, therefore the prio handling is done at
            #this stage
            my  $fileOld  = $PtCtrl->GetVirtualSignal($sigName)->GetFile();
            my  $prioNew  = $PtCtrl->GetPrio($virtSig->{FileRef});
            my  $prioOld  = $PtCtrl->GetPrio($fileOld);

            if($prioOld == $prioNew)
            {
              #Same prio for two virtual Signals - this doesn't work...
              signals_std_process::Exit
              (
                "There are two virtual Signals having the same name and the same priority:\n".
                WhoAmI() . " can't decide which is the correct Signal, therefore the SWB must ".
                "abort at this point.\nPlease check the configuration of " . $sigName . " in the ".
                "following files:\n  " . $fileOld . "\n  " . $virtSig->{FileRef} . "\n"
              );
            }
            elsif($prioOld > $prioNew)
            {
              #Everything is fine, the first Signal can be kept, the new one will be discarded
              $discard = 1;
              $reason = signals_constants->SIGNALS_VIRT_CNCL_NAMEEXISTSVIRT;
            }
            else
            {
              #New new Signal is of higher priority - this is a bit more complex now as we need to
              #delete the old one and store the new one...
              $PtCtrl->DelVirtualSignal($sigName);
              conf_process::Log("Deleting virtual Signal \"" . $sigName . "\" from file\n\"" .
                                $fileOld . "\"\n".
                                "as it got overwritten from the same Signal in file:\n\"" .
                                $virtSig->{FileRef} . "\"\n");
              #Put it - with the old filename - into the unused list...
              $PtCtrl->AddVirtualSignalUnused({
                                                SIGNAME   =>  $sigName,
                                                COMPNAME  =>  $module,
                                                FILEREF   =>  $fileOld,
                                                REASON    =>  signals_constants->SIGNALS_VIRT_CNCL_NAMEEXISTSVIRT,
                                              });
              #Now go on with processing, simply store the new Signal...
            }
          }
          if($discard == 0)
          {
            #So far, no problem with this virtual signal...
            if(!defined($virtSig->{SIGNALS_VIRTUAL_FCTNAME}->{content}) or
                        $virtSig->{SIGNALS_VIRTUAL_FCTNAME}->{content} eq ""
              )
            {
              #No function name given...
              $discard = 1;
              $reason = signals_constants->SIGNALS_VIRT_CNCL_NOFUNCNAME;
            }
            else
            {
              if(!defined($virtSig->{SIGNALS_VIRTUAL_BITLENGTH}->{content}) or
                          $virtSig->{SIGNALS_VIRTUAL_BITLENGTH}->{content} eq ""
                )
              {
                #No output length given...
                $discard = 1;
                $reason = signals_constants->SIGNALS_VIRT_CNCL_NOLENGTH;
              }
              else
              {
                #Everything is fine...

                ####################################################################################
                # Check if uID usage is on and whether an uID exists for this signal
                ####################################################################################
                if($PtCtrl->UID_IsUsed() == 1)
                {
                  #Fetch the uID for this Signal
                  $uID = $PtCtrl->UID_GetUID($sigName);

                  #Set uID for this Signal
                  $PtCtrl->UID_SetUsed($sigName);
                }

                if($discard == 0)
                {
                    #Create a new virtual signal and assign it's values
                    $PtVirtSig = signals_virtelement->New();
                    $PtVirtSig->SetName($sigName);
                    $PtVirtSig->SetFunc($virtSig->{SIGNALS_VIRTUAL_FCTNAME}->{content});
                    $PtVirtSig->SetDesc($virtSig->{DESC}->{content});
                    #Setting Adv. virtual func. before setting length is needed for reporting the warning!
                    $PtVirtSig->SetFctAdvanced($virtSig->{SIGNALS_VIRTUAL_FCT_ADVANCED}->{content});
                    $PtVirtSig->SetLength($virtSig->{SIGNALS_VIRTUAL_BITLENGTH}->{content});
                    $PtVirtSig->SetFile($virtSig->{FileRef});
                    $PtVirtSig->SetParam($virtSig->{SIGNALS_VIRTUAL_PARAM}->{content});
                    $PtVirtSig->SetModuleRef($virtSig->{Module});
                    if(defined($virtSig->{SIGNALS_SIGNUM_EXT}->{content} ))
                    {
                        if($virtSig->{SIGNALS_SIGNUM_EXT}->{content} ne "")
                        {
                            if(signals_conf_basetypes::IsValid( "VI", $virtSig->{SIGNALS_SIGNUM_EXT},
                                               {limlow => 0, limhigh => 65535}))
                            {
                                $PtVirtSig->SetSigNumExt($virtSig->{SIGNALS_SIGNUM_EXT}->{content});
                            }
                            else
                            {
                                #invalid value
                                $PtVirtSig->SetSigNumExt(-1);
                                $PtVirtSig->AddWarning( "Configured external signal number <<" .
                                                        $virtSig->{SIGNALS_SIGNUM_EXT}->{content} .
                                                        ">> was out of range. [0 ... 65535] and therefore" .
                                                        " removed."
                                                    );
                            }
                        }
                        else
                        {
                            #Empty value
                            $PtVirtSig->SetSigNumExt(-1);
                            $PtVirtSig->AddWarning( "Configured external signal number was empty, i.e. " .
                                            "CONF-ITEM <SIGNALS_SIGNUM_EXT> is present but no content.");
                        }
                    }
                    else
                    {
                        #Undefined value -
                        $PtVirtSig->SetSigNumExt(-1);
                    }


                  #Check if the freeze configuration supports the Signals and store it (or not)
                  if($freezeConfig->IsDiscardSignal($sigName))
                  {
                    #Store the Signal in the list of not used due to project usecase OEM and not being
                    #present in the freeze configuration
                    $freezeConfig->AddSignalUnusedInProject($sigName, $virtSig->{FileRef});
                  }
                  else
                  {
                    #Put virtual signal in control hash
                    $PtCtrl->AddVirtualSignal($PtVirtSig);
                  }
                }
              }
            }
          }
        }
        #If the signal was fine in all the check above, it'll be stored already. If not, store
        #it in the unused section...
        if($discard != 0)
        {
          $PtCtrl->AddVirtualSignalUnused({
                                            SIGNAME =>  $sigName,
                                            COMPNAME=>  $module ,
                                            FILEREF =>  $virtSig->{FileRef},
                                            REASON  =>  $reason,
                                          });
        }
      }
      else
      {
        #A virtual signal without name was configured - enough reason for stopping coreproc
        signals_std_process::Exit("A virtual signal without name was configured in file: " .
                            $virtSig->{FileRef})
      }
    }
  }
  conf_process::Log("# ...done");
  ##################################################################################################
  # Phase 8b: Handle all array type Signals
  ##################################################################################################
  conf_process::Log("# Phase 8b: Checking array Signals...");
  if(defined($PtHash->{SIGNALS}->{SIGNALS_ARRAY_IMPLEMENT}))
  {
    my $ptError;
    foreach $arrSig (@{$PtHash->{SIGNALS}->{SIGNALS_ARRAY_IMPLEMENT}->{SIGNALS_ARRAY}})
    {
      #Re-init discard flag and reason
      $discard = 0;
      my  $module   = $arrSig->{Module};
      my $reason_arr;

      #Check the array signal for errors...
        if(defined($arrSig->{SIGNALS_SIGNAME}->{content}) and
          $arrSig->{SIGNALS_SIGNAME}->{content} ne ""
        )
        {
            $sigName =  Clean($arrSig->{SIGNALS_SIGNAME}->{content});
            if(!signals_common::CheckANSI(signals_common::Clean($sigName),
                                $ptError, "NAME"))
            {
                $discard = 1;
                $reason_arr = signals_constants->SIGNALS_ARR_SIGNAME_INCORRECT;
            }
        }
        else
        {
            $discard = 1;
            $reason_arr = signals_constants->SIGNALS_ARR_NOSIGNAME;
            $sigName = $arrSig->{SIGNALS_SIGNAME}->{content};
        }

        if($discard == 0)
        {
            if($PtCtrl->ExistsArraySignal($sigName))
            {
                #A array signal with this name exists already, check if the new one is of higher prio
                #Prio handling is a bit different to std. Signals as array Signals aren't stored
                #temporarily like ECU_VARIABLE and IMPLEMENT, therefore the prio handling is done at
                #this stage
                my  $fileOld  = $PtCtrl->GetArraySignal($sigName)->GetFile();
                my  $prioNew  = $PtCtrl->GetPrio($arrSig->{FileRef});
                my  $prioOld  = $PtCtrl->GetPrio($fileOld);

                if($prioOld == $prioNew)
                {
                  #Same prio for two array Signals - this doesn't work...
                  signals_std_process::Exit
                  (
                    "There are two array Signals having the same name and the same priority:\n".
                    WhoAmI() . " can't decide which is the correct Signal, therefore the SWB must ".
                    "abort at this point.\nPlease check the configuration of " . $sigName . " in the ".
                    "following files:\n  " . $fileOld . "\n  " . $arrSig->{FileRef} . "\n"
                  );
                }
                elsif($prioOld > $prioNew)
                {
                  #Everything is fine, the first Signal can be kept, the new one will be discarded
                  $discard = 1;
                  $reason_arr = signals_constants->SIGNALS_ARR_NAMEEXISTSARR;
                }
                else
                {
                  #New Signal is of higher priority - this is a bit more complex now as we need to
                  #delete the old one and store the new one...
                  $PtCtrl->DelArraySignal($sigName);
                  conf_process::Log("Deleting Array Signal \"" . $sigName . "\" from file\n\"" .
                                    $fileOld . "\"\n".
                                    "as it got overwritten from the same Signal in file:\n\"" .
                                    $arrSig->{FileRef} . "\"\n");
                  #Put it - with the old filename - into the unused list...
                  $PtCtrl->AddArraySignalUnused({
                                                    SIGNAME     =>  $sigName,
                                                    COMPNAME    =>  $module,
                                                    FILEREF     =>  $fileOld,
                                                    MESSAGENAME => $arrSig->{MESSAGENAME},
                                                    REASON      =>  signals_constants->SIGNALS_ARR_NAMEEXISTSARR,
                                                  });
                  #Now go on with processing, simply store the new Signal...
                }
            }
            if($discard == 0)
            {
                #So far, no problem with this signal...
                if(!defined($arrSig->{SIGNALS_MESSAGE_NAME}->{content}) or
                            $arrSig->{SIGNALS_MESSAGE_NAME}->{content} eq ""
                  )
                {
                  #No message name given...
                  $discard = 1;
                  $reason_arr = signals_constants->SIGNALS_ARR_NOMESS_NAME;
                }
                elsif(!signals_common::CheckANSI(signals_common::Clean($arrSig->{SIGNALS_MESSAGE_NAME}->{content}),
                                $ptError, "NAME"))
                {
                    #Message name doesnot conform to ANSI standard
                    $discard = 1;
                    $reason_arr = signals_constants->SIGNALS_ARR_MESSNAME_INCORRECT;
                }
                else
                {
                    $arrmessname = $arrSig->{SIGNALS_MESSAGE_NAME}->{content};
                    #check if the message name is in the required format .i.e arr[0],arr[1] etc
                    if(!($arrmessname =~ /\[\d+\]/))
                    {
                        $discard = 1;
                        $reason_arr = signals_constants->SIGNALS_ARR_MESSNAME_FORMAT_INCORRECT;
                    }
                }
                if(!defined($arrSig->{SIGNALS_ARRAY_LENGTH}->{content}) or
                              $arrSig->{SIGNALS_ARRAY_LENGTH}->{content} eq ""
                   )
                {
                    #No length given...
                    $discard = 1;
                    $reason_arr = signals_constants->SIGNALS_ARR_NO_LENGTH;
                }
                else
                {
                    if(Clean($arrSig->{SIGNALS_ARRAY_LENGTH}->{content}) == 0)
                    {
                        #length given is 0
                        $discard = 1;
                        $reason_arr = signals_constants->SIGNALS_ARR_LENGTH_ZERO;
                    }
                }
                if(!defined($arrSig->{SIGNALS_TYPE}->{content}) or
                              $arrSig->{SIGNALS_TYPE}->{content} eq ""
                   )
                {
                    #Type of the signal is not given
                    $discard = 1;
                    $reason_arr = signals_constants->SIGNALS_ARR_TYPE_MISSING;
                }
                else
                {
                    if(!(Clean(($arrSig->{SIGNALS_TYPE}->{content})) =~ /ARRAY/))
                    {
                        #type mentioned is not ARRAY or CURVE or MAP
                        $discard = 1;
                        $reason_arr = signals_constants->SIGNALS_ARR_TYPE_INCORRECT;
                    }
                }
                if(!defined($arrSig->{SIGNALS_ARR_DATATYPE}->{content}) or
                          $arrSig->{SIGNALS_ARR_DATATYPE}->{content} eq ""
                   )
                {
                    #datatype is not mentioned
                    $discard = 1;
                    $reason_arr = signals_constants->SIGNALS_ARR_NOMESS_DATATYPE;
                }
                elsif((signals_generator::MapArrayDataType($arrSig->{SIGNALS_ARR_DATATYPE}->{content})) eq "NOTVALID")
                {
                    #No valid datatype given - discard this signal
                    $discard = 1;
                    $reason_arr = signals_constants->SIGNALS_ARR_DATATYPE_INVALID;
                }
                else
                {
                    #Everything is fine...

                    if($discard == 0)
                    {
                        #Create a new array signal and assign it's values
                        $PtArrSig = signals_arrelement->New();
                        $PtArrSig->SetName($sigName);
                        $PtArrSig->SetDesc($arrSig->{DESC}->{content});
                        $PtArrSig->SetMessName($arrSig->{SIGNALS_MESSAGE_NAME}->{content});
                        $PtArrSig->SetLength($arrSig->{SIGNALS_ARRAY_LENGTH}->{content});
                        $PtArrSig->SetFile($arrSig->{FileRef});
                        $PtArrSig->SetModuleRef($arrSig->{Module});
                        $PtArrSig->SetArrayType($arrSig->{SIGNALS_TYPE}->{content});
                        $PtArrSig->SetArrayDataType($arrSig->{SIGNALS_ARR_DATATYPE}->{content});

                        if(defined($arrSig->{SIGNALS_SIGNUM_EXT}->{content} ))
                        {
                            if($arrSig->{SIGNALS_SIGNUM_EXT}->{content} ne "")
                            {
                                if(signals_conf_basetypes::IsValid( "VI", $arrSig->{SIGNALS_SIGNUM_EXT},
                                                   {limlow => 0, limhigh => 65535}))
                                {
                                    $PtArrSig->SetSigNumExt($arrSig->{SIGNALS_SIGNUM_EXT}->{content});
                                }
                                else
                                {
                                    #invalid value
                                    $PtArrSig->SetSigNumExt(-1);
                                    $PtArrSig->AddWarning( "Configured external signal number <<" .
                                                            $arrSig->{SIGNALS_SIGNUM_EXT}->{content} .
                                                            ">> was out of range. [0 ... 65535] and therefore" .
                                                            " removed."
                                                        );
                                }
                            }
                            else
                            {
                                #Empty value
                                $PtArrSig->SetSigNumExt(-1);
                                $PtArrSig->AddWarning( "Configured external signal number was empty, i.e. " .
                                                "CONF-ITEM <SIGNALS_SIGNUM_EXT> is present but no content.");
                            }
                        }
                        else
                        {
                            #Undefined value -
                            $PtArrSig->SetSigNumExt(-1);
                        }

                        #Check if the freeze configuration supports the Signals and store it (or not)
                        if($freezeConfig->IsDiscardSignal($sigName))
                        {
                            #Store the Signal in the list of not used due to project usecase OEM and not being
                            #present in the freeze configuration
                            $freezeConfig->AddSignalUnusedInProject($sigName, $arrSig->{FileRef});
                        }
                        else
                        {
                            #Put array signal in control hash
                            $PtCtrl->AddArraySignal($PtArrSig);
                        }
                    }
                }
            }
        }

        #If the signal was fine in all the check above, it'll be stored already. If not, store
        #it in the unused section...
            if($discard != 0)
            {
              $PtCtrl->AddArraySignalUnused({
                                                SIGNAME   =>  $sigName,
                                                COMPNAME  =>  $module,
                                                FILEREF   =>  $arrSig->{FileRef},
                                                REASON    =>  $reason_arr,
                                              });
            }
    }
   }
  conf_process::Log("# ...done");
  ##################################################################################################
  # Phase 8c: Handle all Signals which read FID Status
  ##################################################################################################

  conf_process::Log("# Phase 8c: Checking Fid Signals...");
  if(defined($PtHash->{SIGNALS}->{SIGNALS_FID_STATUS_IMPLEMENT}))
  {
    foreach my $fidSig (@{$PtHash->{SIGNALS}->{SIGNALS_FID_STATUS_IMPLEMENT}->{SIGNALS_FID_STATUS}})
    {
      #Re-init discard flag and reason
      $discard = 0;
      $reason  = 0;

      #Check the Fid signal for errors...
      if(defined($fidSig->{SIGNALS_SIGNAME}->{content}) and
          $fidSig->{SIGNALS_SIGNAME}->{content} ne ""
        )
      {
          $sigName =  Clean($fidSig->{SIGNALS_SIGNAME}->{content});

          if($PtCtrl->ExistsFidSignal($sigName))
          {
            #A Fid signal with this name exists already, check if the new one is of higher prio
            #Prio handling is a bit different to std. Signals as Fid Signals aren't stored
            #temporarily like ECU_VARIABLE and IMPLEMENT, therefore the prio handling is done at
            #this stage
            my  $fileOld  = $PtCtrl->GetFidSignal($sigName)->GetFile();
            my  $prioNew  = $PtCtrl->GetPrio($fidSig->{FileRef});
            my  $prioOld  = $PtCtrl->GetPrio($fileOld);

            if($prioOld == $prioNew)
            {
              #Same prio for two Fid Signals - this doesn't work...
              signals_std_process::Exit
              (
                "There are two Fid Signals having the same name and the same priority:\n".
                WhoAmI() . " can't decide which is the correct Signal, therefore the SWB must ".
                "abort at this point.\nPlease check the configuration of " . $sigName . " in the ".
                "following files:\n  " . $fileOld . "\n  " . $fidSig->{FileRef} . "\n"
              );
            }
            elsif($prioOld > $prioNew)
            {
              #Everything is fine, the first Signal can be kept, the new one will be discarded
              $discard = 1;
              $reason = signals_constants->SIGNALS_FID_SIGNAMEEXISTS;
            }
            else
            {
              #New  Signal is of higher priority - this is a bit more complex now as we need to
              #delete the old one and store the new one...
              $PtCtrl->DelFidSignal($sigName);
              conf_process::Log("Deleting Fid Signal \"" . $sigName . "\" from file\n\"" .
                                $fileOld . "\"\n".
                                "as it got overwritten from the same Signal in file:\n\"" .
                                $fidSig->{FileRef} . "\"\n");
              #Put it - with the old filename - into the unused list...
              $PtCtrl->AddFidSignalUnused({
                                                SIGNAME =>  $sigName,
                                                FILEREF =>  $fileOld,
                                                REASON  =>  signals_constants->SIGNALS_FID_SIGNAMEEXISTS,
                                              });
              #Now go on with processing, simply store the new Signal...
            }
          }
          if($discard == 0)
          {
            #So far, no problem with this Fid signal...
            if(!defined($fidSig->{SIGNALS_FID_NAME}->{content}) or
                        $fidSig->{SIGNALS_FID_NAME}->{content} eq ""
              )
            {
              #No fid name given...
              $discard = 1;
              $reason = "FID_NAME which is mandatory tag is missing !";
            }
            else
            {

                #Everything is fine...
                if($discard == 0)
                {
                  #Create a new Fid signal and assign it's values
                  $PtFidSig = signals_std_ctrl_sub_fidsignal->New();
                  $PtFidSig->SetName($sigName);
                  $PtFidSig->SetFidName($fidSig->{SIGNALS_FID_NAME}->{content});
                  $PtFidSig->SetDesc($fidSig->{DESC}->{content});
                  $PtFidSig->SetFile($fidSig->{FileRef});
                  $PtFidSig->SetModuleRef($fidSig->{Module});
                  
                  if(defined($fidSig->{SIGNALS_SIGNUM_EXT}->{content} ))
                  {
                    if($fidSig->{SIGNALS_SIGNUM_EXT}->{content} ne "")
                    {
                        if(signals_conf_basetypes::IsValid( "VI", $fidSig->{SIGNALS_SIGNUM_EXT},
                                           {limlow => 0, limhigh => 65535}))
                        {
                            $PtFidSig->SetSigNumExt($fidSig->{SIGNALS_SIGNUM_EXT}->{content});
                        }
                        else
                        {
                            #invalid value
                            $PtFidSig->SetSigNumExt(-1);
                            $PtFidSig->AddWarning( "Configured external signal number <<" .
                                                    $fidSig->{SIGNALS_SIGNUM_EXT}->{content} .
                                                    ">> was out of range. [0 ... 65535] and therefore" .
                                                    " removed."
                                                );
                        }
                    }
                    else
                    {
                        #Empty value
                        $PtFidSig->SetSigNumExt(-1);
                        $PtFidSig->AddWarning( "Configured external signal number was empty, i.e. " .
                                        "CONF-ITEM <SIGNALS_SIGNUM_EXT> is present but no content.");
                    }
                 }
                 else
                 {
                    #Undefined value -
                    $PtFidSig->SetSigNumExt(-1);
                 }
                 #Put Fid signal in control hash
                 $PtCtrl->AddFidSignal($PtFidSig);
                
                }
            }
          }

        #If the signal was fine in all the check above, it'll be stored already. If not, store
        #it in the unused section...
        if($discard != 0)
        {
          $PtCtrl->AddFidSignalUnused({
                                            SIGNAME =>  $sigName,
                                            FILEREF =>  $fidSig->{FileRef},
                                            REASON  =>  $reason,
                                          });
        }
      }
      else
      {
        #A Fid signal without name was configured - enough reason for stopping coreproc
        signals_std_process::Exit("A FId signal without name was configured in file: " .
                            $fidSig->{FileRef})
      }
    }
  }

  ##################################################################################################
  # Now, we've checked if every message has an implementation and if every implementation has
  # a message. Each signal has been created, now it's time to do some final faultchecks and
  # to create things like signal numbers, verbal conversions, external declarations...
  ##################################################################################################
  ##################################################################################################
  # Phase 9: Do a final faultcheck
  ##################################################################################################
  conf_process::Log("# Phase 9: Final faultcheck...");
  DoFaultCheck($PtCtrl);
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 9b: Handle all customer Bit Combiner Signals
  ##################################################################################################
  conf_process::Log("# Phase 9b: Processing combiner Signals...");
  #First, check service Signals
  if(defined($PtHash->{SIGNALS}{SIGNALS_BITCOMBINER_SIGNALS}))
  {
    signals_bitcomb_conf::ReadConfig($PtHash->{SIGNALS}{SIGNALS_BITCOMBINER_SIGNALS}, $PtCtrl);
  }
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 9c: Assign PID numbers
  # New for Signals 1.9.0:
  # - Handling of Bitcombined PIDs within HandlePID
  # New for Signals 1.16.0:
  # - Handling of PID array length request
  ##################################################################################################
  conf_process::Log("# Phase 9c: Assigning PID  numbers...");
  signals_std_pidctrl_common::HandlePID($PtCtrl);
  if($PtCtrl->IsPIDArrayConfRequest())
  {
    my $req = $PtCtrl->GetPIDArrayRequest();
    if($req->GetType() eq "ABSOLUTE")
    {
      #Absolute configuration, countercheck with calculated length and set the configured one if
      #greater than the calculated one.
      if($req->GetValue() > $PtCtrl->PIDArrayGetLengthByCalc())
      {
        $PtCtrl->PIDArraySetLengthByConf($req->GetValue());
        $PtCtrl->PIDArraySetIsAdjByConf(1);
      }
      else
      {
        $req->Warn
        (
          signals_std_log->New
          (
            {
              message =>  "Project configuration for OBD PID array length was set absolutely " .
                          "to " . $req->GetValue() . " elements.\n" .
                          "The calculated length is already " . $PtCtrl->PIDArrayGetLengthByCalc() .
                          " so this size is being taken therefore.",
              type    =>  "hint",
              fileref =>  $PtHash->{SIGNALS}{SIGNALS_GENERAL}{SIGNALS_PID_ARRAY}{SIGNALS_PID_ARRAY_LENGTH_ABSOLUTE}{fileref},
              elmtype =>  "SIGNALS_PID_ARRAY_LENGTH_RELATIVE",
              elmname =>  "",
            }
          )
        );
      }
    }
    else
    {
      #Relative request
      if(($req->GetValue() + $PtCtrl->PIDArrayGetLengthByCalc()) <= 255)
      {
        $PtCtrl->PIDArraySetLengthByConf($req->GetValue() + $PtCtrl->PIDArrayGetLengthByCalc());
        $PtCtrl->PIDArraySetIsAdjByConf(1);
      }
      else
      {
        $PtCtrl->PIDArraySetLengthByConf(255);
        $PtCtrl->PIDArraySetIsAdjByConf(0);
        $req->Warn
        (
          signals_std_log->New
          (
            {
              message =>  "Project configuration for OBD PID array length was set relatively.\n" .
                          "I.e. an additional number of " . $req->GetValue() .
                          " were meant to be added to the length, but adding this to the "  .
                          "calculated length of " . $PtCtrl->PIDArrayGetLengthByCalc() .
                          " did exceed the allowed length of 255 items. Resulting length is 255 ".
                          "elements now.",
              type    =>  "warning",
              fileref =>  $PtHash->{SIGNALS}{SIGNALS_GENERAL}{SIGNALS_PID_ARRAY}{SIGNALS_PID_ARRAY_LENGTH_RELATIVE}{fileref},
              elmtype =>  "SIGNALS_PID_ARRAY_LENGTH_RELATIVE",
              elmname =>  "",
            }
          )
        );
      }
    }
  }

  conf_process::Log("# ...done");

  ##################################################################################################
  # At this stage, all types of Signals have been created:
  # - Std. Signals
  # - Virtual Signals
  # - Array Signals
  # - Bitcombiner Signals (service and OBD type)
  ##################################################################################################

  ##################################################################################################
  # Phase: 9z Handle of remaining freeze configuration Signals
  ##################################################################################################
  conf_process::Log("# Phase 9z: Handling of all remaining freeze Signals...");
  #Loop all freeze Signals that haven't been transfered yet.
  #One possible reason for that:
  # * Freeze Signal points to a non existing Signal
  foreach my $sigName ($freezeConfig->GetListFreezeSignals_NotTransfered())
  {
    #Referenced Signal does not exist at all
    $freezeConfig->AddFaultyTransfer($sigName, [ "Signal $sigName does not exist\n"]);
  }
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 10:  Compress conversions, sort the conversion indices stored in the Signals and assign
  #             the compressed conversions to the Signals
  ##################################################################################################
   conf_process::Log("# Phase 10: Compressing conversion formulae, assigning indices to Signals...");
  $PtCtrl->CompressConv();
  $PtCtrl->SortConversionIdx();
  $PtCtrl->AssignConversionIdx();
  conf_process::Log("# ...done");
  
  #################################################################################################
  # Check if both DIA and CAN are configured and whether they are equal.
  #################################################################################################
  CheckStdTypEquality($PtCtrl);

  #################################################################################################
  ##################################################################################################
  # Phase 11: Assign internal signal numbers
  ##################################################################################################
  conf_process::Log("# Phase 11: Assigning internal signal numbers...");
   AssignSigNums($PtCtrl);
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 12: Assign external signal numbers
  ##################################################################################################
  conf_process::Log("# Phase 12: Assigning external signal numbers...");
  HandleSigNumExt($PtCtrl);
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 13: Assign postfixes
  # HMN2FE - Hint: might be removed - postfixes aren't used any longer
  ##################################################################################################
  conf_process::Log("# Phase 13: Assigning postfixes for multi used messages...");
  AssignPostFixes($PtCtrl);
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 14: Create extern declarations for each message and verbal conversions and check if
  #           message arrays all have the same datatype
  ##################################################################################################
  conf_process::Log("# Phase 14: Creating external declarations...");
  CreateExternDeclarations($PtCtrl);
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 15: Create verbal conversions for all signals that are configured so far
  ##################################################################################################
  conf_process::Log("# Phase 15: Create verbal conversions..");
  CreateVerbalConversions($PtCtrl);
  conf_process::Log("# ...done");


  ##################################################################################################
  # Phase 16z: Error handling. If errors occured so far, Signals will be ended
  ##################################################################################################
  conf_process::Log("# Phase 16z: Error handling...");
  ErrorHandling($PtCtrl);
  conf_process::Log("# ...done");

  ##################################################################################################
  #Phase 16z1: ComDia
  ##################################################################################################
  $freezeConfig->checkMissingFreezeName($freezeConfig);
  checkDoubleSdCaption($freezeConfig);
  checkIncompleteSD($freezeConfig);

  my $ComDia_Sig = signals_generator::CreateExportHref($PtCtrl);
  $ComDia_Sig = signals_generator::getComDiaHref($ComDia_Sig, $freezeConfig);
  $PtCtrl->{comdia} = $ComDia_Sig;

  ##################################################################################################
  # Phase 17: Push information to other components
  ##################################################################################################
  conf_process::Log("# Phase 17: Push information to other components...");
  signals_std_modulepush::Push2Modules($PtCtrl, WhoAmI());
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 17a: Push information to i14229
  ##################################################################################################
   conf_process::Log("# Phase 17a: Push information to I14229");
   signals_std_modulepush::PushI14229($PtCtrl, WhoAmI());
   conf_process::Log("# ...done");
   
  ##################################################################################################
  # Phase 17b: Push information to DCM
  ##################################################################################################
  #Check for the feature configuration of DID configuration export whose default value is YES
  if($PtCtrl->GetSignalsFeature('SIGNALS_DID_CONFIG_EXPORT_SUPPORTED') eq 'YES')
  {
    conf_process::Log("# Phase 17b: Push information to Dcm");
    signals_std_modulepush::PushDcm($PtCtrl, WhoAmI());
    conf_process::Log("# ...done");
  }
   
  ##################################################################################################
  # Phase 18: File generation
  ##################################################################################################
  conf_process::Log("# Phase 18: Creating file content...");
  signals_generator::CreateFileContent($PtCtrl, $Report);
  conf_process::Log("# ...done");

  ##################################################################################################
  # Phase 19: Report generation
  ##################################################################################################
  conf_process::Log("# Phase 20: Creating report content...");
  signals_report::CreateReport($PtCtrl, $Report, WhoAmI());
  if($PtCtrl->GetSignalsFeature('SIGNALS_AUTOPIDTABLE_SUPPORTED') eq 'YES')
  {
    #Creating signals_pidtable.xml
    signals_report::CreatePIDTable($PtCtrl, $Report, WhoAmI());
  }
  else
  {
    signals_report::CreateEmptyPIDTable($PtCtrl, $Report, WhoAmI());
  }

    #Define file names and contents
    @hashGenerateFiles_a = (
        {
            FILE => $$PtIncDir . $gen_files{"headers"}[0],
            CONTENT => $Report->{hfile}->{content},
        },
        {
            FILE => $$PtIncDir . $gen_files{"headers"}[1],
            CONTENT => $Report->{hprivfile}->{content},
        },
        {
             FILE => $$PtIncDir . $gen_files{"headers"}[2],
             CONTENT => $Report->{hprotfile}->{content},
         },
        {
            FILE => $$PtSrcDir . $gen_files{"csources"}[0],
            CONTENT => $Report->{cfile}->{content},
        },
        {
            FILE => $$PtReportDir . "/signals_report.txt",
            CONTENT => $Report->{report}->{content},
        },
        {
            FILE => $$PtReportDir . "/signals_std_pidtable_fs.xml",
            CONTENT => $Report->{pidtable}->{content},
        },
        {
            FILE => $$PtPavastDir . $gen_files{"pavastvariant"}[0],
            CONTENT => $Report->{pavast},
        },
        {
            FILE => $$PtPavalaDir . $gen_files{"pavala"}[0],
            CONTENT => $Report->{pavala_de},
        },
        {
            FILE => $$PtPavalaDir . $gen_files{"pavala"}[1],
            CONTENT => $Report->{pavala_en},
        },
        {
            FILE => $$PtPavalaDir . $gen_files{"pavala"}[2],
            CONTENT => $Report->{pavala_it},
        },
        {
            FILE => $$PtPavalaDir . $gen_files{"pavala"}[3],
            CONTENT => $Report->{pavala_fr},
        },
        {
            FILE    => $$PtExportDir . $gen_files{"exports"}[0],
            CONTENT => $Report->{export},
        },
        {
            FILE    => $$PtReportDir . "/signals_export.csv",
            CONTENT => $PtCtrl->GetCSV(),
        },
      );
  

  conf_process::Log("# ...done");
  #Dump the CTRL hash
  if ($debug == 1)
  {
      conf_process::CreateDumpFileLocalHash($gen_dumps_target . "signals_hashdump.txt", $PtCtrl);
  }
}

####################################################################################################
# checkIncompleteSD
#   check if contents of SD element contain complete caption/value pair. Report found problem elements
# using conf_process::Exit interface
# $_[0] $freezeConfig
####################################################################################################
sub checkIncompleteSD
{
    my $freezeConfig = shift;

    foreach my $fr_name ($freezeConfig->GetListFreezeSignals())
    {
        my $fr = $freezeConfig->GetFreezeSignal($fr_name);

        if(exists $fr->{SIGNALS_FREEZESIGNAL_SDS} and exists $fr->{SIGNALS_FREEZESIGNAL_SDS}->{SIGNALS_FREEZESIGNAL_SD})
        {
            my @af = @{$fr->{SIGNALS_FREEZESIGNAL_SDS}->{SIGNALS_FREEZESIGNAL_SD}};

            foreach my $sd (@af)
            {
                my $cap = $sd->{SIGNALS_FREEZESIGNAL_SD_CAPTION}->{content};
                my $val = $sd->{SIGNALS_FREEZESIGNAL_SD_VALUE}->{content};

                if(!defined $cap or $cap eq q{} or
                   !defined $val or $val eq q{})
                {
                    conf_process::Exit("Signals : $fr_name : Incomplete freeze special data caption/value pairs in $fr->{FileRef}");
                }
            }

        }
    }

    return;
}

####################################################################################################
# checkDoubleSdCaption
#   check if double sd caption elements exists, use conf_process::Exit if found any.
# $_[0] Href to freezeConfig
####################################################################################################
sub checkDoubleSdCaption
{
    my $freezeConfig = shift;

    foreach my $fr_name ($freezeConfig->GetListFreezeSignals())
    {
      my $fr = $freezeConfig->GetFreezeSignal($fr_name);

        if(exists $fr->{SIGNALS_FREEZESIGNAL_SDS} and exists $fr->{SIGNALS_FREEZESIGNAL_SDS}->{SIGNALS_FREEZESIGNAL_SD})
        {
            my @aref1 = @{$fr->{SIGNALS_FREEZESIGNAL_SDS}->{SIGNALS_FREEZESIGNAL_SD}};
            my @aref2 = @{$fr->{SIGNALS_FREEZESIGNAL_SDS}->{SIGNALS_FREEZESIGNAL_SD}};

            foreach my $sd1 (@aref1) {
                my $cap1 = $sd1->{SIGNALS_FREEZESIGNAL_SD_CAPTION}->{content};
                my $count = 0;
                foreach my $sd2 (@aref2) {
                    my $cap2 = $sd2->{SIGNALS_FREEZESIGNAL_SD_CAPTION}->{content};
                    if($cap1 eq $cap2)
                    {
                        $count++;
                    }
               }
               if($count > 1)
               {
                   conf_process::Exit("Signals : $fr_name : Double definition of freeze special data caption in $fr->{FileRef}");
               }
            }

        }
    }

    return;
}

####################################################################################################
# getFreezeElements
# Routine checks if input data include freeze part and returns href to it (if any)
# $_[0] href to input data
# Returns aref to ETC_FREEZE_ELEMENT of signals_std.dtd
####################################################################################################
sub getArefFreezeElements
{
    my $href = shift;

    if(freezesNotExist($href))
    {
        return undef;
    }

    return $href->{SIGNALS}->{SIGNALS_FREEZECONFIGURATION}->{SIGNALS_FREEZESIGNALS}->{SIGNALS_FREEZESIGNAL};
}

####################################################################################################
# freezesNotExist
#   check if input has any freeze structures
# $_[0] Href to input hash
# Returns
#  boolean
####################################################################################################
sub freezesNotExist
{
    my $href = shift;

    if(!exists $href->{SIGNALS}->{SIGNALS_FREEZECONFIGURATION}
        or !exists $href->{SIGNALS}->{SIGNALS_FREEZECONFIGURATION}->{SIGNALS_FREEZESIGNALS}
        or !exists $href->{SIGNALS}->{SIGNALS_FREEZECONFIGURATION}->{SIGNALS_FREEZESIGNALS}->{SIGNALS_FREEZESIGNAL})
    {
        return 1;
    }

    return 0;
}

####################################################################################################
# ReadTemplate
#     Reads the template file and returns it's content
# $_[0] Name and path of template file
####################################################################################################
sub ReadTemplate
{
  my  $FileName = $_[0];      #Name and path of template file
  my  $ret;                   #Content of file

  return conf_process::GetFileContent(WhoAmI(), $FileName);
}

#################################################################################################
# CheckStdTypEquality
#     Check if both DIA and CAN are configured and whether they are equal.
#
# Updates the Signal hash with a flag which tells whether it has same standardisation type.
#################################################################################################
sub CheckStdTypEquality
{
    my  $PtHash = $_[0];
    my  $signal;            #Hash for a signal
    my  $sigName;           #Signal name

    foreach $sigName ($PtHash->GetSignals())
    {
        $signal = $PtCtrl->GetSignal($sigName);

        
        if(!(defined($signal->{'IS_DIAEQCAN'})))
        {
        
            my $ext_DIA = $signal->GetExternType("DIA");
            my $ext_CAN = $signal->GetExternType("CAN");
            my $cnvIdx_DIA = $signal->GetConvIdx("DIA");
            my $cnvIdx_CAN = $signal->GetConvIdx("CAN");
            if(($ext_DIA eq $ext_CAN) && ($cnvIdx_DIA == $cnvIdx_CAN))
            {
                $signal->{'IS_DIAEQCAN'} = 'YES';
            }
            else
            {
                $signal->{'IS_DIAEQCAN'} = 'NO';
            }
        }
    }
}


####################################################################################################
# AssignSigNums
#     Assigns the correct internal signal number to each signal
#     It chooses between DIAP and non-DIAP realised signals and distributes the number with the
#     correct offset.
# $_[0] Pointer to signal hash
####################################################################################################
sub AssignSigNums
{
  my  $PtHash = $_[0];
  my  $signal;            #Hash for a signal
  my  $sigNum;            #Signal number
  my  $sigName;           #Signal name
  my  $sigNumCount  = 0;

  ##################################################################################################
  # Separate handling for Signals_Default:
  ##################################################################################################
  $PtCtrl->GetSignal(signals_std_defaultconf->GetDefaultName())->SetSigNum($sigNumCount);
  $PtCtrl->AddSigNumInt($sigNumCount++, signals_std_defaultconf->GetDefaultName());

  ##################################################################################################
  # Now set the Signal numbers for all standard Signals
  # The sorting Order will be :
  # Signals having same DIA, CAN configurations and 
  #                (i)  No limits , No unit conversion
  #                (ii) Has limits, No unit conversion
  #                (iii)Has limits, Has unit conversion
  #                (iv) No limits, Has unit conversion
  # Signals having different DIA, CAN configurations and 
  #                (i)  No limits , No unit conversion
  #                (ii) Has limits, No unit conversion
  #                (iii)Has limits, Has unit conversion
  #                (iv) No limits, Has unit conversion
  ##################################################################################################
  foreach $sigName ($PtCtrl->GetSignals())
  {
    #fetch signal hash, will be a std. Signal, always
    $signal = $PtCtrl->GetSignal($sigName);
    
    if(($sigName ne signals_std_defaultconf->GetDefaultName() &&
      (( $signal->GetLimitTesterValue("DIA") or ($signal->GetLimitTesterValue("CAN"))) != 1) &&
      (($signal->GetUnitConvFlag("DIA") or ($signal->GetUnitConvFlag("CAN")))!= 1)) && ($signal->{'IS_DIAEQCAN'} eq 'YES'))
    {
      $signal->SetSigNum($sigNumCount);
      $PtCtrl->AddSigNumInt($sigNumCount, $sigName);
      $sigNumCount++;
    }
  }
  $PtCtrl->SetMaxSigNumIntNoLimDSC($sigNumCount - 1);
  
  foreach $sigName ($PtCtrl->GetSignals())
  {
    #fetch signal hash, will be a std. Signal, always
    $signal = $PtCtrl->GetSignal($sigName);
    if(($sigName ne signals_std_defaultconf->GetDefaultName() &&
      (( $signal->GetLimitTesterValue("DIA") or ($signal->GetLimitTesterValue("CAN"))) == 1) &&
      (($signal->GetUnitConvFlag("DIA") or ($signal->GetUnitConvFlag("CAN")))!= 1))&& ($signal->{'IS_DIAEQCAN'} eq 'YES'))
    {
      $signal->SetSigNum($sigNumCount);
      $PtCtrl->AddSigNumInt($sigNumCount, $sigName);
      $sigNumCount++;
    }
  }
  $PtCtrl->SetMaxSigNumIntNoUnitConvDSC($sigNumCount - 1);
  foreach $sigName ($PtCtrl->GetSignals())
  {
    #fetch signal hash, will be a std. Signal, always
    $signal = $PtCtrl->GetSignal($sigName);

    if(($sigName ne signals_std_defaultconf->GetDefaultName() &&
      (( $signal->GetLimitTesterValue("DIA") or ($signal->GetLimitTesterValue("CAN"))) == 1) &&
      (($signal->GetUnitConvFlag("DIA") or ($signal->GetUnitConvFlag("CAN")))== 1))&& ($signal->{'IS_DIAEQCAN'} eq 'YES'))

    {
      $signal->SetSigNum($sigNumCount);
      $PtCtrl->AddSigNumInt($sigNumCount, $sigName);
      $sigNumCount++;
    }
  }
  $PtCtrl->SetMaxSigNumIntLimDSC($sigNumCount - 1);
    foreach $sigName ($PtCtrl->GetSignals())
  {
    #fetch signal hash, will be a std. Signal, always
    $signal = $PtCtrl->GetSignal($sigName);
    if(($sigName ne signals_std_defaultconf->GetDefaultName() &&
      (( $signal->GetLimitTesterValue("DIA") or ($signal->GetLimitTesterValue("CAN"))) != 1) &&
      (($signal->GetUnitConvFlag("DIA") or ($signal->GetUnitConvFlag("CAN")))== 1))&& ($signal->{'IS_DIAEQCAN'} eq 'YES'))
    {
      $signal->SetSigNum($sigNumCount);
      $PtCtrl->AddSigNumInt($sigNumCount, $sigName);
      $sigNumCount++;
    }
  }
  #All signal numbers are assigned, now set the correct maximum number in control hash
  $PtCtrl->SetMaxSigNumIntDSC($sigNumCount - 1);
   ####################################################### DIA != CAN #################################
  foreach $sigName ($PtCtrl->GetSignals())
  {
    #fetch signal hash, will be a std. Signal, always
    $signal = $PtCtrl->GetSignal($sigName);
    
    if(($sigName ne signals_std_defaultconf->GetDefaultName() &&
      (( $signal->GetLimitTesterValue("DIA") or ($signal->GetLimitTesterValue("CAN"))) != 1) &&
      (($signal->GetUnitConvFlag("DIA") or ($signal->GetUnitConvFlag("CAN")))!= 1)) && ($signal->{'IS_DIAEQCAN'} ne 'YES'))
    {
      $signal->SetSigNum($sigNumCount);
      $PtCtrl->AddSigNumInt($sigNumCount, $sigName);
      $sigNumCount++;
    }
  }
  $PtCtrl->SetMaxSigNumIntNoLimDNSC($sigNumCount - 1);
  
  foreach $sigName ($PtCtrl->GetSignals())
  {
    #fetch signal hash, will be a std. Signal, always
    $signal = $PtCtrl->GetSignal($sigName);
    if(($sigName ne signals_std_defaultconf->GetDefaultName() &&
      (( $signal->GetLimitTesterValue("DIA") or ($signal->GetLimitTesterValue("CAN"))) == 1) &&
      (($signal->GetUnitConvFlag("DIA") or ($signal->GetUnitConvFlag("CAN")))!= 1))&& ($signal->{'IS_DIAEQCAN'} ne 'YES'))
    {
      $signal->SetSigNum($sigNumCount);
      $PtCtrl->AddSigNumInt($sigNumCount, $sigName);
      $sigNumCount++;
    }
  }
  $PtCtrl->SetMaxSigNumIntNoUnitConvDNSC($sigNumCount - 1);
  
  foreach $sigName ($PtCtrl->GetSignals())
  {
    #fetch signal hash, will be a std. Signal, always
    $signal = $PtCtrl->GetSignal($sigName);

    if(($sigName ne signals_std_defaultconf->GetDefaultName() &&
      (( $signal->GetLimitTesterValue("DIA") or ($signal->GetLimitTesterValue("CAN"))) == 1) &&
      (($signal->GetUnitConvFlag("DIA") or ($signal->GetUnitConvFlag("CAN")))== 1))&& ($signal->{'IS_DIAEQCAN'} ne 'YES'))

    {
      $signal->SetSigNum($sigNumCount);
      $PtCtrl->AddSigNumInt($sigNumCount, $sigName);
      $sigNumCount++;
    }
  }
  $PtCtrl->SetMaxSigNumIntLimDNSC($sigNumCount - 1);
  
  foreach $sigName ($PtCtrl->GetSignals())
  {
    #fetch signal hash, will be a std. Signal, always
    $signal = $PtCtrl->GetSignal($sigName);
    if(($sigName ne signals_std_defaultconf->GetDefaultName() &&
      (( $signal->GetLimitTesterValue("DIA") or ($signal->GetLimitTesterValue("CAN"))) != 1) &&
      (($signal->GetUnitConvFlag("DIA") or ($signal->GetUnitConvFlag("CAN")))== 1))&& ($signal->{'IS_DIAEQCAN'} ne 'YES'))
    {
      $signal->SetSigNum($sigNumCount);
      $PtCtrl->AddSigNumInt($sigNumCount, $sigName);
      $sigNumCount++;
    }
  }
  #All signal numbers are assigned, now set the correct maximum number in control hash
  $PtCtrl->SetMaxSigNumIntDNSC($sigNumCount - 1);
  
  ##################################################################################################
  # Now, handle Bit Combiner Signals, their ID will start after the last std. Signal ID
  ##################################################################################################
  foreach my $bcSigName ($PtCtrl->GetListBCSignals())
  {
    my   $bcSig = $PtCtrl->GetBCSignal($bcSigName);
    $bcSig->SetSigNum($sigNumCount);
    $PtCtrl->AddBCSigNumInt($sigNumCount, $bcSigName);
    $sigNumCount++;

  }
  #Store the maximum BC Signal number
  $PtCtrl->SetMaxSigNumIntBitCombine($sigNumCount - 1);

  ##################################################################################################
  # Handling of all virtual Signals
  ##################################################################################################
  # Separate the Normal and Advanced Virtual functions as they are now placed in separate data
  # structures!
  my @NormVirtAry;
  my @AdvVirtAry;
  foreach my $sigName ($PtCtrl->GetVirtualSignals())
  {
      my $signal = $PtCtrl->GetVirtualSignal($sigName);
      
      if($signal->GetFctAdvanced() eq "FALSE")
      {
          push @NormVirtAry, $sigName;
      }
      else
      {
          push @AdvVirtAry, $sigName;
      }
  }
  #Merge both arrays and process the sorted array at once
  my @VirtAry;
  push @VirtAry, @NormVirtAry;
  push @VirtAry, @AdvVirtAry;
  foreach my $sigName (@VirtAry)
  {
    my  $signal = $PtCtrl->GetVirtualSignal($sigName);
    $signal->SetSigNum($sigNumCount);
    $PtCtrl->AddVirtualSigNumInt($sigNumCount, $sigName);
    $sigNumCount++;
  }
  $PtCtrl->SetSigNumMax_Virtual($sigNumCount - 1);

  ##################################################################################################
  # Handling of all array Signals
  ##################################################################################################
  foreach my $sigName ($PtCtrl->GetArraySignals())
  {
    my  $signal = $PtCtrl->GetArraySignal($sigName);
    $signal->SetSigNum($sigNumCount);
    $PtCtrl->AddArraySigNumInt($sigNumCount, $sigName);
    $sigNumCount++;
  }
  $PtCtrl->SetSigNumMax_Array($sigNumCount - 1);
  ##################################################################################################
  # Handling of all Fid Signals
  ##################################################################################################
  foreach my $sigName ($PtCtrl->GetFIDSignals())
  {
    my  $signal = $PtCtrl->GetFidSignal($sigName);
    $signal->SetSigNum($sigNumCount);
    $PtCtrl->AddFidSigNumInt($sigNumCount, $sigName);
    $sigNumCount++;
  }
  $PtCtrl->SetSigNumMax_Fid($sigNumCount - 1);
}


####################################################################################################
# Hex2Dez
# Checks wether the given parameter is a hexadecimal value and converts it to decimal in case it is.
# $_[0] Value
# Returns the decimal representation of the value
####################################################################################################
sub Hex2Dez
{
  my  $temp = $_[0];
  if($temp =~ /0x/i)
  {
    #Value seems to be hexadecimal and needs to be converted
    $temp = hex("$temp");
  }
  return $temp;
}

####################################################################################################
# Dez2Hex
# Checks wether the given parameter is a hexadecimal value and converts it to decimal in case it is.
# $_[0] Value
# Returns the decimal representation of the value
####################################################################################################
sub Dez2Hex
{
  return (sprintf("0x%02x", $_[0]));
}


####################################################################################################
# DoFaultCheck
#   Proceeds the following additional fault checks:
#   - Multiple datatypes for the same message
#     Action: Entry in CTRL hash for all messages that are found and removal of all signals
#             that are related to those messages. Entry in SIGNALS_NO_IMPLEMENT, so that
#             a correct verbal conversion is guaranteed.
#   - Checking for postfixes in verbal conversions
#     Action: If the message that is used for the signal is used only once, then the postfix - which
#             carries an index for each signal that uses this message - is removed
# $_[0] Pointer to CTRL hash
#
####################################################################################################
sub DoFaultCheck
{
    my  $PtCtrl = $_[0];      #Pointer to Signals configuration hash
    my  $loop;                #Loop variable #1
    my  $loop1;               #Loop variable #2
    my  $temp;                #Temporary hash for storing a signal hash
    my  $typehash = {};       #Temporary type hash
    my  $signal;              #Pointer to signal hash
    my  $sigName;
    my  $index;
    my  $type;
    my  $reason;

    #Check for labels that are declared with different datatypes
    foreach $loop (keys %{$PtCtrl->GetLabels()})
    {
        #Get hash that contains all label information
        $temp = $PtCtrl->GetLabel($loop);
        if($#{$temp} >= 0)
        {
            #There are more than one signals that use the same label. Now check if the all use the same
            #data type
            $typehash = {};
            foreach $loop1 (@{$temp})
            {
                #store all type information in a temporary hash
                push(@{$typehash->{$loop1->{TYPE}}} , $loop1->{SIGNAL});
            }

            if(scalar keys %{$typehash} > 1)
            {
                $reason = "Signal was discarded, because it uses the same label as the following signals " .
                          "but with different datatype:\n";
                #Build list of all signals that use this label
                foreach $type (keys %{$typehash})
                {
                    foreach $sigName (@{$typehash->{$type}})
                    {
                        $reason .= "- " . $sigName . "(uses type: " . $type . ")\n";
                    }
                }

                #Remove all signals that are in this list...
                foreach $type (keys %{$typehash})
                {
                    foreach $sigName (@{$typehash->{$type}})
                    {
                        #Fetch signal, will be a std. Signal, always
                        $signal = $PtCtrl->GetSignal($sigName);
                        #Move signal to UNUSED list
                        $PtCtrl->AddSignalUnused( $signal->GetName,
                                                  $signal->GetLabel,
                                                  $signal->GetModuleRef,
                                                  $signal->GetFileImpl,
                                                  $reason);
                        #delete signal from USED list
                        if($PtCtrl->DelSignal($sigName))
                        {
                           #Log entry...
                        }
                        else
                        {
                            #Log entry...
                        }
                    }
                }
                #Finally, delete the label information from the control hash
                $PtCtrl->DelLabel($loop);
            }
        }
    }
}

####################################################################################################
# CheckStandard
#   Checks whether the configuration information of a standardisation is valid
# $_[0] Pointer to standardisation
# $_[1] Pointer to CTRL hash
#   Returns the following values:
# - SIGNALS_NOIMPL_STD_TYPE     ->  No type is given
# - SIGNALS_NOIMPL_STD_LENGTH   ->  No output length is given
# - SIGNALS_NOIMPL_STD_EXT      ->  No external representation is given
# - SIGNALS_NOIMPL_STD_EXTMIN   ->  No min value for the ext. repr. is given
# - SIGNALS_NOIMPL_STD_EXTMAX   ->  No max value for the ext. repr. is given
# - SIGNALS_NOIMPL_STD_CNV      ->  Something is wrong with the conversion
####################################################################################################
sub CheckStandard
{
  my  ($std, $PtCtrl, $sigName)  = @_;
  my  $conv;
  my  $convNew;
  my  $temp;
  my  $ext;
  my  $dt="";
  if(defined($std->{SIGNALS_EXTERN_TYPE}->{'content'}))
  {
    $ext = $std->{SIGNALS_EXTERN_TYPE}->{'content'};
  }
  else
  {
    $ext = "INTEGER";
  }

if(defined($PtCtrl->{'CTRL'}{'MESSAGES'}{'USED'}{$sigName}))
{
    if(defined($PtCtrl->{'CTRL'}{'MESSAGES'}{'USED'}{$sigName}{'MESSAGE'}{'SIGNALS_DATATYPE'}{'content'}))
    {
        $dt = $PtCtrl->{'CTRL'}{'MESSAGES'}{'USED'}{$sigName}{'MESSAGE'}{'SIGNALS_DATATYPE'}{'content'};
    }
}

 if(($dt eq '_bit') && ($ext ne 'INTEGER'))
 {
    signals_std_process::Exit
                        (
                          $sigName." is a signal which reads a message of type _bit.This signal can't ".
                          "be represented in float on the tester. Configuring such signal is a serious problem leading to software reset.".
                          "Please correct the configuration"
                        );
 }

  #Check if float Signal has Binary conversion
  #Check for type of standardisation
  if(!defined($std->{SIGNALS_STANDARDISATION_TYPE}->{content}) or
      $std->{SIGNALS_STANDARDISATION_TYPE}->{content} eq ""
    )
  {
    return signals_constants->SIGNALS_NOIMPL_STD_TYPE;
  }
  #Check for output length
  if((!defined($std->{SIGNALS_OUTPUT_LENGTH}->{content}) or
      $std->{SIGNALS_OUTPUT_LENGTH}->{content} eq "") &&
      ($ext eq "INTEGER"))
  {
    return signals_constants->SIGNALS_NOIMPL_STD_LENGTH;
  }
  if((defined($std->{SIGNALS_OUTPUT_LENGTH}->{content})) && ($std->{SIGNALS_OUTPUT_LENGTH}->{content} > 32))
  {
    return signals_constants->SIGNALS_WRONG_IMPL_STD_LENGTH;
  }
  #Check for external representations and it's values
  if((!defined($std->{SIGNALS_EXTERNAL_REPRESENTATION})) &&
      (($ext eq "INTEGER")))
  {
    #No external representation is given, now check whether it is needed at all
    if( defined($std->{SIGNALS_COMPUMETHOD_BIN}) or
        defined($std->{SIGNALS_COMPUMETHOD_LIN_INT2EXT})
      )
    {
      #The external representation isn't needed because the signal has an internal to external
      #compumethod given, so the Signal is still fine...
    }
    else
    {
      if(defined($std->{SIGNALS_COMPUMETHOD_REF}->{content}))
      {
        $temp = $PtCtrl->GetConv($std->{SIGNALS_COMPUMETHOD_REF}->{content});
        #Check if a correct CM was returned
        if(defined($temp->{NAME}))
        {
          if($temp->GetType ne signals_constants->SIGNALS_CONVTYPE_LINPHYS)
          {
            #References compumethod was of type internal to external, so having no external
            #representation is fine
          }
          else
          {
            #External CM is refered, but wrong type...
            return signals_constants->SIGNALS_NOIMPL_STD_EXT;
          }
        }
        else
        {
          #External CM was refered but did not exist...
          return signals_constants->SIGNALS_NOIMPL_STD_EXT;
        }
      }
      else
      {
        #No external limits and no  int2ext CM
        return signals_constants->SIGNALS_NOIMPL_STD_EXT;
      }
    }
  }
  else
  {
    if((!defined($std->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content}) or
        $std->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content} eq "") &&
        ($ext eq "INTEGER")
      )
    {
      return signals_constants->SIGNALS_NOIMPL_STD_EXTMAX;
    }
    if((!defined($std->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content}) or
        $std->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content} eq "") &&
        ($ext eq "INTEGER")
      )
    {
      return signals_constants->SIGNALS_NOIMPL_STD_EXTMIN;
    }
  }

  if((!defined($std->{SIGNALS_CONVERSION_LIN}) and
     !defined($std->{SIGNALS_CONVERSION_BIN}) and
     !defined($std->{SIGNALS_CONVERSION_LIN_INT2EXT})))
  {
    #No conversion is assigned directly.
    #Check whether a reference to an "external" compu method is given
    if(defined($std->{SIGNALS_COMPUMETHOD_REF}->{content}) and
               $std->{SIGNALS_COMPUMETHOD_REF}->{content} ne "")
    {
      #A reference is given, copy the content of the reference to the signal
      my  $temp = $PtCtrl->GetConv($std->{SIGNALS_COMPUMETHOD_REF}->{content});
      if(!defined($temp->{NAME}))
      {
        #The refered compumethod does not exist
        return signals_constants->SIGNALS_NOIMPL_STD_CNV;
      }
    }
  }
  else
  {
    if(defined($std->{SIGNALS_CONVERSION_LIN}))
    {
      $conv = $std->{SIGNALS_CONVERSION_LIN};
      #A linear conversion is configured, check if the values are given correct...

      #Check the numerator
      if(defined($conv->{SIGNALS_CONVPARAM_NUMERATOR}))
      {
        #In the following 3 cases at least one value is missing for the numerator
        #it's not possible to use this conversion
        if(!defined($conv->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_B}->{content}))
        {
          return signals_constants->SIGNALS_NOIMPL_CNVLIN_NUM_MISS_VALB;
        }
        if(!defined($conv->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_C}->{content}))
        {
          return signals_constants->SIGNALS_NOIMPL_CNVLIN_NUM_MISS_VALC;
        }
      }
      else
      {
        return signals_constants->SIGNALS_NOIMPL_CNVLIN_NUM_MISS;
      }

      #Check the denomiator
      if(defined($conv->{SIGNALS_CONVPARAM_DENUMERATOR}))
      {
        #In the following 3 cases at least one value is missing for the denominator
        #it's not possible to use this conversion
        if(!defined($conv->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_E}->{content}))
        {
          return signals_constants->SIGNALS_NOIMPL_CNVLIN_DENOM_MISS_VALE;
        }
        if(!defined($conv->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_F}->{content}))
        {
          return signals_constants->SIGNALS_NOIMPL_CNVLIN_DENOM_MISS_VALF;
        }
      }
      else
      {
        return signals_constants->SIGNALS_NOIMPL_CNVLIN_DENOM_MISS;
      }
    }
    elsif(defined($std->{SIGNALS_CONVERSION_BIN}))
    {
      $conv = $std->{SIGNALS_CONVERSION_BIN};
      #A binary conversion is configured, now check whether the values are correct
      #If the content is empty or not given, it'll set to "0"
      if(!defined($conv->{SIGNALS_BITFIELD_STARTPOS}->{content}) or
         $conv->{SIGNALS_BITFIELD_STARTPOS}->{content} eq ""
        )
      {
        #No correct value was given for the start position - set default value
        $conv->{SIGNALS_BITFIELD_STARTPOS}->{content} = 0;
      }
      else
      {
        #Content seems to be given correctly by the user, now remove trailing \n
        chomp $conv->{SIGNALS_BITFIELD_STARTPOS}->{content};
      }

      if(!defined($conv->{SIGNALS_BITFIELD_LENGTH}->{content}) or
         $conv->{SIGNALS_BITFIELD_LENGTH}->{content} eq ""
        )
      {
        #No correct value was given for the bitfield length - set default value
        $conv->{SIGNALS_BITFIELD_LENGTH}->{content} = 0;
      }
      else
      {
        #Content seems to be given correctly by the user, now remove trailing \n
        chomp $conv->{SIGNALS_BITFIELD_LENGTH}->{content};
      }
      #Check if the configured bitfield is within the 32Bit range
      if(($conv->{SIGNALS_BITFIELD_STARTPOS}->{content} + $conv->{SIGNALS_BITFIELD_LENGTH}->{content}) > 32)
      {
          return signals_constants->SIGNALS_NOIMPL_CNVBIN_TOO_LONG;
      }


    }
    elsif(defined($std->{SIGNALS_CONVERSION_LIN_INT2EXT}))
    {
      $conv = $std->{SIGNALS_CONVERSION_LIN_INT2EXT};
      #A binary conversion is configured, now check whether the values are correct
      #If the content is empty or not given, it'll set to "0"
      if(!defined($conv->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content}) or
         $conv->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content} eq ""
        )
      {
        # The default value of factor is changed to 1 as no check for factor==0 is done in the c code
        $conv->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content} = 1;
      }
      else
      {
        #Content seems to be given correctly by the user, now remove trailing \n
        chomp $conv->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content};
      }

      if(!defined($conv->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET}->{content}) or
         $conv->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET}->{content} eq ""
        )
      {
        #No correct value was given for the bitfield length - set default value
        $conv->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET}->{content} = 0;
      }
      else
      {
        #Content seems to be given correctly by the user, now remove trailing \n
        chomp $conv->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET}->{content};
      }
    }
  }
  return signals_constants->SIGNALS_IMPL_FINE;
}


####################################################################################################
# CreateVerbalConversions
#   Calls the function that creates verbal conversions for each signal
# $_[0] Pointer to control hash
####################################################################################################
sub CreateVerbalConversions
{
  my  ($PtCtrl) = @_;
  my  $sigName;
  my  $signal;

  #For standard Signals, first
  foreach $sigName ($PtCtrl->GetSignals())
  {
    #Fetch the signal, always a std. Signal
    $signal = $PtCtrl->GetSignal($sigName);
    $signal->CreateVerbalConversions();
  }
  #Then for bit combiner Signals
  foreach $sigName ($PtCtrl->GetListBCSignals())
  {
    #Fetch the signal
    $signal = $PtCtrl->GetBCSignal($sigName);
    $signal->CreateVerbalConversions();
  }
  #Then for Array Signals
  foreach $sigName ($PtCtrl->GetArraySignals())
  {
    #Fetch the signal
    $signal = $PtCtrl->GetArraySignal($sigName);
    $signal->CreateVerbalConversions();
  }
  #Then for virtual Signals
  foreach $sigName ($PtCtrl->GetVirtualSignals())
  {
    #Fetch the signal
    $signal = $PtCtrl->GetVirtualSignal($sigName);
    $signal->CreateVerbalConversions();
  }
  #Then for FId Signals
  foreach $sigName ( $PtCtrl->GetFIDSignals() )
  {
    #Fetch the signal
    $signal = $PtCtrl->GetFidSignal($sigName);
    $signal->CreateVerbalConversions();
  }
}

####################################################################################################
# CheckPhysical
#   Checks whether the content of the physical representation is filled in correctly
# $_[0] Pointer to implementation
#
# Returns the following values:
#   - SIGNALS_IMPL_FINE if everything is fine
#   - SIGNALS_NOIMPL_NOPHYS if no physical representation is given at all
#   - SIGNALS_NOIMPL_NOPHYSMAX if one is given but the max value is missing
#   - SIGNALS_NOIMPL_NOPHYSMIN if one is given but the min value is missing
#
####################################################################################################
sub CheckPhysical
{
  my  ($impl) = @_;


   if($#{$impl->{SIGNALS_STANDARDISATION}} != 0)
   {
        my $exttype0="";
        my $exttype1="";
        if(defined($impl->{'SIGNALS_STANDARDISATION'}[0]{'SIGNALS_EXTERN_TYPE'}))
        {
            $exttype0 = $impl->{'SIGNALS_STANDARDISATION'}[0]{'SIGNALS_EXTERN_TYPE'}{'content'};
        }
        else
        {
            $exttype0 = "INTEGER";
        }
        if(defined($impl->{'SIGNALS_STANDARDISATION'}[1]{'SIGNALS_EXTERN_TYPE'}))
        {
            $exttype1 = $impl->{'SIGNALS_STANDARDISATION'}[1]{'SIGNALS_EXTERN_TYPE'}{'content'};
        }
        else
        {
            $exttype1 = "INTEGER";
        }
        
        if((!defined($impl->{SIGNALS_PHYSICAL_REPRESENTATION})) &&
         ((($exttype0 eq "INTEGER"))||
         (  ($exttype1 eq "INTEGER"))))
        {
            #No physical representation is given -> implementation is invalid
            return signals_constants->SIGNALS_NOIMPL_NOPHYS;
        }
        else
        {
            #A physical representation is given, but is it also filled with content?
            if((!defined($impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}) or
            $impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content} eq "") &&
            ((($exttype0 eq "INTEGER"))||
            (($exttype1 eq "INTEGER")))
            )
            {

                return signals_constants->SIGNALS_NOIMPL_NOPHYSMAX;
            }
            if((!defined($impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}) or
            $impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content} eq "") &&
            ((($exttype0 eq "INTEGER"))||
            (($exttype1 eq "INTEGER")))
            )
            {

                return signals_constants->SIGNALS_NOIMPL_NOPHYSMIN;
            }

            return signals_constants->SIGNALS_IMPL_FINE;
        }
  }
  else
  {
    if((!defined($impl->{SIGNALS_PHYSICAL_REPRESENTATION})) &&
     ((!defined($impl->{'SIGNALS_STANDARDISATION'}[0]{'SIGNALS_EXTERN_TYPE'})) || 
     ($impl->{'SIGNALS_STANDARDISATION'}[0]{'SIGNALS_EXTERN_TYPE'}{'content'} eq "INTEGER")
      
     ))
    {
        #No physical representation is given -> implementation is invalid

        return signals_constants->SIGNALS_NOIMPL_NOPHYS;


        
    }
    else
    {

        #A physical representation is given, but is it also filled with content?
        if((!defined($impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}) or
        $impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content} eq "") &&
        ((!defined($impl->{'SIGNALS_STANDARDISATION'}[0]{'SIGNALS_EXTERN_TYPE'})) ||
        ($impl->{'SIGNALS_STANDARDISATION'}[0]{'SIGNALS_EXTERN_TYPE'}{'content'} eq "INTEGER")
        ))
        {

            return signals_constants->SIGNALS_NOIMPL_NOPHYSMAX;
        }
        if((!defined($impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}) or
        $impl->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content} eq "") &&
        ((!defined($impl->{'SIGNALS_STANDARDISATION'}[0]{'SIGNALS_EXTERN_TYPE'})) ||
        ($impl->{'SIGNALS_STANDARDISATION'}[0]{'SIGNALS_EXTERN_TYPE'}{'content'} eq "INTEGER")
        ))
        {


            return signals_constants->SIGNALS_NOIMPL_NOPHYSMIN;
        }

        return signals_constants->SIGNALS_IMPL_FINE;
    }
    #return signals_constants->SIGNALS_IMPL_FINE;
  }
}

####################################################################################################
# CreateExternDeclarations
#   Creates a list of all external declarations
#
# $_[0] Pointer to ctrl hash
####################################################################################################
sub CreateExternDeclarations
{
  my  ($PtCtrl) = @_;
  my  $loop;
  my  $label;
  my  $extDecl;
  foreach $loop ($PtCtrl->GetListOfLabelyByGenerationType("C_CODE"))
  {
    $label = $PtCtrl->GetLabel($loop);
    $extDecl  = {
                  TYPE    =>  ${$label}[0]->{TYPE},
                  LABEL   =>  $loop,
                };
    $PtCtrl->AddExtDecl($extDecl);
  }
  foreach $loop ($PtCtrl->GetListOfLabelyByGenerationType("PAVAST"))
  {
    $PtCtrl->AddPaVaStImport($loop);
  } 
}

####################################################################################################
# AssignPostFixes
#   Assigns postfixes to all signals
# $_[0] Pointer to CTRL hash
#
####################################################################################################
sub AssignPostFixes
{
  my  ($PtCtrl) = @_;
  my  $label;           #temp storage for the label name
  my  $postfix;         #postfix of a signal
  my  $signal;          #Temp hash for a signal
  my  $sigName;


  foreach $sigName ($PtCtrl->GetSignals())
  {
    $signal = $PtCtrl->GetSignal($sigName);           #Fetch signal
    $label  = $signal->GetLabel;                      #Fetch it's label name
    $postfix = $PtCtrl->CTRL_MessGetPostFix($label);  #Fetch the postfix number for this label

    if($postfix->{POSTFIX} == 0)
    {
      #label is used only once, don't assign a postfix number
      $signal->SetPostFix(-1);
    }
    else
    {
      #label is used more than once, assign the postfix number to the signal
      $signal->SetPostFix($PtCtrl->CTRL_MessGetPostFixCount($label));
      if($PtCtrl->CTRL_MessGetPostFixCount($label) > $postfix->{POSTFIX})
      {
        conf_process::Log("Counter of postfix for label " . $label . " is greater than index!!!!");
      }
      $PtCtrl->CTRL_MessIncPostfixCount($label);

    }
  }


}



####################################################################################################
# HandleSigNumExt
#   Checks external signal numbers for all exisiting signals
#   - Check whether a number was configured, if not assign a default value
#   - Check whether a signal was configured beforehand with this external signal number
#
####################################################################################################
sub HandleSigNumExt
{
  my  ($PtCtrl) = @_;
  my  $sigName;
  my  $signal;
  my  $sigNum;
  my  $temp;
  my  $numSigExt;


  #Handle external signal numbers for normal Signals
  foreach $sigName ($PtCtrl->GetSignals())
  {
    $signal = $PtCtrl->GetSignal($sigName);

    if($signal->GetSigNumExt() != -1)
    {
      #External signal number is given. Check for multiple occurance.
      if($PtCtrl->AddSigNumExt($signal->GetSigNumExt(), $signal->GetName(), $signal->GetClassType()))
      {
        $temp = $PtCtrl->GetSigNumExt($signal->GetSigNumExt());
        #This external signal number was used once before...
        $signal->Warning( "The external signal number <<" . $signal->GetSigNumExt() .
                          ">> was used before by " . $temp->{SIGNAME} .
                          ". It was therefore cancelled for this signal.\n"
                        );
        #Delete external signal number for this signal
        $signal->SetSigNumExt(-1);
      }
      else
      {
          $numSigExt += AddSigWithExtNum($PtCtrl,$signal->GetSigNum, $signal->GetSigNumExt(), $sigName, $signal->GetSigProtection());
      }
    }
  }

  #Handle external signal numbers for bit combiner Signals
  foreach $sigName ($PtCtrl->GetListBCSignals())
  {
    $signal = $PtCtrl->GetBCSignal($sigName);

    if($signal->GetSigNumExt() != -1)
    {
      #External signal number is given. Check for multiple occurance.
      if($PtCtrl->AddSigNumExt($signal->GetSigNumExt(), $signal->GetName(), $signal->GetClassType()))
      {
        $temp = $PtCtrl->GetSigNumExt($signal->GetSigNumExt());
        #This external signal number was used once before...
        $signal->Warning( "The external signal number <<" . $signal->GetSigNumExt() .
                          ">> was used before by " . $temp->{SIGNAME} .
                          ". It was therefore cancelled for this signal.\n"
                        );
        #Delete external signal number for this signal
        $signal->SetSigNumExt(-1);
      }
    }
  }
  #Handle external signal numbers for array signals
  foreach $sigName ($PtCtrl->GetArraySignals())
  {
    $signal = $PtCtrl->GetArraySignal($sigName);

    if($signal->GetSigNumExt() != -1)
    {
        #External signal number is given. Check for multiple occurance.
        if($PtCtrl->AddSigNumExt($signal->GetSigNumExt(), $signal->GetName(), $signal->GetClassType()))
        {
            $temp = $PtCtrl->GetSigNumExt($signal->GetSigNumExt);
            #This external number was configured before...
            $signal->Warning("The external signal number <<" . $signal->GetSigNumExt() .
                          ">> was used before by " . $temp->{SIGNAME} .
                          ". It was therefore cancelled for this signal.\n"
                          );
            #Delete external signal number for this signal
            $signal->SetSigNumExt(-1);
        }
    }
  }

  #Handle external signal numbers for virtual Signals
  foreach $sigName (@{$PtCtrl->GetVirtualSigNamesBySigNumInt()})
  {
    $signal  = $PtCtrl->GetVirtualSignal($sigName);

    if($signal->GetSigNumExt() != -1)
    {
      #External signal number is given. Check for multiple occurance.
      if($PtCtrl->AddSigNumExt($signal->GetSigNumExt(), $signal->GetName(), $signal->GetClassType()))
      {
        $temp = $PtCtrl->GetSigNumExt($signal->GetSigNumExt);
        #This external signal number was used once before...
        $signal->Warning( "The external signal number <<" . $signal->GetSigNumExt() .
                          ">> was used before by " . $temp->{SIGNAME} .
                          ". It was therefore cancelled for this signal.\n"
                        );
        #Delete external signal number for this signal
        $signal->SetSigNumExt(-1);
      }
    }
  }
  #Handle external signal numbers for FID Signals
  foreach $sigName ($PtCtrl->GetFIDSignals())
  {
    $signal = $PtCtrl->GetFidSignal($sigName);

    if($signal->GetSigNumExt() != -1)
    {
        #External signal number is given. Check for multiple occurance.
        if($PtCtrl->AddSigNumExt($signal->GetSigNumExt(), $signal->GetName(), $signal->GetClassType()))
        {
            $temp = $PtCtrl->GetSigNumExt($signal->GetSigNumExt);
            #This external number was configured before...
            $signal->Warning("The external signal number <<" . $signal->GetSigNumExt() .
                          ">> was used before by " . $temp->{SIGNAME} .
                          ". It was therefore cancelled for this signal.\n"
                          );
            #Delete external signal number for this signal
            $signal->SetSigNumExt(-1);
        }
    }
  }


}

####################################################################################################
# AddSigWithExtNum
#   Adds an element to the configuration arrays of UACC and RDBI under the condition that the
#   protection mask is defined
#
# return: 0 when no element was appended
#         1 when the element was appended
####################################################################################################
sub AddSigWithExtNum
{
    my  ($PtCtrl,$sigNumInt, $sigNumExt, $sigName, $sigPerm) = @_;

    my  $UAccName;


    if($sigPerm ne "-1")
    {
        $sigNumExt = sprintf("0x%04X", $sigNumExt);
        $UAccName  = "UAcc_Signal_" . $sigName . "_cs";
        #
        push @uacc_Require_a,
        {
            'DESC'                            => { content => 'auto generated by signals_process.pm' },
            'UACC_SIGNALS_TABLENAME'          => { content => $UAccName  },
            'UACC_SIGNALS_DATA_PROTECTION'    => { content => $sigPerm },
            'UACC_SIGNALS_SIGNAL_NUM'         => { content => $sigNumInt  },
            'UACC_SIGNALS_NORMALIZATION_DATA' => { content => 'SIGNALS_NORM_DIA' }
        };
        @{$PtCtrl->{PUSH}->{UACC}} = @uacc_Require_a;
        #
        push @rdbi_Require_a,
        {
            'I14229_RDBI_DID'          => { content => $sigNumExt  },
            'I14229_RDBI_FUNCINDX'     => { content => 'UACC_READSIGNALVAL_E' },
            'I14229_RDBI_RECORD_ARRAY' => { content => $UAccName  }
        };
        @{$PtCtrl->{PUSH}->{I14229_RDBI}} = @rdbi_Require_a;
        return 1;
    }
    return 0;

}

####################################################################################################
# Clean
#   Removes trailing and leading spaces and newlines
# $_[0] String to be cleaned
#   Returns the "cleaned" string
####################################################################################################
sub Clean
{
  my  ($val)  = @_;

  if(defined($val))
  {
    $val  =~ s/^\s*//;
    $val  =~ s/\s*$//;
  }
  else
  {
    $val = "";
  }
  return $val;

}

####################################################################################################
# Debug
# Writes debug information into the conf_process.log file
# $_[0]   Debug information
# Returns nothing
####################################################################################################
sub Debug
{
  my  ($str)  = @_;
  if($debug == 1)
  {
    conf_process::Log("# " . WhoAmI() . " debug: " . $str);
  }
}

####################################################################################################
# GetDate
#   Returns the actual date and time, depending on parameter
# $_[0] Option parameter:
#         1: Return Date
#         2: Return Time
#         3: Return Date + Time
####################################################################################################
sub GetDate
{
  my $opt  =  $_[0];
  my @Date = localtime(time());

  my $TimeStamp;

  if(($opt & 1) eq 1)
  {
    $TimeStamp =
                  ($Date[5]+1900). "-".
                  TwoDigits($Date[4]+1). "-".
                  TwoDigits($Date[3]);
  }
  if((($opt >> 1) & 1) eq 1)
  {
    $TimeStamp .= " " .
                  TwoDigits($Date[2]). ":".
                  TwoDigits($Date[1]). ":".
                  TwoDigits($Date[0]);
  }

  return $TimeStamp;
}

####################################################################################################
# TwoDigits
#   Expands a date or time to two digits, if it's single digit.
# $_[0] Date or time
####################################################################################################
sub TwoDigits{ return "0" x (2 - length($_[0])) . $_[0]; }

####################################################################################################
# ErrorHandling
#   Checks if any errors occured in the past. If this is the case, the error message(s) will be
#   printed and the SWB aborted.
# $_[0] Pointer to ctrl hash
#   Returns nothing
####################################################################################################
sub ErrorHandling
{
  my  ($ptCtrl)  = @_;

  if($ptCtrl->GetErrorNumber() > 0)
  {
    my $dieStr = ""; #"#" x 100 . "\n# Error(s) of " . WhoAmI() . ":\n" . "#" x 100 . "\n";
    foreach my $error (@{$ptCtrl->GetErrorList()})
    {
      $dieStr .= "*" x 98 . "\n";
      $dieStr .= $error;
      $dieStr .= "*" x 98 . "\n";
    }
    #$dieStr .= "#" x 100 . "\nPlease correct those errors in your configuration.\n" . "#" x100 . "\n";
    signals_std_process::Exit($dieStr);
  }
}


####################################################################################################
# Exit
# Calls signals_std_process::Exit and reports the passed error message
# $_[0] Error message
# Returns nothing
####################################################################################################
sub Exit
{
  my  ($tmp) = @_;
  my  $length = 0;
  my  @tmp = split(/\n/, $tmp);
  #Search the longest line
  foreach  (@tmp)
  {
    $length = length($_) if(length($_) > $length);
  }
  $length += 2;
  my  $mess = "*" x ($length) . "\n"  .
              "* " . WhoAmI() .
              " found errors in the configuration. Please remove the following obstruction(s):\n" .
              "* \n* ";

  $mess .= join("\n* ", @tmp);
  $mess .=  "\n" . "*" x ($length) . "\n";
  #Write the error message into the log file
  conf_process::Log($mess);
  #Exit conf_process with the same message on the command shell
  conf_process::Exit($mess);
}


####################################################################################################
# anonymous function
####################################################################################################
{
  1;
}
