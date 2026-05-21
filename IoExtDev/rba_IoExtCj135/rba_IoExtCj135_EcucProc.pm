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
#    __   __   ___  ___
#   /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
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
#
#************************************************************************
# List Of Changes
#
# $History$
#
#
#************************************************************************
#</RBHead>


#######################################################################################################################
#
#   sub Forward   - forward data to other modules
#   sub Generate
#
#######################################################################################################################
package rba_IoExtCj135_EcucProc;

use conf_process;
use strict;
use Storable qw(dclone);    # hold function for recursive copy of deep data storages
use warnings;
use Data::Dumper;

#######################################################################################################################
#
#  Definition of header and end string for generated files in case of disabled configuration
#
#######################################################################################################################

my $rba_IoExtCj135_HeaderString;

$rba_IoExtCj135_HeaderString = <<"RBA_IOEXTCJ135_HEAD";
/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
*/

RBA_IOEXTCJ135_HEAD

#######################################################################################################################
#
#  Definition of DIA call back function string for generation of Heater diagnosis file
#
#######################################################################################################################

my $rba_IoExtCj135_DiaCallBackFunctionString;

$rba_IoExtCj135_DiaCallBackFunctionString = <<"RBA_IOEXTCJ135_DIACALLBACK";
/*
 *********************************************************************************************************************
 * Callback function for the Diagnostic data Dev </NUM_DEV/>
 *********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagCallback_Dev</NUM_DEV/>(void)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;
    uint32 stgData_u32                    = 0;

    /* check if this call back function is valid for the actual data set */
    /* this is a protection against illegal access */
    if((Pb_pcst->stCallBackCfg_cu8 & ((uint8)((uint8)1 << (uint8)</NUM_DEV/>))) != (uint8)0)
    {
        /* call function to fetch error bits from Power Stage driver for Device </NUM_DEV/> */
        Pb_pcst->callBack_cpcas[</NUM_DEV/>].CdrvGetDiagInfo_cfp( Pb_pcst->callBack_cpcas[</NUM_DEV/>].idSignal_u16
                                                       ,&stgData_u32
                                                      );

        rba_IoExtCj135_EvalDiaCallback(stgData_u32,</NUM_DEV/>);
    }
}

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

RBA_IOEXTCJ135_DIACALLBACK

#######################################################################################################################
#
#  Forwards any configuration settings not handled by this module itself to other modules.
#
#######################################################################################################################

sub Forward
{
  my %dir_h;

  $dir_h{csources} = $_[1][0];
  $dir_h{headers}  = $_[1][1];
  $dir_h{reports}  = $_[1][6];
  $dir_h{dumps}    = $_[1][7];
  $dir_h{scripts}  = $_[2];

  # format information for report and file generation
  # define block size
  my $cbs_s = 113;

  # report block size
  my $rbs_s = 76;

  # define block size
  my $dbs_s = 80;

  # report file content
  my $rba_IoExtCj135_RFile_s = "";

  conf_process::Log("Starting rba_IoExtCj135_Forward");

  #------------------------------------------------------------------------------------------------------------------
  # required the sub modules
  #------------------------------------------------------------------------------------------------------------------
  require $dir_h{scripts} . "rba_IoExtCj135_Library.pm";

  #------------------------------------------------------------------------------------------------------------------
  # Get the ECUC values for this module
  #------------------------------------------------------------------------------------------------------------------
  my $ecuc_ph = conf_process::Pop("rba_IoExtCj135");

  #------------------------------------------------------------------------------------------------------------------
  # Check if rba_IoExtCj135_ConfigSet exists
  #------------------------------------------------------------------------------------------------------------------

  if (exists $ecuc_ph->{rba_IoExtCj135_ConfigSet})
  {
    #--------------------------------------------------------------------------------------------------------------
    # build report file header
    #--------------------------------------------------------------------------------------------------------------
    $rba_IoExtCj135_RFile_s .= rba_IoExtCj135_Library::StrForm( "Report for CJ135 configuration","tb".$rbs_s);
    $rba_IoExtCj135_RFile_s .= rba_IoExtCj135_Library::StrForm( "Version of CJ135 configuration script\n which has built the ".
                                                                "configuration\n \nrba_IoExtCj135_EcucProc.pm\n \n"
                                                               ,"tb".$rbs_s
                                                              );

    $rba_IoExtCj135_RFile_s.=  rba_IoExtCj135_Library::StrForm("Input Configuration data","tb".$rbs_s);
    $rba_IoExtCj135_RFile_s.=  rba_IoExtCj135_Library::StrForm("Found: rba_IoExtCj135_General",$rbs_s);

    $rba_IoExtCj135_RFile_s.=  rba_IoExtCj135_Library::StrForm("Found: rba_IoExtCj135_ConfigSet [".
                                                               (scalar @{$ecuc_ph->{rba_IoExtCj135_ConfigSet}} ).
                                                               "]","nl".$rbs_s
                                                              );

    #------------------------------------------------------------------------------------------------------------------
    # check maximum number of ASIC's over all post build configurations
    #------------------------------------------------------------------------------------------------------------------
    my $maxNumDev_s  =  0;

    foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCj135_ConfigSet}})
    {
      my $num_dev_s = 0;

      if (defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage})
      {
        $num_dev_s = scalar @{$currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage}};
        # check if number of devices is greater than number of devices stored from previous cycle
        if($maxNumDev_s < $num_dev_s)
        {
           $maxNumDev_s = $num_dev_s;
        }
      }
      # get name of post build data set
      my $namePb_s = $currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content};

      $rba_IoExtCj135_RFile_s.=  rba_IoExtCj135_Library::StrForm("  -> ".pack("A35",$namePb_s)." with [".$num_dev_s.
                                                                 "] configured Devices","nl".$rbs_s);
    }
    # add maximum number of ASIC's to report file
    $rba_IoExtCj135_RFile_s .= rba_IoExtCj135_Library::StrForm("\n"."Maximum number of IC's over all datasets: [".
                                                               $maxNumDev_s."]\n \n","tb".$rbs_s);

    if($maxNumDev_s > 0)
    {
      if($maxNumDev_s > 4)
      {
        conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                    \n". ### error
                           "#                                                       \n". ### error
                           "#   Number of devices ${maxNumDev_s} exceeds maximum    \n". ### error
                           "#   Only 4 devices can be configured!                   \n". ### error
                           "#                                                       \n"  ### error
                          );                                                             ### error
      }

      #--------------------------------------------------------------------------------------------------------------
      # make IoExtLib stuff
      #--------------------------------------------------------------------------------------------------------------

      # Forward 2 ExtLib
      rba_IoExtCj135_Library::Forward2ExtLib($ecuc_ph, \$rba_IoExtCj135_RFile_s);

      #--------------------------------------------------------------------------------------------------------------
      # make DIO stuff
      #--------------------------------------------------------------------------------------------------------------

      # Forward 2 DIO
      rba_IoExtCj135_Library::Forward2Dio($ecuc_ph, \$rba_IoExtCj135_RFile_s);

      #--------------------------------------------------------------------------------------------------------------
      # make GTM stuff
      #--------------------------------------------------------------------------------------------------------------

      # Forward 2 GTM
      rba_IoExtCj135_Library::Forward2Gtm($ecuc_ph, \$rba_IoExtCj135_RFile_s);

      #--------------------------------------------------------------------------------------------------------------
      # make ICU stuff (for discrete power stage diagnosis only)
      #--------------------------------------------------------------------------------------------------------------

      # Forward 2 ICU
      rba_IoExtCj135_Library::Forward2IoMcuIcu($ecuc_ph, \$rba_IoExtCj135_RFile_s);

      #--------------------------------------------------------------------------------------------------------------
      # make Heater Power Stage stuff
      #--------------------------------------------------------------------------------------------------------------

      # Forward 2 ExtDevice
      rba_IoExtCj135_Library::Forward2ExtDevice($ecuc_ph, \$rba_IoExtCj135_RFile_s);

      #--------------------------------------------------------------------------------------------------------------
      # make Diagnose stuff
      #--------------------------------------------------------------------------------------------------------------

      # Forward 2 IoDiagPs
      rba_IoExtCj135_Library::Forward2IoDiagPs($ecuc_ph, \$rba_IoExtCj135_RFile_s);

      #--------------------------------------------------------------------------------------------------------------
      # make PWM stuff
      #--------------------------------------------------------------------------------------------------------------

      # Forward 2 PWM
      rba_IoExtCj135_Library::Forward2Pwm($ecuc_ph, \$rba_IoExtCj135_RFile_s);

      #--------------------------------------------------------------------------------------------------------------
      # make SPI stuff
      #--------------------------------------------------------------------------------------------------------------

      # Processing of SPI configuration Data and Forward to SPI driver
      rba_IoExtCj135_Library::Forward2Spi($ecuc_ph);
    }
  }

  if($rba_IoExtCj135_RFile_s eq "")
  {
    $rba_IoExtCj135_RFile_s = rba_IoExtCj135_Library::StrForm( "\n"." " x15 ."N O   C J 1 3 5".
                                                               "  C O N F I G U A T I O N   F O U N D !\n \n"
                                                              ,"t"."tb".$rbs_s
                                                             );
  }

  # write report 
  conf_process::GenerateFile($dir_h{reports}  ."rba_IoExtCj135_ForwardReport.txt",   $rba_IoExtCj135_RFile_s);

  conf_process::Log("End rba_IoExtCj135_Forward");
}

#######################################################################################################################
#
#  Generates the actual output files.
#
#######################################################################################################################
sub Generate
{
  my %dir_h;

  $dir_h{csources} = $_[1][0];
  $dir_h{headers}  = $_[1][1];
  $dir_h{reports}  = $_[1][6];
  $dir_h{dumps}    = $_[1][7];
  $dir_h{scripts}  = $_[2];

  my $hFile_s             = "";
  my $cFile_s             = "";
  my $cFilePBcfg_s        = "";
  my $hFilePBcfg_s        = "";
  my $cFilepHtrStgDiag_s  = "";
  my $hFilepHtrStgDiag_s  = "";
  my $devEnumStr_s        = "";
  my $devNumStr_s         = "";
  my @adcTriggerCfg_a     = (0,0,0,0);
  my $adcCfg_s            = 0;
  my @disDiagCfg_a        = (0,0,0,0);
  my $disDiagCfg_s        = 0;

  # report file content
  my $rba_IoExtCj135_RFile_s = "";

  # header template variables
  my $extDeviceName_s        = "";
  my $diagCallbackDecl_s     = "";

  # code template variables  
  my $diagCallback_s         = "";

  my %template_files_h = (
                           "cFile_s"            => "rba_IoExtCj135_Cfg.ct",
                           "hFile_s"            => "rba_IoExtCj135_Cfg.ht",
                           "cFilePBcfg_s"       => "rba_IoExtCj135_PBcfg.ct",
                           "hFilePBcfg_s"       => "rba_IoExtCj135_PBcfg.ht",
                           "cFilepHtrStgDiag_s" => "rba_IoExtCj135_HtrStgDiag.ct",
                           "hFilepHtrStgDiag_s" => "rba_IoExtCj135_HtrStgDiag.ht",
                         );

  # format information for report and file generation
  # define block size
  my $cbs_s = 113;

  # report block size
  my $rbs_s = 76;

  # define block size
  my $dbs_s = 80;

  conf_process::Log("Starting rba_IoExtCj135_Generate");

  #------------------------------------------------------------------------------------------------------------------
  # required the sub modules
  #------------------------------------------------------------------------------------------------------------------
  require $dir_h{scripts} . "rba_IoExtCj135_Library.pm";


  $rba_IoExtCj135_RFile_s .= rba_IoExtCj135_Library::StrForm( "\n"."Section Generate \n \n"
                                                             ,"t"."tb".$rbs_s
                                                            );

  #------------------------------------------------------------------------------------------------------------------
  # READ header file template
  #------------------------------------------------------------------------------------------------------------------

  $hFile_s = conf_process::GetFileContent( 'rba_IoExtCj135', $dir_h{scripts} . $template_files_h{hFile_s});

  #------------------------------------------------------------------------------------------------------------------
  # READ source file template
  #------------------------------------------------------------------------------------------------------------------

  $cFile_s = conf_process::GetFileContent( 'rba_IoExtCj135', $dir_h{scripts} . $template_files_h{cFile_s});

  #------------------------------------------------------------------------------------------------------------------
  # READ header file template for post build configuration data
  #------------------------------------------------------------------------------------------------------------------

  $cFilePBcfg_s = conf_process::GetFileContent( 'rba_IoExtCj135', $dir_h{scripts} . $template_files_h{cFilePBcfg_s});

  #------------------------------------------------------------------------------------------------------------------
  # READ source file template for post build configuration data
  #------------------------------------------------------------------------------------------------------------------

  $hFilePBcfg_s = conf_process::GetFileContent( 'rba_IoExtCj135', $dir_h{scripts} . $template_files_h{hFilePBcfg_s});

  #------------------------------------------------------------------------------------------------------------------
  # READ header file template for CDRV Diagnosis
  #------------------------------------------------------------------------------------------------------------------

  $cFilepHtrStgDiag_s = conf_process::GetFileContent( 'rba_IoExtCj135', $dir_h{scripts} . $template_files_h{cFilepHtrStgDiag_s});

  #------------------------------------------------------------------------------------------------------------------
  # READ source file template for CDRV Diagnosis
  #------------------------------------------------------------------------------------------------------------------

  $hFilepHtrStgDiag_s = conf_process::GetFileContent( 'rba_IoExtCj135', $dir_h{scripts} . $template_files_h{hFilepHtrStgDiag_s});

  #------------------------------------------------------------------------------------------------------------------
  # required the sub modules
  #------------------------------------------------------------------------------------------------------------------
  require $dir_h{scripts} . "rba_IoExtCj135_Library.pm";

  #------------------------------------------------------------------------------------------------------------------
  # Get the ECUC values for this module
  #------------------------------------------------------------------------------------------------------------------
  my $ecucInput_ph = conf_process::Pop("rba_IoExtCj135");

  #------------------------------------------------------------------------------------------------------------------
  # Check if a dataset is configured
  #------------------------------------------------------------------------------------------------------------------
  if(exists $ecucInput_ph->{rba_IoExtCj135_ConfigSet})
  {
    #------------------------------------------------------------------------------------------------------------------
    # Dump always the raw ECUC values
    #------------------------------------------------------------------------------------------------------------------
    conf_process::CreateDumpFileLocalHash($dir_h{dumps}.'rba_IoExtCj135_confhash_dump_Report.txt',$ecucInput_ph);

    # read original number of post build data set before shrinking
    my $mumPbSetOrigin_s = scalar(@{$ecucInput_ph->{rba_IoExtCj135_ConfigSet}});

    #------------------------------------------------------------------------------------------------------------------
    # Shrink the config hash
    #------------------------------------------------------------------------------------------------------------------
    my $ecucUniqueList_ph = conf_process::GetPbDataSetUniqueList ($ecucInput_ph->{rba_IoExtCj135_ConfigSet});
    my $ecuc_ph = rba_IoExtCj135_Library::ShrinkHash ($ecucInput_ph,"rba_IoExtCj135_ConfigSet",$ecucUniqueList_ph);

    #------------------------------------------------------------------------------------------------------------------
    # check container ( at this point each container must be available )
    #------------------------------------------------------------------------------------------------------------------
    if ( !( defined $ecuc_ph->{rba_IoExtCj135_General}{rba_IoExtCj135_General__KEY}{content} ) )
    {
      conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                   \n". ### error
                         "#                                                      \n". ### error
                         "# ARXML-Container rba_IoExtCj135_General is missing    \n". ### error
                         "#                                                      \n"  ### error
                        );                                                            ### error
    }

    #------------------------------------------------------------------------------------------------------------------
    # make general stuff
    #------------------------------------------------------------------------------------------------------------------
    my $general_defines_s = "";

    if ( !( defined $ecuc_ph->{rba_IoExtCj135_General}{rba_IoExtCj135_DevErrorDetect}{content} ) )
    {
      conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                  \n". ### error
                         "#                                                     \n". ### error
                         "# XML-Tag rba_IoExtCj135_DevErrorDetect is missing    \n". ### error
                         "#                                                     \n"  ### error
                        );                                                           ### error
    }
    if (conf_process::GetBoolean($ecuc_ph->{rba_IoExtCj135_General}{rba_IoExtCj135_DevErrorDetect}{content}) == 1)
    {
      $general_defines_s .= rba_IoExtCj135_Library::AddDefine("_CFG_DEV_ERROR_DETECT","STD_ON",48);
    }
    else
    {
      $general_defines_s .= rba_IoExtCj135_Library::AddDefine("_CFG_DEV_ERROR_DETECT","STD_OFF",48);
    }

    if (!(defined $ecuc_ph->{rba_IoExtCj135_General}{rba_IoExtCj135_VersionInfoApi}{content}))
    {
      conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                  \n". ### error
                         "#                                                     \n". ### error
                         "# XML-Tag rba_IoExtCj135_VersionInfoApi is missing    \n". ### error
                         "#                                                     \n"  ### error
                        );                                                           ### error
    }

    # check version Info API is desired
    if (conf_process::GetBoolean($ecuc_ph->{rba_IoExtCj135_General}{rba_IoExtCj135_VersionInfoApi}{content}) == 1)
    {
      $general_defines_s .= rba_IoExtCj135_Library::AddDefine("_CFG_VERSION_INFO_API","STD_ON",48);
    }
    else
    {
      $general_defines_s .= rba_IoExtCj135_Library::AddDefine("_CFG_VERSION_INFO_API","STD_OFF",48);
    }

    $rba_IoExtCj135_RFile_s .= rba_IoExtCj135_Library::StrForm( "GENERAL DEFINES\n", "tb" . $rbs_s . ",0" );
    # add defines to report file
    $rba_IoExtCj135_RFile_s .= $general_defines_s."\n";

    my $general_s = "\n" . rba_IoExtCj135_Library::StrForm( "GENERAL DEFINES\n", "cb" . $cbs_s . ",0" );
    $general_s .= $general_defines_s;

    # add tag RBA_IOEXTCJ135_GENERAL_DEFINES before replace for later append of data
    $general_s .= "</RBA_IOEXTCJ135_GENERAL_DEFINES/>";

    # replace tag RBA_IOEXTCJ135_GENERAL_DEFINES in header file
    $hFile_s    =~ s/<\/RBA_IOEXTCJ135_GENERAL_DEFINES\/>/$general_s/g;

    if ( !( exists $ecuc_ph->{rba_IoExtCj135_ConfigSet} ) )
    {
        conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                   \n".     ### error
                           "#                                                      \n" .    ### error
                           "# ARXML-Container rba_IoExtCj135_ConfigSet is missing  \n" .    ### error
                           "# minimum 1 required                                   \n" .    ### error
                           "#                                                      \n"      ### error
                          );                                                                ### error
    }

    #------------------------------------------------------------------------------------------------------------------
    # check maximum number of IC's over all post build configurations
    #------------------------------------------------------------------------------------------------------------------
    my $maxNumDev_s =  0;
    my $diagOn_s    =  0;
    my %incHeader_h = ();

    foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCj135_ConfigSet} } )
    {
      my $num_dev_s = 0;

      if ( defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage})
      {
        $num_dev_s = scalar @{ $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage} };

        # check if number of devices is greater than number of devices stored from previous cycle
        if ( $maxNumDev_s < $num_dev_s )
        {
          $maxNumDev_s = $num_dev_s;
        }

        if (!(defined $currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content}))
        {
          conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                  \n". ### error
                             "#                                                     \n". ### error
                             "# XML-Tag rba_IoExtCj135_ConfigSet__KEY is missing    \n". ### error
                             "#                                                     \n"  ### error
                            );                                                           ### error
        }
      }

      # get name of post build data set
      my $namePb_s = $currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content};

      # get name of post build variant
      my $namePbVariant_s = rba_IoExtCj135_Library::GetPostBuildConfigSetID("rba_IoExtCj135_EcucProc"
                                                                            ,$namePb_s
                                                                           );
      # create define for number of devices for this post build data set
      my $locLenOfDefine_s = 48;

      if(length(uc($namePbVariant_s)) > 15)
      {
        $locLenOfDefine_s = length(uc($namePbVariant_s)) + 31;
      }

      $devNumStr_s .= rba_IoExtCj135_Library::AddDefine( uc($namePbVariant_s) ."_NUM_DEV", $num_dev_s, $locLenOfDefine_s );

      ####################################  do heater dependent stuff  ################################
      # first sort heater to device
      my @sortedStage_a = sort {$a->{rba_IoExtCj135_1HcDevice}{content} cmp $b->{rba_IoExtCj135_1HcDevice}{content}}
                                @{$currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage}};
      # loop over all devices
      foreach my $powerStage_s (@sortedStage_a)
      {
        # get device name
        my $dev_s = $powerStage_s->{rba_IoExtCj135_1HcDevice}{content};

        # extract decimal number of device
        $dev_s =~ /(\d+)/;
        my $cntNumDev_s = $1;

        ####################################  START OF CALLBACK FUNCTION GENERATION  ################################

        # get device name in lower case letters
        my $deviceSelect_s = lc($powerStage_s->{rba_IoExtCj135_5HcDeviceSelect}{content});

        # change first letter to upper case 
        $deviceSelect_s = "\u${deviceSelect_s}";

        if(  ( uc($deviceSelect_s) !~ "DISCRETE" )
           ||((defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_Diag__KEY}{content}))
          )
        {
          # only if the Heater power stage Diagnosis is configured 
          if(defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_HtrPwrStage_Diagnosis__KEY}{content})
          {
            ################################## START OF HEADER TEMPLATE GENERATION ##################################
            # check if this is the first loop ($diagOn_s == 0)
            if($diagOn_s == 0)
            {
              $extDeviceName_s .= rba_IoExtCj135_Library::AddDefine("_CFG_STANDARD_DIAG","STD_ON",48)."\n";
              $diagOn_s = 1;
            }

            # check if this type has been included already (do not generate a header information for discrete diagnosis)
            if(  (!(defined  $incHeader_h{$deviceSelect_s}))
               &&(uc($deviceSelect_s) !~ "DISCRETE")
              )
            {
              $extDeviceName_s .= "#include \"rba_IoExt$deviceSelect_s\.h\"\n";

              # add AR Version Check
              $extDeviceName_s .= "\n#if (   (!defined(RBA_IOEXT".uc($deviceSelect_s)."_AR_RELEASE_MAJOR_VERSION))   ".
                                  "                               \\\n".
                                  "     || (RBA_IOEXT".uc($deviceSelect_s)."_AR_RELEASE_MAJOR_VERSION != ".
                                  "RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION) \\\n".
                                  "    )\n".
                                  "# error \"AUTOSAR major version undefined or mismatched\"\n".
                                  "#endif\n".
                                  "#if (   (!defined(RBA_IOEXT".uc($deviceSelect_s)."_AR_RELEASE_MINOR_VERSION))   ".
                                  "                               \\\n".
                                  "     || (RBA_IOEXT".uc($deviceSelect_s)."_AR_RELEASE_MINOR_VERSION != ".
                                  "RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION) \\\n".
                                  "    )\n".
                                  "# error \"AUTOSAR minor version undefined or mismatched\"\n".
                                  "#endif\n\n";
              # remember this type has been included already
              $incHeader_h{$deviceSelect_s} = $deviceSelect_s;
            }
            # save device name to hash (later used to decide if dia call back function needs to be generated)
            $incHeader_h{"GenerateCallBack_Num_${cntNumDev_s}"} = $cntNumDev_s;
          } #end of if statement for Diagnosis
        }
      }
    }

    if ($diagOn_s == 1)
    {
      my $ioDiagPs_SigIdx_s = "";

      # build ioDiagPs Signal Index
      for ( my $cntNumDev_s = 0 ; $cntNumDev_s < $maxNumDev_s ; $cntNumDev_s++ )
      {
        $ioDiagPs_SigIdx_s .= "\n/* MR12 RULE 1.3,5.2 VIOLATION: String to long but is given by IoDiagPs rules */";
        $ioDiagPs_SigIdx_s .= "\n#define rba_IoExtCj135Conf_rba_IoExtCj135_SignalCdrv".
                              "_rba_IoExtCj135_HtrCtrl".$cntNumDev_s." ".$cntNumDev_s;

        # check if a dia call back function needs to be generated 
        if(defined($incHeader_h{"GenerateCallBack_Num_${cntNumDev_s}"}))
        {
          $diagCallback_s .=  $rba_IoExtCj135_DiaCallBackFunctionString;
          $diagCallback_s  =~ s/<\/NUM_DEV\/>/$cntNumDev_s/g;

          $diagCallbackDecl_s .= "extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135".
                                 "_DiagCallback_Dev${cntNumDev_s}(void);\n";
        }
      }

      # write to post build Header template to generate the callback function declarations.
      $hFilepHtrStgDiag_s  =~ s/<\/EXT_DEV_HEADER\/>/$extDeviceName_s/g;
      $hFilepHtrStgDiag_s  =~ s/<\/DEFINE_IODIAGPS_SIGIDX\/>/$ioDiagPs_SigIdx_s/g;
      $hFilepHtrStgDiag_s  =~ s/<\/DECLARE_DIAG_CALLBACK\/>/$diagCallbackDecl_s/g;

      # write to post build Code template to generate the callback funtions.
      $cFilepHtrStgDiag_s =~ s/<\/FUNCTION_DIAG_CALLBACK\/>/$diagCallback_s/g;
    }
    else
    {
      $cFilepHtrStgDiag_s   = "/* This file has been left empty on purpose. */\n";

      $hFilepHtrStgDiag_s   = $rba_IoExtCj135_HeaderString;
      $hFilepHtrStgDiag_s  .= "#ifndef RBA_IOEXTCJ135_HTRSTGDIAG_H\n";
      $hFilepHtrStgDiag_s  .= "#define RBA_IOEXTCJ135_HTRSTGDIAG_H\n\n";
      $hFilepHtrStgDiag_s  .= "/* The Power Stage Diagnosis has been switched off!! */\n";
      $hFilepHtrStgDiag_s  .= rba_IoExtCj135_Library::AddDefine("_CFG_STANDARD_DIAG","STD_OFF",48);
      $hFilepHtrStgDiag_s  .= "\n/* RBA_IOEXTCJ135_HTRSTGDIAG_H */\n";
      $hFilepHtrStgDiag_s  .= "#endif\n";
    }
    ###########################################  END OF File GENERATION  #############################################

    if ( $maxNumDev_s > 0 )
    {
      $devEnumStr_s .= rba_IoExtCj135_Library::AddDefine( "_NUM_PB"
                                                         ,scalar @{$ecuc_ph->{rba_IoExtCj135_ConfigSet}} + 1
                                                         ,48
                                                        );
      $devEnumStr_s .= $devNumStr_s;
      $devEnumStr_s .= rba_IoExtCj135_Library::AddDefine("_MAX_NUM_DEV",${maxNumDev_s},48);

      #--------------------------------------------------------------------------------------------------------------
      # make Post Build stuff
      #--------------------------------------------------------------------------------------------------------------

      # add Post Build configuration to C- and H-File
      my %postBuildData_h = rba_IoExtCj135_Library::BuildPostBuildData(  $ecuc_ph
                                                                       , $ecucUniqueList_ph
                                                                       , $mumPbSetOrigin_s
                                                                       , \$rba_IoExtCj135_RFile_s 
                                                                      );

      foreach my $currPostBuildData_s ( sort keys %postBuildData_h )
      {
        # filter for additional data 
        if($currPostBuildData_s !~ "DATA_ADDITIONAL")
        {
          $cFilePBcfg_s =~ s/<\/$currPostBuildData_s\/>/\n$postBuildData_h{$currPostBuildData_s}/g;
          $hFilePBcfg_s =~ s/<\/$currPostBuildData_s\/>/\n$postBuildData_h{$currPostBuildData_s}/g;
        }
        else
        {
          # check for ADC trigger configuration
          if($currPostBuildData_s =~ "DATA_ADDITIONAL_ADC_TRIGGER_CFG_DEV")
          {
            # extract decimal number of device
            $currPostBuildData_s =~ /(\d+)/;
            my $cntNumDev_s = $1;

            # set adc trigger config marker for appropriate device
            $adcTriggerCfg_a[$cntNumDev_s] = 1;

            # prevent multiple defines of ADC config defines
            if($adcCfg_s == 0)
            {
              # add define ADC config present
              $devEnumStr_s .= rba_IoExtCj135_Library::AddDefine("_ADC_CFG",1,48);
              $adcCfg_s = 1;
            }
          }

          # check for discrete diagnosis configuration
          if($currPostBuildData_s =~ "DATA_ADDITIONAL_DISCRETE_DIAG_CFG_DEV")
          {
            # extract decimal number of device
            $currPostBuildData_s =~ /(\d+)/;
            my $cntNumDev_s = $1;

            # set discrete diagnosis trigger config marker for appropriate device
            $disDiagCfg_a[$cntNumDev_s] = 1;

            # prevent multiple defines of discrete diagnosis config defines
            if($disDiagCfg_s == 0)
            {
              # add define for enable discrete diagnosis function
              $devEnumStr_s .= rba_IoExtCj135_Library::AddDefine("_DISCRETE_DIAG","STD_ON",48);
              $disDiagCfg_s = 1;
            }
          }
        }
      }

      # do replacement of </RBA_IOEXTCJ135_PB_NUM_DEVICES/>
      $hFilePBcfg_s =~ s/<\/RBA_IOEXTCJ135_PB_NUM_DEVICES\/>/$devEnumStr_s/g;

      #--------------------------------------------------------------------------------------------------------------
      # again call processing of SPI configuration data
      #--------------------------------------------------------------------------------------------------------------

      my $SpiCfgData_ph = rba_IoExtCj135_Library::ProcessSpiData($ecuc_ph);

      #--------------------------------------------------------------------------------------------------------------
      # add SPI configuration to C-File
      #--------------------------------------------------------------------------------------------------------------
      my %SpiSeq_h = rba_IoExtCj135_Library::BuildSpiSeq($maxNumDev_s, $SpiCfgData_ph);

      foreach my $currSpiSeq_s ( sort keys %SpiSeq_h )
      {
        $cFile_s =~ s/<\/$currSpiSeq_s\/>/\n$SpiSeq_h{$currSpiSeq_s}/g;
      }

      #--------------------------------------------------------------------------------------------------------------
      # add SPI declaration to H-File
      #--------------------------------------------------------------------------------------------------------------
      my %SpiExtDec_h = rba_IoExtCj135_Library::BuildSpiExternalDeclaration($maxNumDev_s, $SpiCfgData_ph);

      foreach my $currExtDec_s ( sort keys %SpiExtDec_h )
      {
        $hFile_s =~ s/<\/$currExtDec_s\/>/\n$SpiExtDec_h{$currExtDec_s}/g;
      }

      #--------------------------------------------------------------------------------------------------------------
      # add Heater configuration to C-File
      #--------------------------------------------------------------------------------------------------------------
      my %Heater_h = rba_IoExtCj135_Library::BuildHeaterValues($maxNumDev_s);

      foreach my $currHeater_s ( sort keys %Heater_h )
      {
        $cFile_s =~ s/<\/$currHeater_s\/>/\n$Heater_h{$currHeater_s}/g;
      }

      #--------------------------------------------------------------------------------------------------------------
      # add Heater declaration to H-File
      #--------------------------------------------------------------------------------------------------------------
      my %HeaterDec_h = rba_IoExtCj135_Library::BuildHeaterExternals($maxNumDev_s);

      foreach my $currHeaterDec_s ( sort keys %HeaterDec_h )
      {
        $hFile_s =~ s/<\/$currHeaterDec_s\/>/\n$HeaterDec_h{$currHeaterDec_s}/g;
      }

      #--------------------------------------------------------------------------------------------------------------
      # add ADC trigger configuration to C-File
      #--------------------------------------------------------------------------------------------------------------
      my %AdcCfg_h = rba_IoExtCj135_Library::BuildAdcTriggerValues($maxNumDev_s,\@adcTriggerCfg_a);

      # check if configuration is present
      if(%AdcCfg_h)
      {
        foreach my $currAdcCfg_s ( sort keys %AdcCfg_h )
        {
          $cFile_s =~ s/<\/$currAdcCfg_s\/>/\n$AdcCfg_h{$currAdcCfg_s}/g;
        }
      }
      else # delete delete Wild Card
      {
        $cFile_s =~ s/<\/RBA_IOEXTCJ135_GTM_ADCSIG\/>//g;
      }

      #--------------------------------------------------------------------------------------------------------------
      # add ADC trigger declaration to H-File
      #--------------------------------------------------------------------------------------------------------------
      # check if configuration is present
      if(%AdcCfg_h)
      {
        my %AdcCfgDec_h = rba_IoExtCj135_Library::BuildAdcCfgExternals($maxNumDev_s);

        foreach my $currAdcCfgDec_s ( sort keys %AdcCfgDec_h )
        {
          $hFile_s =~ s/<\/$currAdcCfgDec_s\/>/\n$AdcCfgDec_h{$currAdcCfgDec_s}/g;
        }
      }
      else # delete delete Wild Card
      {
        $hFile_s =~ s/<\/RBA_IOEXTCJ135_GTM_ADCSIG\/>//g;
      }

      #--------------------------------------------------------------------------------------------------------------
      # add Discrete Power Stage Diagnosis configuration to C-File
      #--------------------------------------------------------------------------------------------------------------
      my %DisDiagCfg_h = rba_IoExtCj135_Library::BuildDisDiagValues($maxNumDev_s,\@disDiagCfg_a);

      # check if configuration is present
      if(%DisDiagCfg_h)
      {
        foreach my $currDiagCfg_s ( sort keys %DisDiagCfg_h )
        {
          $cFile_s =~ s/<\/$currDiagCfg_s\/>/\n$DisDiagCfg_h{$currDiagCfg_s}/g;
        }
      }
      else # delete delete Wild Card
      {
        $cFile_s =~ s/<\/RBA_IOEXTCJ135_DISDIAG_CALLBACK\/>//g;
        $cFile_s =~ s/<\/RBA_IOEXTCJ135_ICU_DISDIAGSIG\/>//g;
        $cFile_s =~ s/<\/RBA_IOEXTCJ135_IOMCUDIO_DISDIAGIN\/>//g;
        $cFile_s =~ s/<\/RBA_IOEXTCJ135_IOMCUDIO_DISDIAGVDIVOUT\/>//g;
      }

      #--------------------------------------------------------------------------------------------------------------
      # add Discrete Power Stage Diagnosis declaration to H-File
      #--------------------------------------------------------------------------------------------------------------
      # check if configuration is present
      if(%DisDiagCfg_h)
      {
        my %DisDiagDec_h = rba_IoExtCj135_Library::BuildDisDiagCfgExternals($maxNumDev_s);

        foreach my $currDiagCfgDec_s ( sort keys %DisDiagDec_h )
        {
          $hFile_s =~ s/<\/$currDiagCfgDec_s\/>/\n$DisDiagDec_h{$currDiagCfgDec_s}/g;
        }
      }
      else # delete delete Wild Card
      {
        $hFile_s =~ s/<\/RBA_IOEXTCJ135_DISDIAG_CALLBACK\/>//g;
        $hFile_s =~ s/<\/RBA_IOEXTCJ135_ICU_DISDIAGSIG\/>//g;
        $hFile_s =~ s/<\/RBA_IOEXTCJ135_IOMCUDIO_DISDIAGIN\/>//g;
        $hFile_s =~ s/<\/RBA_IOEXTCJ135_IOMCUDIO_DISDIAGVDIVOUT\/>//g;
      }
    }
    else    # no device found
    {
      # Set driver not active
      $hFile_s            = $rba_IoExtCj135_HeaderString;
      $hFile_s           .= "#ifndef RBA_IOEXTCJ135_CFG_H\n";
      $hFile_s           .= "#define RBA_IOEXTCJ135_CFG_H\n\n";
      $hFile_s           .= "/* This define switches off all the CJ135 code. */\n".
                                rba_IoExtCj135_Library::AddDefine("_MAX_NUM_DEV",0,48);
      $hFile_s           .= "\n/* RBA_IOEXTCJ135_CFG_H */\n";
      $hFile_s           .= "#endif\n";

      $cFile_s            = "/* This file has been left empty on purpose. */\n";
      $cFilePBcfg_s       = "/* This file has been left empty on purpose. */\n";
      $hFilePBcfg_s       = "/* This file has been left empty on purpose. */\n";
      $cFilepHtrStgDiag_s = "/* This file has been left empty on purpose. */\n";
      $hFilepHtrStgDiag_s = "/* This file has been left empty on purpose. */\n";

      $rba_IoExtCj135_RFile_s .= rba_IoExtCj135_Library::StrForm( "\n"." " x15 ."N O   C J 1 3 5".
                                                                  "       C O N F I G U R E D !!!!\n ".
                                                                  "\n"."Therefore this file is (almost) EMPTY. \n".
                                                                  "\n"."The source code of the device driver".
                                                                  " will be hidden by conditional compiling.\n \n"
                                                                 ,"t"."tb".$rbs_s
                                                                );
    }
  }
  else # no dataset configured
  {
    # Set driver not active
    $hFile_s            = $rba_IoExtCj135_HeaderString;
    $hFile_s           .= "#ifndef RBA_IOEXTCJ135_CFG_H\n";
    $hFile_s           .= "#define RBA_IOEXTCJ135_CFG_H\n\n";
    $hFile_s           .= "/* This define switches off all the CJ135 code. */\n".
                              rba_IoExtCj135_Library::AddDefine("_MAX_NUM_DEV",0,48);
    $hFile_s           .= "\n/* RBA_IOEXTCJ135_CFG_H */\n";
    $hFile_s           .= "#endif\n";

    $cFile_s            = "/* This file has been left empty on purpose. */\n";
    $cFilePBcfg_s       = "/* This file has been left empty on purpose. */\n";
    $hFilePBcfg_s       = "/* This file has been left empty on purpose. */\n";

    $cFilepHtrStgDiag_s = "/* This file has been left empty on purpose. */\n";
    $hFilepHtrStgDiag_s = "/* This file has been left empty on purpose. */\n";
    $rba_IoExtCj135_RFile_s = rba_IoExtCj135_Library::StrForm( "\n"." " x15 ."N O   C J 1 3 5".
                                                               "  C O N F I G U A T I O N   F O U N D !\n \n"
                                                              ,"t"."tb".$rbs_s
                                                             );
    conf_process::GenerateFile($dir_h{dumps}."rba_IoExtCj135_confhash_dump_Report.txt",      $cFile_s);
  }
  #------------------------------------------------------------------------------------------------------------------
  # generate the files
  #------------------------------------------------------------------------------------------------------------------
  conf_process::GenerateFile($dir_h{csources} ."rba_IoExtCj135_Cfg.c",        $cFile_s);
  conf_process::GenerateFile($dir_h{headers}  ."rba_IoExtCj135_Cfg.h",        $hFile_s);
  conf_process::GenerateFile($dir_h{csources} ."rba_IoExtCj135_PBcfg.c",      $cFilePBcfg_s );
  conf_process::GenerateFile($dir_h{headers}  ."rba_IoExtCj135_PBcfg.h",      $hFilePBcfg_s );
  conf_process::GenerateFile($dir_h{csources} ."rba_IoExtCj135_HtrStgDiag.c", $cFilepHtrStgDiag_s );
  conf_process::GenerateFile($dir_h{headers}  ."rba_IoExtCj135_HtrStgDiag.h", $hFilepHtrStgDiag_s );
  conf_process::GenerateFile($dir_h{reports}  ."rba_IoExtCj135_GenerateReport.txt",   $rba_IoExtCj135_RFile_s);

  conf_process::Log("End rba_IoExtCj135_Generate");
}

#######################################################################################################################

#======================================================================================================================
# anonymous function
#======================================================================================================================
{
  return(1);
}
