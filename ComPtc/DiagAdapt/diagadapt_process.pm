#!/tools/perl/5004/bin/perl  -w
#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#      __   __   ___  __
#    /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
#  C O R E
#
####################################################################################################

####################################################################################################
# Script used to generate configuration files for CORE COM-DIAGADAPT module:
# - diagadapt_auto_conf.c
# - diagadapt_auto_conf.h
#
# Author: RBIN/EEC1 - Prasanna Bhat
#
# Version: 1.0
####################################################################################################

package diagadapt_process;
require Exporter;

@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);

use Getopt::Long;
use conf_process;
use strict;
use Data::Dumper;


####################################################################################################
# Global variables
####################################################################################################

my %hashNodeDIAGADAPT = ();                                # Hash containing the complete parsing data

# ADAPTER  template files
# my $diagadapt_template_confh = "diagadapt_template_conf.ht";
# my $diagadapt_template_confc = "diagadapt_template_conf.ct";
# my $diagadapt_template_pavast = "diagadapt_template_pavast.xmlt";


my $hfile;                      # String to be filled with data for diagadapt_auto_conf.h
my $cfile;                      # String to be filled with data for diagadapt_auto_conf.c
my $pavastfile;                 # String to be filled with data for diagadapt_auto_pavast.xml
# my $diagadapt;

my %gen_files = ( "csources" => [ "diagadapt_auto_conf.c" ],
                  "headers"  => [ "diagadapt_auto_conf.h" ],
                  "pavast"   => [ "diagadapt_auto_pavast.xml" ] );
my @hashGenerateFiles;          # Array for filenames and contents to generate

# Variables initialized by method 'Register'
# my $gen_headers_target;
# my $gen_csources_target;
# my $gen_pavast_target;
# my $gen_asmsources_target;
# my $gen_docu_target;
# my $logfiles_target;
# my $gen_report_target;
# my $gen_dumps_target;
# my $self_store_dir;
my $flist_gen_csources;
my $flist_gen_headers;
# my $flist_gen_asmsources;
my $flist_gen_pavast;

my $ReturnValue;                        # Return value of function ConvertStringToDecimal


####################################################################################################
# WhoAmI
####################################################################################################
sub WhoAmI
{
    return "DIAGADAPT";
}


####################################################################################################
# Register
####################################################################################################
sub Register
{
    #   $_[0] is self;
    my $target_path_arr = $_[1];
    my $genfilelists    = $_[3];
    my $flist_arr       = $_[4];

    my @additional_files = ();
    my $file;
   my $self_store_dir;
   my $gen_dumps_target;

   my $gen_report_target;
my $gen_pavast_target;
my $gen_headers_target;
my $gen_csources_target;
    conf_process::Log("# start ". WhoAmI() . " configuration script!\n");

    $self_store_dir  = $_[2];

    $gen_csources_target  = $$target_path_arr[0];
    $gen_headers_target   = $$target_path_arr[1];
#    $gen_asmsources_target = $$target_path_arr[2];
#    $gen_docu_target      = $$target_path_arr[3];
    $gen_pavast_target    = $$target_path_arr[4];
#    $logfiles_target      = $$target_path_arr[5];
    $gen_report_target    = $$target_path_arr[6];
    $gen_dumps_target     = $$target_path_arr[7];

    if ($genfilelists)
    {
        $flist_gen_csources = $$flist_arr[0];
        $flist_gen_headers  = $$flist_arr[1];
#        $flist_gen_asmsources      = $$flist_arr[2];
        $flist_gen_pavast   = $$flist_arr[3];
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
        @additional_files = @{$gen_files{"pavast"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pavast_target$1/;
        }
        push @{$flist_gen_pavast}, @additional_files;
    }

    ########################################################################
    # Push intentions must be specified here
    ########################################################################

    conf_process::PushIntention( WhoAmI(), "DIAGADAPT");

    if (conf_process::IsModuleExistent("OS"))
    {
        conf_process::PushIntention( WhoAmI(), "OS");
    }
}


####################################################################################################
# PreForward method to push DiagAdapt scheduling information to OS
####################################################################################################
sub PreForward
{

    conf_process::Log("# begin pre-forwarder for ". WhoAmI() . "\n");
    $hashNodeDIAGADAPT{DIAGADAPT} = conf_process::Pop(WhoAmI());

    &processPreDefinitions(
    \%hashNodeDIAGADAPT                  # Hash containing all definitions after analyse call
    );
}
####################################################################################################
# Forward method
####################################################################################################
sub Forward
{
my $diagadapt_template_confh = "diagadapt_template_conf.ht";
my $diagadapt_template_confc = "diagadapt_template_conf.ct";
my $diagadapt_template_pavast = "diagadapt_template_pavast.xmlt";

my $diagadapt;
my $self_store_dir  = $_[2];
 my $target_path_arr = $_[1];
  my $gen_report_target;

  $gen_report_target    = $$target_path_arr[6];
my $gen_pavast_target  = $$target_path_arr[4];
my $gen_headers_target   = $$target_path_arr[1];
my $gen_csources_target = $$target_path_arr[0];

    conf_process::Log("# begin generate phase for ". WhoAmI() . "\n");
    ################################################################################################
    # Take ADAPTER relevant data part of all parsed data
    ################################################################################################
    $hashNodeDIAGADAPT{DIAGADAPT} = conf_process::Pop(WhoAmI());
    #Read the model of Dcm to retrive the data
    $hashNodeDIAGADAPT{DCM}=conf_process::Pop("Dcm");
    if (exists $hashNodeDIAGADAPT{DIAGADAPT})
    {
        $diagadapt = "TRUE";

        #If DIAGADAPT is configured in the model
        if (exists $hashNodeDIAGADAPT{DCM})
        {
            if (exists $hashNodeDIAGADAPT{DCM}->{DcmConfigSet}->{DcmGeneral}->{DcmDiagAdaptSupport})
            {
                if($hashNodeDIAGADAPT{DCM}->{DcmConfigSet}->{DcmGeneral}->{DcmDiagAdaptSupport}->{content} eq "false")
                {
                    conf_process::Exit(
                                          "##################################################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# DCM->DcmConfigSet->DcmGeneral->DcmDiagAdaptSupport should be configured to TRUE\n".
                                          "##################################################################################\n"
                                      );
                }
            }
            else
            {
                # Push the result to Dcm - Enable the DiagAdapt support (DcmDiagAdaptSupport) parameter in DcmGeneral
                conf_process::Push
                (
                    'DIAGADAPT',
                    ['Dcm'],
                    {
                        'Dcm__KEY'  => {'content' => 'Dcm'},
                        'DcmConfigSet' =>
                        {
                            'DcmConfigSet__KEY' => {'content' => 'DcmConfigSet'},
                            'DcmGeneral' =>
                            {
                                'DcmGeneral__KEY' => {'content' => 'DcmGeneral'},
                                'DcmDiagAdaptSupport' => {'content' => $diagadapt}
                            },
                        },
                    },
                    '/AUTOSAR_Dcm/EcucModuleDefs'
                );
            }
        }
    }
    else
    {
        $diagadapt = "FALSE";
    }

    &processDefinitions(
        \%hashNodeDIAGADAPT,                  # Hash containing all definitions after analyse call
        \$gen_headers_target,             # Include path for generated files
        \$gen_csources_target,            # path for generated source files
        \$self_store_dir,                 # Path of template files
        \$diagadapt_template_confh,           # Path of template file for diagadapt_auto_conf.h
        \$diagadapt_template_confc,           # Path of template file for diagadapt_auto_conf.c
        \$gen_report_target,               # Path for generated report file
        \$diagadapt_template_pavast,        # Path of template file for diagadapt_auto_pavast.xml
        \$gen_pavast_target                 # Path for generated Pavast File
    );
}


####################################################################################################
# Set globals
####################################################################################################
sub SetGlobals
{
}





####################################################################################################
# pre routine to  push DiagAdapt scheduling information to OS
####################################################################################################
sub processPreDefinitions
{
    my $PtHash          =  $_[0];                  # Hash containing all definitions after analyse call
    my @Diagadapt_OsProcessRequire;


    ################################################################################################
    # Proceed only if service table exists, otherwise exist without generation
    ################################################################################################
    if (exists $$PtHash{DIAGADAPT}->{DIAGADAPT_MEDC17_SRV_CONFIG})
    {

        #####################################################
        # Push OS_PROCESS_REQUIRE
        #####################################################

        push @Diagadapt_OsProcessRequire, { 'content' => 'DiagAdapt_Co_Proc_Ini' };
        push @Diagadapt_OsProcessRequire, { 'content' => 'DiagAdapt_Co_Proc' };

        if (conf_process::IsModuleExistent("OS"))
        {
            conf_process::Log("# OS process request for DIAGADAPT module pushed");
            conf_process::Push( WhoAmI(), ["OS", "OS_PROCESS_REQUIRE"], \@Diagadapt_OsProcessRequire );
        }
    }
}


####################################################################################################
# main routine to calculate the generate the configuration files
####################################################################################################
sub processDefinitions
{
    # Parameters passed:
    my $PtHash          =  $_[0];                  # Hash containing all definitions after analyse call
    my $PtIncDir        =  $_[1];                  # Directory for generated include files
    my $PtSrcDir        =  $_[2];                  # Directory for generated source files
    my $PtSelfDir       =  $_[3];                  # Path for template files
    my $PtConfH         =  $_[4];                  # Path of template file for dflex_auto_conf.h
    my $PtConfC         =  $_[5];                  # Path of template file for dflex_auto_conf.c
    my $PtReportDir     =  $_[6];                  # Directory for generated report file
    my $PtPavast        =  $_[7];                  # Path of template file for diagadapt_auto_pavast.xml
    my $PtPavastDir     =  $_[8];                  # Path for generated Pavast File

    my %hashContent = ();
    my $hashGeneral;                        # Hash containing DIAGADAPT_GENERAL information
    my $hashDcmBufferOffest;                    # Hash containing DIAGADAPT_DCM_BUFFER_OFFSET information
    my $string;
    my $counter;
    my @array;

    my $diagadapt_template_confh = "diagadapt_template_conf.ht";
    my $diagadapt_template_confc = "diagadapt_template_conf.ct";
    my $diagadapt_template_pavast = "diagadapt_template_pavast.xmlt";
    my $OutputDecimal;               # Output decimal value


    ## Reference function for generating ADAPTER service interpreter.
    my $RefFunction;
    my $RefIniFunction;
    my @header;
    my @data;
    my %DiagAdaptSIDHash = ();
    my %DiagAdaptServicesHash = ();

    $hashNodeDIAGADAPT{DCM}=conf_process::Pop("Dcm");
    if (exists $hashNodeDIAGADAPT{DCM})
    {
        ################################################################################################
        # Proceed only if service table exists, otherwise exist without generation
        ################################################################################################
        if (exists $$PtHash{DIAGADAPT}->{DIAGADAPT_MEDC17_SRV_CONFIG})
        {
            ## To detect if protocol is configured twice.
            my %hashProtocol = ();
            @header = ("Elements");
            @data = ();
            $RefFunction = "void DIAGADAPT_FUNCTION(Dcm_MsgContextType* pMsgContext)\n";
            $RefFunction = $RefFunction . "{\n";
            $RefFunction = $RefFunction . "    /* Store the index */\n";
            $RefFunction = $RefFunction . "    DiagAdapt_State_s.index_u8 = DIAGADAPT_SERVICE_INDEX;\n";
            $RefFunction = $RefFunction . "    /* Call ADAPTER function DiagAdapt_ProcessService() to process the service request */\n";
            $RefFunction = $RefFunction . "    DiagAdapt_ProcessService(pMsgContext);\n";
            $RefFunction = $RefFunction . "}\n\n\n";

            $RefIniFunction = "void DIAGADAPT_FUNCTION_INI(void)\n";
            $RefIniFunction = $RefIniFunction. "{\n";
            $RefIniFunction = $RefIniFunction. "    /* Call corresponding service ini */\n";
            $RefIniFunction = $RefIniFunction. "DIAGADAPT_SERVICE_INI\n";
            $RefIniFunction = $RefIniFunction. "}\n\n\n";

            ################################################################################################
            # Read DIAGADAPT_INCLUDES
            ################################################################################################
            my $IncludeString = "";
            if (exists $$PtHash{DIAGADAPT}->{DIAGADAPT_INCLUDES})
            {

                foreach my $include (@{$$PtHash{DIAGADAPT}->{DIAGADAPT_INCLUDES}->{DIAGADAPT_INCLUDE}} )
                {
                    $string = $$include{content};

                    #remove leading and trailing spaces
                    $string =~ s/^\s+|\s+$//g;

                    if(length($string) > 0)
                    {
						$IncludeString = $IncludeString . "#include	\"$string\"" . "\n";
                    }
                }

            }

            ################################################################################################
            # Read DIAGADAPT_GENERAL
            ################################################################################################
            my $EcuPhysicalAddress;
            if(exists $$PtHash{DIAGADAPT}->{DIAGADAPT_GENERAL})
            {
                $hashGeneral = $$PtHash{DIAGADAPT}->{DIAGADAPT_GENERAL};
            }
            else
            {
                conf_process::Exit(
                                      "##########################################################\n" .
                                      "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                      "# DIAGADAPT_GENERAL is not configured\n".
                                      "##########################################################\n"
                                  );
                conf_process::Exit("");
            }
            #### Process ECU physical address
            $EcuPhysicalAddress = $hashGeneral->{DIAGADAPT_ECU_PHYS_ADDR}->{content};
            #Chop off the white space.
            $EcuPhysicalAddress =~ s/\s+//g;
            ## Validate the input value
            $ReturnValue = ConvertStringToDecimal($EcuPhysicalAddress);
            if ($ReturnValue == 0)
            {
                ## Invalid hex or decimal value
                conf_process::Exit(
                                      "##########################################################\n" .
                                      "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                      "# DIAGADAPT_ECU_PHYS_ADDR is neither a hex nor a decimal.\n" .
                                      "##########################################################\n"
                                  );
            }
            if ($OutputDecimal > 255)
            {
                conf_process::Exit(
                                      "##########################################################\n" .
                                      "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                      "# DIAGADAPT_ECU_PHYS_ADDR is greater than 255.\n" .
                                      "##########################################################\n"
                                  );
            }

            ################################################################################################
            # Read DIAGADAPT_DCM_BUFFER_OFFSET
            ################################################################################################
            my $DcmBufferOffestExists;
            my $RxBufferOffset;
            my $TxBufferOffset;
            my $OptimalRequestlength;
            my $OptimalRequestlengthExists;
            my $DecimalRxBufferOffset;
            my $DecimalTxBufferOffset;

            $DcmBufferOffestExists = "FALSE";
            $OptimalRequestlength = 0;

            if(exists $$PtHash{DIAGADAPT}->{DIAGADAPT_DCM_BUFFER_OFFSET})
            {
                $hashDcmBufferOffest = $$PtHash{DIAGADAPT}->{DIAGADAPT_DCM_BUFFER_OFFSET};

                ## Read DIAGADAPT_RXBUFFER_OFFSET
                $RxBufferOffset = $hashDcmBufferOffest->{DIAGADAPT_RXBUFFER_OFFSET}->{content};
                #Chop off the white space.
                $RxBufferOffset =~ s/\s+//g;
                ## Validate the input value
                $ReturnValue = ConvertStringToDecimal($RxBufferOffset);
                $DecimalRxBufferOffset = $OutputDecimal;
                if ($ReturnValue == 0)
                {
                    ## Invalid hex or decimal value
                    conf_process::Exit(
                                          "##########################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# DIAGADAPT_RXBUFFER_OFFSET is neither a hex nor a decimal.\n" .
                                          "##########################################################\n"
                                      );
                }

                ## Read DIAGADAPT_TXBUFFER_OFFSET
                $TxBufferOffset = $hashDcmBufferOffest->{DIAGADAPT_TXBUFFER_OFFSET}->{content};
                #Chop off the white space.
                $TxBufferOffset =~ s/\s+//g;
                ## Validate the input value
                $ReturnValue = ConvertStringToDecimal($TxBufferOffset);
                $DecimalTxBufferOffset = $OutputDecimal;
                if ($ReturnValue == 0)
                {
                    ## Invalid hex or decimal value
                    conf_process::Exit(
                                          "##########################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# DIAGADAPT_TXBUFFER_OFFSET is neither a hex nor a decimal.\n" .
                                          "##########################################################\n"
                                      );
                }

                ## Either Rx or Tx offset exists.
                if (($DecimalTxBufferOffset != 0) || ($DecimalRxBufferOffset != 0))
                {
                    $DcmBufferOffestExists = "TRUE";
                }

                #### Process DIAGADAPT_OPTIMAL_REQUEST_LEN
                if (exists $hashDcmBufferOffest->{DIAGADAPT_OPTIMAL_REQUEST_LEN})
                {
                    $OptimalRequestlengthExists = "TRUE";
                    $OptimalRequestlength = $hashDcmBufferOffest->{DIAGADAPT_OPTIMAL_REQUEST_LEN}->{content};
                    #Chop off the white space.
                    $OptimalRequestlength =~ s/\s+//g;
                    ## Validate the input value
                    $ReturnValue = ConvertStringToDecimal($OptimalRequestlength);
                    if ($ReturnValue == 0)
                    {
                        ## Invalid hex or decimal value
                        conf_process::Exit(
                                              "##########################################################\n" .
                                              "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                              "# DIAGADAPT_OPTIMAL_REQUEST_LEN is neither a hex nor a \n".
                                              "# decimal.\n" .
                                              "##########################################################\n"
                                          );
                    }
                }
                else
                {
                    $OptimalRequestlengthExists = "FALSE";
                }


            }



            ################################################################################################
            # Process Session configuration in Dcm
            ################################################################################################
            my $SessionArray;
            my $NumberOfSessions;
            $NumberOfSessions = 0;
            #variables to store the session table
            my @data_session = ();
            my $session_idx;
            my @diagAdapt_session=();
            my $Adaptermode;
            my $string2;
            my $var1;
            my $Hexvalue;

            if (exists $hashNodeDIAGADAPT{DCM}->{DcmConfigSet}->{DcmDsp}->{DcmDspSession})
            {
                foreach my $session (@{$hashNodeDIAGADAPT{DCM}->{DcmConfigSet}->{DcmDsp}->{DcmDspSession}->{DcmDspSessionRow}} )
                {

                    $string = $$session{DcmDspSessionLevel}->{content};
                    #remove leading and trailing spaces
                    $string =~ s/^\s+|\s+$//g;

                    if(length($string) > 0)
                    {

                        if ($string > 127)
                        {
                            $string = ConvertDecimal2Hexadecimal($string);
                            ## Decimal Values are not supported for session IDs
                            conf_process::Exit(
                                                  "##########################################################\n" .
                                                  "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                  "# $string configured under Dcm->Dcm_ConfigSet->Dsp->DcmDspSession is \n".
                                                  "# outside the allowed range.\n" .
                                                  "##########################################################\n"
                                              );

                        }
                        ## Valid session ID configured
                        else
                        {
                            #Convert the decimal to hexadecimal value
                            push @data_session,ConvertDecimal2Hexadecimal($string);
                        }
                    }
                }
                # Sort the session array
                @data_session = sort {$a cmp $b} @data_session;

            }
            else
            {
                # Session does not exist
                conf_process::Exit(
                                      "##########################################################################################################\n" .
                                      "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                      "# Values for Diagnostic Sessions are not configured under Dcm->Dcm_ConfigSet->Dsp->DcmDspSession \n" .
                                      "##########################################################################################################\n"
                                  );
            }

            ################################################################################################
            # Process Session configuration in DaigAdapt
            ################################################################################################

            if(exists $$PtHash{DIAGADAPT}->{DIAGADAPT_SESSION_CONFIG})
            {
                if (exists $$PtHash{DIAGADAPT}->{DIAGADAPT_SESSION_CONFIG}->{DIAGADAPT_SESSION})
                {

                    foreach my $session (@{$$PtHash{DIAGADAPT}->{DIAGADAPT_SESSION_CONFIG}->{DIAGADAPT_SESSION}})
                    {
                         $string=$session->{DIAGADAPT_SESSION_IDS}->{content};
                         #remove leading and trailing spaces
                         $string =~ s/^\s+|\s+$//g;

                        if(length($string) > 0)
                        {
                            $ReturnValue = ConvertStringToDecimal($string);
                            $Hexvalue=hex($string);
                            $Hexvalue=ConvertDecimal2Hexadecimal($Hexvalue);

                            if ($ReturnValue == 0)
                            {
                                ## Invalid hex or decimal value
                                conf_process::Exit(
                                                      "##########################################################\n" .
                                                     "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                     "# $string configured under DIAGADAPT_SESSION_IDS is neither \n".
                                                     "# a hex nor a decimal.\n" .
                                                     "##########################################################\n"
                                                   );
                            }
                            elsif ($ReturnValue == 2)
                            {

                                ## Decimal Values are not supported for session IDs
                                conf_process::Exit(
                                                    "##########################################################\n" .
                                                    "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                    "# $string configured under DIAGADAPT_SESSION_IDS is decimal.\n".
                                                    "# Only hex values are supported for sesison ID.\n" .
                                                    "##########################################################\n"
                                                   );
                            }
                            elsif ($OutputDecimal > 127)
                            {

                                                ## Decimal Values are not supported for session IDs
                                conf_process::Exit(

                                                    "##########################################################\n" .
                                                    "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                    "# $string configured under DIAGADAPT_SESSION_IDS is outside\n".
                                                    "# the allowed range.\n" .
                                                    "##########################################################\n"
                                                  );

                           }
                           elsif(grep /^$Hexvalue$/, @data_session)
                           {
                                  #diagAdapt_session contain only vaild sessionID's which are not Duplicated.
                                if(!(grep /^$Hexvalue$/,@diagAdapt_session ))
                                {

                                    push @diagAdapt_session,$Hexvalue;

                                }
                                else
                                {
                                    conf_process::Exit(
                                                          "##########################################################\n" .
                                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                          "# $string configured under DIAGADAPT_SESSION_IDS more than once \n" .
                                                          "##########################################################\n"
                                                        );
                                }


                           }
                           else
                           {
                                conf_process::Exit(
                                                      "##########################################################\n" .
                                                      "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                      "# $string configured under DIAGADAPT_SESSION_IDS is not configured\n".
                                                      "# under Dcm->Dcm_ConfigSet->Dsp->DcmDspSession\n" .
                                                      "##########################################################\n"
                                                  );

                           }

                        }
                        else
                        {
                                conf_process::Exit(
                                                  "##########################################################\n" .
                                                  "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                  "# DIAGADAPT_SESSION_IDS is not configured\n".
                                                  "# under DIAGADAPT_SESSION_IDS\n" .
                                                  "##########################################################\n"
                                              );
                        }

                    }

                    ################################################################################################
                    # Validation Error when Default Session is not configured in DiagAdapt (or) invalid Session.
                    ################################################################################################
                    my $value1=ConvertDecimal2Hexadecimal(1);
                    if(grep /^$value1$/,@diagAdapt_session)
                    {
                         #do nothing
                    }
                    else
                    {
                        conf_process::Exit(
                                                      "##########################################################\n" .
                                                      "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                      "# $value1 Default Session(0x01) is mandatory may not be configured\n".
                                                      "# configure DIAGADAPT->DIAGADAPT_SESSION_CONFIG->DIAGADAPT_SESSION\n" .
                                                      "##########################################################\n"
                                      );
                    }

                    ################################################################################################
                    # Validation Error when invalid Session is  configured.
                    ################################################################################################
                    my $value2=ConvertDecimal2Hexadecimal(0);
                    if(grep /^$value2$/,@diagAdapt_session)
                    {
                        conf_process::Exit(
                                                      "##########################################################\n" .
                                                      "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                      "# $value2 is invalid Session configured under\n".
                                                      "# DIAGADAPT->DIAGADAPT_SESSION_CONFIG->DIAGADAPT_SESSION\n" .
                                                      "##########################################################\n"
                                      );
                    }
                    #sort the SessionID's configured in Diagadapt
                    @diagAdapt_session =sort {$a cmp $b} @diagAdapt_session;
                    $NumberOfSessions = @diagAdapt_session;
                    $session_idx = 0;
                    foreach (@diagAdapt_session)
                    {
                        if($session_idx < $NumberOfSessions)
                        {
                            push @data,[$diagAdapt_session[$session_idx]];
                            $session_idx++;
                        }
                    }

                    #Generate the session array.
                    $SessionArray = conf_process::GetCStructInit("static const uint8 DiagAdapt_SessionArray_acu8[]", "", \@header,\@data);
                    @data = ();

                    ################################################################################################
                    # Validation Error if sessions configured are more than 32.
                    ################################################################################################
                    if($NumberOfSessions > 32)
                    {
                            conf_process::Exit(
                                                      "##########################################################\n" .
                                                      "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                      "# only 32 sessions are allowes to configure under\n".
                                                      "# DIAGADAPT->DIAGADAPT_SESSION_CONFIG->DIAGADAPT_SESSION\n" .
                                                      "##########################################################\n"
                                              );

                    }

                    ################################################################################################
                    # Process SessionName configuration in DiagAdapt
                    ################################################################################################
                    my $var;
                    my $string2;
                    my @SessionNamesDoubles;
                    my @SessionNames;
                    foreach my $temp(@{$$PtHash{DIAGADAPT}->{DIAGADAPT_SESSION_CONFIG}->{DIAGADAPT_SESSION} })
                    {
                        $string = $temp->{DIAGADAPT_SESSION_NAME}->{content};
                        $string =~ s/^\s+|\s+$//g;
                        #@SessionNamesDoubles contains all the session names configured.
                        push  @SessionNamesDoubles,$string;

                    }
                    foreach(@diagAdapt_session)
                    {
                        $var=$_;
                        my $temp;

                        foreach $temp(@{$$PtHash{DIAGADAPT}->{DIAGADAPT_SESSION_CONFIG}->{DIAGADAPT_SESSION}})
                        {

                            $string2 =$temp->{DIAGADAPT_SESSION_NAME}->{content};
                            $string2 =~ s/^\s+|\s+$//g;
                            ################################################################################################
                            # Validation Error if DIAGADAPT_SESSION_NAME is not in upper Case.
                            ################################################################################################
                            if ($string2 !~ /^[A-Z_]*$/)
                            {
                                conf_process::Exit(
                                                     "##########################################################\n".
                                                     "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                     "# The DIAGADAPT_SESSION_NAME has to be string in Upper Case only.\n" .
                                                     "##########################################################\n"
                                                   );
                            }
                            $string =$temp->{DIAGADAPT_SESSION_IDS}->{content};
                            $string =~ s/^\s+|\s+$//g;

                            if(length($string2) > 0)
                            {

                                $string=hex($string);
                                $string=ConvertDecimal2Hexadecimal($string);


                                if($var eq $string)
                                {
                                    foreach(@SessionNamesDoubles)
                                    {
                                        if($_ eq $string2)
                                        {
                                            #push the configured session names to SessionNames array only if duplicates are not present.
                                            if(!(grep /^$string2$/,@SessionNames))
                                            {
                                                    push @SessionNames,$string2;
                                            }
                                            else
                                            {
                                                conf_process::Exit(
                                                        "##########################################################\n" .
                                                        "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                        "# The DIAGADAPT_SESSION_NAME under DIAGADAPT_SESSION_ID of $string configured  more than once \n" .
                                                        "##########################################################\n"
                                                  );
                                            }
                                        }

                                    }
                                }

                            }
                            else
                            {
                                conf_process::Exit(
                                                      "##########################################################\n" .
                                                      "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                      "# Session name has to be configured under  \n".
                                                      "# DIAGADAPT_SESSION_NAME.\n" .
                                                      "##########################################################\n"
                                                  );
                            }




                        }

                    }
                    foreach my $DGM_Mode(@SessionNames)
                    {
                        #Export the session names as DGM modes to diagadapt_auto_conf.h
                        $Adaptermode=$Adaptermode."\\\nDGM($DGM_Mode)";

                    }

                }
                else
                {
                    conf_process::Exit(
                                              "##########################################################\n" .
                                              "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                              "# Atleast one DIAGADAPT_SESSION has to be configured \n" .
                                              "##########################################################\n"
                                       );
                }
            }
            else
            {
                    conf_process::Exit(
                                              "##########################################################\n" .
                                              "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                              "# DIAGADAPT_SESSION_CONFIG has to be configured \n" .
                                              "##########################################################\n"
                                       );
            }
            ################################################################################################
            # Process Security Levels from DCM
            ################################################################################################
            my $SecurityArray;
            my $NumberOfSecurity;
            $NumberOfSecurity = 0;

            #variables to store the secuirty table
            my @data_security = ();
            my $security_idx;

            #Push the default security level
            push @data_security,0;

            if (exists $hashNodeDIAGADAPT{DCM}->{DcmConfigSet}->{DcmDsp}->{DcmDspSecurity})
            {
                foreach my $security (@{$hashNodeDIAGADAPT{DCM}->{DcmConfigSet}->{DcmDsp}->{DcmDspSecurity}->{DcmDspSecurityRow}} )
                {
                    $string = $$security{DcmDspSecurityLevel}->{content};

                    #remove leading and trailing spaces
                    $string =~ s/^\s+|\s+$//g;

                    if(length($string) > 0)
                    {
                        if ($string > 63)
                        {
                            $string = ConvertDecimal2Hexadecimal($string);
                            conf_process::Exit(
                                                  "##########################################################\n" .
                                                  "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                                  "# $string configured under Dcm->DcmConfigSet->DcmDsp->DcmDspSecurity \n".
                                                  "# is outside the allowed range.\n" .
                                                  "##########################################################\n"
                                              );
                        }
                        else
                        {
                            push @data_security,$string;
                        }
                    }
                }
            }
            # Sort the security array
            @data_security = sort {$a cmp $b} @data_security;
            $NumberOfSecurity = @data_security;
            $security_idx = 0;
            foreach (@data_security)
            {
                 if($security_idx < $NumberOfSecurity)
                 {
                     push @data,[ConvertDecimal2Hexadecimal($data_security[$security_idx])];
                     $security_idx++;
                 }
            }
            $SecurityArray = conf_process::GetCStructInit("static const uint8 DiagAdapt_SecurityArray_acu8[]", "", \@header,\@data);
            $NumberOfSecurity = @data;
            @data = ();
            @data_security = ();

            ################################################################################################
            # Process DIAGADAPT_DCM_PROTOCOL_CONFIG
            ################################################################################################
            my @ProtocolArray;
            my $NumberOfProtocols;
            my $protocol;
            ## String to contain the Protocol Configuration Structure
            my $ProtocolStructure;
            ## The below variable will be set to TRUE, if atleast one protocol has the same Rx & Tx buffer configured in DCM.
            my $RxTxSameBuffer = "FALSE";

            @ProtocolArray = @{$$PtHash{DIAGADAPT}->{DIAGADAPT_DCM_PROTOCOL_CONFIG}->{DIAGADAPT_DCM_PROTOCOL}};
            foreach $protocol (@ProtocolArray)
            {
                my $ProtocolName;
                my $DcmRxTxBuffer;
                my $ProtocolFoundinDcmTable = "FALSE";
                $ProtocolName = $protocol->{DIAGADAPT_PROTOCOL_NAME}->{content};
                #Chop off the white space.
                $ProtocolName =~ s/\s+//g;
                ## Check if the protocol is duplicate
                if (exists $hashProtocol{$ProtocolName})
                {
                    conf_process::Exit(
                                          "##########################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# Protocol $ProtocolName is configured twice.\n".
                                          "##########################################################\n"
                                      );
                }
                else
                {
                    foreach my $dcmprotocol (@{$hashNodeDIAGADAPT{DCM}->{DcmConfigSet}->{DcmDsl}->{DcmDslProtocol}->{DcmDslProtocolRow}} )
                    {
                        my $dcmprotcolname;
                        $dcmprotcolname = $$dcmprotocol{DcmDslProtocolID}->{content};
                        $dcmprotcolname =~ s/\s+//g;
                        if($dcmprotcolname eq $ProtocolName)
                        {
                            $ProtocolFoundinDcmTable = "TRUE";
                        }
                    }

                    if ($ProtocolFoundinDcmTable eq "FALSE")
                    {
                        conf_process::Exit(
                                              "##########################################################\n" .
                                              "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                              "# Protocol $ProtocolName configured in DiagAdapt is not configured under Dcm->DcmConfigSet->DcmDsl->DcmDslProtocol.\n".
                                              "##########################################################\n"
                                          );
                    }
                    else
                    {
                        ## Add the protocol in the hash, if it does not exist already.
                        $hashProtocol{$ProtocolName} = 1;
                    }
                }
                $DcmRxTxBuffer = $protocol->{DIAGADAPT_RXTX_BUFFER}->{content};
                #Chop off the white space.
                $DcmRxTxBuffer =~ s/\s+//g;
                if (($DcmRxTxBuffer ne "TRUE") && ($DcmRxTxBuffer ne "FALSE"))
                {
                    conf_process::Exit(
                                          "##########################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# $DcmRxTxBuffer configured under DIAGADAPT_RXTX_BUFFER \n".
                                          "# is other than TRUE or FALSE.\n".
                                          "##########################################################\n"
                                      );
                }
                #if(exists $hashNodeDIAGADAPT{DCM}->{DcmConfigSet}->{DcmGeneral}->{DcmSingleBufferConceptDisabled})
                #{
                #   my $dcmrxtxbuffer =$hashNodeDIAGADAPT{DCM}->{DcmConfigSet}->{DcmGeneral}->{DcmSingleBufferConceptDisabled}->{content};
                #   $dcmrxtxbuffer =~ s/\s+//g;
                #   if($dcmrxtxbuffer eq "true")
                #   {
                #       $DcmRxTxBuffer = "TRUE";
                #   }
                #   else
                #   {
                #       $DcmRxTxBuffer = "FALSE";
                #   }
                #}
                #else
                #{
                #   $DcmRxTxBuffer = "TRUE";
                #}

                if ($DcmRxTxBuffer eq "TRUE")
                {
                    $RxTxSameBuffer = "TRUE";
                }
                push @data,["{$ProtocolName, $DcmRxTxBuffer}"];

            }
            $ProtocolStructure = conf_process::GetCStructInit("static DiagAdapt_ProtocolBuffer_Config_t  DiagAdapt_ProtocolBufferConfig_cs[]", "", \@header,\@data );

            $NumberOfProtocols = @data;
            @data = ();

            ################################################################################################
            # Process Service Table
            ################################################################################################
            my @ServiceArray;
            my $Service;
            my $Medc17Service;
            my $Medc17Service1;
            my $PavastAccessedService = "";
            my $PavastExportedService = "";
            my $PavastSWService = "";
            my $PavastImportedService = "";
            my @AdapterService;
            my $ServiceTable;
            my $SID;
            my $DcmServiceName;
            my $AutosarServiceIni;
            my $MEDC17ServiceIni;
            my $Medc17ConfigPointer;
            my $tmpstring;
            my @TempData;


            my @Medc17ServicesNoDoubles;
            my @Medc17ServiceInisNoDoubles;


            $Medc17ConfigPointer = "NULL_PTR";
            $AutosarServiceIni = "NULL_PTR";
            @AdapterService = ();
            @TempData = ();
            @Medc17ServicesNoDoubles = ();
            @Medc17ServiceInisNoDoubles = ();

            ################################################################################################
            # Process DIAGADAPT_MEDC17_SRV_CONFIG if Application Mode is MEDC17
            ################################################################################################
            @ServiceArray = @{$$PtHash{DIAGADAPT}->{DIAGADAPT_MEDC17_SRV_CONFIG}->{DIAGADAPT_MEDC17_SERVICE}};

            $counter = 0;
            ## Process individual service
            foreach $Service (@ServiceArray)
            {
                $counter++;
                $Medc17Service = $Service->{DIAGADAPT_MEDC17_SERVICE_NAME}->{content};
                #Chop off the white space.
                $Medc17Service =~ s/\s+//g;
                $tmpstring = $Medc17Service;
                $tmpstring =~ tr/a-z/A-Z/;
                ## In MEDC17 application mode , MED17 service can not be NULL_PTR.
                if (($tmpstring eq "NULL_PTR") || ($tmpstring eq "NULL"))
                {
                    conf_process::Exit(
                                          "##########################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# In the configuration of service $counter under DIAGADAPT_MEDC17_SRV_CONFIG: \n".
                                          "# In MEDC17 application mode,DIAGADAPT_MEDC17_SERVICE_NAME can not be NULL_PTR or NULL or empty\n".
                                          "##########################################################\n"
                                      );
                }

                ## Read MEDC17 configuration pointer.
                if (exists $Service->{DIAGADAPT_MEDC17_CONFIG_STRUCT})
                {
                    $Medc17ConfigPointer = $Service->{DIAGADAPT_MEDC17_CONFIG_STRUCT}->{content};
                    #Chop off the white space.
                    $Medc17ConfigPointer =~ s/\s+//g;
                    $tmpstring = $Medc17ConfigPointer;
                    ## Translate to uppercase.This will detect upper/lower case combinations of NULL_PTR.
                    $tmpstring =~ tr/a-z/A-Z/;
                    ## If the structure is not NULL_PTR , then do the relevant typecasting.
                    if( ($tmpstring ne "NULL_PTR") && ($tmpstring ne "NULL"))
                    {
                        $Medc17ConfigPointer = "(const void*)&".$Medc17ConfigPointer;
                    }
                    else
                    {
                        ## Always push NULL_PTR string in all uppecase letters.
                        $Medc17ConfigPointer = "NULL_PTR";
                    }
                }
                else
                {
                    $Medc17ConfigPointer = "NULL_PTR";
                }

                ## Read SID.
                $SID = $Service->{DIAGADAPT_SERVICE_ID}->{content};
                #Chop off the white space.
                $SID =~ s/\s+//g;
                ## Validate the input value
                $ReturnValue = ConvertStringToDecimal($SID);
                if ($ReturnValue == 0)
                {
                    ## Invalid hex or decimal value
                    conf_process::Exit(
                                          "##########################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# In the configuration of service $counter under DIAGADAPT_MEDC17_SRV_CONFIG: \n".
                                          "# DIAGADAPT_SERVICE_ID is neither a hex nor a decimal.\n" .
                                          "##########################################################\n"
                                      );
                }
                if ($ReturnValue == 2)
                {
                    conf_process::Exit(
                                          "##########################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# In the configuration of service $counter under DIAGADAPT_MEDC17_SRV_CONFIG: \n".
                                          "# DIAGADAPT_SERVICE_ID can not be a decimal value.\n" .
                                          "##########################################################\n"
                                      );
                }
                # check if the SID (hex) is part of the forbidden list of services in Diagadapt:
                # these services are:
                #   ResponseOnEvent (0x86), ReadDataByPeriodicIdentifier (0x2A), DiagnosticSessionControl (0x10),
                #   SecurityAccess (0x27), AccessTimingParameter (0x83), LinkControl (0x87)

                if (
                        (uc($SID) eq "0X86")
                    ||  (uc($SID) eq "0X2A")
                    ||  (uc($SID) eq "0X10")
                    ||  (uc($SID) eq "0X27")
                    ||  (uc($SID) eq "0X83")
                    ||  (uc($SID) eq "0X87")
                )
                {
                    conf_process::Exit(
                                          "##########################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# In the configuration of services under DIAGADAPT_MEDC17_SRV_CONFIG: \n".
                                          "# ".$SID.", SIDs 0x86, 0x2A, 0x10, 0x27, 0x83 and 0x87 are not allowed.\n" .
                                          "##########################################################\n"
                                      );
                }
                if (exists $DiagAdaptSIDHash{$SID})
                {
                    conf_process::Exit(
                                          "##########################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# In the configuration of service $counter under DIAGADAPT_MEDC17_SRV_CONFIG: \n".
                                          "# SID  $SID is already configured .\n" .
                                          "##########################################################\n"
                                      );
                }
                $Medc17Service1 = "&" . $Medc17Service;
                push @data,["{$Medc17Service1, $Medc17ConfigPointer, $SID}"];


                if (! (grep /^$Medc17Service$/, @Medc17ServicesNoDoubles ))
                {
                    push(@Medc17ServicesNoDoubles,$Medc17Service);
                    #Accessed Medc17Service interpreters are exported to Pavastfile.
                    $PavastAccessedService = $PavastAccessedService."\t<SW-ACCESSED-SERVICE>\n\t\t<SW-SERVICE-REF>$Medc17Service</SW-SERVICE-REF>\n\t</SW-ACCESSED-SERVICE>\n";
                   #Imported Medc17Service interpreters are exported to Pavastfile.
                    $PavastImportedService = $PavastImportedService."\t<SW-SERVICE-REF>$Medc17Service</SW-SERVICE-REF>\n\t\t\t\t";

                }

                ## Read DIAGADAPT_DCM_SERVICE_NAME
                $DcmServiceName = $Service->{DIAGADAPT_DCM_SERVICE_NAME}->{content};
                #Chop off the white space.
                $DcmServiceName =~ s/\s+//g;
                ## Dcm service name should begin with DiagAdapt_
                if ($DcmServiceName !~ /^DiagAdapt_/)
                {
                    conf_process::Exit(
                                          "##########################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# In the configuration of service $counter under DIAGADAPT_MEDC17_SRV_CONFIG: \n".
                                          "# DIAGADAPT_DCM_SERVICE_NAME should begin with DiagAdapt_.\n" .
                                          "##########################################################\n"
                                      );
                }
                if (exists  $DiagAdaptServicesHash{$DcmServiceName})
                {
                    conf_process::Exit(
                                          "##########################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# In the configuration of service $counter under DIAGADAPT_MEDC17_SRV_CONFIG: \n".
                                          "# $DcmServiceName is already configured.\n" .
                                          "##########################################################\n"
                                      );
                }

                ## Read DIAGADAPT_MEDC17_SERVICE_INI
                if (exists $Service->{DIAGADAPT_MEDC17_SERVICE_INI})
                {
                    $MEDC17ServiceIni = $Service->{DIAGADAPT_MEDC17_SERVICE_INI}->{content};
                    #Chop off the white space.
                    $MEDC17ServiceIni =~ s/\s+//g;
                    $tmpstring = $MEDC17ServiceIni;
                    $tmpstring =~ tr/a-z/A-Z/;
                    ## Accept NULL_PTR configured as any upper/lower case combination.
                    if (($tmpstring eq "NULL_PTR")  || ($tmpstring eq "NULL"))
                    {
                        ## Push NULL_PTR only in uppercase.
                        $MEDC17ServiceIni = "NULL_PTR";
                    }
                    else
                    {
                        if (! (grep /^$MEDC17ServiceIni$/, @Medc17ServiceInisNoDoubles ))
                        {
                            push(@Medc17ServiceInisNoDoubles,$MEDC17ServiceIni);
                            #Accessed Medc17Service interpreters are exported to Pavastfile.
                            $PavastAccessedService = $PavastAccessedService."<SW-ACCESSED-SERVICE><SW-SERVICE-REF>$MEDC17ServiceIni</SW-SERVICE-REF></SW-ACCESSED-SERVICE>\n";
                            #Imported Medc17Service interpreters are exported to Pavastfile.
                            $PavastImportedService = $PavastImportedService."\t<SW-SERVICE-REF>$MEDC17ServiceIni</SW-SERVICE-REF>\n\t\t\t\t";


                        }
                    }

                }
                else
                {
                    $MEDC17ServiceIni = "NULL_PTR";
                }
                push (@AdapterService, "$DcmServiceName;$MEDC17ServiceIni");

                #ADAPTER service interpreters  are exported to Pavastfile for SWService section.
                $PavastSWService = $PavastSWService."<SW-SERVICE>\n\t<SHORT-NAME>$DcmServiceName</SHORT-NAME>\n\t<CATEGORY>STANDARD</CATEGORY>\n\t<SW-SERVICE-RETURN>\n\t\t<SW-DATA-DEF-PROPS>\n\t\t\t<SW-BASE-TYPE-REF>void</SW-BASE-TYPE-REF>\n\t\t</SW-DATA-DEF-PROPS>\n\t</SW-SERVICE-RETURN>\n\t\t<SW-SERVICE-ARGS>\n\t\t\t<SW-SERVICE-ARG>\n\t\t\t\t<SW-DATA-DEF-PROPS>\n\t\t\t\t\t<SW-BASE-TYPE-REF>Dcm_MsgContextType</SW-BASE-TYPE-REF>\n\t\t\t\t</SW-DATA-DEF-PROPS>\n\t\t\t</SW-SERVICE-ARG>\n\t\t</SW-SERVICE-ARGS>\n\t\t<SW-SERVICE-ACCESSED-ELEMENT-SETS>\n\t\t\t<SW-SERVICE-ACCESSED-ELEMENT-SET>\n\t\t\t\t<SW-ACCESSED-SERVICES>\n\t\t\t\t\t<SW-ACCESSED-SERVICE>\n\t\t\t\t\t\t<SW-SERVICE-REF>$Medc17Service</SW-SERVICE-REF>\n\t\t\t\t\t</SW-ACCESSED-SERVICE>\n\t\t\t\t</SW-ACCESSED-SERVICES>\n\t\t\t</SW-SERVICE-ACCESSED-ELEMENT-SET>\n\t\t</SW-SERVICE-ACCESSED-ELEMENT-SETS>\n</SW-SERVICE>\n";

                if(($MEDC17ServiceIni eq "NULL_PTR")||($MEDC17ServiceIni eq "NULL"))
                {


                }
                else
                {
                    #  ADAPTER service interpreter ini's  are exported to Pavastfile for SWService section.
                    $tmpstring=$DcmServiceName."_Ini";
                    $PavastSWService = $PavastSWService."<SW-SERVICE>\n\t<SHORT-NAME>$tmpstring</SHORT-NAME>\n\t<CATEGORY>STANDARD</CATEGORY>\n\t<SW-SERVICE-RETURN>\n\t\t<SW-DATA-DEF-PROPS>\n\t\t\t<SW-BASE-TYPE-REF>void</SW-BASE-TYPE-REF>\n\t\t</SW-DATA-DEF-PROPS>\n\t</SW-SERVICE-RETURN>\n\t\t<SW-SERVICE-ARGS>\n\t\t\t<SW-SERVICE-ARG>\n\t\t\t\t<SW-DATA-DEF-PROPS>\n\t\t\t\t\t<SW-BASE-TYPE-REF>void</SW-BASE-TYPE-REF>\n\t\t\t\t</SW-DATA-DEF-PROPS>\n\t\t\t</SW-SERVICE-ARG>\n\t\t</SW-SERVICE-ARGS>\n\t\t<SW-SERVICE-ACCESSED-ELEMENT-SETS>\n\t\t\t<SW-SERVICE-ACCESSED-ELEMENT-SET>\n\t\t\t\t<SW-ACCESSED-SERVICES>\n\t\t\t\t\t<SW-ACCESSED-SERVICE>\n\t\t\t\t\t\t<SW-SERVICE-REF>$MEDC17ServiceIni</SW-SERVICE-REF>\n\t\t\t\t\t</SW-ACCESSED-SERVICE>\n\t\t\t\t</SW-ACCESSED-SERVICES>\n\t\t\t</SW-SERVICE-ACCESSED-ELEMENT-SET>\n\t\t</SW-SERVICE-ACCESSED-ELEMENT-SETS>\n</SW-SERVICE>\n";

                }

                $DiagAdaptServicesHash{$DcmServiceName} = $counter;
                $DiagAdaptSIDHash{$SID} = $counter;

            }
            $ServiceTable = conf_process::GetCStructInit("static DiagAdapt_SrvTable_t DiagAdapt_ServiceTable_Config_cs[]", "", \@header,\@data );
            @data = ();


                ################################################################################################
                # Generate main configuration structure for ADAPTER
                ################################################################################################
                my $AdapterMainStructure;
                push @data,["DiagAdapt_ServiceTable_Config_cs"];
                push @data,["DiagAdapt_SessionArray_acu8"];
                push @data,["DiagAdapt_SecurityArray_acu8"];
                push @data,["DiagAdapt_ProtocolBufferConfig_cs"];
                push @data,["$NumberOfSessions"];
                push @data,["$NumberOfSecurity"];
                push @data,["$NumberOfProtocols"];
                $AdapterMainStructure = conf_process::GetCStructInit("DiagAdapt_Config_t DiagAdapt_Config_cs", "", \@header,\@data );

                ################################################################################################
                # Generate ADAPTER service interpreters and ADAPTER ini function
                ################################################################################################
                my $AdapterServices;
                my $AdapterServiceInis;
                my $AdapterServiceString;
                my $TmpServiceIni;
                my $TmpServiceIniString;
                my $AdapterExternDecl;
                my $AdapterExternDeclIni;
                $AdapterServices = "";
                $AdapterServiceInis = "";
                $AdapterExternDecl = "";
                $AdapterExternDeclIni = "";
                $counter = 0;

                foreach $AdapterServiceString (@AdapterService)
                {
                    $DcmServiceName = $RefFunction;
                    @array = split(/;/,$AdapterServiceString);
                    $DcmServiceName =~ s/DIAGADAPT_FUNCTION/$array[0]/g;
                    $DcmServiceName =~ s/DIAGADAPT_SERVICE_INDEX/$counter/g;
                    $AdapterServices = $AdapterServices . $DcmServiceName;
                    $AdapterExternDecl = $AdapterExternDecl . "\nextern void " . $array[0] . "(Dcm_MsgContextType * pMsgContext);";

                    ## Handle ADAPTER ini function generation for MEDC17 mode
                    ## MEDC17 service has no ini function configured
                        if (($array[1] eq "NULL_PTR") || ($array[1] eq "NULL"))
                        {
                          ## No initialisation function required
                          #ADAPTER service interpreters  are exported to Pavastfile.
                          $PavastExportedService = $PavastExportedService."<SW-SERVICE-REF>$array[0]</SW-SERVICE-REF>\n\t\t\t";
                        }
                        ## MEDC17 service has ini function configured.Generate corresponding ADAPTER ini.
                        else
                        {
                          ## Read the reference ini function
                          $TmpServiceIni = $RefIniFunction;
                          $TmpServiceIniString = "";
                          ## Replace the ADAPTER service ini function name
                          $TmpServiceIni =~ s/DIAGADAPT_FUNCTION_INI/$array[0]_Ini/g;
                          $TmpServiceIniString = $TmpServiceIniString . "    " . "$array[1]();";
                          ## Replace MEDC17 ini with actual function.
                          $TmpServiceIni =~ s/DIAGADAPT_SERVICE_INI/$TmpServiceIniString/g;
                          #ADAPTER service interpreters  are exported to Pavastfile.
                          $PavastExportedService = $PavastExportedService."<SW-SERVICE-REF>$array[0]</SW-SERVICE-REF>\n\t\t\t";
                          #ADAPTER service interpreter ini's  are exported to Pavastfile
                          $PavastExportedService = $PavastExportedService."<SW-SERVICE-REF>$array[0]_Ini</SW-SERVICE-REF>\n\t\t\t";
                          $AdapterServiceInis = $AdapterServiceInis . $TmpServiceIni;
                          $AdapterExternDeclIni = $AdapterExternDeclIni . "\nextern void $array[0]_Ini(void);";
                        }

                    $counter++;
                }
                $AdapterExternDecl = $AdapterExternDecl . $AdapterExternDeclIni;



            ################################################################################################
            # Validations:
            # Individual tag validation is done while reading the configured value.
            # Validations involving information from multiple tags are done at a central place.
            ################################################################################################

            ## Both DIAGADAPT_RXBUFFER_OFFSET & DIAGADAPT_TXBUFFER_OFFSET can not be non zero.
            if ( ($DecimalTxBufferOffset != 0) && ($DecimalRxBufferOffset != 0))
            {
                conf_process::Exit(
                                      "##########################################################\n" .
                                      "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                      "# Both DIAGADAPT_RXBUFFER_OFFSET & DIAGADAPT_TXBUFFER_OFFSET \n".
                                      "# can not be non zero.\n" .
                                      "##########################################################\n"
                                  );
            }

            ## Non zero values of DIAGADAPT_TXBUFFER_OFFSET are not supported currently.
            if ( $DecimalTxBufferOffset != 0)
            {
                conf_process::Exit(
                                      "##########################################################\n" .
                                      "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                      "# Non zero values of DIAGADAPT_TXBUFFER_OFFSET are not \n".
                                      "# supported currently.\n" .
                                      "##########################################################\n"
                                  );
            }

            if (($RxTxSameBuffer eq "TRUE") && ($DcmBufferOffestExists eq "TRUE"))
            {
                if ($OptimalRequestlengthExists eq "FALSE")
                {
                    conf_process::Exit(
                                          "##########################################################\n" .
                                          "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                                          "# If one of the protocol has same Rx & Tx buffer in DCM & DCM \n".
                                          "# has offset wrt reqData & respData then DIAGADAPT_OPTIMAL_REQUEST_LEN \n".
                                          "# has to be configured.\n".
                                          "##########################################################\n"
                                      );
                }
            }



        #       conf_process::Exit("Temp Exit\r\n");
            ################################################################################################
            # Initialize hashes with configuration template files
            ################################################################################################

            open(HFile, "< $$PtSelfDir/$diagadapt_template_confh")
                 or conf_process::Exit("template file $$PtSelfDir/$diagadapt_template_confh does not exist");
            {
                local $/;
                $hfile =<HFile>;
            }
            close(HFile);

            open(CFile, "< $$PtSelfDir/$diagadapt_template_confc")
                 or conf_process::Exit("template file $$PtSelfDir/$diagadapt_template_confc does not exist");
            {
                local $/;
                $cfile =<CFile>;
            }
            close(CFile);

            open(PavastFile, "< $$PtSelfDir/$diagadapt_template_pavast")
                 or conf_process::Exit("template file $$PtSelfDir/$diagadapt_template_pavast does not exist");
            {
                local $/;
                $pavastfile =<PavastFile>;
            }
            close(PavastFile);

            ## Substitute tags in header template file with values
            $hfile =~ s/DIAGADAPT_ECU_PHYSICAL_ADDRESS_VALUE/$EcuPhysicalAddress/g;

            $hfile =~ s/DIAGADAPT_RXBUFFER_OFFSET_VALUE/$RxBufferOffset/g;
            $hfile =~ s/DIAGADAPT_TXBUFFER_OFFSET_VALUE/$TxBufferOffset/g;
            $hfile =~ s/DIAGADAPT_OPTIMAL_REQUEST_LENGTH_VALUE/$OptimalRequestlength/g;
            $hfile =~ s/DIAGADAPT_USER_INCLUDES/$IncludeString/g;
            $hfile =~ s/DIAGADAPT_DGM_MODES/$Adaptermode/g;

            ## If extern declaration is not required, push nothing in autoconf H file
            if (($hashGeneral->{DIAGADAPT_EXTERN_REQUIRED}->{content}) eq "FALSE")
            {
                $AdapterExternDecl = "";
            }
            $hfile =~ s/DIAGADAPT_EXTERN_DECLARATION/$AdapterExternDecl/g;

            ## Substitute tags in source template file with values
            $cfile =~ s/DIAGADAPT_USER_INCLUDES/$IncludeString/g;
            $cfile =~ s/DIAGADAPT_SESSION_LOOKUP_TABLE/$SessionArray/g;
            $cfile =~ s/DIAGADAPT_SECURITY_LOOKUP_TABLE/$SecurityArray/g;
            $cfile =~ s/DIAGADAPT_PROTOCOL_LOOKUP_TABLE/$ProtocolStructure/g;
            $cfile =~ s/DIAGADAPT_SERVICE_TABLE/$ServiceTable/g;
            $cfile =~ s/DIAGADAPT_SERVICE_INTERPRETER/$AdapterServices/g;
            $cfile =~ s/DIAGADAPT_SERVICE_INI/$AdapterServiceInis/g;
            $cfile =~ s/DIAGADAPT_CONFIG_STRUCTURE/$AdapterMainStructure/g;

            ## Substitute tags in template file of Pavast

            $pavastfile =~ s/DIAGADAPT_SW_SERVICE/$PavastSWService/g;
            $pavastfile =~ s/DIAGADAPT_ACCESSED_SERVICE/$PavastAccessedService/g;
            $pavastfile =~ s/DIAGADAPT_EXPORTED_SERVICE/$PavastExportedService/g;
            $pavastfile =~ s/DIAGADAPT_IMPORTED_SERVICE/$PavastImportedService/g;



            #####################################################
            # Define file names and contents
            #####################################################
            @hashGenerateFiles =
            (
                {
                    FILE => $$PtSrcDir . $gen_files{"csources"}[0],
                    CONTENT => "$cfile",
                },
                {
                    FILE => $$PtIncDir . $gen_files{"headers"}[0],
                    CONTENT => "$hfile",
                },
                        {
                FILE => $$PtPavastDir . $gen_files{"pavast"}[0],
                CONTENT => "$pavastfile",
                }
            );
        }
        else
        {
            ################################################################################################
            # Service table does not exist, generate dummy files
            ################################################################################################

            ################################################################################################
            # Initialize hashes with configuration template files
            ################################################################################################

            open(HFile, "< $$PtSelfDir/$diagadapt_template_confh")
                 or conf_process::Exit("template file $$PtSelfDir/$diagadapt_template_confh does not exist");
            {
                local $/;
                $hfile =<HFile>;
            }
            close(HFile);

            open(CFile, "< $$PtSelfDir/$diagadapt_template_confc")
                 or conf_process::Exit("template file $$PtSelfDir/$diagadapt_template_confc does not exist");
            {
                local $/;
                $cfile =<CFile>;
            }
            close(CFile);

            open(PavastFile, "< $$PtSelfDir/$diagadapt_template_pavast")
                 or conf_process::Exit("template file $$PtSelfDir/$diagadapt_template_pavast does not exist");
            {
                local $/;
                $pavastfile =<PavastFile>;
            }
            close(PavastFile);

            my $EcuPhysicalAddress;
            my $RxBufferOffset;
            my $TxBufferOffset;
            my $OptimalRequestlength;
            my $IncludeString;
            my $AdapterExternDecl;

            my $SessionArray;
            my $SecurityArray;
            my $ProtocolStructure;
            my $ServiceTable;
            my $AdapterServices;
            my $AdapterServiceInis;
            my $AdapterMainStructure;
            my $PavastAccessedService;
            my $PavastExportedService;
            my $PavastImportedService;
            my $PavastSWService;
            my $Adaptermode;

            ## Substitute tags in header template file with values
            $EcuPhysicalAddress = "0x11 /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */";
            $RxBufferOffset = "2 /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */";
            $TxBufferOffset = "0 /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */";
            $OptimalRequestlength  = "150";
            $AdapterExternDecl = "";

            ################################################################################################
            # Read DIAGADAPT_INCLUDES
            ################################################################################################
            $IncludeString = "";
            if (exists $$PtHash{DIAGADAPT}->{DIAGADAPT_INCLUDES})
            {

                foreach my $include (@{$$PtHash{DIAGADAPT}->{DIAGADAPT_INCLUDES}->{DIAGADAPT_INCLUDE}} )
                {
                    $string = $$include{content};

                    #remove leading and trailing spaces
                    $string =~ s/^\s+|\s+$//g;

                    if(length($string) > 0)
                    {
						$IncludeString = $IncludeString . "#include	\"$string\"" . "\n";
                    }
                }

            }

            ## Substitute tags in header template file with values
            $hfile =~ s/DIAGADAPT_ECU_PHYSICAL_ADDRESS_VALUE/$EcuPhysicalAddress/g;
            $hfile =~ s/DIAGADAPT_RXBUFFER_OFFSET_VALUE/$RxBufferOffset/g;
            $hfile =~ s/DIAGADAPT_TXBUFFER_OFFSET_VALUE/$TxBufferOffset/g;
            $hfile =~ s/DIAGADAPT_OPTIMAL_REQUEST_LENGTH_VALUE/$OptimalRequestlength/g;
            $hfile =~ s/DIAGADAPT_USER_INCLUDES/$IncludeString/g;
            $hfile =~ s/DIAGADAPT_EXTERN_DECLARATION/$AdapterExternDecl/g;
            $hfile =~ s/DIAGADAPT_DGM_MODES/$Adaptermode/g;


            ## Substitute tags in source template file with values
            $SessionArray = "static const uint8 DiagAdapt_SessionArray_acu8[] = {0x01}; /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */";
            $SecurityArray = "static const uint8 DiagAdapt_SecurityArray_acu8[] ={0x00}; /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */";
            $ProtocolStructure = "static DiagAdapt_ProtocolBuffer_Config_t  DiagAdapt_ProtocolBufferConfig_cs[] ={{DCM_UDS_ON_CAN, DIAGCOM_CAN, FALSE} }; /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */";
            $ServiceTable = "static DiagAdapt_SrvTable_t DiagAdapt_ServiceTable_Config_cs[] = {{NULL_PTR, NULL_PTR, 0x00} }; /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */";
            $AdapterServices = "";
            $AdapterServiceInis = "";
            $AdapterMainStructure = "DiagAdapt_Config_t DiagAdapt_Config_cs = {DiagAdapt_ServiceTable_Config_cs, DiagAdapt_SessionArray_acu8, DiagAdapt_SecurityArray_acu8,     DiagAdapt_ProtocolBufferConfig_cs, 1, 1, 1}; /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */";

            $cfile =~ s/DIAGADAPT_USER_INCLUDES/$IncludeString/g;
            $cfile =~ s/DIAGADAPT_SESSION_LOOKUP_TABLE/$SessionArray/g;
            $cfile =~ s/DIAGADAPT_SECURITY_LOOKUP_TABLE/$SecurityArray/g;
            $cfile =~ s/DIAGADAPT_PROTOCOL_LOOKUP_TABLE/$ProtocolStructure/g;
            $cfile =~ s/DIAGADAPT_SERVICE_TABLE/$ServiceTable/g;
            $cfile =~ s/DIAGADAPT_SERVICE_INTERPRETER/$AdapterServices/g;
            $cfile =~ s/DIAGADAPT_SERVICE_INI/$AdapterServiceInis/g;
            $cfile =~ s/DIAGADAPT_CONFIG_STRUCTURE/$AdapterMainStructure/g;

            ## Substitute tags in template file of Pavast
            $PavastAccessedService = "";
            $PavastExportedService = "";
            $PavastImportedService = "";
            $PavastSWService = "";

            $pavastfile =~ s/DIAGADAPT_SW_SERVICE/$PavastSWService/g;
            $pavastfile =~ s/DIAGADAPT_ACCESSED_SERVICE/$PavastAccessedService/g;
            $pavastfile =~ s/DIAGADAPT_EXPORTED_SERVICE/$PavastExportedService/g;
            $pavastfile =~ s/DIAGADAPT_IMPORTED_SERVICE/$PavastImportedService/g;



            #####################################################
            # Define file names and contents
            #####################################################
            @hashGenerateFiles =
            (
                {
                    FILE => $$PtSrcDir . $gen_files{"csources"}[0],
                    CONTENT => "$cfile",
                },
                {
                    FILE => $$PtIncDir . $gen_files{"headers"}[0],
                    CONTENT => "$hfile",
                },
                {
                    FILE => $$PtPavastDir . $gen_files{"pavast"}[0],
                    CONTENT => "$pavastfile",
                }
            );
        }

    }
    else
    {
        conf_process::Exit(
                      "##########################################################\n" .
                      "# ERROR in the configuration script of " . WhoAmI() . ":\n" .
                      "# DCM Module is not configured, Please configure the same\n".
                      "##########################################################\n"
                  );
        conf_process::Exit("");
    }
}

####################################################################################################
# generate method
####################################################################################################
sub Generate
{
    my $name;
    local $/;

    my $target_path_arr = $_[1];


my $gen_dumps_target = $$target_path_arr[7];;
    # For test purposes write the generated hash as text to a file
    conf_process::CreateDumpFile("$gen_dumps_target/diagadapt_dump.txt", WhoAmI());

    conf_process::Log("# begin writing configuration files  ");

    # generate files
    # Loop through all files which have to be generated
    foreach $name (@hashGenerateFiles)
    {
        conf_process::GenerateFile($name->{FILE}, $name->{CONTENT});
    }

    conf_process::Log("...done. \n");
}

##################################################################################
#Subroutine to convert hex or decimal in the form of string to a decimal value.
#If the entered string is wrong (neither in the form of hex nor decimal) returns 0
#If the entered string is HEX returns 1
#If the entered string is DECIMAL returns 2
#Param Input: $InputString (Argument)
#Param Output:$OutputDecimal (Global Variable
##################################################################################
sub ConvertStringToDecimal
{
    my ($InputString) = @_;
    my $OutputDecimal;
    #my $Hexvalue;                    # Output decimal value

    if($InputString =~ /^(0x|0X)/)
    {
        #Hex value entered, check for correctness.
        #Remove initial 0x or 0X.
        $InputString =~ s/^0[xX]//;
        if($InputString !~ /[^0-9,a,b,c,d,e,f,A,B,C,D,E,F]/)
        {
            ## Valid hex.
            $OutputDecimal = hex($InputString);
            return 1;
        }
        else
        {
            #Invalid hex.
            $OutputDecimal = 0;
            return 0;
        }
    }
    else
    {
        #Seems decimal value.
        if($InputString !~ /[^0-9]/)
        {
            ## Valid Decimal
            $OutputDecimal = $InputString;
            return 2;
        }
        else
        {
            #Invalid decimal value.
            $OutputDecimal = 0;
            return 0;
        }
    }
}

####################################################################################################
# ConvertDecimal2Hexadecimal
# Checks wether the given parameter is a hexadecimal value and converts it to decimal in case it is.
# $_[0] Value
# Returns the decimal representation of the value
####################################################################################################
sub ConvertDecimal2Hexadecimal
{
  return (sprintf("0x%02x", $_[0]));
}

# anonymous function
{
  1;
}

