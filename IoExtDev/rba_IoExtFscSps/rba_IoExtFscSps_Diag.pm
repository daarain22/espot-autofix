#!/usr/bin/perl -w
#
########################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
########################################################################################################################
#

package rba_IoExtFscSps_Diag;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use rba_IoExtFscSps_Library qw(exitError getEcuContent getEcuValue);



########################################################################################################################
#
# Constructor
#
# Initialise a Diag.
# If ecuc values are provided as input the ecuc values are parsed.
#
# \param   [0]  Self object
#
#          Parameter set option 1 - Initialises from ecuc values:
#          [datPtr]       Ecuc values coming from tag rba_IoExtFscSps_Diag
#
########################################################################################################################
sub new
{
    my $proto_s = shift(@_);
    my $class_s = ref($proto_s) || $proto_s;
    my %PARA_h  = @_;

    my $self_ph = {};
    bless($self_ph, $class_s);
    #-------------------------------------------------------------------------------------------

    #---------------------------------------------------------------------------------------------------------------------
    # Setup config set name and configuration source
    unless(exists($PARA_h{datPtr})) { exitError("rba_IoExtFscSps_Dio::new Configuration 'datPtr' must be given");    }

    $self_ph->{Module}               = getEcuValue  ($PARA_h{datPtr}, 'Module',                            "DUMMY");
    $self_ph->{FileRef}              = getEcuValue  ($PARA_h{datPtr}, 'FileRef',                           "DUMMY");
    $self_ph->{Name}                 = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_Diag__KEY'                 );
    $self_ph->{RefVolt}              = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_DiagRefVolt',       "DUMMY");

    my $ad_ph = $PARA_h{datPtr}->{rba_IoExtFscSps_DiagAd};
    $self_ph->{AdDsblWin}            = getEcuContent($ad_ph, 'rba_IoExtFscSps_DiagAdDsblWin'                      );
    $self_ph->{AdFilterLen}          = getEcuContent($ad_ph, 'rba_IoExtFscSps_DiagAdFilterLen'                    );
    $self_ph->{AdFilterTyp}          = getEcuContent($ad_ph, 'rba_IoExtFscSps_DiagAdFilterTyp'                    );
    $self_ph->{AdThresVds}           = getEcuContent($ad_ph, 'rba_IoExtFscSps_DiagAdThresVds'                     );

    my $idle_ph = $PARA_h{datPtr}->{rba_IoExtFscSps_DiagIdle};
    $self_ph->{IdleBiasCurrSrc}      = getEcuContent($idle_ph, 'rba_IoExtFscSps_DiagIdleBiasCurrSrc',      "DUMMY");
    $self_ph->{IdleBiasPredriver}    = getEcuContent($idle_ph, 'rba_IoExtFscSps_DiagIdleBiasPredriver'            );
    $self_ph->{IdleCntrErrValid_OL}  = getEcuContent($idle_ph, 'rba_IoExtFscSps_DiagIdleCntrErrValid_OL'          );
    $self_ph->{IdleCntrErrValid_SCB} = getEcuContent($idle_ph, 'rba_IoExtFscSps_DiagIdleCntrErrValid_SCB', "DUMMY");
    $self_ph->{IdleCntrErrValid_SCG} = getEcuContent($idle_ph, 'rba_IoExtFscSps_DiagIdleCntrErrValid_SCG', "DUMMY");
    $self_ph->{IdleThresVdsSettle}   = getEcuContent($idle_ph, 'rba_IoExtFscSps_DiagIdleThresVdsSettle',   "DUMMY");
    $self_ph->{IdleThresVds_OL}      = getEcuContent($idle_ph, 'rba_IoExtFscSps_DiagIdleThresVds_OL',      "DUMMY");
    $self_ph->{IdleThresVds_SCB}     = getEcuContent($idle_ph, 'rba_IoExtFscSps_DiagIdleThresVds_SCB',     "DUMMY");
    $self_ph->{IdleThresVds_SCG}     = getEcuContent($idle_ph, 'rba_IoExtFscSps_DiagIdleThresVds_SCG',     "DUMMY");
    $self_ph->{IdleThresVsrc_OL}     = getEcuContent($idle_ph, 'rba_IoExtFscSps_DiagIdleThresVsrc_OL',     "DUMMY");

    return($self_ph);
}

########################################################################################################################
#
# simple get methods
#
# \param   [0]  Self object
#
########################################################################################################################
sub dumpMe                    { print Dumper($_[0]); }
sub getIdx                    { return( $_[0]->{Id}                    ); }
sub setIdx                    {         $_[0]->{Id} = $_[1];              }

sub getModule                 { return( $_[0]->{Module}                ); }
sub getFileRef                { return( $_[0]->{FileRef}               ); }
sub getName                   { return( $_[0]->{Name}                  ); }
sub getRefVolt                { return( $_[0]->{RefVolt}               ); }
sub getAdDsblWin              { return( $_[0]->{AdDsblWin}             ); }
sub getAdFilterLen            { return( $_[0]->{AdFilterLen}           ); }
sub getAdFilterTyp            { return( $_[0]->{AdFilterTyp}           ); }
sub getAdThresVds             { return( $_[0]->{AdThresVds}            ); }

sub getIdleBiasCurrSrc        { return( $_[0]->{IdleBiasCurrSrc}       ); }
sub getIdleBiasPredriver      { return( $_[0]->{IdleBiasPredriver}     ); }
sub getIdleCntrErrValid_OL    { return( $_[0]->{IdleCntrErrValid_OL}   ); }
sub getIdleCntrErrValid_SCB   { return( $_[0]->{IdleCntrErrValid_SCB}  ); }
sub getIdleCntrErrValid_SCG   { return( $_[0]->{IdleCntrErrValid_SCG}  ); }
sub getIdleThresVdsSettle     { return( $_[0]->{IdleThresVdsSettle}    ); }
sub getIdleThresVds_OL        { return( $_[0]->{IdleThresVds_OL}       ); }
sub getIdleThresVds_SCB       { return( $_[0]->{IdleThresVds_SCB}      ); }
sub getIdleThresVds_SCG       { return( $_[0]->{IdleThresVds_SCG}      ); }
sub getIdleThresVsrc_OL       { return( $_[0]->{IdleThresVsrc_OL}      ); }

########################################################################################################################
{
  1;
}
