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
package delib_process;
require Exporter;
require conf_process;
@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);
use strict;
use Data::Dumper;
use File::Find;

#use delib_glbscripts_support;
####################################################################################################
# Global variables for this FC
####################################################################################################
my $whoami    = "DELib";
my %globals;
my $pver_root;
####################################################################################################
####################################################################################################
# Global variables for file and directory paths
####################################################################################################
# Variables initialized by method 'Register'
my $gen_pavast_target;
my $flist_gen_pavast;
my $self_store_dir;

####################################################################################################
# WhoAmI - Routine returns name of this module.
#
# \return  String  "DELIB_STEPACTR"
####################################################################################################
sub WhoAmI {
    return uc $whoami;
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

    # Add the start of configuration for TSens to the conf process log file
    conf_process::Log( "# start " . WhoAmI() . " configuration script!\n" );
    ################################################################################################
    # Set the directory paths
    ################################################################################################
    getPverRoot($target_path_arr->[0]);
    $gen_pavast_target = $$target_path_arr[4];
}
####################################################################################################
# "Forward" Routine.
#
# \return  none
####################################################################################################
sub Forward {
    conf_process::Log( "# Begin forward phase for " . WhoAmI() . "\n" );

    softwareSharingFix($pver_root);

    require  $globals{'supportpm'};

    opendir( DIR, $gen_pavast_target );

    my $pavast .= getXMLHead();

    while ( my $file = readdir(DIR) ) {
        if ( $file =~ /delib/ ) {
            my $return = getSWTASKS( $gen_pavast_target . $file );
            $pavast .= $return;
        }
    }
    $pavast .= getXMLFooter();

    my $filename = "delib_auto_pavast.xml";
    conf_process::Log("open $gen_pavast_target$filename\n");

    delib_glbscripts_support::writeFile( $gen_pavast_target . $filename, $pavast );
    conf_process::RegisterDynamicArtifact( 'GEN_PAVAST_TARGET', $filename,
        'PAVAST', $whoami, 'SC', WhoAmI() );
    conf_process::Log( "generate pavast files for delib " . "\n" );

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
####################################################################################################

sub getSWTASKS {
    my $file = shift;

    my $content = delib_glbscripts_support::readFile($file);

    my $begin = index( $content, "<SW-TASK>" );
    my $end = rindex( $content, "</SW-TASK>" );
    my $result = substr( $content, $begin, $end - $begin );
    $result .= "</SW-TASK>\n" if $result ne "";

    return $result;
}

sub getXMLHead {

    return <<EOF
<?xml version="1.0" encoding="iso-8859-1"?>
<!DOCTYPE MSRSW PUBLIC "-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN" "msrsw_v222_rb17.xml.dtd">
<MSRSW>  <CATEGORY>PaVaSt</CATEGORY>
  <ADMIN-DATA>
    <LANGUAGE>en</LANGUAGE>
    <COMPANY-DOC-INFOS>
      <COMPANY-DOC-INFO>
        <COMPANY-REF>RB</COMPANY-REF>
        <SDGS>
          <SDG GID="RBHead-eASEE-Keywords">
            <SD GID="Filename"></SD>
            <SD GID="Author"></SD>
            <SD GID="Function"></SD>
            <SD GID="Domain"></SD>
            <SD GID="User"></SD>
            <SD GID="Date"></SD>
            <SD GID="Class"></SD>
            <SD GID="Name"></SD>
            <SD GID="Variant"></SD>
            <SD GID="Revision"></SD>
            <SD GID="Type"></SD>
            <SD GID="State"></SD>
            <SD GID="UniqueName"></SD>
            <SD GID="Component"></SD>
            <SD GID="Generated"></SD>
            <SD GID="FDEF"></SD>
            <SD GID="History"></SD>
          </SDG>
        </SDGS>
      </COMPANY-DOC-INFO>
    </COMPANY-DOC-INFOS>
    <DOC-REVISIONS>
      <DOC-REVISION>
        <REVISION-LABEL>1.1</REVISION-LABEL>
        <STATE>Released</STATE>
        <ISSUED-BY>Hubert Baumgartner</ISSUED-BY>
        <DATE>2006-05-30</DATE>
        <MODIFICATIONS>
          <MODIFICATION>
            <CHANGE>Added all actuator parameters.</CHANGE>
            <REASON>Initial version of DELib_ElecActr</REASON>
          </MODIFICATION>
          <MODIFICATION>
            <CHANGE>This file is generated</CHANGE>
            <REASON>automation wanted</REASON>
          </MODIFICATION>
        </MODIFICATIONS>
      </DOC-REVISION>
    </DOC-REVISIONS>
  </ADMIN-DATA>
  <SW-SYSTEMS>
    <SW-SYSTEM>
      <LONG-NAME>EDC/ME(D) 17</LONG-NAME>
      <SHORT-NAME>MEDC17</SHORT-NAME>
      <SW-SCHEDULING-SPEC>
        <SW-TASK-SPEC>
          <SW-TASKS>
EOF
}

sub getXMLFooter {
    return <<EOF
          </SW-TASKS>
        </SW-TASK-SPEC>
      </SW-SCHEDULING-SPEC>
      </SW-SYSTEM>
  </SW-SYSTEMS>
  <MATCHING-DCIS>
    <MATCHING-DCI>
      <SHORT-LABEL>PaVaSt</SHORT-LABEL>
    </MATCHING-DCI>
    <MATCHING-DCI>
      <SHORT-LABEL>ArComp</SHORT-LABEL>
    </MATCHING-DCI>
    <MATCHING-DCI>
      <SHORT-LABEL>ArIf</SHORT-LABEL>
    </MATCHING-DCI>
  </MATCHING-DCIS>
</MSRSW>
EOF
}

sub softwareSharingFix {
    find( { wanted => \&process_file, no_chdir => 1 }, $pver_root . "/DELib/" );
}

sub process_file {
    if ( -f $_ ) {
        if ( $_ =~ /delib/ ) {
            $globals{'supportpm'}    = $_ if ( $_ =~ /delib_glbscripts_support.pm/ );
        }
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


# Anonymous function
####################################################################################################
{
    1;
}

