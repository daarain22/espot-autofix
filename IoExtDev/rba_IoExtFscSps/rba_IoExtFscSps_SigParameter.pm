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

package rba_IoExtFscSps_SigParameter;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use Storable qw(dclone);
use rba_IoExtFscSps_Library qw(exitError getEcuContent getEcuValue getContainers);

########################################################################################################################
#
# Constructor
#
# Initialise a rba_IoExtFscSps_SigParameter.
# If ecuc values are provided as input the ecuc values are parsed.
# If only a SignalDio string provided initialise a dummy dio signal to fill up unused data in post build data sets.
#
#
# \param   [0]  Self object
#
#          Parameter set option 1 - Initialises from ecuc values:
#          [ecuc]       Ecuc values coming from tag rba_IoExtFscSps_SignalDio
#
#          Parameter set option 2 - Only provde some dummy data to provide a dummy stage for an unused stage in a PB-Set
#          [SignalDio]  DIO signal name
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
    unless(exists($PARA_h{datPtr})) { exitError("rba_IoExtFscSps_SigParameter::new Configuration 'datPtr' must be given");    }

    $self_ph->{Module}   = getEcuValue  ($PARA_h{datPtr}, 'Module',                        "DUMMY");
    $self_ph->{FileRef}  = getEcuValue  ($PARA_h{datPtr}, 'FileRef',                       "DUMMY");
    $self_ph->{SpsName}  = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_Signal__KEY'           );

    # diagnosis
    $self_ph->{Control}  = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_SignalControl'         );
    $self_ph->{Control}  =~ m/^([^_]*)/;
    $self_ph->{CtrlType} = $1;

    # diagnosis
    $self_ph->{Diag}     = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_SignalSelDiag'         );

    # priority - to select which signal should use the internal interrupt mechanism to follow the input
    $self_ph->{Prio}     = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_SignalPriority',  "PRIODUMMY");

    # currcomp sub container
    my $ptr_ph             = getEcuValue  ($PARA_h{datPtr},'rba_IoExtFscSps_SignalCurrComp', "DUMMY");
    $self_ph->{SenseGain}  = "DUMMY";
    $self_ph->{SenseShunt} = "DUMMY";
    if ($ptr_ph ne "DUMMY")
    {
        $self_ph->{SenseGain}  = getEcuContent( $ptr_ph, 'rba_IoExtFscSps_SignalCurrCompGain'      );
        # convert string to milligain value
        $self_ph->{SenseGain}  =~ m/a_(\d+)_(\d+)/ ;
        $self_ph->{SenseGain}  = ($1*1000) + ($2*10);
        $self_ph->{SenseShunt} = getEcuContent( $ptr_ph, 'rba_IoExtFscSps_SignalCurrCompResistance');
    }

    # collect possible signal parameter - tag name must be identical to parameter name in conf
    $self_ph->{INTERVAL_DIAG}   = "DUMMY";
    $self_ph->{INTERVAL_MEAS}   = "DUMMY";
    $self_ph->{OAGAIN}          = "DUMMY";
    $self_ph->{OA_SWITCH_DELAY} = "DUMMY";
    $self_ph->{SLEWRATE}        = "DUMMY";

    #setting of parameter
    foreach my $parameter_ph ( getContainers($PARA_h{datPtr}, 'rba_IoExtFscSps_SignalPara', 0) )
    {
        my $paraname_s = getEcuContent($parameter_ph, 'rba_IoExtFscSps_SignalPara__KEY' );
        $self_ph->{Para}{$paraname_s}{function} = getEcuContent($parameter_ph, 'rba_IoExtFscSps_SignalParaCallbackFunction',   "DUMMY");
        $self_ph->{Para}{$paraname_s}{file}     = getEcuContent($parameter_ph, 'rba_IoExtFscSps_SignalParaCallbackHeaderfile', "DUMMY");
        $self_ph->{Para}{$paraname_s}{type}     = getEcuContent($parameter_ph, 'rba_IoExtFscSps_SignalParaCategory'                   );
        $self_ph->{Para}{$paraname_s}{value}    = getEcuContent($parameter_ph, 'rba_IoExtFscSps_SignalParaValue'                      );

        # add short parameter notification
        $self_ph->{$paraname_s} = $self_ph->{Para}{$paraname_s}{value};

    }
    $self_ph->{ParaCnt} = scalar keys( %{$self_ph->{Para}} ) ;

    return($self_ph);
}

########################################################################################################################
#
# simple methods
#
# \param   [0]  Self object
#
########################################################################################################################
sub getModule          { return(   $_[0]->{Module}                  ); }
sub getFileRef         { return(   $_[0]->{FileRef}                 ); }
sub getSpsName         { return(   $_[0]->{SpsName}                 ); }
sub getControl         { return(   $_[0]->{Control}                 ); }
sub getCtrlType        { return(   $_[0]->{CtrlType}                ); }
sub getDiag            { return(   $_[0]->{Diag}                    ); }
sub getPrio            { return(   $_[0]->{Prio}                    ); }
sub getSenseGain       { return(   $_[0]->{SenseGain}               ); }
sub getSenseShunt      { return(   $_[0]->{SenseShunt}              ); }

sub getParaHshPtr      { return(   $_[0]->{Para}                    ); }
sub getParaCnt         { return(   scalar keys( %{$_[0]->{Para}} )  ); }

sub getIntervalDiag    { return(   $_[0]->{INTERVAL_DIAG}           ); }
sub getIntervalMeas    { return(   $_[0]->{INTERVAL_MEAS}           ); }
sub getAOutGain        { return(   $_[0]->{OAGAIN}                  ); }
sub getAOutSwitchDelay { return(   $_[0]->{OA_SWITCH_DELAY}         ); }
sub getSlewrate        { return(   $_[0]->{SLEWRATE}                ); }
########################################################################################################################
{
  1;
}
