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
# Author : RBOS/DGS-EC/ESH2 Hubert Baumgartner
# Version: 1.0.0
####################################################################################################
####################################################################################################
# Global settings
####################################################################################################
package delib_elecactrvdposngovrinp_process;
require Exporter;
require conf_process;
@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);
use strict;
use File::Path 'rmtree';
use File::Find;
use Cwd;

####################################################################################################
# Global variables for this FC
####################################################################################################
my $parrent  = "delib_elecactr";
my $ShortCut = "ElecActrVdPosnGovrInp";
####################################################################################################
my $dtd          = $parrent . ".dtd";
my $graylistfile = $parrent . "_config.rt";
my $baseconfdata = "delib_" . lc $ShortCut . "_baseconfdata.xt";
my $metapavast   = "delib_" . lc $ShortCut . "_metapavast.xt";
my $xdidata      = "delib_" . lc $ShortCut . "_xdidata.xt";
my $pver_root    = "";

my %globals = (
    'parrent'  => $parrent,
    'ShortCut' => $ShortCut,
    'whoami'   => "DELib_" . $ShortCut,
    'debug'    => 1
);
####################################################################################################
# Global variables for file and directory paths
####################################################################################################
# Variables initialized by method 'Register'
my %targetPaths = ();
my $self_store_dir;
####################################################################################################
# WhoAmI - Routine returns name of this module.
#
# \return  String  "DELIB_STEPACTR"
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
    my $target_path_arr = $_[1];    # Arrayctories
    $self_store_dir = $_[2];        # Path for self store directory
    conf_process::Log( "# start " . WhoAmI() . " configuration script!\n" );
    ################################################################################################
    # Set the directory paths
    ################################################################################################

    #check if softwarsharing and fix path
    getPverRoot($target_path_arr->[0]);
    softwareSharingFix();
    require $globals{'supportpm'};
    delib_glbscripts_support::fillTargetPaths( $target_path_arr, \%targetPaths );
    ################################################################################################
    # Record PUSH intentions to other COREPROC modules
    ################################################################################################
    delib_glbscripts_support::registerPushIntentions( WhoAmI() );
}
####################################################################################################
# "Forward" Routine.
#
# \return  none
####################################################################################################
sub Forward {
    conf_process::Log( "# Begin forward phase for " . WhoAmI() . "\n" );

    softwareSharingFix();
    require $globals{'supportpm'};
    #### create Temp folder for debug files;
    delib_glbscripts_support::createFolder( $self_store_dir, "Temp" );
    ################################################################################################
    # Take DELIBrelevant data part of all parsed data and split up
    ################################################################################################
    # get configured devices, improted sysconds and docufiles for MEDC17

    my %selfparam   = ();
    my %df          = ();
    my $col_defines = "";

    my %collectiveFeatures = ();
    my @configuredDevices;
    delib_glbscripts_support::fillForConfig( \%selfparam, $self_store_dir, \%globals, \%targetPaths, \$col_defines, \%df,
        \%collectiveFeatures );
    my $configuredDevicesRef = delib_glbscripts_support::getConfiguration( \%selfparam );

    ############################### FOREACH DEVICE ############################
    foreach my $element (@$configuredDevicesRef) {

        my %selfparam;
        delib_glbscripts_support::fillForForward( \%selfparam, $element, $self_store_dir, \%globals, \%targetPaths, \$col_defines,
            \%df, \%collectiveFeatures );
        delib_glbscripts_support::DelibForward( \%selfparam, \%targetPaths, \%globals );

    }
    if ( lc WhoAmI() eq lc $globals{'parrent'} ) {
        delib_glbscripts_support::writeMainHeader( \%selfparam );
    }
    ####### delete debug files #########
    if ( $globals{'debug'} eq 0 ) {
        rmtree( $self_store_dir . "Temp" ) or print " cannot remove $self_store_dir/Temp \n;";
    }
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

sub softwareSharingFix {
    find( { wanted => \&process_file, no_chdir => 1 }, $pver_root . "/DELib/" );
}

sub process_file {
    if ( -f $_ ) {
        if ( $_ =~ /delib/ ) {
            $globals{'supportpm'}    = $_ if ( $_ =~ /delib_glbscripts_support.pm/ );
            $globals{'dtd'}          = $_ if ( $_ =~ /$dtd/ );
            $globals{'graylistfile'} = $_ if ( $_ =~ /$graylistfile/ );
            $globals{'baseconfdata'} = $_ if ( $_ =~ /$baseconfdata/ );
            $globals{'metapavast'}   = $_ if ( $_ =~ /$metapavast/ );
            $globals{'xdidata'}      = $_ if ( $_ =~ /$xdidata/ );
        }
    }
}

sub getPverRoot{
    $pver_root = shift;
    if ( index( $pver_root, "_gen" ) > 1 ){
        $pver_root = substr ( $pver_root, 0, index ( $pver_root, '_gen') );
    }
    if ( index( $pver_root, "_bin" ) > 1){
        $pver_root = substr ( $pver_root, 0, index ( $pver_root, '_bin') );
    }
    $pver_root = substr ( $pver_root, 0, index ( $pver_root, '_out') );
}
####################################################################################################
# Anonymous function
####################################################################################################
{
    1;
}

