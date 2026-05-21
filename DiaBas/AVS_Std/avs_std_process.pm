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

package avs_std_process;
require Exporter;

use conf_process;
use strict;
use Data::Dumper;

#
# Local variables inherited by the main program.
#
my $gen_csources_target;
my $gen_headers_target;
my $gen_exports_target;
my $gen_report_target;
my $gen_dumps_target;
my $gen_pavastvariant_target;
my $gen_pavala_target;
my $flist_gen_csources;
my $flist_gen_headers;
my $flist_gen_exports;
my $flist_gen_pavastvariant;
my $flist_gen_pavala;
my $self_store_dir;                                 #storage location of the perl module itself.

#
# Files to generate
#
my @hashGenerateFiles;

         my %gen_files = (
                   "csources" => [
                                    "avs_auto_conf.c",
                                 ],
                   "headers"  => [
                                    "avs_auto_conf.h",
                                    "avs_auto_confpriv.h",
                                    "avs_auto_confpub.h",
                                 ],
                   "exports"  => [
                                    "avs_export.xml",
                                 ],
                   "pavastvariant"  =>  [
                                    "avs_auto_pavast.xml",
                                 ],

                   "pavala"  =>  [
                                   "avs_auto_de_pavala.xml",
                                   "avs_auto_en_pavala.xml",
                                   "avs_auto_it_pavala.xml",
                                   "avs_auto_fr_pavala.xml"
                                  ],
                           );


#---------------------------------------------------------------------------------------------------
# WhoAmI
#
#
#---------------------------------------------------------------------------------------------------
sub WhoAmI
{
    return "AVS";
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

    $gen_csources_target  = $$target_path_arr[0];
    $gen_headers_target   = $$target_path_arr[1];
    $gen_report_target    = $$target_path_arr[6];
    $gen_dumps_target     = $$target_path_arr[7];
    $gen_exports_target   = $$target_path_arr [10];

    $gen_pavastvariant_target    = $$target_path_arr[14];
    $gen_pavala_target    = $$target_path_arr[15];

    if ($genfilelists)
    {
        $flist_gen_csources = $$flist_arr[0];
        $flist_gen_headers  = $$flist_arr[1];
        $flist_gen_exports = $$flist_arr[6];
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

        @additional_files = @{$gen_files{"exports"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_exports_target$1/;
        }
        push @{$flist_gen_exports}, @additional_files;

        @additional_files = @{$gen_files{"pavastvariant"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pavastvariant_target$1/;
        }
        push @{$flist_gen_pavastvariant}, @additional_files;

        @additional_files = @{$gen_files{"pavala"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pavala_target$1/;
        }
        push @{$flist_gen_pavala}, @additional_files;
    }

    #
    # Push intentions must be specified here
    #
    if (conf_process::IsModuleExistent("EEP"))
    {
       conf_process::PushIntention( WhoAmI(), "EEP");
    }
    if (conf_process::IsModuleExistent('ComDia_AVS'))
    {
        conf_process::PushIntention( WhoAmI(), 'ComDia_AVS');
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
}




#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------
sub Forward
{
    my %hashNodeAVS = ();                                       #hash which contains the complete
                                                                # parsing data
    my $avs_template_confh = "avs_std_template_conf.ht";            #file name of header template
    my $avs_template_confprivh = "avs_std_template_confpriv.ht";    #file name of header template
    my $avs_template_confpubh = "avs_std_template_confpub.ht";    #file name of header template
    my $avs_template_confc = "avs_std_template_conf.ct";            #file name of source template
    my $avs_template_confmsrsw = "avs_std_template_msrsw.xt";       #file name of xml template
    my $avs_template_emptyconfmsrsw = "avs_std_template_emptymsrsw.xt";    #file name of xml template
    my $avs_template_pavala = "avs_std_template_pavala.xt";         #file name of xml template

    my $hfile;                              #String to be filled with data for
                                            # avs_auto_conf.h
    my $hprivfile;                          #String to be filled with data for
                                            # avs_auto_confpriv.h
    my $hpubfile;                           #String to be filled with data for
                                            # avs_auto_confpub.h
    my $cfile;                              #String to be filled with data for
                                            # avs_auto_conf.c
    my $msrswfile;                          #String to be filled with data for
                                            # avs_auto_pavast.xml
    my $pavala_de_file;                     #String to be filled with data for
                                            # avs_auto_de_pavala.xml
    my $pavala_en_file;                     #String to be filled with data for
                                            # avs_auto_en_pavala.xml
    my $pavala_it_file;                     #String to be filled with data for
                                            # avs_auto_it_pavala.xml
    my $pavala_fr_file;                     #String to be filled with data for
                                            # avs_auto_fr_pavala.xml
    my $avs_Empty_Pacoin_s;                 #String to be filled with data for
                                            # avs_auto_pacoin.xml
    my $exportfile = "";
    my $define = "#define AVS_ADJVALSIZEMAX_U8 (1)\n"
                ."#define EEP_POSTDRIVE_REQUIRED (FALSE) \n"
                ."#define EEP_NOPOSTDRIVE_REQUIRED (FALSE) \n";

    my $space = " " x 4;
    my $buff_size = 1;
    my $conftab;


   $conftab = "Avs_AdjValCfgTab_t const Avs_AdjValCfgTab_cs[1] =\n".
                  "{\n".
                  $space ."{\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,0,0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0\n".
                  $space ."}\n".
                  "};\n";

 my $empty_report = "AVS Report\n"
                      ."--------------------\n\n\n"
                      ."No configuration file found." ;


    conf_process::Log("# begin forward phase for " . WhoAmI() . "\n");

    $hashNodeAVS{AVS} = conf_process::Pop("AVS");
    #print Dumper($hashNodeAVS{AVS}), "\n"; exit;

    conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_avs", WhoAmI());

    $exportfile = "<?xml version=\"1.0\" encoding=\"ISO-8859-1\" standalone=\"no\"\?>\n
<!DOCTYPE CONF PUBLIC \"-//Robert Bosch GmbH//DTD CONF V 1.0//EN\" \"medc17_auto_export.dtd\">\n".
                  "<CONF>\n".
                  $space . "<CFGEXP>\n".
                  $space x 2 . "<CFGEXP_AVSS>\n".
                  $space x 3 . "<CFGEXP_AVS>\n".
                  $space x 4 . "<CFGEXP_AVS_ID/>\n".
                  $space x 4 . "<CFGEXP_AVS_CODING/>\n".
                  $space x 4 . "<CFGEXP_AVS_SHORTNAME/>\n".
                  $space x 4 . "<CFGEXP_AVS_DESC/>\n".
                  $space x 4 . "<CFGEXP_AVS_GET_FKT/>\n".
                  $space x 4 . "<CFGEXP_AVS_SET_FKT/>\n".
                  $space x 4 . "<CFGEXP_AVS_LENGTH/>\n".
                  $space x 3 . "</CFGEXP_AVS>\n".
                  $space x 2 . "</CFGEXP_AVSS>\n".
                  $space . "</CFGEXP>\n".
                  "</CONF>\n";

    if(exists $hashNodeAVS{AVS}->{AVS_ELEMENT})
    {
        &processDefinitions(
            \%hashNodeAVS,                      # Hash containing all definitions after analyse call
            \$gen_headers_target,               # Include path for generated files
            \$gen_csources_target,              # path for generated source files
            \$gen_report_target,                # path for generated report files
            \$self_store_dir,                   # Path of template files
            \$avs_template_confh,               # Path of template file for avs_auto_conf.h
            \$avs_template_confprivh,           # Path of template file for avs_auto_confpriv.h
            \$avs_template_confc,               # Path of template file for avs_auto_conf.c
            \$gen_exports_target,
            \$avs_template_confmsrsw,           # Path of template file for avs_auto_pavast.xml
            \$gen_pavastvariant_target,
            \$gen_pavala_target,
            \$avs_template_pavala,
            \$avs_template_confpubh             # Path of the template file for avs_auto_confpub.h
        );
    }
    else
    {
        #-------------------------------------------------------------------------------------------
        # generate empty but compilable avs_auto_conf-files
        #-------------------------------------------------------------------------------------------
        open(HFILE, "< $self_store_dir/$avs_template_confh")
            or conf_process::Exit("template file $self_store_dir/$avs_template_confh not existing");
        {
            local $/;
            $hfile =<HFILE>;
        }
        close(HFILE);

        open(HPRIVFILE, "< $self_store_dir/$avs_template_confprivh")
            or conf_process::Exit("template file $self_store_dir/$avs_template_confprivh not existing");
        {
            local $/;
            $hprivfile =<HPRIVFILE>;
        }
        close(HPRIVFILE);

        open(HPUBFILE, "< $self_store_dir/$avs_template_confpubh")
            or conf_process::Exit("template file $self_store_dir/$avs_template_confpubh not existing");
        {
            local $/;
            $hpubfile = <HPUBFILE>;
        }
        close(HPUBFILE);

        open(CFILE, "< $self_store_dir/$avs_template_confc")
            or conf_process::Exit("template file $self_store_dir/$avs_template_confc not existing");
        {
            local $/;
            $cfile = <CFILE>;
        }
        close(CFILE);

        open(XMLFILE, "< $self_store_dir/$avs_template_emptyconfmsrsw")
            or conf_process::Exit("template file $self_store_dir/$avs_template_emptyconfmsrsw not existing");
        {
            local $/;
            $msrswfile = <XMLFILE>;
        }
        close(XMLFILE);

        open(PAVALAFILE, "< $self_store_dir/$avs_template_pavala")
             or conf_process::Exit("template file $self_store_dir/$avs_template_pavala not existing");
        {
            local $/;
            $pavala_de_file = <PAVALAFILE>;
            $pavala_en_file = $pavala_de_file;
            $pavala_fr_file = $pavala_de_file;
            $pavala_it_file = $pavala_de_file;
        }

        close(PAVALAFILE);

        my $avs_multiaccess_empty = "__PRAGMA_USE__avs__1_5ms__RAM__arr8__START\n".
        "uint8 Avs_Adjval_InUse_AU8[1] = { 0 };\n".
        "__PRAGMA_USE__avs__1_5ms__RAM__arr8__END\n";
        $cfile =~ s/AVS_VARIABLES//g;
        $cfile =~ s/AVS_CONFTAB/$conftab/g;
        $cfile =~ s/AVS_CONTROL_VARIABLES/$avs_multiaccess_empty/g;

        $hfile =~ s/AVS_MAX_SIZE/$define/g;
        $hfile =~ s/AVS_EXTERN_VARIABLES//g;
        my $typedef_idRow_empty_h = "typedef enum\n{\n    AVS_DEFAULT = 0,\n    AVS_MAX_VAL = 1\n} AVS_Id_t;\n";
        $hfile =~ s/AVS_ID_DEF/$typedef_idRow_empty_h/g;

        $hprivfile =~ s/AVS_EXT_FUNCTION//g;
        $hprivfile =~ s/AVS_BUFF_SIZE/$buff_size/g;

        $hpubfile =~ s/##AVS-EXTERN-FUNCTIONS##//g;

        $pavala_de_file =~ s/##SYSTEM-CONSTANT##//g;
        $pavala_en_file =~ s/##SYSTEM-CONSTANT##//g;
        $pavala_fr_file =~ s/##SYSTEM-CONSTANT##//g;
        $pavala_it_file =~ s/##SYSTEM-CONSTANT##//g;

$avs_Empty_Pacoin_s .= <<"AVS_EMPTY_PACOIN_0";
       <SW-INSTANCE-SPEC>
        <SW-INSTANCE-TREE>
           <SHORT-NAME>MEDC17</SHORT-NAME>
  <CATEGORY>PaCoIn</CATEGORY>

        </SW-INSTANCE-TREE>
    </SW-INSTANCE-SPEC>

AVS_EMPTY_PACOIN_0

       $msrswfile =~ s/##SW-PACOIN-SECTION##/$avs_Empty_Pacoin_s/g;


        @hashGenerateFiles = (
        {
           FILENAME => $gen_headers_target . $gen_files{"headers"}[0],   #generate avs_auto_conf.h
           CONTENT => "$hfile",
        },
        {
           FILENAME => $gen_headers_target . $gen_files{"headers"}[1],   #generate avs_auto_confpriv.h
           CONTENT => "$hprivfile",
        },
        {
           FILENAME => $gen_headers_target . $gen_files{"headers"}[2],   #generate avs_auto_confpub.h
           CONTENT => "$hpubfile",
        },
        {
           FILENAME => $gen_csources_target . $gen_files{"csources"}[0], #generate avs_auto_conf.c
           CONTENT => "$cfile",
        },
        {
           FILENAME => $gen_exports_target . $gen_files{"exports"}[0],   #generate avs_auto_conf.c
           CONTENT => "$exportfile",
        },
        {
           FILENAME => $gen_report_target . "/avs_report.txt",           #generate avs_report.txt
           CONTENT => "$empty_report",
        },
        {
           FILENAME => $gen_pavastvariant_target . $gen_files{"pavastvariant"}[0],     #generate avs_auto_pavast.xml
           CONTENT => "$msrswfile",
        },
        {
           FILENAME => $gen_pavala_target . $gen_files{"pavala"}[0],     #generate avs_auto_de_pavala.xml
           CONTENT => "$pavala_de_file",
        },
        {
           FILENAME => $gen_pavala_target . $gen_files{"pavala"}[1],     #generate avs_auto_en_pavala.xml
           CONTENT => "$pavala_en_file",
        },
        {
           FILENAME => $gen_pavala_target . $gen_files{"pavala"}[2],     #generate avs_auto_it_pavala.xml
           CONTENT => "$pavala_it_file",
        },
        {
           FILENAME => $gen_pavala_target . $gen_files{"pavala"}[3],     #generate avs_auto_fr_pavala.xml
           CONTENT => "$pavala_fr_file",
        },
        );
     }

  }



sub TwoDigits{ return "0" x (2 - length($_[0])) . $_[0]; }

#---------------------------------------------------------------------------------------------------
# Process data
#---------------------------------------------------------------------------------------------------

sub processDefinitions
{
    local $/;
#Parameter passing:
    my $PtHash       =  $_[0];              # Hash containing all definitions after analyse call
    my $PtIncDir     =  $_[1];              # Include path for generated files
    my $PtSrcDir     =  $_[2];              # Include path for generated files
    my $PtReportDir  =  $_[3];              # Include path for generated files
    my $PtSelfDir    =  $_[4];              # Directory where this pm module itself is stored
    my $PtConfH      =  $_[5];              # Path to template file for avs_auto_conf.h
    my $PtConfPrivH  =  $_[6];              # Path to template file for avs_auto_confpriv.h
    my $PtConfC      =  $_[7];              # Path to template file for avs_auto_conf.c
    my $PtExportDir  =  $_[8];
    my $PtMsrswTempl =  $_[9];              # Path to template file for avs_auto_pavast.xml
    my $PtMsrswDir   =  $_[10];              # Path to template file for avs_auto_pavast.xml
    my $PtPavalaDir   =  $_[11];            # Path for generated pavala files
    my $PtPavalaTempl =  $_[12];             # Path to template file for avs_auto_XX_pavala.xml
    my $PtConfPubH    = $_[13];             # Pointer to template file for avs_auto_confpub.h

    my $hfile;                              #String to be filled with data for
                                            # avs_auto_conf.h
    my $hprivfile;                          #String to be filled with data for
                                            # avs_auto_confpriv.h
    my $hpubfile;                          #String to be filled with data for
                                            # avs_auto_confpub.h
    my $cfile;                              #String to be filled with data for
                                            # avs_auto_conf.c
    my $exportfile = "";                    #String to be filled with data for
                                            # avs_export.xml
    my $msrswfile = "";                     #String to be filled with data for
                                            # avs_auto_pavast.xml
    my $pavala_de_file;                          #String to be filled with data for
                                            # avs_auto_de_pavala.xml
    my $pavala_en_file;                          #String to be filled with data for
                                            # avs_auto_en_pavala.xml
    my $pavala_it_file;                          #String to be filled with data for
                                            # avs_auto_it_pavala.xml
    my $pavala_fr_file;                          #String to be filled with data for
                                            # avs_auto_fr_pavala.xml

    my @arPacoinVal = ();
    my $avs_pacoin;
    my $PaCoIn;

    my $msrsw_compu_scales = "";            # This string holds the verbal conversion
    my $msrsw_accessed_services = "";
    my $msrsw_sys_const = "";               # This string holds the system-constant numAdjVal
    my $msrsw_sys_const_ref = "";
    my $msrsw_sys_import_ref = "";
    my $msrsw_cal_param = "";               # This string holds the calibration parameter
    my $msrsw_cal_param_ref = "";
    my $msrsw_cal_param_ref_final = "<SW-CALPRM-REFS>";
    my $pavala_sys_const;
    my $pavala_sys_const_de;
    my $pavala_sys_const_en;
    my $pavala_sys_const_it;
    my $pavala_sys_const_fr;
    my $longname_de;
    my $longname_en;
    my $longname_it;
    my $longname_fr;

    my $debug = 0;

#AVS variables
    my @arrayAllAvsElems = ();
    my $found_double_elem = 0;
    my @arrayAvsCfg = ();
    my @arrayAvsCfg_copy = ();
    my $arrayAvsCfg = 0;
    my @cbuff_size = ();
    my $cbuff_size = 0;
    my @arrayAvs_AdjValCfgRow = ();
    my $numAvs_AdjValCfgRow = 0;
    my @array = ();
    my @array2 = ();
    my @set = ();
    my @get = ();
    my @store = ();
    my @getStat = ();


#new for configuration compatibility, i.e. master configuration
#---------------------------------------------------------------------------------------------------
    my $master_existent = 1;
    my $master_postdrive_wrong = 0;
    my $master_nopostdrive_wrong = 0;
    my $postdrive_elem_empty = 0;
    my $nopostdrive_elem_empty = 0;
    my @elem_postdrive = ();
    my @elem_nopostdrive = ();

    my @elem_list = ();
    my $elem_in_master = 0;
    my @append_elems_postdrive = ();
    my @append_elems_nopostdrive = ();
    my @elem_process_postdrive = ();
    my @elem_process_nopostdrive = ();
    my @elem_marker = ();
    my @elem_marker2 = ();
    my @elem_avsram = ();
    my $numElemPd = 0;
    my $numElemNoPd = 0;
    my $numElemNonVolatile = "";
    my $calcNumElemNonVolatile = 0;

    my $use_strict_check = 1;                   # define, if strict check shall be used
                                                # i.e. swb will abort, if master configuration
                                                # doesn't fit with element configuration
                                                # (= $use_strict_check = 1), else only a warning
                                                # will be generated
    my $dummy_indicator = 1;
    my $blocksize_postdrive = 0;
    my $blocksize_nopostdrive = 0;

    my $blocksize_postdrive_print = "";
    my $blocksize_nopostdrive_print = "";

    my $block_postdrive_cnt = 0;                # these variables will be used to count the number
    my $block_nopostdrive_cnt = 0;              # of bytes, which will be push to EEP to guarantee
                                                # a constant block-size

    my $avs_multiaccess = "";                   # Variable to generate the control variable for multi-core environment

    my $elementsize = 0;                        # Variables used for calculation of gapbytes
    my $gapsize = 0;                           #
    my $gapctr_pd = 0;                             #
    my $gapctr_nopd = 0;                            #
    my $reduce_dummy_by_gaps_pd = 0;            #
    my $reduce_dummy_by_gaps_nopd = 0;          #
    my $fillbytes_pd = 0;
    my $fillbytes_nopd = 0;
    my $complete_size_of_block_pd = 0;
    my $complete_size_of_block_nopd = 0;

    my $report_block_create_postdrive = "";     # Variables for the report file
    my $report_block_create_nopostdrive = "";   #
    my $adjval_post_present = 0;                #Variables to check if adjustment values are defined
    my $adjval_nopost_present = 0;              #

    #EEP default values
    my $mem_postdrive = "Emulation";
    my $mem_nopostdrive = "Emulation";
    my $eep_security_postdrive = "1";
    my $eep_history_postdrive = "NO";
    my $eep_history_nopostdrive = "NO";
    my $eep_migration_postdrive = "NO";
    my $eep_migration_nopostdrive = "NO";
    my $eep_migration_postdrive_values = "DEFAULTVALUES";
    my $eep_migration_nopostdrive_values = "DEFAULTVALUES";
    my $eep_error_healing_postdrive = "NO";
    my $eep_error_healing_nopostdrive = "NO";
    my $eep_security_nopostdrive = "1";
    my $write_permission_postdrive = "NO";
    my $write_permission_nopostdrive = "NO";
    my $read_permission_postdrive = "NO";
    my $read_permission_nopostdrive = "NO";
    my $writeback_postdrive ="BEGPD";

    # Variables to determine if the tags are configured or not.

    my $eep_security_postdrive_default = "DEFAULT";
    my $eep_history_postdrive_default = "DEFAULT";
    my $eep_history_nopostdrive_default = "DEFAULT";
    my $eep_error_healing_postdrive_default = "DEFAULT";
    my $eep_error_healing_nopostdrive_default = "DEFAULT";
    my $eep_security_nopostdrive_default = "DEFAULT";
    my $write_permission_postdrive_default = "DEFAULT";
    my $write_permission_nopostdrive_default = "DEFAULT";
    my $read_permission_postdrive_default = "DEFAULT";
    my $writeback_postdrive_default = "DEFAULT";
    my $blocksize_postdrive_default = "DEFAULT";
    my $blocksize_nopostdrive_default = "DEFAULT";
    my $read_permission_nopostdrive_default = "DEFAULT";
    my $eep_migration_postdrive_default = "DEFAULT";
    my $eep_migration_nopostdrive_default = "DEFAULT";
    my $eep_migration_postdrive_values_default = "DEFAULT";
    my $eep_migration_nopostdrive_values_default = "DEFAULT";




#---------------------------------------------------------------------------------------------------

    #code for ShiftView Implementation
    my $avs_shiftview_state = "";     # Variable to check if shiftview is enabled in the project
    my $avs_shiftview_text = "";# Variable to hold the content of the data pushed into the avs_suto_pavast file
    my $module_shift_name;            # Variable to hold the name of the Module that defined the calibration parameter
    my $shiftview_count = 0;    # Variable to hold the total number of shifted elements
    my %shiftview_hash = ();        # Hash to hold the module name as the key and the calibration parameters as the content of the key
    my $temp_module = "";
    my $temp_calprm = "";

#---------------------------------------------------------------------------------------------------

    my $avs_mcop_state = ""; # Flag to check if MCOP call tree has to be established
    my $module_name = "";

    my %hashContent = ();
    my %hashEEPblock_prop = ();
    my %hashEEP_ram = ();
    my %hashEEP_init = ();
    my $hashEEP_elem = ();
    my $hashEEPblock_prop = ();

    my %hashdata_type = ();
    my %hash_const = ();
    my $structureRow = "";
    my $VariableRow = "";
    my $IncludeRow = "";
    my $typedef_idRow_h = "    AVS_DEFAULT = 0,\n";
    my $extern_varRow_h = "";
    my $ext_func_cph = "";
    my $ext_func_cph_pub = ""; # Prototypes for the Call Back functions in avs_auto_confpub.h
    my $buffer = "";
    my $name = "";
    my $name2 = "";
    my $name3 = "";
    my $name4 = "";
    my $name5 = "";
    my $elem_name = "";
    my $elem_name_upper = "";
    my $desc = "";
    my $dataType_raw = "";
    my $dataType = "";;
    my $calVal = "";
    my $calValA = "";
    my $calType = "";
    my $DataType = "";
    my $Temp = "";
    my $TempEepPrefix = "";
    my $Temp2 = "";
    my $Temp3 = "";
    my $found = 0;
    my $TempInclude = "";
    my $nonVolatile_tmp = "";
    my $nonVolatile = "";

    my $space_for_volatile = "TRUE";

    my $writeback_PD_raw = "";
    my $writeback_PD = "";
    my $row = "";
    my $column = "";
    my $access_type = "";
    my $access_type_upper = "";
    my $direct_access = "FALSE";
    my $flag_access = "FALSE";
    my $const = 0;
    my $blocksize = 0;
    my $bs2 = 0;
    my $setFunction_append = "" ;
    my $getFunction_append = "" ;
    my $storeFunction_append = "" ;
    my $getStatFunction_append = "" ;
    my $callback_func_append = "" ;
    my $setFunction = "";
    my $getFunction = "";
    my $storeFunction = "";
    my $getStatFunction = "";
    my $configuration = "";
    my $firstinitvalues = "";
    my $replacelist = "";
    my $firstinitlist = "";
    my $firstinitlist_push = "";
    my $value_counter = 0;
    my $error_string = "";
    my $numCtlBytes = "";
    my $greater = 0;
    my $double_comment = "";

    my @greatest_size = ();
    my $greatest_size_cnt = 0;
    my $greatest_size = 0;

    my $i = 0;                              #loop counter
    my $j = 0;
    my $k = 0;
    my $m = 0;
    my $n = 0;
    my $o = 0;
    my $loop;
    my $count = 0;
    my $space = " " x 4;
    my $test = 1;

    #Variables used for the generation of #define's
    my @header = ("Makroname", "Makro Realisierung");
    my @data = ();
    my @data_pd = ();
    my @data_npd = ();
    my @data_proc_ini = ();
    my @data2 = ();
    my @defines_pd = ();
    my @defines_npd = ();
    my @defines_proc_ini = ();
    my @defines2 = ();
    my $defines2 = 0;
    my $max_size_h = "";

    #Variable used to generate verbal conversion
    my @verbconv = ();


    my $export_content = "";
    my $export_frame = "";
    my $export_coding = "";
    my $export_shortname = "";
    my $export_desc = "";
    my $export_length = "";

    my $tmp;
    my $tmp2;
    my $temp_vf;
    my $get_state;
    my $set_state;

    my $output_string = "";
    my $output_byte_pd = "";
    my $output_byte_nopd = "";

    # defines which represent EEP-values like blockindex, offset, blocksize
    my $define_blockvalues = "";

    # flag used to indicate, that callbacks are defined
    # create a #define to enable the callback function
    my $push_os = 0;

    my $callback_func = "";
    my @callback_func_array = (); # Array containing all the callback functions in order to complete the push to the auto pavast
    my $callback_hash = {};

    my $ext_callback = "";


####################################################################################################
# Variables needed to generate avs_report.txt
####################################################################################################

    my $report = "\n".
                          " -----------------------------------------------------------------\n".
                          "|                            AVS REPORT                           |\n".
                          " -----------------------------------------------------------------\n\n";

    my $report_general_info = "\n".
                          " -----------------------------------------------------------------\n".
                          "|                     General Information                         |\n".
                          " -----------------------------------------------------------------\n\n";

    my $report_master = "\n".
                                " ---------------------------------------------------------\n".
                                "|                   MASTER CONFIGURATION                  |\n".
                                " ---------------------------------------------------------\n";

     # This variable is used to hold the Master COnfiguration Properties for the report file.
    my $report_master_properties_pd = "EEP Block: AvsPostDrive\n".
                                      "--------------------------------------------------------------------\n";
    my $report_master_properties_npd = "EEP Block: AvsNoPostDrive\n".
                                      "--------------------------------------------------------------------\n";

    my $report_master_elements_pd = "";
    my $report_master_elements_npd = "";

    my $report_postdrive = "\n".
                                " ---------------------------------------------------------\n".
                                "|                EEP-BLOCK \"AvsPostDrive\"                 |\n".
                                " ---------------------------------------------------------\n".
                                " Always cross-check the file \"eep_auto_conf.h\" if the order is really correct.\n".
                                "\n  +----------------------------------";
    my $report_nopostdrive = "\n".
                                " ---------------------------------------------------------\n".
                                "|               EEP-BLOCK \"AvsNoPostDrive\"                |\n".
                                " ---------------------------------------------------------\n".
                                " Always cross-check the file \"eep_auto_conf.h\" if the order is really correct.\n".
                                "\n  +----------------------------------";

    my $report_elem_count = 0;
    my $report_elem_detail = "";
    my $report_header_detail = "\n\n".
                                " ---------------------------------------------------------\n".
                                "|     DETAILED LIST OF CONFIGURED ADJUSTMENT VALUES       |\n".
                                " ---------------------------------------------------------\n\n";


    my $report_volatile_anz = 0;
    my $report_volatile_name = "";
    my $report_vol_over = "";

    my $report_nvolatile_anz = 0;
    my $report_nvolatile_name = "";
    my $report_nvol_over = "";

    my $report_wbpd_anz = 0;
    my $report_wbpd_name = "";
    my $report_wbpd_over = "";

    my $report_nwbpd_anz = 0;
    my $report_nwbpd_name = "";
    my $report_nwbpd_over = "";


    my $report_flag_anz = 0;
    my $report_flag_name = "";
    my $report_flag_over = "";

    my $report_init_eep = "";

    my $report_missing_elements = "\n".
                    " --------------------------------------------------------------\n".
                    "|  Following elements are listed in the master configuration,  |\n".
                    "|  but are not part of the element configuration               |\n".
                    " --------------------------------------------------------------\n\n";

     my $report_missing_elements_list = "";


    my $report_missing_master_elements = "\n".
                    " ------------------------------------------------------------------\n".
                    "|  CRITICAL: Following elements are NOT listed in the master       |\n".
                    "|  configuration, but are present in the project                   |\n".
                    " ------------------------------------------------------------------\n\n";
    my $report_missing_master_elements_count = 0;



####################################################################################################
# Initialize hashes with configuration template files
#
# Initialize file handles for .h- and .c-files
####################################################################################################

    open(HFILE, "< $$PtSelfDir/$$PtConfH")
         or conf_process::Exit("template file $$PtSelfDir/$$PtConfH not existing");
    {
        local $/;
        $hfile =<HFILE>;
    }
    close(HFILE);

    open(HPRIVFILE, "< $$PtSelfDir/$$PtConfPrivH")
         or conf_process::Exit("template file $$PtSelfDir/$$PtConfPrivH not existing");
    {
        local $/;
        $hprivfile =<HPRIVFILE>;
    }
    close(HPRIVFILE);

    open(HPUBFILE, "< $$PtSelfDir/$$PtConfPubH")
            or conf_process::Exit("template file $self_store_dir/$$PtConfPubH not existing");
    {
        local $/;
        $hpubfile = <HPUBFILE>;
    }
    close(HPUBFILE);

    open(CFILE, "< $$PtSelfDir/$$PtConfC")
         or conf_process::Exit("template file $$PtSelfDir/$$PtConfC not existing");
    {
        local $/;
        $cfile = <CFILE>;
    }
    close(CFILE);

    open(XMLFILE, "< $$PtSelfDir/$$PtMsrswTempl")
         or conf_process::Exit("template file $$PtSelfDir/$$PtMsrswTempl not existing");
    {
        local $/;
        $msrswfile = <XMLFILE>;
    }
    close(XMLFILE);

    open(PAVALAFILE, "< $$PtSelfDir/$$PtPavalaTempl")
         or conf_process::Exit("template file $$PtSelfDir/$$PtPavalaTempl not existing");
    {
        local $/;
        $pavala_de_file = <PAVALAFILE>;
        $pavala_en_file = $pavala_de_file;
        $pavala_fr_file = $pavala_de_file;
        $pavala_it_file = $pavala_de_file;
    }
    close(PAVALAFILE);

#---------------------------------------------------------------------------------------------------
#
# PRE-PROCESSING OF AVS CONFIGURATION TO ENSURE COMPATIBLE CONFIGURATIONS
#
# All elements defined in the master configuration will be read out and compared with the current
# configuration (@arrayAllAvsElems).
#
# Elements, which are defined in the master configuration for being written back in postdrive
# are located in the current configuration and put into an array (@elem_process_postdrive).
# Additionally for these elements a position-marker is stored so that the elements can be deleted
# from the array.
#
# The same procedure is done for elements, which are defined in the master configuration for not
# being written back in postdrive.
#
# Additionally double elements will be deleted.
#
#---------------------------------------------------------------------------------------------------

    conf_process::Log("# Start AVS configuration script!\n");
    conf_process::Log("# Begin initializing \n");

#---------------------------------------------------------------------------------------------------
# Eliminate double elements in AVS configuration.
#---------------------------------------------------------------------------------------------------

  #---------------------------------------------------------------------------------------------------
  # Put all AVS elements configured in AVS_conf.xml-files into an array.
  #---------------------------------------------------------------------------------------------------

    @arrayAllAvsElems = @{$$PtHash{AVS}->{AVS_ELEMENT}};
    #@arrayAvsCfg  = @{$$PtHash{AVS}->{AVS_ELEMENT}};         #get all AVS elements

    #-----------------------------------------------------------------------------------------------
    # Find double elements in configuration and "delete" them by not pushing them to the array
    # (@arrayAvsCfg)
    #-----------------------------------------------------------------------------------------------
    foreach $name (@arrayAllAvsElems)
    {
        $tmp = $name->{AVS_ELEMENT_NAME}->{content};
        foreach $name2 (@arrayAvsCfg)
        {
            $tmp2 = $name2->{AVS_ELEMENT_NAME}->{content};
            if ($tmp2 eq $tmp)
            {
                $found_double_elem = 1;
                my $double_file = "        - ".$name->{FileRef};
                $double_file .= "\n        - ".$name2->{FileRef};

                $double_comment = "\n   - Adjustment value \"".$tmp2."\" was configured more than one time."
                          ."\n     Double values have been deleted. The element is configured in:" ;

                $double_comment .= "\n$double_file\n";
            }
            $name2->{'Comment'} .= $double_comment;
            $double_comment = "";
        }
        if ($found_double_elem == 0)
        {
            push (@arrayAvsCfg, $name);
        }
        $found_double_elem = 0;
    }

    $tmp = "";
    $tmp2 = "";

    if(defined $$PtHash{AVS}->{AVS_MASTER})
    {

        if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_USE_STRICT_CHECK})
        {
            if(("\U$$PtHash{AVS}->{AVS_MASTER}->{AVS_USE_STRICT_CHECK}->{content}\E" eq "TRUE")||("$$PtHash{AVS}->{AVS_MASTER}->{AVS_USE_STRICT_CHECK}->{content}" eq "1"))
            {
                $use_strict_check = 1;
            }
            elsif(("\U$$PtHash{AVS}->{AVS_MASTER}->{AVS_USE_STRICT_CHECK}->{content}\E" eq "FALSE")||("$$PtHash{AVS}->{AVS_MASTER}->{AVS_USE_STRICT_CHECK}->{content}" eq "0"))
            {
                $use_strict_check = 0;
            }
            else
            {
                $use_strict_check = 1;
            }
        }
        else
        {
            $use_strict_check = 1;
        }

        if ( defined $$PtHash{"AVS"}->{"AVS_MASTER"}->{"AVS_MIGRATION_BLACKLIST"})
        {
            my $dirtystate = 0;
            if ( defined $$PtHash{"AVS"}->{"AVS_MASTER"}->{"AVS_MIGRATION_BLACKLIST"}->{"AVS_ADJVAL_NAME"} )
            {
                # Check if any of the elements are implemented with the old model
                # @elem_blacklist_temp is used to temporarily hold the data
                my @elem_blacklist_temp = @{$$PtHash{"AVS"}->{"AVS_MASTER"}->{"AVS_MIGRATION_BLACKLIST"}->{"AVS_ADJVAL_NAME"}};
               foreach my $temp (@elem_blacklist_temp)
               {
                    my $name =  $temp->{"content"};
                    if ($name ne "")
                    {
                        # If there is any blacklisted element, break the build !
                        $output_string = "Master configuration 'AVS_MIGRATION_BLACKLIST' contains at least one element\n".
                                    "Migration Interfaces for AVS are not supported in this version!\n".
                                    "Please correct your master configuration and remove all Legacy Interfaces from PVER.\n";
                        conf_process::Exit(WhoAmI()."\n".$output_string);
                    }
                }
			    $dirtystate =1;
            }
           else
           {
		       $dirtystate =1;
            }
			if ($dirtystate eq 1)
			{
                # Since there were no blacklisted elements, only give a warning !
                $report_general_info .= "\nTag 'AVS_MIGRATION_BLACKLIST' is present in this configuration run.\n".
            				"Please correct your master configuration and remove all Legacy Interfaces from PVER.\n";
            }
        }

        if(defined $$PtHash{AVS}->{AVS_SHIFTVIEW}->{content})
        {
            $avs_shiftview_state = $$PtHash{AVS}->{AVS_SHIFTVIEW}->{content};
            if ("\U$avs_shiftview_state\E" eq "ENABLED")
            {
                $report_general_info .= "\nShiftView is enabled\n";
            }
            else
            {
                $avs_shiftview_state = "DISABLED";
                $report_general_info .= "\nShiftView is disabled\n";
            }

        }
        else
        {
            $avs_shiftview_state = "DISABLED";
            $report_general_info .= "\nShiftView is disabled\n";
        }
        if(defined $$PtHash{'AVS'}->{'AVS_MCOP_CALL_TREE'}->{'content'})
        {
            $avs_mcop_state = $$PtHash{'AVS'}->{'AVS_MCOP_CALL_TREE'}->{'content'};
            if ("\U$avs_mcop_state\E" ne "DISABLE")
            {
                $avs_mcop_state = "ENABLE";
            }
            else
            {
                $avs_mcop_state = "DISABLE";
            }
        }
        else
        {
            $avs_mcop_state = "ENABLE"; # MCOP call tree is established by default
        }

        if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_SIZE_EEPBLOCK}->{content})
        {
            $blocksize_postdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_SIZE_EEPBLOCK}->{content};

            if ($blocksize_postdrive eq "")
            {
                $master_postdrive_wrong = 1;
            }
            else
            {
                $blocksize_postdrive_default = "CONFIGURED (The actual size may vary due to 32 bit allignment)";
            }

        }
        else
        {
            $master_postdrive_wrong = 1;
        }

        if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_SIZE_EEPBLOCK}->{content})
        {
            $blocksize_nopostdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_SIZE_EEPBLOCK}->{content};

            if ($blocksize_nopostdrive eq "")
            {
                $master_nopostdrive_wrong = 1;
            }
            else
            {
                $blocksize_nopostdrive_default = "CONFIGURED (The actual size may vary due to 32 bit allignment)";
            }
        }
        else
        {
            $master_nopostdrive_wrong = 1;
        }


        if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_ADJVAL_NAME})
        {
            $adjval_post_present = 1;

            @elem_postdrive = @{$$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_ADJVAL_NAME}};

            # Check, if empty elements exist in the master configuration
            $count = 0;
            foreach $name (@elem_postdrive)
            {
                $tmp = $name->{content};
                if($tmp eq "")
                {
                    $postdrive_elem_empty++;
                }
                else
                {
                    push @elem_list , $tmp;
                }
                $count++;
            }

            if($count == $postdrive_elem_empty)
            {
                $adjval_post_present = 0;
            }


            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_MEM_NAME}->{content})
            {
                   $mem_postdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_MEM_NAME}->{content};
            }


            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_SECURITY_LEVEL}->{content})
            {
                   $eep_security_postdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_SECURITY_LEVEL}->{content};
                   $eep_security_postdrive_default = "CONFIGURED";
            }

            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_READ_PERMISSION}->{content})
            {
                   $read_permission_postdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_READ_PERMISSION}->{content};
                   $read_permission_postdrive_default = "CONFIGURED";
            }


            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_WRITE_PERMISSION}->{content})
            {
                   $write_permission_postdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_WRITE_PERMISSION}->{content};
                   $write_permission_postdrive_default = "CONFIGURED";
            }


            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_WRITEBACK_MOMENT}->{content})
            {
                   $writeback_postdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_WRITEBACK_MOMENT}->{content};
                   $writeback_postdrive_default = "CONFIGURED";
            }


            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_ERROR_HEALING}->{content})
            {
                   $eep_error_healing_postdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_ERROR_HEALING}->{content};
                   $eep_error_healing_postdrive_default = "CONFIGURED";
                if("\U$eep_error_healing_postdrive\E" eq "YES")
                {
                        $eep_error_healing_postdrive = "YES";
                }
                else
                {
                        $eep_error_healing_postdrive = "NO";
                }
            }

            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_HISTORY}->{content})
            {
               $eep_history_postdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_HISTORY}->{content};
               $eep_history_postdrive_default = "CONFIGURED";
                if("\U$eep_history_postdrive\E" eq "YES")
                {
                    $eep_history_postdrive = "YES";
                }
                else
                {
                    $eep_history_postdrive = "NO";
                }
            }

            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_MIGRATION}->{content})
            {
               $eep_migration_postdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_MIGRATION}->{content};
               $eep_migration_postdrive_default = "CONFIGURED";
                if("\U$eep_migration_postdrive\E" eq "YES")
                {
                    $eep_migration_postdrive = "YES";
                }
                else
                {
                    $eep_migration_postdrive = "NO";
                }
            }

            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_MIGRATION_VALUES}->{content})
            {
               $eep_migration_postdrive_values = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_POSTDRIVE}->{AVS_EEP_MIGRATION_VALUES}->{content};
               $eep_migration_postdrive_values_default = "CONFIGURED";
            }




            #if all elements in the configuration are empty and the blocksize is empty or "0", than
            #the configuration run will not be aborted. Elements will not be ordered and processed
            #like they appear in the complete configuration hash

            #if the configuration contains empty elements and non-empty ones, configuration run
            #will be aborted --> wrong configuration!
            if(($count > $postdrive_elem_empty) && ($postdrive_elem_empty > 0))
            {
                if(($blocksize_postdrive eq "")||($blocksize_postdrive eq "0"))
                {
                    $output_string = "Master configuration 'AVS_MASTER_POSTDRIVE' contains empty elements\n".
                                    "and blocksize is not specified\n".
                                    "Please correct your master configuration.\n";
                    conf_process::Exit(WhoAmI()."\n".$output_string);
                }
                else
                {
                    $output_string = "Master configuration 'AVS_MASTER_POSTDRIVE' contains empty elements.\n".
                                    "Please correct your master configuration.\n";
                    conf_process::Exit(WhoAmI()."\n".$output_string);
                }
            }
        }

        if(($adjval_post_present == 0) && (($blocksize_postdrive eq "")||($blocksize_postdrive eq "0")))
        {
            $master_postdrive_wrong = 1;
            $report_master .= "\n EMPTY CONFIGURATION FOR 'AVS_MASTER_POSTDRIVE'.\n";
        }

        if ($blocksize_postdrive eq "" or $blocksize_postdrive eq "0")
        {
            $blocksize_postdrive_print = "No Value";
        }
        else
        {
            $blocksize_postdrive_print = $blocksize_postdrive;
        }

        $report_master_properties_pd .= $space."Block Size:                        ".$blocksize_postdrive_print." ($blocksize_postdrive_default)"."\n".
                                        $space."Block Read Permission:             ".$read_permission_postdrive." ($read_permission_postdrive_default)"."\n".
                                        $space."Block Write Permission:            ".$write_permission_postdrive." ($write_permission_postdrive_default)"."\n".
                                        $space."Block Writeback moment:            ".$writeback_postdrive." ($writeback_postdrive_default)"."\n".
                                        $space."Block Error Healing:               ".$eep_error_healing_postdrive." ($eep_error_healing_postdrive_default)"."\n".
                                        $space."Block History:                     ".$eep_history_postdrive." ($eep_history_postdrive_default)"."\n".
                                        $space."Block Security Level:              ".$eep_security_postdrive." ($eep_security_postdrive_default)"."\n".
                                        $space."Block Migration:                   ".$eep_migration_postdrive." ($eep_migration_postdrive_default)"."\n".
                                        $space."Block Migration Value:             ".$eep_migration_postdrive_values." ($eep_migration_postdrive_values_default)"."\n";


        if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_ADJVAL_NAME})
        {

            $adjval_nopost_present = 1;
            @elem_nopostdrive = @{$$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_ADJVAL_NAME}};

            # Check, if empty elements exist in the master configuration
            $count = 0;
            foreach $name (@elem_nopostdrive)
            {
                $tmp = $name->{content};
                if($tmp eq "")
                {
                    $nopostdrive_elem_empty++;
                }
                else
                {
                    push @elem_list , $tmp;
                }
                $count++;
            }
            if($count == $nopostdrive_elem_empty)
            {
                $adjval_nopost_present = 0;
            }



            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_MEM_NAME}->{content})
            {
                $mem_nopostdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_MEM_NAME}->{content};
            }



            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_SECURITY_LEVEL}->{content})
            {
                $eep_security_nopostdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_SECURITY_LEVEL}->{content};
                $eep_security_nopostdrive_default = "CONFIGURED";
            }


            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_WRITE_PERMISSION}->{content})
            {
                $write_permission_nopostdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_WRITE_PERMISSION}->{content};
                $write_permission_nopostdrive_default = "CONFIGURED";
            }

            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_ERROR_HEALING}->{content})
            {
                   $eep_error_healing_nopostdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_ERROR_HEALING}->{content};
                   $eep_error_healing_nopostdrive_default = "CONFIGURED";
                if("\U$eep_error_healing_nopostdrive\E" eq "YES")
                    {
                        $eep_error_healing_nopostdrive = "YES";
                    }
                else
                    {
                        $eep_error_healing_nopostdrive = "NO";
                    }
            }


            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_HISTORY}->{content})
            {
                $eep_history_nopostdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_HISTORY}->{content};
                $eep_history_nopostdrive_default = "CONFIGURED";
                if("\U$eep_history_nopostdrive\E" eq "YES")
                    {
                        $eep_history_nopostdrive = "YES";
                    }
                else
                    {
                        $eep_history_nopostdrive = "NO";
                    }
            }

            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_MIGRATION}->{content})
            {
               $eep_migration_nopostdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_MIGRATION}->{content};
               $eep_migration_nopostdrive_default = "CONFIGURED";
                if("\U$eep_migration_nopostdrive\E" eq "YES")
                {
                    $eep_migration_nopostdrive = "YES";
                }
                else
                {
                    $eep_migration_nopostdrive = "NO";
                }
            }


            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_MIGRATION_VALUES}->{content})
            {
               $eep_migration_nopostdrive_values = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_MIGRATION_VALUES}->{content};
               $eep_migration_nopostdrive_values_default = "CONFIGURED";
            }


            if(defined $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_READ_PERMISSION}->{content})
            {
                $read_permission_nopostdrive = $$PtHash{AVS}->{AVS_MASTER}->{AVS_MASTER_NOPOSTDRIVE}->{AVS_EEP_READ_PERMISSION}->{content};
                $read_permission_nopostdrive_default = "DEFAULT";
            }




            #if all elements in the configuration are empty and the blocksize is empty or "0", than
            #the configuration run will not be aborted. Elements will not be ordered and processed
            #like they appear in the complete configuration hash

            #if the configuration contains empty elements and non-empty ones, configuration run
            #will be aborted --> wrong configuration!
            if(($count > $nopostdrive_elem_empty) && ($nopostdrive_elem_empty > 0))
            {
                if(($blocksize_nopostdrive eq "")||($blocksize_nopostdrive eq "0"))
                {
                    $output_string = "Master configuration 'AVS_MASTER_NOPOSTDRIVE' contains empty elements\n".
                                 "and blocksize is not specified\n".
                                 "Please correct your master configuration.\n";
                    conf_process::Exit(WhoAmI()."\n".$output_string);
                }
                else
                {
                    $output_string = "Master configuration 'AVS_MASTER_NOPOSTDRIVE' contains empty elements.\n".
                                 "Please correct your master configuration.\n";
                    conf_process::Exit(WhoAmI()."\n".$output_string);
                }
            }
        }

        if(($adjval_nopost_present == 0) && (($blocksize_nopostdrive eq "")||($blocksize_nopostdrive eq "0")))
        {
            $master_nopostdrive_wrong = 1;
            $report_master .= "\n EMPTY CONFIGURATION FOR 'AVS_MASTER_NOPOSTDRIVE'.\n";
        }

        if ($blocksize_nopostdrive eq "" or $blocksize_nopostdrive eq "0")
        {
            $blocksize_nopostdrive_print = "No Value";
        }
        else
        {
            $blocksize_nopostdrive_print = $blocksize_nopostdrive;
        }

        $report_master_properties_npd .= $space."Block Size:                        ".$blocksize_nopostdrive_print." ($blocksize_nopostdrive_default)"."\n".
                                         $space."Block Read Permission:             ".$read_permission_nopostdrive." ($read_permission_nopostdrive_default)"."\n".
                                         $space."Block Write Permission:            ".$write_permission_nopostdrive." ($write_permission_nopostdrive_default)"."\n".
                                         $space."Block Error Healing:               ".$eep_error_healing_nopostdrive." ($eep_error_healing_nopostdrive_default)"."\n".
                                         $space."Block History:                     ".$eep_history_nopostdrive." ($eep_history_nopostdrive_default)"."\n".
                                         $space."Block Security Level:              ".$eep_security_nopostdrive." ($eep_security_nopostdrive_default)"."\n".
                                         $space."Block Migration:                   ".$eep_migration_nopostdrive." ($eep_migration_nopostdrive_default)"."\n".
                                         $space."Block Migration Value:             ".$eep_migration_nopostdrive_values." ($eep_migration_nopostdrive_values_default)"."\n";


        #-----------------------------------------------------------------------------------------------
        # PROCESS ELEMENTS IN MASTER_POSTDRIVE
        #
        # Loop through all elements, which are defined in the master configuration and the configured
        # elements and compare the elements. If a master-element was found in the current configuration
        # and is configured properly (WritebackPostdrive == True), the element is pushed to the array
        # @elem_process_postdrive, the dummy-indicator is reseted and a marker is set, which will be
        # used later to delete the element in the array containing all adjustment values.
        #
        # If the element cannot be found, the dummy-indicator will not be reseted and the configuration
        # will be stopped, because nothing can be generated if the master configuration is not met.
        #-----------------------------------------------------------------------------------------------

        if($master_postdrive_wrong == 0)
        {
            $report_master_elements_pd .= "\nConfigured elements under this block in the AVS master configuration:\n";
            foreach $name (@elem_postdrive)
            {
                $count = 0;
                $tmp = $name->{content};
                $report_master_elements_pd .= $space. "- ".$tmp."\n";
                $dummy_indicator = 1;
                foreach $name2 (@arrayAvsCfg)
                {
                    $temp_vf = $name2->{AVS_WRITEBACK_POSTDRIVE}->{content};

                    if($temp_vf eq "0") #adaptation for VF tags
                    {
                        $temp_vf = "FALSE";
                    }

                    elsif($temp_vf eq "1")
                    {
                        $temp_vf = "TRUE";
                    }

                    $tmp2 = $temp_vf;
                    $temp_vf = ""; #Clear variable

                    if($tmp eq $name2->{AVS_ELEMENT_NAME}->{content})
                    {
                        if("\U$tmp2\E" ne "FALSE")
                        {
                            push (@elem_process_postdrive, $name2);
                            push (@elem_marker2, $count);
                            $dummy_indicator = 0;
                        }
                        else
                        {
                            $dummy_indicator = 2;
                        }
                    }
                    $count++;
                }
                if($dummy_indicator == 1)
                {
                    if($use_strict_check == 0)
                    {
                        #-----------------------------------------------------------------------------------
                        # Create log entry, because master configuration is not met.
                        #-----------------------------------------------------------------------------------
                        conf_process::Log("# ".WhoAmI().": Master element \"".$tmp. "\" is not configured. Please add adjustment value to the configuration if necessary.");
                        $report_missing_elements_list .= $space. "- ".$tmp. "\n";
                    }
                    if($use_strict_check == 1)
                    {
                        #-----------------------------------------------------------------------------------
                        # Exit core configuration, because master configuration is not met.
                        #-----------------------------------------------------------------------------------
                        conf_process::Exit(WhoAmI().": Master element \"".$tmp. "\" is not configured. Please add adjustment value to the configuration.");
                    }
                }
                if($dummy_indicator == 2)
                {
                    $output_string = ": Master element ".$tmp. " is located in section \"AVS_MASTER_POSTDRIVE\",\n".
                                     "but the element is configured with \"AVS_WRITEBACK_POSTDRIVE\" = FALSE\n".
                                     "Please correct either the master configuration or the element configuration.";
                    #---------------------------------------------------------------------------------------
                    # Exit Coreproc, because nothing can be generated, if master configuration is not met.
                    #---------------------------------------------------------------------------------------
                    conf_process::Exit(WhoAmI().$output_string);
                }
            }
        }
        else
        {
            $report_master .= "\nAVS Master Configuration for the block \"AvsPostDrive\" is wrong. This can be due to incorrect or missing EEP Block Size and/or AVS elements in the master configuration".
                "\nThe information in the master configuration is not used. Please correct the master configuration!!\n";
        }

        if($master_nopostdrive_wrong == 0)
        {
            $report_master_elements_npd .= "\nConfigured elements under this block in the AVS master configuration:\n";
            $dummy_indicator = 1;
            #-----------------------------------------------------------------------------------------------
            # PROCESS ELEMENTS IN MASTER_NOPOSTDRIVE
            #
            # Same procedure as for elements in Master_Postdrive (see comment above)
            #-----------------------------------------------------------------------------------------------
            foreach $name (@elem_nopostdrive)
            {
                $count = 0;
                $tmp = $name->{content};
                $report_master_elements_npd .= $space. "- ".$tmp."\n";
                $dummy_indicator = 1;
                foreach $name2 (@arrayAvsCfg)
                {
                    $temp_vf = $name2->{AVS_WRITEBACK_POSTDRIVE}->{content};

                    if($temp_vf eq "0")  #modification for VF tags
                    {
                        $temp_vf = "FALSE";
                    }

                    elsif($temp_vf eq "1")
                    {
                        $temp_vf = "TRUE";
                    }

                    $tmp2 = $temp_vf;
                    $temp_vf = ""; #Clear variable

                    if($tmp eq $name2->{AVS_ELEMENT_NAME}->{content})
                    {
                        if("\U$tmp2\E" ne "TRUE")
                        {
                            push (@elem_process_nopostdrive, $name2);
                            push (@elem_marker2, $count);
                            $dummy_indicator = 0;
                        }
                        else
                        {
                            $dummy_indicator = 2;
                        }
                    }
                    $count++;
                }
                if($dummy_indicator == 1)
                {
                    if($use_strict_check == 0)
                    {
                        #-----------------------------------------------------------------------------------
                        # Create log entry, because master configuration is not met.
                        #-----------------------------------------------------------------------------------
                        conf_process::Log("# ".WhoAmI().": Master element \"".$tmp. "\" is not configured. Please add adjustment value to the configuration if necessary.");
                        $report_missing_elements_list .= $space. "- ".$tmp. "\n";
                    }
                    if($use_strict_check == 1)
                    {
                        #-----------------------------------------------------------------------------------
                        # Exit core configuration, because master configuration is not met.
                        #-----------------------------------------------------------------------------------
                        conf_process::Exit(WhoAmI().": Master element \"".$tmp. "\" is not configured. Please add adjustment value to the configuration.");

                    }
                }
                if($dummy_indicator == 2)
                {
                    $output_string = ": Master element ".$tmp. " is located in section \"AVS_MASTER_NOPOSTDRIVE\",\n".
                                     "but the element is configured with \"AVS_WRITEBACK_POSTDRIVE\" = TRUE\n".
                                     "Please correct either the master configuration or the element configuration.";
                    #---------------------------------------------------------------------------------------
                    # Exit Coreproc, because nothing can be generated, if master configuration is not met.
                    #---------------------------------------------------------------------------------------
                    conf_process::Exit(WhoAmI().$output_string);
                }
            }
        }
        else
        {
            $report_master .= "\nAVS Master Configuration for the block \"AvsNoPostDrive\" is wrong. This can be due to incorrect or missing EEP Block Size and/or AVS elements in the master configuration".
                "\nThe information in the master configuration is not used. Please correct the master configuration!!\n";
        }

        @elem_marker = sort {$a <=> $b} @elem_marker2;
        if($debug == 1)
        {
            foreach $name2 (@elem_marker)
            {
                print $name2."\n";
            }
        }
        @arrayAvsCfg_copy  = @arrayAvsCfg;

        #-----------------------------------------------------------------------------------------------
        # Delete elements, which are defined in master configuration and already pushed to an array.
        #-----------------------------------------------------------------------------------------------
        $count = 0;
        foreach $name3 (@elem_marker)
        {
            splice (@arrayAvsCfg_copy,$name3-$count,1);
            $count++;

        }

        #-----------------------------------------------------------------------------------------------
        # Now all the elements, which are configured in addition to the elements defined in the master
        # configuration have to be put in separate arrays, which are later appended to the arrays, which
        # contain the master configuration elements.
        #-----------------------------------------------------------------------------------------------
        $count = 0;
        foreach $name4 (@arrayAvsCfg_copy)
        {
            $writeback_PD_raw = $name4->{AVS_WRITEBACK_POSTDRIVE}->{content};

            if($writeback_PD_raw eq "0")
            {
                $writeback_PD_raw = "FALSE";
            }
            elsif($writeback_PD_raw eq "1")
            {
                $writeback_PD_raw = "TRUE";
            }

            $writeback_PD = "\U$writeback_PD_raw\E";
            $nonVolatile_tmp = $name4->{AVS_NON_VOLATILE}->{content};

            if($nonVolatile_tmp eq "0")    #adaptation for VF tags
            {
                $nonVolatile_tmp = "FALSE";
            }
            elsif($nonVolatile_tmp eq "1")
            {
                $nonVolatile_tmp = "TRUE";
            }

            $nonVolatile = "\U$nonVolatile_tmp\E";

            if($writeback_PD eq "TRUE")
            {
                push (@append_elems_postdrive, $name4);
                $count++;
            }
            elsif (($writeback_PD eq "FALSE") && ($nonVolatile eq "TRUE"))
            {
                push (@append_elems_nopostdrive, $name4);
            }
            else
            {
                push (@elem_avsram, $name4);
            }
        }


        #-----------------------------------------------------------------------------------------------
        # APPEND ARRAYS
        #
        # Sorting: PostDrive, NoPostDrive, Volatile-Elements
        #-----------------------------------------------------------------------------------------------
        @arrayAvsCfg = ();

        $numElemPd = @elem_process_postdrive + @append_elems_postdrive;
        $numElemNoPd = @elem_process_nopostdrive + @append_elems_nopostdrive;


        if($master_postdrive_wrong == 0)
        {
            push (@arrayAvsCfg, @elem_process_postdrive);
        }
        push (@arrayAvsCfg, @append_elems_postdrive);
        if($master_nopostdrive_wrong == 0)
        {
            push (@arrayAvsCfg, @elem_process_nopostdrive);
        }
        push (@arrayAvsCfg, @append_elems_nopostdrive);

        #sort the volatile elements by their element names
        @elem_avsram = sort
        {
            $a->{'AVS_ELEMENT_NAME'}->{'content'} cmp $b->{'AVS_ELEMENT_NAME'}->{'content'};
        }
        @elem_avsram;
        push (@arrayAvsCfg, @elem_avsram);

    #---------------------------------------------------------------------------------------------------
    # Print out arrays for debugging purposes
    #---------------------------------------------------------------------------------------------------
        if ($debug == 1)
        {
            foreach $name5 (@elem_process_postdrive)
            {
               if ($$PtHash{AVS}->{AVS_SYSCONST_INPUT}->{AVS_SYSCONST_VALUE}->{content} == 11)
               {
                print "Dump: " . Dumper($name5);
               }
             print "elem_process_postdrive: ".$name5->{AVS_ELEMENT_NAME}->{content}."\n";
                print "elem_process_postdrive: ".$name5->{AVS_SET_FKT}->{content}."\n";
                print "elem_process_postdrive: ".$name5->{AVS_GET_FKT}->{content}."\n";
                print "elem_process_postdrive: ".$name5->{AVS_STORE_FKT}->{content}."\n";
                print "elem_process_postdrive: ".$name5->{AVS_CALLBACK_GETSTATUS_FKT}->{content}."\n";

               if ($$PtHash{AVS}->{AVS_SYSCONST_INPUT}->{AVS_SYSCONST_VALUE}->{content} == 11)
               {
                print "Dump: " . Dumper($name5);
               }


            }
            foreach $name5 (@elem_process_nopostdrive)
            {
                print "elem_process_nopostdrive: ".$name5->{AVS_ELEMENT_NAME}->{content}."\n";
                print "elem_process_nopostdrive: ".$name5->{AVS_SET_FKT}->{content}."\n";
                print "elem_process_nopostdrive: ".$name5->{AVS_GET_FKT}->{content}."\n";
                print "elem_process_nopostdrive: ".$name5->{AVS_STORE_FKT}->{content}."\n";
                print "elem_process_nopostdrive: ".$name5->{AVS_CALLBACK_GETSTATUS_FKT}->{content}."\n";
            }

            foreach $name5 (@append_elems_postdrive)
            {
             if ($$PtHash{AVS}->{AVS_SYSCONST_INPUT}->{AVS_SYSCONST_VALUE}->{content} == 11)
               {
                print "Dump: " . Dumper($name5);
               }
                print "append_elems_postdrive: ".$name5->{AVS_ELEMENT_NAME}->{content}."\n";
                print "append_elems_postdrive: ".$name5->{AVS_SET_FKT}->{content}."\n";
                print "append_elems_postdrive: ".$name5->{AVS_GET_FKT}->{content}."\n";
                print "append_elems_postdrive: ".$name5->{AVS_STORE_FKT}->{content}."\n";
                print "append_elems_postdrive: ".$name5->{AVS_CALLBACK_GETSTATUS_FKT}->{content}."\n";

               if ($$PtHash{AVS}->{AVS_SYSCONST_INPUT}->{AVS_SYSCONST_VALUE}->{content} == 11)
               {
                print "Dump: " . Dumper($name5);
               }


            }
            foreach $name5 (@append_elems_nopostdrive)
            {
                print "append_elems_nopostdrive: ".$name5->{AVS_ELEMENT_NAME}->{content}."\n";
                print "append_elems_nopostdrive: ".$name5->{AVS_SET_FKT}->{content}."\n";
                print "append_elems_nopostdrive: ".$name5->{AVS_GET_FKT}->{content}."\n";
                print "append_elems_nopostdrive: ".$name5->{AVS_STORE_FKT}->{content}."\n";
                print "append_elems_nopostdrive: ".$name5->{AVS_CALLBACK_GETSTATUS_FKT}->{content}."\n";
            }
            foreach $name5 (@elem_avsram)
            {
                print "elem_avsram: ".$name5->{AVS_ELEMENT_NAME}->{content}."\n";
                print "elem_avsram: ".$name5->{AVS_SET_FKT}->{content}."\n";
                print "elem_avsram: ".$name5->{AVS_GET_FKT}->{content}."\n";
                print "elem_avsram: ".$name5->{AVS_STORE_FKT}->{content}."\n";
                print "elem_avsram: ".$name5->{AVS_CALLBACK_GETSTATUS_FKT}->{content}."\n";
            }
        }
    }
#---------------------------------------------------------------------------------------------------
# No master configuration is existent. Therefore, the AVS configuration will run without master.
#---------------------------------------------------------------------------------------------------
else
{
    $report_master .= "\n WARNING!\n".
                      "\n NO MASTER CONFIGURATION AVAILABLE. IT CAN'T BE GUARANTEED,".
                      "\n THAT THE CONFIGURATION WILL WORK WITHOUT PROBLEMS!\n".
                      "\n PLEASE ADD A MASTER CONFIGURATION AND RE-RUN THE SOFTWARE BUILD:";
    $master_existent = 0;
#    @arrayAvsCfg  = @{$$PtHash{AVS}->{AVS_ELEMENT}};
}
#---------------------------------------------------------------------------------------------------

    my $arrayAvs_AdjValCfgRow = "";

    %hashdata_type = ("bit8"   => "b8",
                      "bit16"  => "b16",
                      "bit32"  => "b32",
                      "uint"   => "u",
                      "uint8"  => "u8",                     #hash used for mapping data types to
                      "uint16" => "u16",                    #values, which should be appended to a
                      "uint32" => "u32",                    #variable name (code convention)
                      "uint64" => "u64",
                      "sint"   => "s",
                      "sint8"  => "s8",
                      "sint16" => "s16",
                      "sint32" => "s32",
                      "sint64" => "s64",
                      "real"   => "r",
                      "real32" => "r32",
                      "real64" => "r64",
                     );

    %hash_const   =  ("BIT8"   => 1,
                      "BIT16"  => 2,
                      "BIT32"  => 4,
                      "UINT"   => 4,
                      "UINT8"  => 1,
                      "UINT16" => 2,
                      "UINT32" => 4,
                      "UINT64" => 8,
                      "SINT"   => 4,
                      "SINT8"  => 1,
                      "SINT16" => 2,
                      "SINT32" => 4,
                      "SINT64" => 8,
                     );

    #Init of EEP_PushElement, which is used for building the AVS part of the EEP Hash (PUSH)
    my $EEP_PushElement_pd =   {
                            'EEP_BLOCK_NAME'    =>  {
                                                        'content' => 'AvsPostDrive',
                                                    },
                            'EEP_BLOCK_ELEMENT' =>  [],
                            };

    my $EEP_PushElement_nopd =   {
                             'EEP_BLOCK_NAME'    =>  {
                                                         'content' => 'AvsNoPostDrive',
                                                     },
                             'EEP_BLOCK_ELEMENT' =>  [],
                            };

    conf_process::Log("...Done initializing. \n");

#---------------------------------------------------------------------------------------------------
#go through all AVS elements and get the configured values
#---------------------------------------------------------------------------------------------------
my $ComDia_AVS = {}; #hash with ComDia content
$ComDia_AVS->{COMDIA_AVS_ELEMENTS} = [];

    foreach $name (@arrayAvsCfg)
    {
        #reset flags
        $direct_access = "FALSE";
        $flag_access = "FALSE";
        $elem_in_master = 0;

        #read out all necessary values from *avs_conf.xml
        $elem_name = $name->{AVS_ELEMENT_NAME}->{content};
        $elem_name_upper = "\U$elem_name\E";

        if(defined $name->{DESC}->{content})
        {
            $desc = $name->{DESC}->{content};
        }

        if(defined $name->{AVS_DATA_TYPE}->{content})
        {
            $dataType_raw = $name->{AVS_DATA_TYPE}->{content};
        }
        else
        {
            $dataType_raw = "uint8";
        }

      #get the data type and change it using the hash %hashdata_type (uint8 -> u8)
        $dataType = $hashdata_type{"\L$dataType_raw\E"};
        $nonVolatile_tmp = $name->{AVS_NON_VOLATILE}->{content};

        if($nonVolatile_tmp eq "0")    #adaptation for VF tags
        {
            $nonVolatile_tmp = "FALSE";
        }
        elsif($nonVolatile_tmp eq "1")
        {
            $nonVolatile_tmp = "TRUE";
        }

        $nonVolatile = "\U$nonVolatile_tmp\E";

        if(defined $name->{AVS_RESERVE_SPACE_FOR_VOLATILE}->{content})
        {
            $space_for_volatile = $name->{AVS_RESERVE_SPACE_FOR_VOLATILE}->{content};

            if(("\U$space_for_volatile\E" eq "FALSE") || ("$space_for_volatile" eq "0"))
            {
                $space_for_volatile = "FALSE";
            }
            else
            {
                $space_for_volatile = "TRUE";
            }
        }
        else
        {
            $space_for_volatile = "TRUE";
        }
        $writeback_PD_raw = $name->{AVS_WRITEBACK_POSTDRIVE}->{content};

        if($writeback_PD_raw eq "0")
        {
            $writeback_PD_raw = "FALSE";
        }
        elsif($writeback_PD_raw eq "1")
        {
            $writeback_PD_raw = "TRUE";
        }

        $writeback_PD = "\U$writeback_PD_raw\E";

        if($nonVolatile eq "FALSE")
        {
          if (defined $name->{AVS_WRITEBACK_POSTDRIVE}->{content})
          {
             $writeback_PD_raw = $name->{AVS_WRITEBACK_POSTDRIVE}->{content};

            if($writeback_PD_raw eq "0")
            {
                $writeback_PD_raw = "FALSE";
            }
            elsif($writeback_PD_raw eq "1")
            {
                $writeback_PD_raw = "TRUE";
            }
            $writeback_PD = "\U$writeback_PD_raw\E";
           }
          else
          {
             $writeback_PD = "FALSE";
          }

        }
        #Check if the non volatile elements are mentioned in the master configuration
        if ($nonVolatile eq "TRUE")
        {
            for ( my $i = 0; $i < @elem_list; $i++)
            {
                if ($elem_name eq $elem_list[$i])
                {
                    #This NONVOLATILE element is defined in the master configuration
                    $elem_in_master = 1;
                    #element is defined in the master configuration. Break out of the for loop
                    last;
                }
            }
            if ( $elem_in_master != 1 )
            {
                #The Non Volatile element is not mentioned in the master configuration. Warn the project
                $name->{'Comment'} .= "\n   - CRITICAL: The NonVolatile element \"$elem_name\" is not mentioned in the AVS master configuration.\n".
                        "    Mention this element in the AVS master configuration to maintain the EEP layout\n";
                $report_missing_master_elements .= "    - $elem_name\n";
                $report_missing_master_elements_count++;
            }
        }

        if(defined $name->{AVS_ARRAY_COLUMN}->{content})
        {
            $column = $name->{AVS_ARRAY_COLUMN}->{content};
        }
        else
        {
            $column = "1";
        }
        if(defined $name->{AVS_ARRAY_ROW}->{content})
        {
            $row = $name->{AVS_ARRAY_ROW}->{content};
        }
        else
        {
            $row = "1";
        }

        $const = $hash_const{"\U$dataType_raw\E"};

        if(defined $name->{AVS_NUM_CTLBYTES}->{content})
        {
            $numCtlBytes = $name->{AVS_NUM_CTLBYTES}->{content};
        }

#------------ Initialization of EEP-Elements -------------------------------------------------------
        if(defined $name->{AVS_FIRSTINIT_VALUES}->{content})
        {
            $firstinitvalues = $name->{AVS_FIRSTINIT_VALUES}->{content};
        }
        if(defined $name->{AVS_REPLACE_LIST}->{content})
        {
            $replacelist = $name->{AVS_REPLACE_LIST}->{content};
        }
        if(defined $name->{AVS_FIRSTINIT_LIST}->{content})
        {
            $firstinitlist = $name->{AVS_FIRSTINIT_LIST}->{content};
        }
#------------ Set-/Get-Funktion specified? ---------------------------------------------------------
        if(defined $name->{AVS_SET_FKT}->{content})
        {
            $setFunction = $name->{AVS_SET_FKT}->{content};
            if("\U$setFunction\E" eq "NULL" && $space_for_volatile eq "FALSE")
            {
                conf_process::Exit(WhoAmI()."- ".$elem_name.": Please define set-function.");
            }

        }
        else
        {
            $setFunction = "";
            if($setFunction eq "" && $space_for_volatile eq "FALSE")
            {
                conf_process::Exit(WhoAmI()."- ".$elem_name.": Please define set-function.");
            }
        }

        if(defined $name->{AVS_GET_FKT}->{content})
        {
            $getFunction = $name->{AVS_GET_FKT}->{content};
            if("\U$getFunction\E" eq "NULL" && $space_for_volatile eq "FALSE")
            {
                conf_process::Exit(WhoAmI()."- ".$elem_name.": Please define get-function.");
            }

        }
        else
        {
            $getFunction = "";
            if($getFunction eq "" && $space_for_volatile eq "FALSE")
            {
                conf_process::Exit(WhoAmI()."- ".$elem_name.": Please define get-function.");
            }
        }

        if(defined $name->{AVS_STORE_FKT}->{content})
        {
            $storeFunction = $name->{AVS_STORE_FKT}->{content};
            if ($storeFunction eq "")
            {
                $storeFunction = "NULL";
            }
        }
        else
        {
            $storeFunction = "NULL";
        }

        if(defined $name->{AVS_CALLBACK_GETSTATUS_FKT}->{content})
        {
            $getStatFunction = $name->{AVS_CALLBACK_GETSTATUS_FKT}->{content};
            if ($getStatFunction eq "")
            {
                $getStatFunction = "NULL";
            }
        }

        else
        {
            $getStatFunction = "NULL";
        }

        if ((defined $name->{AVS_INIT_LABEL}->{content})&& (defined $name->{AVS_INIT_TYPE}->{content}))
        {
            $calVal = $name->{AVS_INIT_LABEL}->{content};
            push (@arPacoinVal, $calVal);
            $calValA = "(const void*)&RP_".$name->{AVS_INIT_LABEL}->{content};
            $calType = $name->{AVS_INIT_TYPE}->{content};
            if (( uc($calType) eq "UINT" ) || ( uc ($calType) eq "SINT" ) || ($hashdata_type{"\L$calType\E"} eq "" ))
            {
                # Crash the build as this data type is not allowed
                conf_process::Exit ( WhoAmI() ."-the datatye $calType is not a valid datatype for a calibration parameter. Please correct the element configuration");
            }

            # Get the number of bytes in the calibration parameter
            my $num_of_bytes = $hash_const{"\U$calType\E"};
            #check if the size of the calibration parameter is the same as the size of the avs element
            if ($num_of_bytes != $const*$row*$column)
            {
                # The sizes are not the same. Give a warning!!
                $name->{'Comment'} .= "\n   - The size of the calibration parameter $calVal is not the same as the AVS element \'$elem_name\'."
            }

            $msrsw_cal_param .=
                $space x 4 . "<SW-CALPRM>\n".
                $space x 5 .    "<LONG-NAME>First Init Label for Adjustment Value</LONG-NAME>\n".
                $space x 5 .    "<SHORT-NAME>$calVal</SHORT-NAME>\n".
                $space x 5 .    "<CATEGORY>VALUE</CATEGORY>\n".
                $space x 5 .    "<SW-DATA-DEF-PROPS>\n".
                $space x 7 .       "<SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>\n".
                $space x 7 .       "<SW-BASE-TYPE-REF>$calType</SW-BASE-TYPE-REF>\n".
                $space x 7 .       "<SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>\n".
                $space x 7 .       "<SW-CODE-SYNTAX-REF>Val_W".$hashdata_type{"\L$calType\E"}."</SW-CODE-SYNTAX-REF>\n".
                $space x 7 .       "<SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>\n".
                $space x 7 .       "<SW-RECORD-LAYOUT-REF>Val_W".$hashdata_type{"\L$calType\E"}."</SW-RECORD-LAYOUT-REF>\n".
                $space x 5 .    "</SW-DATA-DEF-PROPS>\n".
                $space x 4 . "</SW-CALPRM>\n";

            $msrsw_cal_param_ref .= $space x 8 . "<SW-CALPRM-REF>".$calVal."</SW-CALPRM-REF>\n";

            if ("\U$avs_shiftview_state\E" eq "ENABLED")
            {
                $module_shift_name = $name->{Module};
                # Check if the module name mentioned is valid
                if( $module_shift_name =~ /^[A-Za-z][_0-9a-zA-Z]*$/ )
                {
                    $shiftview_count++;
                    push @{ $shiftview_hash{$module_shift_name}}, $calVal; #push the calibration value into the hash with the key as the module name
                }
                else
                {
                    # Invalid Module name.
                    $name->{'Comment'} .= "\n    The configured module name (Software Feature Ref) is invalid for this element.\n".
                                "    Provide a valid module name to enable ShiftView on the generated calibration parameter\n";
                }
            }
        }
        else
        {
            $calVal = "";
            $calValA = "NULL";
            $calType = "";
        }


        if(defined $name->{AVS_ACCESS_TYPE})
        {
            $access_type = $name->{AVS_ACCESS_TYPE}->{content};
            $access_type_upper = "\U$access_type\E";

            if($space_for_volatile eq "FALSE")
            {
                if($access_type_upper eq "DIRECT")
                {
                    $name->{'Comment'} .= "\n   - This volatile adjustment has been configured with\n".
                                "     AVS_RESERVE_SPACE_FOR_VOLATILE = FALSE, so no resources\n".
                                "     will be allocated in Avs RAM. So no DIRECT ACCESS can be used\n"
                              . "     Configuration has been changed automatically to access type NORMAL.";
                }
                if($access_type_upper eq "FLAG")
                {
                    $name->{'Comment'} .= "\n   - This volatile adjustment has been configured with\n".
                                "     AVS_RESERVE_SPACE_FOR_VOLATILE = FALSE, so no resources\n".
                                "     will be allocated in Avs RAM. So no FLAG access can be used\n"
                              . "     Configuration has been changed automatically to access type NORMAL.";
                }

                $access_type_upper = "NORMAL";

            }

            if($access_type_upper eq "DIRECT")
            {
                $direct_access = "TRUE";
            }
            if($access_type_upper eq "FLAG")
            {
                 $flag_access = "TRUE";
            }
            if(($access_type_upper eq "DIRECT")||($access_type_upper eq "FLAG"))
            {
               $setFunction = "NULL";
               $getFunction = "NULL";
               $storeFunction = "NULL";

            }
        }
        else
        {
            $access_type_upper = "NORMAL";
        }
        if(defined $name->{AVS_CALLBACK_FKT}->{content})
        {
            $callback_func = $name->{AVS_CALLBACK_FKT}->{content};
            #$push_os++;
        }
        else
        {
            $callback_func = "NULL";
        }

        if (($callback_func eq "") || ("\L$callback_func\E" eq "null"))
        {
            $callback_func = "NULL";
        }
        else
        {
            $push_os++;
            if(("\U$callback_func\E" ne "NULL") && ($callback_func ne ""))
            {
            	$ext_func_cph_pub .= "extern void ". $callback_func ."(void);\n";
            }
        }

#------------ check Set-/Get-Funktion --------------------------------------------------------------
        if(($setFunction eq "")||($getFunction eq ""))
        {
            conf_process::Exit(WhoAmI()."- ".$elem_name.": Please define both set- and get-function.");
        }
        else
        {
            #put together the string for extern-function-declaration in avs_auto_confpriv.h
            #check, whether the Set- and Get-functions are already defined

            $found = 0;
            foreach $loop (@set)
            {
                 if($loop eq $setFunction)
                 {
                    conf_process::Log("\n# Note for adjustment value \"".$elem_name."\": Module set function in tag <AVS_SET_FKT> already defined.");
                    $found = 1;
                 }
            }
           if(($found == 0) && ("\U$setFunction\E" ne "NULL"))
           {
                 push (@set, $setFunction);
                 $ext_func_cph_pub .= "extern AVS_SetReturn_t ".$setFunction. "(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);\n"
           }

           $found = 0;
           foreach $loop (@get)
           {
                if($loop eq $getFunction)
                {
                   conf_process::Log("\n# Note for adjustment value \"".$elem_name."\": Module get function in tag <AVS_GET_FKT> already defined.");
                   $found = 1;
                }
           }
           if(($found == 0) && ("\U$getFunction\E" ne "NULL"))
           {
                 push (@get, $getFunction);
                 $ext_func_cph_pub .= "extern AVS_GetReturn_t ".$getFunction. "(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);\n"
           }

           $found = 0;
           foreach $loop (@store)
           {
                if($loop eq $storeFunction)
                {
                   conf_process::Log("\n# Note for adjustment value \"".$elem_name."\": Module store function in tag <AVS_STORE_FKT> already defined.");
                   $found = 1;
                }
           }
           if(($found == 0) && ("\U$storeFunction\E" ne "NULL"))
           {
                 push (@store, $storeFunction);
                 $ext_func_cph_pub .= "extern AVS_StoreReturn_t ".$storeFunction. "(uint8* stOrder_u8, AVS_errorReason_t* errorReason);\n"
           }

           $found = 0;
            foreach $loop (@getStat)
            {
               if($loop eq $getStatFunction)
               {
                  conf_process::Log("\n# Note for adjustment value \"".$elem_name."\": Module GetStatus function in tag <AVS_CALLBACK_GETSTATUS_FKT> already defined.");
                  $found = 1;
               }
            }
            if(($found == 0) && ("\U$getStatFunction\E" ne "NULL"))
            {
            push (@getStat, $getStatFunction);
            # GetStatus function is not exported
            $ext_func_cph .= "extern uint ". $getStatFunction. "(void);\n";
            }

            $found = 0;
            foreach $loop (@callback_func_array)
            {
                if($loop eq $callback_func)
                {
                    conf_process::Log("\n# Note for adjustment value \"".$elem_name."\": Module INI function in tag <AVS_CALLBACK_FKT> already defined.");
                    $found = 1;
                }
            }
            if(($found == 0) && ("\U$callback_func\E" ne "NULL"))
            {
               push (@callback_func_array, $callback_func);
            }


       }
#------- Handle Control Bytes ----------------------------------------------------------------------
#
# If Control Bytes have been defined, it has to be checked, that the element has no direct access
# and is non-volatile. According to this, the element cannot be a flag type, because flags are
# always volatile and have direct access.
#---------------------------------------------------------------------------------------------------

        if (($nonVolatile eq "FALSE") && (($numCtlBytes ne "0") && ($numCtlBytes ne "")))
        {
            $numCtlBytes = "0";
            $name->{'Comment'} .= "\n   - Control Bytes have been configured for a volatile adjustment value.\n     If an adjustment value is volatile, no control bytes can be used.\n     Control bytes have been set to 0!";
        }

        if     ((($direct_access eq "TRUE") || ($flag_access eq "TRUE"))
                    && (($numCtlBytes ne "0") && ($numCtlBytes ne "")))
        {
            $numCtlBytes = "0";
            $name->{'Comment'} .= "\n   - Control Bytes have been configured for an element with direct access.\n     If an adjustment value has direct access, no control bytes can be used.\n     Control bytes have been set to 0!";
        }

        if($numCtlBytes eq "")
        {
            $numCtlBytes = "0";
        }


#------ Handle FLAG TYPE  --------------------------------------------------------------------------
#
#  set $nonVolatile = FALSE
#  set Access_type = DIRECT
#  set $writeback_PD = FALSE
#  set $column = 1
#  set $row = 1
#  set $datatype = u8
#  set $const = 1
#---------------------------------------------------------------------------------------------------
        if($flag_access eq "TRUE")
        {
            if($nonVolatile eq "TRUE")
            {
                $nonVolatile = "FALSE";
                $name->{'Comment'} .= "\n   - Adjustment Value has been configured as flag.\n     If an adjustment value is of type \"flag\", it cannot be non-volatile.\n     Element has been set to volatile!";
            }
            $direct_access = "TRUE";
            $writeback_PD = "FALSE";
            $dataType = "u8";
            $dataType_raw = "uint8";
            $const = 1;
            $column = 1;
            $row = 1;
            $report_flag_anz++;
            $report_flag_name .= $elem_name .", \n" . " " x 19;
        }

#------- Handle Firstinit-/Replace-/Defaultvalues for EEP Initialization ---------------------------
#
# If REPLACEVALUES is configured, then copy the values in replacelist to firstinitlist (the values
# configured in firstinitlist will be ignored and an entry in the logfile is created.
# If FIRSTINITVALUES is configured, then use firstinitlist for initialization.
# If DEFAULTVALUES is configured, then set firstinitlist to "0".
#---------------------------------------------------------------------------------------------------

        if("\U$firstinitvalues\E" eq "REPLACEVALUES")
        {
            $firstinitlist_push = $replacelist;
            $value_counter++;
        }
        if("\U$firstinitvalues\E" eq "DEFAULTVALUES")
        {
            if((($row > 1) && ($column > 1)))
            {
                $firstinitlist_push = "{0,},";
                $value_counter++;
            }
            if((($row == 1) && ($column > 1)))
            {
                for($n = 0; $n < $column; $n++)
                {
                    $firstinitlist_push .= "0,";
                }
                chop $firstinitlist_push;
                $value_counter++;
            }

            if((($row == 1) && ($column == 1)))
            {
                $firstinitlist_push = "0";
                $value_counter++;
            }
        }
        if("\U$firstinitvalues\E" eq "FIRSTINITVALUES")
        {
            $firstinitlist_push = $firstinitlist;
            $value_counter++;
        }
        if("\U$firstinitvalues\E" eq "NONE")
        {
            if((($row > 1) && ($column > 1)))
            {
                $firstinitlist_push = "{0,},";
                $value_counter++;
            }
            if((($row == 1) && ($column > 1)))
            {
                for($n = 0; $n < $column; $n++)
                {
                    $firstinitlist_push .= "0,";
                }
                chop $firstinitlist_push;
                $value_counter++;
            }

            if((($row == 1) && ($column == 1)))
            {
                $firstinitlist_push = "0";
                $value_counter++;
            }
            conf_process::Log("\n# Note for adjustment value \"".$elem_name."\": Value \"NONE\" is not allowed in Tag <AVS_FIRSTINITVALUES>. Default values have been used for EEP initialization.");
        }

        if($value_counter == 0)
        {
             if((($row > 1) && ($column > 1)))
            {
                $firstinitlist_push = "{0,},";

            }
            if((($row == 1) && ($column > 1)))
            {
                for($n = 0; $n < $column; $n++)
                {
                    $firstinitlist_push .= "0,";
                }
                chop $firstinitlist_push;

            }

            if((($row == 1) && ($column == 1)))
            {
                $firstinitlist_push = "0";

            }
            conf_process::Log("\n# Note for adjustment value \"".$elem_name."\": Value \"NONE\" is not allowed in Tag <AVS_FIRSTINITVALUES>. Default values have been used for EEP initialization.");
        }
        $value_counter = 0;

        #Append functions with "&" to remove warnings!
        Avs_Create_Callbacks ( $setFunction, \$setFunction_append, "set");
        Avs_Create_Callbacks ( $getFunction, \$getFunction_append, "get");
        Avs_Create_Callbacks ( $storeFunction, \$storeFunction_append, "store");

        if ($getStatFunction ne "NULL")
        {
            $getStatFunction_append = "&".$getStatFunction;
        }
        else
        {
            $getStatFunction_append = $getStatFunction;
        }

		Avs_Create_Callbacks ( $callback_func, \$callback_func_append, "inicallback");

#### VOLATILE OR NON-VOLATILE? WRITEBACK POSTDRIVE OR NOT?  ########################################
#-------CASE 1:Elements are located in EEP-block "AvsPostdrive" or "AvsNoPostdrive" ----------------
        if($nonVolatile eq "TRUE") 
        {
            $report_nvolatile_anz++;
            $report_nvolatile_name .= $elem_name .", \n" . " " x 19;

            #calculate the blocksize for an element
            $bs2 = $const * $row * $column;
            push (@cbuff_size, $bs2);
            push (@greatest_size, $bs2);

            #update report elements and push blocksize
            if ($writeback_PD eq "TRUE")
        	{
        		$report_wbpd_anz++;
            	$report_wbpd_name .= $elem_name .", \n" . " " x 19;
                #push the blocksize to buffer
                if($master_existent == 1)
            	{
              		$block_postdrive_cnt += $bs2;
            	}
        	}
        	else
        	{
        		$report_nwbpd_anz++;
            	$report_nwbpd_name .= $elem_name .", \n" . " " x 19;
                #push the blocksize to buffer
            	if($master_existent == 1)
            	{
              		$block_nopostdrive_cnt += $bs2;
            	}

        	}

            #---------------------------------------------------------------------------------------
            # Calculate gap-bytes for generation of dummy-elements to ensure, that blocksize for
            # EEP is constant
            #---------------------------------------------------------------------------------------

            # Calculate the size of an element in bytes
            $elementsize =  $const * $row * $column;

            # Calculate counter and gapsize to find misaligned gaps
            if ($writeback_PD eq "TRUE")
        	{
            	$gapctr_pd += $elementsize;
            	$gapsize = $const -
                       ($gapctr_pd % $const);
        	}
        	else
        	{
        		$gapctr_nopd += $elementsize;
        		$gapsize = $const -
                       ($gapctr_nopd % $const);
        	}

            # Check if gap bytes must be insered to ensure natural alignment
            # of each single block element
            if ($gapsize != $const)
            {
	            # consider gap element
            	if ($writeback_PD eq "TRUE")
        		{

    	            $gapctr_pd += $gapsize;
                	$reduce_dummy_by_gaps_pd += $gapsize;
        		}
        		else
        		{
                	$gapctr_nopd += $gapsize;
                	$reduce_dummy_by_gaps_nopd += $gapsize;
        		}
            }


	        #put together the first two lines of the configuration table (non-volatile element)
             $Temp .= $space x 2 .$calValA.","."\n".
                      $space x 2 ."NULL,\n".
                      $space x 2 .$getFunction_append . ",\n" .
                      $space x 2 .$setFunction_append . ",\n".
                      $space x 2 .$storeFunction_append . ",\n".
                      $space x 2 .$getStatFunction_append . ",\n".
                      $space x 2 .$callback_func_append.",\n";


			if ($writeback_PD eq "TRUE")
			{
				$TempEepPrefix = "EEP_AVSPOSTDRIVE_";
			}
			else
			{
				$TempEepPrefix = "EEP_AVSNOPOSTDRIVE_";
			}

            if((($row > 1) && ($column > 1)) || (($column > 1) && ($row == 1)))
            {
                #integrate an "A" which indicates that the element is an array
                $define_blockvalues = $space x 2 .$TempEepPrefix.$elem_name_upper.
                        "_A\U$dataType\E";
                $Temp .= $define_blockvalues.",";
            }
            else
            {
                $define_blockvalues = $space x 2 .$TempEepPrefix.$elem_name_upper.
                        "_\U$dataType\E";
                $Temp .= $define_blockvalues.",";
            }

                # Extract the datatype for Cfile
                    $DataType = substr ($dataType, 1);
                    $Temp .= "\n".$space x 2 .$DataType.",";
                    $Temp .= "\n".$space x 2 .$numCtlBytes.",";

        #put together the string for configuration (stCfgAdjVal_b8)
			if ($writeback_PD eq "TRUE")
			{
				$configuration .= "AVS_SAVEINPOSTDRIVE_BIT1 | ";
			}
			$configuration .= "AVS_NONVOLATILE_BIT0";
            if(($direct_access eq "TRUE")&&($flag_access eq "FALSE"))
            {
                $configuration .= " | AVS_DIRECTACCESS_BIT3";
            }


            $typedef_idRow_h .= "    AvsId_" . $elem_name . " = " . ++$o . ",\n";
			push @verbconv, ["AvsId_".$elem_name];


########   Prepare Element Information for PUSH  ###################################################
             $hashEEP_elem = {};
             $hashEEP_elem   =   {
                                 'EEP_ARRAY_COLUMN' => {
                                                        'content' => $column
                                                      },
                                 'EEP_REPLACE_LIST' => {
                                                         'content' => $replacelist
                                                       },
                                 'EEP_ELEMENT_NAME' => {
                                                         'content' => $elem_name
                                                       },
                                 'EEP_FIRSTINIT_LIST' => {
                                                           'content' => $firstinitlist_push
                                                         },
                                 'EEP_ELEMENT_DESC' => {
                                                         'content' => $desc
                                                       },
                                 'EEP_ARRAY_ROW' => {
                                                      'content' => $row
                                                    },
                                 'EEP_DATA_TYPE' => {
                                                      'content' => $dataType_raw
                                                    },

                                 };

             if ($writeback_PD eq "TRUE")
             {
             	push @{$EEP_PushElement_pd->{EEP_BLOCK_ELEMENT}}, $hashEEP_elem;
             	$report_init_eep = $firstinitlist_push;

             	$report_postdrive .= "\n  |   ".$elem_name. " (Size: $bs2 bytes)".
                                     "\n  +----------------------------------";
             }
             else
             {
             	push @{$EEP_PushElement_nopd->{EEP_BLOCK_ELEMENT}}, $hashEEP_elem;
             	$report_init_eep = $firstinitlist_push;

             	$report_nopostdrive .= "\n  |   ".$elem_name. " (Size: $bs2 bytes)".
                                     "\n  +----------------------------------";
             }


        }
#-------CASE 2:Elements are only located in AVS-Ram; no representation in EEP-Ram-------------------
        if(($nonVolatile eq "FALSE") && ($writeback_PD eq "FALSE"))
        {
            $report_volatile_anz++;
            $report_volatile_name .= $elem_name .", \n                   ";


            $bs2 = $const * $row * $column;
            # push (@cbuff_size, $bs2);
            # in this case the blocksize is not pushed to the
            #buffer, because this value is not necessary for
            #calculating the size of the copy-buffer (greatest
            #element held in EEP
            push (@greatest_size, $bs2);


       		#put together the first two lines of the configuration table (volatile element)
            $Temp .= $space x 2 .$calValA.","."\n";

            if($space_for_volatile eq "TRUE")
            {
            	if (($row == 1) && ($column == 1))
            	{
            		if ($dataType eq "u8")
            		{
            			$Temp .= $space x 2 ."&Avs_".$elem_name."_\L$dataType\E,\n";
            		}
            		else
            		{
            			$Temp .= $space x 2 ."(void*)&Avs_".$elem_name."_\L$dataType\E,\n";
            		}
            	}
            	elsif  (($row == 1) && ($column > 1))
            	{
            		if ($dataType eq "u8")
            		{
            			$Temp .= $space x 2 ."Avs_".$elem_name."_a\L$dataType\E,\n";
            		}
            		else
            		{
            			$Temp .= $space x 2 ."(void*)&Avs_".$elem_name."_a\L$dataType\E,\n";
            		}
            	}
            	elsif  (($row > 1) && ($column > 1))
            	{
            		$Temp .= $space x 2 ."(void*)&Avs_".$elem_name."_a\L$dataType\E,\n";
            	}
            	else
            	{
            		conf_process::Exit(WhoAmI().", ".$elem_name.": Wrong AVS configuration! Array_row defined without array_column!");
            	}
            }
            else
            {
            	$Temp .= $space x 2 ."NULL,\n";
            }
            
            $Temp .=    $space x 2 .$getFunction_append . ",\n" .
                        $space x 2 .$setFunction_append . ",\n".
                        $space x 2 .$storeFunction_append . ",\n".
                        $space x 2 .$getStatFunction_append . ",\n".
                        $space x 2 ."NULL".",\n";

            $define_blockvalues = $space x 2 ."0,0,". $bs2;
            $Temp .= $define_blockvalues.",";

            # Extract the datatype for Cfile
            $DataType = substr ($dataType, 1);
            $Temp .= "\n".$space x 2 .$DataType.",";
            $Temp .= "\n".$space x 2 .$numCtlBytes.",";


        #put together the string for configuration (stCfgAdjVal_b8)
            if(($flag_access eq "TRUE")&&($direct_access eq "TRUE"))
            {
                $configuration .= "AVS_FLAG_BIT2|AVS_DIRECTACCESS_BIT3";
            }
            if(($direct_access eq "TRUE")&&($flag_access eq "FALSE"))
            {
                $configuration .= "AVS_DIRECTACCESS_BIT3";
            }
            if(($direct_access eq "FALSE")&&($flag_access eq "FALSE"))
            {
                $configuration = "0";
            }


#---------------------------------------------------------------------------------------------------
# Variable Declaration in avs_auto_conf.c  (for values not stored in EEP-RAM)
#---------------------------------------------------------------------------------------------------
            if(($row == 1) && ($column == 1))
            {
                $Temp2 .= " = 0";
                $Temp3 .= "";
            }

            if(($column > 1) && ($row == 1))
            {
                $Temp2 .= "[". $column . "] = {";
                $Temp3 .= "[". $column . "]";

                #initialize 1-dim array with 0
                for ($i=0; $i<$column; $i++)
                {
                    if($i == ($column-1))
                    {
                        $Temp2 .= "0}";   #\n entfernt
                    }
                    else
                    {
                        $Temp2 .= "0,";
                    }
                }

            }

            if(($row > 1) && ($column > 1))
            {
                $Temp2 .= "[". $row . "]"."[". $column ."] = \n"."{\n";
                $Temp3 .= "[". $row . "]"."[". $column ."]";

                #initialize 2-dim array with 0
                for($i=0; $i<$row; $i++)
                {
                    $Temp2 .= $space ."{";
                    for($j=0; $j<($column-1); $j++)
                    {
                        $Temp2 .= "0,";
                    }
                    if($i == ($row-1))
                    {
                        $Temp2 .= "0}\n"."}";
                    }
                    else
                    {
                        $Temp2 .= "0},\n";
                    }
                }

            }

            if(($column == 1) && ($row > 1))
            {
                conf_process::Exit(WhoAmI().", ".$elem_name.": Wrong AVS configuration! Array_row defined
                                               without array_column!");
            }

        #if an element is volatile, it has to be defined in the .c-file, so a string for
        #definition is concatenated here
            #integrate an "A" which indicates that the element is an array
            if($space_for_volatile eq "TRUE")
            {
                if((($row > 1) && ($column > 1)) || (($row == 1) && ($column > 1)))
                {
                    $VariableRow  .= "\L$dataType_raw\E".
                                " ". "Avs_".$elem_name."_a\L$dataType\E" . $Temp2 .
                                ";\n";
                }
                else
                {
                    $VariableRow  .= "\L$dataType_raw\E".
                                " ". "Avs_".$elem_name."_\L$dataType\E" . $Temp2 .
                                ";\n";
                }
            }
            else
            {
                $VariableRow .= "";
            }

#-------THE FOLLOWING COMMANDS BELONG TO THE GENERATION OF THE HEADER FILE--------------------------

            #generate the #define's using the function "GetCDefine" in conf_process. therefore it
            #is necessary to push the values needed for the #define into the array @data

			$typedef_idRow_h .= "    AvsId_" . $elem_name . " = " . ++$o . ",\n";
            #add element to verbal conversion array
			push @verbconv, ["AvsId_".$elem_name];

            #integrate an "A" which indicates that the element is an array
            if($space_for_volatile eq "TRUE")
            {
                if((($row > 1) && ($column > 1)) || (($row == 1) && ($column > 1)))
                {
                    push @data, ["AVS_"."\U$elem_name\E"."_A\U$dataType\E",
                                 "Avs_". $elem_name."_"."a\L$dataType\E\n"];
                    $extern_varRow_h .= "extern \L$dataType_raw\E ".
                                        "Avs_".$elem_name . "_a\L$dataType\E". $Temp3.";\n";
                 }
                else
                {
                    push @data, ["AVS_"."\U$elem_name\E"."_\U$dataType\E",
                                 "Avs_". $elem_name."_"."\L$dataType\E\n"];
                    $extern_varRow_h .= "extern \L$dataType_raw\E ".
                                        "Avs_".$elem_name . "_\L$dataType\E". $Temp3.";\n";
                }
            }
            else
            {
                #nothing to be done here
            }

        }


#-------CASE 3:-------------------------------------------------------------------------------------
        if(($nonVolatile eq "FALSE") && ($writeback_PD eq "TRUE"))
        {
            conf_process::Exit(WhoAmI().": Wrong configuration! Element cannot be volatile and written back
                                    in postdrive!");
        }
#---------------------------------------------------------------------------------------------------
        #read out all necessary values for generation of the c-file from the *conf.xml

        $structureRow  = $Temp. "\n" .
                         $space x 2 .$configuration.",\n";

        $Temp = "";                                                 #clear the temp-strings
        $Temp2 = "";
        $Temp3 = "";
        $replacelist = "";
        $firstinitlist_push = "";
        $configuration = "";                                        #clear configuration string


        #put information needed for configuration tabel to an array
        push @arrayAvs_AdjValCfgRow, {AVS_ADJVALCFGROW  => "$structureRow"};



#<Report>:------------------------------------------------------------------------------------------
        $report_elem_count++;

        if ($name->{'Comment'} eq "")
        {
            $name->{'Comment'} = "\n   none";
        }
        if(($nonVolatile eq "FALSE") && ($writeback_PD eq "FALSE"))
        {
            $report_init_eep = "not applicable";
        }
        $module_name = ($name->{'Module'});
        if ($module_name ne "")
        {
            $module_name = ($name->{'Module'});
        }
        else
        {
            $module_name = "The Module name ( <SW-FEATURE-REF> tag ) is empty in the configured file";
        }

        $report_elem_detail .= "Adjustment value: ".$elem_name."\n".
                               "--------------------------------------------------------------------\n".
                               "   ID (value for this configuration run): "."AvsId_".$elem_name
                                                                        ." (".$o.")\n".
                               "   Adjustment value of type \"flag\":       "."\L$flag_access\E\n".
                               "   First Init Label:                      ".$calVal."\n".
                               "   Is element non-volatile?:              "."\L$nonVolatile\E\n".
                               "   Writeback Postdrive?:                  "."\L$writeback_PD\E\n".
                               "   Module set function:                   ".$setFunction."\n".
                               "   Module get function:                   ".$getFunction."\n".
                               "   Module store function:                 ".$storeFunction."\n".
                               "   Module getStatus function:             ".$getStatFunction."\n".
                               "   Module callback function:              ".$callback_func."\n".
                               "   Data type:                             "."\U$dataType_raw\E\n".
                               "   Blocksize:                             ".$bs2."\n".
                               "   Number of control bytes:               ".$numCtlBytes."\n".
                               "   Initialisationvalues for EEP:          ".$report_init_eep."\n".
                               '   Number of freeze special data:         '. getFreezeSdNum($PtHash, $elem_name) . "\n\n".
                               "   REMARKS: ".$name->{'Comment'}."\n\n".
                               "   File reference:                        ".$name->{FileRef}."\n".
                               "   Module reference:                      ".$module_name."\n".
                               "\n";


        $report_vol_over   = "Adjustment values: ". $report_volatile_name."\n";
        $report_nvol_over  = "Adjustment values: ". $report_nvolatile_name."\n";
        $report_wbpd_over  = "Adjustment values: ". $report_wbpd_name."\n";
        $report_nwbpd_over = "Adjustment values: ". $report_nwbpd_name."\n";
        $report_flag_over  = "Adjustment values: ". $report_flag_name."\n";
#</Report>------------------------------------------------------------------------------------------

#<Core Export>:-------------------------------------------------------------------------------------
         if(defined $name->{AVS_CODING}->{content})
         {
            $export_coding = $name->{AVS_CODING}->{content};
         }
         else
         {
            $export_coding = "DEFAULT_CODING";
         }
         if((length $export_coding)>64)
         {
            substr ($export_coding,64) = "";                           #coding should only have 64
                                                                    #characters, so the rest will
                                                                    #be cut off
         }

         $export_shortname = $elem_name;
         $export_desc = $desc;
         $export_length = $bs2 + $numCtlBytes;

#---------------------------update Set/Get-Function state to CORE EXPORT FILE-----------------------
        if("\U$getFunction\E" ne "NULL" )
        {
            $get_state = "YES";
        }
        else
        {
            $get_state = "NO";
        }

        if("\U$setFunction\E" ne "NULL" )
        {
            $set_state = "YES";
        }
        else
        {
            $set_state = "NO";
        }


        $export_content  .= $space x 3 . "<CFGEXP_AVS>\n".
                            $space x 4 . "<CFGEXP_AVS_ID>".$k. "</CFGEXP_AVS_ID>\n".
                            $space x 4 . "<CFGEXP_AVS_CODING>".$export_coding. "</CFGEXP_AVS_CODING>\n".
                            $space x 4 . "<CFGEXP_AVS_SHORTNAME>".$export_shortname.
                            "</CFGEXP_AVS_SHORTNAME>\n".
                            $space x 4 . "<CFGEXP_AVS_DESC>".$export_desc.
                            "</CFGEXP_AVS_DESC>\n".
                            $space x 4 . "<CFGEXP_AVS_GET_FKT>".$get_state.
                            "</CFGEXP_AVS_GET_FKT>\n".
                            $space x 4 . "<CFGEXP_AVS_SET_FKT>".$set_state.
                            "</CFGEXP_AVS_SET_FKT>\n".
                            $space x 4 . "<CFGEXP_AVS_LENGTH>".$export_length.
                            "</CFGEXP_AVS_LENGTH>\n".
                            $space x 3 . "</CFGEXP_AVS>\n";

        #ComDia_AVS part
        my $href_comdia = {};
        $href_comdia->{COMDIA_AVS_NAME}->{content} = $elem_name;
        $href_comdia->{COMDIA_AVS_EXPORT}->{CFGEXP_AVS_ID}->{content}          = $k;
        $href_comdia->{COMDIA_AVS_EXPORT}->{CFGEXP_AVS_CODING}->{content}      = $export_coding;
        $href_comdia->{COMDIA_AVS_EXPORT}->{CFGEXP_AVS_SHORTNAME}->{content}   = $export_shortname;
        $href_comdia->{COMDIA_AVS_EXPORT}->{CFGEXP_AVS_DESC}->{content}        = $export_desc;
        $href_comdia->{COMDIA_AVS_EXPORT}->{CFGEXP_AVS_GET_FKT}->{content}     = $get_state;
        $href_comdia->{COMDIA_AVS_EXPORT}->{CFGEXP_AVS_SET_FKT}->{content}     = $set_state;
        $href_comdia->{COMDIA_AVS_EXPORT}->{CFGEXP_AVS_LENGTH}->{content}      = $export_length;


        my $href = getFreezeSdCaption($PtHash, $elem_name);
        if(defined $href)
        {
            $href_comdia->{COMDIA_AVS_FREEZE}->{content} = $href;
        }

        push @{$ComDia_AVS->{COMDIA_AVS_ELEMENTS}}, $href_comdia;

#</Core Export>:------------------------------------------------------------------------------------

        $numCtlBytes = "";

    } #-----  End of "for"-loop --> End of element processing --------------------------------------

    #push ComDia_AVS an conf_process
    if (conf_process::IsModuleExistent('ComDia_AVS'))
    {
        conf_process::Push( WhoAmI(), ['ComDia_AVS', 'COMDIA_AVS_ELEMENTS'], $ComDia_AVS->{COMDIA_AVS_ELEMENTS} );
    }

    # check if FREEZE elements have non-existing corresponding AVS_ELEMENTS
    $report_elem_detail = checkFreezes($PtHash, \@arrayAvsCfg, $report_elem_detail);
    checkDoubleSdCaption($PtHash);
    checkMultipleFreezes($PtHash);
    checkIncompleteSD($PtHash);

#---------------------------------------------------------------------------------------------------
# Only process pushing dummy elements to EEP, if master configuration is available.
#---------------------------------------------------------------------------------------------------
  if($master_existent == 1)
  {
    my  $numDummys;
    my  $numGaps    =   $reduce_dummy_by_gaps_pd;
    my  $numBytesEl =   $block_postdrive_cnt;
    my  $numMax     =   $blocksize_postdrive;
    my  $newLength  =   $blocksize_postdrive;

    if($master_postdrive_wrong == 0)
    {

        $numDummys = $numMax - $numBytesEl - $numGaps;

        if($numDummys < 0)
        {
            #Block zu klein - Abbruch
            conf_process::Exit(WhoAmI()." Configuration aborted: Blocksize " .
                                        "(including Gap- and Fillbytes) for AvsPostdrive " .
                                        "exceeded configured size by ". ($numDummys * -1) .
                                        " byte(s). " .
                                        "\nPlease correct master configuration at " .
                                        "AVS_SIZE_EEPBLOCK and re-run software build.");

        }

        $fillbytes_pd = 4 - ($numMax % 4);

        if($fillbytes_pd != 4)
        {
            $newLength = $numMax + $fillbytes_pd;
            $numDummys += $fillbytes_pd;
        }

     #------- Configuration of Dummy-Elements for EEP ---------------------------------------------#

        $dataType_raw = "uint8";
        $column =  $numDummys;
        $elem_name = "DummyElement";
        if($column > 1)
        {
            $replacelist = "0,";
            $firstinitlist_push = "0,";
        }
        else
        {
            $replacelist = "0";
            $firstinitlist_push = "0";
        }
        $desc = "Element is used to ensure constant block size.";
        $row = 1;
     #---------------------------------------------------------------------------------------------#

    }



#-------- Add dummy element to block "AvsPostDrive" -----------------------------------------------#
    if(($column > 0) && ($master_postdrive_wrong == 0))
    {
        $hashEEP_elem = {};
        $hashEEP_elem   =   {
                            'EEP_ARRAY_COLUMN' => {
                                                   'content' => $column
                                                 },
                            'EEP_REPLACE_LIST' => {
                                                    'content' => $replacelist
                                                  },
                            'EEP_ELEMENT_NAME' => {
                                                    'content' => $elem_name
                                                  },
                            'EEP_FIRSTINIT_LIST' => {
                                                      'content' => $firstinitlist_push
                                                    },
                            'EEP_ELEMENT_DESC' => {
                                                    'content' => $desc
                                                  },
                            'EEP_ARRAY_ROW' => {
                                                 'content' => $row
                                               },
                            'EEP_DATA_TYPE' => {
                                                 'content' => $dataType_raw
                                               },

                            };
        push @{$EEP_PushElement_pd->{EEP_BLOCK_ELEMENT}}, $hashEEP_elem;
        $report_postdrive .= "\n  |   ".$elem_name."  (Size: ".$column." bytes)".
                             "\n  +----------------------------------";
    }

    if(($fillbytes_pd != 4) && ($master_postdrive_wrong == 0))
    {
        $report_postdrive .= "\n\n Size of Block \"AvsPostDrive\" has been enlarged by $fillbytes_pd Byte(s) to $newLength bytes\n".
                               " in order to ensure 32-bit alignment."
    }

#-------- Add dummy element to block "AvsNoPostDrive" ---------------------------------------------#

    if($master_nopostdrive_wrong == 0)
    {

        $numGaps    =   $reduce_dummy_by_gaps_nopd;
        $numBytesEl =   $block_nopostdrive_cnt;
        $numMax     =   $blocksize_nopostdrive;
        $newLength  =   $blocksize_nopostdrive;

        $numDummys = $numMax - $numBytesEl - $numGaps;

        if($numDummys < 0)
        {
            #Block zu klein - Abbruch
            conf_process::Exit(WhoAmI()." Configuration aborted: Blocksize " .
                                        "(including Gap- and Fillbytes) for AvsNoPostDrive " .
                                        "exceeded configured size by ". ($numDummys * -1) .
                                        " byte(s). " .
                                        "\nPlease correct master configuration at " .
                                        "AVS_SIZE_EEPBLOCK and re-run software build.");

        }

        $fillbytes_nopd = 4 - ($numMax % 4);

        if($fillbytes_nopd != 4)
        {
            $newLength = $numMax + $fillbytes_nopd;
            $numDummys += $fillbytes_nopd;
        }

     #-------- Configuration of Dummy-Elements for EEP --------------------------------------------#
        $dataType_raw = "uint8";
        $column =  $numDummys;
        $elem_name = "DummyElement";
        if($column > 1)
        {
            $replacelist = "0,";
            $firstinitlist_push = "0,";
        }
        else
        {
            $replacelist = "0";
            $firstinitlist_push = "0";
        }
        $desc = "Element is used to ensure constant block size.";
        $row = 1;

    }

    if(($column > 0) && ($master_nopostdrive_wrong == 0))
    {
        $hashEEP_elem = {};
        $hashEEP_elem   =   {
                             'EEP_ARRAY_COLUMN' => {
                                                    'content' => $column
                                                  },
                             'EEP_REPLACE_LIST' => {
                                                     'content' => $replacelist
                                                   },
                             'EEP_ELEMENT_NAME' => {
                                                     'content' => $elem_name
                                                   },
                             'EEP_FIRSTINIT_LIST' => {
                                                       'content' => $firstinitlist_push
                                                     },
                             'EEP_ELEMENT_DESC' => {
                                                     'content' => $desc
                                                   },
                             'EEP_ARRAY_ROW' => {
                                                  'content' => $row
                                                },
                             'EEP_DATA_TYPE' => {
                                                  'content' => $dataType_raw
                                                },
                             };
        push @{$EEP_PushElement_nopd->{EEP_BLOCK_ELEMENT}}, $hashEEP_elem;
        $report_nopostdrive .= "\n  |   ".$elem_name."  (Size: ".$column." bytes)".
                               "\n  +----------------------------------";
    }

    if(($fillbytes_nopd != 4) && ($master_nopostdrive_wrong == 0))
    {
        $report_nopostdrive .= "\n\n Size of Block \"AvsNoPostDrive\" has been enlarged by $fillbytes_nopd Byte(s) to $newLength Bytes\n".
                               " in order to ensure 32-bit alignment."
    }
 }

#######  Pushing to EEP_BLOCK_PROPERTIES  ##########################################################
###########  Block 1: AvsPostDrive   ###############################################################
        $hashEEPblock_prop = {};

        $hashEEPblock_prop   =   {
                                 'EEP_BLOCK_NAME' => {
                                                         'content' => 'AvsPostDrive'
                                                     },
                                 'EEP_BLOCK_DESC' => {
                                                         'content' => 'Adjustment values which must be saved in PostDrive'
                                                     },


                                 'EEP_MEM_NAME' =>   {
                                                         'content' => $mem_postdrive
                                                     },

                                 'EEP_ERROR_HEALING' => {
                                                            'content' => $eep_error_healing_postdrive
                                                        },

                     'EEP_SECURITY_LEVEL' => {
                                                             'content' => $eep_security_postdrive
                                                         },
                                 'EEP_READ_PERMISSION' => {
                                                              'content' => $read_permission_postdrive
                                                          },
                                 'EEP_WRITE_PERMISSION' => {
                                                                'content' => $write_permission_postdrive
                                                           },
                                 'EEP_ENCRYPTION_FUNC' => {
                                                              'content' => ''
                                                          },
                                 'EEP_RAM' => {
                                                  'EEP_BLOCK_IN_RAM' => {
                                                                           'content' => 'YES'
                                                                        },


                                                  'EEP_WRITEBACK_MOMENT' => {
                                                                                'content' => $writeback_postdrive
                                                                            },
                            'EEP_CHECKSUM' => {
                                                                        'content' => 'NO'
                                                                    },
                                                  'EEP_PREDRIVE_SAVING' => {
                                                                                'content' => 'NO'
                                                                            }
                                              },
                                 'EEP_INITS' => {
                                                   'EEP_MIGRATION_VALUES' => {
                                                                                   'content' => $eep_migration_postdrive_values
                                                                                },
                                                   'EEP_MIGRATION' => {
                                                                             'content' => $eep_migration_postdrive
                                                                         },
                                                   'EEP_HISTORY' => {
                                                                       'content' => $eep_history_postdrive
                                                                    },
                                                   'EEP_FIRSTINIT_VALUES' => {
                                                                                'content' => 'FIRSTINITVALUES'
                                                                             },
                                                   'EEP_CALLBACK_FUNC' => {
                                                                                'content' => 'Avs_EepInitValue_AvsPostDrive'
                                                                             }
                                                 }
                                 };


        pop @array ;
        push @array, $hashEEPblock_prop ;


####### PUSH ELEMENTS TO EEP, BLOCK "AVSPOSTDRIVE"  ################################################
    if (($report_wbpd_anz != 0) || (($blocksize_postdrive ne "") && ($blocksize_postdrive ne "0")))
        {
            # IsModuleExistent check removed as part of MDG1 adaptation. This check was already not present
            # for AVSNoPostDrive.
            conf_process::Push( WhoAmI(), ["EEP", "EEP_BLOCK_PROPERTIES" ], \@array );
            conf_process::Push( WhoAmI(), ["EEP", "EEP_BLOCK_CONTENTS" ], [$EEP_PushElement_pd] );
        }
    else
        {
            $report_block_create_postdrive.="\nAVSPostDrive block is NOT created in the EEP as PostDrive elements are not present and Block Size is not mentioned for the PostDrive Block in the AVS Master Configuration.\n";
        }

####### PUSH BLOCK 2: AVSNOPOSTDRIVE TO EEP  #######################################################
         $hashEEPblock_prop   =   {
                                 'EEP_BLOCK_NAME' => {
                                                         'content' => 'AvsNoPostDrive'
                                                     },
                                 'EEP_BLOCK_DESC' => {
                                                         'content' => 'Adjustment values which need not to be saved in PostDrive'
                                                     },
                     'EEP_MEM_NAME' =>   {
                                                         'content' => $mem_nopostdrive
                                                     },
                      'EEP_SECURITY_LEVEL' => {
                                                             'content' => $eep_security_nopostdrive
                                                         },
                                 'EEP_READ_PERMISSION' => {
                                                              'content' => $read_permission_nopostdrive
                                                          },
                                 'EEP_WRITE_PERMISSION' => {
                                                                'content' => $write_permission_nopostdrive
                                                           },
                                 'EEP_ENCRYPTION_FUNC' => {
                                                              'content' => ''
                                                          },

                                 'EEP_ERROR_HEALING' => {
                                                            'content' => $eep_error_healing_nopostdrive
                                                        },
                                 'EEP_RAM' => {
                                                  'EEP_BLOCK_IN_RAM' => {
                                                                           'content' => 'YES'
                                                                        },
                                                  'EEP_WRITEBACK_MOMENT' => {
                                                                                'content' => "NEVER"
                                                                            },
                                                  'EEP_CHECKSUM' => {
                                                                        'content' => 'NO'
                                                                    },
                                                  'EEP_PREDRIVE_SAVING' => {
                                                                                'content' => 'NO'
                                                                            }
                                              },
                                 'EEP_INITS' => {
                                                   'EEP_MIGRATION_VALUES' => {
                                                                                   'content' => $eep_migration_nopostdrive_values
                                                                                },
                                                   'EEP_MIGRATION' => {
                                                                             'content' => $eep_migration_nopostdrive
                                                                         },
                                                   'EEP_HISTORY' => {
                                                                       'content' => $eep_history_nopostdrive
                                                                    },
                                                   'EEP_FIRSTINIT_VALUES' => {
                                                                                'content' => 'FIRSTINITVALUES'
                                                                             },
                                                   'EEP_CALLBACK_FUNC' => {
                                                                                'content' => 'Avs_EepInitValue_AvsNoPostDrive'
                                                                             }
                                                }
                                 };

        pop @array ;
        push @array, $hashEEPblock_prop;


####### PUSH ELEMENTS TO EEP, BLOCK "AVSNOPOSTDRIVE" ##############################################
    if (($report_nwbpd_anz != 0) || (($blocksize_nopostdrive ne "") && ($blocksize_nopostdrive ne "0")))
        {
            conf_process::Push( WhoAmI(), ["EEP", "EEP_BLOCK_PROPERTIES" ], \@array );
            conf_process::Push( WhoAmI(), ["EEP", "EEP_BLOCK_CONTENTS" ], [$EEP_PushElement_nopd] );
        }
    else
        {
            $report_block_create_nopostdrive.="\nAVSNoPostDrive block is NOT created in the EEP as NoPostDrive elements are not present and Block Size is not mentioned for the NoPostDrive Block in the AVS Master Configuration.\n";
        }
#######  END of Pushing to EEP_BLOCK_PROPERTIES  ###################################################

###### DUMP EEP-HASH FOR DEBUGGING PURPOSES ########################################################
    $tmp = conf_process::Pop("EEP");
    conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_eep_2", "EEP");
####################################################################################################

    #get the greatest element of the configured non-volatile elements and write this value
    #as size of the copy buffer
    $cbuff_size = @cbuff_size;

    $greater = $cbuff_size[0];
    for($m=0; $m<$cbuff_size; $m++)
    {
        if($cbuff_size[$m]>$greater)
        {
            $greater = $cbuff_size[$m];
        }
    }

    #get the greatest element of all configured elements and write this value
    #for creation of a #define
    $greatest_size_cnt = @greatest_size;

    $greatest_size = $greatest_size[0];
    for($m=0; $m<$greatest_size_cnt; $m++)
    {
        if($greatest_size[$m]>$greatest_size)
        {
            $greatest_size = $greatest_size[$m];
        }
    }

#---------------------------------------------------------------------------------------------------
# GENERATION OF #DEFINES USING conf_process::GetCDefine
#---------------------------------------------------------------------------------------------------

    #EEP call function required

    if (($report_wbpd_anz != 0) || (($blocksize_postdrive ne "") && ($blocksize_postdrive ne "0")))
    {
        push @data_pd, ["EEP_POSTDRIVE_REQUIRED", "TRUE"];
    }
    else
    {
         push @data_pd, ["EEP_POSTDRIVE_REQUIRED", "FALSE"];
    }

    push (@defines_pd, conf_process::GetCDefine("EEP postdrive callback required", \@header, \@data_pd));
    $defines2 = @defines_pd;
    if ($defines2 != 0)
    {
        foreach $name2 (@defines_pd)
        {
            $max_size_h .= $name2 ."\n";
        }
    }


    if (($report_nwbpd_anz != 0) || (($blocksize_nopostdrive ne "") && ($blocksize_nopostdrive ne "0")))
     {
        push @data_npd, ["EEP_NOPOSTDRIVE_REQUIRED", "TRUE"];
     }
     else
    {
        push @data_npd, ["EEP_NOPOSTDRIVE_REQUIRED", "FALSE"];
    }

    push (@defines_npd, conf_process::GetCDefine("EEP nopostdrive callback required", \@header, \@data_npd));
    $defines2 = @defines_npd;
    if ($defines2 != 0)
    {
        foreach $name2 (@defines_npd)
        {
            $max_size_h .= $name2 ."\n";
        }
    }

    #generate a #define for the avs_proc_ini function
    if($push_os > 0)
    {
        push @data_proc_ini, ["AVS_INI_PROC_REQUIRED", "TRUE"];
    }
    else
    {
        push @data_proc_ini, ["AVS_INI_PROC_REQUIRED", "FALSE"];
    }

    push (@defines_proc_ini, conf_process::GetCDefine("AVS Proc Ini required", \@header, \@data_proc_ini));
    $defines2 = @defines_proc_ini;
    if ($defines2 != 0)
    {
        foreach $name2 (@defines_proc_ini)
        {
            $max_size_h .= $name2 ."\n";
        }
    }

    #generate the #define for maximum size of adjval
    push @data2, ["AVS_ADJVALSIZEMAX_U8", $greatest_size];

    push (@defines2, conf_process::GetCDefine("Maximum size of adjustment values", \@header, \@data2));
    $defines2 = @defines2;
    if ($defines2 != 0)
    {
        foreach $name2 (@defines2)
        {
            $max_size_h .= $name2 ."\n";
        }
    }


# Generation of extern declarations for callback functions

    foreach my $loopInc (keys %{$callback_hash})
    {
        $ext_callback .= $callback_hash->{$loopInc};      # accesses the value to the hashkey stored
                                                        # in $loopInc
    }

#---------------------------------------------------------------------------------------------------
# BEGIN: Generate Verbal Conversion
#---------------------------------------------------------------------------------------------------
   my $cnt_verbal = 0;

    foreach $name (@verbconv)
    {
        $cnt_verbal++;
        $msrsw_compu_scales .=
                      $space x 6 . "<SW-COMPU-SCALE>\n".
                      $space x 7 . "<LOWER-LIMIT INTERVAL-TYPE=\"CLOSED\">". $cnt_verbal ."</LOWER-LIMIT>\n".
                      $space x 7 . "<UPPER-LIMIT INTERVAL-TYPE=\"CLOSED\">". $cnt_verbal ."</UPPER-LIMIT>\n".
                      $space x 7 . "<SW-COMPU-CONST>\n".
                      $space x 8 . "<VT>" . @{$name}[0] . "</VT>\n".
                      $space x 7 . "</SW-COMPU-CONST>\n".
                      $space x 6 . "</SW-COMPU-SCALE>\n";
    }

#---------------------------------------------------------------------------------------------------
# END: Generate Verbal Conversion
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# BEGIN: Generate System Constant: Number of configured elements
#---------------------------------------------------------------------------------------------------
    $msrsw_sys_const .=
        $space x 4 . "<SW-SYSTEMCONST ID=\"RBAVS_NUMADJVAL\">\n".
        $space x 5 .    "<LONG-NAME>Number of configured Adjustment Values</LONG-NAME>\n".
        $space x 5 .    "<SHORT-NAME>AVS_NUMADJVAL</SHORT-NAME>\n".
        $space x 5 .    "<CATEGORY>STABLE</CATEGORY>\n".
        $space x 5 .    "<SW-VALUES-PHYS>\n".
        $space x 6 .        "<VF>".$cnt_verbal."</VF>\n".
        $space x 5 .    "</SW-VALUES-PHYS>\n".
        $space x 5 .    "<SW-DATA-DEF-PROPS>\n".
        $space x 7 .       "<SW-BASE-TYPE-REF>uint32</SW-BASE-TYPE-REF>\n".
        $space x 7 .       "<SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS>\n".
        $space x 7 .       "<SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>\n".
        $space x 5 .    "</SW-DATA-DEF-PROPS>\n".
        $space x 4 . "</SW-SYSTEMCONST>";

        $longname_de = "Anzahl der konfigurierten Abgleichwerten";
        $longname_en = "Number of configured Adjustment Values";
        $longname_fr = "Nombre de valeurs d'équilibrage configurées";
        $longname_it = "Numero die valori di taratura configurati";

        $pavala_sys_const .=
        $space x 4 . "<SW-SYSTEMCONST ID=\"RBAVS_NUMADJVAL\">\n".
        $space x 5 .    "<LONG-NAME>\%s</LONG-NAME>\n".
        $space x 5 .    "<SHORT-NAME>AVS_NUMADJVAL</SHORT-NAME>\n".
        $space x 4 . "</SW-SYSTEMCONST>";

        $pavala_sys_const_de = sprintf($pavala_sys_const, $longname_de);
        $pavala_sys_const_en = sprintf($pavala_sys_const, $longname_en);
        $pavala_sys_const_fr = sprintf($pavala_sys_const, $longname_fr);
        $pavala_sys_const_it = sprintf($pavala_sys_const, $longname_it);



    $msrsw_sys_const_ref .= $space x 8 . "<SW-SYSTEMCONST-REF ID-REF=\"RBAVS_NUMADJVAL\">".
                                "AVS_NUMADJVAL".
                            "</SW-SYSTEMCONST-REF>";
#---------------------------------------------------------------------------------------------------
# END: Generate System Constant: Number of configured elements
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# BEGIN: Create the text to push into the auto_pavast file
#---------------------------------------------------------------------------------------------------
    if ($shiftview_count > 0)
    {
        $avs_shiftview_text .=
        $space x 2 . "<SW-COLLECTION-SPEC>\n".
        $space x 3 . "<SW-COLLECTIONS>\n";

        foreach $temp_module ( keys %shiftview_hash)
        {
            $avs_shiftview_text .=
            $space x 4 . "<SW-COLLECTION>\n".
            $space x 5 .    "<SHORT-NAME>".WhoAmI()."_".$temp_module."_ShiftView"."</SHORT-NAME>\n".
            $space x 5 .    "<CATEGORY>PROCOL_SHIFTVIEW</CATEGORY>\n".
            $space x 5 .    "<SW-COLLECTION-CONT>\n".
            $space x 6 .        "<SW-FEATURE-REFS>\n".
            $space x 7 .            "<SW-FEATURE-REF>$temp_module</SW-FEATURE-REF>\n".
            $space x 6 .        "</SW-FEATURE-REFS>\n".
            $space x 6 .        "<SW-CALPRM-REFS>\n";

            foreach $temp_calprm ( @{$shiftview_hash{$temp_module}})
            {
                $avs_shiftview_text .=
                $space x 7 .            "<SW-CALPRM-REF>$temp_calprm</SW-CALPRM-REF>\n";
            }

            $avs_shiftview_text .=
            $space x 6 .        "</SW-CALPRM-REFS>\n".
            $space x 5 .    "</SW-COLLECTION-CONT>\n".
            $space x 4 . "</SW-COLLECTION>\n";
        }


        $avs_shiftview_text .=
        $space x 3 . "</SW-COLLECTIONS>\n".
        $space x 2 . "</SW-COLLECTION-SPEC>\n";
    }

#---------------------------------------------------------------------------------------------------
# END: Create the text to push into the auto_pavast file
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# BEGIN: Create the text to be pushed into the SW-SERVICE section of the auto pavast file
#---------------------------------------------------------------------------------------------------




    $msrsw_accessed_services .=
    $space x 2 . "<SW-SERVICES>\n";

    $msrsw_sys_import_ref .=
    $space x 2 . "<SW-INTERFACE-IMPORTS>\n".
    $space x 3 . "<SW-INTERFACE-IMPORT>\n".
    $space x 4 . "<SW-FEATURE-ELEMENTS>\n".
    $space x 5 . "<SW-SERVICE-REFS>".
    #the following functions are always accessed
    $space x 6 . "<SW-SERVICE-REF>Eep_ReadBlockStatus</SW-SERVICE-REF>\n".
    $space x 6 . "<SW-SERVICE-REF>Eep_Read</SW-SERVICE-REF>\n".
    $space x 6 . "<SW-SERVICE-REF>Eep_Write</SW-SERVICE-REF>\n";


    # Section for Comdia Getter
    $msrsw_accessed_services .=
    $space x 3 . "<SW-SERVICE>\n".
    $space x 4 . "<SHORT-NAME>Avs_ComDia_Getter</SHORT-NAME>\n".
    $space x 4 . "<CATEGORY>STANDARD</CATEGORY>\n".
    $space x 4 . "<SW-SERVICE-RETURN>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-CLASS-REF>AVS_ComDiaRet_t</SW-CLASS-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-RETURN>\n".
    $space x 4 . "<SW-SERVICE-ARGS>\n".
    $space x 4 . "<SW-SERVICE-ARG><SHORT-NAME>id</SHORT-NAME>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-CLASS-REF>AVS_Id_t</SW-CLASS-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-ARG>\n".
    $space x 4 . "<SW-SERVICE-ARG><SHORT-NAME>adjValBuf</SHORT-NAME>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-POINTER>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-CLASS-REF>AVS_BufMSB_t</SW-CLASS-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS></SW-POINTER>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-ARG>\n".
    $space x 4 . "<SW-SERVICE-ARG><SHORT-NAME>lengthInfo_pu16</SHORT-NAME>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-POINTER>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS></SW-POINTER>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-ARG>\n".
    $space x 4 . "<SW-SERVICE-ARG><SHORT-NAME>errorReason</SHORT-NAME>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-POINTER>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-CLASS-REF>AVS_errorReason_t</SW-CLASS-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS></SW-POINTER>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-ARG>\n".
    $space x 4 . "</SW-SERVICE-ARGS>\n";

    Avs_Create_Pavast_Accessed_Service_Data ( \@get, \$msrsw_accessed_services, \$msrsw_sys_import_ref, "Avs_ComDia_Getter", $avs_mcop_state);

    $msrsw_accessed_services .=
    $space x 5 . "</SW-SERVICE>\n";

    # Section for Avs_ComDia_Setter
    $msrsw_accessed_services .=
    $space x 3 . "<SW-SERVICE>\n".
    $space x 4 . "<SHORT-NAME>Avs_ComDia_Setter</SHORT-NAME>\n".
    $space x 4 . "<CATEGORY>STANDARD</CATEGORY>\n".
    $space x 4 . "<SW-SERVICE-RETURN>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-CLASS-REF>AVS_ComDiaRet_t</SW-CLASS-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-RETURN>\n".
    $space x 4 . "<SW-SERVICE-ARGS>\n".
    $space x 4 . "<SW-SERVICE-ARG><SHORT-NAME>id</SHORT-NAME>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-CLASS-REF>AVS_Id_t</SW-CLASS-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-ARG>\n".
    $space x 4 . "<SW-SERVICE-ARG><SHORT-NAME>adjValBuf</SHORT-NAME>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-POINTER>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-CLASS-REF>AVS_BufMSB_t</SW-CLASS-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS></SW-POINTER>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-ARG>\n".
    $space x 4 . "<SW-SERVICE-ARG><SHORT-NAME>dataLength_u16</SHORT-NAME>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-ARG>\n".
    $space x 4 . "<SW-SERVICE-ARG><SHORT-NAME>errorReason</SHORT-NAME>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-POINTER>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-CLASS-REF>AVS_errorReason_t</SW-CLASS-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS></SW-POINTER>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-ARG>\n".
    $space x 4 . "</SW-SERVICE-ARGS>\n";

    Avs_Create_Pavast_Accessed_Service_Data ( \@set, \$msrsw_accessed_services, \$msrsw_sys_import_ref, "Avs_ComDia_Setter", $avs_mcop_state);

    $msrsw_accessed_services .=
    $space x 5 . "</SW-SERVICE>\n";


    # Section for Avs_ComDia_Store
    $msrsw_accessed_services .=
    $space x 3 . "<SW-SERVICE>\n".
    $space x 4 . "<SHORT-NAME>Avs_ComDia_Store</SHORT-NAME>\n".
    $space x 4 . "<CATEGORY>STANDARD</CATEGORY>\n".
    $space x 4 . "<SW-SERVICE-RETURN>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-CLASS-REF>AVS_ComDiaRet_t</SW-CLASS-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-RETURN>\n".
    $space x 4 . "<SW-SERVICE-ARGS>\n".
    $space x 4 . "<SW-SERVICE-ARG><SHORT-NAME>idAvs</SHORT-NAME>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-CLASS-REF>AVS_Id_t</SW-CLASS-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-ARG>\n".
    $space x 4 . "<SW-SERVICE-ARG><SHORT-NAME>stOrder_pu8</SHORT-NAME>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-POINTER>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS></SW-POINTER>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-ARG>\n".
    $space x 4 . "<SW-SERVICE-ARG><SHORT-NAME>errorReason</SHORT-NAME>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-POINTER>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-CLASS-REF>AVS_errorReason_t</SW-CLASS-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS></SW-POINTER>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-ARG>\n".
    $space x 4 . "</SW-SERVICE-ARGS>\n";

    Avs_Create_Pavast_Accessed_Service_Data ( \@store, \$msrsw_accessed_services, \$msrsw_sys_import_ref, "Avs_ComDia_Store", $avs_mcop_state, \@get);

    $msrsw_accessed_services .=
    $space x 5 . "</SW-SERVICE>\n";



    #section for GetStatus

    $msrsw_accessed_services .=
    $space x 3 . "<SW-SERVICE>\n".
    $space x 4 . "<SHORT-NAME>Avs_GetStatus</SHORT-NAME>\n".
    $space x 4 . "<CATEGORY>STANDARD</CATEGORY>\n".
    $space x 4 . "<SW-SERVICE-RETURN>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-BASE-TYPE-REF>uint</SW-BASE-TYPE-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-RETURN>\n".
    $space x 4 . "<SW-SERVICE-ARGS>\n".
    $space x 4 . "<SW-SERVICE-ARG><SHORT-NAME>idAvs</SHORT-NAME>\n".
    $space x 4 . "<SW-DATA-DEF-PROPS>\n".
    $space x 4 . "<SW-CLASS-REF>AVS_Id_t</SW-CLASS-REF>\n".
    $space x 4 . "</SW-DATA-DEF-PROPS>\n".
    $space x 4 . "</SW-SERVICE-ARG>\n".
    $space x 4 . "</SW-SERVICE-ARGS>\n";
    if ( @getStat > 0)
    {
        #GetStatus needs a conditional call as it does not access any service other than the configured functions
        Avs_Create_Pavast_Accessed_Service_Data ( \@getStat, \$msrsw_accessed_services, \$msrsw_sys_import_ref, "Avs_GetStatus", $avs_mcop_state);
    }

    $msrsw_accessed_services .=
    $space x 5 . "</SW-SERVICE>\n";
    #Section for Callback ini functions


    $msrsw_accessed_services .=
    $space x 3 . "<SW-SERVICE>\n".
    $space x 4 . "<SHORT-NAME>Avs_Proc_Ini</SHORT-NAME>\n".
    $space x 4 .   "<CATEGORY>PROCESS</CATEGORY>\n".
    $space x 4 .  "<SW-SERVICE-RETURN>\n".
    $space x 4 .  "<SW-DATA-DEF-PROPS>\n".
    $space x 4 .  "<SW-BASE-TYPE-REF>void</SW-BASE-TYPE-REF>\n".
    $space x 4 .  "</SW-DATA-DEF-PROPS>\n".
    $space x 4 .  "</SW-SERVICE-RETURN>\n".
    $space x 4 .  "<SW-SERVICE-ARGS>\n".
    $space x 4 .  "<SW-SERVICE-ARG>\n".
    $space x 4 .  "<SW-DATA-DEF-PROPS>\n".
    $space x 4 .  "<SW-BASE-TYPE-REF>void</SW-BASE-TYPE-REF>\n".
    $space x 4 .  "</SW-DATA-DEF-PROPS>\n".
    $space x 4 .  "</SW-SERVICE-ARG>\n".
    $space x 4 .  "</SW-SERVICE-ARGS>\n";

    Avs_Create_Pavast_Accessed_Service_Data ( \@callback_func_array, \$msrsw_accessed_services, \$msrsw_sys_import_ref, "Avs_Proc_Ini", $avs_mcop_state);


    $msrsw_accessed_services .=
    $space x 5 . "</SW-SERVICE>\n".
    $space x 2 . "</SW-SERVICES>\n";

    $msrsw_sys_import_ref .=
    $space x 5 . "</SW-SERVICE-REFS>\n".
    $space x 4 . "</SW-FEATURE-ELEMENTS>\n".
    $space x 3 . "</SW-INTERFACE-IMPORT>\n".
    $space x 2 . "</SW-INTERFACE-IMPORTS>\n";

#---------------------------------------------------------------------------------------------------
# END: Create the text to be pushed into the SW-SERVICE section of the auto pavast file
#---------------------------------------------------------------------------------------------------

    # Check if any calibration parameters have been created by AVS!

    if ( $msrsw_cal_param_ref eq "")
    {
        # No calibration parameters created. Nothing to be pushed to the auto_pavast
        $msrsw_cal_param_ref_final = "";
    }
    else
    {
        # Calibration parameter is generated!
        $msrsw_cal_param_ref_final = "<SW-CALPRM-REFS>\n".$msrsw_cal_param_ref."\n</SW-CALPRM-REFS>\n";
    }

###### REPLACEMENTS IN THE TEMPLATEFILES  ##########################################################

    #replace the string AVS_VARIABLES in the c-templatefile
    $cfile =~ s/AVS_VARIABLES/$VariableRow/g;
    #replace the string AVS_BUFF_SIZE in the c-templatefile
    $cfile =~ s/AVS_BUFF_SIZE/$greater/g;

    #replace the string AVS_CONST_VARIABLES in the h-templatefile
    $hfile =~ s/AVS_MAX_SIZE/$max_size_h/g;

    $hfile =~ s/AVS_EXTERN_VARIABLES/$extern_varRow_h/g;
    $typedef_idRow_h .= "    AVS_MAX_VAL = ".++$o. "\n";
    $typedef_idRow_h = "typedef enum\n {\n" . $typedef_idRow_h . "} AVS_Id_t;";
    $hfile =~ s/AVS_ID_DEF/$typedef_idRow_h/g;

    $ext_func_cph .= $ext_callback."\n";
    #replace the string AVS_EXT_FUNCTION in the privh-templatefile
    $hprivfile =~ s/AVS_EXT_FUNCTION/$ext_func_cph/g;
    $hprivfile =~ s/AVS_BUFF_SIZE/$greater/g;


    # Replace the string ##AVS-EXTERN-FUNCTIONS## for avs_auto_confpub.h file
    $hpubfile =~ s/##AVS-EXTERN-FUNCTIONS##/$ext_func_cph_pub/g;

    #replace the strings AVS_EXT_FUNCTION in the msrsw-templatefiles
    $msrswfile =~ s/##SW-CALPRM##/$msrsw_cal_param/g;
    $msrswfile =~ s/##SYSTEM-CONSTANT##/$msrsw_sys_const/g;
    $msrswfile =~ s/##VERBAL-CONVERSION##/$msrsw_compu_scales/g;
    $msrswfile =~ s/##SYSTEM-ACCESSED-SERVICES##/$msrsw_accessed_services/g;
    $msrswfile =~ s/##SYSTEM-CONSTANT-REF##/$msrsw_sys_const_ref/g;
    $msrswfile =~ s/##SYSTEM-IMPORT-SERVICES##/$msrsw_sys_import_ref/g;
    $msrswfile =~ s/##SW-CALPRM-REF##/$msrsw_cal_param_ref_final/g;
    $msrswfile =~ s/##SW-SHIFTVIEW-SECTION##/$avs_shiftview_text/g;

    $pavala_de_file =~ s/##SYSTEM-CONSTANT##/$pavala_sys_const_de/g;
    $pavala_en_file =~ s/##SYSTEM-CONSTANT##/$pavala_sys_const_en/g;
    $pavala_fr_file =~ s/##SYSTEM-CONSTANT##/$pavala_sys_const_fr/g;
    $pavala_it_file =~ s/##SYSTEM-CONSTANT##/$pavala_sys_const_it/g;


#---------------------------------------------------------------------------------------------------
# AVS Configuration Table
#---------------------------------------------------------------------------------------------------
    $numAvs_AdjValCfgRow = @arrayAvs_AdjValCfgRow;                  #number of elements in hash

    if($numAvs_AdjValCfgRow != 0)                                   #begin building buffer if table
                                                                    # isn't empty
    {
    #concatenation of the string for the Avs_AdjValCfgTab

        $buffer = "Avs_AdjValCfgTab_t const Avs_AdjValCfgTab_cs[".($numAvs_AdjValCfgRow + 1) ."] =\n{\n" .
                  $space ."{\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,0,0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0,\n".
                  $space x 2 ."0\n".
                  $space."},";

        foreach $name (@arrayAvs_AdjValCfgRow)
        {
            $buffer .= "\n".$space."{\n";
            $buffer .= "$name->{AVS_ADJVALCFGROW}\n";                #append row to buffer
            $buffer .= $space."},";
        }
        chop $buffer;                                               #remove last ","
        $buffer .= "\n};\n";


        $avs_multiaccess = "__PRAGMA_USE__avs__1_5ms__RAM__arr8__START\n".
        "uint8 Avs_Adjval_InUse_AU8[".($numAvs_AdjValCfgRow +1) ."] = { 0";
        for ( my $ i = 0; $i < $numAvs_AdjValCfgRow; $i++ )
        {
            $avs_multiaccess .= ", 0";
        }
        $avs_multiaccess .= " };\n".
        "__PRAGMA_USE__avs__1_5ms__RAM__arr8__END";
    }

    #replace the string AVS_CONTROL_VARIABLES in the c-templatefile
    $cfile =~ s/AVS_CONTROL_VARIABLES/$avs_multiaccess/g;
    #replace the string AVS_CONFTAB in the c-templatefile
    $cfile =~ s/AVS_CONFTAB/$buffer/g;
    $buffer = "";                                                   #clear the buffer

    if($master_existent == 0)
    {
        $report_postdrive = "";
        $report_nopostdrive = "";
    }

    if ($report_missing_master_elements_count == 0)
    {
        $report_missing_master_elements = "";
    }
    else
    {
        $report_missing_master_elements .=
        "\n------------------------------------------------------------------------------------------------".
        "\n|     CRITICAL: Please mention the above elements in the AVS master configuration.               |".
        "\n|     If elements are not mentioned in the master configuration then the EEP layout              |".
        "\n|     can change as new AVS non volatile elements are added in the project.                      |".
        "\n------------------------------------------------------------------------------------------------".
        "\n\n";
    }

    if ($report_missing_elements_list eq "")
    {
        $report_missing_elements = "";
    }
    else
    {
        $report_missing_elements .= $report_missing_elements_list;
    }

#---GENERATE THE STRING FOR THE REPORT FILE--------------------------------------------------------#
    $report .= $space."Total amount of configured adjustment values:           ". $report_elem_count. "\n".
               $space."Total amount of non-volatile adjustment values:         ". $report_nvolatile_anz. "\n".
               $space.$space."Total amount of PostDrive adjustment values:        ". $report_wbpd_anz. "\n".
               $space.$space."Total amount of NoPostDrive adjustment values:      ". $report_nwbpd_anz. "\n".
               $space."Total amount of volatile adjustment values:             ". $report_volatile_anz. "\n".
               $space.$space."Total amount of adjustment values of type Flag:     ". $report_flag_anz. "\n".
               $report_general_info."\n".
               $report_master."\n".
               $report_master_properties_pd."\n".
               $report_master_elements_pd."\n".
               $report_master_properties_npd."\n".
               $report_master_elements_npd."\n".
               $report_missing_master_elements.
               $report_missing_elements . "\n".
               $report_postdrive."\n".
               $report_block_create_postdrive."\n".
               $report_nopostdrive."\n".
               $report_block_create_nopostdrive."\n".
               $report_header_detail.
               $report_elem_detail."\n";

#--- GENERATE THE STRING FOR THE CORE EXPORT FILE -------------------------------------------------#
    $export_frame = "<?xml version=\"1.0\" encoding=\"ISO-8859-1\" standalone=\"no\"\?>\n
<!DOCTYPE CONF PUBLIC \"-//Robert Bosch GmbH//DTD CONF V 1.0//EN\" \"medc17_auto_export.dtd\">\n".
                    "<CONF>\n".
                    $space . "<CFGEXP>\n".
                    $space x 2 . "<CFGEXP_AVSS>\n".
                    $export_content.
                    $space x 2 . "</CFGEXP_AVSS>\n".
                    $space . "</CFGEXP>\n".
                    "</CONF>\n";
    $exportfile = $export_frame;


#---------------------------------------------------------------------------------------------------
## Generate Pacoin File
#---------------------------------------------------------------------------------------------------
$avs_pacoin .= <<"AVS_PACOIN_0";
  <SW-INSTANCE-SPEC>
   <SW-INSTANCE-TREE>
      <SHORT-NAME>MEDC17</SHORT-NAME>
  <CATEGORY>PaCoIn</CATEGORY>
AVS_PACOIN_0

    foreach $calVal (@arPacoinVal)
    {
$avs_pacoin .= <<"AVS_PACOIN_1";
             <SW-INSTANCE>
                <SHORT-NAME>$calVal</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-INSTANCE-PROPS-VARIANTS>
                  <SW-INSTANCE-PROPS-VARIANT>
                     <SW-AXIS-CONTS>
                        <SW-AXIS-CONT>
                          <SW-UNIT-REF>_055</SW-UNIT-REF>
                          <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                          <SW-VALUES-PHYS>
                             <V>0</V>
                          </SW-VALUES-PHYS>
                        </SW-AXIS-CONT>
                     </SW-AXIS-CONTS>
                  </SW-INSTANCE-PROPS-VARIANT>
                </SW-INSTANCE-PROPS-VARIANTS>
             </SW-INSTANCE>
AVS_PACOIN_1
    }

$avs_pacoin .= <<"AVS_PACOIN_2";
          </SW-INSTANCE-TREE>
        </SW-INSTANCE-SPEC>
AVS_PACOIN_2

$msrswfile =~ s/##SW-PACOIN-SECTION##/$avs_pacoin/g;


    $PaCoIn = $avs_pacoin;



#---------------------------------------------------------------------------------------------------
## prepare a hash to generate files, which will be passed over to the function "Generate"
#---------------------------------------------------------------------------------------------------
    @hashGenerateFiles = (
        {
           FILENAME => $$PtIncDir . $gen_files{"headers"}[0],       #generate avs_auto_conf.h
           CONTENT => "$hfile",
        },
        {
           FILENAME => $$PtIncDir . $gen_files{"headers"}[1],       #generate avs_auto_confpriv.h
           CONTENT => "$hprivfile",
        },
        {
           FILENAME => $$PtIncDir . $gen_files{"headers"}[2],       #generate avs_auto_confpub.h
           CONTENT => "$hpubfile",
        },
        {
           FILENAME => $$PtSrcDir . $gen_files{"csources"}[0],      #generate avs_auto_conf.c
           CONTENT => "$cfile",
        },
        {
           FILENAME => $$PtExportDir . $gen_files{"exports"}[0],    #generate avs_export.xml
           CONTENT => "$exportfile",
        },
        {
           FILENAME => $$PtReportDir . "/avs_report.txt",           #generate avs_report.txt
           CONTENT => $report,
        },
        {
           FILENAME => $$PtPavalaDir . $gen_files{"pavala"}[0],      #generate avs_auto_de_pavala.xml
           CONTENT => "$pavala_de_file",
        },
        {
           FILENAME => $$PtPavalaDir . $gen_files{"pavala"}[1],      #generate avs_auto_en_pavala.xml
           CONTENT => "$pavala_en_file",
        },
        {
           FILENAME => $$PtPavalaDir . $gen_files{"pavala"}[2],      #generate avs_auto_it_pavast.xml
           CONTENT => "$pavala_it_file",
        },
        {
           FILENAME => $$PtPavalaDir . $gen_files{"pavala"}[3],      #generate avs_auto_fr_pavast.xml
           CONTENT => "$pavala_fr_file",
        },
        {
           FILENAME => $$PtMsrswDir . $gen_files{"pavastvariant"}[0],      #generate avs_auto_pavast.xml
           CONTENT => "$msrswfile",
        },
       # {
       #   FILENAME => $$PtSrcDir . $gen_files{"pacoin"}[0],        #generate avs_auto_pacoin.xml
       #    CONTENT => "$PaCoIn",
       #},
    );
}

#---------------------------------------------------------------------------------------------------
# Generate
#
# Generate all files here.
#---------------------------------------------------------------------------------------------------
sub Generate
{

    my $name;

    conf_process::Log("# begin generate phase for " . WhoAmI() . "\n");

# Compute data you want to write to the output files and generate the output files here.
# Please use the method conf_process::GenerateFile($filename, $filecontent) to generate the
# output files;
#

    # loop through all files which have to be generated
    foreach $name (@hashGenerateFiles)
    {
        conf_process::GenerateFile($name->{FILENAME},
                                   $name->{CONTENT});
    }


}

####################################################################################################
# getFreezeSdCaption
#   Get data from freeze hash using freeze element name
# $_[0] Ref to input hash
# $_[1] Freeze element name
# Returns
#  Ref to hash with value-caption pair
####################################################################################################
sub getFreezeSdCaption
{
    my $PtHash = shift;
    my $name = shift;

    my $hash = {};

    if(exists $PtHash->{AVS}->{AVS_FREEZE_ELEMENTS} and exists $PtHash->{AVS}->{AVS_FREEZE_ELEMENTS}->{AVS_FREEZE_ELEMENT})
    {
        my $fr = getFreezeByName($PtHash->{AVS}->{AVS_FREEZE_ELEMENTS}->{AVS_FREEZE_ELEMENT}, $name);
        if(defined $fr and exists $fr->{AVS_FREEZE_SDS})
        {
            foreach my $sd (@{$fr->{AVS_FREEZE_SDS}->{AVS_FREEZE_SD}})
            {
                my $key = $sd->{AVS_FREEZE_SD_CAPTION}->{content};
                my $value = $sd->{AVS_FREEZE_SD_VALUE}->{content};
                $hash->{$key} = $value;
            }

            return $hash;
        }
    }

    return undef;
}

####################################################################################################
# getFreezeSdNum
#   get number of freeze sd groups
# $_[0] Ref to freeze array
# $_[1] Freeze element name
# Returns
#  number
####################################################################################################
sub getFreezeSdNum
{
    my $PtHash = shift;
    my $name = shift;

    my $num = 0;

    if(exists $PtHash->{AVS}->{AVS_FREEZE_ELEMENTS} and exists $PtHash->{AVS}->{AVS_FREEZE_ELEMENTS}->{AVS_FREEZE_ELEMENT})
    {
        my $fr = getFreezeByName($PtHash->{AVS}->{AVS_FREEZE_ELEMENTS}->{AVS_FREEZE_ELEMENT}, $name);
        if(defined $fr and exists $fr->{AVS_FREEZE_SDS})
        {
            return scalar @{$fr->{AVS_FREEZE_SDS}->{AVS_FREEZE_SD}};
        }

    }


    return 0;
}

####################################################################################################
# getFreezeByName
#   get freeze href from freeze array using name of freeze element
# $_[0] Ref to freeze array
# $_[1] Freeze element name
# $_[2] Element tag
# Returns
#  href to freeze element or undef
####################################################################################################
sub getFreezeByName
{
    my $aref = shift;
    my $name = shift;

    my $num = 0;

    foreach my $fr (@{$aref})
    {
        my $fr_name = $fr->{AVS_FREEZE_ELEMENT_NAME}->{content};
        if($fr_name eq $name)
        {
            return $fr;
        }
    }

    return undef;
}

####################################################################################################
# checkFreezes
#   check if all freeze elements have corresponding main element, report them in "report_avs.txt"
# $_[0] Href to input hash
# $_[1] aref to freeze array
# $_[2] href to report hash
####################################################################################################
sub checkFreezes
{
    my $PtHash = shift;
    my $aref_avs = shift;
    my $report = shift;

    if(freezesNotExist($PtHash))
    {
        return $report;
    }

    my $aref_freeze = $PtHash->{AVS}->{AVS_FREEZE_ELEMENTS}->{AVS_FREEZE_ELEMENT};

    #not assignable groups
    my $create_report = 0;
    my $rep = " ------------------------------------------------------------------\n"
            . "|  Freeze Configuration: Not assignable freeze special data groups |\n"
            . " ------------------------------------------------------------------\n";

    foreach my $fr (@{$aref_freeze})
    {
        my $fr_name = $fr->{AVS_FREEZE_ELEMENT_NAME}->{content};

        if(!defined $fr_name or $fr_name eq q{})
        {
            conf_process::Exit("AVS : AVS_FREEZE_ELEMENT_NAME is missing in $fr->{FileRef}");
        }

        my $found = 0;
        foreach my $avs (@{$aref_avs})
        {
            my $avs_name = $avs->{AVS_ELEMENT_NAME}->{content};

            if($fr_name eq $avs_name)
            {
                $found = 1;
                last;
            }
        }
        if(!$found)
        {
            $rep .= "Element name:                          $fr_name\n";
            $rep .= "FileRef:                               $fr->{FileRef}\n\n";
            $create_report = 1;
        }
    }

    if($create_report)
    {
        $report .= $rep;
    }

    #assigned groups
    $create_report = 0;
    $rep = "\n ------------------------------------------------------------------\n"
         . "|  Freeze Configuration: Assigned freeze special data groups       |\n"
            . " ------------------------------------------------------------------\n";

    foreach my $fr (@{$aref_freeze})
    {
        my $fr_name = $fr->{AVS_FREEZE_ELEMENT_NAME}->{content};

        if($fr_name eq q{})
        {
            conf_process::Exit("AVS : AVS_FREEZE_ELEMENT_NAME is missing in $fr->{FileRef}");
        }

        my $found = 0;
        foreach my $avs (@{$aref_avs})
        {
            my $avs_name = $avs->{AVS_ELEMENT_NAME}->{content};

            if($fr_name eq $avs_name)
            {
                $found = 1;
                last;
            }
        }
        if($found)
        {
            $rep .= "Element name:                          $fr_name\n";
            $rep .= "FileRef:                               $fr->{FileRef}\n\n";
            $create_report = 1;
        }
    }

    if($create_report)
    {
        $report .= $rep;
    }

    return $report;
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
    if(!exists $href->{AVS}->{AVS_FREEZE_ELEMENTS} or !exists $href->{AVS}->{AVS_FREEZE_ELEMENTS}->{AVS_FREEZE_ELEMENT})
    {
        return 1;
    }

    return 0;
}

####################################################################################################
# checkIncompleteSD
#   check if contents of SD element contain complete caption/value pair. Report found problem elements
# using conf_process::Exit interface
# $_[0] Href to input hash
####################################################################################################
sub checkIncompleteSD
{
    my $PtHash = shift;

    if(freezesNotExist($PtHash))
    {
        return;
    }

    my $aref = $PtHash->{AVS}->{AVS_FREEZE_ELEMENTS}->{AVS_FREEZE_ELEMENT};

    foreach my $fr (@{$aref})
    {
        my $fr_name = $fr->{AVS_FREEZE_ELEMENT_NAME}->{content};

        if(exists $fr->{AVS_FREEZE_SDS} and exists $fr->{AVS_FREEZE_SDS}->{AVS_FREEZE_SD})
        {
            my @aSd = @{$fr->{AVS_FREEZE_SDS}->{AVS_FREEZE_SD}};

            foreach my $sd (@aSd)
            {
                my $cap = $sd->{AVS_FREEZE_SD_CAPTION}->{content};
                my $val = $sd->{AVS_FREEZE_SD_VALUE}->{content};

               if(!defined $cap or $cap eq q{} or
                  !defined $val or $val eq q{})
               {
                   conf_process::Exit("AVS : $fr_name : Incomplete freeze special data caption/value pairs in $fr->{FileRef}");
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
    my $PtHash = shift;

    if(freezesNotExist($PtHash))
    {
        return;
    }

    my $aref = $PtHash->{AVS}->{AVS_FREEZE_ELEMENTS}->{AVS_FREEZE_ELEMENT};

    foreach my $fr (@{$aref})
    {
        my $fr_name = $fr->{AVS_FREEZE_ELEMENT_NAME}->{content};

        my $count = 0;
        foreach my $fr2 (@{$aref})
        {
            my $fr_name2 = $fr2->{AVS_FREEZE_ELEMENT_NAME}->{content};
            if($fr_name eq $fr_name2)
            {
                $count++;
            }
        }
        if($count > 1)
        {
            conf_process::Exit("AVS : $fr_name : Multiple definition of freeze configuration in $fr->{FileRef}");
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
    my $PtHash = shift;

    if(freezesNotExist($PtHash))
    {
        return;
    }

    my $aref = $PtHash->{AVS}->{AVS_FREEZE_ELEMENTS}->{AVS_FREEZE_ELEMENT};

    foreach my $fr (@{$aref})
    {
        my $fr_name = undef;
        if(exists $fr->{AVS_FREEZE_ELEMENT_NAME})
        {
            $fr_name = $fr->{AVS_FREEZE_ELEMENT_NAME}->{content};
        }

        if($fr_name eq q{})
        {
            conf_process::Exit("AVS : AVS_FREEZE_ELEMENT_NAME is missing in $fr->{FileRef}\n");
        }

        if(exists $fr->{AVS_FREEZE_SDS} and exists $fr->{AVS_FREEZE_SDS}->{AVS_FREEZE_SD})
        {
            my @aref1 = @{$fr->{AVS_FREEZE_SDS}->{AVS_FREEZE_SD}};
            my @aref2 = @{$fr->{AVS_FREEZE_SDS}->{AVS_FREEZE_SD}};

            foreach my $sd1 (@aref1) {
                my $cap1 = $sd1->{AVS_FREEZE_SD_CAPTION}->{content};
                my $count = 0;
                foreach my $sd2 (@aref2) {
                    my $cap2 = $sd2->{AVS_FREEZE_SD_CAPTION}->{content};
                    if($cap1 eq $cap2)
                    {
                        $count++;
                    }
               }
               if($count > 1)
               {
                   conf_process::Exit("AVS : $fr_name : Double definition of freeze special data caption in $fr->{FileRef}");
               }
            }

        }
    }

    return;
}


#---------------------------------------------------------------------------------------------------
# BEGIN: FUNCTION TO CREATE ENTRIES IN THE AUTOPAVAST
# This subroutine creates the entries for the accessed services and the imported services.
#---------------------------------------------------------------------------------------------------

sub Avs_Create_Pavast_Accessed_Service_Data
{
    local $/;
    my $input_scalar = $_[0];
    my @input_elements = @{$input_scalar}; #Array containing all the call back function for this module
    my $accessed_services = $_[1]; # pointer to string
    my $imported_services = $_[2]; # pointer to string
    my $avs_function_name = $_[3]; # Name of the calling service
    my $avs_mcop_state = $_[4]; # Flag to check if the MCOP calltree should be completed
    my $temp_function_name = "";
    my $space = " " x 4;
    my $i;


    $$accessed_services .=
    $space x 4 . "<SW-ACCESSED-SERVICES>\n";


    if ( uc($avs_mcop_state) ne "DISABLE")
    {
        # The call tree is established
        foreach $temp_function_name ( @input_elements )
        {
            $$accessed_services .=
            $space x 5 . "<SW-ACCESSED-SERVICE>\n".
            $space x 6 . "<SW-SERVICE-REF>$temp_function_name</SW-SERVICE-REF>\n".
            $space x 5 . "</SW-ACCESSED-SERVICE>\n";

            $$imported_services .=
            $space x 6 . "<SW-SERVICE-REF>$temp_function_name</SW-SERVICE-REF>\n";
        }
    }
    if ($avs_function_name eq "Avs_ComDia_Setter")
    {
        $$accessed_services .=
        $space x 5 . "<SW-ACCESSED-SERVICE>\n".
        $space x 6 . "<SW-SERVICE-REF>Avs_SetValueDirect</SW-SERVICE-REF>\n".
        $space x 5 . "</SW-ACCESSED-SERVICE>\n";
    }
    elsif ($avs_function_name eq "Avs_ComDia_Getter")
    {
        $$accessed_services .=
        $space x 5 . "<SW-ACCESSED-SERVICE>\n".
        $space x 6 . "<SW-SERVICE-REF>Avs_GetValueDirect</SW-SERVICE-REF>\n".
        $space x 5 . "</SW-ACCESSED-SERVICE>\n";
    }
    elsif ($avs_function_name eq "Avs_Proc_Ini")
    {
        $$accessed_services .=
        $space x 5 . "<SW-ACCESSED-SERVICE>\n".
        $space x 6 . "<SW-SERVICE-REF>Eep_ReadBlockStatus</SW-SERVICE-REF>\n".
        $space x 5 . "</SW-ACCESSED-SERVICE>\n".
        $space x 5 . "<SW-ACCESSED-SERVICE>\n".
        $space x 6 . "<SW-SERVICE-REF>Eep_Read</SW-SERVICE-REF>\n".
        $space x 5 . "</SW-ACCESSED-SERVICE>\n";
    }
    elsif ($avs_function_name eq "Avs_ComDia_Store")
    {
        $$accessed_services .=
        $space x 5 . "<SW-ACCESSED-SERVICE>\n".
        $space x 6 . "<SW-SERVICE-REF>Avs_GetStoreInfo</SW-SERVICE-REF>\n".
        $space x 5 . "</SW-ACCESSED-SERVICE>\n".
        $space x 5 . "<SW-ACCESSED-SERVICE>\n";
        
        $$accessed_services .= $space x 6 . "<SW-SERVICE-REF>Avs_GetValueDirect</SW-SERVICE-REF>\n";

        $$accessed_services .=
        $space x 5 . "</SW-ACCESSED-SERVICE>\n".
        $space x 5 . "<SW-ACCESSED-SERVICE>\n".
        $space x 6 . "<SW-SERVICE-REF>Eep_Write</SW-SERVICE-REF>\n".
        $space x 5 . "</SW-ACCESSED-SERVICE>\n";
		$$accessed_services .=
		$space x 5 . "<SW-ACCESSED-SERVICE>\n".
	    $space x 6 . "<SW-SERVICE-REF>DiaBas_SwapBytes32</SW-SERVICE-REF>\n".
		$space x 5 . "</SW-ACCESSED-SERVICE>\n".
	    $space x 5 . "<SW-ACCESSED-SERVICE>\n".
	    $space x 6 . "<SW-SERVICE-REF>DiaBas_SwapBytes16</SW-SERVICE-REF>\n".
		$space x 5 . "</SW-ACCESSED-SERVICE>\n";

        if ( uc ($avs_mcop_state) ne "DISABLE")
        {
            $input_scalar = $_[5];
            my @input_array = @{$input_scalar};
            foreach $temp_function_name ( @input_array )
            {
                # mention all the module get functions.
                $$accessed_services .=
                $space x 5 . "<SW-ACCESSED-SERVICE>\n".
                $space x 6 . "<SW-SERVICE-REF>$temp_function_name</SW-SERVICE-REF>\n".
                $space x 5 . "</SW-ACCESSED-SERVICE>\n";
            }
        }
    }
    $$accessed_services .=
    $space x 4 . "</SW-ACCESSED-SERVICES>\n";
    return;
}


#---------------------------------------------------------------------------------------------------
# END: FUNCTION TO CREATE ENTRIES IN THE AUTOPAVAST
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# BEGIN: Function to create the names of the set, get and store functions to be pushed to the C File
#---------------------------------------------------------------------------------------------------
sub Avs_Create_Callbacks
{
    my $function_Name = $_[0]; # Name of the function
    my $function_append = $_[1]; # Pointer
    my $function_Main = $_[2]; # Name of the main function that this function is called from
                               # ie Get, Set ot Store

    if ($function_Name eq "NULL")
    {
        # No Custom Function defined!
        $$function_append = "NULL";
    }
    else
    {
        if ( $function_Main eq "set" )
        {
            $$function_append = "(AVS_SetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&".$function_Name.")";
        }
        elsif ( $function_Main eq "get" )
        {
            $$function_append = "(AVS_GetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&".$function_Name.")";
        }
        elsif ( $function_Main eq "store" )
        {
            $$function_append = "(AVS_StoreReturn_t(*)(uint8* stOrder_pu8, AVS_errorReason_t* errorReason)) (&".$function_Name.")";
        }
        elsif ( $function_Main eq "inicallback")
        {
        	$$function_append = "&".$function_Name;
        }
        else
        {
            # No Operation!
        }

    }

    return;
}


#---------------------------------------------------------------------------------------------------
# END: Function to create the names of the set, get and store functions to be pushed to the C File
#---------------------------------------------------------------------------------------------------


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}
