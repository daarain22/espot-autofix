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

package etc_std_process;
require Exporter;



use conf_process;
use strict;
use Data::Dumper;

#
# Local variables inherited by the main program.
#
my $gen_csources_target;
my $gen_headers_target;
my $gen_pavastvariant_target;
my $gen_report_target;
my $gen_dumps_target;
#my $gen_pacoin_target;
my $gen_exports_target;
my $gen_pavala_target;

my $flist_gen_csources;
my $flist_gen_headers;
my $flist_gen_pavastvariant;
#my $flist_gen_pacoin;
my $flist_gen_exports;
my $flist_gen_pavala;


my $self_store_dir;       # storage location of the perl module itself.
my %DblDeclList = ();

#
# Files to generate
#
my %gen_files = (
                   "csources" => [
                                    "etc_auto_conf.c",
                                 ],
                   "headers"  => [
                                    "etc_auto_conf.h",
                                    "etc_auto_confpriv.h",
                                 ],
                   "pavastvariant"  =>  [ "etc_auto_pavast.xml",
                                  ],
#                   "pacoin"  =>  [ "etc_auto_pacoin.xml" ],
                   "pavala"  =>  [
                                   "etc_auto_de_pavala.xml",
                                   "etc_auto_en_pavala.xml",
                                   "etc_auto_it_pavala.xml",
                                   "etc_auto_fr_pavala.xml"
                                 ],
                   "exports"  =>  [
                                    "etc_export.xml",
                                  ],
                );



####################################################################################################
# Temp constants
####################################################################################################
my $DEBUG = 0;


####################################################################################################
# Global variables
####################################################################################################
my  %confData   = ();                                       #Hash with all config data for signals
my  $etc_template_confh     = "etc_std_template_conf.ht";       #Name of template for headerfile
my  $etc_template_confprivh = "etc_std_template_confpriv.ht";   #Name of template for headerfile
my  $etc_template_confc     = "etc_std_template_conf.ct";       #Name of template for C-code

my  $PtConfHash = ();                   #Creation hash, contains all signals that will be created
my  @hashGenerateFiles_a;               #Array for filenames and contents to generate

my  $FuncMap =  {
                  START       =>  "_TstGetStrtPrms",
                  STOP        =>  "_TstGetStopPrms",
                  GETSTATUS   =>  "_TstGetSt",
                  ABORTREASON =>  "_TstGetAbrtReason",
                };

#---------------------------------------------------------------------------------------------------
# WhoAmI
#
#
#---------------------------------------------------------------------------------------------------
sub WhoAmI
{
    return uc("etc");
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
    #   $_[0] is self;
    my $target_path_arr = $_[1];
    my $genfilelists    = $_[3];
    my $flist_arr       = $_[4];

    my @additional_files = ();
    my $file    ;

    conf_process::Log("# start " . WhoAmI() . " configuration script!\n");

    #
    # The generation of the 'old' pavast files and the usage of the 'old' pavast list
    # is not allowed with interface version == 1.
    #
    if (conf_process::GetInterfaceVersion() == 1)
    {
        conf_process::Exit("This package requires interface version >= 2. " .
                           "Please check version of CORE_ENV")
    }

    $self_store_dir  = $_[2];

  ################################################################################################
  # Require used modules
  ################################################################################################
  require $self_store_dir . "etc_std_testelement.pm";
  require $self_store_dir . "etc_std_ctrlelement.pm";
  require $self_store_dir . "etc_std_generator.pm";
  require $self_store_dir . "etc_std_report_gen.pm";
  require $self_store_dir . "etc_std_constants.pm";

  #Requirement of MSR modules for PaVaCoIn changes - temporarily only until CoreEnv provides the
  #new conf_msr_gen module
  require $self_store_dir . "etc_std_conf_msr_gen.pm";
  require $self_store_dir . "etc_std_conf_msr_gen_template.pm";


    $gen_csources_target  = $$target_path_arr[0];
    $gen_headers_target   = $$target_path_arr[1];
    $gen_report_target    = $$target_path_arr[6];
    $gen_dumps_target     = $$target_path_arr[7];
    $gen_exports_target   = $$target_path_arr[10];
    $gen_pavastvariant_target    = $$target_path_arr[14];
    $gen_pavala_target    = $$target_path_arr[15];

    if ($genfilelists)
    {
        $flist_gen_csources = $$flist_arr[0];
        $flist_gen_headers  = $$flist_arr[1];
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

# Commented by: hmn2fe @ 2008-01-17 09:55:07
#         @additional_files = @{$gen_files{"pacoin"}};
#         foreach $file (@additional_files)
#         {
#             $file =~ s/($file)/$gen_pacoin_target$1/;
#         }
#         push @{$flist_gen_pacoin}, @additional_files;

        @additional_files = @{$gen_files{"pavala"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pavala_target$1/;
        }
        push @{$flist_gen_pavala}, @additional_files;

        @additional_files = @{$gen_files{"exports"}};
        foreach $file (@additional_files)
        {
          $file =~ s/($file)/$gen_exports_target$1/;
        }
        push @{$flist_gen_exports}, @additional_files;

    }

    #
    # Push intention to OS for ETC process
    conf_process::PushIntention( WhoAmI(), "OS");
    
    if (conf_process::IsModuleExistent('ComDia_ETC'))
    {
        conf_process::PushIntention( WhoAmI(), 'ComDia_ETC');
    }
}




#---------------------------------------------------------------------------------------------------
# SetGlobals
#
# Export global data here.
#
#---------------------------------------------------------------------------------------------------
sub SetGlobals
{
#    conf_process::Log("# begin set globals phase for " . WhoAmI() . "\n");

#
# >>> Delete this comment when you use this template <<<
#
# Here you can compute and 'Push' global data.
# Do nothing if nothing global has to be pushed, but this routine must be defined.
# The Log comment is until now optionally, because until now only one perl module pushes to
# the "GLOBDATA" part.
#
}




#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------
sub Forward
{

  conf_process::Log("# begin forward phase for " . WhoAmI() . "\n");

  #Read config data  for ETC
  $confData{ETC} = conf_process::Pop(WhoAmI());
  &CreateConfigContent(
    \%confData,                         #Hash containing all definitions after analyse call
    \$gen_headers_target,               #Include path for generated files
    \$gen_csources_target,              #path for generated source files
    \$gen_exports_target,               #path for generated export files
    \$gen_report_target,                #path for generated report files
    \$gen_pavastvariant_target,         #Path of generated pavast file
#    \$gen_pacoin_target,                #Path of generated pacoin file
    \$self_store_dir,                   #Path of template files
    \$etc_template_confh,               #Path of template file for 'etc_std_template_conf.ht'
    \$etc_template_confc,               #Path of template file for 'etc_std_template_conf.ct'
    \$gen_pavala_target,                #Path of generated pavala files
  );

}


#---------------------------------------------------------------------------------------------------
# Generate
#
# Generate all files here.
#---------------------------------------------------------------------------------------------------
sub Generate
{
  my  $name;
  conf_process::Log("# begin generate phase for " . WhoAmI() . "\n");
  # Loop through all files which have to be generated
  foreach $name (@hashGenerateFiles_a)
  {
      conf_process::GenerateFile($name->{FILE}, $name->{CONTENT});
  }
}

####################################################################################################
# CreateConfigContent
#   This is the actual brain of the ETC configuration. Here the configuration data is handled and
#   content for the files that will be generated is sampled.
####################################################################################################
sub CreateConfigContent
{
  my  (
        $PtConfHash,              #Hash containing all definitions after analyse call
        $PtIncDir,                #Include path for generated include files
        $PtSrcDir,                #Include path for generated source files
        $PtExportDir,             #Include path for generated export files
        $PtReportDir,             #Include path for generated report files
        $PtPavastDir,             #Include path for generated pavast files
#        $PtPacoinDir,             #Include path for generated pacoin files
        $PtSelfDir,               #Directory where this pm module itself is stored
        $PtConfH,                 #Path to template file for signals_conf.h
        $PtConfC,                 #Path to template file for signals_conf.c
        $PtPavalaDir,             #Include path for generated pavast files
      )   = @_;

  my  $loopTest;                            #Loop variable
  my  $loopAbort;
  my  $hashTest   = ();                     #Hash for a new test
  my  $hashCtrl   = ();                     #Control hash which carries errors, messages and test lists
  my  $hashReport = ();                     #Report hash
  my  $hashStdTest= ();                     #Hash for storing the std. test information
  my  $hashEnvCond= ();                     #Hash for storing the environmental conditions

  my  $hashAbortList   = ();                     #Hash for abort reasons


  my  $addTest;
  my  $ctrID      = 0;
  my  $ctrID1;
  my  $ctrLegacyID      = 0;
  my  $ctrNormalID      = 0;
  my  $loop;
  my  $loop1;
  my  $name;
  my  $temp;
  my  $retVal;

  my  $arArguments  = [];
  my  $arSignals    = [];
  my  $arRetVals    = [];
  my  $test;                                #Loop variable for tests
  my  $tempTest;                            #Temporary hash for storing a test
  my  $master;                              #Master configuration hash
  my  $tmpSetTestName = "";
  my  $tmpSetArgName = "";
  my  $tmpSetArgID = "";
  my  $tmpSetArgReq = "";
  my  $tmpSetArgNameID = 0;                 #1: erroneous TAG ETC_ARGUMENT_NAME
                                            #2: erroneous TAG ETC_ARGUMENT_ID
  my  $tmp;
  my  $tmp2;
  my  $dblcnt;

  require $self_store_dir . "etc_std_testelement.pm";
  require $self_store_dir . "etc_std_ctrlelement.pm";
  require $self_store_dir . "etc_std_generator.pm";
  require $self_store_dir . "etc_std_constants.pm";

  ##################################################################################################
  # Init: read content of the necessary templates
  ##################################################################################################
  $hashReport->{hfile}        =             ReadTemplate("$$PtSelfDir/$etc_template_confh");
  $hashReport->{hprivfile}        =         ReadTemplate("$$PtSelfDir/$etc_template_confprivh");
  $hashReport->{cfile}        =             ReadTemplate("$$PtSelfDir/$etc_template_confc");

  #Create a new control hash
  $hashCtrl = etc_ctrlelement->New();
  #Store the perl script path
  etc_testelement::SetSelfStoreDir($$PtSelfDir);

  ##################################################################################################
  # Step 0: Read master configuration
  ##################################################################################################
  if(defined($PtConfHash->{ETC}->{ETC_MASTER}))
  {
    $master = $PtConfHash->{ETC}->{ETC_MASTER};

    if(defined($master->{ETC_MASTER_MAXRETURNBUFFERSIZE}->{content}))
    {
      $hashCtrl->Master_SetRetValSize($master->{ETC_MASTER_MAXRETURNBUFFERSIZE}->{content});
    }
  }

  ##################################################################################################
  # Step 1: Configuration parsing
  ##################################################################################################

  # sorting of engine tests by name
  my @etcsorted = sort({$a->{ETC_NAME}->{content} cmp $b->{ETC_NAME}->{content}}@{$PtConfHash->{ETC}->{ETC_TEST}});

  foreach $loopTest (@etcsorted)
  {

    my  @tempArray   = ();
    my $Msg =   "";

    #MaxReturnBufferSize greater than BufferSize of single test
    $hashStdTest  = $loopTest->{ETC_STANDARD_TEST};
    $hashEnvCond  = $hashStdTest->{ETC_ENV_COND};

    #Create a new test object and fill it with data from configuration
    $hashTest = etc_testelement->New();


    #Store the name of the new test
    $tmpSetTestName = $hashTest->SetName($loopTest->{ETC_NAME}->{content});



    #if Use Case is defined store use case of element
    #otherwise set default value "Legacy" (describes the test before introduction of use cases)
    if(defined($loopTest->{ETC_STANDARD_TEST}->{ETC_USE_CASE}))
    {
      $hashTest->SetType($loopTest->{ETC_STANDARD_TEST}->{ETC_USE_CASE}->{content});    
    }
    else
    {
      $hashTest->SetType(etc_constants->ETC_USE_CASE_LEGACY);    
    }


    #counter for number of "Legacy" and number of "Normal" tests
#    if($hashTest->GetName() ne "Etc_DfltTest")
#    {
     if($hashTest->GetType() eq etc_constants->ETC_USE_CASE_LEGACY)
     {
          #increment number of Legacy tests
          $ctrLegacyID ++;
        }
        else
        {
          #increment number of Normal tests
          $ctrNormalID ++;
        }
#     }


    #Check if TAG ETC_Used_SIGNALS and ETC_RETURNVALUES are empty while return should exist
    # Only tests with use case "Legacy" could contain arguments and return values
    if( ($hashTest->GetType() eq etc_constants->ETC_USE_CASE_LEGACY)
        &&
        (defined($loopTest->{ETC_STANDARD_TEST}->{ETC_RETVAL_NUM}))
        &&
        ((Clean($loopTest->{ETC_STANDARD_TEST}->{ETC_RETVAL_NUM}->{content})) > 0)
        &&
        ((!defined($loopTest->{ETC_STANDARD_TEST}->{ETC_USED_SIGNALS}->{ETC_USED_SIGNAL}))
        ||
        (defined($loopTest->{ETC_STANDARD_TEST}->{ETC_USED_SIGNALS}->{ETC_USED_SIGNAL})
        &&
        (scalar @{$loopTest->{ETC_STANDARD_TEST}->{ETC_USED_SIGNALS}->{ETC_USED_SIGNAL}} == 0)))
        &&
        ((!defined($loopTest->{ETC_STANDARD_TEST}->{ETC_RETURNVALUES}->{ETC_RETURNVALUE}))
        ||
        (defined($loopTest->{ETC_STANDARD_TEST}->{ETC_RETURNVALUES}->{ETC_RETURNVALUE})
        &&
        (scalar @{$loopTest->{ETC_STANDARD_TEST}->{ETC_RETURNVALUES}->{ETC_RETURNVALUE}} == 0)))
      )
    {
        $hashTest->Warning("Return value expected but ETC_USED_SIGNAL and ETC_RETURNVALUE empty\n");
    }

    # Only tests with use case "Legacy" could contain arguments and return values
    if($hashTest->GetType() eq etc_constants->ETC_USE_CASE_LEGACY)
    {
        #Check if TAGs ETC_ARGUMENT_NAME or ETC_ARGUMENT_ID are erroneous
        $tmpSetArgNameID = 0;
        foreach my $loopArg (@{$loopTest->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS}->{ETC_ARGUMENT}})
        {

            if (defined($loopArg->{ETC_ARGUMENT_NAME}->{content}))
            {
                $tmpSetArgName = Clean($loopArg->{ETC_ARGUMENT_NAME}->{content});
            }
            else
            {
                $tmpSetArgName = "";
            }

            if (defined($loopArg->{ETC_ARGUMENT_ID}->{content}))
            {
                $tmpSetArgID   = Clean($loopArg->{ETC_ARGUMENT_ID}->{content});
            }
            else
            {
                $tmpSetArgID = "";
            }

            #Check if TAGs ETC_ARGUMENT_NAME or ETC_ARGUMENT_ID are missing
            if ($tmpSetArgNameID == 0)
            {
                if( $tmpSetArgName eq "" )
                {
                    #Name or ETC_ARGUMENT_NAME of the test is missing...
                    $tmpSetArgNameID = 1;
                    conf_process::Log("\n " . "WARNING: \n"
                                   . " Name or ETC_ARGUMENT_NAME of the test is missing in "
                                   . ($loopTest->{ETC_NAME}->{content}) . "\n\n");
                }
                if($tmpSetArgID eq "")
                {
                    #The ID or ETC_ARGUMENT_ID of the test were missing...
                    $tmpSetArgNameID = 2;
                }
                else
                {
                    # save ID from outer loop
                    $tmp = $loopArg->{ETC_ARGUMENT_ID}->{content};
                    # initialize double counter
                    $dblcnt = 0;
                    # inner loop
                    foreach my $loopArg1 (@{$loopTest->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS}->{ETC_ARGUMENT}})
                    {
                        # save ID from inner loop
                        $tmp2 = $loopArg1->{ETC_ARGUMENT_ID}->{content};
                        # compare IDs of inner and outer loop
                        if ($tmp2 eq $tmp)
                        {
                            # increment double counter
                            $dblcnt = $dblcnt+1;
                            # double counter equal 1 if ID exists once
                            # Id exists multiple if double counter greater than 1
                            if ($dblcnt > 1)
                            {
                                # ID exists multiple
                                $tmpSetArgNameID = 3;
                            }
                        }
                    }
                    push @tempArray, $tmpSetArgID;
                }

            }
        }

        # find gaps and write in log-file
        # sort array with IDs and write to array tmp3
        my @tmp3 = sort {$a <=> $b} @tempArray;

        # initialize ID with first ID
        my $id = 1;

        # loop over values in array
        for (my $i = 0; $i < @tempArray; $i++)
        {
            # if $tmp3[$i] > $id, then there's a gap
            while ($tmp3[$i] > $id)
            {
                #ID misssing
                conf_process::Log("\n " . "WARNING: "
                              . "Gap in ID: " . $id . "\n");
                # gap, check next ID
                $id++;
            }

            # no gap, check next ID
            $id++;
        }
    }

    if($tmpSetTestName == 5)
      {
        
        #Name of the engine test is a reserved keyword in ETC
        conf_process::Exit(" LOCK_ALL_ENGINETEST is a reserved key word in ETC, which will lock
                             all engine test against one single test.So LOCK_ALL_ENGINETEST can't 
                             be used as name of engine test")
      }

    #Description and File reference are stored for all tests, even faulty. As this information is
    #needed for the report.
    $hashTest->SetDesc($loopTest->{ETC_DESC}->{content});
    $hashTest->SetFileRef($loopTest->{FileRef});
    $hashTest->SetModule($loopTest->{Module});

    #Check if the name of the test was valid
    if($tmpSetTestName != 0)
    {
      #The name of the test or name and ID of arguments were invalid...
      if($tmpSetTestName == 1)
      {
        #The name of the test was undefined...
        $addTest = etc_constants->TST_STATE_NONCONFIGURABLE;
        $hashTest->SetTrashReason("Name of the test was undefined");
      }
      elsif($tmpSetTestName == 2)
      {
        #The name of the test was empty...
        $addTest = etc_constants->TST_STATE_NONCONFIGURABLE;
        $hashTest->SetTrashReason("Name of the test was empty");
      }
      elsif($tmpSetTestName == 3)
      {
        #The name of the test was too long
        $addTest = etc_constants->TST_STATE_NONCONFIGURABLE;
        $hashTest->SetTrashReason("Name of the test was too long. " .
                                  "Only 25 characters are allowed for the name.");
      }
      elsif($tmpSetTestName == 4)
      {
        #Name of the test includes illegal characters
        $addTest = etc_constants->TST_STATE_NONCONFIGURABLE;
        $hashTest->SetTrashReason("Name of the test includes illegal characters");
      }
    }
    elsif($tmpSetArgNameID == 1)
    {
      #The name or ETC_ARGUMENT_NAME of the test were missing...
      $addTest = etc_constants->TST_STATE_NONCONFIGURABLE;
      $hashTest->SetTrashReason("Name or TAG ETC_ARGUMENT_NAME of the test were missing");
    }
    elsif($tmpSetArgNameID == 2)
    {
      #The ID or ETC_ARGUMENT_ID of the test were missing...
      $addTest = etc_constants->TST_STATE_NONCONFIGURABLE;
      $hashTest->SetTrashReason("ID or TAG ETC_ARGUMENT_ID of the test were missing");
    }
    elsif($tmpSetArgNameID == 3)
    {
      #Multiple use of a argument ID
      $addTest = etc_constants->TST_STATE_NONCONFIGURABLE;
      $hashTest->SetTrashReason("Multiple use of argument ID");
    }
    else
    {
      #Init the new hash
      $hashTest->SetTstComBrkn($hashStdTest->{ETC_TSTCOMBRKN}->{content});
      $hashTest->SetNumArg($hashStdTest->{ETC_ARG_NUM}->{content});
      $hashTest->SetNumRetVal($hashStdTest->{ETC_RETVAL_NUM}->{content});
      $hashTest->SetSizeRetVal($hashStdTest->{ETC_RETVAL_BUFFER_SIZE}->{content});

      if($hashTest->GetType()  eq etc_constants->ETC_USE_CASE_NORMAL )
      {
             $hashTest->SetMessageName("START");
             $hashTest->SetMessageName("GETSTATUS");
             $hashTest->SetMessageName("ABORTREASON");
      }
      else
      {
             $hashTest->SetFunctionName("START", $hashStdTest->{ETC_FUNCTIONS}->{ETC_START_FCT}->{content});
             $hashTest->SetFunctionName("STOP", $hashStdTest->{ETC_FUNCTIONS}->{ETC_STOP_FCT}->{content});
             $hashTest->SetFunctionName("GETSTATUS", $hashStdTest->{ETC_FUNCTIONS}->{ETC_GETSTATUS_FCT}->{content});
             $hashTest->SetFunctionName("ABORTREASON", $hashStdTest->{ETC_FUNCTIONS}->{ETC_GETABORTREASON_FCT}->{content});
      }

      #Set verbal conversions for C code and INCA
      $hashTest->SetVerbal_C(etc_constants->VERBALPREFIX_C . $hashTest->GetName());
      $hashTest->SetVerbal_Inca(etc_constants->VERBALPREFIX_INCA . $hashTest->GetName());




      # check whether MaxReturnBufferSize less than BufferSize of single test
      my  $masterSize = 0;
      my  $testSize   = 0;
      my  $testValid  = 1;

      if(defined($loopTest->{ETC_STANDARD_TEST}->{ETC_RETVAL_BUFFER_SIZE}->{content}))
      {
          $testSize = $loopTest->{ETC_STANDARD_TEST}->{ETC_RETVAL_BUFFER_SIZE}->{content};
      }

      if(defined($master->{ETC_MASTER_MAXRETURNBUFFERSIZE}->{content}))
      {
          $masterSize = $master->{ETC_MASTER_MAXRETURNBUFFERSIZE}->{content};
      }

      if( ($testSize > 0 and $masterSize > 0) and ($testSize > $masterSize) )
      {
          $testValid = 0;
      }

      if($testValid == 1)
      {
        ################################################################################################
        # Sample export information
        ################################################################################################
        # Only tests with use case "Legacy" could contain arguments and return values
        if($hashTest->GetType() eq etc_constants->ETC_USE_CASE_LEGACY)
        {
            if(defined($hashStdTest->{ETC_ARGUMENTS}->{ETC_ARGUMENT}))
            {
              foreach  (@{$hashStdTest->{ETC_ARGUMENTS}->{ETC_ARGUMENT}})
              {
                  my  $name       =   "";
                  my  $type       =   "";
                  my  $required   =   "";

                if(defined($_->{ETC_ARGUMENT_REQUIRED}->{content}))
                {
                    $tmpSetArgReq  = Clean(uc($_->{ETC_ARGUMENT_REQUIRED}->{content}));

                    if ($tmpSetArgReq eq "")
                    {
                        conf_process::Log("\n " . "WARNING: \n"
                                       . " Empty TAG ETC_ARGUMENT_REQUIRED in argument "
                                       . ($_->{ETC_ARGUMENT_NAME}->{content})
                                       . " in ETC-test "
                                       . ($loopTest->{ETC_NAME}->{content})
                                       . ". \n ETC_ARGUMENT_REQUIRED is set to 'NO'\n ");
                        $required = "NO";
                    }
                    elsif (($tmpSetArgReq ne "YES") and
                           ($tmpSetArgReq ne "NO")
                          )
                    {
                        conf_process::Log("\n " . "WARNING: \n"
                                       . " Illegal value in argument "
                                       . ($_->{ETC_ARGUMENT_NAME}->{content})
                                       . " in ETC-test "
                                       . ($loopTest->{ETC_NAME}->{content})
                                       . ". \n ETC_ARGUMENT_REQUIRED is set to 'NO'\n ");
                        $required = "NO";
                    }
                    else
                    {
                        $required = $_->{ETC_ARGUMENT_REQUIRED}->{content};
                    }
                }
                else
                {
                    conf_process::Log("\n " . "WARNING: \n"
                                       . "TAG ETC_ARGUMENT_REQUIRED in "
                                       . ($_->{ETC_ARGUMENT_NAME}->{content})
                                       . " in ETC-test "
                                       . ($loopTest->{ETC_NAME}->{content})
                                       . " doesn't exist.\n ETC_ARGUMENT_REQUIRED is set to 'NO'\n ");
                    $required = "NO";
                }

                if(defined($_->{ETC_ARGUMENT_MESSAGE}->{content}))
                {
                    $name = $_->{ETC_ARGUMENT_MESSAGE}->{content},
                    $type = "MESSAGE";
                }
                elsif(defined($_->{ETC_ARGUMENT_LABEL}->{content}))
                {
                    $name = $_->{ETC_ARGUMENT_LABEL}->{content},
                    $type = "LABEL";
                }
                else
                {
                    $name = "UNDEFINED",
                    $type = "UNDEFINED";
                }

                #Add each parameter to the control list
                $hashTest->AddParam($_->{ETC_ARGUMENT_NAME}->{content},
                                    $_->{ETC_ARGUMENT_ID}->{content},
                                    $name,
                                    $type,
                                    $_->{ETC_ARGUMENT_LIMITS}->{ETC_LIMIT_LOW}->{content},
                                    $_->{ETC_ARGUMENT_LIMITS}->{ETC_LIMIT_HIGH}->{content},
                                    $required
                                   );
              }
            }
        }


        if(defined($hashStdTest->{ETC_USED_SIGNALS}->{ETC_USED_SIGNAL}))
        {
          foreach  (@{$hashStdTest->{ETC_USED_SIGNALS}->{ETC_USED_SIGNAL}})
          {
            #Add each signal to the control list
            $hashTest->AddSignal( $_->{ETC_USED_SIGNAL_NAME}->{content});
          }
        }


        if(defined($hashStdTest->{ETC_RETURNVALUES}->{ETC_RETURNVALUE}))
        {
          foreach  (@{$hashStdTest->{ETC_RETURNVALUES}->{ETC_RETURNVALUE}})
          {
            #Add each parameter to the control list
            $hashTest->AddRetVal($_->{ETC_RETURNVALUE_DESC}->{content},
                                $_->{ETC_RETURNVALUE_ID}->{content},
                                $_->{ETC_RETURNVALUE_MESSAGENAME}->{content},
                                $_->{ETC_RETURNVALUE_LOOP_NUM}->{content},
                                $_->{ETC_RETURNVALUE_LIMITS}->{ETC_LIMIT_LOW}->{content},
                                $_->{ETC_RETURNVALUE_LIMITS}->{ETC_LIMIT_HIGH}->{content});
          }
        }

        ################################################################################################
        # Error checking
        ################################################################################################
        #Check whether a test with this name exists already. If not, then add it to the list
        if($hashCtrl->ExistsTestName($hashTest->{NAME}) != 0)
        {
          #Test exists already -> put it into "double config" list
          $addTest = etc_constants->TST_STATE_DOUBLECONFIG;
        }
        else
        {
          #Mark test  as properly configured for the beginning
          $addTest = etc_constants->TST_STATE_PROPER;

          #Do further checks
          if($hashTest->GetNumArg() eq "-1")
          {
            #Test does not have a valid number of arguments, store test in control area
            $hashTest->SetNumArg(etc_constants->NUMARG_DEFAULT);
            $hashCtrl->AddMissNumArg($hashTest);
          }

          if($hashTest->GetNumRetVal() eq "-1")
          {
            #Test does not have a valid number of return values, store test in control area
            $hashTest->SetNumRetVal(etc_constants->RETVAL_DEFAULT);
            $hashCtrl->AddMissNumRetVal($hashTest);
          }

          if($hashTest->GetSizeRetVal() eq "-1")
          {
            #Test does not have a valid site of return value buffer, store test in control area
            $hashCtrl->AddMissRetValSize($hashTest);
            if($hashTest->GetNumRetVal() != -1)
            {
              #Set size of retval to predefined value
              $hashTest->SetSizeRetVal($hashTest->GetNumRetVal() * etc_constants->DEFAULT_SIZERETVAL);
            }
          }
          ############################################################################################
          # Check the abort reasons
          ############################################################################################
          #First, check the value coded abort reasons
          foreach $loopAbort (@{$hashStdTest->{ETC_STANDARD_TEST_ABORTREASONS}->
                                              {ETC_STANDARD_TEST_ABORTREASONS_VALUE_CODED}->
                                              {ETC_STANDARD_TEST_ABORTREASON_VALUE}})
          {
            if(defined($loopAbort->{ETC_STANDARD_TEST_ABORTREASON_VALUE_NAME}))
            {
              #Add the abort reason to the ctrl hash
              $retVal = $hashCtrl->Abort_AddReasonValue
                        (
                          $hashTest,
                          $loopAbort->{ETC_STANDARD_TEST_ABORTREASON_VALUE_NAME}->{content},
                          $loopAbort->{ETC_STANDARD_TEST_ABORTREASON_VALUE_DESC}->{content},
                          $hashTest->GetFileRef(),
                        );
              #Check if the storage worked properly...
              if($retVal == 1)
              {
                #Something went wrong. Finish the loop and store the information that the test
                #cant be configured
                $addTest = etc_constants->TST_STATE_NONCONFIGURABLE;
                $hashTest->SetTrashReason("This test uses an abort reason that was configured " .
                                          "already for another test and the configurations differ\n" .
                                          "Please check in the etc_report.txt file the correct " .
                                          "configuration for this abort reason. (Name and " .
                                          "description must comply!)");
                last;
              }
            }
          }

          if($addTest != etc_constants->TST_STATE_NONCONFIGURABLE)
          {
            #Second, check the bit coded abort reasons
            foreach $loopAbort (@{$hashStdTest->{ETC_STANDARD_TEST_ABORTREASONS}->
                                                {ETC_STANDARD_TEST_ABORTREASONS_BIT_CODED}->
                                                {ETC_STANDARD_TEST_ABORTREASON_BIT}})
            {
                if(defined($loopAbort->{ETC_STANDARD_TEST_ABORTREASON_BIT_POS}))
                {
                  $retVal = $hashCtrl->Abort_AddReasonBit
                            (
                              $hashTest,
                              $loopAbort->{ETC_STANDARD_TEST_ABORTREASON_BIT_DESC}->{content},
                              $loopAbort->{ETC_STANDARD_TEST_ABORTREASON_BIT_POS}->{content},
                              $hashTest->GetFileRef(),
                            );
                  #Check if the storage worked properly...
                  if($retVal != 0)
                  {
                    #Something went wrong. Finish the loop and store the information that the test
                    #cant be configured
                    $addTest = etc_constants->TST_STATE_NONCONFIGURABLE;
                    if($retVal == 1)
                    {
                      $hashTest->SetTrashReason("The same bit position (" .
                                                $loopAbort->{ETC_STANDARD_TEST_ABORTREASON_BIT_POS}
                                                ->{content} .
                                                ") was already configured with another description " .
                                                "for this test. This is not allowed. Please check " .
                                                "your configuration for this test.");
                    }
                    elsif($retVal == 2)
                    {
                      $hashTest->SetTrashReason("The size of a bit coded abortreason is only " .
                                                "16Bits, whereby you can't use the MSB " .
                                                "for abort reasons. (MSB is reserved) You've " .
                                                "chosen the bit position " .
                                                $loopAbort->{ETC_STANDARD_TEST_ABORTREASON_BIT_POS}
                                                ->{content} .
                                                " which isn't allowed " .
                                                "therefore.\n".
                                                "Please check and correct your configuration!");
                    }
                    last;
                  }

                }
            }

          }





      if((defined($loopTest->{ETC_STANDARD_TEST}->{ETC_USE_CASE}->{content})) && ($loopTest->{ETC_STANDARD_TEST}->{ETC_USE_CASE}->{content} eq etc_constants->ETC_USE_CASE_NORMAL))
      {
               ##############################################################################################
               # Nothing to do 
               ##############################################################################################
        }
        else
        {
               ##############################################################################################
               # Check if no function name is given at all. Replace it with the generated component function
               # unless "NULL" is given
               ##############################################################################################
               foreach $loop (@{etc_testelement->GetFunctionTypes})
               {
                 $temp = $hashTest->GetFunctionName($loop);
                 if($temp eq "-1")
                 {
                   #No start function is defined. Create function name that will be used from test component
                   $hashTest->SetFunctionName($loop, $hashTest->GetName . $FuncMap->{$loop});
                 }
                 else
                 {
                   #remove leading ampersand, in case someone has added whilst configuration...
                   $temp =~ s/^\&//;
                   $hashTest->SetFunctionName($loop, $temp);
                 }
               }
        }


      if ($hashTest->GetType() eq etc_constants->ETC_USE_CASE_LEGACY)
      {
        foreach $loop (@{etc_testelement->GetFunctionTypes})
        {
          ############################################################################################
          # Check if a START, STOP, GETSTATUS or GETABORTREASON function is double declared
          # unless "NULL" is given
          ############################################################################################
          if ($hashTest->{STANDARD}->{FUNCTIONS}->{$loop} eq "NULL")
          {
              #exception of NULL function
              $DblDeclList{$hashTest->{STANDARD}->{FUNCTIONS}->{$loop}} = 1;
          }
          elsif (!(exists $DblDeclList{$hashTest->{STANDARD}->{FUNCTIONS}->{$loop}}))
          {
              #first "use" of declaration exists already -> put it into "single config" list
              $DblDeclList{$hashTest->{STANDARD}->{FUNCTIONS}->{$loop}} = 1;
          }
          else
          {
              #declaration exists already -> put it into "double config" list
              $DblDeclList{$hashTest->{STANDARD}->{FUNCTIONS}->{$loop}} = 3;
          }

          ############################################################################################
          # Assign strings for external declarations and pointers for component functions
          ############################################################################################
            #First, create the external declaration for each function of the test.
            #If the function name is "NULL", than no extern declaration is created at all
            if($hashTest->GetFunctionName($loop) ne "NULL")
            {
              if($DblDeclList{$hashTest->GetFunctionName($loop)} > 2)
              {
                  $DblDeclList{$hashTest->GetFunctionName($loop)} = 2;
                  $hashTest->SetExtDeclOfFct( $loop,
                                          "/** No external declaration for " .
                                          $hashTest->GetFunctionName($loop) .
                                          ", function should not be double declared */");
              }
              else
              {
                  $hashTest->SetExtDeclOfFct( $loop,
                                              "extern " . etc_constants->GetReturnTypes($loop) .
                                              " " .       $hashTest->GetFunctionName($loop) .
                                                          etc_constants->GetInterfaces($loop) .
                                              ";"
                                            );
              }
            }
            else
            {
              #No external declaration
              $hashTest->SetExtDeclOfFct( $loop,
                                          "/** No external declaration for " .
                                          $loop . " function as NULL pointer was configured */");
            }

            #Create function pointer to each function of the test
            #If the function name is "NULL", than no function pointer is created at all
            if($hashTest->GetFunctionName($loop) =~ /(NULL)|(-1)/)
            {
              $hashTest->SetPtrToFct($loop, "NULL");
            }
            else
            {
              $hashTest->SetPtrToFct($loop, "&" . $hashTest->GetFunctionName($loop));
            }
          }
      }
      else
      {
        foreach $loop (@{etc_testelement->GetMessageTypes})
        {
          $hashTest->SetExtDeclOfMsg($loop,
                                     "extern " . "uint16" .
                                     " " .       $hashTest->GetMessageName($loop) .
                                     ";"
                                    );
        }

      }
        }
        ##############################################################################################
        # Check for the locking list
        ##############################################################################################
        if(defined($loopTest->{ETC_STANDARD_TEST}->{ETC_TEST_LOCKING_LIST}))
        {
          #Add all tests that are in the locking list
          foreach $loop (@{$loopTest->{ETC_STANDARD_TEST}->{ETC_TEST_LOCKING_LIST}->{ETC_TEST_LOCK}})
          {
            $hashTest->AddLock($loop->{content});
          }
        }
        ##############################################################################################
        # Some special treatment for the default test
        ##############################################################################################
        if($hashTest->GetName() eq "Etc_DfltTest")
        {
            # output in conf_process.log, ETC_DfltTest sucessful generated
            conf_process::Log("ETC Test " . ($loopTest->{ETC_NAME}->{content}) .
                              " successful generated !");
        }
        else
        {
            # output in conf_process.log, ETC_Test successful generated
            conf_process::Log("\n " .
                              "ETC Test "
                              . ($loopTest->{ETC_NAME}->{content}) .
                              " successful created !\n \n"
                              );
        }
      }
      else
      {
          # MaxReturnBufferSize less than BufferSize of single test
          # output in conf_process.log, ETC_Test not generated
          conf_process::Log("\n " .
                            " !!! WARNING !!! buffer size of return values of test "
                            . ($loopTest->{ETC_NAME}->{content}) .
                            " is greater than ETC_MASTER_MAXRETURNBUFFERSIZE\n " .
                            "ETC Test "
                            . ($loopTest->{ETC_NAME}->{content}) .
                            " not generated !\n \n"
                            );
          $hashTest->SetTrashReason("Result buffer was configured bigger than the overall " .
                                    "size of the result value buffer");
          $addTest = etc_constants->TST_STATE_BUFFERSIZE2BIG;
      }
    }
    ################################################################################################
    # Final check for warnings in each test
    ################################################################################################
    $hashTest->CheckWarnings();

    ##############################################################################################
    #Now all the checking is done, put test in the appropriate list
    ##############################################################################################
    if($addTest == etc_constants->TST_STATE_DOUBLECONFIG)
    {
      #Add test to list of already configured tests...
      $hashCtrl->AddTest2DCfg($hashTest);
    }
    elsif($addTest == etc_constants->TST_STATE_NONCONFIGURABLE)
    {
      #It is impossible to properly configure this test -> bin it
      $hashCtrl->AddTestTrash($hashTest)
    }
    elsif($addTest == etc_constants->TST_STATE_BUFFERSIZE2BIG)
    {
      $hashCtrl->AddTest2NotCfg($hashTest);
    }
   elsif($addTest == etc_constants->TST_STATE_PROPER)
   {

     #set id now after loop over tests
     if($hashTest->GetName() eq "Etc_DfltTest")
     {
#      #This is the default test - it always gets ID 0
#      $hashTest->SetID(0);
       $hashCtrl->AddTest($hashTest);
     }
     else
     {
       #Handling of all other tests
       $ctrID ++;
#      $hashTest->SetID($ctrID);
       $hashCtrl->AddTest($hashTest);
       $hashCtrl->SetMaxID($ctrID);
    }
   }
  }

  #store number of Legacy  and number of Normal tests in ctrl-hash  
  $hashCtrl->{NUM_LEGACY} = $ctrLegacyID;
  $hashCtrl->{NUM_NORMAL} = $ctrNormalID;
     

  #set test ids
  #first block test with with use case "Legacy"
  #second block test with use case "Normal"
  $ctrID      = 0;
  $ctrID1    = 0;

  foreach $hashTest (@{$hashCtrl->GetTestList()})
  {
      if($hashTest->GetName() eq "Etc_DfltTest")
      {
        #This is the default test - it always gets ID 0
        $hashTest->SetID(0);
       }
      else
      {
        #Handling of all other tests
        if($hashTest->GetType($hashTest) eq etc_constants->ETC_USE_CASE_LEGACY)
       {
          # counter will be incremented before "SETID" because of startindex is 1 because of DefaultTest
          $ctrID ++;
          $hashTest->SetID($ctrID);
        }
        else
        {
          # counter will be incremented after "SETID" because of startindex is 0
          $hashTest->SetID($ctrID1+$ctrLegacyID);
          $ctrID1 ++;
        }
      }

      $hashCtrl->AddTestByID($hashTest->GetID(), $hashTest->GetName());

  }



  ##################################################################################################
  # Step 2: Creating the locking list
  ##################################################################################################
  #Now, create the global locking list in the ctrl hash

  my $testlock;

  foreach $test (@{$hashCtrl->GetTestList()})
  {
    foreach $name (keys %{$test->GetLockList})
    {
      $tempTest = $hashCtrl->GetTestByName($name);

      if( $name eq "LOCK_ALL_ENGINETEST")	
	  {
		foreach $testlock (@{$hashCtrl->GetTestList()})
		{
			$hashCtrl->AddLock($test->GetID(), $testlock->GetID());
			$hashCtrl->AddLock($testlock->GetID(), $test->GetID());
		}
 	  }
      elsif(!defined($tempTest))
      {
        #conf_process::Exit("A lock to a not existing test was configured!!!\n");
        $hashCtrl->AddWrngLckRef($test->GetName(), $name);
      }
      else
      {
        #Add the entry for this test
        $hashCtrl->AddLock($test->GetID(), $tempTest->GetID());
        #Cross add the entry for the locked test
        $hashCtrl->AddLock($tempTest->GetID(), $test->GetID());
      }
    }
  }


  ##################################################################################################
  # Step 4: Calculating the resources
  ##################################################################################################
  my  $retValBufSize  = 0;                  #Size of the return value buffer
  my  $argBufSize     = 0;                  #Size of the argument buffer

  #Loop all tests and add their required buffer sizes
  foreach $test (@{$hashCtrl->GetTestList()})
  {

    if ($test->GetType() eq etc_constants->ETC_USE_CASE_LEGACY)
    {    
        $argBufSize     +=  $test->GetNumArg();
        $retValBufSize  +=  $test->GetSizeRetVal();

    }
  }

  #Check whether the calculated buffer size is overwritten by the master configuration
  if($hashCtrl->Master_GetRetValSize() != -1)
  {
    #Set the result buffer size to the minimum required size of calculated and Master size
    $temp = $hashCtrl->SetSizeOfRetValBuf(Min($retValBufSize, $hashCtrl->Master_GetRetValSize()));

    #If the maste size is smaller than the calculated, store a message for reporting that fact.
    if($retValBufSize > $hashCtrl->Master_GetRetValSize())
    {
      $hashCtrl->AddReport( "The size of the result buffer was reduced by the master " .
                            "configuration.\nThe calculated size was: " . $retValBufSize .
                            " whereby the size given by the master configuration was: " .
                            $hashCtrl->Master_GetRetValSize() .
                            "\nThat means, that not all tests are able to run in parallel.");
    }
  }
  else
  {
    #No master configuration for the result buffer size - set to calculated value
    $temp = $hashCtrl->SetSizeOfRetValBuf($retValBufSize);
  }


  #Check if setting the siz eof the result buffer was successfull
  if($temp != 0)
  {
    #Setting the size of the result buffer failed, due to the fact that the limit of 255 Bytes was
    #exceeded
    $hashCtrl->AddReport( "The size of the result buffer did exceed the number of 255 Bytes.\n" .
                          "The size was automatically corrected to 255 Bytes. This means, that " .
                          "not all possible combinations of tests are allowed to run in parallel."
                        );
  }

  #Set the size of the argument buffer
  $temp = $hashCtrl->SetSizeOfArgBuf($argBufSize);
  #Check if setting the siz eof the argument buffer was successfull
  if($temp != 0)
  {
    #Setting the size of the argument buffer failed, due to the fact that the limit of 255 Bytes was
    #exceeded
    $hashCtrl->AddReport( "The size of the argument buffer did exceed the number of 255 Bytes.\n" .
                          "The size was automatically corrected to 255 Bytes. This means, that " .
                          "not all possible combinations of tests are allowed to run in parallel."
                        );
  }

  ##################################################################################################
  # Step 5: Generation of file content
  ##################################################################################################
    my $aref_freezes = getArefFreezeElements($PtConfHash);
  etc_generator::SetSelfStoreDir($$PtSelfDir);
  etc_generator::CreateFileContent($hashCtrl, $hashReport, \%DblDeclList, $aref_freezes,$PtConfHash);
   
     
    checkMissingFreezeName($aref_freezes);
    checkDoubleSdCaption($aref_freezes);
    checkMultipleFreezes($aref_freezes);
    checkIncompleteSD($aref_freezes);
  
    my $gen = etc_generator->new($$PtSelfDir);  
    my $ComDia_ETC = $gen->CreateExportHref($hashCtrl);
    $ComDia_ETC = $gen->getComDiaHref($ComDia_ETC, $aref_freezes);
  
    if (conf_process::IsModuleExistent('ComDia_ETC'))
    {
        conf_process::Push( WhoAmI(), ['ComDia_ETC', 'COMDIA_ETC_ELEMENTS'], $ComDia_ETC->{COMDIA_ETC_ELEMENTS} );
    }

  ##################################################################################################
  # Step 6: Definition of files that are to be created
  ##################################################################################################
  @hashGenerateFiles_a =
  (
    {
        FILE => $$PtIncDir . $gen_files{"headers"}[0],
        CONTENT => $hashReport->{hfile},
    },
    {
        FILE => $$PtIncDir . $gen_files{"headers"}[1],
        CONTENT => $hashReport->{hprivfile},
    },
    {
        FILE => $$PtSrcDir . $gen_files{"csources"}[0],
        CONTENT => $hashReport->{cfile},
    },
    {
        FILE => $$PtReportDir . "/etc_report.txt",
        CONTENT => $hashReport->{report},
    },
    {
        FILE => $$PtPavastDir . $gen_files{"pavastvariant"}[0],
        CONTENT => $hashReport->{pavast},
    },
# Commented by: hmn2fe @ 2008-01-17 09:55:28
#     {
#         FILE => $$PtPacoinDir . $gen_files{"pacoin"}[0],
#         CONTENT => $hashReport->{pacoin},
#     },
    {
        FILE => $$PtPavalaDir . $gen_files{"pavala"}[0],
        CONTENT => $hashReport->{pavala_de},
    },
    {
        FILE => $$PtPavalaDir . $gen_files{"pavala"}[1],
        CONTENT => $hashReport->{pavala_en},
    },
    {
        FILE => $$PtPavalaDir . $gen_files{"pavala"}[2],
        CONTENT => $hashReport->{pavala_it},
    },
    {
        FILE => $$PtPavalaDir . $gen_files{"pavala"}[3],
        CONTENT => $hashReport->{pavala_fr},
    },
    {
        FILE => $$PtExportDir . $gen_files{"exports"}[0],
        CONTENT => $hashReport->{export},
    },
  );
  
    conf_process::CreateDumpFileLocalHash($gen_dumps_target . "etc_hashdump.txt", $hashCtrl);
    conf_process::CreateDumpFileLocalHash($gen_dumps_target . "etc_hashdump_input.txt", $PtConfHash);
}


####################################################################################################
# checkIncompleteSD
#   check if contents of SD element contain complete caption/value pair. Report found problem elements 
# using conf_process::Exit interface
# $_[0] Aref to input hash
####################################################################################################
sub checkIncompleteSD
{
    my $aref = shift;
    
    unless(defined $aref)
    {
        return;
    }
    
    foreach my $fr (@{$aref})
    {
        my $fr_name = $fr->{ETC_FREEZE_ELEMENT_NAME}->{content};

        if(exists $fr->{ETC_FREEZE_SDS} and exists $fr->{ETC_FREEZE_SDS}->{ETC_FREEZE_SD})
        {
            my @aSd = @{$fr->{ETC_FREEZE_SDS}->{ETC_FREEZE_SD}};
           
            foreach my $sd (@aSd) 
            {
                my $cap = $sd->{ETC_FREEZE_SD_CAPTION}->{content};
                my $val = $sd->{ETC_FREEZE_SD_VALUE}->{content};

               if(!defined $cap or $cap eq q{} or 
                  !defined $val or $val eq q{})
               {
                   conf_process::Exit("ETC : $fr_name : Incomplete freeze special data caption/value pairs in $fr->{FileRef}");   
               }
            }
            
        } 

    }
        
    return;
}

####################################################################################################
# checkMultipleFreezes
#   check if all freeze elements have no multiple occurance. Report found problem elements using
# conf_process::Exit interface
# $_[0] Href to input hash
####################################################################################################
sub checkMultipleFreezes
{
    my $aref = shift;
    
    unless(defined $aref)
    {
        return;
    }
    
    foreach my $fr (@{$aref})
    {
        my $fr_name = $fr->{ETC_FREEZE_ELEMENT_NAME}->{content};
        
        my $count = 0;
        foreach my $fr2 (@{$aref})
        {
            my $fr_name2 = $fr2->{ETC_FREEZE_ELEMENT_NAME}->{content};
            if($fr_name eq $fr_name2)
            {
                $count++;
            }
        }
        if($count > 1)
        {
            conf_process::Exit("ETC : $fr_name : Multiple definition of freeze configuration in $fr->{FileRef}");
        } 
    }
    
    return;
}

####################################################################################################
# checkDoubleSdCaption
#   check if double sd caption elements exists, use conf_process::Exit if found any.
# $_[0] Href to freeze array
####################################################################################################
sub checkDoubleSdCaption
{
    my $aref = shift;
    
    unless(defined $aref)
    {
        return;
    }
    
    foreach my $fr (@{$aref})
    {
        my $fr_name = $fr->{ETC_FREEZE_ELEMENT_NAME}->{content};
        
        if(exists $fr->{ETC_FREEZE_SDS} and exists $fr->{ETC_FREEZE_SDS}->{ETC_FREEZE_SD})
        {
            my @aref1 = @{$fr->{ETC_FREEZE_SDS}->{ETC_FREEZE_SD}};
            my @aref2 = @{$fr->{ETC_FREEZE_SDS}->{ETC_FREEZE_SD}};
           
            foreach my $sd1 (@aref1) {
                my $cap1 = $sd1->{ETC_FREEZE_SD_CAPTION}->{content};
                my $count = 0;
                foreach my $sd2 (@aref2) {
                    my $cap2 = $sd2->{ETC_FREEZE_SD_CAPTION}->{content};
                    if($cap1 eq $cap2)
                    {
                        $count++;
                    }
               }
               if($count > 1)
               {
                   conf_process::Exit("ETC : $fr_name : Double definition of freeze special data caption in $fr->{FileRef}");   
               }
            }
            
        }   
    }
    
    return;
}

####################################################################################################
# checkMissingFreezeName
#   check if ETC_FREEZE_ELEMENT_NAME exists and not empty for all freeze elements
# $_[0] Aref to freeze array
####################################################################################################
sub checkMissingFreezeName
{
    my $aref = shift;
    
    unless(defined $aref)
    {
        return;
    }
       
    foreach my $f (@{$aref}) 
    {
        my $name = $f->{ETC_FREEZE_ELEMENT_NAME}->{content};
        if(!defined $name or $name eq q{})
        {
            conf_process::Exit("ETC : ETC_FREEZE_ELEMENT_NAME is missing in $f->{FileRef}");
        }
    }   
    
}

####################################################################################################
# getFreezeElements
# Routine checks if input data include freeze part and returns href to it (if any)
# $_[0] href to input data
# Returns aref to ETC_FREEZE_ELEMENT of etc_std.dtd
####################################################################################################
sub getArefFreezeElements
{
    my $href = shift;
    
    if(freezesNotExist($href))
    {
        return undef;
    }
    
    return $href->{ETC}->{ETC_FREEZE_ELEMENTS}->{ETC_FREEZE_ELEMENT};
}

####################################################################################################
# checkMultipleFreezes
#   check if all freeze elements have no multiple occurance. Report found problem elements using
# conf_process::Exit interface
# $_[0] Href to input hash
####################################################################################################
sub freezesNotExist
{
    my $href = shift;

    if(!exists $href->{ETC}->{ETC_FREEZE_ELEMENTS} or !exists $href->{ETC}->{ETC_FREEZE_ELEMENTS}->{ETC_FREEZE_ELEMENT})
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

  open(FILE, "< $FileName")
       or conf_process::Exit( "\nERROR (" . WhoAmI() . ")\nTemplate file $FileName not existing");
  {
      local $/;
      $ret = <FILE>;
  }
  close(FILE);
  return $ret;
}




####################################################################################################
# Min
# Returns the smallest of the two given values
# $_[0] Value 1
# $_[1] Value 2
# Returns the smallest of the two given values
####################################################################################################
sub Min
{
  my  ($val1, $val2)  = @_;
  if($val1 < $val2)
  {
    return $val1;
  }
  else
  {
    return $val2;
  }
}

####################################################################################################
# Max
# Returns the biggest of the two given values
# $_[0] Value 1
# $_[1] Value 2
# Returns the biggest of the two given values
####################################################################################################
sub Max
{
  my  ($val1, $val2)  = @_;
  if($val1 > $val2)
  {
    return $val1;
  }
  else
  {
    return $val2;
  }
}



####################################################################################################
# Clean
#   Cleans a string of leading and trailing spaces, newlines
# $_[0] String
#   Returns the clean string
####################################################################################################
sub Clean
{
  my  ($str)  = @_;
  $str =~ s/^ *//g;
  $str =~ s/ *$//g;
  $str =~ s/ *\n *//g;
  return $str;
}

####################################################################################################
# CheckANSI
# Checks a given string for ANSI conformity
#
# $_[0] String
# $_[1] Pointer to result string (if result is not 1)
# $_[2] Type of check:
#       NAME  : A simply check is executed if no special characters are involved
#       DEFINE: It's also checked whether "[" and "]" are in the string.
# Returns whether the string suits ANSI or not:
#   0 : Is not ANSI conform
#   1 : Is ANSI conform
####################################################################################################
sub CheckANSI
{
  my  ($str, $ptMess, $type)  = @_;

  if($str =~ /[öäüß?\/\\\"\(\)\{\}#\+\*\-\~\s]/)
  {
    $$ptMess = "One of the following characters was found in the string:\n".
              "ö ä ü ß ? \/ \\ \" \( \) \{ \} # \+ \* \- \~ \n tab or space";
    return 0;
  }
  if(uc($type) eq "DEFINE")
  {
    #Additionally check for "[" and "]"
    if($str =~ /[\[\]]/)
    {
      $$ptMess = "A string that is meant to be a #define contains \"[\" or \"[\".\n".
                "This is not allowed\n";
      return 0;
    }
  }
  #Everything is fine, clear the message string and return a positive answer.
  $$ptMess = "";
  return 1;
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}
