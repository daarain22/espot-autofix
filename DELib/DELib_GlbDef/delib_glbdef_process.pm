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
#  DEVICE ENCAPSULATION
#
####################################################################################################
####################################################################################################
# Script used to generate configuration files for Temperature sensors device encapsulation module
#
#
# Author : RBOS/DGS-EC/ESA5 Hubert Baumgartner
# Version: 0.0.1
###################################################################################################
####################################################################################################
# Global settings
####################################################################################################
package delib_glbdef_process;
require Exporter;
require conf_process;
@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);
use strict;
use Data::Dumper;
use File::Find;

#use  delib_glbscripts_support;
####################################################################################################
# Global variables
####################################################################################################
my %hashNodeElec = ();
my $replace      = ();
my $block        = ();
my %configfile   = ();
my %actuators;
my $xmlstream = ();
my $debug     = 0;

my $shortcut     = "glbdef";
my $ShortCut     = "GlbDef";
my $SHORTCUT     = "GLBDEF";
my $parrent      = "delib_elecactr";
my $dtd          = $parrent . ".dtd";
my $graylistfile = $parrent . "_config.rt";
my $baseconfdata = "delib_glbdef_baseconfdata.xt";
my $metapavast   = "delib_" . lc $ShortCut . "_metapavast.xt";
my $xdidata      = "delib_" . lc $ShortCut . "_xdidata.xt";
my $pver_root    = "";

my %globals = (
    'parrent'  => $parrent,
    'ShortCut' => $ShortCut,
    'whoami'   => "DELib_" . $ShortCut,
    'debug'    => 0
);

my $glob_defines = "\n";

### Parser ###
my $rootRef    = "";
my $currentRef = "";
my $PIRef      = ();
my @refstack;
my $ident              = "  ";
my @application_data   = ();
my %collectiveFeatures = ();
my $EEPCounter         = 0;

####################################################################################################
# Global variables for file and directory paths
####################################################################################################
# Variables initialized by method 'Register'
my $gen_csources_target;    # $$target_path_arr[0]  - Target for the generated .c          files
my $gen_headers_target;     # $$target_path_arr[1]  - Target for the generated .h          files

#my $gen_asmsources_target;     # $$target_path_arr[2]  - Target for the generated .asm        files
#my $gen_docu_target;           # $$target_path_arr[3]
my $gen_pavast_target;    # $$target_path_arr[4]  - Target for the generated pavast      files

#my $logfiles_target;           # $$target_path_arr[5]
my $gen_report_target;    # $$target_path_arr[6]  - Target for the generated log         files
my $gen_dumps_target;     # $$target_path_arr[7]  - Target for the generated dump        files
my $gen_pacoin_target;    # $$target_path_arr[8]  - Target for the generated pacoin      files
my $gen_msg_target;       # $$target_path_arr[11] - Target for the generated msg.xml     files
my $gen_fs_target;        # $$target_path_arr[28] - Target for generated auto_fs.xml files
my $gen_eps_target;       # $$target_path_arr[19] - Target for generated eps files

#my $gen_pavastvariant_target;   # $$target_path_arr[14] - Target for the generated auto_pavast files
my $gen_pavala_target;     # $$target_path_arr[15] - Target for the generated pavala      files
my $self_store_dir;        #                       - Path for to the script files
my $flist_gen_csources;    # $$flist_arr[0]        - File list for the generated .c files
my $flist_gen_headers;     # $$flist_arr[1]        - File list for the generated .h files

#my $flist_gen_asmsources;      # $$flist_arr[2]
my $flist_gen_pavast,      # $$flist_arr[3]        - File list for the generated pavast   files
  my $flist_gen_pacoin;    # $$flist_arr[4]        - File list for the generated pacoin   files
my $flist_gen_msg;         # $$flist_arr[7]        - File list for the generated _msg.xml files

#my $flist_gen_pavastvariant;   # $$flist_arr[10]
my $flist_gen_pavala;      # $$flist_arr[11]       - File list for the generated pavala   files

# dyn docu related targets

my $gen_xdidoc_target;

# Global variables used by this package
my @hashGenerateFiles;     # Array of files to be generated

# SYCONDS used for configuration
my @configuredDevice;
my %configHash     = ();
my @featureList    = ();
my @pushIntentions = ();

my $customXMLheader = "<?xml version=\"1.0\" encoding=\"ISO-8859-1\"?>
<!DOCTYPE MSRSW PUBLIC \"-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN\" \"msrsw_v222_rb17.xml.dtd\">
";

####################################################################################################
# WhoAmI - Routine returns name of this module.
#
# \return  String  "DELIB_ELECACTR"
####################################################################################################
sub WhoAmI {
    return uc $globals{'whoami'};
}
####################################################################################################
# Routine registers module, used by "conf_process".
#
# \return  none
####################################################################################################
sub Register {
    ################################################################################################
    # Recieve the arrays from the conf process
    ################################################################################################
    #                      $_[0]            # is self;
    my $target_path_arr = $_[1];    # Array containg path information for target directories
    $self_store_dir = $_[2];        # Path for self store directory
    my $genfilelists     = $_[3];   # State if the file list is available
    my $flist_arr        = $_[4];   # Array containing the file lists
    my $generated_fcs    = $_[5];   # Array containing fcs to generate
    my @additional_files = ();
    my $file;

    getPverRoot( $target_path_arr->[0] );

    # Add the start of configuration for TSens to the conf process log file
    conf_process::Log( "# start " . WhoAmI() . " configuration script!\n" );
    ################################################################################################
    # Set the directory paths
    ################################################################################################
    $gen_csources_target = $$target_path_arr[0];
    $gen_headers_target  = $$target_path_arr[1];
    $gen_pavast_target   = $$target_path_arr[4];
    $gen_fs_target       = $$target_path_arr[22];
    $gen_eps_target      = $$target_path_arr[19];
    $gen_pavala_target   = $$target_path_arr[15];
    $gen_xdidoc_target   = $$target_path_arr[22];
    $gen_report_target   = $$target_path_arr[6];
    @pushIntentions = ( "EEP", "DSM", "AVS", "ATS", "DIO", "PWMOUT", "PWMIN", "BYP", "ETC", "OS", "ENGDA", "DSM_XDI",
        "HBR", "DIAXDI", );

    foreach my $pushIntention (@pushIntentions) {
        conf_process::PushIntention( WhoAmI(), $pushIntention )
          if conf_process::IsModuleExistent($pushIntention) eq 1;
    }
}
####################################################################################################
# "Forward" Routine.
#
# \return  none
####################################################################################################
sub Forward {
    local $/;
    $self_store_dir = $_[2];    # Path for self store directory
    conf_process::Log( "# start " . WhoAmI() . " configuration script!\n" );
    ################################################################################################
    # Set the directory paths
    ################################################################################################

    #check if softwarsharing and fix path
    softwareSharingFix($pver_root);
    
    require $globals{'supportpm'};
    my $files       = ();
    my $cfiles      = ();
    my $hfiles      = ();
    my $pavastfiles = ();
################################# CONFHASH
    my %hashNodePWMOUT    = ();
    my @hashSignalRequest = ();
    my $hash              = ();
    my $file;
    ################################################################################################
    # get the available Features from DTD-file
    ################################################################################################

    #EEPStuff

    ################################################################################################
    # get the available Features from DTD-file
    ################################################################################################

    my @dtdFile = ();

    conf_process::Log("open $globals{'dtd'}");
    open( DTD, "<$globals{'dtd'}" )
      or conf_process::Exit( "\nERROR ($globals{'whoami'})\n" . "Template file $globals{'dtd'} not existing" );
    {
        local $/ = "\n";
        @dtdFile = <DTD>;
        close(DTD);
    }

    foreach my $line (@dtdFile) {
        $line = delib_glbscripts_support::lineCleaner($line);
        if ( $line =~ /_FEAT$/ ) {
            push @featureList, $line;
            conf_process::Log("feature:$line\n");
        }
    }

    my $hashNode = conf_process::Pop( uc $parrent );

    my $importSyscond = uc $parrent . "_IMPORTED_SYSCOND";
    my $devices       = uc $parrent . "_DEVICES";
    my $device        = uc $parrent . "_DE";
    my $template      = uc $parrent . "_TEMPLATE";
    my $impSysRef     = "";
    my $devRef;
    my $templateRef;
    my %externalSysconds = ();

    foreach my $hashRef (@$hashNode) {
        my %hash = %$hashRef;
        foreach my $key ( keys(%hash) ) {
            if ( $key eq $importSyscond ) {
                $impSysRef = $hash{$key}->[0];
            }
            elsif ( $key eq $devices ) {
                $devRef = $hash{$key}->[0]->{$device};
            }
            elsif ( $key eq $template ) {
                $templateRef = $hash{$key}->[0];
            }
        }
    }
    if ( $impSysRef ne "" ) {
        my %hash = %$impSysRef;
        foreach my $elem ( keys %hash ) {
            if ( $elem ne "content" && $elem ne "Module" && $elem ne "FileRef" ) {
                my $key   = $elem;
                my $regex = uc $parrent . "_IMPORTED_";
                $key =~ s/$regex//;
                $externalSysconds{$key} = $hash{$elem}->{content};
            }
        }
    }

    foreach my $href (@$devRef) {
        my $name  = uc $parrent . "_NAME";
        my $_name = $href->{$name}->{'content'};

        push @configuredDevice, delib_glbscripts_support::newElement( $href, \@featureList, uc $parrent, \%externalSysconds );
    }

    #create collective defines
    #create them after convention, by prepending COL

    foreach my $feature (@featureList) {
        my $collectiveFerature = "COL_" . $feature;
        $collectiveFeatures{$collectiveFerature} = 0;
    }

    foreach my $element (@configuredDevice) {
        conf_process::Log("prepare collective systemconstants for $element->{name}\n");

        foreach my $collective ( keys %collectiveFeatures ) {
            my $feature = $collective;
            $feature =~ s/COL_//;
            $collectiveFeatures{$collective} = 1
              if ( $element->{$feature} >= 1 );

        }

    }

    my $conffile;
    conf_process::Log("open $globals{baseconfdata} \n");
    open( BaseConfData, "< $globals{baseconfdata}" )
      or conf_process::Exit( "\nERROR ($globals{'whoami'})\n" . "Template file $globals{baseconfdata} not existing" );
    {
        local $/;
        $conffile = <BaseConfData>;
    }
    close(BaseConfData);
    $conffile =~ s/<SW-SYSTEMCONST-CODED-REF>//g;
    $conffile =~ s/<\/SW-SYSTEMCONST-CODED-REF>//g;
    $rootRef = delib_glbscripts_support::getXML($conffile);
    my $return = "";
    $conffile = delib_glbscripts_support::XMLToString($rootRef);
    my $confFileRef;
    my $confRef;
    my $element = "";
    $conffile = delib_glbscripts_support::replace( $conffile, $element, \%collectiveFeatures );
    $conffile = delib_glbscripts_support::replaceBXXXWith( $conffile, '' );
    $conffile = delib_glbscripts_support::setB1B2($conffile);

    #	my $confdata_debug =
    #	 $self_store_dir . $globals{'whoami'}. "_genconfdata.xml";
    #	open( ConfData, "> $confdata_debug" )
    #	 or conf_process::Exit(
    #		"\nERROR ($whoami)\n" . "Can't write $confdata_debug\n" );
    #	print ConfData $conffile;
    #	close(ConfData);
    #	$confFileRef = "$confdata_debug";
    $confRef = delib_glbscripts_support::confdata2conf($conffile);

    my %selfparam;
    $selfparam{'element'}        = $element;
    $selfparam{'self_store_dir'} = $self_store_dir;
    $selfparam{'whoami'}         = $globals{'whoami'};
    $selfparam{'parrent'}        = $parrent;
    $selfparam{'col_feat'}       = \%collectiveFeatures;
    $selfparam{'source_path'}    = $gen_csources_target;
    $selfparam{'header_path'}    = $gen_headers_target;
    $selfparam{'fs_path'}        = $gen_fs_target;
    $selfparam{'eps_path'}       = $gen_eps_target;
    $selfparam{'xdidoc_path'}    = $gen_xdidoc_target;

    delib_glbscripts_support::pushContent( $confRef, $file, \%selfparam );
}

sub Generate {

}
####################################################################################################
# Routine sets data for global use.
#
# \return  none
####################################################################################################
sub SetGlobals {
}
####################################################################################################
# Handle generation process of specified array of files.
#
# Function is used to handle gneration process of files which have to be generated for this module.
#
# \param   none
# \return  none
####################################################################################################

sub printHash {
    my $hashRef = shift;

    my %hash = %$hashRef;

    foreach my $key ( keys %hash ) {
        print "key: $key -> val: $hash{$key} \n";
    }
}

sub printArray {
    my $arrRef = shift;

    my @array = @$arrRef;

    foreach my $key (@array) {
        print "arraykey: $key \n";
    }
}

sub softwareSharingFix {
    find( { wanted => \&process_file, no_chdir => 1 }, $pver_root . "/DELib/" );
}

sub process_file {
    if ( -f $_ ) {
        $globals{'supportpm'}    = $_ if ( $_ =~ /delib_glbscripts_support.pm/ );
        $globals{'dtd'}          = $_ if ( $_ =~ /$dtd/ );
        $globals{'graylistfile'} = $_ if ( $_ =~ /$graylistfile/ );
        $globals{'baseconfdata'} = $_ if ( $_ =~ /$baseconfdata/ );
        $globals{'metapavast'}   = $_ if ( $_ =~ /$metapavast/ );
        $globals{'xdidata'}      = $_ if ( $_ =~ /$xdidata/ );
    }
}

sub getPverRoot {
    $pver_root = shift;
    if ( index( $pver_root, "_gen" ) > 1 ) {
        $pver_root = substr( $pver_root, 0, index( $pver_root, '_gen' ) );
    }
    if ( index( $pver_root, "_bin" ) > 1 ) {
        $pver_root = substr( $pver_root, 0, index( $pver_root, '_bin' ) );
    }
    $pver_root = substr( $pver_root, 0, index( $pver_root, '_out' ) );

}
####################################################################################################
# Anonymous function
####################################################################################################
{
    1;
}

